#!/usr/bin/env python3
"""Decode/encode graphics_auxiliary records of archives 4 and 8 (lane G3).

Each record is decoded into a JSON-able dict with a ``subtype``.  Subtypes are
tried in order; a subtype is only accepted if it re-encodes byte-exactly.
Archive 8 #110-118/#122/#123 are ``motion_script`` (per-node delta opcode
streams, lane G4) and #119-121/#124-133 are ``flc_animation`` (Autodesk
Animator Pro FLC files).  Archive-4 layouts from lane G5 (LZ glyph banks, play names, formations,
path scripts, raw CI4).  Unrecognised layouts raise ValueError (no hex fallback).
"""

from __future__ import annotations

import argparse
import json
import struct
from pathlib import Path

JSON_FORMAT = "madden64-gfxaux-c/v1"


def rgba5551(v: int) -> list[int]:
    return [(v >> 11) & 31, (v >> 6) & 31, (v >> 1) & 31, v & 1]


def pack5551(c) -> int:
    r, g, b, a = c
    if not all(0 <= x <= 31 for x in (r, g, b)) or a not in (0, 1):
        raise ValueError("bad RGBA5551 colour")
    return (r << 11) | (g << 6) | (b << 1) | a


def _colors(data: bytes) -> list[list[int]]:
    return [rgba5551(v) for v in struct.unpack(f">{len(data)//2}H", data)]


def _pack_colors(colors) -> bytes:
    return b"".join(struct.pack(">H", pack5551(c)) for c in colors)


# --- subtype decoders: return dict or None --------------------------------

def _d_ci_image(b: bytes):
    # u32 total_size, u16 width, u16 height, width*height colour indices.
    # Index depth is implied by size: 4 bits (CI4) or 8 bits (CI8).
    if len(b) < 8:
        return None
    size, w, h = struct.unpack_from(">IHH", b)
    if size != len(b) or w == 0 or h == 0 or w % 2:
        return None
    if w * h // 2 == len(b) - 8:
        cpp = 1
    elif w * h == len(b) - 8:
        cpp = 2
    else:
        return None
    px = b[8:].hex()
    # rows: one hex digit per pixel (CI4) or two hex digits per pixel (CI8)
    return {"index_bits": 4 * cpp, "width": w, "height": h,
            "rows": [px[y * w * cpp:(y + 1) * w * cpp] for y in range(h)]}


def _e_ci_image(d) -> bytes:
    w, h, cpp = d["width"], d["height"], d["index_bits"] // 4
    if d["index_bits"] not in (4, 8) or len(d["rows"]) != h or any(len(r) != w * cpp for r in d["rows"]):
        raise ValueError("ci row shape mismatch")
    return struct.pack(">IHH", 8 + w * h * cpp // 2, w, h) + bytes.fromhex("".join(d["rows"]))


def _d_tlut(b: bytes):
    # u16 total_size, u16 colour_count, u16 index_bits, count RGBA5551 colours
    if len(b) < 6:
        return None
    size, count, bits = struct.unpack_from(">HHH", b)
    if size != len(b) or 6 + 2 * count != len(b) or count != 1 << bits:
        return None
    return {"index_bits": bits, "colors": _colors(b[6:])}


def _e_tlut(d) -> bytes:
    if not 0 <= d["index_bits"] <= 15 or len(d["colors"]) != 1 << d["index_bits"]:
        raise ValueError("tlut colour count does not match index_bits")
    body = _pack_colors(d["colors"])
    return struct.pack(">HHH", 6 + len(body), len(d["colors"]), d["index_bits"]) + body


def _d_tlut_bank(b: bytes):
    # headerless array of N-colour RGBA5551 palettes (N = 16/64/256, the
    # smallest for which every palette's entry 0 is 0x0000 / transparent)
    for n in (16, 64, 256):
        if b and len(b) % (2 * n) == 0 and len(b) > 2 * n - 1 and all(
                b[i:i + 2] == b"\0\0" for i in range(0, len(b), 2 * n)):
            cols = _colors(b)
            return {"palette_size": n,
                    "palettes": [cols[i:i + n] for i in range(0, len(cols), n)]}
    return None


def _e_tlut_bank(d) -> bytes:
    return b"".join(_pack_colors(p) for p in d["palettes"])


def _d_rel_offset_table_u16(b: bytes):
    # u16 count, count u16 offsets relative to the end of the table, ascending
    if len(b) < 4:
        return None
    n = struct.unpack_from(">H", b)[0]
    base = 2 + 2 * n
    if n == 0 or base > len(b):
        return None
    offs = list(struct.unpack_from(f">{n}H", b, 2))
    if offs[0] != 0 or any(x > y for x, y in zip(offs, offs[1:])) or base + offs[-1] > len(b):
        return None
    return {"segments": _segments(b, [base + o for o in offs])}


def _e_rel_offset_table_u16(d) -> bytes:
    segs = d["segments"]
    out, pos = bytearray(struct.pack(">H", len(segs))), 0
    for s in segs:
        out += struct.pack(">H", pos)
        pos += len(s)
    return bytes(out) + b"".join(segs)


def _segments(b, offs):
    return [b[o:e] for o, e in zip(offs, offs[1:] + [len(b)])]


def _d_offset_size_table(b: bytes):
    # u32 (offset,size) pairs, contiguous segments; table ends at first offset
    if len(b) < 8:
        return None
    first = struct.unpack_from(">I", b)[0]
    if first % 8 or first == 0 or first > len(b):
        return None
    pairs = [struct.unpack_from(">II", b, i) for i in range(0, first, 8)]
    pos = first
    for o, s in pairs:
        if o != pos:
            return None
        pos += s
    if pos != len(b):
        return None  # lane 28: no unaccounted trailing bytes (0 retail records had any)
    return {"segments": [b[o:o + s] for o, s in pairs]}


def _e_offset_size_table(d) -> bytes:
    segs = d["segments"]
    pos = 8 * len(segs)
    out = bytearray()
    for s in segs:
        out += struct.pack(">II", pos, len(s))
        pos += len(s)
    if d.get("tail"):
        raise ValueError("offset/size table: trailing bytes are not representable")
    return bytes(out) + b"".join(segs)


def _d_offset_table(b: bytes, counted: bool, width: int):
    fmt = ">I" if width == 4 else ">H"
    hdr = 4 if counted else 0
    if len(b) < hdr + width:
        return None
    if counted:
        n = struct.unpack_from(">I", b)[0]
    else:
        first = struct.unpack_from(fmt, b)[0]
        if first % width or first == 0:
            return None
        n = first // width
    end = hdr + n * width
    if n == 0 or end > len(b):
        return None
    offs = [struct.unpack_from(fmt, b, hdr + i * width)[0] for i in range(n)]
    if offs[0] != end or any(x > y for x, y in zip(offs, offs[1:])) or offs[-1] > len(b):
        return None
    return {"segments": _segments(b, offs)}


def _e_offset_table(d, counted: bool, width: int) -> bytes:
    segs = d["segments"]
    fmt = ">I" if width == 4 else ">H"
    pos = (4 if counted else 0) + width * len(segs)
    out = bytearray(struct.pack(">I", len(segs)) if counted else b"")
    for s in segs:
        out += struct.pack(fmt, pos)
        pos += len(s)
    return bytes(out) + b"".join(segs)


# ---------------------------------------------------------------------------
# a8 #110-118,#122,#123: motion scripts.  Consumer: src/code/interface_runtime_update.c
# relocates the 12 channel offsets of each 0x54-byte entry (9 s32 initial values
# + 12 u32 stream offsets) and copies the 9 initial values to +0x00 (live) and
# +0x6C (restart_value).  src/code/audio_vectors_transform.c then runs channel
# 0-2 with func_80040A44 (= interface_runtime_process.c), 3-5 with
# func_80040C04 (script_opcode_advance.c) and 6-8 with interface_runtime_prepare.c.
# Channels 9-11 are relocated but never interpreted (null in every retail record).
# The three interpreters DISAGREE on opcode grammar, so every stream is tokenized
# with the grammar of the channel group that references it (lane GX1):
#   delta_q12  (process):  0 +v<<12 ; 7 -v<<12 ; 8/9 two-word +/- wide ; 1 hold ;
#                          2 restart (operand ignored) ; 3/5/6 no-op ;
#                          4 and A-F return without advancing (stall).
#   absolute   (C04):      0 value=v ; 1 hold ; 2 restart ; 3-9 single-word no-op ;
#                          A-F stall.
#   delta_milli (prepare): 0 +(v<<16)/1000 ; 7 negative ; 8/9 two-word wide ;
#                          1 hold ; 2 restart ; 4 jump to word v ; 3/5/6 no-op ;
#                          A-F stall (no case).
# Retail streams are never shared across channel groups.

_MOTION_ENTRY = 0x54
MOTION_INTERPRETERS = ("delta_q12", "absolute", "delta_milli")


def _motion_tokens(words, interp="delta_milli"):
    out, k = [], 0
    while k < len(words):
        w = words[k]
        op, v = w >> 12, w & 0xFFF
        if interp == "absolute":
            if op == 0:
                out.append(["set", v])
            elif op == 1:
                out.append(["hold", v])
            elif op == 2:
                out.append(["loop"] if v == 0 else ["loop", v])
            elif op <= 9:
                out.append(["nop", op, v])
            else:
                out.append(["stop", op, v])
            k += 1
            continue
        if op == 0:
            out.append(["+", v])
        elif op == 7:
            out.append(["-", v])
        elif op == 1:
            out.append(["hold", v])
        elif op in (8, 9) and k + 1 < len(words):
            k += 1
            out.append(["+w" if op == 8 else "-w", v, words[k]])
        elif op == 2:
            out.append(["loop"] if v == 0 else ["loop", v])
        elif op == 4 and interp == "delta_milli":
            out.append(["goto", v])
        elif op in (3, 5, 6):
            out.append(["nop", op, v])
        else:
            # process: 0x4/0xA-0xF return without advancing; prepare: 0xA-0xF have
            # no case.  A trailing 0x8/0x9 whose operand word would belong to the
            # next stream is also kept as a raw single word here.
            out.append(["stop", op, v])
        k += 1
    return out


def _u12(v):
    if not isinstance(v, int) or not 0 <= v <= 0xFFF:
        raise ValueError("motion operand out of range")
    return v


def _motion_words(tokens):
    out = []
    for t in tokens:
        kind = t[0]
        if kind in ("+", "set"):
            out.append(_u12(t[1]))
        elif kind == "-":
            out.append(0x7000 | _u12(t[1]))
        elif kind == "hold":
            out.append(0x1000 | _u12(t[1]))
        elif kind in ("+w", "-w"):
            if not isinstance(t[2], int) or not 0 <= t[2] <= 0xFFFF:
                raise ValueError("motion operand word out of range")
            out += [(0x8000 if kind == "+w" else 0x9000) | _u12(t[1]), t[2]]
        elif kind == "loop":
            out.append(0x2000 | (_u12(t[1]) if len(t) > 1 else 0))
        elif kind == "goto":
            out.append(0x4000 | _u12(t[1]))
        elif kind in ("nop", "stop"):
            if not isinstance(t[1], int) or not 0 <= t[1] <= 15:
                raise ValueError("motion opcode out of range")
            out.append((t[1] << 12) | _u12(t[2]))
        else:
            raise ValueError("unknown motion token %r" % (kind,))
    return out


def _d_motion_script(b: bytes):
    if len(b) < 8:
        return None
    version, frames, first, second = struct.unpack_from(">HhhH", b, 0)
    n = first + second
    table_end = 8 + n * _MOTION_ENTRY
    if version != 1 or n <= 0 or table_end > len(b):
        return None
    raw = []
    for k in range(n):
        vals = struct.unpack_from(">9i12I", b, 8 + k * _MOTION_ENTRY)
        raw.append(vals)
    offs = sorted({o for vals in raw for o in vals[9:] if o})
    if not offs or offs[0] != table_end or any(o & 1 for o in offs) or offs[-1] >= len(b):
        return None
    bounds = offs + [len(b)]
    if (len(b) - table_end) & 1:
        return None
    index = {o: i for i, o in enumerate(offs)}
    owner = {}
    for vals in raw:
        for ch, o in enumerate(vals[9:]):
            if o:
                if ch >= 9:
                    return None  # never interpreted; no retail record uses 9-11
                g = MOTION_INTERPRETERS[ch // 3]
                if owner.setdefault(o, g) != g:
                    return None  # stream shared by two grammars: not modelled
    streams = []
    for i, o in enumerate(offs):
        seg = b[o:bounds[i + 1]]
        words = struct.unpack(">%dH" % (len(seg) // 2), seg)
        streams.append({"interpreter": owner[o], "ops": _motion_tokens(words, owner[o])})
    entries = [{"initial": list(v[:9]),
                "channels": [index[o] if o else None for o in v[9:]]} for v in raw]
    return {"version": version, "frame_count": frames, "first_count": first,
            "second_count": second, "entries": entries, "streams": streams}


def _e_motion_script(d) -> bytes:
    n = len(d["entries"])
    pos = 8 + n * _MOTION_ENTRY
    blobs, offs = [], []
    for s in d["streams"]:
        if s["interpreter"] not in MOTION_INTERPRETERS:
            raise ValueError("unknown motion interpreter %r" % (s["interpreter"],))
        w = _motion_words(s["ops"])
        offs.append(pos)
        blobs.append(struct.pack(">%dH" % len(w), *w))
        pos += len(blobs[-1])
    used = set()
    for e in d["entries"]:
        if len(e["channels"]) != 12:
            raise ValueError("motion entry needs 12 channels")
        for ch, c in enumerate(e["channels"]):
            if c is None:
                continue
            if ch >= 9 or not 0 <= c < len(d["streams"]):
                raise ValueError("motion channel reference out of range")
            if d["streams"][c]["interpreter"] != MOTION_INTERPRETERS[ch // 3]:
                raise ValueError("motion stream used by the wrong channel group")
            used.add(c)
    if used != set(range(len(d["streams"]))) or any(not s["ops"] for s in d["streams"]):
        raise ValueError("every motion stream must be non-empty and referenced")
    out = bytearray(struct.pack(">HhhH", d["version"], d["frame_count"],
                                d["first_count"], d["second_count"]))
    for e in d["entries"]:
        out += struct.pack(">9i12I", *e["initial"],
                           *[0 if c is None else offs[c] for c in e["channels"]])
    return bytes(out) + b"".join(blobs)


# ---------------------------------------------------------------------------
# a8 #119-121,#124-133: Autodesk Animator Pro FLC animations (little-endian,
# magic 0xAF12, creator 'BABL'); PC-toolchain sources, not read by N64 code.

_FLC_HDR = [("size", "I"), ("type", "H"), ("frames", "H"), ("width", "H"),
            ("height", "H"), ("depth", "H"), ("flags", "H"), ("speed", "I"),
            ("reserved1", "H"), ("created", "I"), ("creator", "4s"), ("updated", "I"),
            ("updater", "I"), ("aspect_dx", "H"), ("aspect_dy", "H"), ("ext_flags", "H"),
            ("keyframes", "H"), ("totalframes", "H"), ("req_memory", "I"),
            ("max_regions", "H"), ("transp_num", "H"), ("reserved2", "24s"),
            ("oframe1", "I"), ("oframe2", "I"), ("reserved3", "40s")]
_FLC_FMT = "<" + "".join(f for _, f in _FLC_HDR)
FLC_CHUNK_NAMES = {4: "color_256", 7: "delta_flc", 15: "byte_run", 16: "fli_copy",
                   18: "pstamp", 0xF100: "prefix", 0xF1FA: "frame"}
_FLC_IDS = {v: k for k, v in FLC_CHUNK_NAMES.items()}


def _rows(px: bytes, w: int):
    return [px[i:i + w].hex() for i in range(0, len(px), w)] if w else [px.hex()]


def _flc_color256(p: bytes):
    (n,) = struct.unpack_from("<H", p, 0)
    q, packets = 2, []
    for _ in range(n):
        skip, cnt = p[q], p[q + 1]
        q += 2
        m = cnt or 256
        pk = {"skip": skip, "colors": [list(p[q + 3 * i:q + 3 * i + 3]) for i in range(m)]}
        if cnt != m & 0xFF:  # standard count byte (0 = 256) is derived
            pk["count"] = cnt
        packets.append(pk)
        q += 3 * m
    return {"packets": packets}, q


def _flc_color256_enc(d) -> bytes:
    out = bytearray(struct.pack("<H", len(d["packets"])))
    for pk in d["packets"]:
        out += bytes([pk["skip"], pk.get("count", len(pk["colors"]) & 0xFF)]) + bytes(c for rgb in pk["colors"] for c in rgb)
    return bytes(out)


def _flc_byterun(p: bytes, w: int, h: int):
    q, lines = 0, []
    for _ in range(h):
        legacy = p[q]
        q += 1
        x, pk = 0, []
        while x < w:
            c = struct.unpack_from("b", p, q)[0]
            q += 1
            if c >= 0:
                pk.append(["rep", c, p[q]])
                q += 1
                x += c
            else:
                pk.append(["lit", p[q:q - c].hex()])
                q += -c
                x += -c
        ln = {"packets": pk}
        if legacy != len(pk) & 0xFF:  # Animator Pro writes the packet count; derived
            ln["legacy_count"] = legacy
        lines.append(ln)
    return {"lines": lines}, q


def _flc_byterun_enc(d) -> bytes:
    out = bytearray()
    for ln in d["lines"]:
        out.append(ln.get("legacy_count", len(ln["packets"]) & 0xFF))
        for pk in ln["packets"]:
            if pk[0] == "rep":
                out += bytes([pk[1], pk[2]])
            elif pk[0] != "lit":
                raise ValueError("unknown byte_run packet %r" % (pk[0],))
            else:
                lit = bytes.fromhex(pk[1])
                out += struct.pack("b", -len(lit)) + lit
    return bytes(out)


def _flc_delta(p: bytes):
    (nlines,) = struct.unpack_from("<H", p, 0)
    q, lines = 2, []
    for _ in range(nlines):
        ops = []
        while True:
            (wd,) = struct.unpack_from("<H", p, q)
            q += 2
            if wd & 0xC000 == 0xC000:
                ops.append(["skip_lines", 0x10000 - wd])
            elif wd & 0xC000 == 0x8000:
                ops.append(["last_byte", wd & 0xFF, (wd >> 8) & 0x3F])
            elif wd & 0xC000 == 0:
                break
            else:
                raise ValueError("bad delta opcode")
        pk = []
        for _ in range(wd):
            skip = p[q]
            c = struct.unpack_from("b", p, q + 1)[0]
            q += 2
            if c >= 0:
                pk.append(["lit", skip, p[q:q + 2 * c].hex()])
                q += 2 * c
            else:
                pk.append(["rep", skip, -c, p[q:q + 2].hex()])
                q += 2
        lines.append({"pre": ops, "packets": pk})
    return {"lines": lines}, q


def _flc_delta_enc(d) -> bytes:
    out = bytearray(struct.pack("<H", len(d["lines"])))
    for ln in d["lines"]:
        for op in ln["pre"]:
            if op[0] == "skip_lines":
                out += struct.pack("<H", 0x10000 - op[1])
            elif op[0] != "last_byte":
                raise ValueError("unknown delta pre op %r" % (op[0],))
            else:
                out += struct.pack("<H", 0x8000 | (op[2] << 8) | op[1])
        out += struct.pack("<H", len(ln["packets"]))
        for pk in ln["packets"]:
            if pk[0] == "lit":
                lit = bytes.fromhex(pk[2])
                out += bytes([pk[1]]) + struct.pack("b", len(lit) // 2) + lit
            elif pk[0] != "rep":
                raise ValueError("unknown delta packet %r" % (pk[0],))
            else:
                out += bytes([pk[1]]) + struct.pack("b", -pk[2]) + bytes.fromhex(pk[3])
    return bytes(out)

# Animator Pro PREFIX chunk (0xF100): one settings chunk = u16 lead + child chunks.
# Child 2 = u16 lead + N path slots (u16 value, path[80], wildcard[16]); other
# children are u16 LE settings words (layout shared with lane G6, madden_gfxaux_a).
_SLOT = struct.Struct("<H80s16s")


def _cstr(b: bytes) -> str:
    return b.rstrip(b"\0").decode("latin-1")


def _pcstr(s: str, n: int) -> bytes:
    b = s.encode("latin-1")
    if len(b) > n:
        raise ValueError("string too long")
    return b.ljust(n, b"\0")


def _subchunks(p: bytes):
    out, pos = [], 0
    while pos < len(p):
        size, t = struct.unpack_from("<IH", p, pos)
        if size < 6 or pos + size > len(p):
            raise ValueError("bad chunk")
        out.append((t, p[pos + 6:pos + size]))
        pos += size
    return out


def _flc_prefix(p: bytes):
    (t, inner), = _subchunks(p)
    (lead,) = struct.unpack_from("<H", inner)
    kids = []
    for ct, cp in _subchunks(inner[2:]):
        if ct == 2 and (len(cp) - 2) % _SLOT.size == 0:
            slots = []
            for i in range((len(cp) - 2) // _SLOT.size):
                v, path, wc = _SLOT.unpack_from(cp, 2 + i * _SLOT.size)
                slots.append({"value": v, "path": _cstr(path), "wildcard": _cstr(wc)})
            kids.append({"type": ct, "lead": struct.unpack_from("<H", cp)[0], "path_slots": slots})
        elif len(cp) % 2 == 0:
            kids.append({"type": ct, "words_u16": list(struct.unpack("<%dH" % (len(cp) // 2), cp))})
        else:
            kids.append({"type": ct, "bytes": list(cp)})
    return {"settings_type": t, "settings_lead": lead, "children": kids}


def _flc_prefix_enc(d) -> bytes:
    inner = bytearray(struct.pack("<H", d["settings_lead"]))
    for k in d["children"]:
        if "path_slots" in k:
            cp = struct.pack("<H", k["lead"]) + b"".join(
                _SLOT.pack(sl["value"], _pcstr(sl["path"], 80), _pcstr(sl["wildcard"], 16))
                for sl in k["path_slots"])
        elif "words_u16" in k:
            cp = struct.pack("<%dH" % len(k["words_u16"]), *k["words_u16"])
        else:
            cp = bytes(k["bytes"])
        inner += struct.pack("<IH", len(cp) + 6, k["type"]) + cp
    return struct.pack("<IH", len(inner) + 6, d["settings_type"]) + bytes(inner)


def _std_pad(body: bytes) -> bytes:
    """FLIC standard: leaf chunks are padded to even length with a single 0x00."""
    return b"\0" if len(body) & 1 else b""


def _residue(start: int, tail: bytes) -> dict:
    """Typed residue record: absolute record offsets + byte values (zero semantic credit)."""
    return {"residue_range": [start, start + len(tail)], "values": list(tail)}


def _residue_bytes(r) -> bytes:
    if not r:
        return b""
    a, b = r["residue_range"]
    if b - a != len(r["values"]):
        raise ValueError("residue_range length does not match values")
    return bytes(r["values"])


def _set_leaf_pad(ch, body: bytes, tail: bytes, start: int) -> None:
    # The FLIC even-length pad (one 0x00 after an odd body) is derived by the encoder.
    # Retail archive 8 has 3 BYTE_RUN chunks whose pad byte is non-zero (0x80/0x36/0x51):
    # unexplained, not proven stale (lane14.md tested shared-buffer / pixel-copy
    # hypotheses, none holds).  Kept as named typed residue, counted by
    # unread_residue_bytes (zero semantic credit) because no authorship evidence either.
    if tail != _std_pad(body):
        ch["nonstandard_pad"] = _residue(start, tail)


def _leaf_pad(ch, body: bytes) -> bytes:
    if "nonstandard_pad" in ch:
        return body + _residue_bytes(ch["nonstandard_pad"])
    return body + _std_pad(body)


def _flc_chunk(b: bytes, p: int, w: int, h: int):
    """Decode one chunk at ``p``; raises ValueError if not exactly re-encodable."""
    size, typ = struct.unpack_from("<IH", b, p)
    body = b[p + 6:p + size]
    name = FLC_CHUNK_NAMES.get(typ, "type_%04x" % typ)
    ch = {"type": name}
    try:
        if typ == 0xF1FA:
            n, delay, res, fw, fh = struct.unpack_from("<5H", body, 0)
            q, subs = 16, []
            for _ in range(n):
                sub, q = _flc_chunk(b, p + q, w, h)
                q -= p
                subs.append(sub)
            # 0 = standard "use header speed / header size"; only non-zero values stored
            ch.update({k: v for k, v in zip(_FRAME_HDR_ZERO, (delay, res, fw, fh)) if v},
                      chunks=subs)
            tail = b[p + q:p + size]
            last = subs[-1] if subs else None
            if (tail and last and last["type"] == "fli_copy" and "nonstandard_pad" not in last
                    and len(last["rows"]) == h and len(last["rows"][-1]) == 2 * w - 2 * len(tail)):
                # Retail writer bug (#126, #130): the FLI_COPY size field is w*h-2, but the
                # frame size covers all w*h pixels.  The "tail" is the last 2 pixels of the
                # image, so it is folded into the pixel rows and the short size is derived.
                last["rows"][-1] += tail.hex()
                last["size_field_short_by"] = len(tail)
            elif tail:
                ch["frame_residue"] = _residue(p + q, tail)
        elif typ == 18:
            sh, sw, xl = struct.unpack_from("<3H", body, 0)
            isz, ityp = struct.unpack_from("<IH", b, p + 12)
            if ityp == 18:  # FPS_COPY: raw stamp pixels (always 16 x 16 here)
                q = p + 12 + isz
                sub = {"type": "fps_copy", "rows": _rows(b[p + 18:q], 16)}
            else:
                sub, q = _flc_chunk(b, p + 12, sw, sh)
            ch.update(height=sh, width=sw, xlate=xl, chunk=sub)
            if q < p + size:
                ch["frame_residue"] = _residue(q, b[q:p + size])
        elif typ == 4:
            dd, q = _flc_color256(body)
            ch.update(dd)
            _set_leaf_pad(ch, body[:q], body[q:], p + 6 + q)
        elif typ == 15:
            dd, q = _flc_byterun(body, w, h)
            ch.update(dd)
            _set_leaf_pad(ch, body[:q], body[q:], p + 6 + q)
        elif typ == 16:
            ch.update(rows=_rows(body[:w * h], w))
            _set_leaf_pad(ch, body[:w * h], body[w * h:], p + 6 + w * h)
        elif typ == 7:
            dd, q = _flc_delta(body)
            ch.update(dd)
            _set_leaf_pad(ch, body[:q], body[q:], p + 6 + q)
        elif typ == 0xF100:
            ch.update(_flc_prefix(body))
        else:
            raise ValueError
        if _flc_chunk_enc(ch) != b[p:p + size]:
            raise ValueError("FLC chunk re-encode mismatch")
    except (struct.error, IndexError, KeyError) as exc:
        raise ValueError("FLC chunk %s at 0x%x not decodable" % (name, p)) from exc
    return ch, p + size


def _flc_chunk_enc(ch) -> bytes:
    t = ch["type"]
    typ = ch.get("type_id", _FLC_IDS.get(t))
    if t == "prefix":
        body = _flc_prefix_enc(ch)
    elif t == "frame":
        subs = b"".join(_flc_chunk_enc(s) for s in ch["chunks"])
        body = struct.pack("<5H", len(ch["chunks"]),
                           *(ch.get(k, 0) for k in _FRAME_HDR_ZERO)) + subs
        if any("size_field_short_by" in c for c in ch["chunks"][:-1]):
            raise ValueError("short FLI_COPY size field only occurs on a frame's last chunk")
        body += _residue_bytes(ch.get("frame_residue"))
    elif t == "pstamp":
        body = (struct.pack("<3H", ch["height"], ch["width"], ch["xlate"])
                + _flc_chunk_enc(ch["chunk"]) + _residue_bytes(ch.get("frame_residue")))
    elif t == "color_256":
        body = _leaf_pad(ch, _flc_color256_enc(ch))
    elif t == "byte_run":
        body = _leaf_pad(ch, _flc_byterun_enc(ch))
    elif t == "fli_copy":
        # every row is 2*width hex digits; only the last may be short (truncated body)
        rl = [len(r) for r in ch["rows"]]
        if (len(set(rl[:-1])) > 1 or any(n % 2 for n in rl)
                or (len(rl) > 1 and not 0 < rl[-1] <= rl[0])):
            raise ValueError("fli_copy row width mismatch")
        body = _leaf_pad(ch, bytes.fromhex("".join(ch["rows"])))
        short = ch.get("size_field_short_by", 0)
        if short:
            if (short < 0 or "nonstandard_pad" in ch or (len(body) - short) & 1
                    or rl[-1] != rl[0]):
                raise ValueError("bad FLI_COPY size_field_short_by")
            return struct.pack("<IH", len(body) + 6 - short, typ) + body
    elif t == "fps_copy":
        if any(len(r) != 32 for r in ch["rows"]):
            raise ValueError("fps_copy row width mismatch")
        typ, body = 18, bytes.fromhex("".join(ch["rows"]))
    elif t == "delta_flc":
        body = _leaf_pad(ch, _flc_delta_enc(ch))
    else:
        raise ValueError(t)
    return struct.pack("<IH", len(body) + 6, typ) + body


# Header fields fixed by the FLC standard (zero/reserved) or implied by the chunk
# stream (frames, oframe1/oframe2) are derived on encode; any stored value that
# differs is kept under header["nonstandard"] (none of the 13 a8 records need one).
_FRAME_HDR_ZERO = ("delay", "reserved", "width", "height")
_FLC_ZERO = {"reserved1": 0, "ext_flags": 0, "keyframes": 0, "totalframes": 0,
             "req_memory": 0, "max_regions": 0, "transp_num": 0,
             "reserved2": [0] * 24, "reserved3": [0] * 40}


def _flc_derived(chunks, sizes, ring: bool) -> dict:
    off, offs = 0x80, []
    for c, n in zip(chunks, sizes):
        if c["type"] == "frame":
            offs.append(off)
        off += n
    o1, o2 = (offs + [0, 0])[:2]
    return dict(_FLC_ZERO, frames=len(offs) - ring, oframe1=o1, oframe2=o2)


def _d_flc(b: bytes):
    if len(b) < 0x80:
        return None
    vals = struct.unpack_from(_FLC_FMT, b, 0)
    raw = dict(zip((n for n, _ in _FLC_HDR), vals))
    if raw["type"] != 0xAF12 or raw["size"] != len(b):
        return None
    for k, v in raw.items():
        if isinstance(v, bytes):
            raw[k] = v.decode("latin-1") if k == "creator" else list(v)
    p, chunks, sizes = 0x80, [], []
    while p < len(b):
        size = struct.unpack_from("<I", b, p)[0]
        if size < 6 or p + size > len(b):
            return None
        ch, p = _flc_chunk(b, p, raw["width"], raw["height"])
        chunks.append(ch)
        sizes.append(size)
    nfr = sum(c["type"] == "frame" for c in chunks)
    hdr = {k: raw[k] for k in ("width", "height", "depth", "flags", "speed", "created",
                                "creator", "updated", "updater", "aspect_dx", "aspect_dy")}
    hdr["ring_frame"] = raw["frames"] == nfr - 1  # FLC frames count excludes the ring frame
    std = _flc_derived(chunks, sizes, hdr["ring_frame"])
    odd = {k: raw[k] for k in std if raw[k] != std[k]}
    if odd:
        hdr["nonstandard"] = odd
    return {"header": hdr, "chunks": chunks}


def _e_flc(d) -> bytes:
    parts = [_flc_chunk_enc(c) for c in d["chunks"]]
    body = b"".join(parts)
    h = dict(d["header"], type=0xAF12, size=0x80 + len(body))
    h.update(_flc_derived(d["chunks"], [len(x) for x in parts], bool(h["ring_frame"])))
    h.update(h.get("nonstandard", {}))
    vals = []
    for k, f in _FLC_HDR:
        v = h[k]
        if f.endswith("s"):
            v = v.encode("latin-1") if k == "creator" else bytes(v)
        vals.append(v)
    return struct.pack(_FLC_FMT, *vals) + body

# ---------------------------------------------------------------------------
# Archive-4 layouts verified by lane G5 (copied unchanged from
# tools/gfxaux_research/a4.py; see docs/asset_lanes/G5.md for consumer evidence).

# ---------------------------------------------------------------- RGBA5551
def _c5551(v: int) -> list[int]:
    return [v >> 11 & 31, v >> 6 & 31, v >> 1 & 31, v & 1]


def _p5551(c) -> int:
    return pack5551(c)


# ------------------------------------------------- LZ codec (overlay1 0x80096A3C)
# Record layout: +0 u16 LE expanded size, +2 u16 zero, +4 token stream.
# token c < 0x80: (c+1) literal bytes follow.
# token c >= 0x80: n=c&0x7f; n==0 terminates; else u16 LE absolute output offset
#   follows and n+1 bytes are copied forward from that offset (may overlap).
def lz_decode(data: bytes) -> tuple[bytes, int]:
    size = data[0] | data[1] << 8
    if data[2:4] != b"\0\0":
        raise ValueError("lz pad nonzero")
    src, out = 4, bytearray()
    while True:
        c = data[src]
        src += 1
        if c & 0x80:
            n = c & 0x7F
            if n == 0:
                break
            off = data[src] | data[src + 1] << 8
            src += 2
            for k in range(n + 1):
                out.append(out[off + k])
        else:
            n = c + 1
            out += data[src:src + n]
            src += n
    if len(out) != size:
        raise ValueError("lz size mismatch")
    return bytes(out), src


def lz_encode(raw: bytes) -> bytes:
    """Retail encoder model: greedy longest match (min 4, max 128), ties -> latest offset."""
    out = bytearray([len(raw) & 0xFF, len(raw) >> 8, 0, 0])
    lit = bytearray()
    pos = 0

    def flush():
        nonlocal lit
        while lit:
            chunk = lit[:128]
            out.append(len(chunk) - 1)
            out.extend(chunk)
            lit = lit[128:]

    while pos < len(raw):
        best = bo = 0
        first = raw[pos]
        for s in range(pos):
            if raw[s] != first:
                continue
            length = 0
            while length < 128 and pos + length < len(raw) and raw[s + length] == raw[pos + length]:
                length += 1
            if length >= best:
                best, bo = length, s
        if best >= 4:
            flush()
            out += bytes([0x80 | (best - 1), bo & 0xFF, bo >> 8])
            pos += best
        else:
            lit.append(raw[pos])
            pos += 1
    flush()
    out.append(0x80)
    return bytes(out)


# ------------------------------------------- #51/#52 1bpp stroke-glyph banks
def decode_glyph_bank(raw: bytes) -> dict:
    n = struct.unpack_from(">H", raw)[0]
    offs = struct.unpack_from(">%dH" % n, raw, 2)
    pos = 2 + 2 * n
    glyphs = []
    for o in offs:
        if o != pos:
            raise ValueError("glyph not contiguous")
        x, y, w, h = struct.unpack_from(">bbBB", raw, o)
        stride = (w + 7) // 8
        rows = []
        for r in range(h):
            bits = int.from_bytes(raw[o + 4 + r * stride:o + 4 + (r + 1) * stride], "big")
            rows.append(format(bits, "0%db" % (stride * 8)).replace("0", ".").replace("1", "#"))
        glyphs.append({"x": x, "y": y, "width": w, "rows": rows})
        pos = o + 4 + stride * h
    doc = {"glyphs": glyphs}
    if raw[pos:]:  # only #51 has an orphan tail; #52 ends at its last glyph
        doc["unreachable_glyph"] = _tail_dec(raw[pos:], pos)
    return doc


# Bytes past the last glyph: ui_text_line_update.c reads only table[glyph + 1]
# offsets, so they are unreachable.  #51's 57 bytes are an unreachable authored glyph
# (a complete route-arrow drawing found in no other record, lane14.md): SOURCE, typed
# as headerless stride-3 1bpp bitmap rows, zero semantic credit, not counted as residue.
_TAIL_STRIDE = 3


def _tail_dec(t: bytes, start: int) -> dict:
    if len(t) % _TAIL_STRIDE:
        raise ValueError("glyph tail is not whole stride-3 bitmap rows")
    rows = [format(int.from_bytes(t[i:i + 3], "big"), "024b").replace("0", ".").replace("1", "#")
            for i in range(0, len(t), _TAIL_STRIDE)]
    return {"byte_range": [start, start + len(t)], "semantic_credit": 0,
            "classification": "unreachable_authored_glyph", "orphan_bitmap_rows": rows}


def _tail_enc(d) -> bytes:
    out = bytearray()
    for r in d["orphan_bitmap_rows"]:
        if len(r) != 8 * _TAIL_STRIDE or set(r) - {".", "#"}:
            raise ValueError("glyph tail row length mismatch")
        out += int(r.replace(".", "0").replace("#", "1"), 2).to_bytes(_TAIL_STRIDE, "big")
    return bytes(out)


def encode_glyph_bank(doc: dict) -> bytes:
    n = len(doc["glyphs"])
    body = bytearray()
    offs = []
    for g in doc["glyphs"]:
        offs.append(2 + 2 * n + len(body))
        rows = g["rows"]
        stride = (g["width"] + 7) // 8
        body += struct.pack(">bbBB", g["x"], g["y"], g["width"], len(rows))
        for r in rows:
            if len(r) != 8 * stride or set(r) - {".", "#"}:
                raise ValueError("glyph row length mismatch")
            body += int(r.replace(".", "0").replace("#", "1"), 2).to_bytes(stride, "big")
    return struct.pack(">H%dH" % n, n, *offs) + bytes(body) + _tail_enc(doc.get("unreachable_glyph", {"orphan_bitmap_rows": []}))


# ------------------------------------------------------ #0 CI4 + TLUT (no header)
# Consumer-verified (lane 14): overlay1 func_80099BD4 (src/overlays/overlay1/func_8009E2F8.c:170-172,
# asm twin func_8009E958.s) draws it with
#   func_8000A940(0x8000)                    G_TT_RGBA16 TLUT mode
#   func_80009310(0, tex + 0x528)            16-entry palette at +0x528
#   func_8000979C(tex, 2, 0x50, 0x21, ...)   fmt 2 = G_IM_FMT_CI, width 80, height 33
# 80*33/2 = 0x528, so pixels+TLUT fill the 1352-byte record exactly (the only 1352-byte record).
CI4_WIDTH = 80
CI4_HEIGHT = 33


def decode_ci4_raw(data: bytes) -> dict:
    img, pal = data[:-32], data[-32:]
    w = CI4_WIDTH
    if len(img) * 2 != CI4_WIDTH * CI4_HEIGHT or len(pal) != 32:
        raise ValueError("ci4 raw size != 80x33 (func_8009E2F8.c:172)")
    hexpix = img.hex()
    rows = [hexpix[i:i + w] for i in range(0, len(hexpix), w)]
    return {"width": w, "height": len(rows), "rows": rows,
            "palette": [_c5551(v) for v in struct.unpack(">16H", pal)]}


def encode_ci4_raw(doc: dict) -> bytes:
    w = doc["width"]
    if (w != CI4_WIDTH or doc["height"] != CI4_HEIGHT or len(doc["rows"]) != doc["height"]
            or any(len(r) != w for r in doc["rows"]) or len(doc["palette"]) != 16):
        raise ValueError("ci4 raw shape mismatch")
    return bytes.fromhex("".join(doc["rows"])) + struct.pack(">16H", *[_p5551(c) for c in doc["palette"]])


# ------------------------------------------------------ #48 formation diagrams
def decode_formations(data: bytes) -> dict:
    if len(data) % 25:
        raise ValueError("formation size")
    out = []
    for k in range(0, len(data), 25):
        e = data[k:k + 25]
        marks = e[22] << 16 | e[23] << 8 | e[24]
        players = [{"x": e[2 * p], "y": e[2 * p + 1] & 0x3F, "flags": e[2 * p + 1] >> 6,
                    "marker": marks >> (2 * p) & 3} for p in range(11)]
        out.append({"players": players, "marker_high_bits": marks >> 22})
    return {"formations": out}


def encode_formations(doc: dict) -> bytes:
    out = bytearray()
    for f in doc["formations"]:
        if not 0 <= f["marker_high_bits"] < 4 or len(f["players"]) != 11:
            raise ValueError("formation shape")
        marks = f["marker_high_bits"] << 22
        for p, pl in enumerate(f["players"]):
            if not (0 <= pl["x"] < 256 and 0 <= pl["y"] < 64
                    and 0 <= pl["flags"] < 4 and 0 <= pl["marker"] < 4):
                raise ValueError("formation field range")
            out += bytes([pl["x"], pl["flags"] << 6 | pl["y"]])
            marks |= pl["marker"] << (2 * p)
        out += marks.to_bytes(3, "big")
    return bytes(out)


# Trailer after the NUL-terminated name (round4 Q47a/Q47b, R3 verified by disassembly of
# the resident image): readers func_8001DA90 (play diagram, offsets DAEC..DF60) and
# func_8001DF98 (DFF4..E3F4), both with no C source.
#  * 11 bytes, one per formation player: sprite index into the route-sprite bank
#    (func_8001D300 / func_8001D4D4: lhu 2+2*idx), 0xFF = none.
#  * control byte C:
#      0x90      -> u24 BE, 2 bits per player: marker style override (DA90 DB3C-DB64,
#                   DD54-DD78); bits 22-23 unread and 0 in retail (enforced).
#      0x80 | n  -> n bytes, low 6 bits = highlighted player (flag 1 at 0x800784B8);
#                   C bits 4-6 unread and 0; byte bits 6-7 unread and 01 in all 47
#                   retail plays (enforced constant, not stored).
#      0..0x1F   -> mask; per set bit (4..0) a u16 LE: player<<12 | s6 a<<6 | s6 b,
#                   drawn by func_8001E4B0 with style 4+k.  Axis naming follows DA90
#                   (bits 11-6 added to formation x, bits 5-0 to y).
_HIGHLIGHT_TOP = 0x40


def _s6(v: int) -> int:
    return v - 64 if v & 32 else v


def decode_play_trailer(t: bytes) -> dict:
    if len(t) < 12:
        raise ValueError("trailer too short")
    sprites = [None if b == 0xFF else b for b in t[:11]]
    c, x = t[11], t[12:]
    if c == 0x90:
        if len(x) != 3:
            raise ValueError("marker override length")
        w = int.from_bytes(x, "big")
        if w >> 22:
            raise ValueError("unread override bits set")
        ann = {"kind": "marker_override", "markers": [(w >> 2 * k) & 3 for k in range(11)]}
    elif c & 0x80:
        if c & 0x70 or len(x) != (c & 0x0F) or not x:
            raise ValueError("highlight form")
        if any(b & 0xC0 != _HIGHLIGHT_TOP for b in x):
            raise ValueError("highlight byte top bits differ from retail constant 01")
        ann = {"kind": "highlight", "players": [b & 0x3F for b in x]}
    else:
        if c & 0x60:
            raise ValueError("control bits 5/6 are shifted out by the consumer")
        offs, q = [], 0
        for bit in range(4, -1, -1):
            if c >> bit & 1:
                if q + 2 > len(x):
                    raise ValueError("offset marker overrun")
                v = x[q] | x[q + 1] << 8
                q += 2
                offs.append({"style_slot": 8 - bit, "player": v >> 12,
                             "dx": _s6(v >> 6 & 63), "dy": _s6(v & 63)})
        if q != len(x):
            raise ValueError("offset marker length")
        ann = {"kind": "offset_markers", "offsets": offs}
    return {"route_sprites": sprites, "annotation": ann}


def encode_play_trailer(d: dict) -> bytes:
    sp = d["route_sprites"]
    if len(sp) != 11 or any(s is not None and not 0 <= s < 0xFF for s in sp):
        raise ValueError("route_sprites needs 11 entries of 0..254 or null")
    out = bytearray(0xFF if s is None else s for s in sp)
    a = d["annotation"]
    if a["kind"] == "marker_override":
        if len(a["markers"]) != 11 or any(not 0 <= m < 4 for m in a["markers"]):
            raise ValueError("markers needs 11 values 0..3")
        w = sum(m << 2 * k for k, m in enumerate(a["markers"]))
        out += b"\x90" + w.to_bytes(3, "big")
    elif a["kind"] == "highlight":
        pl = a["players"]
        if not 1 <= len(pl) <= 15 or any(not 0 <= p < 64 for p in pl):
            raise ValueError("highlight needs 1..15 players 0..63")
        out.append(0x80 | len(pl))
        out += bytes(_HIGHLIGHT_TOP | p for p in pl)
    elif a["kind"] == "offset_markers":
        mask, body, last = 0, bytearray(), 3
        for o in a["offsets"]:
            slot = o["style_slot"]
            if not last < slot <= 8:
                raise ValueError("style_slot must be strictly increasing within 4..8")
            last = slot
            if not (0 <= o["player"] < 16 and -32 <= o["dx"] < 32 and -32 <= o["dy"] < 32):
                raise ValueError("offset marker field out of range")
            mask |= 1 << (8 - slot)
            body += struct.pack("<H", o["player"] << 12 | (o["dx"] & 63) << 6 | (o["dy"] & 63))
        out.append(mask)
        out += body
    else:
        raise ValueError("unknown annotation kind")
    return bytes(out)


def decode_play_names(data: bytes) -> dict:
    n = struct.unpack_from(">I", data)[0] // 4
    offs = list(struct.unpack_from(">%dI" % n, data)) + [len(data)]
    plays = []
    for k in range(n):
        s = data[offs[k]:offs[k + 1]]
        z = s.index(0, 1)
        plays.append({"formation_index": s[0], "name": s[1:z].decode("ascii"),
                      **decode_play_trailer(s[z + 1:])})
    return {"plays": plays}


def encode_play_names(doc: dict) -> bytes:
    n = len(doc["plays"])
    body, offs = bytearray(), []
    for p in doc["plays"]:
        offs.append(4 * n + len(body))
        body += (bytes([p["formation_index"]]) + p["name"].encode("ascii") + b"\0"
                 + encode_play_trailer(p))
    return struct.pack(">%dI" % n, *offs) + bytes(body)


# -------------------------------------------- #54/#55/#56 LE object keyframe scripts
# Consumers (round4 lanes Q54/Q55/Q56/Q5X): loader overlay1 func_800AABC4.c (runtime
# 0x800A64A0; overlay1 listing names are runtime+0x4724), per-tick interpreter
# overlay1 func_800AAED4.c (runtime 0x800A67B0).  #54/#55 loaded by overlay1
# func_80094340.c:299-305, #56 by overlay4 func_800E75D4.c:87.  Header: s32 pos[3]
# (+0x00; z kept at half scale by the loader), u32 +0x0C never read (0), s16 rot[3]
# (+0x10), u16 +0x16 never read (0).  Event: u8 frame_lo, u8 op, s16 value (LE).
# An event fires when frame == time_base + frame_lo; time_base also auto-advances by
# 0x100 at each 256-frame page.  Axes (lane R2): func_8000C9AC copies the angles to the
# camera, whose matrix builder func_8000C260 applies +0x10 about X (pitch), +0x12 about
# Y (roll in this Z-up world), +0x14 about Z (yaw); angles are 12-bit (0x1000 = 360deg,
# sine func_8002E848).  Position deltas are 1/256 world unit (z at half scale).
PATH_OPS = ("move_x", "move_y", "move_z", "turn_pitch", "turn_roll", "turn_yaw",
            "time_page_add", "end")


def decode_path_script(data: bytes) -> dict:
    if len(data) < 0x1C or (len(data) - 0x18) % 4:
        raise ValueError("script size")
    x, y, z, u0c, r0, r1, r2, u16 = struct.unpack_from("<iiiIhhhH", data)
    if u0c or u16:
        raise ValueError("unread header words are zero in every retail script")
    ev = []
    for k in range(0x18, len(data), 4):
        f, op, v = struct.unpack_from("<BBh", data, k)
        if op >= len(PATH_OPS):
            raise ValueError("opcode %d not handled by func_800AAED4" % op)
        ev.append({"frame_lo": f, "op": PATH_OPS[op], "value": v})
    if ev[-1]["op"] != "end":
        raise ValueError("script must end with op 7")
    return {"pos": [x, y, z], "pitch": r0, "roll": r1, "yaw": r2, "events": ev}


def encode_path_script(doc: dict) -> bytes:
    ev = doc["events"]
    if len(doc["pos"]) != 3 or not ev or ev[-1]["op"] != "end" or any(
            e["op"] == "end" for e in ev[:-1]):
        raise ValueError("path script needs pos[3] and events ending with a single end")
    out = struct.pack("<iiiIhhhH", *doc["pos"], 0, doc["pitch"], doc["roll"], doc["yaw"], 0)
    return out + b"".join(struct.pack("<BBh", e["frame_lo"], PATH_OPS.index(e["op"]), e["value"])
                          for e in doc["events"])


# content detectors (decode() has no record index, so each layout is gated by
# structural invariants that hold on its retail records)

def _d_lz_glyph_bank(b: bytes):
    if len(b) < 5 or b[2:4] != b"\0\0":
        return None
    try:
        raw, end = lz_decode(b)
        if end != len(b):
            return None
        d = decode_glyph_bank(raw)
    except (ValueError, IndexError, struct.error):
        return None
    return d


def _e_lz_glyph_bank(d) -> bytes:
    return lz_encode(encode_glyph_bank(d))


def _d_play_name_table(b: bytes):
    if _d_offset_table(b, False, 4) is None:
        return None
    try:
        d = decode_play_names(b)
    except (ValueError, UnicodeDecodeError):
        return None
    if not all(p["name"] and p["name"].isprintable() for p in d["plays"]):
        return None
    return d


def _d_path_script_le(b: bytes):
    if len(b) < 28 or len(b) % 4:
        return None
    try:
        return decode_path_script(b)
    except (ValueError, struct.error):
        return None


def _d_formations(b: bytes):
    if not b or len(b) % 25:
        return None
    d = decode_formations(b)
    if any(m not in (0, 3) for m in (f["marker_high_bits"] for f in d["formations"])):
        return None
    return d


def _d_ci4_raw(b: bytes):
    # headerless CI4 80x33 + 16-colour RGBA5551 TLUT at +0x528 (func_80099BD4 load);
    # consumer-proven layout (func_8009E2F8.c:170-172: CI, 0x50 x 0x21, TLUT at
    # +0x528), size-gated to 1352 bytes; only a4 #0 reaches it
    if len(b) != CI4_WIDTH * CI4_HEIGHT // 2 + 32:
        return None
    return decode_ci4_raw(b)


# ---------------------------------------------------------------------------
# Lane G10: structured segment bodies for a4 #43-#46, #49/#50.
# #43/#44 UI scripts, #45 segs 4-13 bytecode and #46 play scripts use lane G9's
# codecs (tools/gfxaux_research/a4_segments.py, imported read-only).
def _load_a4seg():
    import importlib.util
    import sys
    path = Path(__file__).resolve().parent / "gfxaux_research" / "a4_segments.py"
    name = "_gfxaux_a4_segments"
    if name not in sys.modules:
        spec = importlib.util.spec_from_file_location(name, path)
        mod = importlib.util.module_from_spec(spec)
        sys.modules[name] = mod
        spec.loader.exec_module(mod)
    return sys.modules[name]


A4SEG = _load_a4seg()


def _key_table_dec(s: bytes):
    # #45 segs 0/1 (func_800DF5B0.c:25-28): u8 count, then key[team_id + 1]
    if not s or s[0] != len(s) - 1:
        raise ValueError("key table")
    return {"team_keys": list(s[1:])}


def _key_table_enc(o) -> bytes:
    return bytes([len(o["team_keys"])] + o["team_keys"])


def _play_list_dec(s: bytes, q: int):
    # u8 n, n per-play bytes (skipped by func_800DF5B0), n BE s16 play ids
    n = s[q]
    # u8 weights[n] (round4 R12): overlay4 func_800DE8D8 (file func_800E0178.c) copies
    # them and draws a weighted random pick (func_800E2248); weights[0] == 0 selects a
    # rating-derived ramp instead, leaving the stored weights unread on that path.
    tags = list(s[q + 1:q + 1 + n])
    ids = list(struct.unpack_from(">%dh" % n, s, q + 1 + n))
    return {"weights": tags, "play_ids": ids}, q + 1 + 3 * n


def _play_list_enc(o) -> bytes:
    n = len(o["play_ids"])
    if len(o["weights"]) != n or any(not 0 <= w < 256 for w in o["weights"]):
        raise ValueError("weights must be n u8 values")
    return bytes([n] + o["weights"]) + struct.pack(">%dh" % n, *o["play_ids"])


def _situation_table_dec(s: bytes):
    """#45 segs 2/3 (func_800DF5B0.c:29-60).  LE u32 count, count LE u32 entry offsets.
    Each offset points 4 bytes before its entry (the code reads rec[4]); entry = u8 nkeys,
    nkeys key bytes, nkeys BE u16 list offsets (relative to the offset array), then the
    default list followed by one list per key in key order.  All offsets are derived."""
    n = struct.unpack_from("<I", s)[0]
    offs = struct.unpack_from("<%dI" % n, s, 4)
    p = 4 + 4 * n
    entries = []
    for off in offs:
        if off + 4 != p:
            raise ValueError("situation entry not contiguous")
        nk = s[p]
        keys = list(s[p + 1:p + 1 + nk])
        ob = p + 1 + nk
        rel = struct.unpack_from(">%dH" % nk, s, ob)
        q = ob + 2 * nk
        default, q = _play_list_dec(s, q)
        lists = []
        for r in rel:
            if ob + r != q:
                raise ValueError("situation list order")
            lst, q = _play_list_dec(s, q)
            lists.append({"key": None, **lst})
        for k, lst in zip(keys, lists):
            lst["key"] = k
        entries.append({"keyed": lists, "default": default})
        p = q
    if p != len(s):
        raise ValueError("situation table tail")
    return {"situations": entries}


def _situation_table_enc(o) -> bytes:
    ents = o["situations"]
    n = len(ents)
    body = bytearray()
    offs = []
    for e in ents:
        offs.append(4 + 4 * n + len(body) - 4)
        nk = len(e["keyed"])
        lists = [_play_list_enc(e["default"])] + [_play_list_enc(k) for k in e["keyed"]]
        rel, pos = [], 2 * nk + len(lists[0])
        for l in lists[1:]:
            rel.append(pos)
            pos += len(l)
        body += bytes([nk] + [k["key"] for k in e["keyed"]]) + struct.pack(">%dH" % nk, *rel) + b"".join(lists)
    return struct.pack("<I%dI" % n, n, *offs) + bytes(body)


def _sprite_dec(s: bytes):
    # #49/#50 cell sprites: s8 x, s8 y origin, u8 w, u8 h, w*h cell bytes (values 0-9)
    x, y, w, h = struct.unpack_from(">bbBB", s)
    if len(s) != 4 + w * h or any(v > 15 for v in s[4:]):
        raise ValueError("sprite size")
    cells = s[4:].hex()[1::2]
    return {"x": x, "y": y, "width": w, "rows": [cells[r * w:(r + 1) * w] for r in range(h)]}


def _sprite_enc(o) -> bytes:
    if any(len(r) != o["width"] for r in o["rows"]):
        raise ValueError("sprite row width mismatch")
    cells = bytes(int(c, 16) for c in "".join(o["rows"]))
    return struct.pack(">bbBB", o["x"], o["y"], o["width"], len(o["rows"])) + cells


def _ai_segments_dec(segs):
    if len(segs) != 14:
        raise ValueError("#45 has 14 segments")
    out = []
    for i, s in enumerate(segs):
        if i < 2:
            out.append({"kind": "team_key_table", **_key_table_dec(s)})
        elif i < 4:
            out.append({"kind": "situation_play_lists", **_situation_table_dec(s)})
        else:
            out.append({"kind": "ai_bytecode", "ops": A4SEG.ai_decode(s)})
    return out


def _ai_segments_enc(segs):
    enc = {"team_key_table": _key_table_enc, "situation_play_lists": _situation_table_enc,
           "ai_bytecode": lambda o: A4SEG.ai_encode(o["ops"])}
    return [enc[o["kind"]](o) for o in segs]


# a4 #46 header bytes 1-5 (lane 11, round 6).  No walker reads them (every walker starts
# at script+6, see a4_segments.py), but they are deliberately authored per play mode
# (hdr[0] bits 5-6), so they are SOURCE modelled as typed authoring fields:
#   mode 1 (73 scripts): 5 x {weight: hi nibble, player: lo nibble}; lo is a permutation
#     of player lists 1..5 in 72/73 scripts (read-progression style table).
#   mode 2 (39): key_player = byte1 (player index 0..9), bytes 2-5 zero.
#   modes 0/3 (73): all five bytes zero (no fields).
# Any other layout raises ValueError (no verbatim fallback).
# Op 0x25 (lane 11): start handler D_800D2260 (src/overlays/overlay4/func_800D2260.c),
# update D_800D24F4 (func_800D3D94.c:90) = D_80072780[0x25*5..]; neither reads the
# operand byte at actor+0x65.  Start: if the actor holds the ball (unk_20&0x3F) and
# the kick clock gates pass, sets anim 0x2E0003, D_8008A71C|=2, camera on actor,
# then issues command 7.  Not used by any retail #46 script; the authored operand is
# kept as a named field.
_OP25 = 0x25


def _play_hdr_dec(o):
    o = dict(o)
    h = o.pop("header")
    m = o["header_flags"]
    if m == 1:
        o["reads"] = [{"weight": b >> 4, "player": b & 15} for b in h]
    elif m == 2:
        if any(h[1:]):
            raise ValueError("mode-2 play header bytes 2-5 must be zero")
        o["key_player"] = h[0]
    elif any(h):
        raise ValueError("mode-0/3 play header must be zero")
    o["players"] = [[{"op": "kick_trigger", "unread_operand": x["args"][0]}
                     if x.get("op") == _OP25 and len(x.get("args", ())) == 1 else x
                     for x in ops] for ops in o["players"]]
    return o


def _play_hdr_enc(o):
    o = dict(o)
    m = o["header_flags"]
    if m == 1:
        r = o.pop("reads")
        if len(r) != 5 or any(not (0 <= e["weight"] < 16 and 0 <= e["player"] < 16) for e in r):
            raise ValueError("mode-1 header needs 5 nibble weight/player pairs")
        o["header"] = [e["weight"] << 4 | e["player"] for e in r]
    elif m == 2:
        k = o.pop("key_player")
        if not 0 <= k < 256:
            raise ValueError("key_player must be u8")
        o["header"] = [k, 0, 0, 0, 0]
    else:
        if "reads" in o or "key_player" in o:
            raise ValueError("mode-0/3 play header carries no fields")
        o["header"] = [0] * 5
    if any(x.get("op") == _OP25 for ops in o["players"] for x in ops):
        raise ValueError("op 0x25 must use its named form kick_trigger")
    o["players"] = [[{"op": _OP25, "args": [x["unread_operand"]]} if x.get("op") == "kick_trigger" else x
                     for x in ops] for ops in o["players"]]
    return o


_SEG_CODECS = {
    "ui": (lambda segs: [A4SEG.segment_decode(s) for s in segs],
           lambda objs: [A4SEG.segment_encode(o) for o in objs]),
    "ai": (_ai_segments_dec, _ai_segments_enc),
    "play": (lambda segs: [_play_hdr_dec(A4SEG.play_decode(s)) for s in segs],
             lambda objs: [A4SEG.play_encode(_play_hdr_enc(o)) for o in objs]),
    "sprite": (lambda segs: [_sprite_dec(s) for s in segs],
               lambda objs: [_sprite_enc(o) for o in objs]),
}


def _wrap_dec(dec, kind):
    def f(b):
        d = dec(b)
        if d is None:
            return None
        d = dict(d)
        d["segments"] = _SEG_CODECS[kind][0](d["segments"])
        if kind == "play":
            # a4 #46: op lengths from u8 D_80072C1C (operand counts) as used by the
            # play-script walkers audio_voice_update.c / audio_voice_process.c /
            # overlay4 func_800E3658.c (round4 Q46a/Q46b).  Dispatch table D_80072780
            # (59 x {start,update,w2,w3,w4}, data.c); func_800E1B00 = command queue
            # (file func_800E33A0.c); op 0x25 = kick_trigger (func_800D2260 /
            # func_800D24F4), operand unread, absent in retail (lane12.md cross-check).
            # Header bytes 1-5 are typed authored fields (lane 11).
            d["op_boundaries"] = "consumer_D_80072C1C"
        return d
    return f


def _wrap_enc(enc, kind):
    def f(d):
        d = dict(d)
        d.pop("op_boundaries", None)
        d["segments"] = _SEG_CODECS[kind][1](d["segments"])
        return enc(d)
    return f


SUBTYPES = [
    ("ci_image", _d_ci_image, _e_ci_image),
    ("tlut", _d_tlut, _e_tlut),
    ("tlut_bank", _d_tlut_bank, _e_tlut_bank),
    ("lz_glyph_bank", _d_lz_glyph_bank, _e_lz_glyph_bank),
    ("play_name_table", _d_play_name_table, encode_play_names),
    ("path_script_le", _d_path_script_le, encode_path_script),
    ("offset_size_table", _wrap_dec(_d_offset_size_table, "ui"), _wrap_enc(_e_offset_size_table, "ui")),
    ("offset_table_u32", _wrap_dec(lambda b: _d_offset_table(b, False, 4), "ai"),
     _wrap_enc(lambda d: _e_offset_table(d, False, 4), "ai")),
    ("counted_offset_table_u32", _wrap_dec(lambda b: _d_offset_table(b, True, 4), "play"),
     _wrap_enc(lambda d: _e_offset_table(d, True, 4), "play")),
    ("rel_offset_table_u16", _wrap_dec(_d_rel_offset_table_u16, "sprite"),
     _wrap_enc(_e_rel_offset_table_u16, "sprite")),
    ("motion_script", _d_motion_script, _e_motion_script),
    ("flc_animation", _d_flc, _e_flc),
    ("formation_diagrams", _d_formations, encode_formations),
    ("ci4_raw_with_tlut", _d_ci4_raw, encode_ci4_raw),
]
_ENC = {name: enc for name, _, enc in SUBTYPES}


def decode(data: bytes) -> dict:
    for name, dec, enc in SUBTYPES:
        try:
            d = dec(data)
            ok = d is not None and enc(d) == data
        except (ValueError, IndexError, KeyError, struct.error, UnicodeDecodeError):
            ok = False
        if ok:
            return {"format": JSON_FORMAT, "subtype": name, **d}
    raise ValueError("no graphics_auxiliary a4/a8 layout matches this record")


def encode(doc: dict) -> bytes:
    if doc.get("format") != JSON_FORMAT:
        raise ValueError("unsupported format")
    return _ENC[doc["subtype"]](doc)


def to_json(doc: dict) -> str:
    return json.dumps(doc, indent=1) + "\n"


def from_json(text: str) -> dict:
    return json.loads(text)


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest="cmd", required=True)
    for c in ("decode", "encode"):
        s = sub.add_parser(c)
        s.add_argument("input", type=Path)
        s.add_argument("output", type=Path)
    a = p.parse_args()
    if a.cmd == "decode":
        a.output.write_text(to_json(decode(a.input.read_bytes())))
    else:
        a.output.write_bytes(encode(from_json(a.input.read_text())))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())


GLYPH_TAIL_STRIDE = 3  # orphan bitmap rows are 24 px (3 bytes) wide


def glyph_bank_residue(data: bytes) -> dict:
    """Explicit residue accounting for an LZ glyph bank (#51/#52).

    Provenance of the #51 57-byte tail (raw 7322..7379): it is exactly 19 rows of a
    stride-3 (24 px) 1bpp bitmap with NO 4-byte glyph header and NO offset-table entry
    (count=207, every offset is contiguous and the last glyph #206 ends at 7322). Its
    first rows are the same up-arrow head + stem (rows ``..#``, ``.###``, ``#####``) that
    starts route glyphs #194/#198/#206, so it is an orphaned route-arrow glyph bitmap
    (a complete drawing; its 57 bytes occur in no other record). No offset reaches
    it, so the runtime glyph lookup cannot read it: zero semantic credit. Per policy it
    is unreachable authored SOURCE (lane 28), reported under
    ``unreachable_authored_ranges``, not residue.
    """
    raw, _ = lz_decode(data)
    d = decode_glyph_bank(raw)
    tail = _tail_enc(d.get("unreachable_glyph", {"orphan_bitmap_rows": []}))
    start = len(raw) - len(tail)
    out = {"raw_size": len(raw), "residue_ranges": [], "residue_bytes": 0,
           "unreachable_authored_ranges": [], "unreachable_authored_bytes": len(tail),
           "glyph_count": len(d["glyphs"])}
    if tail:
        out["unreachable_authored_ranges"].append([start, len(raw)])
        if len(tail) % GLYPH_TAIL_STRIDE == 0:
            out["orphan_bitmap"] = {"stride": GLYPH_TAIL_STRIDE,
                                    "rows": len(tail) // GLYPH_TAIL_STRIDE,
                                    "has_header": False, "referenced": False}
    return out


def unread_residue_bytes(data: bytes) -> int:
    """Bytes rebuilt verbatim with no reader and no authorship evidence: archive-8 FLC
    non-zero pads / frame residue.  The #51 glyph-bank tail is an unreachable authored
    glyph (SOURCE, lane 28) and is no longer counted."""
    d = decode(data)
    if d.get("subtype") == "lz_glyph_bank":
        return 0
    if d.get("subtype") == "flc_animation":
        return flc_residue(d)["residue_bytes"]
    if d.get("op_boundaries") == "consumer_D_80072C1C":
        # #46 header bytes 1-5 are authored source fields (lane 11, round 6)
        return 0
    return 0


def flc_residue(d: dict) -> dict:
    """Lane 34: every non-standard byte of an archive-8 FLC, with zero semantic credit.

    Counted: stale leaf pad bytes (``nonstandard_pad``), unexplained frame/pstamp tails
    (``frame_residue``) and header fields that differ from the FLC standard (bytes of each
    differing field).  Not counted: the 2 pixels past a short FLI_COPY size field
    (``size_field_short_by``) -- they are image pixels covered by the frame size.
    """
    ranges, hdr = [], 0

    def walk(v):
        if isinstance(v, dict):
            for k in ("nonstandard_pad", "frame_residue"):
                if k in v:
                    ranges.append(list(v[k]["residue_range"]))
            for x in v.values():
                walk(x)
        elif isinstance(v, list):
            for x in v:
                walk(x)
    walk(d["chunks"])
    for k, v in d["header"].get("nonstandard", {}).items():
        hdr += len(v) if isinstance(v, list) else (4 if k in ("oframe1", "oframe2",
                                                               "req_memory") else 2)
    return {"residue_ranges": sorted(ranges), "header_residue_bytes": hdr,
            "residue_bytes": sum(b - a for a, b in ranges) + hdr}


def _flc_chunk_derived_bytes(ch: dict) -> int:
    """Count regenerated whole bytes in one FLC chunk, including its size."""
    derived = 4
    kind = ch["type"]
    if kind == "frame":
        derived += 2
        derived += 2 * sum(key not in ch for key in _FRAME_HDR_ZERO)
        derived += sum(_flc_chunk_derived_bytes(sub) for sub in ch["chunks"])
    elif kind == "pstamp":
        derived += _flc_chunk_derived_bytes(ch["chunk"])
    elif kind == "color_256":
        derived += 2 + sum("count" not in packet for packet in ch["packets"])
        if "nonstandard_pad" not in ch:
            derived += len(_std_pad(_flc_color256_enc(ch)))
    elif kind == "byte_run":
        derived += sum("legacy_count" not in line for line in ch["lines"])
        if "nonstandard_pad" not in ch:
            derived += len(_std_pad(_flc_byterun_enc(ch)))
    elif kind == "delta_flc":
        derived += 2 + 2 * len(ch["lines"])
        if "nonstandard_pad" not in ch:
            derived += len(_std_pad(_flc_delta_enc(ch)))
    elif kind == "fli_copy":
        if "nonstandard_pad" not in ch:
            derived += len(_std_pad(bytes.fromhex("".join(ch["rows"]))))
    elif kind == "prefix":
        derived += 4 + 4 * len(ch["children"])
    return derived


def _flc_account_bytes(doc: dict) -> tuple[int, int]:
    residue_info = flc_residue(doc)
    residue = residue_info["residue_bytes"]
    derived = 96 - residue_info["header_residue_bytes"]
    derived += sum(_flc_chunk_derived_bytes(ch) for ch in doc["chunks"])
    return derived, residue


def _inner_lz_derived_bytes(data: bytes) -> int:
    """Count header, controls, and copy offsets in an inner glyph-LZ stream."""
    pos, derived = 4, 4
    while True:
        control = data[pos]
        pos += 1
        derived += 1
        if control & 0x80:
            count = control & 0x7F
            if not count:
                break
            pos += 2
            derived += 2
        else:
            pos += control + 1
    if pos != len(data):
        raise ValueError("inner glyph LZ stream has trailing bytes")
    return derived


def account(data: bytes) -> dict:
    """Explicit three-way accounting for every archive-4/8 gfxaux record."""
    doc = decode(data)
    if encode(doc) != data:
        raise ValueError("graphics_auxiliary record does not round-trip")
    subtype = doc["subtype"]
    residue = unread_residue_bytes(data)
    if subtype in ("ci4_raw_with_tlut", "tlut_bank", "formation_diagrams"):
        derived = 0
    elif subtype in ("ci_image", "tlut"):
        derived = 4
    elif subtype == "path_script_le":
        derived = 6
    elif subtype in ("offset_table_u32", "play_name_table"):
        key = "segments" if subtype == "offset_table_u32" else "plays"
        derived = 4 * len(doc[key])
    elif subtype == "counted_offset_table_u32":
        derived = 4 + 4 * len(doc["segments"])
    elif subtype == "rel_offset_table_u16":
        derived = 2 + 2 * len(doc["segments"])
    elif subtype == "motion_script":
        derived = 48 * len(doc["entries"])
    elif subtype == "lz_glyph_bank":
        derived = _inner_lz_derived_bytes(data)
    elif subtype == "flc_animation":
        derived, residue = _flc_account_bytes(doc)
    else:
        raise ValueError(f"unsupported gfxaux-c subtype {subtype!r}")
    if derived + residue > len(data):
        raise ValueError("graphics_auxiliary accounting exceeds record size")
    return {"semantic": len(data) - derived - residue,
            "derived": derived, "residue": residue}

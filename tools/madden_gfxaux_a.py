#!/usr/bin/env python3
"""Decode/encode graphics_auxiliary records of archives 1 and 9 (lane G1).

Subtypes (classified structurally, never by archive/index):
  palette_rgba5551  16..256 big-endian RGBA5551 colours (TLUT); 512 bytes or n*32<512 with colour0 == 0
  flic              Autodesk FLC animation (little-endian, magic 0xAF12)
  tile_table        resource_file_load image: header/header_copy + sized pixel block + palette
  keyed_stream      replay recording: header, per-frame state, 26-object frames, per-object bytes, events
"""

from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

JSON_FORMAT = "madden64-gfxaux-a/v4"

# ---------------------------------------------------------------- palettes


def _c5551(v: int) -> list[int]:
    return [(v >> 11) & 31, (v >> 6) & 31, (v >> 1) & 31, v & 1]


def _p5551(c) -> int:
    r, g, b, a = c
    for x, lim in ((r, 31), (g, 31), (b, 31), (a, 1)):
        if not 0 <= x <= lim:
            raise ValueError("RGBA5551 component out of range")
    return (r << 11) | (g << 6) | (b << 1) | a


def _colors(data: bytes) -> list[list[int]]:
    return [_c5551(v) for v in struct.unpack(">%dH" % (len(data) // 2), data)]


def _pack_colors(colors) -> bytes:
    return struct.pack(">%dH" % len(colors), *[_p5551(c) for c in colors])


# ---------------------------------------------------------------- FLC

FLC_HEADER = struct.Struct("<IHHHHHHIHIIIIHHH")  # 0x00..0x2C
CHUNK_COLOR_256 = 4
CHUNK_DELTA_FLC = 7
CHUNK_BRUN = 15
FRAME_TYPE = 0xF1FA


def _dec_color256(p: bytes):
    n, = struct.unpack_from("<H", p)
    pos, packets = 2, []
    for _ in range(n):
        skip, cnt = p[pos], p[pos + 1]
        pos += 2
        k = cnt or 256
        pk = {"skip": skip, "rgb": [list(p[pos + 3 * i:pos + 3 * i + 3]) for i in range(k)]}
        if cnt != k & 0xFF:  # standard: count byte = len & 0xFF (0 means 256); derived
            pk["count_byte"] = cnt
        packets.append(pk)
        pos += 3 * k
    return {"packets": packets}, p[pos:]


def _enc_color256(d) -> bytes:
    out = bytearray(struct.pack("<H", len(d["packets"])))
    for pk in d["packets"]:
        cb = pk.get("count_byte", len(pk["rgb"]) & 0xFF)
        out += bytes([pk["skip"], cb])
        if len(pk["rgb"]) != (cb or 256):
            raise ValueError("COLOR_256 count mismatch")
        for c in pk["rgb"]:
            out += bytes(c)
    return bytes(out)


def _dec_brun(p: bytes, width: int, height: int):
    pos, lines = 0, []
    for _ in range(height):
        count_byte = p[pos]
        pos += 1
        x, packets = 0, []
        while x < width:
            t = struct.unpack_from("b", p, pos)[0]
            pos += 1
            if t >= 0:
                packets.append(["run", t, p[pos]])
                pos += 1
                x += t
            else:
                packets.append(["lit", list(p[pos:pos - t])])
                pos -= t
                x -= t
            if t == 0:
                raise ValueError("zero-length BRUN packet")
        if x != width:
            raise ValueError("BRUN line overflow")
        ln = {"packets": packets}
        if count_byte != len(packets) & 0xFF:  # Animator Pro writes the packet count; derived
            ln["count_byte"] = count_byte
        lines.append(ln)
    return {"lines": lines}, p[pos:]


def _enc_brun(d) -> bytes:
    out = bytearray()
    for ln in d["lines"]:
        out.append(ln.get("count_byte", len(ln["packets"]) & 0xFF))
        for pk in ln["packets"]:
            if pk[0] == "run":
                out += struct.pack("bB", pk[1], pk[2])
            else:
                out += struct.pack("b", -len(pk[1])) + bytes(pk[1])
    return bytes(out)


def _dec_delta(p: bytes, height: int):
    nlines, = struct.unpack_from("<H", p)
    pos, lines = 2, []
    for _ in range(nlines):
        ops = []
        while True:
            w, = struct.unpack_from("<H", p, pos)
            pos += 2
            top = w >> 14
            if top == 3:
                ops.append(["skip_lines", 0x10000 - w])
            elif top == 2:
                ops.append(["last_pixel", w & 0xFF, (w >> 8) & 0x3F])
            elif top == 1:
                raise ValueError("undefined DELTA_FLC opcode")
            else:
                break
        packets = []
        for _ in range(w):
            skip = p[pos]
            cnt = struct.unpack_from("b", p, pos + 1)[0]
            pos += 2
            if cnt >= 0:
                packets.append(["copy", skip, [list(p[pos + 2 * i:pos + 2 * i + 2]) for i in range(cnt)]])
                pos += 2 * cnt
            else:
                packets.append(["fill", skip, -cnt, list(p[pos:pos + 2])])
                pos += 2
        lines.append({"ops": ops, "packets": packets})
    return {"lines": lines}, p[pos:]


def _enc_delta(d) -> bytes:
    out = bytearray(struct.pack("<H", len(d["lines"])))
    for ln in d["lines"]:
        for op in ln["ops"]:
            if op[0] == "skip_lines":
                out += struct.pack("<H", 0x10000 - op[1])
            else:
                out += struct.pack("<H", 0x8000 | (op[2] << 8) | op[1])
        out += struct.pack("<H", len(ln["packets"]))
        for pk in ln["packets"]:
            if pk[0] == "copy":
                out += struct.pack("Bb", pk[1], len(pk[2]))
                for pair in pk[2]:
                    out += bytes(pair)
            else:
                out += struct.pack("Bb", pk[1], -pk[2]) + bytes(pk[3])
    return bytes(out)


CHUNK_PSTAMP = 18
PSTAMP_XLAT256 = 18
PREFIX_TYPE = 0xF100
SLOT = struct.Struct("<H80s16s")  # Animator Pro path slot: u16, path[80], wildcard[16]


def _cstr(b: bytes) -> str:
    return b.rstrip(b"\0").decode("latin-1")


def _pcstr(s: str, n: int) -> bytes:
    b = s.encode("latin-1")
    if len(b) > n:
        raise ValueError("string too long")
    return b.ljust(n, b"\0")


def _dec_pstamp(p: bytes):
    """PSTAMP (18): height, width, xlate, then one sub-chunk (FPS_XLAT256 = 256-byte colour map)."""
    sh, sw, xl, ss, st = struct.unpack_from("<HHHIH", p)
    if st != PSTAMP_XLAT256 or ss != 262 or len(p) < 6 + ss:
        raise ValueError("unsupported PSTAMP form")
    return {"stamp_height": sh, "stamp_width": sw, "xlate": xl,
            "stamp_type": st, "xlat256": list(p[12:12 + 256])}, p[6 + ss:]


def _enc_pstamp(d) -> bytes:
    if len(d["xlat256"]) != 256:
        raise ValueError("xlat256 needs 256 entries")
    return struct.pack("<HHHIH", d["stamp_height"], d["stamp_width"], d["xlate"], 262,
                       d["stamp_type"]) + bytes(d["xlat256"])


def _dec_chunks(p: bytes):
    out, pos = [], 0
    while pos < len(p):
        size, t = struct.unpack_from("<IH", p, pos)
        if size < 6 or pos + size > len(p):
            raise ValueError("bad chunk")
        out.append((t, p[pos + 6:pos + size]))
        pos += size
    return out


def _dec_prefix(p: bytes):
    """Animator Pro PREFIX (0xF100): one settings chunk = u16 lead + child chunks.
    Child 2 = u16 lead + N path slots; other children = u16 LE settings words."""
    (t, inner), = _dec_chunks(p)
    lead, = struct.unpack_from("<H", inner)
    kids = []
    for ct, cp in _dec_chunks(inner[2:]):
        if ct == 2 and (len(cp) - 2) % SLOT.size == 0:
            slots = [dict(zip(("value", "path", "wildcard"), SLOT.unpack_from(cp, 2 + i * SLOT.size)))
                     for i in range((len(cp) - 2) // SLOT.size)]
            for sl in slots:
                sl["path"], sl["wildcard"] = _cstr(sl["path"]), _cstr(sl["wildcard"])
            kids.append({"type": ct, "lead": struct.unpack_from("<H", cp)[0], "path_slots": slots})
        elif len(cp) % 2 == 0:
            kids.append({"type": ct, "words_u16": list(struct.unpack("<%dH" % (len(cp) // 2), cp))})
        else:
            kids.append({"type": ct, "bytes": list(cp)})
    return {"settings_type": t, "settings_lead": lead, "children": kids}


def _chunk(t: int, p: bytes) -> bytes:
    return struct.pack("<IH", len(p) + 6, t) + p


def _enc_prefix(d) -> bytes:
    inner = bytearray(struct.pack("<H", d["settings_lead"]))
    for k in d["children"]:
        if "path_slots" in k:
            cp = struct.pack("<H", k["lead"]) + b"".join(
                SLOT.pack(s["value"], _pcstr(s["path"], 80), _pcstr(s["wildcard"], 16))
                for s in k["path_slots"])
        elif "words_u16" in k:
            cp = struct.pack("<%dH" % len(k["words_u16"]), *k["words_u16"])
        else:
            cp = bytes(k["bytes"])
        inner += _chunk(k["type"], cp)
    return _chunk(d["settings_type"], bytes(inner))


def _dec_subchunk(ctype: int, payload: bytes, w: int, h: int):
    try:
        if ctype == CHUNK_PSTAMP:
            body, tail = _dec_pstamp(payload)
        elif ctype == CHUNK_COLOR_256:
            body, tail = _dec_color256(payload)
        elif ctype == CHUNK_BRUN:
            body, tail = _dec_brun(payload, w, h)
        elif ctype == CHUNK_DELTA_FLC:
            body, tail = _dec_delta(payload, h)
        else:
            raise ValueError("unknown FLC subchunk type %d" % ctype)
    except (IndexError, struct.error) as exc:
        raise ValueError("FLC subchunk %d undecodable" % ctype) from exc
    out = {"type": ctype, **body}
    # FLIC standard: chunks are padded to even length with one 0x00 byte; that pad is
    # derived by the encoder.  Anything else is preserved and flagged as non-standard.
    if tail != _std_pad(_enc_subchunk_body(out)):
        out["nonstandard_pad"] = list(tail)
    if _enc_subchunk(out) != payload:
        raise ValueError("FLC subchunk %d does not re-encode" % ctype)
    return out


def _std_pad(body: bytes) -> bytes:
    return b"\0" if len(body) & 1 else b""


def _enc_subchunk_body(c) -> bytes:
    return {CHUNK_PSTAMP: _enc_pstamp, CHUNK_COLOR_256: _enc_color256, CHUNK_BRUN: _enc_brun,
            CHUNK_DELTA_FLC: _enc_delta}[c["type"]](c)


def _enc_subchunk(c) -> bytes:
    body = _enc_subchunk_body(c)
    if "nonstandard_pad" in c:
        return body + bytes(c["nonstandard_pad"])
    return body + _std_pad(body)


# Autodesk FLC header fields that the standard fixes (zero / reserved) or that are pure
# functions of the chunk stream (frames, oframe1/oframe2) are derived on encode; a record
# whose stored value differs keeps it under header["nonstandard"] (no retail FLC needs one).
_FLC_ZERO = ("reserved0", "ext_flags", "keyframes", "totalframes", "req_memory",
             "max_regions", "transp_num")
_FRAME_HDR_ZERO = ("delay", "reserved", "width", "height")  # 0 = use header speed/size


def _flc_std(chunks, sizes, ring: bool) -> dict:
    off, offs = 0x80, []
    for c, n in zip(chunks, sizes):
        if c["type"] == FRAME_TYPE:
            offs.append(off)
        off += n
    std = {k: 0 for k in _FLC_ZERO}
    std.update(reserved1_u32=[0] * 6, reserved2_u32=[0] * 10, frames=len(offs) - ring)
    std["oframe1"], std["oframe2"] = (offs + [0, 0])[:2]
    return std


def decode_flic(data: bytes) -> dict:
    f = FLC_HEADER.unpack_from(data)
    names = ("size", "magic", "frames", "width", "height", "depth", "flags",
             "speed", "reserved0", "created", "creator", "updated", "updater",
             "aspect_x", "aspect_y", "ext_flags")
    raw = dict(zip(names, f))
    if raw["magic"] != 0xAF12 or raw["size"] != len(data):
        raise ValueError("not an FLC record")
    raw["keyframes"], raw["totalframes"], raw["req_memory"], raw["max_regions"], raw["transp_num"] = \
        struct.unpack_from("<HHIHH", data, 0x2C)
    raw["reserved1_u32"] = list(struct.unpack_from("<6I", data, 0x38))
    raw["oframe1"], raw["oframe2"] = struct.unpack_from("<II", data, 0x50)
    raw["reserved2_u32"] = list(struct.unpack_from("<10I", data, 0x58))
    w, h = raw["width"], raw["height"]
    chunks, sizes, pos = [], [], 0x80
    while pos < len(data):
        size, ctype = struct.unpack_from("<IH", data, pos)
        if size < 6 or pos + size > len(data):
            raise ValueError("bad FLC chunk")
        if ctype == FRAME_TYPE:
            n, delay, reserved, fw, fh = struct.unpack_from("<HHHHH", data, pos + 6)
            q, subs = pos + 16, []
            for _ in range(n):
                ss, st = struct.unpack_from("<IH", data, q)
                subs.append(_dec_subchunk(st, data[q + 6:q + ss], w, h))
                q += ss
            if q != pos + size:
                raise ValueError("frame subchunks do not fill frame")
            c = {"type": ctype, "chunks": subs}
            c.update({k: v for k, v in zip(_FRAME_HDR_ZERO, (delay, reserved, fw, fh)) if v})
            chunks.append(c)
        else:
            if ctype != PREFIX_TYPE:
                raise ValueError("unknown top-level FLC chunk 0x%X" % ctype)
            chunks.append({"type": ctype, **_dec_prefix(data[pos + 6:pos + size])})
        sizes.append(size)
        pos += size
    nframes = sum(c["type"] == FRAME_TYPE for c in chunks)
    hdr = {k: raw[k] for k in ("width", "height", "depth", "flags", "speed", "created",
                                "creator", "updated", "updater", "aspect_x", "aspect_y")}
    # FLC: header.frames excludes the trailing ring (loop-back) frame when one is present.
    hdr["ring_frame"] = raw["frames"] == nframes - 1
    std = _flc_std(chunks, sizes, hdr["ring_frame"])
    odd = {k: raw[k] for k in std if raw[k] != std[k]}
    if odd:
        hdr["nonstandard"] = odd
    return {"header": hdr, "chunks": chunks}


def encode_flic(d: dict) -> bytes:
    parts = []
    for c in d["chunks"]:
        if c["type"] == FRAME_TYPE:
            sub = bytearray()
            for s in c["chunks"]:
                p = _enc_subchunk(s)
                sub += struct.pack("<IH", len(p) + 6, s["type"]) + p
            parts.append(struct.pack("<IHH4H", len(sub) + 16, FRAME_TYPE, len(c["chunks"]),
                                     *(c.get(k, 0) for k in _FRAME_HDR_ZERO)) + bytes(sub))
        else:
            parts.append(_chunk(c["type"], _enc_prefix(c)))
    body = b"".join(parts)
    h = dict(d["header"])
    h.update(_flc_std(d["chunks"], [len(p) for p in parts], bool(h["ring_frame"])))
    h.update(d["header"].get("nonstandard", {}))
    head = FLC_HEADER.pack(0x80 + len(body), 0xAF12, h["frames"], h["width"], h["height"],
                           h["depth"], h["flags"], h["speed"], h["reserved0"], h["created"],
                           h["creator"], h["updated"], h["updater"], h["aspect_x"],
                           h["aspect_y"], h["ext_flags"])
    head += struct.pack("<HHIHH", h["keyframes"], h["totalframes"], h["req_memory"],
                        h["max_regions"], h["transp_num"])
    head += struct.pack("<6I", *h["reserved1_u32"]) + struct.pack("<II", h["oframe1"], h["oframe2"])
    head += struct.pack("<10I", *h["reserved2_u32"])
    return head + body


# ---------------------------------------------------------------- dispatch


def classify(data: bytes) -> str:
    if len(data) >= 0x80 and data[4:6] == b"\x12\xaf" and struct.unpack_from("<I", data)[0] == len(data):
        return "flic"
    if len(data) == 512 or (len(data) % 32 == 0 and len(data) < 512 and data[:2] == b"\0\0"):
        return "palette_rgba5551"
    if len(data) >= 0x4E and data[:2] == b"\0\0" and data[4:6] == b"\0\0" and len(data) % 4 == 0:
        return "keyed_stream"
    if len(data) >= 10 and len(data) % 2 == 0:
        return "tile_table"
    # lane 28: no untyped "raw" fallback (0 retail records reached it)
    raise ValueError("unrecognised graphics_auxiliary record")


def _split_palettes(colors):
    """A non-256 palette is split at every 16-aligned transparent colour 0 (TLUT start)."""
    if len(colors) == 256:
        return [colors]
    starts = [i for i in range(0, len(colors), 16) if colors[i] == [0, 0, 0, 0]] or [0]
    if starts[0] != 0:
        starts.insert(0, 0)
    return [colors[a:b] for a, b in zip(starts, starts[1:] + [len(colors)])]


TILE_TRAILER = 518  # palette block: u16 flags (=518 in 2/2, unread by loader), u16 colors (256), u16 tile_type (8), 256 x u16


def _dec_tile_table(data: bytes) -> dict:
    """Layout traced to the runtime loader resource_file_load (0x80017030, src/code/resource_file_load.c),
    reached for archive 1 (low_header slot 0x80000404) via resource_archive_finalize -> type-0 scene init:
      header  u16 pixel_offset, u16 width, u16 height, u16 tag; if tag != 0xFFFF the u16 words
              [6:pixel_offset] (tag included) are copied verbatim to item->header_copy.
      image   at pixel_offset: s32 bytes (= 8 + pixel bytes), u16 columns, u16 rows, u8 pixels.
              Loader: total_width = width*columns, total_height = height*rows.
      palette at image+bytes: u16 flags, u16 colors, u16 tile_type, u16 values[colors] (RGBA5551).
    tile_type is the texel depth (8 here; resource_payload_prepare maps 4->16 / 8->256 colours).
    Pixels are split into cells of columns x rows bytes (a1/26: 2 cells of 8x240 = width*height;
    a1/72: 40 cells of 8x8 while width*height = 37*2, the header_copy maps cells - consumer untraced)."""
    off, w, h = struct.unpack_from(">3H", data)
    if off < 8 or off % 2 or off + 8 + TILE_TRAILER > len(data):
        raise ValueError("bad tile-table pixel_offset")
    hcopy = list(struct.unpack_from(">%dH" % ((off - 6) // 2), data, 6))
    if hcopy[0] == 0xFFFF and len(hcopy) != 1:
        raise ValueError("tag 0xFFFF must not carry a header_copy table")
    nbytes, cols, rows = struct.unpack_from(">IHH", data, off)
    pix = off + 8
    end = off + nbytes
    if end + TILE_TRAILER != len(data):
        raise ValueError("image byte count does not reach the palette block")
    cell = cols * rows
    if not cell or (end - pix) % cell:
        raise ValueError("pixel data is not a whole number of columns x rows cells")
    cells = [[list(data[t + r * cols:t + (r + 1) * cols]) for r in range(rows)]
             for t in range(pix, end, cell)]
    flags, ncol, ttype = struct.unpack_from(">3H", data, end)
    if flags != TILE_TRAILER or ncol != 256:
        raise ValueError("tile palette must declare flags 518 / 256 colours")
    return {"width": w, "height": h, "header_copy": hcopy,
            "image": {"columns": cols, "rows": rows, "cells": cells},
            "palette": {"tile_type": ttype, "colors_rgba5551": _colors(data[end + 6:])}}


def _enc_tile_table(d) -> bytes:
    im = d["image"]
    hc = d["header_copy"]
    off = 6 + 2 * len(hc)
    out = struct.pack(">3H%dH" % len(hc), off, d["width"], d["height"], *hc)
    cols, rows = im["columns"], im["rows"]
    body = b""
    for c in im["cells"]:
        if len(c) != rows or any(len(r) != cols for r in c):
            raise ValueError("cells must be columns x rows")
        body += b"".join(bytes(r) for r in c)
    out += struct.pack(">IHH", 8 + len(body), cols, rows) + body
    pal = d["palette"]
    if len(pal["colors_rgba5551"]) != 256:
        raise ValueError("tile palette must hold 256 colours")
    return out + struct.pack(">3H", TILE_TRAILER, 256, pal["tile_type"]) + _pack_colors(pal["colors_rgba5551"])


KEYED_HDR = (("frame_count", "I"), ("event_count", "I"), ("flags", "I"), ("play_range", "I"),
             ("origin_a", "i"), ("origin_b", "i"))


# keyed_stream = replay/play recording (lane G7).  Layout (frames = header.count0, events = header.count1):
#   0x00 header (6 words), 0x18 22 x u16 slot ids, 0x44 6 x u8 params, 0x4A u16
#   A  frames x 16 bytes   per-frame state (4 x u32)
#   B  frames x object block: first `full_frames` use 26 x 8-byte entries + 32 pad bytes,
#      the rest 26 x 4-byte entries + 16 pad bytes (pad = 0xAA fill except in a9/44)
#   C  frames x (26 u8 per-object bytes + 4 pad bytes)
#   D  frames x u8
#   E  events x 28 bytes: s32 a, s32 b, u32 c, u32 pad, u32 d, u16 e, u16 pad,
#      u16 frame_count, u16 start_frame (segments tile [play_range>>16, play_range&0xFFFF]; last has count 0)
KS_OBJECTS = 26
KS_EVENT = ">iiIIIHHHH"
KS_EVENT_NAMES = ("a", "b", "c", "pad0", "d", "e", "pad1", "frame_count", "start_frame")


def _ks_pad(b: bytes):
    # Non-0xAA pads (live only in replay a9 #44, stale RAM) are stored verbatim and
    # counted by keyed_pad_residue_bytes / residue_bytes (lane 28) and by
    # madden_replay's runtime residue hook.
    return None if b == b"\xaa" * len(b) else list(b)


def _ks_unpad(p, n: int) -> bytes:
    if p is None:
        return b"\xaa" * n
    if len(p) != n or any(not 0 <= v <= 255 for v in p):
        raise ValueError("pad length mismatch")
    return bytes(p)


def _dec_keyed(data: bytes) -> dict:
    h = struct.unpack_from(">IIIIii", data)
    frames, events = h[0], h[1]
    fixed = 0x4C + frames * (16 + 120 + 30 + 1) + events * 28
    extra = len(data) - fixed
    if extra < 0 or extra % 120 or extra // 120 > frames:
        raise ValueError("keyed_stream size does not fit frame/event counts")
    full = extra // 120
    out = {"header": dict(zip([n for n, _ in KEYED_HDR], h)),
           "slot_ids": list(struct.unpack_from(">22H", data, 0x18)),
           "param_u8": list(data[0x44:0x4A]), "param_u16": struct.unpack_from(">H", data, 0x4A)[0],
           "full_frames": full}
    o = 0x4C
    out["frame_state"] = [list(struct.unpack_from(">4I", data, o + 16 * i)) for i in range(frames)]
    o += 16 * frames
    blocks = []
    for i in range(frames):
        if i < full:
            ent = [list(struct.unpack_from(">II", data, o + 8 * k)) for k in range(KS_OBJECTS)]
            o += 8 * KS_OBJECTS
            pad = _ks_pad(data[o:o + 32]); o += 32
        else:
            ent = list(struct.unpack_from(">%dI" % KS_OBJECTS, data, o))
            o += 4 * KS_OBJECTS
            pad = _ks_pad(data[o:o + 16]); o += 16
        b = {"objects": ent}
        if pad is not None:
            b["pad"] = pad
        blocks.append(b)
    out["object_frames"] = blocks
    rows = []
    for i in range(frames):
        r = {"objects": list(data[o:o + KS_OBJECTS])}
        p = _ks_pad(data[o + KS_OBJECTS:o + KS_OBJECTS + 4])
        if p is not None:
            r["pad"] = p
        rows.append(r)
        o += KS_OBJECTS + 4
    out["object_bytes"] = rows
    out["frame_bytes"] = list(data[o:o + frames]); o += frames
    out["events"] = [dict(zip(KS_EVENT_NAMES, struct.unpack_from(KS_EVENT, data, o + 28 * i))) for i in range(events)]
    return out


def _enc_keyed(d) -> bytes:
    h = dict(d["header"])
    frames = len(d["frame_state"])
    h["frame_count"], h["event_count"] = frames, len(d["events"])
    out = bytearray(struct.pack(">IIIIii", *[h[n] for n, _ in KEYED_HDR]))
    out += struct.pack(">22H", *d["slot_ids"]) + bytes(d["param_u8"]) + struct.pack(">H", d["param_u16"])
    for s in d["frame_state"]:
        out += struct.pack(">4I", *s)
    if len(d["object_frames"]) != frames or len(d["object_bytes"]) != frames or len(d["frame_bytes"]) != frames:
        raise ValueError("keyed_stream per-frame section lengths differ")
    for i, b in enumerate(d["object_frames"]):
        if i < d["full_frames"]:
            for e in b["objects"]:
                out += struct.pack(">II", *e)
            out += _ks_unpad(b.get("pad"), 32)
        else:
            out += struct.pack(">%dI" % KS_OBJECTS, *b["objects"])
            out += _ks_unpad(b.get("pad"), 16)
    for r in d["object_bytes"]:
        out += bytes(r["objects"]) + _ks_unpad(r.get("pad"), 4)
    out += bytes(d["frame_bytes"])
    for e in d["events"]:
        out += struct.pack(KS_EVENT, *[e[n] for n in KS_EVENT_NAMES])
    return bytes(out)


def decode(data: bytes) -> dict:
    kind = classify(data)
    out: dict = {"format": JSON_FORMAT, "subtype": kind}
    if kind == "flic":
        out.update(decode_flic(data))
    elif kind == "palette_rgba5551":
        out["palettes"] = _split_palettes(_colors(data))
    elif kind == "keyed_stream":
        out.update(_dec_keyed(data))
    elif kind == "tile_table":
        out.update(_dec_tile_table(data))
    else:
        raise ValueError("unrecognised graphics_auxiliary record")
    if encode(out) != data:
        raise AssertionError("round trip failed for subtype %s" % kind)
    return out


def encode(d: dict) -> bytes:
    kind = d["subtype"]
    if kind == "flic":
        return encode_flic(d)
    if kind == "palette_rgba5551":
        colors = [c for pal in d["palettes"] for c in pal]
        if not 0 < len(colors) <= 256 or len(colors) % 16:
            raise ValueError("palette must have 16..256 colours (multiple of 16)")
        return _pack_colors(colors)
    if kind == "keyed_stream":
        return _enc_keyed(d)
    if kind == "tile_table":
        return _enc_tile_table(d)
    raise ValueError("unknown subtype %r" % kind)


def iter_family(root: Path):
    m = json.loads((root / "manifest.json").read_text())
    entries = m["entries"] if isinstance(m, dict) else m
    for e in entries:
        if e.get("kind") == "graphics_auxiliary" and e["archive"] in (1, 9):
            yield e, (root / e["path"]).read_bytes()


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--root", default="build/us/extracted_records")
    ap.add_argument("--dump", help="write JSON for one record path")
    args = ap.parse_args(argv)
    if args.dump:
        print(json.dumps(decode(Path(args.dump).read_bytes())))
        return 0
    counts: dict = {}
    ok = total = 0
    for e, data in iter_family(Path(args.root)):
        total += 1
        d = json.loads(json.dumps(decode(data)))
        good = encode(d) == data
        ok += good
        counts[d["subtype"]] = counts.get(d["subtype"], 0) + 1
    print(json.dumps({"byte_exact": ok, "total": total, "subtypes": counts}))
    return 0 if ok == total else 1


if __name__ == "__main__":
    sys.exit(main())


_HDR_FIELD_BYTES = {"reserved0": 2, "ext_flags": 2, "keyframes": 2, "totalframes": 2,
                    "req_memory": 4, "max_regions": 2, "transp_num": 2, "frames": 2,
                    "oframe1": 4, "oframe2": 4}


def flc_residue_bytes(d: dict) -> int:
    """Non-standard FLC bytes (stale leaf pads + header fields off the FLC standard)."""
    n = 0
    for k, v in d["header"].get("nonstandard", {}).items():
        n += 4 * len(v) if isinstance(v, list) else _HDR_FIELD_BYTES[k]
    for c in d["chunks"]:
        for sc in c.get("chunks", []) if c["type"] == FRAME_TYPE else []:
            n += len(sc.get("nonstandard_pad", []))
    return n


def keyed_pad_residue_bytes(d: dict) -> int:
    """Stored (non-0xAA) keyed_stream pad bytes: verbatim, zero semantic credit."""
    return sum(len(b.get("pad") or []) for b in d.get("object_frames", []) + d.get("object_bytes", []))


def residue_bytes(data: bytes) -> int:
    """Registered residue hook: retail archive 1 #142 and archive 9 #11-#26 all report 0.
    keyed_stream non-default pads are counted too (lane 28; a9 #44 only, via replay)."""
    d = decode(data)
    if d.get("subtype") == "flic":
        return flc_residue_bytes(d)
    if d.get("subtype") == "keyed_stream":
        return keyed_pad_residue_bytes(d)
    return 0


def _flc_derived_bytes(d: dict) -> int:
    """Count whole bytes regenerated by the FLC encoder."""
    header_residue = 0
    for key, value in d["header"].get("nonstandard", {}).items():
        header_residue += 4 * len(value) if isinstance(value, list) else _HDR_FIELD_BYTES[key]
    derived = 96 - header_residue
    for chunk in d["chunks"]:
        derived += 4
        if chunk["type"] == FRAME_TYPE:
            derived += 2
            derived += 2 * sum(key not in chunk for key in _FRAME_HDR_ZERO)
            for sub in chunk["chunks"]:
                derived += 4
                body = _enc_subchunk_body(sub)
                if "nonstandard_pad" not in sub:
                    derived += len(_std_pad(body))
                if sub["type"] == CHUNK_PSTAMP:
                    derived += 4
                elif sub["type"] == CHUNK_COLOR_256:
                    derived += 2
                    derived += sum("count_byte" not in packet for packet in sub["packets"])
                elif sub["type"] == CHUNK_BRUN:
                    derived += sum("count_byte" not in line for line in sub["lines"])
                elif sub["type"] == CHUNK_DELTA_FLC:
                    derived += 2 + 2 * len(sub["lines"])
        else:
            derived += 4 + 4 * len(chunk["children"])
    return derived


def account(data: bytes) -> dict:
    """Explicit three-way accounting for every archive-1 gfxaux record."""
    doc = decode(data)
    if encode(doc) != data:
        raise ValueError("graphics_auxiliary record does not round-trip")
    subtype = doc["subtype"]
    residue = residue_bytes(data)
    if subtype == "palette_rgba5551":
        derived = 0
    elif subtype == "tile_table":
        derived = 10
    elif subtype == "flic":
        derived = _flc_derived_bytes(doc)
    elif subtype == "keyed_stream":
        derived = 0
    else:
        raise ValueError(f"unsupported gfxaux-a subtype {subtype!r}")
    if derived + residue > len(data):
        raise ValueError("graphics_auxiliary accounting exceeds record size")
    return {"semantic": len(data) - derived - residue,
            "derived": derived, "residue": residue}

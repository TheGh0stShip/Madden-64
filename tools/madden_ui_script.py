#!/usr/bin/env python3
"""Archive 4 #43/#44 UI display-script banks (round4 lanes Q43a/Q43b/Q44a/Q44b/R7/R10).

Container: resource_context_reset (src/code/resource_context_reset.c) sets
D_8006928C.base; every consumer resolves descriptor d (= 8 * segment index, low 2 bits
flags) as base + *(u32 *)(base + (d & 0xFFFC)): func_8001B02C
(relative_pointer_resolve.c:5-7), resource_buffers_update.c:67, resource_context_load.c:55,
resource_node_configure.c:35.  BE (offset, size) pairs; segments are contiguous and the
size word has no reader, so both words are derived on encode.

Script: 4-byte header (no runtime reader: ui_resource_render.c:131 and
ui_layout_render.c:31 start at +4; lane R7 checked all resolver call sites), then ops
until 0xFF.  The header is [2, 0, op_count & 0xFF, 0] in 252/259 scripts and is derived;
the 7 exceptions (#43 seg 0/8, #44 seg 0/33-36) have no derivation.  Round 6 lane 13:
those bytes are authored header values ([2,0,1,1], [2,0,10,0] over 9 ops, [2,0,0,2],
[2,4,0,0], [2,0,0,1], [2,1,0,0]); nothing proves them stale tool/runtime memory (they
are small structured values, not leaked heap/stack bytes), so per policy they are SOURCE:
carried as ``header_authored`` ([byte index, value] where != derived), not residue.
Re-checked: no src reader of script+0..3 (only ui_resource_render/ui_layout_render,
both start at +4).
Ops: ui_text_block_render (0x8001CA8C), ui_resource_render.c:149-325 shading and
model ops, stream_word24_read.c colour keeps (0x40 colour 0, 0x20 colours 1-3),
layout_coordinates_build.c point order.  Kinds 10-12/26-28 are rejected: the
ui_layout_render counting pass has no case for them (R10).  Model-op bits 0x60 are
unread and 0 in every retail op (enforced).
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

# kind (c & 0x1F, kinds 16-31 = same shading with 4 explicit points) -> (name, n_colors)
# per-vertex color assignment in ui_resource_render.c (vtx[3]=TL, [7]=TR, [11]=BL, [15]=BR)
SHADES = {
    0: ("flat", 1),                      # all 4 = c0 opaque
    1: ("fade_down", 2),                 # TL,TR = c0 opaque; BL,BR = c1 alpha 0
    2: ("fade_right", 2),                # TL,BL = c0 opaque; TR,BR = c1 alpha 0
    3: ("fade_left_partial", 2),         # TR,BR = c0 opaque; BL = c1 alpha 0; TL never written
    4: ("fade_up", 2),                   # BL,BR = c0 opaque; TL,TR = c1 alpha 0
    5: ("flat_half", 1),                 # all = (c0>>1)&0x7F7F7F7F | 0x80 (half intensity, alpha 0x80)
    6: ("gradient_vertical", 2),         # TL,TR = c0; BL,BR = c1, both opaque
    7: ("gradient_horizontal", 2),       # TL,BL = c0; TR,BR = c1, both opaque
    8: ("gradient_horizontal_b", 2),     # identical code path to 7
    9: ("gradient_vertical_b", 2),       # identical code path to 6
    13: ("corners", 4),                  # TL=c0,TR=c1,BL=c2,BR=c3 opaque
}
SHADE_ID = {v[0]: k for k, v in SHADES.items()}
TEXT_SRC = {0: "inline", 4: "global_string", 8: "resource_string"}  # 0xC: interpreter never advances
TEXT_SRC_ID = {v: k for k, v in TEXT_SRC.items()}
ALIGN = {0: "left", 1: "center", 2: "right", 3: "left_alt"}  # 3 falls through the switch = left
ALIGN_ID = {v: k for k, v in ALIGN.items()}


def _s16(b, p):
    return struct.unpack_from("<h", b, p)[0]


def decode_script(seg: bytes) -> dict:
    p, ops = 4, []
    while seg[p] != 0xFF:
        c = seg[p]
        p += 1
        if c & 0x80:  # ui_text_block_render
            op = {"op": "text", "align": ALIGN[(c >> 5) & 3], "source": TEXT_SRC[c & 0xC],
                  "palette_slot": c & 3}  # D_800692A0[c&3] (or D_80069298.tbl) -> TextParams.pal
            if c & 0x10:
                op["color_index"] = seg[p]  # func_80017CA4(obj, color)
                p += 1
            op["x"], op["y_bottom"] = _s16(seg, p), _s16(seg, p + 2)  # y -= text height
            p += 4
            if c & 0xC == 0:
                n = seg[p]
                op["text"] = seg[p + 1:p + 1 + n].decode("latin-1")
                p += 1 + n
            elif c & 0xC in (4, 8):
                op["string_index"] = seg[p] + 1  # runtime uses (u8)(byte + 1)
                p += 1
            else:
                raise ValueError("text source 0xC")
            ops.append(op)
            continue
        k = c & 0x1F
        # bits 0x40/0x20 are tested only by the color readers. On model ops they are unread.
        if k in (15, 30):
            if c & 0x60:
                raise ValueError("model op bits 0x60 are unread and 0 in retail")
            op = {"op": "model" if k == 15 else "model_slot",
                  "x": _s16(seg, p), "y": _s16(seg, p + 2), "model_index": seg[p + 4]}
            p += 5
            if k == 30:  # D_800784EC[slot].height then .width
                op["height"], op["width"] = _s16(seg, p), _s16(seg, p + 2)
                p += 4
            ops.append(op)
            continue
        if k & 0xF not in SHADES:
            raise ValueError(f"kind {k}")
        name, ncol = SHADES[k & 0xF]
        op = {"op": "quad" if c & 0x10 else "rect", "shade": name}
        if c & 0x40:
            op["keep_color0"] = True
        if c & 0x20:
            op["keep_colors_1_3"] = True
        cols = []
        for i in range(ncol):
            if (i == 0 and c & 0x40) or (i > 0 and c & 0x20):
                continue
            cols.append(list(seg[p:p + 3]))
            p += 3
        op["colors"] = cols
        npt = 4 if c & 0x10 else 2
        op["points"] = [[_s16(seg, p + 4 * j), _s16(seg, p + 4 * j + 2)] for j in range(npt)]
        p += 4 * npt
        ops.append(op)
    if p + 1 != len(seg):
        raise ValueError("trailing bytes after 0xFF")
    out = {"ops": ops}
    want = _header(len(ops))
    over = [[i, seg[i]] for i in range(4) if seg[i] != want[i]]
    if over:
        out["header_authored"] = over  # [byte index, value] where != derived
    return out


def _header(n_ops: int) -> list[int]:
    return [2, 0, n_ops & 0xFF, 0]


def encode_script(o: dict) -> bytes:
    hdr = _header(len(o["ops"]))
    over = o.get("header_authored")
    if over is not None:
        if not over:
            raise ValueError("empty header_authored; omit it")
        last = -1
        for i, v in over:
            if not last < i < 4 or not 0 <= v < 256 or v == hdr[i]:
                raise ValueError("header_authored: increasing index 0..3, "
                                 "byte value differing from the derived header")
            last = i
            hdr[i] = v
    out = bytearray(hdr)
    for op in o["ops"]:
        t = op["op"]
        if t == "text":
            if not 0 <= op["palette_slot"] < 4:
                raise ValueError("palette_slot is 2 bits")
            c = 0x80 | ALIGN_ID[op["align"]] << 5 | TEXT_SRC_ID[op["source"]] | op["palette_slot"]
            c |= 0x10 if "color_index" in op else 0
            out.append(c)
            if "color_index" in op:
                out.append(op["color_index"])
            out += struct.pack("<hh", op["x"], op["y_bottom"])
            if op["source"] == "inline":
                b = op["text"].encode("latin-1")
                if len(b) > 255:
                    raise ValueError("inline text longer than 255 bytes")
                out += bytes([len(b)]) + b
            else:
                if not 1 <= op["string_index"] <= 256:
                    raise ValueError("string_index is stored byte + 1 (1..256)")
                out.append(op["string_index"] - 1)
        elif t in ("model", "model_slot"):
            out.append(15 if t == "model" else 30)
            out += struct.pack("<hhB", op["x"], op["y"], op["model_index"])
            if t == "model_slot":
                out += struct.pack("<hh", op["height"], op["width"])
        else:
            c = SHADE_ID[op["shade"]] | (0x10 if t == "quad" else 0)
            c |= 0x40 if op.get("keep_color0") else 0
            c |= 0x20 if op.get("keep_colors_1_3") else 0
            ncol = SHADES[SHADE_ID[op["shade"]]][1]
            want = sum(1 for i in range(ncol)
                       if not ((i == 0 and c & 0x40) or (i > 0 and c & 0x20)))
            if len(op["colors"]) != want or any(len(col) != 3 for col in op["colors"]):
                raise ValueError(f"{op['shade']} takes {want} RGB colours here")
            if len(op["points"]) != (4 if t == "quad" else 2):
                raise ValueError("rect takes 2 points, quad 4")
            out.append(c)
            for col in op["colors"]:
                out += bytes(col)
            for x, y in op["points"]:
                out += struct.pack("<hh", x, y)
    out.append(0xFF)
    return bytes(out)


JSON_FORMAT = "madden64.a4_ui_script_bank.v4"


def unread_residue_bytes(data: bytes) -> int:
    """Proven stale tool/runtime memory: none (round 6 lane 13).  The 13 exceptional
    header bytes are authored values (SOURCE, ``header_authored``); the four 16-byte
    all-zero segments of #43 (39-42) are encoder placeholder entries -- uniform zero fill,
    derived from ``zero_fill`` (their authored length) -- i.e. structure, not leaked memory.
    Kept as the registered residue hook so a future proven-stale field is counted here."""
    decode(data)  # validates
    return 0


def decode(data: bytes) -> dict:
    try:
        return _decode(data)
    except (KeyError, IndexError, struct.error, UnicodeError) as exc:
        raise ValueError(f"malformed UI script bank: {exc!r}") from exc


def _decode(data: bytes) -> dict:
    n = struct.unpack_from(">I", data)[0] // 8
    p, segs = 8 * n, []
    for i in range(n):
        off, size = struct.unpack_from(">II", data, 8 * i)
        if off != p:
            raise ValueError("non-contiguous segment")
        seg = data[off:off + size]
        p = off + size
        if not any(seg):
            # segments 39-42: 16 zero bytes. Not an empty script: both interpreters
            # (ui_resource_render.c:138/147, ui_layout_render.c:32-34) start at +4 and stop only
            # on 0xFF; byte +4 = 0x00 would run a kind-0 flat op (1+3+8 bytes) and continue at
            # +16, past the segment end, so they are never interpreted as scripts.  Their bytes are
            # uniform zero placeholder fill (derived structure); only the length is source.
            segs.append({"descriptor": 8 * i, "zero_fill": size})
        else:
            segs.append({"descriptor": 8 * i, **decode_script(seg)})
    if p != len(data):
        raise ValueError("tail")
    return {"format": JSON_FORMAT, "segments": segs}


def encode(doc: dict) -> bytes:
    if doc.get("format") != JSON_FORMAT:
        raise ValueError("not a UI script bank document")
    for i, s in enumerate(doc["segments"]):
        if s.get("descriptor", 8 * i) != 8 * i:
            raise ValueError("descriptor is derived (8 * segment index)")
    for s in doc["segments"]:
        if "zero_fill" in s and (type(s["zero_fill"]) is not int or s["zero_fill"] < 0):
            raise ValueError("zero_fill is a non-negative byte length")
    bodies = [bytes(s["zero_fill"]) if "zero_fill" in s else encode_script(s) for s in doc["segments"]]
    p, table = 8 * len(bodies), bytearray()
    for b in bodies:
        table += struct.pack(">II", p, len(b))
        p += len(b)
    return bytes(table) + b"".join(bodies)


def derived_positions(data: bytes) -> list[int]:
    """Bytes encode() regenerates: the (offset, size) table, each script's 0xFF
    terminator and every zero_fill placeholder byte.  Script header bytes are NOT counted:
    a header byte that differs from [2,0,n,0] is carried as ``header_authored``, so a
    mutation is preserved rather than rejected/regenerated (semantic by construction).
    Inline-text length bytes are likewise reparsed, not rejected, so they stay semantic."""
    doc = decode(data)
    out = list(range(8 * len(doc["segments"])))
    for i, seg in enumerate(doc["segments"]):
        off, size = struct.unpack_from(">II", data, 8 * i)
        if "zero_fill" in seg:
            out += range(off, off + size)
        else:
            out.append(off + size - 1)
    return out


def account(data: bytes) -> dict:
    """Byte accounting (lane 29): decode, exact re-encode, residue = unread_residue_bytes (0)."""
    if encode(decode(data)) != data:
        raise ValueError("UI script bank does not round-trip")
    residue = unread_residue_bytes(data)
    derived = len(derived_positions(data))
    return {"semantic": len(data) - derived - residue, "derived": derived, "residue": residue}

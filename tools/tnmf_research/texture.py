#!/usr/bin/env python3
"""Lane T4: embedded texture / TLUT blocks inside TNMF model records.

Texture blocks are discovered by walking the record's display list (word at
header +0x08 is the DL offset; the DL is F3DEX v1 and the top-level list ends
at the first G_ENDDL 0xB8).  Every G_SETTIMG (0xFD) whose address uses
segment 1 points inside the record: file offset = u32 header[+0x0C] (the DL
end / data-section base) + segment offset.  The following
G_LOADBLOCK (0xF3) / G_LOADTLUT (0xF0) gives the block size; the next
G_SETTILE (0xF5, tile != 7) and G_SETTILESIZE (0xF2) give the render format
and dimensions.

decode_record() -> JSON-able dict with per-block structured pixels:
  * palette blocks: list of RGBA5551 u16 entries
  * texel blocks:   rows of CI4/CI8 indices (or raw u16/u8 texels for other
    formats), width/height from the render tile
encode_record(doc, base) splices the re-encoded blocks back into `base`.
"""

from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

FMT_NAMES = {0: "RGBA", 1: "YUV", 2: "CI", 3: "IA", 4: "I"}
SIZ_BITS = {0: 4, 1: 8, 2: 16, 3: 32}
SEG_SELF = 1


def _u32(d, o):
    return struct.unpack_from(">I", d, o)[0]


def walk_texture_loads(data: bytes) -> list[dict]:
    """Return every texture/TLUT load in DL order (all segments)."""
    pos = _u32(data, 8)
    loads = []
    img = None
    pending = None  # last load awaiting its render tile
    tlut_mode = 0   # othermode_h G_MDSFT_TEXTLUT (shift 14, 2 bits)
    tile = {}       # current render-tile state (inherited by bare loads)
    while pos + 8 <= len(data):
        w0, w1 = struct.unpack_from(">II", data, pos)
        op = w0 >> 24
        if op == 0xB8:
            break
        if op == 0xBA and ((w0 >> 8) & 0xFF) == 14:
            tlut_mode = (w1 >> 14) & 3
        elif op == 0xFD:
            img = {"fmt": (w0 >> 21) & 7, "siz": (w0 >> 19) & 3,
                   "img_width": (w0 & 0xFFF) + 1, "addr": w1, "dl_offset": pos}
        elif op in (0xF3, 0xF0, 0xF4) and img is not None:
            if op == 0xF3:
                texels = ((w1 >> 12) & 0xFFF) + 1
                size = texels * SIZ_BITS[img["siz"]] // 8
                kind = "texels"
            elif op == 0xF0:
                size = (((w1 >> 14) & 0x3FF) + 1) * 2
                kind = "tlut"
            else:  # LOADTILE: rectangle of a wider image
                uls, ult = (w0 >> 12) & 0xFFF, w0 & 0xFFF
                lrs, lrt = (w1 >> 12) & 0xFFF, w1 & 0xFFF
                w = (lrs >> 2) - (uls >> 2) + 1
                hgt = (lrt >> 2) - (ult >> 2) + 1
                size = None
                kind = "tile"
                img = dict(img, rect=((uls >> 2), (ult >> 2), w, hgt))
            pending = dict(img, kind=kind, size=size, load_offset=pos,
                           tlut_mode=tlut_mode, inherited=dict(tile))
            loads.append(pending)
        elif op == 0xF5 and ((w1 >> 24) & 7) != 7:
            tile = {"tile_fmt": (w0 >> 21) & 7, "tile_siz": (w0 >> 19) & 3,
                    "tile_line": (w0 >> 9) & 0x1FF,
                    "tile_palette": (w1 >> 20) & 0xF}
            if pending is not None:
                for k, v in tile.items():
                    pending.setdefault(k, v)
        elif op == 0xF2 and ((w1 >> 24) & 7) != 7:
            tile["width"] = (((w1 >> 12) & 0xFFF) >> 2) + 1
            tile["height"] = ((w1 & 0xFFF) >> 2) + 1
            if pending is not None and "tile_fmt" in pending:
                pending.setdefault("width", tile["width"])
                pending.setdefault("height", tile["height"])
                pending = None
        elif op in (0x04, 0xBF, 0xB1) and pending is not None:
            pending = None  # drawing with a bare load: tile state reused
        pos += 8
    for ld in loads:
        inh = ld.pop("inherited")
        if "tile_fmt" not in ld:
            ld.update(inh)
            ld["tile_inherited"] = True
    return loads


def find_blocks(data: bytes) -> list[dict]:
    """Unique segment-1 (in-record) blocks, sorted by offset."""
    by_off: dict[int, dict] = {}
    for ld in walk_texture_loads(data):
        if ld["addr"] >> 24 != SEG_SELF:
            continue
        seg_off = ld["addr"] & 0xFFFFFF
        off = _u32(data, 0x0C) + seg_off  # segment 1 base = header +0x0C
        if ld["kind"] == "tile":
            # full image covering the rectangle; height from rect bottom
            x, y, w, h = ld["rect"]
            bits = SIZ_BITS[ld["siz"]]
            ld = dict(ld, size=ld["img_width"] * (y + h) * bits // 8)
        cur = by_off.get(off)
        if cur is None or ld["size"] > cur["size"]:
            by_off[off] = dict(ld, offset=off, segment_offset=seg_off)
    return [by_off[k] for k in sorted(by_off)]


def _unpack(raw: bytes, bits: int) -> list[int]:
    if bits == 4:
        out = []
        for b in raw:
            out += (b >> 4, b & 15)
        return out
    if bits == 8:
        return list(raw)
    if bits == 16:
        return list(struct.unpack(f">{len(raw)//2}H", raw))
    return list(struct.unpack(f">{len(raw)//4}I", raw))


def _pack(vals: list[int], bits: int) -> bytes:
    if bits == 4:
        return bytes((vals[i] << 4) | vals[i + 1] for i in range(0, len(vals), 2))
    if bits == 8:
        return bytes(vals)
    if bits == 16:
        return struct.pack(f">{len(vals)}H", *vals)
    return struct.pack(f">{len(vals)}I", *vals)


def decode_block(data: bytes, blk: dict) -> dict:
    raw = data[blk["offset"]:blk["offset"] + blk["size"]]
    if len(raw) != blk["size"]:
        raise ValueError("block runs past end of record")
    if blk["kind"] == "tlut":
        return {"kind": "palette", "offset": blk["offset"], "format": "RGBA5551",
                "colors": _unpack(raw, 16)}
    fmt = blk.get("tile_fmt", blk["fmt"])
    siz = blk.get("tile_siz", blk["siz"])
    bits = SIZ_BITS[siz]
    vals = _unpack(raw, bits)
    out = {"kind": "texels", "offset": blk["offset"],
           "format": f"{FMT_NAMES.get(fmt, fmt)}{bits}"}
    # row width: render tile width when it tiles the block exactly, else the
    # TMEM line stride, else the SETTIMG width.
    width = None
    w, h = blk.get("width"), blk.get("height")
    if w and h and w * h == len(vals):
        width = w
    elif blk.get("tile_line"):
        lw = blk["tile_line"] * 64 // bits
        if lw and len(vals) % lw == 0:
            width = lw
    if width is None:
        width = len(vals)
    out["width"] = width
    out["rows"] = [vals[i:i + width] for i in range(0, len(vals), width)]
    out["indexed"] = fmt == 2 or (blk.get("tlut_mode", 0) and bits <= 8)
    if out["indexed"]:
        out["palette_bank"] = blk.get("tile_palette", 0)
    return out


def encode_block(doc: dict) -> bytes:
    if doc["kind"] == "palette":
        return _pack(doc["colors"], 16)
    bits = int("".join(ch for ch in doc["format"] if ch.isdigit()))
    vals = [v for row in doc["rows"] for v in row]
    lim = 1 << bits
    if any(not 0 <= v < lim for v in vals):
        raise ValueError("texel value out of range")
    return _pack(vals, bits)


def decode_record(data: bytes) -> dict:
    blocks = find_blocks(data)
    out = []
    covered_end = -1
    for b in blocks:
        if b["offset"] < covered_end:
            # overlapping reference (same bytes reached via another load);
            # keep it as an alias so encode does not double-write
            out.append({"kind": "alias", "offset": b["offset"], "size": b["size"]})
            continue
        out.append(decode_block(data, b))
        covered_end = b["offset"] + b["size"]
    tex_start = blocks[0]["offset"] if blocks else len(data)
    tex_end = covered_end if blocks else len(data)
    return {"format": "madden64-tnmf-textures/v1", "segment1_base": _u32(data, 0x0C),
            "texture_region": [tex_start, tex_end], "blocks": out}


def encode_record(doc: dict, base: bytes) -> bytes:
    buf = bytearray(base)
    for b in doc["blocks"]:
        if b["kind"] == "alias":
            continue
        raw = encode_block(b)
        buf[b["offset"]:b["offset"] + len(raw)] = raw
    return bytes(buf)


def _verify(root: Path) -> int:
    man = json.loads((root / "manifest.json").read_text())
    ents = [e for e in man["entries"] if e["kind"] == "tnmf_model"]
    ok = nblk = npal = ntex = alias = 0
    with_tex = tail_ok = 0
    for e in ents:
        data = (root / e["path"]).read_bytes()
        doc = decode_record(data)
        doc = json.loads(json.dumps(doc))
        # encode onto a zeroed copy of the block ranges to prove the JSON
        # carries every block byte
        blank = bytearray(data)
        for b in doc["blocks"]:
            if b["kind"] != "alias":
                n = len(encode_block(b))
                blank[b["offset"]:b["offset"] + n] = bytes(n)
        if encode_record(doc, bytes(blank)) == data:
            ok += 1
        else:
            print("MISMATCH", e["path"], file=sys.stderr)
        with_tex += bool(doc["blocks"])
        if doc["blocks"]:
            tail_ok += doc["texture_region"][1] == len(data)
        for b in doc["blocks"]:
            nblk += 1
            npal += b["kind"] == "palette"
            ntex += b["kind"] == "texels"
            alias += b["kind"] == "alias"
    print(f"{ok}/{len(ents)} records byte-exact; {with_tex} with in-record "
          f"blocks; {tail_ok} texture regions gapless to EOF; {nblk} blocks ({ntex} texel, {npal} palette, {alias} alias)")
    return 0 if ok == len(ents) else 1


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    v = sub.add_parser("verify")
    v.add_argument("root", type=Path, nargs="?",
                   default=Path("build/us/extracted_records"))
    d = sub.add_parser("decode")
    d.add_argument("record", type=Path)
    d.add_argument("output", type=Path)
    en = sub.add_parser("encode")
    en.add_argument("json", type=Path)
    en.add_argument("base", type=Path)
    en.add_argument("output", type=Path)
    a = ap.parse_args(argv)
    if a.cmd == "verify":
        return _verify(a.root)
    if a.cmd == "decode":
        a.output.write_text(json.dumps(decode_record(a.record.read_bytes())))
        return 0
    a.output.write_bytes(encode_record(json.loads(a.json.read_text()),
                                       a.base.read_bytes()))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

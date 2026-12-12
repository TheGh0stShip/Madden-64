#!/usr/bin/env python3
"""Decode and encode archive-5 "gameplay_table" records (4bpp bitmap fonts).

The manifest kind is historical: both retail records are little-endian 4bpp
bitmap fonts. The layout follows the consumer code (see docs/asset_lanes/P3.md):

  loader   src/code/render_state_consume.c:44-100 (every u16 byte-swapped by
           func_80016C24, src/code/swap_s16.c -> data is little-endian)
  renderer src/code/resource_stream_decode.c:79-114
  metrics  src/code/func_80016A24.c:31, kerning resource_stream_process.c:17

  0x000 u16 magic (0xA501)        swapped then discarded
  0x002 u16 glyph_count           slot+0x02; glyphs in strip, glyph 0 = '!'
  0x004 u16 proportional          slot+0x04; 1 => advance[ch], else advance[' ']
  0x006 u16 glyph_height          slot+0x06; rows drawn
  0x008 u16 cell_width            slot+0x08; pixels per glyph cell
  0x00A u16 copied_0a          slot+0x0A; copied (also by resource_archive_update.c:35),
                                never read by any renderer (retail = 1)
  0x00C u16 advance[96]           slot+0x0C; chars 0x20..0x7F
  0x0CC .. EOF is an embedded, unmodified Sony PlayStation TIM image (the
        game is a PSX port; the N64 loader skips/discards every TIM header word):
  0x0CC u32 TIM id = 0x10           derived constant (validated)
  0x0D0 u32 TIM flags = 8           derived: bits0-2 PMODE=0 (4bpp), bit3 CF=1,
                                    bits4-31 reserved = 0 (validated)
  0x0D4 CLUT block: u32 bnum (0x20C; loader adds it to reach 0x2E0),
        u16 clut_vram_x, clut_vram_y  PSX VRAM placement (retail 0,480; never read
                                      on N64 -- authored data, kept as named fields)
        u16 W = 256, u16 H = 1        derived: 16 palettes x 16 colours, one row
        then at 0x0E0 256 x u16 xBGR1555 (r = bits 0-4); loader palette = src+10 words.
        Bit 15 is the PSX STP bit. It is DERIVED, not stored: PSX treats 0x0000
        as transparent, so opaque black is written 0x8000. Rule: STP = 1 iff the
        colour is black and not index 0 of its palette (index 0 = transparent;
        the N64 loader independently forces alpha 0 for index 0). Holds for
        512/512 retail colours; non-conforming input is rejected.
  0x2E0 TIM pixel block: u32 bnum (= 12 + stride*h; derived, validated),
        u16 image_vram_x, image_vram_y (retail 0,0; never read on N64),
        u16 W = width_words (= stride/2), u16 H = height; pixels at 0x2EC
        (= slot data_end). Row stride = glyph_count*cell_width/2 bytes;
        glyph g occupies bytes g*cell_width/2.. of each row; low nibble = left.
        The renderer clamps draw width to min(advance[ch], cell_width).
"""

from __future__ import annotations

import argparse
import json
import struct
from dataclasses import dataclass
from pathlib import Path

JSON_FORMAT = "madden64-font/v4"
MAGIC = 0xA501
FIRST_ADVANCE_CHAR = 0x20
FIRST_GLYPH_CHAR = 0x21
ADVANCE_COUNT = 96
PALETTE_BLOCK_OFFSET = 0x0D4
PALETTE_BLOCK_SIZE = 0x20C
PALETTE_OFFSET = 0x0E0
IMAGE_OFFSET = PALETTE_BLOCK_OFFSET + PALETTE_BLOCK_SIZE  # 0x2E0
IMAGE_HEADER = 12
TIM_ID = 0x10
TIM_FLAGS_4BPP_CLUT = 8
TIM_FLAG_PMODE_MASK = 0x7   # 0=4bpp 1=8bpp 2=15bpp 3=24bpp 4=mixed
TIM_FLAG_CF = 0x8           # CLUT block present
TIM_PMODE_4BPP = 0


def tim_flags(pmode: int, clut_present: bool) -> int:
    """Pack the standard PSX TIM flags word (bits 4..31 reserved = 0)."""
    return (pmode & TIM_FLAG_PMODE_MASK) | (TIM_FLAG_CF if clut_present else 0)


def parse_tim_flags(flags: int) -> tuple[int, bool]:
    if flags & ~(TIM_FLAG_PMODE_MASK | TIM_FLAG_CF):
        raise FontError(f"TIM flags reserved bits set ({flags:#x})")
    return flags & TIM_FLAG_PMODE_MASK, bool(flags & TIM_FLAG_CF)
CLUT_W, CLUT_H = 256, 1


class FontError(ValueError):
    pass


@dataclass(frozen=True)
class Font:
    glyph_count: int
    proportional: int
    glyph_height: int
    cell_width: int
    copied_0a: int
    advance: tuple[int, ...]                      # 96 entries, chars 0x20..0x7F
    clut_vram: tuple[int, int]                    # PSX VRAM (x, y) of the CLUT
    palettes: tuple[tuple[tuple[int, int, int], ...], ...]  # 16x16 (r,g,b)
    image_vram: tuple[int, int]                   # PSX VRAM (x, y) of the pixels
    glyphs: tuple[tuple[tuple[int, ...], ...], ...]  # [glyph][row][col] nibble

    @property
    def stride(self) -> int:
        return self.glyph_count * self.cell_width // 2

    def validate(self) -> None:
        if len(self.advance) != ADVANCE_COUNT:
            raise FontError("advance table needs 96 entries")
        for name, xy in (("clut_vram", self.clut_vram), ("image_vram", self.image_vram)):
            if len(xy) != 2 or any(not 0 <= v <= 0xFFFF for v in xy):
                raise FontError(f"{name} needs two u16")
        if len(self.palettes) != 16 or any(len(p) != 16 for p in self.palettes):
            raise FontError("need 16 palettes of 16 colours")
        if any(len(c) != 3 or any(not 0 <= v <= 31 for v in c) for p in self.palettes for c in p):
            raise FontError("colours need three 5-bit channels")
        if self.cell_width % 2:
            raise FontError("cell_width must be even")
        if len(self.glyphs) != self.glyph_count:
            raise FontError("glyph count mismatch")
        for g, rows in enumerate(self.glyphs):
            if len(rows) != self.glyph_height:
                raise FontError(f"glyph {g} height")
            for row in rows:
                if len(row) != self.cell_width or any(not 0 <= v <= 15 for v in row):
                    raise FontError(f"glyph {g} row width/values")


def _stp(rgb, index: int) -> int:
    """PSX STP bit: opaque black (non-index-0 black) must be 0x8000."""
    return int(index != 0 and tuple(rgb) == (0, 0, 0))


def _color(v: int, index: int) -> tuple[int, int, int]:
    rgb = (v & 31, (v >> 5) & 31, (v >> 10) & 31)
    if v >> 15 != _stp(rgb, index):
        raise FontError(f"non-canonical STP bit in colour {v:#06x} (index {index})")
    return rgb


def _uncolor(c, index: int) -> int:
    r, g, b = c
    return r | g << 5 | b << 10 | _stp(c, index) << 15


def decode(data: bytes) -> Font:
    if len(data) < IMAGE_OFFSET + IMAGE_HEADER:
        raise FontError("record too short")
    magic, count, prop, height, width, f0a = struct.unpack_from("<6H", data, 0)
    if magic != MAGIC:
        raise FontError(f"bad magic {magic:#x}")
    advance = struct.unpack_from("<96H", data, 0x0C)
    tim_id, tim_flags, psize = struct.unpack_from("<3I", data, 0xCC)
    if tim_id != TIM_ID:
        raise FontError(f"bad TIM id {tim_id:#x}")
    pmode, cf = parse_tim_flags(tim_flags)
    if (pmode, cf) != (TIM_PMODE_4BPP, True):
        # The N64 consumer only renders 4bpp CLUT fonts; other modes are rejected.
        raise FontError(f"not a 4bpp CLUT TIM (pmode={pmode}, cf={cf})")
    if psize != PALETTE_BLOCK_SIZE:
        raise FontError(f"palette block size {psize:#x}")
    cx, cy, cw, ch = struct.unpack_from("<4H", data, 0xD8)
    if (cw, ch) != (CLUT_W, CLUT_H):
        raise FontError(f"CLUT geometry {cw}x{ch}")
    colors = struct.unpack_from("<256H", data, PALETTE_OFFSET)
    palettes = tuple(tuple(_color(c, i) for i, c in enumerate(colors[p * 16:(p + 1) * 16]))
                     for p in range(16))
    isize, ix, iy, wwords, iheight = struct.unpack_from("<IHHHH", data, IMAGE_OFFSET)
    if width % 2:
        raise FontError("odd cell width")
    stride = count * width // 2
    if wwords * 2 != stride or iheight != height:
        raise FontError("image header disagrees with font header")
    if isize != IMAGE_HEADER + stride * height or IMAGE_OFFSET + isize != len(data):
        raise FontError("image block size mismatch")
    px = data[IMAGE_OFFSET + IMAGE_HEADER:]
    half = width // 2
    glyphs = []
    for g in range(count):
        rows = []
        for r in range(height):
            off = r * stride + g * half
            row = []
            for b in px[off:off + half]:
                row += (b & 15, b >> 4)
            rows.append(tuple(row))
        glyphs.append(tuple(rows))
    return Font(count, prop, height, width, f0a, tuple(advance), (cx, cy), palettes, (ix, iy),
                tuple(glyphs))


def encode(font: Font) -> bytes:
    font.validate()
    out = bytearray(struct.pack("<6H", MAGIC, font.glyph_count, font.proportional,
                                font.glyph_height, font.cell_width, font.copied_0a))
    out += struct.pack("<96H", *font.advance)
    out += struct.pack("<3I4H", TIM_ID, tim_flags(TIM_PMODE_4BPP, True), PALETTE_BLOCK_SIZE,
                       *font.clut_vram, CLUT_W, CLUT_H)
    out += b"".join(struct.pack("<H", _uncolor(c, i)) for p in font.palettes for i, c in enumerate(p))
    stride, h = font.stride, font.glyph_height
    out += struct.pack("<IHHHH", IMAGE_HEADER + stride * h, *font.image_vram, stride // 2, h)
    for r in range(h):
        for g in font.glyphs:
            row = g[r]
            out += bytes(row[i] | row[i + 1] << 4 for i in range(0, len(row), 2))
    return bytes(out)


def _hex(row) -> str:
    return "".join(f"{v:x}" for v in row)


def to_json(font: Font) -> dict:
    return {
        "format": JSON_FORMAT,
        "glyph_count": font.glyph_count,
        "proportional": font.proportional,
        "glyph_height": font.glyph_height,
        "cell_width": font.cell_width,
        "copied_0a": font.copied_0a,
        "advance": {chr(FIRST_ADVANCE_CHAR + i): v for i, v in enumerate(font.advance)},
        "clut_vram": {"x": font.clut_vram[0], "y": font.clut_vram[1]},
        "palettes": [[{"r": r, "g": g, "b": b} for r, g, b in p] for p in font.palettes],
        "image_vram": {"x": font.image_vram[0], "y": font.image_vram[1]},
        # Glyphs keyed by character; each row is a string of hex digits, one
        # per pixel (palette-local index 0..15, left to right).
        "glyphs": {chr(FIRST_GLYPH_CHAR + i): [_hex(r) for r in rows]
                   for i, rows in enumerate(font.glyphs)},
    }


def from_json(doc: dict) -> Font:
    if doc.get("format") != JSON_FORMAT:
        raise FontError(f"unsupported format {doc.get('format')!r}")
    adv = doc["advance"]
    if len(adv) != ADVANCE_COUNT:
        raise FontError("advance table needs 96 entries")
    advance = tuple(adv[chr(FIRST_ADVANCE_CHAR + i)] for i in range(ADVANCE_COUNT))
    gl = doc["glyphs"]
    count = doc["glyph_count"]
    if len(gl) != count:
        raise FontError("glyph count mismatch")
    glyphs = tuple(tuple(tuple(int(ch, 16) for ch in row) for row in gl[chr(FIRST_GLYPH_CHAR + i)])
                   for i in range(count))
    font = Font(
        count, doc["proportional"], doc["glyph_height"], doc["cell_width"],
        doc["copied_0a"], advance, (doc["clut_vram"]["x"], doc["clut_vram"]["y"]),
        tuple(tuple((c["r"], c["g"], c["b"]) for c in p) for p in doc["palettes"]),
        (doc["image_vram"]["x"], doc["image_vram"]["y"]), glyphs,
    )
    font.validate()
    return font


def converter_residue_bytes(data: bytes) -> int:
    """Residue is zero (round 6, lane 10).

    The whole TIM container is standard-format metadata and therefore SOURCE:
    id (0x10) and flags (pmode=4bpp, CF=1) are derived from the font model; the
    CLUT/pixel block lengths and W/H are derived from geometry; clut_vram and
    image_vram are authored PSX VRAM placements exposed as named JSON fields.
    copied_0a is an authored header field (loader copies it).  None of these is
    never-initialized or stale memory, so no byte is residue.
    """
    decode(data)  # validates the full TIM layout
    return 0


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    d = sub.add_parser("decode"); d.add_argument("input", type=Path); d.add_argument("output", type=Path)
    e = sub.add_parser("encode"); e.add_argument("input", type=Path); e.add_argument("output", type=Path)
    a = ap.parse_args()
    if a.cmd == "decode":
        a.output.write_text(json.dumps(to_json(decode(a.input.read_bytes())), indent=1) + "\n")
    else:
        a.output.write_bytes(encode(from_json(json.loads(a.input.read_text()))))


# (offset, size) of TIM/font structure regenerated by encode() and validated by decode().
_DERIVED_SPANS = ((0x000, 2),                       # magic 0xA501
                  (0x0CC, 4), (0x0D0, 4), (0x0D4, 4),  # TIM id, flags, CLUT bnum
                  (0x0DC, 4),                       # CLUT W=256, H=1
                  (IMAGE_OFFSET, 4),                # pixel block bnum
                  (IMAGE_OFFSET + 8, 4))            # W (stride/2), H (= glyph_height)


def derived_positions(data: bytes) -> list[int]:
    """STP bits are derived too but share palette bytes with authored colour, so those
    bytes stay semantic; vram placements and font header fields are authored."""
    decode(data)
    return [o + i for o, n in _DERIVED_SPANS for i in range(n)]


def account(data: bytes) -> dict:
    """Byte accounting (lane 29): decode, exact re-encode, derived = 26 structure bytes."""
    if encode(decode(data)) != data:
        raise ValueError("font record does not round-trip")
    residue = converter_residue_bytes(data)
    derived = len(derived_positions(data))
    return {"semantic": len(data) - derived - residue, "derived": derived, "residue": residue}


if __name__ == "__main__":
    main()

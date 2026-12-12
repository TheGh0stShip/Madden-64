#!/usr/bin/env python3
"""Semantic decode/encode for archive-3 ``graphics_auxiliary`` records.

Archive 3 (opened via ``&D_8000040C``) is the player-figure archive: TNMF
body parts plus the palettes and textures they are drawn with.  Subtypes
(see docs/asset_lanes/G2.md for consumer evidence):

* ``uniform_palette``   -- 896/768 bytes: home half + away half of RGBA5551
  colours (224 or 192 per half), selected by ``D_800749B0[team]`` and copied
  by ``func_80044530`` (half = team side i of func_80044F94's 2-side loop,
  i==0 -> first half; archive 3 = low_header slot D_8000040C).
* ``palette_tail``      -- 64/128 bytes: RGBA5551 colours appended after a
  uniform half (records 73/74/75 and 217/218, ``D_80074914``).
* ``ci8_texture``       -- 2048 bytes: 8-bit TLUT indices bound to segment 2
  (records 65..72 / 209..216, ``grid_row_handles_build``).
* ``ci4_texture``       -- 4096 bytes: 4-bit indices, 32 pixels per row.
* ``bitmap_font``       -- u8 height, u8 bytes_per_row, 1bpp glyph rows.
"""

from __future__ import annotations

import argparse
import json
import sys
from dataclasses import dataclass
from pathlib import Path

UNIFORM_HALF = {896: 224, 768: 192}
TAIL_SIZES = (64, 128)
CI8_SIZE, CI8_WIDTH = 2048, 32
CI4_SIZE, CI4_WIDTH = 4096, 32


class GfxAuxError(ValueError):
    pass


@dataclass(frozen=True)
class Record:
    subtype: str
    fields: dict

    def __eq__(self, other):
        return isinstance(other, Record) and json.dumps(
            [self.subtype, self.fields], sort_keys=True) == json.dumps(
            [other.subtype, other.fields], sort_keys=True)


def _u16s(data: bytes) -> list[int]:
    return [int.from_bytes(data[i:i + 2], "big") for i in range(0, len(data), 2)]


def color_decode(value: int) -> list[int]:
    return [value >> 11 & 31, value >> 6 & 31, value >> 1 & 31, value & 1]


def color_encode(c) -> int:
    r, g, b, a = c
    if not (0 <= r < 32 and 0 <= g < 32 and 0 <= b < 32 and a in (0, 1)):
        raise GfxAuxError(f"bad RGBA5551 colour {c!r}")
    return r << 11 | g << 6 | b << 1 | a


def _colors(data: bytes) -> list[list[list[int]]]:
    """Colours grouped into 16-entry TLUT banks."""
    cols = [color_decode(v) for v in _u16s(data)]
    return [cols[i:i + 16] for i in range(0, len(cols), 16)]


def _uncolors(banks) -> bytes:
    return b"".join(color_encode(c).to_bytes(2, "big") for bank in banks for c in bank)


def _bits(row: bytes) -> str:
    return "".join("#" if row[i // 8] >> (7 - i % 8) & 1 else "." for i in range(len(row) * 8))


def _unbits(text: str) -> bytes:
    if len(text) % 8 or set(text) - {"#", "."}:
        raise GfxAuxError(f"bad bitmap row {text!r}")
    return bytes(int(text[i:i + 8].replace("#", "1").replace(".", "0"), 2)
                 for i in range(0, len(text), 8))


def classify(data: bytes) -> str:
    n = len(data)
    if n in UNIFORM_HALF:
        return "uniform_palette"
    if n in TAIL_SIZES:
        return "palette_tail"
    if n == CI8_SIZE:
        return "ci8_texture"
    if n == CI4_SIZE:
        return "ci4_texture"
    if n >= 2 and data[0] and data[1] and (n - 2) % (data[0] * data[1]) == 0:
        return "bitmap_font"
    raise GfxAuxError(f"unrecognised archive-3 graphics_auxiliary ({n} bytes)")


def decode(data: bytes) -> Record:
    kind = classify(data)
    if kind == "uniform_palette":
        half = UNIFORM_HALF[len(data)] * 2
        return Record(kind, {"colors_per_half": half // 2,
                             "home": _colors(data[:half]),
                             "away": _colors(data[half:])})
    if kind == "palette_tail":
        return Record(kind, {"colors": _colors(data)})
    if kind == "ci8_texture":
        return Record(kind, {"width": CI8_WIDTH, "height": len(data) // CI8_WIDTH,
                             "pixels": [list(data[i:i + CI8_WIDTH])
                                        for i in range(0, len(data), CI8_WIDTH)]})
    if kind == "ci4_texture":
        nib = [v for b in data for v in (b >> 4, b & 15)]
        return Record(kind, {"width": CI4_WIDTH, "height": len(nib) // CI4_WIDTH,
                             "pixels": ["".join("%x" % v for v in nib[i:i + CI4_WIDTH])
                                        for i in range(0, len(nib), CI4_WIDTH)]})
    height, stride = data[0], data[1]
    glyph = height * stride
    glyphs = [[_bits(data[o + r * stride:o + (r + 1) * stride]) for r in range(height)]
              for o in range(2, len(data), glyph)]
    return Record(kind, {"height": height, "bytes_per_row": stride, "glyphs": glyphs})


def encode(rec: Record) -> bytes:
    f = rec.fields
    if rec.subtype == "uniform_palette":
        home, away = _uncolors(f["home"]), _uncolors(f["away"])
        if len(home) != len(away) or len(home) != f["colors_per_half"] * 2:
            raise GfxAuxError("uniform halves must match colors_per_half")
        return home + away
    if rec.subtype == "palette_tail":
        return _uncolors(f["colors"])
    if rec.subtype == "ci8_texture":
        if len(f["pixels"]) != f["height"] or any(len(r) != f["width"] for r in f["pixels"]):
            raise GfxAuxError("ci8 dimensions mismatch")
        return bytes(v for row in f["pixels"] for v in row)
    if rec.subtype == "ci4_texture":
        nib = "".join(f["pixels"])
        if len(f["pixels"]) != f["height"] or len(nib) != f["width"] * f["height"]:
            raise GfxAuxError("ci4 dimensions mismatch")
        return bytes.fromhex(nib)
    if rec.subtype == "bitmap_font":
        out = bytearray([f["height"], f["bytes_per_row"]])
        for g in f["glyphs"]:
            if len(g) != f["height"]:
                raise GfxAuxError("glyph height mismatch")
            for row in g:
                b = _unbits(row)
                if len(b) != f["bytes_per_row"]:
                    raise GfxAuxError("glyph width mismatch")
                out += b
        return bytes(out)
    raise GfxAuxError(f"unknown subtype {rec.subtype!r}")


def account(data: bytes) -> dict:
    """Byte accounting: every byte is authored content (colours, pixels, glyph
    bits, font height/row-stride).  No length/offset/magic field exists, so
    derived is 0; subtype is inferred from total length, not stored."""
    rec = decode(data)
    if encode(rec) != data:
        raise GfxAuxError("graphics_auxiliary record does not round-trip")
    return {"semantic": len(data), "derived": 0, "residue": 0}

def to_json(rec: Record) -> dict:
    return {"format": "madden64-gfxaux-a3/v1", "subtype": rec.subtype, **rec.fields}


def from_json(value: dict) -> Record:
    if value.get("format") != "madden64-gfxaux-a3/v1":
        raise GfxAuxError("unexpected format tag")
    fields = {k: v for k, v in value.items() if k not in ("format", "subtype")}
    return Record(value["subtype"], fields)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("mode", choices=("decode", "encode"))
    ap.add_argument("source", type=Path)
    ap.add_argument("output", type=Path)
    a = ap.parse_args()
    if a.mode == "decode":
        a.output.write_text(json.dumps(to_json(decode(a.source.read_bytes())), indent=1) + "\n")
    else:
        a.output.write_bytes(encode(from_json(json.loads(a.source.read_text()))))
    return 0


if __name__ == "__main__":
    sys.exit(main())

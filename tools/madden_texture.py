#!/usr/bin/env python3
"""Decode and encode Madden Football 64 indexed-texture records.

The game's texture container is a small big-endian header followed by CI4 or
CI8 texels, a format descriptor, and an RGBA5551 palette.  The JSON form is a
lossless, editable source representation: texels are palette indices and the
palette retains the exact target-native 16-bit colors.
"""

from __future__ import annotations

import argparse
import json
import struct
from dataclasses import dataclass
from pathlib import Path


JSON_FORMAT = "madden64-indexed-texture/v1"
HEADER = (8, 1, 1, 0xFFFF)
CI_BITS = (4, 8)


def tlut_header(bits: int) -> bytes:
    """TLUT header preceding the palette: u16 total_size, u16 count, u16 bits.

    total_size covers this 6-byte header plus count RGBA5551 entries and
    count == 1 << bits (docs/asset_lanes/G3.md: 0x0026/0x0010/0x0004 for CI4,
    0x0206/0x0100/0x0008 for CI8).  Every field is derived from ci_bits.
    """
    count = 1 << bits
    return struct.pack(">3H", 6 + 2 * count, count, bits)


DESCRIPTORS = {bits: tlut_header(bits) for bits in CI_BITS}


@dataclass(frozen=True)
class Texture:
    width: int
    height: int
    ci_bits: int
    texels: tuple[int, ...]
    palette_rgba5551: tuple[int, ...]

    def validate(self) -> None:
        if not 1 <= self.width <= 0xFFFF or not 1 <= self.height <= 0xFFFF:
            raise ValueError("texture dimensions must fit nonzero u16 values")
        if self.ci_bits not in DESCRIPTORS:
            raise ValueError("ci_bits must be 4 or 8")
        if len(self.texels) != self.width * self.height:
            raise ValueError("texel count does not equal width * height")
        colors = 1 << self.ci_bits
        if len(self.palette_rgba5551) != colors:
            raise ValueError(f"CI{self.ci_bits} requires {colors} palette colors")
        if any(not 0 <= value < colors for value in self.texels):
            raise ValueError("texel index is outside the palette")
        if any(not 0 <= value <= 0xFFFF for value in self.palette_rgba5551):
            raise ValueError("RGBA5551 palette values must fit u16")


def _unpack_texels(packed: bytes, bits: int) -> tuple[int, ...]:
    if bits == 8:
        return tuple(packed)
    result = []
    for value in packed:
        result.extend((value >> 4, value & 0xF))
    return tuple(result)


def _pack_texels(texels: tuple[int, ...], bits: int) -> bytes:
    if bits == 8:
        return bytes(texels)
    if len(texels) & 1:
        raise ValueError("CI4 texture must contain an even number of texels")
    return bytes((texels[index] << 4) | texels[index + 1]
                 for index in range(0, len(texels), 2))


def decode(data: bytes) -> Texture:
    if len(data) < 16 + 6 + 32:
        raise ValueError("texture record is too short")
    header = struct.unpack_from(">4H", data)
    if header != HEADER:
        raise ValueError(f"unsupported texture header {header!r}")
    span, width, height = struct.unpack_from(">IHH", data, 8)
    if span < 8:
        raise ValueError("invalid texture span")
    packed_size = span - 8
    area = width * height
    if packed_size == area:
        bits = 8
    elif packed_size * 2 == area:
        bits = 4
    else:
        raise ValueError("texture span does not match CI4 or CI8 dimensions")
    palette_size = (1 << bits) * 2
    expected_size = 16 + packed_size + 6 + palette_size
    if len(data) != expected_size:
        raise ValueError(
            f"texture is {len(data)} bytes, expected {expected_size}"
        )
    descriptor_start = 16 + packed_size
    descriptor = data[descriptor_start:descriptor_start + 6]
    if descriptor != DESCRIPTORS[bits]:
        raise ValueError(f"invalid CI{bits} descriptor {descriptor.hex()}")
    palette = struct.unpack_from(f">{1 << bits}H", data, descriptor_start + 6)
    texture = Texture(width, height, bits,
                      _unpack_texels(data[16:descriptor_start], bits), palette)
    texture.validate()
    return texture


def encode(texture: Texture) -> bytes:
    texture.validate()
    packed = _pack_texels(texture.texels, texture.ci_bits)
    header = struct.pack(">4HIHH", *HEADER, len(packed) + 8,
                         texture.width, texture.height)
    palette = struct.pack(f">{len(texture.palette_rgba5551)}H",
                          *texture.palette_rgba5551)
    return header + packed + DESCRIPTORS[texture.ci_bits] + palette


def account(data: bytes) -> dict:
    """Byte accounting: fixed 8-byte header, u32 span (from texel count) and the
    6-byte TLUT descriptor (from ci_bits) are derived; width/height, texels and
    palette are semantic.  decode() rejects any mutation of a derived byte."""
    texture = decode(data)
    if encode(texture) != data:
        raise ValueError("texture record does not round-trip")
    derived = 8 + 4 + 6
    return {"semantic": len(data) - derived, "derived": derived, "residue": 0}

def to_json(texture: Texture) -> dict:
    texture.validate()
    rows = [list(texture.texels[start:start + texture.width])
            for start in range(0, len(texture.texels), texture.width)]
    return {
        "format": JSON_FORMAT,
        "width": texture.width,
        "height": texture.height,
        "ci_bits": texture.ci_bits,
        "palette_rgba5551": [f"0x{value:04X}"
                             for value in texture.palette_rgba5551],
        "texels": rows,
    }


def from_json(value: dict) -> Texture:
    if value.get("format") != JSON_FORMAT:
        raise ValueError("unsupported texture JSON format")
    rows = value.get("texels")
    if not isinstance(rows, list) or not all(isinstance(row, list) for row in rows):
        raise ValueError("texels must be an array of rows")
    width = int(value["width"])
    height = int(value["height"])
    if len(rows) != height or any(len(row) != width for row in rows):
        raise ValueError("texel row dimensions disagree with width and height")
    palette_values = value.get("palette_rgba5551")
    if not isinstance(palette_values, list):
        raise ValueError("palette_rgba5551 must be an array")
    texture = Texture(
        width,
        height,
        int(value["ci_bits"]),
        tuple(int(texel) for row in rows for texel in row),
        tuple(int(color, 0) if isinstance(color, str) else int(color)
              for color in palette_values),
    )
    texture.validate()
    return texture


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    decode_parser = commands.add_parser("decode")
    decode_parser.add_argument("input", type=Path)
    decode_parser.add_argument("output", type=Path)
    encode_parser = commands.add_parser("encode")
    encode_parser.add_argument("input", type=Path)
    encode_parser.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        if args.command == "decode":
            result = json.dumps(to_json(decode(args.input.read_bytes())), indent=2) + "\n"
            args.output.parent.mkdir(parents=True, exist_ok=True)
            args.output.write_text(result)
        else:
            source = json.loads(args.input.read_text())
            if not isinstance(source, dict):
                raise ValueError("texture JSON root must be an object")
            args.output.parent.mkdir(parents=True, exist_ok=True)
            args.output.write_bytes(encode(from_json(source)))
    except (KeyError, OSError, TypeError, ValueError, json.JSONDecodeError) as error:
        parser.exit(1, f"madden_texture: {error}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

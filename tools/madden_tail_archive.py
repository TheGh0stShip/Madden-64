#!/usr/bin/env python3
"""Decode and encode Madden Football 64's four-record trailing archive.

The archive contains two zero-filled blocks, a 16x24 RGBA5551 image, and a
64x64 I4 image.  Its table and type-1 LZ streams use the same conventions as
the main cartridge archives.  The reconstructed retail compressor regenerates
the original token choices directly from the expanded semantic source.
"""

from __future__ import annotations

import struct

from n64dk.assets import lzta
import madden_lzta


JSON_FORMAT = "madden64-trailing-archive/v1"
EXPECTED_SIZES = (16, 16, 16 * 24 * 2, 64 * 64 // 2)


def _rows(values: tuple[int, ...], width: int) -> list[list[int | str]]:
    return [list(values[start:start + width])
            for start in range(0, len(values), width)]


def _expanded_to_source(records: tuple[bytes, ...]) -> dict:
    if tuple(map(len, records)) != EXPECTED_SIZES:
        raise ValueError("trailing archive expanded sizes differ")
    if records[0] != bytes(16) or records[1] != bytes(16):
        raise ValueError("trailing archive zero-fill records are not zero")
    colors = struct.unpack(">384H", records[2])
    texels = tuple(nibble for value in records[3]
                   for nibble in (value >> 4, value & 0xF))
    return {
        "format": JSON_FORMAT,
        "records": [
            {"kind": "zero_fill", "size": 16},
            {"kind": "zero_fill", "size": 16},
            {"kind": "rgba5551", "width": 16, "height": 24,
             "pixels": [[f"0x{value:04X}" for value in row]
                        for row in _rows(colors, 16)]},
            {"kind": "i4", "width": 64, "height": 64,
             "texels": _rows(texels, 64)},
        ],
    }


def source_to_expanded(source: dict) -> tuple[bytes, ...]:
    if source.get("format") != JSON_FORMAT:
        raise ValueError("unsupported trailing-archive JSON format")
    records = source.get("records")
    if not isinstance(records, list) or len(records) != 4:
        raise ValueError("trailing archive must contain four records")
    for index in (0, 1):
        if records[index] != {"kind": "zero_fill", "size": 16}:
            raise ValueError(f"record {index} must be a 16-byte zero fill")

    rgba = records[2]
    if (rgba.get("kind"), rgba.get("width"), rgba.get("height")) != (
            "rgba5551", 16, 24):
        raise ValueError("record 2 must be a 16x24 RGBA5551 image")
    pixel_rows = rgba.get("pixels")
    if (not isinstance(pixel_rows, list) or len(pixel_rows) != 24
            or any(not isinstance(row, list) or len(row) != 16
                   for row in pixel_rows)):
        raise ValueError("RGBA5551 pixel rows have invalid dimensions")
    pixels = tuple(int(value, 0) if isinstance(value, str) else int(value)
                   for row in pixel_rows for value in row)
    if any(not 0 <= value <= 0xFFFF for value in pixels):
        raise ValueError("RGBA5551 pixels must fit u16")

    i4 = records[3]
    if (i4.get("kind"), i4.get("width"), i4.get("height")) != ("i4", 64, 64):
        raise ValueError("record 3 must be a 64x64 I4 image")
    texel_rows = i4.get("texels")
    if (not isinstance(texel_rows, list) or len(texel_rows) != 64
            or any(not isinstance(row, list) or len(row) != 64
                   for row in texel_rows)):
        raise ValueError("I4 texel rows have invalid dimensions")
    texels = tuple(int(value) for row in texel_rows for value in row)
    if any(not 0 <= value <= 15 for value in texels):
        raise ValueError("I4 texels must fit a nibble")
    packed_i4 = bytes((texels[index] << 4) | texels[index + 1]
                      for index in range(0, len(texels), 2))
    return (bytes(16), bytes(16), struct.pack(">384H", *pixels), packed_i4)


def decode(stored: bytes) -> dict:
    if len(stored) < 48 or int.from_bytes(stored[:4], "big") != 48:
        raise ValueError("trailing archive must have a four-row table")
    expanded = []
    for index in range(4):
        offset, expanded_size, flags = struct.unpack_from(">III", stored, index * 12)
        if not flags & 0x80000000:
            raise ValueError("trailing archive record is not type-1 LZ")
        logical_size = flags & 0x7FFFFFFF
        end = offset + logical_size
        if offset < 48 or end > len(stored):
            raise ValueError("trailing archive record extent is invalid")
        decoded = lzta.decode(stored[offset:end])
        if decoded.consumed != logical_size or len(decoded.data) != expanded_size:
            raise ValueError("trailing archive LZ sizes disagree with the table")
        expanded.append(decoded.data)
    source = _expanded_to_source(tuple(expanded))
    if encode(source) != stored:
        raise ValueError("trailing archive does not round-trip")
    return source


def encode(source: dict) -> bytes:
    expanded = source_to_expanded(source)
    streams = tuple(madden_lzta.encode(data) for data in expanded)
    offsets = []
    cursor = 48
    for index, stream in enumerate(streams):
        offsets.append(cursor)
        cursor += len(stream)
        if index != len(streams) - 1:
            cursor = (cursor + 1) & ~1
    result = bytearray(cursor)
    for index, (offset, data, stream) in enumerate(zip(offsets, expanded, streams,
                                                       strict=True)):
        struct.pack_into(">III", result, index * 12, offset, len(data),
                         0x80000000 | len(stream))
        result[offset:offset + len(stream)] = stream
    return bytes(result)


def account(source: dict) -> dict[str, int]:
    """Account for all four expanded tail records from semantic source."""
    expanded = source_to_expanded(source)
    derived = len(expanded[0]) + len(expanded[1])
    semantic = len(expanded[2]) + len(expanded[3])
    return {"records": 4, "bytes": semantic + derived,
            "semantic": semantic, "derived": derived, "residue": 0}

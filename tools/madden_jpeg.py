#!/usr/bin/env python3
"""Validate and inspect the standard JPEG assets stored by Madden 64."""

from __future__ import annotations

import argparse
import json
from dataclasses import asdict, dataclass
from pathlib import Path


NO_LENGTH = {0x01, 0xD8, 0xD9, *range(0xD0, 0xD8)}
SOF_MARKERS = {
    0xC0, 0xC1, 0xC2, 0xC3, 0xC5, 0xC6, 0xC7,
    0xC9, 0xCA, 0xCB, 0xCD, 0xCE, 0xCF,
}


@dataclass(frozen=True)
class JpegInfo:
    width: int
    height: int
    precision: int
    components: int
    frame_marker: str
    segments: int
    scans: int


def inspect(data: bytes) -> JpegInfo:
    if not data.startswith(b"\xFF\xD8"):
        raise ValueError("JPEG is missing the SOI marker")
    position = 2
    segments = 1
    scans = 0
    frame = None
    saw_eoi = False
    while position < len(data):
        if data[position] != 0xFF:
            raise ValueError(f"expected marker at byte 0x{position:X}")
        marker_start = position
        while position < len(data) and data[position] == 0xFF:
            position += 1
        if position >= len(data):
            raise ValueError("truncated JPEG marker")
        marker = data[position]
        position += 1
        if marker == 0x00:
            raise ValueError(f"stuffed byte outside scan at 0x{marker_start:X}")
        segments += 1
        if marker == 0xD9:
            saw_eoi = True
            if position != len(data):
                raise ValueError("bytes follow the JPEG EOI marker")
            break
        if marker in NO_LENGTH:
            if marker == 0xD8:
                raise ValueError("unexpected nested SOI marker")
            continue
        if position + 2 > len(data):
            raise ValueError("truncated JPEG segment length")
        length = int.from_bytes(data[position:position + 2], "big")
        if length < 2 or position + length > len(data):
            raise ValueError(f"invalid JPEG segment length at 0x{marker_start:X}")
        payload_start = position + 2
        payload_end = position + length
        payload = data[payload_start:payload_end]
        if marker in SOF_MARKERS:
            if frame is not None:
                raise ValueError("JPEG has multiple frame headers")
            if len(payload) < 6:
                raise ValueError("truncated JPEG frame header")
            precision = payload[0]
            height = int.from_bytes(payload[1:3], "big")
            width = int.from_bytes(payload[3:5], "big")
            components = payload[5]
            if width == 0 or height == 0 or components == 0:
                raise ValueError("invalid JPEG frame dimensions or components")
            if len(payload) != 6 + 3 * components:
                raise ValueError("JPEG frame component table has the wrong size")
            frame = (width, height, precision, components, f"0xFF{marker:02X}")
        position = payload_end
        if marker != 0xDA:
            continue
        scans += 1
        # Entropy data ends at the next unstuffed, non-restart marker. Leave
        # position at that marker so the outer loop validates it normally.
        while position < len(data):
            next_ff = data.find(b"\xFF", position)
            if next_ff < 0 or next_ff + 1 >= len(data):
                raise ValueError("JPEG scan has no terminating marker")
            following = next_ff + 1
            while following < len(data) and data[following] == 0xFF:
                following += 1
            if following >= len(data):
                raise ValueError("truncated marker after JPEG scan")
            code = data[following]
            if code == 0x00 or 0xD0 <= code <= 0xD7:
                position = following + 1
                continue
            position = next_ff
            break
    if not saw_eoi:
        raise ValueError("JPEG is missing the EOI marker")
    if frame is None:
        raise ValueError("JPEG is missing a frame header")
    if scans == 0:
        raise ValueError("JPEG contains no image scan")
    return JpegInfo(*frame[:4], frame[4], segments, scans)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path)
    args = parser.parse_args()
    try:
        info = inspect(args.input.read_bytes())
    except (OSError, ValueError) as error:
        parser.exit(1, f"madden_jpeg: {error}\n")
    print(json.dumps(asdict(info), indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

#!/usr/bin/env python3
"""Decode and encode Madden Football 64 TMot animation containers."""

from __future__ import annotations

import argparse
import json
import struct
from dataclasses import dataclass
from pathlib import Path


JSON_FORMAT = "madden64-tmot-animation/v1"
MAGIC = b"TMot"
VERSION = 0x100
HEADER_SIZE = 0x24


@dataclass(frozen=True)
class Channel:
    descriptor: int
    words: tuple[int, ...]


@dataclass(frozen=True)
class Animation:
    channels: tuple[Channel, ...]
    frames: tuple[tuple[tuple[int, int, int, int], ...], ...]

    def validate(self) -> None:
        if not self.channels:
            raise ValueError("TMot animation must have at least one channel")
        if not self.frames:
            raise ValueError("TMot animation must have at least one frame")
        for channel in self.channels:
            if not 0 <= channel.descriptor <= 0xFFFFFFFF:
                raise ValueError("channel descriptor must fit u32")
            if not channel.words:
                raise ValueError("channel stream must not be empty")
            if any(not 0 <= word <= 0xFFFF for word in channel.words):
                raise ValueError("channel stream words must fit u16")
        for frame in self.frames:
            if len(frame) not in (14, 15):
                raise ValueError("retail TMot frames contain 14 or 15 vectors")
            if any(len(vector) != 4 for vector in frame):
                raise ValueError("TMot frame vectors must have four components")
            if any(not -0x8000 <= value <= 0x7FFF
                   for vector in frame for value in vector):
                raise ValueError("TMot vector components must fit s16")


def decode(data: bytes) -> Animation:
    if len(data) < HEADER_SIZE:
        raise ValueError("TMot record is shorter than its header")
    magic, version, flags, channel_table, channel_data, reserved0, frame_table, frame_data, reserved1 = struct.unpack_from(
        ">4s8I", data
    )
    if magic != MAGIC or version != VERSION:
        raise ValueError("unsupported TMot magic or version")
    if flags or reserved0 or reserved1:
        raise ValueError("unsupported nonzero TMot header flags")
    if channel_table != HEADER_SIZE:
        raise ValueError("TMot channel table is not header-adjacent")
    if not channel_table <= channel_data <= frame_table <= frame_data <= len(data):
        raise ValueError("TMot section offsets are out of order")

    channel_count = struct.unpack_from(">I", data, channel_table)[0]
    expected_channel_data = channel_table + 4 + channel_count * 8
    if expected_channel_data != channel_data:
        raise ValueError("TMot channel table size disagrees with its data offset")
    channel_rows = [struct.unpack_from(">II", data, channel_table + 4 + index * 8)
                    for index in range(channel_count)]
    offsets = [row[1] for row in channel_rows]
    if offsets != sorted(offsets) or any(not channel_data <= value < frame_table
                                         for value in offsets):
        raise ValueError("TMot channel offsets are invalid")
    channels = []
    for index, (descriptor, start) in enumerate(channel_rows):
        end = offsets[index + 1] if index + 1 < len(offsets) else frame_table
        if (end - start) & 1:
            raise ValueError("TMot channel stream is not u16-aligned")
        words = struct.unpack_from(f">{(end - start) // 2}H", data, start)
        channels.append(Channel(descriptor, words))

    frame_count = struct.unpack_from(">I", data, frame_table)[0]
    if frame_table + 4 + frame_count * 4 != frame_data:
        raise ValueError("TMot frame-offset table has the wrong size")
    frame_offsets = list(struct.unpack_from(f">{frame_count}I", data, frame_table + 4))
    if frame_offsets != sorted(frame_offsets) or (frame_offsets and frame_offsets[0] != 0):
        raise ValueError("TMot frame offsets are invalid")
    frames = []
    for index, relative in enumerate(frame_offsets):
        start = frame_data + relative
        end = (frame_data + frame_offsets[index + 1]
               if index + 1 < len(frame_offsets) else len(data))
        if start + 4 > end:
            raise ValueError("truncated TMot frame")
        vector_count = struct.unpack_from(">I", data, start)[0]
        if end - start != 4 + vector_count * 8:
            raise ValueError("TMot frame size disagrees with its vector count")
        values = struct.unpack_from(f">{vector_count * 4}h", data, start + 4)
        frames.append(tuple(tuple(values[offset:offset + 4])
                            for offset in range(0, len(values), 4)))
    animation = Animation(tuple(channels), tuple(frames))
    animation.validate()
    return animation


def encode(animation: Animation) -> bytes:
    animation.validate()
    channel_table = HEADER_SIZE
    channel_data = channel_table + 4 + len(animation.channels) * 8
    channel_payloads = []
    channel_rows = []
    cursor = channel_data
    for channel in animation.channels:
        payload = struct.pack(f">{len(channel.words)}H", *channel.words)
        channel_rows.append((channel.descriptor, cursor))
        channel_payloads.append(payload)
        cursor += len(payload)
    frame_table = cursor
    frame_data = frame_table + 4 + len(animation.frames) * 4
    frame_offsets = []
    frame_payloads = []
    cursor = 0
    for frame in animation.frames:
        flat = tuple(value for vector in frame for value in vector)
        payload = struct.pack(f">I{len(flat)}h", len(frame), *flat)
        frame_offsets.append(cursor)
        frame_payloads.append(payload)
        cursor += len(payload)
    header = struct.pack(">4s8I", MAGIC, VERSION, 0, channel_table,
                         channel_data, 0, frame_table, frame_data, 0)
    rows = b"".join(struct.pack(">II", *row) for row in channel_rows)
    offsets = struct.pack(f">I{len(frame_offsets)}I", len(frame_offsets),
                          *frame_offsets)
    return (header + struct.pack(">I", len(channel_rows)) + rows
            + b"".join(channel_payloads) + offsets + b"".join(frame_payloads))


def to_json(animation: Animation) -> dict:
    animation.validate()
    return {
        "format": JSON_FORMAT,
        "channels": [
            {
                "descriptor": f"0x{channel.descriptor:08X}",
                "stream_u16": [f"0x{word:04X}" for word in channel.words],
            }
            for channel in animation.channels
        ],
        "frames": [[list(vector) for vector in frame] for frame in animation.frames],
    }


def from_json(value: dict) -> Animation:
    if value.get("format") != JSON_FORMAT:
        raise ValueError("unsupported TMot JSON format")
    channels_value = value.get("channels")
    frames_value = value.get("frames")
    if not isinstance(channels_value, list) or not isinstance(frames_value, list):
        raise ValueError("TMot channels and frames must be arrays")
    channels = tuple(Channel(
        int(item["descriptor"], 0) if isinstance(item["descriptor"], str)
        else int(item["descriptor"]),
        tuple(int(word, 0) if isinstance(word, str) else int(word)
              for word in item["stream_u16"]),
    ) for item in channels_value)
    frames = tuple(tuple(tuple(int(component) for component in vector)
                         for vector in frame) for frame in frames_value)
    animation = Animation(channels, frames)
    animation.validate()
    return animation


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    for command in ("decode", "encode"):
        child = commands.add_parser(command)
        child.add_argument("input", type=Path)
        child.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        if args.command == "decode":
            output = (json.dumps(to_json(decode(args.input.read_bytes())), indent=2)
                      + "\n")
            args.output.write_text(output)
        else:
            value = json.loads(args.input.read_text())
            if not isinstance(value, dict):
                raise ValueError("TMot JSON root must be an object")
            args.output.write_bytes(encode(from_json(value)))
    except (KeyError, OSError, TypeError, ValueError, json.JSONDecodeError) as error:
        parser.exit(1, f"madden_tmot: {error}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

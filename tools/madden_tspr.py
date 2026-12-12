#!/usr/bin/env python3
"""Decode and encode Madden Football 64 TSpr sprite containers."""

from __future__ import annotations

import argparse
import json
import struct
from dataclasses import dataclass
from pathlib import Path


JSON_FORMAT = "madden64-tspr-sprite/v1"
MAGIC = b"TSpr"
VERSION = 0x100
HEADER_SIZE = 0x24


@dataclass(frozen=True)
class Channel:
    descriptor: int
    words: tuple[int, ...]


@dataclass(frozen=True)
class Sprite:
    size_field: int
    channels: tuple[Channel, ...]
    mapping_u16: tuple[int, ...]
    records_s16: tuple[tuple[int, ...], ...]
    group_u32: tuple[int, int]
    bitmap_ci4: tuple[int, ...]

    def validate(self) -> None:
        if not 0 <= self.size_field <= 0xFFFFFFFF:
            raise ValueError("TSpr size field must fit u32")
        if not self.channels:
            raise ValueError("TSpr must have channels")
        for channel in self.channels:
            if not 0 <= channel.descriptor <= 0xFFFFFFFF:
                raise ValueError("TSpr channel descriptor must fit u32")
            if not channel.words or any(not 0 <= word <= 0xFFFF
                                        for word in channel.words):
                raise ValueError("TSpr channel words must be nonempty u16 values")
        if any(not 0 <= value <= 0xFFFF for value in self.mapping_u16):
            raise ValueError("TSpr mapping values must fit u16")
        if not self.records_s16 or any(len(record) != 8 for record in self.records_s16):
            raise ValueError("TSpr records must contain eight s16 fields")
        if any(not -0x8000 <= value <= 0x7FFF
               for record in self.records_s16 for value in record):
            raise ValueError("TSpr record values must fit s16")
        if len(self.group_u32) != 2 or any(not 0 <= value <= 0xFFFFFFFF
                                           for value in self.group_u32):
            raise ValueError("TSpr group metadata must contain two u32 values")
        if not self.bitmap_ci4 or len(self.bitmap_ci4) & 1:
            raise ValueError("TSpr bitmap must contain an even number of CI4 texels")
        if any(not 0 <= value < 16 for value in self.bitmap_ci4):
            raise ValueError("TSpr bitmap values must fit a nibble")


def _unpack_ci4(data: bytes) -> tuple[int, ...]:
    result = []
    for value in data:
        result.extend((value >> 4, value & 0xF))
    return tuple(result)


def _pack_ci4(values: tuple[int, ...]) -> bytes:
    return bytes((values[index] << 4) | values[index + 1]
                 for index in range(0, len(values), 2))


def decode(data: bytes) -> Sprite:
    if len(data) < HEADER_SIZE:
        raise ValueError("TSpr record is shorter than its header")
    magic, version, size_field, table, channel_data, mapping, records, group, bitmap = struct.unpack_from(
        ">4s8I", data
    )
    if magic != MAGIC or version != VERSION or table != HEADER_SIZE:
        raise ValueError("unsupported TSpr header")
    if not table <= channel_data <= mapping <= records <= group <= bitmap <= len(data):
        raise ValueError("TSpr section offsets are out of order")
    count = struct.unpack_from(">I", data, table)[0]
    if table + 4 + count * 8 != channel_data:
        raise ValueError("TSpr channel table has the wrong size")
    rows = [struct.unpack_from(">II", data, table + 4 + index * 8)
            for index in range(count)]
    offsets = [row[1] for row in rows]
    if offsets != sorted(offsets) or any(not channel_data <= value < mapping
                                         for value in offsets):
        raise ValueError("TSpr channel offsets are invalid")
    channels = []
    for index, (descriptor, start) in enumerate(rows):
        end = offsets[index + 1] if index + 1 < len(offsets) else mapping
        if (end - start) & 1:
            raise ValueError("TSpr channel stream is not u16-aligned")
        channels.append(Channel(
            descriptor, struct.unpack_from(f">{(end - start) // 2}H", data, start)
        ))
    if (records - mapping) & 1:
        raise ValueError("TSpr mapping section is not u16-aligned")
    mapping_values = struct.unpack_from(f">{(records - mapping) // 2}H", data, mapping)
    record_count = struct.unpack_from(">I", data, records)[0]
    if records + 4 + record_count * 16 != group:
        raise ValueError("TSpr record table size disagrees with its count")
    flat = struct.unpack_from(f">{record_count * 8}h", data, records + 4)
    record_values = tuple(tuple(flat[offset:offset + 8])
                          for offset in range(0, len(flat), 8))
    if bitmap - group != 8:
        raise ValueError("TSpr group metadata is not two u32 values")
    group_values = struct.unpack_from(">2I", data, group)
    sprite = Sprite(size_field, tuple(channels), mapping_values, record_values,
                    group_values, _unpack_ci4(data[bitmap:]))
    sprite.validate()
    return sprite


def encode(sprite: Sprite) -> bytes:
    sprite.validate()
    table = HEADER_SIZE
    channel_data = table + 4 + len(sprite.channels) * 8
    rows = []
    payloads = []
    cursor = channel_data
    for channel in sprite.channels:
        payload = struct.pack(f">{len(channel.words)}H", *channel.words)
        rows.append((channel.descriptor, cursor))
        payloads.append(payload)
        cursor += len(payload)
    mapping = cursor
    mapping_payload = struct.pack(f">{len(sprite.mapping_u16)}H", *sprite.mapping_u16)
    records = mapping + len(mapping_payload)
    flat_records = tuple(value for record in sprite.records_s16 for value in record)
    record_payload = struct.pack(f">I{len(flat_records)}h", len(sprite.records_s16),
                                 *flat_records)
    group = records + len(record_payload)
    group_payload = struct.pack(">2I", *sprite.group_u32)
    bitmap = group + len(group_payload)
    header = struct.pack(">4s8I", MAGIC, VERSION, sprite.size_field, table,
                         channel_data, mapping, records, group, bitmap)
    row_payload = b"".join(struct.pack(">II", *row) for row in rows)
    return (header + struct.pack(">I", len(rows)) + row_payload
            + b"".join(payloads) + mapping_payload + record_payload
            + group_payload + _pack_ci4(sprite.bitmap_ci4))


def to_json(sprite: Sprite) -> dict:
    sprite.validate()
    return {
        "format": JSON_FORMAT,
        "size_field": sprite.size_field,
        "channels": [{
            "descriptor": f"0x{channel.descriptor:08X}",
            "stream_u16": [f"0x{value:04X}" for value in channel.words],
        } for channel in sprite.channels],
        "mapping_u16": [f"0x{value:04X}" for value in sprite.mapping_u16],
        "records_s16": [list(record) for record in sprite.records_s16],
        "group_u32": list(sprite.group_u32),
        "bitmap_ci4": list(sprite.bitmap_ci4),
    }


def from_json(value: dict) -> Sprite:
    if value.get("format") != JSON_FORMAT:
        raise ValueError("unsupported TSpr JSON format")
    number = lambda item: int(item, 0) if isinstance(item, str) else int(item)
    sprite = Sprite(
        number(value["size_field"]),
        tuple(Channel(number(item["descriptor"]),
                      tuple(number(word) for word in item["stream_u16"]))
              for item in value["channels"]),
        tuple(number(item) for item in value["mapping_u16"]),
        tuple(tuple(int(field) for field in record)
              for record in value["records_s16"]),
        tuple(number(item) for item in value["group_u32"]),
        tuple(int(item) for item in value["bitmap_ci4"]),
    )
    sprite.validate()
    return sprite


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
            args.output.write_text(json.dumps(to_json(decode(args.input.read_bytes())),
                                              indent=2) + "\n")
        else:
            value = json.loads(args.input.read_text())
            if not isinstance(value, dict):
                raise ValueError("TSpr JSON root must be an object")
            args.output.write_bytes(encode(from_json(value)))
    except (KeyError, OSError, TypeError, ValueError, json.JSONDecodeError) as error:
        parser.exit(1, f"madden_tspr: {error}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

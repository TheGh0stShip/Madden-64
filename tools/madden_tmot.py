#!/usr/bin/env python3
"""Decode and encode Madden Football 64 TMot animation containers."""

from __future__ import annotations

import argparse
import json
import struct
from dataclasses import dataclass
from pathlib import Path


JSON_FORMAT = "madden64-tmot-animation/v2"
MAGIC = b"TMot"
VERSION = 0x100
HEADER_SIZE = 0x24


# Channel streams are animation scripts run by memory_arena_update (0x80033B20); the same
# grammar is walked by memory_arena_finalize (0x80033F24, next shown frame) and
# encoded_stream_weight_sum (0x800345E8, total duration).  Stream word 0 is
# {u8 default_duration, u8 blend_group} read by func_80034388 (animation start); the
# following words are commands selected by their top two bits / high byte.
# Op tuples: ("frame", index) ("duration", ticks) ("nop", low14) ("jump", pc)
# ("set_flag", bit) ("set_global", value) ("move_forward", s8) ("face", sector)
# ("move_sideways", s8) ("place", x, y, z) ("sound", id) ("end_release",) ("end",)
CONTROL_OPS = {0x81: "jump", 0x82: "set_flag", 0x84: "set_global",
               0x85: "move_forward", 0x86: "face", 0x87: "move_sideways",
               0x91: "place", 0x92: "sound", 0xBE: "end_release", 0xBF: "end"}
CONTROL_CODES = {name: code for code, name in CONTROL_OPS.items()}
TERMINATORS = {"jump", "end_release", "end"}
OP_ARITY = {"frame": 1, "duration": 1, "nop": 1, "jump": 1, "set_flag": 1,
            "set_global": 1, "move_forward": 1, "face": 1, "move_sideways": 1,
            "place": 3, "sound": 1, "end_release": 0, "end": 0}
OP_FIELDS = {"frame": ("index",), "duration": ("ticks",), "nop": ("value",),
             "jump": ("pc",), "set_flag": ("bit",), "set_global": ("value",),
             "move_forward": ("amount",), "face": ("sector",),
             "move_sideways": ("amount",), "place": ("x", "y", "z"),
             "sound": ("id",), "end_release": (), "end": ()}


def _s8(value: int) -> int:
    return value - 0x100 if value & 0x80 else value


def _u8_of_s8(value: int) -> int:
    if not -0x80 <= value <= 0x7F:
        raise ValueError("TMot signed operand must fit s8")
    return value & 0xFF


def decode_script(words: tuple[int, ...]) -> tuple[int, int, tuple[tuple, ...]]:
    """Return (default_duration, blend_group, ops); rejects unknown commands."""
    if not words:
        raise ValueError("channel stream must not be empty")
    ops = []
    index = 1
    while True:
        if index >= len(words):
            raise ValueError("TMot script has no terminator")
        word = words[index]
        kind = word & 0xC000
        index += 1
        if kind == 0:
            ops.append(("frame", word))
            continue
        if kind == 0xC000:
            ops.append(("duration", word & 0x3FFF))
            continue
        if kind == 0x4000:
            ops.append(("nop", word & 0x3FFF))
            continue
        code, low = word >> 8, word & 0xFF
        name = CONTROL_OPS.get(code)
        if name is None:
            raise ValueError(f"unknown TMot script command 0x{word:04X}")
        if name in ("jump", "set_global", "sound"):
            ops.append((name, low))
        elif name == "set_flag":
            if low & ~3:
                raise ValueError("TMot set_flag uses only bits 0-1")
            ops.append((name, low))
        elif name == "face":
            if low & ~7:
                raise ValueError("TMot face uses only bits 0-2")
            ops.append((name, low))
        elif name in ("move_forward", "move_sideways"):
            ops.append((name, _s8(low)))
        elif name == "place":
            if index >= len(words):
                raise ValueError("truncated TMot place command")
            second = words[index]
            index += 1
            ops.append((name, _s8(low), _s8(second >> 8), _s8(second & 0xFF)))
        else:
            if low:
                raise ValueError("TMot end commands take no operand")
            ops.append((name,))
        if name in TERMINATORS:
            break
    if index != len(words):
        raise ValueError("TMot script has words after its terminator")
    # memory_arena_update sets pc = low byte; pc indexes the command words after the
    # header word (retail loops all jump to 0).  The target must start a command,
    # never the operand word of a place command.
    starts, position = set(), 0
    for op in ops:
        starts.add(position)
        position += 2 if op[0] == "place" else 1
    if ops[-1][0] == "jump" and ops[-1][1] not in starts:
        raise ValueError("TMot jump target is not a command in this script")
    return words[0] >> 8, words[0] & 0xFF, tuple(ops)


def encode_script(channel: "Channel") -> tuple[int, ...]:
    if not 0 <= channel.default_duration <= 0xFF or not 0 <= channel.blend_group <= 0xFF:
        raise ValueError("TMot script header fields must fit u8")
    words = [channel.default_duration << 8 | channel.blend_group]
    if not channel.ops or channel.ops[-1][0] not in TERMINATORS:
        raise ValueError("TMot script must end with jump/end/end_release")
    for position, op in enumerate(channel.ops):
        name = op[0]
        if name not in OP_ARITY or len(op) != 1 + OP_ARITY[name]:
            raise ValueError(f"malformed TMot script op {op!r}")
        if name in TERMINATORS and position != len(channel.ops) - 1:
            raise ValueError("TMot terminator must be the final op")
        args = op[1:]
        if name == "frame":
            if not 0 <= args[0] <= 0x3FFF:
                raise ValueError("TMot frame index must fit 14 bits")
            words.append(args[0])
        elif name in ("duration", "nop"):
            if not 0 <= args[0] <= 0x3FFF:
                raise ValueError("TMot duration/nop operand must fit 14 bits")
            words.append((0xC000 if name == "duration" else 0x4000) | args[0])
        elif name in ("move_forward", "move_sideways"):
            words.append(CONTROL_CODES[name] << 8 | _u8_of_s8(args[0]))
        elif name == "place":
            words.append(0x9100 | _u8_of_s8(args[0]))
            words.append(_u8_of_s8(args[1]) << 8 | _u8_of_s8(args[2]))
        elif name in ("end", "end_release"):
            words.append(CONTROL_CODES[name] << 8)
        else:
            limit = {"set_flag": 3, "face": 7}.get(name, 0xFF)
            if not 0 <= args[0] <= limit:
                raise ValueError(f"TMot {name} operand out of range")
            words.append(CONTROL_CODES[name] << 8 | args[0])
    return tuple(words)


@dataclass(frozen=True)
class Channel:
    descriptor: int
    default_duration: int
    blend_group: int
    ops: tuple[tuple, ...]

    @property
    def words(self) -> tuple[int, ...]:
        return encode_script(self)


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
            decode_script(channel.words)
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

    if channel_data < channel_table + 4 or frame_data < frame_table + 4:
        raise ValueError("TMot table headers overlap the following section")
    channel_count = struct.unpack_from(">I", data, channel_table)[0]
    expected_channel_data = channel_table + 4 + channel_count * 8
    if expected_channel_data != channel_data:
        raise ValueError("TMot channel table size disagrees with its data offset")
    channel_rows = [struct.unpack_from(">II", data, channel_table + 4 + index * 8)
                    for index in range(channel_count)]
    offsets = [row[1] for row in channel_rows]
    if offsets and offsets[0] != channel_data:
        raise ValueError("TMot first channel stream must start at the channel data offset")
    if offsets != sorted(offsets) or any(not channel_data <= value < frame_table
                                         for value in offsets):
        raise ValueError("TMot channel offsets are invalid")
    channels = []
    for index, (descriptor, start) in enumerate(channel_rows):
        end = offsets[index + 1] if index + 1 < len(offsets) else frame_table
        if (end - start) & 1:
            raise ValueError("TMot channel stream is not u16-aligned")
        words = struct.unpack_from(f">{(end - start) // 2}H", data, start)
        if index + 1 == len(offsets) and end & 3:
            raise ValueError("TMot frame table is not 4-byte aligned")
        if (index + 1 == len(offsets) and (start + len(words) * 2 - 2) & 3 == 2
                and len(words) > 1 and words[-1] == 0):
            words = words[:-1]  # u16 alignment pad before the frame table
        duration, group, ops = decode_script(words)
        channels.append(Channel(descriptor, duration, group, ops))

    frame_count = struct.unpack_from(">I", data, frame_table)[0]
    if frame_table + 4 + frame_count * 4 != frame_data:
        raise ValueError("TMot frame-offset table has the wrong size")
    frame_offsets = list(struct.unpack_from(f">{frame_count}I", data, frame_table + 4))
    if frame_offsets != sorted(frame_offsets) or (frame_offsets and frame_offsets[0] != 0) or (
            frame_offsets and frame_data + frame_offsets[-1] > len(data)):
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
    if cursor & 3:
        channel_payloads[-1] += b"\x00\x00"
        cursor += 2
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
                "default_duration": channel.default_duration,
                "blend_group": channel.blend_group,
                "script": [dict(zip(("op",) + OP_FIELDS[op[0]], op))
                           for op in channel.ops],
            }
            for channel in animation.channels
        ],
        "frames": [[list(vector) for vector in frame] for frame in animation.frames],
    }


def _op_from_json(value: dict) -> tuple:
    name = value.get("op")
    if name not in OP_FIELDS or set(value) != {"op", *OP_FIELDS[name]}:
        raise ValueError(f"unknown or malformed TMot script op {value!r}")
    fields = tuple(value[field] for field in OP_FIELDS[name])
    if any(type(field) is not int for field in fields):
        raise ValueError("TMot script operands must be integers")
    return (name, *fields)


def _json_int(value) -> int:
    if type(value) is not int:
        raise ValueError("TMot JSON numeric fields must be integers")
    return value


def from_json(value: dict) -> Animation:
    if value.get("format") != JSON_FORMAT:
        raise ValueError("unsupported TMot JSON format")
    channels_value = value.get("channels")
    frames_value = value.get("frames")
    if not isinstance(channels_value, list) or not isinstance(frames_value, list):
        raise ValueError("TMot channels and frames must be arrays")
    for item in channels_value:
        if not isinstance(item, dict) or set(item) != {
                "descriptor", "default_duration", "blend_group", "script"}:
            raise ValueError("malformed TMot channel JSON")
        if not isinstance(item["script"], list):
            raise ValueError("TMot channel script must be an array")
    channels = tuple(Channel(
        int(item["descriptor"], 0) if isinstance(item["descriptor"], str)
        else _json_int(item["descriptor"]),
        _json_int(item["default_duration"]), _json_int(item["blend_group"]),
        tuple(_op_from_json(op) for op in item["script"]),
    ) for item in channels_value)
    frames = tuple(tuple(tuple(_json_int(component) for component in vector)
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


def derived_positions(data: bytes) -> list[int]:
    """Bytes encode() regenerates from the model: the 0x24 header (magic, version, zero
    flags/reserved, section offsets), channel count, each channel's stream offset (the
    descriptor word is semantic), the u16 alignment pad, frame count + frame offsets,
    and each frame's vector count.  Script words and vectors are semantic."""
    animation = decode(data)
    out = list(range(HEADER_SIZE + 4))
    _, _, _, channel_table, channel_data, _, frame_table, frame_data, _ = struct.unpack_from(">4s8I", data)
    for i in range(len(animation.channels)):
        row = channel_table + 4 + 8 * i
        out += range(row + 4, row + 8)
    payload = sum(2 * len(c.words) for c in animation.channels)
    if (channel_data + payload) & 3:
        out += [frame_table - 2, frame_table - 1]
    out += range(frame_table, frame_data)
    cursor = frame_data
    for frame in animation.frames:
        out += range(cursor, cursor + 4)
        cursor += 4 + 8 * len(frame)
    return out


def account(data: bytes) -> dict:
    """Byte accounting (lane 29); no registered residue for TMot (0)."""
    if encode(decode(data)) != data:
        raise ValueError("TMot record does not round-trip")
    derived = len(derived_positions(data))
    return {"semantic": len(data) - derived, "derived": derived, "residue": 0}


if __name__ == "__main__":
    raise SystemExit(main())

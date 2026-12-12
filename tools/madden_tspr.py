#!/usr/bin/env python3
"""Decode and encode Madden Football 64 TSpr sprite containers."""

from __future__ import annotations

import argparse
import json
import struct
from dataclasses import dataclass
from pathlib import Path


JSON_FORMAT = "madden64-tspr-sprite/v3"
MAGIC = b"TSpr"
VERSION = 0x100
HEADER_SIZE = 0x24
MIRROR_FLAG = 0x4000
DIRECTIONS = 8

# Layout facts derived from the corpus (archive_14 records 1 and 2) and
# enforced on decode, so the encoder can recompute them instead of storing them:
# Field names follow docs/asset_lanes/tspr_consumer_trace.md (lane 9).
#   * hdr+0x08 max_frame_bitmap_bytes == largest frame bitmap in bytes
#   * frame rec[2] packs (width / 4) << 8 | height; CI4 texels, row-major
#   * frame rec[4:6] u32 bitmap_offset (relocated by func_80034768) is the
#     cumulative byte offset in the pixel pool; rec[7] is zero padding
#   * group (hdr+0x1C) = {u32 group_flag; u16 reloc_first; u16 reloc_count};
#     reloc range always covers all frames (0, frame count)
#   * anim_script word0 = {u8 default_duration, u8 blend_group}; then opcodes
#     per encoded_stream_weight_sum (0x800345E8)
#   * mapping section is a list of poses, each 8 u16 direction entries
#     (frame index | 0x4000 mirror flag), zero-padded to a 4-byte boundary
#   * channel tables carry no padding; streams are contiguous
#
# Sprite-state constructor (lane 25, raw overlay1 disassembly; not in src/):
#   func_800998D0(obj a0, desc a1) at overlay1 file offset 0x98CC (vram base 0x80090004).
#   hdr = *(desc+0x00) is the relocated TSpr header:
#     0x800999FC state+0x18 = hdr+0x0C (anim table); 0x80099A04 state+0x1C = hdr+0x14
#     (mapping); 0x80099A1C state+0x20 = hdr+0x18 + 4 (frame records past count).
#   Decode buffer: 0x80099A20..0x80099A64 size = align8(desc+0x0A * desc+0x0C);
#     jal 0x800969D8(2*size) in pool D_80065428 (0xC800 B, allocated 0x80099760);
#     state+0x4C = base, state+0x50 = base+size (double buffer), state+0x54 = state+0x4C.
#   Palette: 0x80099A94/0x80099A98 state+0x64 = desc+0x14 (TLUT pointer from the
#     caller's descriptor, not from the TSpr record). Override at 0x8009983C sets
#     state+0x64 = D_80078458 (flags |= 0x14). Draw (func_8009A760) loads it via
#     func_80009310 (state+0x58 != 0) or func_800093F4, cached in D_80078454.
#   state+0x70 = 0 (0x80099B30) or the clone source desc+0x28 (0x800999E4).
#   hdr+0x08 is NOT read by the constructor (no load from hdr+0x08 in
#     0x800998D0..0x80099C00): the decode buffer is sized from descriptor dims, so
#     hdr+0x08 is an authored size field consistent with (not proven to be) that size.


@dataclass(frozen=True)
class Channel:
    anim_id: int
    default_duration: int
    blend_group: int
    ops: tuple[tuple[str, int], ...]


@dataclass(frozen=True)
class Frame:
    origin_x: int
    origin_y: int
    width: int
    height: int
    format_flags: int
    unk6: int
    texels_ci4: tuple[int, ...]


@dataclass(frozen=True)
class MapEntry:
    frame: int
    mirror: bool


@dataclass(frozen=True)
class Sprite:
    channels: tuple[Channel, ...]
    poses: tuple[tuple[MapEntry, ...], ...]
    frames: tuple[Frame, ...]
    group_flag: int

    def validate(self) -> None:
        if not self.channels:
            raise ValueError("TSpr must have channels")
        for channel in self.channels:
            if not 0 <= channel.anim_id <= 0xFFFFFFFF:
                raise ValueError("TSpr anim_id must fit u32")
            if not (0 <= channel.default_duration <= 0xFF and 0 <= channel.blend_group <= 0xFF):
                raise ValueError("TSpr script header bytes must fit u8")
            for op in channel.ops:
                _op_word(op)
        if not self.frames:
            raise ValueError("TSpr must have frames")
        if any(len(pose) != DIRECTIONS for pose in self.poses):
            raise ValueError("TSpr poses must have eight direction entries")
        for entry in (entry for pose in self.poses for entry in pose):
            if not 0 <= entry.frame < MIRROR_FLAG or not isinstance(entry.mirror, bool):
                raise ValueError("TSpr mapping entry out of range")
        for frame in self.frames:
            if frame.width <= 0 or frame.width % 4 or frame.width // 4 > 0xFF:
                raise ValueError("TSpr frame width must be a positive multiple of 4 <= 1020")
            if not 0 < frame.height <= 0xFF:
                raise ValueError("TSpr frame height must be 1..255")
            for value in (frame.origin_x, frame.origin_y, frame.format_flags, frame.unk6):
                if not -0x8000 <= value <= 0x7FFF:
                    raise ValueError("TSpr frame fields must fit s16")
            if len(frame.texels_ci4) != frame.width * frame.height:
                raise ValueError("TSpr frame texel count disagrees with its size")
            if any(not 0 <= value < 16 for value in frame.texels_ci4):
                raise ValueError("TSpr texel values must fit a nibble")
        if not 0 <= self.group_flag <= 0xFFFFFFFF:
            raise ValueError("TSpr group word must fit u32")


def _unpack_ci4(data: bytes) -> tuple[int, ...]:
    result = []
    for value in data:
        result.extend((value >> 4, value & 0xF))
    return tuple(result)


def _pack_ci4(values: tuple[int, ...]) -> bytes:
    return bytes((values[index] << 4) | values[index + 1]
                 for index in range(0, len(values), 2))


TERMINATORS = {0xBF00: "end_hold", 0x8100: "end_loop", 0x8400: "end_next"}
TERMINATOR_WORDS = {name: word for word, name in TERMINATORS.items()}


def _op_from_word(word: int) -> tuple[str, int]:
    if word < 0x4000:
        return ("frame", word)
    if word == 0x4000:
        return ("flag", 0)
    if word & 0xC000 == 0xC000:
        return ("duration", word & 0x3FFF)
    if word in TERMINATORS:
        return (TERMINATORS[word], 0)
    raise ValueError(f"TSpr anim_script has unknown opcode 0x{word:04X}")


def _op_word(op: tuple[str, int]) -> int:
    kind, arg = op
    if kind == "frame" and 0 <= arg < 0x4000:
        return arg
    if kind == "duration" and 0 <= arg < 0x4000:
        return 0xC000 | arg
    if kind == "flag" and arg == 0:
        return 0x4000
    if kind in TERMINATOR_WORDS and arg == 0:
        return TERMINATOR_WORDS[kind]
    raise ValueError(f"invalid TSpr anim_script op {op!r}")


def _frame_bytes(frame: Frame) -> int:
    return frame.width * frame.height // 2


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
    if table + 4 > channel_data:
        raise ValueError("TSpr channel table truncated")
    count = struct.unpack_from(">I", data, table)[0]
    if table + 4 + count * 8 != channel_data:
        raise ValueError("TSpr channel table has the wrong size")
    rows = [struct.unpack_from(">II", data, table + 4 + index * 8)
            for index in range(count)]
    offsets = [row[1] for row in rows]
    if not rows or offsets[0] != channel_data or any(
            offsets[i] >= offsets[i + 1] for i in range(len(offsets) - 1)) \
            or offsets[-1] >= mapping:
        raise ValueError("TSpr channel offsets are invalid")
    channels = []
    for index, (descriptor, start) in enumerate(rows):
        end = offsets[index + 1] if index + 1 < len(offsets) else mapping
        if (end - start) & 1 or end - start < 2:
            raise ValueError("TSpr channel stream is not u16-aligned")
        script = struct.unpack_from(f">{(end - start) // 2}H", data, start)
        channels.append(Channel(descriptor, script[0] >> 8, script[0] & 0xFF,
                                tuple(_op_from_word(word) for word in script[1:])))
    if (records - mapping) & 1:
        raise ValueError("TSpr mapping section is not u16-aligned")
    words = list(struct.unpack_from(f">{(records - mapping) // 2}H", data, mapping))
    if records % 4:
        raise ValueError("TSpr record table is not 4-byte aligned")
    pad = len(words) % DIRECTIONS
    aligned = (mapping + 2 * (len(words) - pad)) % 4 == 0
    if any(words[len(words) - pad:]) or pad != (0 if aligned else 1):
        raise ValueError("TSpr mapping is not whole poses plus alignment padding")
    if pad:
        del words[-pad:]
    if any(word & ~(MIRROR_FLAG | 0x3FFF) for word in words):
        raise ValueError("TSpr mapping entry has unknown flag bits")
    entries = tuple(MapEntry(word & 0x3FFF, bool(word & MIRROR_FLAG)) for word in words)
    poses = tuple(entries[i:i + DIRECTIONS] for i in range(0, len(entries), DIRECTIONS))
    if records + 4 > group:
        raise ValueError("TSpr record table truncated")
    record_count = struct.unpack_from(">I", data, records)[0]
    if records + 4 + record_count * 16 != group:
        raise ValueError("TSpr record table size disagrees with its count")
    raw_records = [struct.unpack_from(">hhHhIhh", data, records + 4 + i * 16)
                   for i in range(record_count)]
    if bitmap - group != 8:
        raise ValueError("TSpr group metadata is not two u32 values")
    group0, reloc_first, reloc_count = struct.unpack_from(">IHH", data, group)
    if reloc_first != 0 or reloc_count != record_count:
        raise ValueError("TSpr relocation range does not cover all frames")
    pool = data[bitmap:]
    frames = []
    cursor = 0
    for index in range(record_count):
        x, y, packed, flags, offset, unk6, pad7 = raw_records[index]
        width, height = (packed >> 8) * 4, packed & 0xFF
        if offset != cursor or pad7 != 0:
            raise ValueError("TSpr frame bitmap offsets are not contiguous")
        size = width * height // 2
        if cursor + size > len(pool):
            raise ValueError("TSpr frame bitmap overruns the pool")
        frames.append(Frame(x, y, width, height, flags, unk6,
                            _unpack_ci4(pool[cursor:cursor + size])))
        cursor += size
    if cursor != len(pool):
        raise ValueError("TSpr bitmap pool has trailing bytes")
    sprite = Sprite(tuple(channels), poses, tuple(frames), group0)
    sprite.validate()
    if size_field != max(_frame_bytes(frame) for frame in frames):
        raise ValueError("TSpr size field is not the largest frame size")
    if any(entry.frame >= record_count for entry in entries):
        raise ValueError("TSpr mapping references a missing frame")
    return sprite


def _signed16(value: int) -> int:
    value &= 0xFFFF
    return value - 0x10000 if value & 0x8000 else value


def encode(sprite: Sprite) -> bytes:
    sprite.validate()
    table = HEADER_SIZE
    channel_data = table + 4 + len(sprite.channels) * 8
    rows = []
    payloads = []
    cursor = channel_data
    for channel in sprite.channels:
        words = [channel.default_duration << 8 | channel.blend_group]
        words.extend(_op_word(op) for op in channel.ops)
        payload = struct.pack(f">{len(words)}H", *words)
        rows.append((channel.anim_id, cursor))
        payloads.append(payload)
        cursor += len(payload)
    mapping = cursor
    if mapping % 2:
        raise ValueError("TSpr channel data is not u16-aligned")
    map_words = [entry.frame | (MIRROR_FLAG if entry.mirror else 0)
                 for pose in sprite.poses for entry in pose]
    if (mapping + 2 * len(map_words)) % 4:
        map_words.append(0)
    mapping_payload = struct.pack(f">{len(map_words)}H", *map_words)
    records = mapping + len(mapping_payload)
    record_payload = struct.pack(">I", len(sprite.frames))
    offset = 0
    for frame in sprite.frames:
        record_payload += struct.pack(">hhHhIhh", frame.origin_x, frame.origin_y,
                                      (frame.width // 4) << 8 | frame.height,
                                      frame.format_flags, offset, frame.unk6, 0)
        offset += _frame_bytes(frame)
    group = records + len(record_payload)
    if len(sprite.frames) > 0xFFFF:
        raise ValueError("TSpr frame count exceeds u16 relocation count")
    group_payload = struct.pack(">IHH", sprite.group_flag, 0, len(sprite.frames))
    bitmap = group + len(group_payload)
    size_field = max(_frame_bytes(frame) for frame in sprite.frames)
    header = struct.pack(">4s8I", MAGIC, VERSION, size_field, table,
                         channel_data, mapping, records, group, bitmap)
    row_payload = b"".join(struct.pack(">II", *row) for row in rows)
    pool = b"".join(_pack_ci4(frame.texels_ci4) for frame in sprite.frames)
    return (header + struct.pack(">I", len(rows)) + row_payload
            + b"".join(payloads) + mapping_payload + record_payload
            + group_payload + pool)


def to_json(sprite: Sprite) -> dict:
    sprite.validate()
    return {
        "format": JSON_FORMAT,
        "group_flag": sprite.group_flag,
        "anims": [{
            "anim_id": f"0x{channel.anim_id:08X}",
            "default_duration": channel.default_duration,
            "blend_group": channel.blend_group,
            "anim_script": [{kind: arg} if kind in ("frame", "duration") else kind
                            for kind, arg in channel.ops],
        } for channel in sprite.channels],
        "frame_direction_map": [[{"frame": entry.frame, "mirror": entry.mirror}
                   for entry in pose] for pose in sprite.poses],
        "frames": [{
            "origin_x": frame.origin_x, "origin_y": frame.origin_y,
            "width": frame.width, "height": frame.height,
            "format_flags": f"0x{frame.format_flags & 0xFFFF:04X}", "unk6": frame.unk6,
            "rows_ci4": ["".join(f"{value:X}" for value in
                                 frame.texels_ci4[row * frame.width:(row + 1) * frame.width])
                         for row in range(frame.height)],
        } for frame in sprite.frames],
    }


def _strict_int(item) -> int:
    # lane 16 proposal: reject float/bool/str coercion via int()
    if type(item) is not int:
        raise ValueError(f"TSpr JSON expects an integer, got {item!r}")
    return item


def _op_from_json(op) -> tuple[str, int]:
    if isinstance(op, str):
        result = (op, 0)
    elif isinstance(op, dict) and len(op) == 1:
        (kind, arg), = op.items()
        result = (kind, _strict_int(arg))
    else:
        raise ValueError("invalid TSpr anim_script JSON op")
    _op_word(result)
    return result


def from_json(value: dict) -> Sprite:
    if value.get("format") != JSON_FORMAT:
        raise ValueError("unsupported TSpr JSON format")
    number = lambda item: int(item, 0) if isinstance(item, str) else _strict_int(item)
    frames = []
    for item in value["frames"]:
        rows = item["rows_ci4"]
        if len(rows) != _strict_int(item["height"]) or any(
                len(row) != _strict_int(item["width"]) for row in rows):
            raise ValueError("TSpr JSON frame rows disagree with its size")
        frames.append(Frame(
            _strict_int(item["origin_x"]), _strict_int(item["origin_y"]), _strict_int(item["width"]),
            _strict_int(item["height"]), _signed16(number(item["format_flags"])), _strict_int(item["unk6"]),
            tuple(int(ch, 16) for row in rows for ch in row)))
    poses = []
    for pose in value["frame_direction_map"]:
        entries = []
        for item in pose:
            if not isinstance(item["mirror"], bool):
                raise ValueError("TSpr JSON mirror must be boolean")
            entries.append(MapEntry(_strict_int(item["frame"]), item["mirror"]))
        poses.append(tuple(entries))
    sprite = Sprite(
        tuple(Channel(number(item["anim_id"]), _strict_int(item["default_duration"]),
                      _strict_int(item["blend_group"]),
                      tuple(_op_from_json(op) for op in item["anim_script"]))
              for item in value["anims"]),
        tuple(poses),
        tuple(frames),
        number(value["group_flag"]),
    )
    sprite.validate()
    if any(entry.frame >= len(sprite.frames)
           for pose in sprite.poses for entry in pose):
        raise ValueError("TSpr mapping references a missing frame")
    return sprite


def unread_residue_bits(data: bytes) -> int:
    """Bits given zero semantic credit as proven stale/never-initialized memory: none.

    Round 6 (lane 9) reclassification, per policy "authored typed fields are SOURCE
    even if unread": frame unk6 (s16/frame), group_flag (u32) and the per-entry
    mirror bit are authored typed fields emitted in JSON and validated on decode.
    No stale-memory evidence exists for them: unk6 values are structured per frame
    (archive_14 rec1: 11 distinct, rec2: >20 distinct small signed values; no 0xAA/
    0xCD/repeated-fill pattern), group_flag == 1 in both records, and mirror bits are
    set on 21 rec2 entries in facing-symmetric positions (0 in rec1).  The draw-time
    readers (func_80099C04, func_8009A760 & 0x3FFF, 0x80034768) not consuming them
    makes them unread source, not residue.  Derived structure (offsets, size field
    hdr+0x08 = largest frame bitmap, reloc range, record/table counts, padding) is
    recomputed by the encoder and enforced on decode.
    """
    decode(data)  # validate only
    return 0


def unread_residue_bytes(data: bytes) -> int:
    return (unread_residue_bits(data) + 7) // 8


def account(data: bytes) -> dict:
    """Account for authored sprite content and regenerated container structure."""
    sprite = decode(data)
    if encode(sprite) != data:
        raise ValueError("TSpr record does not round-trip")
    _, _, _, _, _, mapping, records, _, _ = struct.unpack_from(">4s8I", data)
    mapping_bytes = DIRECTIONS * 2 * len(sprite.poses)
    mapping_pad = records - mapping - mapping_bytes
    if mapping_pad not in (0, 2):
        raise ValueError("TSpr mapping pad is not 0 or 2 bytes")
    derived = 48 + 4 * len(sprite.channels) + 6 * len(sprite.frames) + mapping_pad
    residue = unread_residue_bytes(data)
    return {"semantic": len(data) - derived - residue,
            "derived": derived, "residue": residue}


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

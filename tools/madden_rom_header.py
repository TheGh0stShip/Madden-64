#!/usr/bin/env python3
"""Decode and encode Madden Football 64's 64-byte N64 cartridge header."""

from __future__ import annotations

import struct


JSON_FORMAT = "n64-cartridge-header/v1"
HEADER_SIZE = 64


def decode(data: bytes) -> dict:
    if len(data) != HEADER_SIZE:
        raise ValueError("N64 cartridge header must be 64 bytes")
    pi, clock, entry, release, crc1, crc2 = struct.unpack_from(">6I", data)
    title_bytes = data[0x20:0x34]
    try:
        title = title_bytes.decode("ascii").rstrip(" ")
        media_format = chr(data[0x3B])
        game_code = data[0x3C:0x3F].decode("ascii")
    except UnicodeDecodeError as error:
        raise ValueError("cartridge header text is not ASCII") from error
    return {
        "format": JSON_FORMAT,
        "pi_bsd_domain_1": f"0x{pi:08X}",
        "clock_rate": f"0x{clock:08X}",
        "entry_point": f"0x{entry:08X}",
        "release": f"0x{release:08X}",
        "crc1": f"0x{crc1:08X}",
        "crc2": f"0x{crc2:08X}",
        "reserved_18": data[0x18:0x20].hex(),
        "title": title,
        "reserved_34": data[0x34:0x3B].hex(),
        "media_format": media_format,
        "game_code": game_code,
        "version": data[0x3F],
    }


def _word(value: object, name: str) -> int:
    try:
        result = int(value, 0) if isinstance(value, str) else int(value)
    except (TypeError, ValueError) as error:
        raise ValueError(f"{name} must be an integer") from error
    if not 0 <= result <= 0xFFFFFFFF:
        raise ValueError(f"{name} must fit u32")
    return result


def encode(source: dict) -> bytes:
    if source.get("format") != JSON_FORMAT:
        raise ValueError("unsupported cartridge-header JSON format")
    title = source.get("title")
    media = source.get("media_format")
    code = source.get("game_code")
    if not isinstance(title, str) or len(title.encode("ascii")) > 20:
        raise ValueError("title must be at most 20 ASCII bytes")
    if not isinstance(media, str) or len(media.encode("ascii")) != 1:
        raise ValueError("media_format must be one ASCII byte")
    if not isinstance(code, str) or len(code.encode("ascii")) != 3:
        raise ValueError("game_code must be three ASCII bytes")
    try:
        reserved_18 = bytes.fromhex(source["reserved_18"])
        reserved_34 = bytes.fromhex(source["reserved_34"])
    except (KeyError, TypeError, ValueError) as error:
        raise ValueError("reserved header fields must be hexadecimal") from error
    if len(reserved_18) != 8 or len(reserved_34) != 7:
        raise ValueError("reserved header fields have invalid lengths")
    version = int(source["version"])
    if not 0 <= version <= 0xFF:
        raise ValueError("version must fit u8")
    words = tuple(_word(source[name], name) for name in (
        "pi_bsd_domain_1", "clock_rate", "entry_point", "release", "crc1", "crc2"))
    return (struct.pack(">6I", *words) + reserved_18
            + title.encode("ascii").ljust(20, b" ") + reserved_34
            + media.encode("ascii") + code.encode("ascii") + bytes((version,)))

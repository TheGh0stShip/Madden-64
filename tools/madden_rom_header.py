#!/usr/bin/env python3
"""Decode and encode Madden Football 64's 64-byte N64 cartridge header."""

from __future__ import annotations

import struct
import zlib


JSON_FORMAT = "n64-cartridge-header/v1"
HEADER_SIZE = 64
CHECKSUM_START = 0x1000
CHECKSUM_END = 0x101000
CIC_6102_IPL3_CRC32 = 0x90BB6CB5
CIC_6102_SEED = 0xF8CA4DDC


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
        "crc": "derived",
        "crc_pin": {"crc1": f"0x{crc1:08X}", "crc2": f"0x{crc2:08X}"},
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
    if source.get("crc") != "derived":
        raise ValueError("cartridge-header CRC must be derived")
    words = tuple(_word(source[name], name) for name in (
        "pi_bsd_domain_1", "clock_rate", "entry_point", "release")) + (0, 0)
    return (struct.pack(">6I", *words) + reserved_18
            + title.encode("ascii").ljust(20, b" ") + reserved_34
            + media.encode("ascii") + code.encode("ascii") + bytes((version,)))


def detect_cic(rom: bytes) -> str:
    """Identify Madden's CIC from the standard 4,032-byte IPL3 fingerprint."""
    if len(rom) < CHECKSUM_END:
        raise ValueError("ROM is too small for N64 header checksum derivation")
    fingerprint = zlib.crc32(rom[0x40:0x1000]) & 0xFFFFFFFF
    if fingerprint != CIC_6102_IPL3_CRC32:
        raise ValueError(f"unsupported IPL3 CRC32 0x{fingerprint:08X}")
    return "6102/7101"


def _rol32(value: int, shift: int) -> int:
    shift &= 31
    return ((value << shift) | (value >> ((32 - shift) & 31))) & 0xFFFFFFFF


def compute_crcs(rom: bytes) -> tuple[int, int]:
    """Compute the CIC-NUS-6102/7101 CRC1/CRC2 pair from ROM data."""
    detect_cic(rom)
    t1 = t2 = t3 = t4 = t5 = t6 = CIC_6102_SEED
    for offset in range(CHECKSUM_START, CHECKSUM_END, 4):
        value = int.from_bytes(rom[offset:offset + 4], "big")
        summed = (t6 + value) & 0xFFFFFFFF
        if summed < t6:
            t4 = (t4 + 1) & 0xFFFFFFFF
        t6 = summed
        t3 ^= value
        rotated = _rol32(value, value)
        t5 = (t5 + rotated) & 0xFFFFFFFF
        if t2 > value:
            t2 ^= rotated
        else:
            t2 ^= t6 ^ value
        t1 = (t1 + (t5 ^ value)) & 0xFFFFFFFF
    return ((t6 ^ t4 ^ t3) & 0xFFFFFFFF,
            (t5 ^ t2 ^ t1) & 0xFFFFFFFF)


def apply_crcs(rom: bytearray, source: dict) -> tuple[int, int]:
    """Derive, optionally pin-check, and write CRC1/CRC2 into a complete ROM."""
    crc1, crc2 = compute_crcs(rom)
    pin = source.get("crc_pin")
    if pin is not None:
        if not isinstance(pin, dict):
            raise ValueError("crc_pin must be an object")
        expected = (_word(pin.get("crc1"), "crc_pin.crc1"),
                    _word(pin.get("crc2"), "crc_pin.crc2"))
        if (crc1, crc2) != expected:
            raise ValueError(
                f"derived header CRC {crc1:08X}/{crc2:08X} differs from pin "
                f"{expected[0]:08X}/{expected[1]:08X}"
            )
    struct.pack_into(">II", rom, 0x10, crc1, crc2)
    return crc1, crc2

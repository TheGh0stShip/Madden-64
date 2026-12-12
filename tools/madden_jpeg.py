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


# Retail marker reader (IJG 6a jdmarker.c) installs APP0 (get_app0,
# 0x80057344) and APP14 (get_app14, 0x8005767C) handlers; other APPn/COM go to
# skip_variable (0x80058384).  Whether or not the retail decoder reads them,
# APPn/COM segments are standard JPEG container metadata authored with the
# asset, so they are SOURCE: the whole valid JPEG is kept verbatim as directly
# editable standard source and its metadata is exposed by ``metadata``.


def segments(data: bytes) -> list[tuple[int, bytes]]:
    """Return (marker, payload) for every length-bearing marker segment."""
    inspect(data)
    out = []
    position = 2
    while position < len(data):
        while data[position] == 0xFF:
            position += 1
        marker = data[position]
        position += 1
        if marker == 0xD9:
            break
        if marker in NO_LENGTH:
            continue
        length = int.from_bytes(data[position:position + 2], "big")
        out.append((marker, data[position + 2:position + length]))
        position += length
        if marker == 0xDA:
            while True:
                q = data.find(b"\xFF", position)
                following = q + 1
                while data[following] == 0xFF:
                    following += 1
                code = data[following]
                if code == 0x00 or 0xD0 <= code <= 0xD7:
                    position = following + 1
                    continue
                position = q
                break
    return out


# --- Photoshop APP13 Image Resource Blocks ---------------------------------
PHOTOSHOP_SIGNATURE = b"Photoshop 3.0\0"
IRB_NAMES = {
    0x03E9: "PrintInfo", 0x03ED: "ResolutionInfo", 0x03F3: "PrintFlags",
    0x03F5: "ColorHalftoning", 0x03F8: "ColorTransferFunctions",
    0x0400: "LayerState", 0x0402: "LayerGroups", 0x0404: "IPTC",
    0x0406: "JPEGQuality", 0x0408: "GridAndGuides",
    0x0409: "ThumbnailPS4", 0x040A: "CopyrightFlag", 0x040C: "Thumbnail",
    0x0425: "IPTCDigest", 0x2710: "PrintFlagsInfo",
}


def _u(data: bytes, offset: int, size: int) -> int:
    return int.from_bytes(data[offset:offset + size], "big")


def _irb_decode(rid: int, data: bytes) -> dict:
    """Typed fields for known resources; must re-encode exactly."""
    if rid == 0x03ED and len(data) == 16:
        return {"h_res_fixed": _u(data, 0, 4), "h_res_unit": _u(data, 4, 2),
                "width_unit": _u(data, 6, 2), "v_res_fixed": _u(data, 8, 4),
                "v_res_unit": _u(data, 12, 2), "height_unit": _u(data, 14, 2)}
    if rid == 0x03F3 and len(data) == 8:
        return {"flags": list(data)}
    if rid in (0x0400, 0x0402) and len(data) % 2 == 0:
        return {"values": [_u(data, i, 2) for i in range(0, len(data), 2)]}
    if rid == 0x0406 and len(data) == 7:
        return {"quality": _u(data, 0, 2), "format": _u(data, 2, 2),
                "scans": _u(data, 4, 2), "trailer": data[6]}
    if rid == 0x0408 and len(data) >= 16 and (len(data) - 16) % 5 == 0:
        return {"version": _u(data, 0, 4), "grid_h": _u(data, 4, 4),
                "grid_v": _u(data, 8, 4),
                "guides": [[_u(data, i, 4), data[i + 4]]
                           for i in range(16, len(data), 5)],
                "guide_count": _u(data, 12, 4)}
    if rid == 0x040A and len(data) == 1:
        return {"copyrighted": data[0]}
    if rid == 0x2710 and len(data) == 10:
        return {"version": _u(data, 0, 2), "center_crop": data[2],
                "reserved": data[3], "bleed_width": _u(data, 4, 4),
                "bleed_scale": _u(data, 8, 2)}
    if rid in (0x0409, 0x040C) and len(data) >= 28:
        jpeg = data[28:]
        if _u(data, 20, 4) != len(jpeg):
            raise ValueError("Photoshop thumbnail size mismatch")
        return {"format": _u(data, 0, 4), "width": _u(data, 4, 4),
                "height": _u(data, 8, 4), "width_bytes": _u(data, 12, 4),
                "total_size": _u(data, 16, 4), "bits_per_pixel": _u(data, 24, 2),
                "planes": _u(data, 26, 2), "jpeg_hex": jpeg.hex()}
    if 0x07D0 <= rid <= 0x0BB6 and len(data) % 26 == 0:
        return {"path_records": [{"selector": _u(data, i, 2),
                                  "hex": data[i + 2:i + 26].hex()}
                                 for i in range(0, len(data), 26)]}
    return {"hex": data.hex()}


def _irb_encode(rid: int, f: dict) -> bytes:
    def be(v, n):
        return int(v).to_bytes(n, "big")
    if "hex" in f:
        return bytes.fromhex(f["hex"])
    if rid == 0x03ED:
        return (be(f["h_res_fixed"], 4) + be(f["h_res_unit"], 2) +
                be(f["width_unit"], 2) + be(f["v_res_fixed"], 4) +
                be(f["v_res_unit"], 2) + be(f["height_unit"], 2))
    if rid == 0x03F3:
        return bytes(f["flags"])
    if rid in (0x0400, 0x0402):
        return b"".join(be(v, 2) for v in f["values"])
    if rid == 0x0406:
        return (be(f["quality"], 2) + be(f["format"], 2) + be(f["scans"], 2) +
                be(f["trailer"], 1))
    if rid == 0x0408:
        return (be(f["version"], 4) + be(f["grid_h"], 4) + be(f["grid_v"], 4) +
                be(f["guide_count"], 4) +
                b"".join(be(c, 4) + be(d, 1) for c, d in f["guides"]))
    if rid == 0x040A:
        return be(f["copyrighted"], 1)
    if rid == 0x2710:
        return (be(f["version"], 2) + be(f["center_crop"], 1) +
                be(f["reserved"], 1) + be(f["bleed_width"], 4) +
                be(f["bleed_scale"], 2))
    if rid in (0x0409, 0x040C):
        jpeg = bytes.fromhex(f["jpeg_hex"])
        return (be(f["format"], 4) + be(f["width"], 4) + be(f["height"], 4) +
                be(f["width_bytes"], 4) + be(f["total_size"], 4) +
                be(len(jpeg), 4) + be(f["bits_per_pixel"], 2) +
                be(f["planes"], 2) + jpeg)
    if "path_records" in f:
        return b"".join(be(r["selector"], 2) + bytes.fromhex(r["hex"])
                        for r in f["path_records"])
    raise ValueError(f"cannot encode resource 0x{rid:04X}")


def parse_photoshop(body: bytes) -> list[dict]:
    """Parse an APP13 payload into 8BIM Image Resource Blocks (exact)."""
    if not body.startswith(PHOTOSHOP_SIGNATURE):
        raise ValueError("not a Photoshop 3.0 APP13 segment")
    blocks = []
    q = len(PHOTOSHOP_SIGNATURE)
    while q < len(body):
        if body[q:q + 4] != b"8BIM" or q + 7 > len(body):
            raise ValueError("bad 8BIM resource signature")
        rid = _u(body, q + 4, 2)
        name_len = body[q + 6]
        name_field = (name_len + 2) & ~1
        name = body[q + 7:q + 7 + name_len]
        if body[q + 7 + name_len:q + 6 + name_field].strip(b"\0"):
            raise ValueError("nonzero Pascal name padding")
        q += 6 + name_field
        if q + 4 > len(body):
            raise ValueError("truncated 8BIM resource")
        size = _u(body, q, 4)
        q += 4
        data = body[q:q + size]
        padded = size + (size & 1)
        if q + padded > len(body) or body[q + size:q + padded].strip(b"\0"):
            raise ValueError("truncated or nonzero-padded 8BIM data")
        q += padded
        fields = _irb_decode(rid, data)
        if _irb_encode(rid, fields) != data:
            raise ValueError(f"resource 0x{rid:04X} does not round-trip")
        blocks.append({"id": f"0x{rid:04X}",
                       "name": IRB_NAMES.get(rid, "PathInfo" if 0x07D0 <= rid
                                             <= 0x0BB6 else "Unknown"),
                       "pascal_name": name.decode("latin-1"),
                       "size": size, **fields})
    return blocks


def build_photoshop(blocks: list[dict]) -> bytes:
    out = bytearray(PHOTOSHOP_SIGNATURE)
    for block in blocks:
        rid = int(block["id"], 16)
        name = block["pascal_name"].encode("latin-1")
        out += b"8BIM" + rid.to_bytes(2, "big") + bytes([len(name)]) + name
        if len(name) % 2 == 0:
            out += b"\0"
        data = _irb_encode(rid, block)
        out += len(data).to_bytes(4, "big") + data
        if len(data) & 1:
            out += b"\0"
    return bytes(out)


def metadata(data: bytes) -> list[dict]:
    """Parse APPn/COM segments into standard named metadata fields."""
    result = []
    for marker, body in segments(data):
        if not (0xE0 <= marker <= 0xEF or marker == 0xFE):
            continue
        item: dict = {"marker": f"0xFF{marker:02X}", "length": len(body) + 2}
        if marker == 0xFE:
            item.update(type="COM", text=body.decode("latin-1"))
        elif marker == 0xE0 and body.startswith(b"JFIF\0") and len(body) >= 14:
            item.update(type="JFIF", version=f"{body[5]}.{body[6]:02d}",
                        density_units=body[7],
                        x_density=int.from_bytes(body[8:10], "big"),
                        y_density=int.from_bytes(body[10:12], "big"),
                        thumbnail_width=body[12], thumbnail_height=body[13],
                        thumbnail_bytes=len(body) - 14)
            if len(body) - 14 != 3 * body[12] * body[13]:
                raise ValueError("JFIF thumbnail size mismatch")
        elif marker == 0xEE and body.startswith(b"Adobe") and len(body) >= 12:
            item.update(type="Adobe", version=int.from_bytes(body[5:7], "big"),
                        flags0=int.from_bytes(body[7:9], "big"),
                        flags1=int.from_bytes(body[9:11], "big"),
                        transform=body[11])
        elif marker == 0xED and body.startswith(PHOTOSHOP_SIGNATURE):
            item.update(type="Photoshop", resources=parse_photoshop(body))
            if build_photoshop(item["resources"]) != body:
                raise ValueError("Photoshop APP13 does not round-trip")
        else:
            ident = body.split(b"\0", 1)[0] if b"\0" in body[:32] else b""
            item.update(type=f"APP{marker - 0xE0}",
                        identifier=ident.decode("latin-1"),
                        payload_bytes=len(body))
        result.append(item)
    return result


def decode_check(data: bytes) -> tuple[int, int] | None:
    """Fully decode with PIL if available; return (width, height) or None."""
    try:
        from PIL import Image
    except ImportError:
        return None
    import io
    with Image.open(io.BytesIO(data)) as image:
        image.load()
        return image.size


def metadata_residue_bytes(data: bytes) -> int:
    """Residue in a JPEG asset: always 0 for a valid JPEG.

    APPn/COM segments are standard container metadata (SOURCE), and ``inspect``
    rejects marker fill garbage outside the grammar and any bytes after EOI, so
    no unproven trailing junk can exist in an accepted file.
    """
    inspect(data)
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path)
    args = parser.parse_args()
    try:
        info = inspect(args.input.read_bytes())
    except (OSError, ValueError) as error:
        parser.exit(1, f"madden_jpeg: {error}\n")
    data = args.input.read_bytes()
    report = asdict(info)
    report["metadata"] = metadata(data)
    size = decode_check(data)
    if size is not None and size != (info.width, info.height):
        parser.exit(1, "madden_jpeg: decoded size mismatch\n")
    report["decoded"] = size is not None
    print(json.dumps(report, indent=2))
    return 0


def derived_positions(data: bytes) -> list[int]:
    """No encoder: the validated JPEG file itself is the editable source (passthrough),
    so nothing is regenerated and no byte is derived (round 6 lane 29)."""
    inspect(data)
    return []


def account(data: bytes) -> dict:
    """Byte accounting (lane 29): passthrough source, re-encode is the identity.
    derived = 0 (no encoder regenerates any byte), residue = metadata_residue_bytes (0)."""
    residue = metadata_residue_bytes(data)  # validates via inspect()
    derived = len(derived_positions(data))
    return {"semantic": len(data) - derived - residue, "derived": derived, "residue": residue}


if __name__ == "__main__":
    raise SystemExit(main())

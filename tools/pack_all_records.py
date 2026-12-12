#!/usr/bin/env python3
"""Rebuild the cartridge from six linked programs and 1,357 record inputs.

Unlike ``pack_rom.py``, this path does not preserve a monolithic non-program
slice. Packing generates the cartridge layout, archive tables, record
alignment, and unused padding. The cartridge header, provenance-established
IPL3 assembly, trailing archive, and every main-archive record are regenerated
from source. Type-1 LZ records use the reconstructed historical compressor; no
extracted token recipe is consumed. The final cartridge must have the pinned
retail digest.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import sys
from pathlib import Path
from tempfile import NamedTemporaryFile

from audit_rom_layout import ROM_SHA256, ROM_SIZE, load_rom, parse_records
import semantic_formats
import madden_tail_archive
import madden_rom_header
import madden_lzta
import madden_record_layout


ROOT = Path(__file__).resolve().parents[1]
BOOT_START = 0x1000
BOOT_SIZE = 0x2D0
PREFIX_SIZE = 0x1000
HEADER_SIZE = 0x40
PROGRAM_RECORDS = {
    (0, 0): "resident",
    (0, 1): "overlay1",
    (0, 2): "overlay2",
    (0, 3): "metadata",
    (0, 4): "overlay4",
    (0, 5): "overlay5",
}
EMPTY_RECORDS = {(8, 0), (14, 26)}


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def read_json(path: Path) -> dict:
    value = json.loads(path.read_text())
    if not isinstance(value, dict):
        raise ValueError(f"{path}: expected a JSON object")
    return value


def verified_asset_entries(manifest: dict, layout) -> dict:
    entries = manifest.get("entries")
    if not isinstance(entries, list) or len(entries) != len(layout.records):
        raise ValueError("expanded-record manifest does not cover every source-layout record")
    by_key = {(int(item["archive"]), int(item["index"])): item for item in entries}
    if len(by_key) != len(entries):
        raise ValueError("expanded-record manifest has duplicate record keys")
    for record in layout.records:
        key = (record.archive, record.index)
        item = by_key.get(key)
        if item is None:
            raise ValueError(f"missing expanded input for archive {key[0]} record {key[1]}")
        expected = {
            "rom_start": record.rom_start, "rom_end": record.rom_end,
            "logical_stored_size": record.logical_stored_size,
            "expanded_size": record.expanded_size, "encoding": record.encoding,
            "kind": record.kind,
        }
        if any(item.get(name) != value for name, value in expected.items()):
            raise ValueError(f"expanded-record manifest disagrees with source layout at {key}")
    return by_key


def extract(rom_path: Path, main_path: Path, assets: Path, output: Path) -> None:
    rom = load_rom(rom_path)
    records, archives = parse_records(rom, main_path.read_bytes())
    source_layout = madden_record_layout.load_layout()
    source_records = [
        (row.archive, row.index, row.rom_start, row.rom_end, row.stored_extent,
         row.logical_stored_size, row.alignment_bytes, row.expanded_size,
         row.flagged, row.encoding, row.kind)
        for row in source_layout.records
    ]
    retail_records = [
        (row.archive, row.index, row.rom_start, row.rom_end, row.stored_size,
         row.logical_stored_size, row.alignment_bytes, row.expanded_size,
         row.flagged, row.encoding, row.kind)
        for row in records
    ]
    if source_records != retail_records:
        raise ValueError("source record layout differs from retail")
    source_archives = [(row.index, row.start, row.end, row.table_size, row.records)
                       for row in source_layout.archives]
    retail_archives = [(row["index"], row["start"], row["end"], row["table_size"],
                        row["records"]) for row in archives]
    if source_archives != retail_archives:
        raise ValueError("source archive layout differs from retail")
    asset_manifest_path = assets / "manifest.json"
    asset_manifest = read_json(asset_manifest_path)
    if asset_manifest.get("format") != "madden64-expanded-records/v3":
        raise ValueError("expanded-record manifest must be regenerated as v3")
    entries = asset_manifest.get("entries")
    if not isinstance(entries, list) or len(entries) != len(records):
        raise ValueError("expanded-record manifest does not cover every record")

    by_key = {(int(item["archive"]), int(item["index"])): item for item in entries}
    layout = []
    for record in records:
        key = (record.archive, record.index)
        item = by_key.get(key)
        if item is None:
            raise ValueError(f"missing expanded input for archive {key[0]} record {key[1]}")
        expected = {
            "rom_start": record.rom_start,
            "rom_end": record.rom_end,
            "logical_stored_size": record.logical_stored_size,
            "expanded_size": record.expanded_size,
            "encoding": record.encoding,
            "kind": record.kind,
        }
        if any(item.get(name) != value for name, value in expected.items()):
            raise ValueError(f"expanded-record manifest disagrees at {key}")
        padding = rom[record.rom_start + record.logical_stored_size:record.rom_end]
        if any(padding):
            raise ValueError(f"record alignment is not zero-filled at {key}")
        layout.append({"archive": key[0], "index": key[1], **expected,
                       "path": item["path"],
                       "flagged": record.flagged,
                       "stored_sha256": item["stored_sha256"],
                       "expanded_sha256": item["expanded_sha256"]})

    output.mkdir(parents=True, exist_ok=True)
    # v3 stored an extracted IPL3 here. Source-built v4 must never silently
    # reuse that legacy binary when an existing build directory is refreshed.
    (output / "ipl3.bin").unlink(missing_ok=True)
    header_source_path = output / "rom-header.json"
    header_source_path.write_text(
        json.dumps(madden_rom_header.decode(rom[:HEADER_SIZE]), indent=2) + "\n")
    archive_layout = [{
        "index": archive["index"],
        "start": archive["start"],
        "end": archive["end"],
        "table_size": archive["table_size"],
        "records": archive["records"],
    } for archive in archives]

    # Prove that every generated archive table word matches retail now, rather
    # than relying only on the final cartridge digest.
    by_archive = {}
    for item in layout:
        by_archive.setdefault(item["archive"], []).append(item)
    for archive in archive_layout:
        rows = sorted(by_archive.get(archive["index"], []),
                      key=lambda item: item["index"])
        if len(rows) != archive["records"]:
            raise ValueError(f"archive {archive['index']} record count changed")
        table = bytearray()
        for item in rows:
            flags = ((item["logical_stored_size"] | 0x80000000)
                     if item["flagged"] else 0)
            table.extend((item["rom_start"] - archive["start"]).to_bytes(4, "big"))
            table.extend(item["expanded_size"].to_bytes(4, "big"))
            table.extend(flags.to_bytes(4, "big"))
        if len(table) != archive["table_size"]:
            raise ValueError(f"archive {archive['index']} table size changed")
        if table != rom[archive["start"]:archive["start"] + len(table)]:
            raise ValueError(f"generated archive {archive['index']} table differs")
    archive_end = max(archive["end"] for archive in archive_layout)
    tail = rom[archive_end:]
    if len(tail) < 12:
        raise ValueError("missing trailing archive table")
    first_tail_offset = int.from_bytes(tail[:4], "big")
    if first_tail_offset == 0 or first_tail_offset % 12:
        raise ValueError("invalid trailing archive table size")
    tail_records = first_tail_offset // 12
    if first_tail_offset > len(tail):
        raise ValueError("trailing archive table exceeds the cartridge")
    last_row = (tail_records - 1) * 12
    last_offset = int.from_bytes(tail[last_row:last_row + 4], "big")
    last_expanded = int.from_bytes(tail[last_row + 4:last_row + 8], "big")
    last_flags = int.from_bytes(tail[last_row + 8:last_row + 12], "big")
    last_logical_size = ((last_flags & 0x7FFFFFFF)
                         if last_flags & 0x80000000 else last_expanded)
    tail_size = last_offset + last_logical_size
    if tail_size > len(tail):
        raise ValueError("trailing archive exceeds the cartridge")
    tail_structure = tail[:tail_size]
    if any(tail[tail_size:]):
        raise ValueError("cartridge padding after trailing structure is not zero-filled")
    tail_source = madden_tail_archive.decode(tail_structure)
    tail_source_path = output / "tail-archive.json"
    tail_source_path.write_text(json.dumps(tail_source, indent=2) + "\n")
    for recipe_path in output.glob("tail-record-*.recipe"):
        recipe_path.unlink()
    manifest = {
        "format": "madden64-full-pack-inputs/v5",
        "rom_sha256": ROM_SHA256,
        "rom_size": ROM_SIZE,
        "header_source": header_source_path.name,
        "header_source_sha256": digest(header_source_path.read_bytes()),
        "ipl3_size": PREFIX_SIZE - HEADER_SIZE,
        "ipl3_sha256": digest(rom[HEADER_SIZE:PREFIX_SIZE]),
        "tail_sha256": digest(tail_structure),
        "tail_source": tail_source_path.name,
        "tail_source_sha256": digest(tail_source_path.read_bytes()),
        "expanded_manifest_sha256": digest(asset_manifest_path.read_bytes()),
    }
    (output / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"prepared {len(layout)} independent record inputs in {output}")


def semantic_sources(path: Path | None, asset_manifest_path: Path) -> dict:
    if path is None:
        return {}
    manifest = read_json(path / "manifest.json")
    if manifest.get("format") != "madden64-semantic-assets/v1":
        raise ValueError("unsupported semantic-asset manifest")
    if manifest.get("expanded_manifest_sha256") != digest(asset_manifest_path.read_bytes()):
        raise ValueError("semantic assets were made from a different expanded manifest")
    entries = manifest.get("entries")
    if not isinstance(entries, list):
        raise ValueError("semantic-asset manifest entries must be a list")
    result = {}
    for item in entries:
        key = (int(item["archive"]), int(item["index"]))
        if key in result:
            raise ValueError(f"duplicate semantic asset at archive {key[0]} record {key[1]}")
        result[key] = item
    return result


def pack(inputs: Path, assets: Path, programs: Path, output: Path,
         semantic_assets: Path | None = None,
         ipl3_path: Path | None = None) -> None:
    manifest = read_json(inputs / "manifest.json")
    if manifest.get("format") not in ("madden64-full-pack-inputs/v4",
                                      "madden64-full-pack-inputs/v5"):
        raise ValueError("unsupported full-pack manifest")
    layout = madden_record_layout.load_layout()
    header_source_path = inputs / manifest["header_source"]
    header_source_bytes = header_source_path.read_bytes()
    if digest(header_source_bytes) != manifest["header_source_sha256"]:
        raise ValueError("ROM-header source differs from its manifest")
    header_source = json.loads(header_source_bytes)
    if not isinstance(header_source, dict):
        raise ValueError("ROM-header source must be an object")
    header = madden_rom_header.encode(header_source)
    if ipl3_path is None:
        raise ValueError("compiled IPL3 input is required")
    ipl3 = ipl3_path.read_bytes()
    if len(ipl3) != manifest["ipl3_size"] or digest(ipl3) != manifest["ipl3_sha256"]:
        raise ValueError("IPL3 input differs from its manifest")
    asset_manifest_path = assets / "manifest.json"
    if digest(asset_manifest_path.read_bytes()) != manifest["expanded_manifest_sha256"]:
        raise ValueError("expanded-record manifest changed after layout extraction")
    asset_manifest = read_json(asset_manifest_path)
    if asset_manifest.get("format") != "madden64-expanded-records/v3":
        raise ValueError("unsupported expanded-record manifest")
    record_inputs = verified_asset_entries(asset_manifest, layout)
    semantic = semantic_sources(semantic_assets, asset_manifest_path)

    if manifest["rom_size"] != ROM_SIZE or manifest["rom_sha256"] != ROM_SHA256:
        raise ValueError("full-pack verification contract changed")
    cartridge = bytearray(ROM_SIZE)
    cartridge[:HEADER_SIZE] = header
    cartridge[HEADER_SIZE:PREFIX_SIZE] = ipl3
    tail_source_path = inputs / manifest["tail_source"]
    tail_source_bytes = tail_source_path.read_bytes()
    if digest(tail_source_bytes) != manifest["tail_source_sha256"]:
        raise ValueError("trailing-archive source differs from its manifest")
    tail_source = json.loads(tail_source_bytes)
    if not isinstance(tail_source, dict):
        raise ValueError("trailing-archive source must be an object")
    tail = madden_tail_archive.encode(tail_source)
    if len(tail) != layout.tail_size or digest(tail) != manifest["tail_sha256"]:
        raise ValueError("ROM trailing-structure input differs from its manifest")
    tail_start = layout.tail_start
    cartridge[tail_start:tail_start + len(tail)] = tail
    boot = (programs / "boot.bin").read_bytes()
    if len(boot) != BOOT_SIZE:
        raise ValueError(f"boot: expected {BOOT_SIZE} bytes, got {len(boot)}")
    start = BOOT_START
    cartridge[start:start + len(boot)] = boot

    for archive in layout.archives:
        table = madden_record_layout.archive_table(layout, archive)
        start = archive.start
        cartridge[start:start + len(table)] = table

    for item in layout.records:
        key = (item.archive, item.index)
        asset_item = record_inputs[key]
        program = PROGRAM_RECORDS.get(key)
        semantic_item = semantic.get(key)
        if program:
            expanded = (programs / f"{program}.bin").read_bytes()
        elif semantic_item is not None:
            if semantic_item.get("kind") != item.kind:
                raise ValueError(f"unsupported semantic source at archive {key[0]} record {key[1]}")
            source_path = semantic_assets / semantic_item["path"]
            source_bytes = source_path.read_bytes()
            if digest(source_bytes) != semantic_item["source_sha256"]:
                raise ValueError(f"semantic source differs at archive {key[0]} record {key[1]}")
            codec = semantic_formats.codec_for(item.kind, key[0], key[1])
            if codec is None:
                raise ValueError(f"unsupported semantic source at archive {key[0]} record {key[1]}")
            expanded = codec.from_source(source_bytes)
        elif key in EMPTY_RECORDS and item.kind == "empty_record":
            expanded = b""
        else:
            raise ValueError(f"no source for archive {key[0]} record {key[1]}")
        if len(expanded) != item.expanded_size or digest(expanded) != asset_item["expanded_sha256"]:
            raise ValueError(f"expanded input differs at archive {key[0]} record {key[1]}")
        if item.encoding == "lz-type-1":
            try:
                stored = madden_lzta.encode(expanded)
            except ValueError as error:
                raise ValueError(
                    f"LZ compression failed at archive {key[0]} record {key[1]}: {error}"
                ) from error
        elif item.encoding == "raw":
            stored = expanded
        else:
            raise ValueError(f"unsupported encoding {item.encoding}")
        if (len(stored) != item.logical_stored_size
                or digest(stored) != asset_item["stored_sha256"]):
            raise ValueError(f"stored stream differs at archive {key[0]} record {key[1]}")
        left, right = item.rom_start, item.rom_end
        cartridge[left:left + len(stored)] = stored
        cartridge[left + len(stored):right] = bytes(right - left - len(stored))

    madden_rom_header.apply_crcs(cartridge, header_source)
    result = digest(cartridge)
    if result != ROM_SHA256:
        raise ValueError(f"rebuilt cartridge differs from retail, SHA-256 {result}")
    output.parent.mkdir(parents=True, exist_ok=True)
    with NamedTemporaryFile(dir=output.parent, delete=False) as temporary:
        temporary_path = Path(temporary.name)
        try:
            temporary.write(cartridge)
            temporary.close()
            temporary_path.replace(output)
        finally:
            temporary_path.unlink(missing_ok=True)
    print(f"packed all records into {output} ({len(cartridge)} bytes, SHA-256 {result})")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    extract_parser = commands.add_parser("extract")
    extract_parser.add_argument("rom", type=Path)
    extract_parser.add_argument("main", type=Path)
    extract_parser.add_argument("assets", type=Path)
    extract_parser.add_argument("output", type=Path)
    pack_parser = commands.add_parser("pack")
    pack_parser.add_argument("inputs", type=Path)
    pack_parser.add_argument("assets", type=Path)
    pack_parser.add_argument("programs", type=Path)
    pack_parser.add_argument("output", type=Path)
    pack_parser.add_argument("--semantic-assets", type=Path)
    pack_parser.add_argument("--ipl3", type=Path, required=True)
    args = parser.parse_args()
    try:
        if args.command == "extract":
            extract(args.rom, args.main, args.assets, args.output)
        else:
            pack(args.inputs, args.assets, args.programs, args.output,
                 args.semantic_assets, args.ipl3)
    except (KeyError, OSError, TypeError, ValueError, json.JSONDecodeError) as error:
        parser.exit(1, f"pack_all_records: {error}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

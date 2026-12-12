#!/usr/bin/env python3
"""Rebuild the cartridge from six linked programs and 1,357 record inputs.

Unlike ``pack_rom.py``, this path does not preserve a monolithic non-program
slice. Packing generates the cartridge layout, archive tables, record
alignment, and unused padding. The cartridge header, provenance-established
IPL3 assembly, trailing archive, and every main-archive record are regenerated
from source or expanded inputs. Type-1 LZ records additionally use their token
recipes. The final cartridge must have the pinned retail digest.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import sys
from pathlib import Path
from tempfile import NamedTemporaryFile

from n64dk.assets import lzta

from audit_rom_layout import ROM_SHA256, ROM_SIZE, load_rom, parse_records
import madden_texture
import madden_jpeg
import madden_tmot
import madden_tspr
import madden_tail_archive
import madden_rom_header


ROOT = Path(__file__).resolve().parents[1]
BOOT_START = 0x1000
BOOT_SIZE = 0x2D0
PREFIX_SIZE = 0x1000
HEADER_SIZE = 0x40
PROGRAM_RECORDS = {
    (0, 0): "resident",
    (0, 1): "overlay1",
    (0, 2): "overlay2",
    (0, 4): "overlay4",
    (0, 5): "overlay5",
}


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def read_json(path: Path) -> dict:
    value = json.loads(path.read_text())
    if not isinstance(value, dict):
        raise ValueError(f"{path}: expected a JSON object")
    return value


def extract(rom_path: Path, main_path: Path, assets: Path, output: Path) -> None:
    rom = load_rom(rom_path)
    records, archives = parse_records(rom, main_path.read_bytes())
    asset_manifest_path = assets / "manifest.json"
    asset_manifest = read_json(asset_manifest_path)
    if asset_manifest.get("format") != "madden64-expanded-records/v2":
        raise ValueError("expanded-record manifest must be regenerated as v2")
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
                       "path": item["path"], "recipe": item.get("recipe"),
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
    tail_source, tail_recipes = madden_tail_archive.decode(tail_structure)
    tail_source_path = output / "tail-archive.json"
    tail_source_path.write_text(json.dumps(tail_source, indent=2) + "\n")
    tail_recipe_rows = []
    for index, recipe in enumerate(tail_recipes):
        recipe_path = output / f"tail-record-{index}.recipe"
        recipe_path.write_bytes(recipe)
        tail_recipe_rows.append({"path": recipe_path.name,
                                 "sha256": digest(recipe)})
    manifest = {
        "format": "madden64-full-pack-inputs/v4",
        "rom_sha256": ROM_SHA256,
        "rom_size": ROM_SIZE,
        "header_source": header_source_path.name,
        "header_source_sha256": digest(header_source_path.read_bytes()),
        "ipl3_size": PREFIX_SIZE - HEADER_SIZE,
        "ipl3_sha256": digest(rom[HEADER_SIZE:PREFIX_SIZE]),
        "tail_start": archive_end,
        "tail_size": tail_size,
        "tail_sha256": digest(tail_structure),
        "tail_source": tail_source_path.name,
        "tail_source_sha256": digest(tail_source_path.read_bytes()),
        "tail_recipes": tail_recipe_rows,
        "boot_start": BOOT_START,
        "boot_size": BOOT_SIZE,
        "expanded_manifest_sha256": digest(asset_manifest_path.read_bytes()),
        "archives": archive_layout,
        "records": layout,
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
    if manifest.get("format") != "madden64-full-pack-inputs/v4":
        raise ValueError("unsupported full-pack manifest")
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
    semantic = semantic_sources(semantic_assets, asset_manifest_path)

    cartridge = bytearray(manifest["rom_size"])
    cartridge[:HEADER_SIZE] = header
    cartridge[HEADER_SIZE:PREFIX_SIZE] = ipl3
    tail_source_path = inputs / manifest["tail_source"]
    tail_source_bytes = tail_source_path.read_bytes()
    if digest(tail_source_bytes) != manifest["tail_source_sha256"]:
        raise ValueError("trailing-archive source differs from its manifest")
    tail_source = json.loads(tail_source_bytes)
    if not isinstance(tail_source, dict):
        raise ValueError("trailing-archive source must be an object")
    tail_recipes = []
    for item in manifest["tail_recipes"]:
        recipe = (inputs / item["path"]).read_bytes()
        if digest(recipe) != item["sha256"]:
            raise ValueError("trailing-archive recipe differs from its manifest")
        tail_recipes.append(recipe)
    tail = madden_tail_archive.encode(tail_source, tuple(tail_recipes))
    if len(tail) != manifest["tail_size"] or digest(tail) != manifest["tail_sha256"]:
        raise ValueError("ROM trailing-structure input differs from its manifest")
    tail_start = manifest["tail_start"]
    cartridge[tail_start:tail_start + len(tail)] = tail
    boot = (programs / "boot.bin").read_bytes()
    if len(boot) != manifest["boot_size"]:
        raise ValueError(f"boot: expected {manifest['boot_size']} bytes, got {len(boot)}")
    start = manifest["boot_start"]
    cartridge[start:start + len(boot)] = boot

    by_archive = {}
    for item in manifest["records"]:
        by_archive.setdefault(item["archive"], []).append(item)
    for archive in manifest["archives"]:
        rows = sorted(by_archive.get(archive["index"], []),
                      key=lambda item: item["index"])
        if len(rows) != archive["records"]:
            raise ValueError(f"archive {archive['index']} record count differs")
        table = bytearray()
        for item in rows:
            flags = ((item["logical_stored_size"] | 0x80000000)
                     if item["flagged"] else 0)
            table.extend((item["rom_start"] - archive["start"]).to_bytes(4, "big"))
            table.extend(item["expanded_size"].to_bytes(4, "big"))
            table.extend(flags.to_bytes(4, "big"))
        if len(table) != archive["table_size"]:
            raise ValueError(f"archive {archive['index']} table size differs")
        start = archive["start"]
        cartridge[start:start + len(table)] = table

    for item in manifest["records"]:
        key = (item["archive"], item["index"])
        program = PROGRAM_RECORDS.get(key)
        semantic_item = semantic.get(key)
        if program:
            expanded = (programs / f"{program}.bin").read_bytes()
        elif semantic_item is not None:
            if semantic_item.get("kind") != item["kind"]:
                raise ValueError(f"unsupported semantic source at archive {key[0]} record {key[1]}")
            source_path = semantic_assets / semantic_item["path"]
            source_bytes = source_path.read_bytes()
            if digest(source_bytes) != semantic_item["source_sha256"]:
                raise ValueError(f"semantic source differs at archive {key[0]} record {key[1]}")
            if item["kind"] == "texture":
                source = json.loads(source_bytes)
                if not isinstance(source, dict):
                    raise ValueError(f"semantic texture is not an object at {key}")
                expanded = madden_texture.encode(madden_texture.from_json(source))
            elif item["kind"] == "jpeg_image":
                madden_jpeg.inspect(source_bytes)
                expanded = source_bytes
            elif item["kind"] == "tmot_animation":
                source = json.loads(source_bytes)
                if not isinstance(source, dict):
                    raise ValueError(f"semantic TMot source is not an object at {key}")
                expanded = madden_tmot.encode(madden_tmot.from_json(source))
            elif item["kind"] == "tspr_sprite":
                source = json.loads(source_bytes)
                if not isinstance(source, dict):
                    raise ValueError(f"semantic TSpr source is not an object at {key}")
                expanded = madden_tspr.encode(madden_tspr.from_json(source))
            else:
                raise ValueError(f"unsupported semantic source at archive {key[0]} record {key[1]}")
        else:
            expanded = (assets / item["path"]).read_bytes()
        if len(expanded) != item["expanded_size"] or digest(expanded) != item["expanded_sha256"]:
            raise ValueError(f"expanded input differs at archive {key[0]} record {key[1]}")
        if item["encoding"] == "lz-type-1":
            recipe_path = item.get("recipe")
            if not recipe_path:
                raise ValueError(f"missing LZ recipe at archive {key[0]} record {key[1]}")
            stored = lzta.repack(expanded, (assets / recipe_path).read_bytes())
        elif item["encoding"] == "raw":
            stored = expanded
        else:
            raise ValueError(f"unsupported encoding {item['encoding']}")
        if (len(stored) != item["logical_stored_size"]
                or digest(stored) != item["stored_sha256"]):
            raise ValueError(f"stored stream differs at archive {key[0]} record {key[1]}")
        left, right = item["rom_start"], item["rom_end"]
        cartridge[left:left + len(stored)] = stored
        cartridge[left + len(stored):right] = bytes(right - left - len(stored))

    result = digest(cartridge)
    if result != manifest["rom_sha256"]:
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

#!/usr/bin/env python3
"""Pack linked program images with the cartridge's extracted non-program data."""

import argparse
import csv
import hashlib
from dataclasses import dataclass
from pathlib import Path
from tempfile import NamedTemporaryFile

from n64dk.assets import lzta

from audit_rom_layout import ROOT, ROM_SHA256, ROM_SIZE, load_rom


@dataclass(frozen=True)
class ProgramPart:
    name: str
    start: int
    stored_size: int
    payload_size: int

    @property
    def end(self) -> int:
        return self.start + self.stored_size


def program_parts() -> list[ProgramPart]:
    names = {"0": "resident", "1": "overlay1", "2": "overlay2",
             "4": "overlay4", "5": "overlay5"}
    parts = [ProgramPart("boot", 0x1000, 0x2D0, 0x2D0)]
    with (ROOT / "config/us/rom_files.tsv").open(newline="") as ledger:
        for row in csv.DictReader(ledger, delimiter="\t"):
            if row["archive"] != "0" or row["index"] not in names:
                continue
            if row["encoding"] != "lz-type-1":
                raise ValueError(f"unexpected program encoding for record {row['index']}")
            parts.append(ProgramPart(
                names[row["index"]], int(row["rom_start"], 0),
                int(row["logical_stored_size"]), int(row["expanded_size"]),
            ))
    parts.sort(key=lambda part: part.start)
    if {part.name for part in parts[1:]} != set(names.values()) or len(parts) != len(names) + 1:
        raise ValueError("program record ledger is incomplete")
    if any(left.end > right.start for left, right in zip(parts, parts[1:])) or parts[-1].end > ROM_SIZE:
        raise ValueError("program records overlap or extend outside the cartridge")
    return parts


def extract_inputs(rom_path: Path, directory: Path) -> None:
    rom = load_rom(rom_path)
    parts = program_parts()
    preserved = bytearray()
    recipes = {}
    cursor = 0
    for part in parts:
        preserved.extend(rom[cursor:part.start])
        cursor = part.end
        if part.name == "boot":
            continue
        decoded = lzta.decode(rom[part.start:part.end], max_output=part.payload_size)
        if decoded.consumed != part.stored_size or len(decoded.data) != part.payload_size:
            raise ValueError(f"{part.name}: packed stream disagrees with the record ledger")
        recipes[part.name] = decoded.recipe
    preserved.extend(rom[cursor:])
    directory.mkdir(parents=True, exist_ok=True)
    (directory / "non-program.bin").write_bytes(preserved)
    for name, recipe in recipes.items():
        (directory / f"{name}.lzta-recipe").write_bytes(recipe)


def pack_rom(inputs: Path, programs: Path, output: Path) -> None:
    parts = program_parts()
    preserved = (inputs / "non-program.bin").read_bytes()
    if len(preserved) != ROM_SIZE - sum(part.stored_size for part in parts):
        raise ValueError("non-program input disagrees with the cartridge layout")

    cartridge = bytearray()
    cursor = 0
    for part in parts:
        gap = part.start - len(cartridge)
        cartridge.extend(preserved[cursor:cursor + gap])
        cursor += gap
        payload = (programs / f"{part.name}.bin").read_bytes()
        if len(payload) != part.payload_size:
            raise ValueError(f"{part.name}: expected {part.payload_size} linked bytes, got {len(payload)}")
        if part.name == "boot":
            stored = payload
        else:
            recipe = (inputs / f"{part.name}.lzta-recipe").read_bytes()
            try:
                stored = lzta.repack(payload, recipe)
            except lzta.LztaError as error:
                raise ValueError(f"{part.name}: {error}") from error
        if len(stored) != part.stored_size:
            raise ValueError(f"{part.name}: expected {part.stored_size} stored bytes, got {len(stored)}")
        cartridge.extend(stored)
    cartridge.extend(preserved[cursor:])
    digest = hashlib.sha256(cartridge).hexdigest()
    if digest != ROM_SHA256:
        raise ValueError(f"packed cartridge differs from retail, SHA-256 {digest}")

    output.parent.mkdir(parents=True, exist_ok=True)
    with NamedTemporaryFile(dir=output.parent, delete=False) as temporary:
        temporary_path = Path(temporary.name)
        try:
            temporary.write(cartridge)
            temporary.close()
            temporary_path.replace(output)
        finally:
            temporary_path.unlink(missing_ok=True)
    print(f"packed {output} ({len(cartridge)} bytes, SHA-256 {digest})")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    extract = commands.add_parser("extract")
    extract.add_argument("rom", type=Path)
    extract.add_argument("inputs", type=Path)
    pack = commands.add_parser("pack")
    pack.add_argument("inputs", type=Path)
    pack.add_argument("programs", type=Path)
    pack.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        if args.command == "extract":
            extract_inputs(args.rom, args.inputs)
        else:
            pack_rom(args.inputs, args.programs, args.output)
    except (ValueError, OSError) as error:
        parser.exit(1, f"pack_rom: {error}\n")


if __name__ == "__main__":
    main()

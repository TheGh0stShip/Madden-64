#!/usr/bin/env python3
"""Link the reviewed program windows and compare their digests with both retail views."""

import argparse
from hashlib import sha256
from pathlib import Path
import re
from struct import pack_into, unpack_from
from tempfile import TemporaryDirectory

from n64dk.elf import R_MIPS_32
from n64dk.match.compare import ALIASES, COMPARED
from n64dk.match.manifest import DIGEST
from n64dk.match.source_image import _prepare, gaps, link_windows
from n64dk.match.toolchain import load_config

from link_programs import (
    BASES, CONFIG, ROOT, compiled_data_exports, handwritten_ranges, image_symbols,
    program_data_symbols, source_spans,
)
from verify_data import read_manifest


RESIDENT_RAW = ROOT / "build/us/extracted_records/archive_00/record_0000.resident.bin"
AUDIT = ROOT / "build/us/audit"
ROM = ROOT / "Madden Football 64 (USA).z64"
IMAGES = ("boot", "resident", "overlay1", "overlay2", "overlay4", "overlay5")


def read_windows(path, base):
    windows = []
    previous_end = base
    for line in path.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        start, end, count, digest = line.split("\t")
        start, end, count = int(start, 0), int(end, 0), int(count)
        if not previous_end <= start < end or count <= 0 or not DIGEST.match(digest):
            raise ValueError(f"{path}: invalid or overlapping window at 0x{start:08X}")
        windows.append((start, end, count, digest))
        previous_end = end
    if not windows:
        raise ValueError(f"{path}: no source-link windows")
    return windows


def reproduce_companions(span, compiled, data_owner, data_section, relocations, symbols, owned_windows=(),
                         external_objects=None):
    elf, bases, primary = compiled
    unit = span.unit
    witnesses = []
    for section in elf.sections:
        if section.name == primary or section.name not in (*COMPARED, ".rdata") or not section.data:
            continue
        address = bases.get(section.name)
        if address is None:
            raise ValueError(f"{unit.name}: unplaced initialized {section.name}")
        if any(start <= address < end for start, end in owned_windows):
            continue
        native = elf.relocate(section.name, bases, {**symbols, **unit.spec.symbols})
        size = unit.section_sizes.get(section.name, unit.section_sizes.get(ALIASES.get(section.name), len(native)))
        offset = address - data_owner.unit.vram
        end = offset + size
        if not 0 < size <= len(native) or any(native[size:]) or not 0 <= offset < end <= data_owner.unit.size:
            raise ValueError(f"{unit.name}: no independent initialized owner for 0x{address:08X}+0x{size:X}")
        independent = bytearray(data_section.data[offset:end])
        for position, kind, symbol, addend in relocations:
            if not offset <= position < end:
                continue
            if kind != R_MIPS_32 or position + 4 > end:
                raise ValueError(f"{unit.name}: unsupported companion relocation at +0x{position:X}")
            local_data = symbol.section == data_section.index
            external = external_objects.get(symbol.name) if external_objects else None
            if local_data:
                value = data_owner.unit.vram + symbol.value
            elif external is not None:
                value, _ = external
            elif re.match(r"D_[0-9A-Fa-f]{8}\Z", symbol.name):
                value = int(symbol.name[2:], 16)
            else:
                raise ValueError(f"{unit.name}: unknown companion target {symbol.name}")
            slot = position - offset
            implicit, = unpack_from(">I", independent, slot)
            pointer = (value + (implicit if addend is None else addend)) & 0xFFFFFFFF
            local_pointer = local_data and address <= pointer < address + size
            external_pointer = external is not None and external[0] <= pointer < external[0] + external[1]
            if not (unit.vram <= pointer < unit.vram + unit.size or local_pointer or external_pointer):
                raise ValueError(f"{unit.name}: companion pointer 0x{pointer:08X} is outside the routine and the verified data objects")
            pack_into(">I", independent, slot, pointer)
        if independent != native[:size]:
            raise ValueError(f"{unit.name}: compiler data disagrees with its resident source")
        witnesses.append((address, bytes(independent)))
    return witnesses


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", choices=IMAGES, default="resident")
    parser.add_argument("--manifest", type=Path)
    parser.add_argument("--raw", type=Path)
    parser.add_argument("--composite", type=Path)
    args = parser.parse_args()

    image = args.image
    if image == "boot":
        if args.composite:
            parser.error("the boot program is verified against the cartridge image")
        paths = ((args.raw or ROM, BASES[image] - 0x1000),)
    elif image == "resident":
        paths = ((args.raw or RESIDENT_RAW, BASES[image]),
                 (args.composite or AUDIT / "overlay_2_composite.z64", 0x7FFFF400))
    else:
        bank = image[-1]
        paths = ((args.raw or AUDIT / f"overlay_{bank}.z64", BASES[image] - 0x1000),
                 (args.composite or AUDIT / f"overlay_{bank}_composite.z64", 0x7FFFF400))

    window_manifest = args.manifest or CONFIG / f"linked_{image}_windows.tsv"
    windows = read_windows(window_manifest, BASES[image])
    data_rows = read_manifest(CONFIG / "matching_data_units.tsv") + read_manifest(CONFIG / "matching_in_text_data_units.tsv")
    handwritten = handwritten_ranges()
    resident, _ = source_spans("resident", BASES["resident"], handwritten, data_rows)
    spans = resident if image == "resident" else source_spans(image, BASES[image], handwritten, data_rows)[0]
    data_owner = next(span for span in resident if span.unit.name == "src/data/resident/low_rodata.c")
    cfg = load_config(ROOT)
    symbols = image_symbols(image, [])
    images = tuple((path.read_bytes(), delta) for path, delta in paths)
    placements = tuple((start, end) for start, end, _, _ in windows)
    selected = []
    for start, end, count, _ in windows:
        row = [span for span in spans if start <= span.unit.vram and span.unit.vram + span.unit.size <= end]
        if len(row) != count or gaps(start, end - start, row):
            raise ValueError(f"{image} manifest no longer owns 0x{start:08X}..0x{end:08X}")
        selected.extend(row)
    symbols = {**program_data_symbols(image, selected, data_rows, handwritten, cfg), **symbols}

    with TemporaryDirectory(prefix="madden64-program-windows-") as directory:
        work = Path(directory)
        owner_elf, _, owner_section_name = _prepare(data_owner, cfg, work / "resident")
        owner_section = owner_elf.section(owner_section_name)
        relocations = [(offset, kind, owner_elf.symbols[index], addend)
                       for offset, kind, index, addend in owner_elf.relocations(owner_section)]
        typed_owner = next(span for span in resident if span.unit.name == "src/data/resident/data.c")
        external_objects = compiled_data_exports(typed_owner, cfg, work / "resident-data")
        witnesses = []
        for span in selected:
            if span.section == ".text" and any(name in (*COMPARED, ".rdata") for name in span.unit.spec.section_bases):
                compiled = _prepare(span, cfg, work / f"{span.unit.vram:08X}")
                witnesses.extend(reproduce_companions(
                    span, compiled, data_owner, owner_section, relocations, symbols, placements, external_objects,
                ))
        linked = link_windows(tuple((start, end - start) for start, end in placements),
                              selected, cfg, symbols, tuple(witnesses))
        for start, _, _, digest in windows:
            if sha256(linked[start]).hexdigest() != digest:
                raise ValueError(f"{image} window digest differs at 0x{start:08X}")
        header_address = BASES["resident"]
        archive = b""
        if image == "resident" and header_address in linked:
            boot = source_spans("boot", BASES["boot"], handwritten, data_rows)[0]
            table = next(span for span in boot if span.unit.name == "src/data/loader/archive_boundary_table.c")
            start, size = table.unit.vram, table.unit.size
            archive = link_windows(((start, size),), [table], cfg, {})[start]
        for address, payload in [*linked.items(), *witnesses]:
            for index, (reference, delta) in enumerate(images):
                offset = address - delta
                if index == 0 and image.startswith("overlay") and address < delta:
                    continue
                # The loader overwrites the raw resident header with the archive table.
                expected = archive + payload[len(archive):] if index == 1 and address == header_address else payload
                if offset < 0 or reference[offset:offset + len(expected)] != expected:
                    raise ValueError(f"{image} window or companion differs at 0x{address:08X}")

    count = sum(count for _, _, count, _ in windows)
    size = sum(end - start for start, end, _, _ in windows)
    print(f"Verified {len(windows)} {image} windows, {count} source units, {size} bytes")


if __name__ == "__main__":
    main()

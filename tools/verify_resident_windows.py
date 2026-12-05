#!/usr/bin/env python3
"""Link the reviewed resident windows and compare their digests with both retail views."""

import argparse
from hashlib import sha256
from pathlib import Path
import re
from struct import pack_into, unpack_from
from tempfile import TemporaryDirectory

from n64dk.elf import R_MIPS_32
from n64dk.match.compare import ALIASES, COMPARED
from n64dk.match.manifest import DIGEST
from n64dk.match.source_image import _prepare, gaps, link_image
from n64dk.match.toolchain import load_config

from link_programs import BASES, CONFIG, ROOT, handwritten_ranges, image_symbols, source_spans
from verify_data import read_manifest


MANIFEST = CONFIG / "linked_resident_windows.tsv"
RAW = ROOT / "build/us/extracted_records/archive_00/record_0000.resident.bin"
COMPOSITE = ROOT / "build/us/audit/overlay_2_composite.z64"


def read_windows(path):
    windows = []
    previous_end = BASES["resident"]
    for line in path.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        start, end, count, digest = line.split("\t")
        start, end, count = int(start, 0), int(end, 0), int(count)
        if not previous_end <= start < end or start % 4 or end % 4 or count <= 0 or not DIGEST.match(digest):
            raise ValueError(f"{path}: invalid or overlapping window at 0x{start:08X}")
        windows.append((start, end, count, digest))
        previous_end = end
    if not windows:
        raise ValueError(f"{path}: no source-link windows")
    return windows


def reproduce_companions(span, compiled, data_owner, data_section, relocations, symbols):
    elf, bases, primary = compiled
    unit = span.unit
    witnesses = []
    for section in elf.sections:
        if section.name == primary or section.name not in (*COMPARED, ".rdata") or not section.data:
            continue
        address = bases.get(section.name)
        if address is None:
            raise ValueError(f"{unit.name}: unplaced initialized {section.name}")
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
            if symbol.section == data_section.index:
                value = data_owner.unit.vram + symbol.value
            elif re.match(r"D_[0-9A-Fa-f]{8}\Z", symbol.name):
                value = int(symbol.name[2:], 16)
            else:
                raise ValueError(f"{unit.name}: unknown companion target {symbol.name}")
            slot = position - offset
            implicit, = unpack_from(">I", independent, slot)
            pointer = (value + (implicit if addend is None else addend)) & 0xFFFFFFFF
            if not unit.vram <= pointer < unit.vram + unit.size:
                raise ValueError(f"{unit.name}: companion pointer 0x{pointer:08X} is outside the routine")
            pack_into(">I", independent, slot, pointer)
        if independent != native[:size]:
            raise ValueError(f"{unit.name}: compiler data disagrees with its resident source")
        witnesses.append((address, bytes(independent)))
    return witnesses


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--manifest", type=Path, default=MANIFEST)
    parser.add_argument("--raw", type=Path, default=RAW)
    parser.add_argument("--composite", type=Path, default=COMPOSITE)
    args = parser.parse_args()

    windows = read_windows(args.manifest)
    data_rows = read_manifest(CONFIG / "matching_data_units.tsv")
    spans, _ = source_spans("resident", BASES["resident"], handwritten_ranges(), data_rows)
    code = [span for span in spans if span.section == ".text" and span.unit.source.suffix == ".c"]
    data_owner = next(span for span in spans if span.unit.name == "src/data/resident/low_rodata.c")
    cfg = load_config(ROOT)
    symbols = image_symbols("resident", [])
    images = ((args.raw.read_bytes(), BASES["resident"]), (args.composite.read_bytes(), 0x7FFFF400))

    with TemporaryDirectory(prefix="madden64-resident-windows-") as directory:
        work = Path(directory)
        owner_elf, _, owner_section_name = _prepare(data_owner, cfg, work / "resident")
        owner_section = owner_elf.section(owner_section_name)
        relocations = [(offset, kind, owner_elf.symbols[index], addend)
                       for offset, kind, index, addend in owner_elf.relocations(owner_section)]
        for start, end, count, digest in windows:
            selected = [span for span in code if start <= span.unit.vram < end]
            if len(selected) != count or gaps(start, end - start, selected):
                raise ValueError(f"resident manifest no longer owns 0x{start:08X}..0x{end:08X}")
            witnesses = []
            for span in selected:
                if not any(name in (*COMPARED, ".rdata") for name in span.unit.spec.section_bases):
                    continue
                compiled = _prepare(span, cfg, work / f"{span.unit.vram:08X}")
                witnesses.extend(reproduce_companions(span, compiled, data_owner, owner_section, relocations, symbols))
            linked = link_image(start, end - start, selected, cfg, symbols, tuple(witnesses))
            if sha256(linked).hexdigest() != digest:
                raise ValueError(f"resident window digest differs at 0x{start:08X}")
            for address, payload in [(start, linked), *witnesses]:
                for image, delta in images:
                    offset = address - delta
                    if offset < 0 or image[offset:offset + len(payload)] != payload:
                        raise ValueError(f"resident window or companion differs at 0x{address:08X}")

    count = sum(count for _, _, count, _ in windows)
    size = sum(end - start for start, end, _, _ in windows)
    print(f"Verified {len(windows)} resident windows, {count} source units, {size} bytes")


if __name__ == "__main__":
    main()

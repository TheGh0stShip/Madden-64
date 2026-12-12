#!/usr/bin/env python3
"""Build every program and metadata payload from reviewed source manifests."""

import argparse
import hashlib
import re
import shlex
import tomllib
from dataclasses import replace
from pathlib import Path
from tempfile import NamedTemporaryFile, TemporaryDirectory

from n64dk.elf import Elf
from n64dk.match import manifest, symbols
from n64dk.match.compare import COMPARED
from n64dk.match.pipeline import build, split_flags
from n64dk.match.proof import flag_escapes
from n64dk.match.provenance import scan_c_file
from n64dk.match.source_image import SourceSpan, _prepare, gaps, link_image
from n64dk.match.toolchain import load_config

from generate_decomp_report import (
    contains_instruction_asm,
    is_original_inline_asm,
    GENERIC_ASSEMBLER_NORMALIZERS,
)
from pack_rom import ROOT, program_parts
from verify_data import FLAGS, read_manifest

CONFIG = ROOT / "config/us"
ADDRESS_NAMED_SYMBOL = re.compile(r"\b(?:func|D)_[0-9A-Fa-f]{8}\b")
BASES = {
    "boot": 0x80200400, "resident": 0x80000400,
    "overlay1": 0x8008B8E0, "overlay2": 0x8008B8E0,
    "overlay4": 0x800C5F48, "overlay5": 0x800C5F48,
}
CODE_MANIFESTS = {
    "boot": (("matching_loader_kmc_units.tsv", "kmc"), ("matching_loader_asm_units.tsv", "as")),
    "resident": (("matching_ido_sources.tsv", "ido5.3"), ("matching_kmc_units.tsv", "kmc"),
                 ("matching_asm_units.tsv", "as"), ("matching_rsp_asm_units.tsv", "gnu-as"),
                 ("matching_rsp_graphics_asm_units.tsv", "rsp-as"),
                 ("matching_startup_asm_units.tsv", "gnu-as")),
}
for _image in ("overlay1", "overlay2", "overlay4", "overlay5"):
    branch = ((f"matching_{_image}_kmc_units.tsv", "kmc"), (f"matching_{_image}_asm_units.tsv", "as"))
    CODE_MANIFESTS[_image] = tuple((name, pipeline) for name, pipeline in branch if (CONFIG / name).is_file())


def handwritten_ranges() -> dict[str, list[tuple[int, int]]]:
    result = {}
    for line in (CONFIG / "handwritten_asm_provenance.tsv").read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        start, size, source, _name, upstream, evidence = line.split("\t")
        if upstream.startswith("https://") and evidence:
            left = int(start, 0)
            result.setdefault(source, []).append((left, left + int(size, 0)))
    return result


def is_handwritten(unit: manifest.Unit, base: int, handwritten: dict) -> bool:
    offset = 0x1000 + unit.vram - base
    end = offset + unit.size
    for left, right in sorted(handwritten.get(unit.name, ())):
        if left > offset:
            break
        offset = max(offset, right)
        if offset >= end:
            return True
    return False


def sdk_boot_sources() -> set[str]:
    """Return locally evidenced SDK/boot assembly sources approved for linking."""
    result = set()
    path = CONFIG / "sdk_boot_asm.tsv"
    for line in path.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        source, evidence = line.split("\t", 1)
        if not source.endswith(".s") or not evidence.strip():
            raise ValueError(f"{path}: invalid SDK/boot assembly evidence row")
        result.add(source)
    return result


def compiler_section_spans(image: str, spans: list[SourceSpan]) -> list[SourceSpan]:
    """Give independently verified compiler data an owner in the same linked image."""
    by_address = {span.unit.vram: span for span in spans}
    if len(by_address) != len(spans):
        raise ValueError(f"{image}: duplicate source span start")
    secondary = []
    seen = set()
    path = CONFIG / "matching_compiler_sections.tsv"
    for line in path.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        module, owner, section, size, digest = line.split("\t")
        if module != image:
            continue
        owner, size = int(owner, 0), int(size, 0)
        span = by_address.get(owner)
        if span is None or span.section != ".text" or span.unit.source.suffix != ".c":
            raise ValueError(f"{image}: no eligible C text owner at 0x{owner:08X}")
        if section not in COMPARED:
            raise ValueError(f"{image}: unsupported compiler data section {section}")
        unit = span.unit
        address = unit.spec.section_bases.get(section)
        if (address is None or size <= 0 or not manifest.DIGEST.match(digest)
                or unit.section_sizes.get(section, size) != size or (owner, section) in seen
                or unit.spec.section_bases.get(".text", unit.vram) != unit.vram):
            raise ValueError(f"{unit.name}: inconsistent compiler section claim for {section}")
        seen.add((owner, section))
        bases = {**unit.spec.section_bases, ".text": unit.vram}
        sizes = {**unit.section_sizes, ".text": unit.size, section: size}
        spec = replace(unit.spec, section_bases=bases)
        primary = replace(unit, spec=spec, section_sizes=sizes)
        by_address[owner] = replace(span, unit=primary)
        secondary.append((owner, address, section, size, digest))
    initialized = [
        SourceSpan(replace(by_address[owner].unit, vram=address, size=size, digest=digest), section)
        for owner, address, section, size, digest in secondary
    ]
    return [*by_address.values(), *initialized]


def extend_compiler_alignment(image: str, spans: list[SourceSpan]) -> list[SourceSpan]:
    """Include reviewed bytes emitted after a compiled function body."""
    padding = {}
    path = CONFIG / "linked_text_alignment.tsv"
    for line in path.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        module, owner, body_size, size, digest = line.split("\t")
        if module != image:
            continue
        owner, body_size, size = int(owner, 0), int(body_size, 0), int(size, 0)
        if owner in padding or size not in (4, 8, 12) or not manifest.DIGEST.match(digest):
            raise ValueError(f"{image}: invalid compiler alignment at 0x{owner:08X}")
        padding[owner] = body_size, size, digest

    for index, span in enumerate(spans):
        unit = span.unit
        if span.section != ".text" or unit.vram not in padding:
            continue
        body_size, size, digest = padding.pop(unit.vram)
        if unit.source.suffix != ".c" or unit.size != body_size:
            raise ValueError(f"{unit.name}: compiler alignment no longer follows its C body")
        sizes = unit.section_sizes
        if ".text" in sizes:
            sizes = {**sizes, ".text": body_size + size}
        spans[index] = replace(span, unit=replace(unit, size=body_size + size, digest=digest, section_sizes=sizes))
    if padding:
        raise ValueError(f"{image}: compiler alignment is missing its C owner")
    return spans


def resident_data_bindings() -> dict[str, dict[str, int]]:
    """Load the explicit addresses used by separately compiled resident data."""
    path = CONFIG / "resident_data_bindings.tsv"
    result: dict[str, dict[str, int]] = {}
    for line in path.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        source, target, address = line.split("\t")
        scoped = result.setdefault(source, {})
        value = int(address, 0)
        if target in scoped or not 0 <= value <= 0xFFFFFFFF:
            raise ValueError(f"{path}: invalid or repeated address for {source}: {target}")
        scoped[target] = value
    return result


def section_placement_padding(image: str, spans: list[SourceSpan]) -> list[SourceSpan]:
    """Declare reviewed gaps whose fill is checked against native ELF placement."""
    starts = {(span.unit.vram, span.section): index for index, span in enumerate(spans)}
    ends = {(span.unit.vram + span.unit.size, span.section): span.unit.name for span in spans}
    path = CONFIG / "linked_section_padding.tsv"
    for line in path.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        module, start, end, section, predecessor, successor, *output = line.split("\t")
        if module != image:
            continue
        start, end = int(start, 0), int(end, 0)
        index = starts.get((end, section))
        if start >= end or index is None or ends.get((start, section)) != predecessor:
            raise ValueError(f"{image}: missing adjacent sections at 0x{start:08X}..0x{end:08X}")
        span = spans[index]
        if span.unit.name != successor or span.alignment_padding:
            raise ValueError(f"{image}: invalid section padding successor at 0x{end:08X}")
        if len(output) > 1:
            raise ValueError(f"{image}: too many output section alignment fields at 0x{end:08X}")
        alignment = int(output[0], 0) if output else None
        spans[index] = replace(span, alignment_padding=end - start, output_alignment=alignment)
    return spans


def source_spans(image: str, base: int, handwritten: dict, data_rows: list[dict]) -> tuple[list[SourceSpan], list[str]]:
    spans = []
    excluded = []
    sdk_boot = sdk_boot_sources()
    for filename, pipeline in CODE_MANIFESTS[image]:
        units = manifest.parse(CONFIG / filename, ROOT, lambda offset: base + offset - 0x1000, pipeline)
        for unit in units:
            if unit.source.suffix == ".c":
                compatible = all("--normalizer-" + flag[2:] in GENERIC_ASSEMBLER_NORMALIZERS
                                 for flag in unit.spec.normalizer_args)
                original_inline = is_original_inline_asm(
                    unit.name,
                    " ".join([*unit.spec.flags, *unit.spec.normalizer_args]),
                )
                eligible = (
                    unit.source.is_file()
                    and compatible
                    and not flag_escapes(unit.spec.flags)
                    and (
                        original_inline
                        or (
                            not contains_instruction_asm(unit.name)
                            and scan_c_file(unit.source, (ROOT / "include",)).creditable
                        )
                    )
                )
            else:
                eligible = unit.source.suffix == ".s" and (
                    is_handwritten(unit, base, handwritten) or unit.name in sdk_boot
                )
            if eligible and unit.digest:
                spans.append(SourceSpan(unit))
            else:
                excluded.append(unit.name)

    spans = extend_compiler_alignment(image, compiler_section_spans(image, spans))

    bindings = resident_data_bindings() if image == "resident" else {}
    module = "loader" if image == "boot" else image.replace("overlay", "overlay_")
    for row in data_rows:
        if row["module"] != module:
            continue
        source, section, digest = row["source"], row["section"], row["sha256"]
        vram, size = int(row["vram"], 0), int(row["size"], 0)
        if image == "resident" and vram == base:
            source = "src/data/resident/packed_header.c"
            section = ".rodata"
            digest = "f5a5fd42d16a20302798ef6ed309979b43003d2320d9f0e8ea9831a92759fb4b"
        if not scan_c_file(ROOT / source, (ROOT / "include",)).creditable:
            excluded.append(source)
            continue
        spec = split_flags(shlex.split(FLAGS), "kmc+builtin")
        spec = replace(spec, symbols=bindings.get(source, {}))
        unit = manifest.Unit(source, ROOT / source, vram, size, spec, digest)
        # The existing typed section also verifies the early no-op's two
        # instructions. Its compiled function owns those bytes in the link.
        prefix = 8 if image == "resident" and source == "src/data/resident/low_rodata.c" else 0
        spans.append(SourceSpan(unit, section, prefix))
    return section_placement_padding(image, spans), excluded


def image_symbols(name: str, extra: list[Path]) -> dict[str, int]:
    known = symbols.load([CONFIG / "functions_resident.toml", CONFIG / "symbol_addrs.txt"])
    if name.startswith("overlay"):
        catalogue = CONFIG / f"functions_{name}.toml"
        section = tomllib.loads(catalogue.read_text())["section"][0]
        shift = section["vram"] - BASES[name]
        for function in section["functions"]:
            known[function["name"]] = function["vram"] - shift
    known.update(symbols.load(extra))
    return dict(known)


def source_address_symbols(spans: list[SourceSpan]) -> dict[str, int]:
    """Resolve conventional func_XXXXXXXX/D_XXXXXXXX names from their spelling."""
    known = {}
    for path in {span.unit.source for span in spans if span.unit.source.suffix == ".c"}:
        for name in ADDRESS_NAMED_SYMBOL.findall(path.read_text()):
            known[name] = int(name.rsplit("_", 1)[1], 16)
    return known


def compiled_data_exports(owner: SourceSpan, cfg, work: Path) -> dict[str, tuple[int, int]]:
    """Read symbol addresses and bounded object sizes from a declared data owner."""
    elf, bases, name = _prepare(owner, cfg, work)
    section = elf.section(name)
    return {
        symbol.name: (bases[name] + symbol.value, symbol.size)
        for symbol in elf.symbols
        if symbol.bind == 1 and symbol.type == 1 and symbol.section == section.index
        and symbol.name.startswith("D_") and 0 <= symbol.value < symbol.value + symbol.size <= owner.unit.size
    }


def program_data_symbols(image: str, spans: list[SourceSpan], data_rows: list[dict],
                         handwritten: dict, cfg) -> dict[str, int]:
    """Resolve overlay tail pointers using bank-local code and compiled data exports."""
    donors = {
        "overlay1": (("resident", "src/data/resident/data.c"),),
        "overlay2": (("resident", "src/data/resident/data.c"), ("overlay5", "src/data/overlay_5/tail_data.c")),
        "overlay5": (("resident", "src/data/resident/data.c"),),
    }
    if image not in donors or not any(
        span.unit.name == f"src/data/overlay_{image[-1]}/tail_data.c" for span in spans
    ):
        return {}
    # Legacy data declarations name code entries by address. Each alias below
    # is tied to a source span in this bank that is checked by the same link.
    known = {f"D_{span.unit.vram:08X}": span.unit.vram
             for span in spans if span.section == ".text"}
    with TemporaryDirectory(prefix=f"madden64-{image}-data-") as directory:
        work = Path(directory)
        for donor, source in donors[image]:
            candidates, _ = source_spans(donor, BASES[donor], handwritten, data_rows)
            owner = next(span for span in candidates if span.unit.name == source)
            for symbol, (address, _) in compiled_data_exports(owner, cfg, work / donor).items():
                if known.setdefault(symbol, address) != address:
                    raise ValueError(f"{donor}: conflicting data export {symbol}")
    tail_symbols = CONFIG / f"symbol_addrs_{image}_tail.txt"
    if tail_symbols.is_file():
        known.update(symbols.load([tail_symbols]))
    return known


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--audit", action="store_true", help="report declared ownership without compiling")
    parser.add_argument("--symbols", type=Path, action="append", default=[])
    args = parser.parse_args()
    data_rows = read_manifest(CONFIG / "matching_data_units.tsv") + read_manifest(CONFIG / "matching_in_text_data_units.tsv")
    handwritten = handwritten_ranges()
    layouts = []
    blocked = False
    try:
        for part in program_parts():
            base = BASES[part.name]
            spans, excluded = source_spans(part.name, base, handwritten, data_rows)
            missing = gaps(base, part.payload_size, spans)
            missing_bytes = sum(right - left for left, right in missing)
            print(f"{part.name}: {part.payload_size - missing_bytes}/{part.payload_size} declared source bytes, "
                  f"{len(missing)} gaps, {len(excluded)} ineligible rows")
            for left, right in (missing if args.audit else missing[:3]):
                print(f"  0x{left:08X}..0x{right:08X}")
            blocked |= bool(missing)
            layouts.append((part, base, spans))
        if blocked:
            parser.exit(1, "link_programs: source ownership is incomplete\n")
        if args.audit:
            return
        cfg = load_config(ROOT)
        linked = {}
        for part, base, spans in layouts:
            shared = ((BASES["resident"], linked["resident"]),) if "resident" in linked else ()
            declared = image_symbols(part.name, args.symbols)
            declared = {
                **source_address_symbols(spans),
                **program_data_symbols(part.name, spans, data_rows, handwritten, cfg),
                **declared,
            }
            linked[part.name] = link_image(base, part.payload_size, spans, cfg,
                                            declared, shared)

        metadata_rows = [row for row in data_rows if row["module"] == "metadata"]
        if len(metadata_rows) != 1:
            raise ValueError("expected exactly one standalone metadata source unit")
        row = metadata_rows[0]
        vram, size = int(row["vram"], 0), int(row["size"], 0)
        with TemporaryDirectory(prefix="madden64-metadata-") as directory:
            obj = build(ROOT / row["source"], split_flags(shlex.split(FLAGS), "kmc+builtin"),
                        cfg, Path(directory))
            elf = Elf.load(obj)
            for name in (".text", ".data", ".rodata", ".sdata"):
                section = elf.section(name)
                if name != row["section"] and section is not None and section.size:
                    raise ValueError(f"metadata source emitted unexpected non-empty {name}")
            declared = symbols.load([
                ROOT / "build/us/survey/symbol_addrs.txt",
                ROOT / "config/us/functions_resident.toml",
            ])
            compiled = elf.relocate(row["section"], {row["section"]: vram}, declared)
        padding = compiled[size:]
        metadata = compiled[:size]
        if (len(metadata) != size or any(padding) or len(padding) >= 16
                or hashlib.sha256(metadata).hexdigest() != row["sha256"]):
            raise ValueError("compiled metadata payload differs from its reviewed manifest")
        linked["metadata"] = metadata
        args.output.mkdir(parents=True, exist_ok=True)
        for name, payload in linked.items():
            with NamedTemporaryFile(dir=args.output, delete=False) as temporary:
                path = Path(temporary.name)
                try:
                    temporary.write(payload)
                    temporary.close()
                    path.replace(args.output / f"{name}.bin")
                finally:
                    path.unlink(missing_ok=True)
    except (OSError, ValueError) as error:
        parser.exit(1, f"link_programs: {error}\n")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Generate the objdiff v2 progress report used by public trackers."""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
if str(TOOLS) not in sys.path:
    sys.path.insert(0, str(TOOLS))
CONFIG = ROOT / "config/us/progress.toml"
LOADER_MAP = ROOT / "config/us/loader_map.tsv"
HANDWRITTEN_ASM_PROVENANCE = ROOT / "config/us/handwritten_asm_provenance.tsv"
AGGREGATE_ATTRIBUTION = ROOT / "config/us/aggregate_function_attribution.tsv"
CREDIT_EXCLUSIONS = ROOT / "config/us/credit_exclusions.tsv"
SDK_BOOT_EVIDENCE = ROOT / "config/us/sdk_boot_asm.tsv"
DECOMPHUB_REPORT = ROOT / "decomphub.progress.json"
INSTRUCTION_ASM = re.compile(
    r'^\s*(?:__asm__|asm)\s*(?:volatile\s*)?\(\s*"([^"]+)',
    re.MULTILINE,
)
AMBIGUOUS_ASM = re.compile(
    r'^\s*(?:__asm__|asm)\s*(?:volatile\s*)?\(\s*(?:""\s*"[^\"]+|[^"\s])',
    re.MULTILINE,
)
ASSEMBLY_SOURCE_ESCAPE = re.compile(
    r'^\s*#\s*include\s*[<"][^>"]+\.(?:s|S|asm|inc)[>"]|'
    r'\.incbin\b|__attribute__\s*\(\(\s*naked\s*\)\)',
    re.MULTILINE,
)
ANY_C_ASM = re.compile(r'\b(?:__asm__|asm)\b')
C_COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.DOTALL)
INCLUDE_DIRECTIVE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.MULTILINE)
GENERIC_ASSEMBLER_NORMALIZERS = {
    "--normalizer-enable-FP32-PAIR",
    "--normalizer-enable-KMC-ABS-SYM-PAIR",
    "--normalizer-enable-KMC-FP-PAIR-WORDS",
    "--normalizer-enable-KMC-LID-ALIGN4",
    "--normalizer-enable-KMC-LID-PAIR",
    "--normalizer-enable-KMC-LID-PAD4",
    "--normalizer-enable-KMC-LOAD-HAZARD-MOVE-FILL",
}


def measures(total_code: int, matched_code: int, total_functions: int,
             matched_functions: int, total_data: int = 0,
             matched_data: int = 0) -> dict[str, object]:
    code_percent = matched_code * 100.0 / total_code if total_code else 0.0
    data_percent = matched_data * 100.0 / total_data if total_data else 0.0
    function_percent = matched_functions * 100.0 / total_functions if total_functions else 0.0
    return {
        "fuzzy_match_percent": code_percent,
        "total_code": str(total_code),
        "matched_code": str(matched_code),
        "matched_code_percent": code_percent,
        "total_data": str(total_data),
        "matched_data": str(matched_data),
        "matched_data_percent": data_percent,
        "total_functions": total_functions,
        "matched_functions": matched_functions,
        "matched_functions_percent": function_percent,
        "complete_code": str(matched_code),
        "complete_code_percent": code_percent,
        "complete_data": str(matched_data),
        "complete_data_percent": data_percent,
        "total_units": total_functions,
        "complete_units": matched_functions,
    }


def includes_original_inline_asm(source: str) -> bool:
    """Return whether a C unit includes the audited original inline-asm header."""
    header = tomllib.loads(CONFIG.read_text())["original_inline_asm"]["header"]
    return any(Path(name).name == Path(header).name
               for name in INCLUDE_DIRECTIVE.findall((ROOT / source).read_text()))


def contains_instruction_asm(source: str) -> bool:
    """Return whether a C unit violates genuine compiler-generated provenance."""
    text = (ROOT / source).read_text()
    return bool(ANY_C_ASM.search(text)
                or INSTRUCTION_ASM.search(text) or AMBIGUOUS_ASM.search(text)
                or ASSEMBLY_SOURCE_ESCAPE.search(text)
                or includes_original_inline_asm(source))


def is_original_inline_asm(source: str, flags: str) -> bool:
    """Return whether a C unit's only assembly is the pinned FIXMUL/FIXMUL8 header.

    The header's digest is pinned so the macros cannot be extended; comments are
    ignored, but any other asm token, register-asm variable, assembly include or
    function-specific normalizer leaves the unit in the assisted class.
    """
    policy = tomllib.loads(CONFIG.read_text())["original_inline_asm"]
    header = ROOT / policy["header"]
    if hashlib.sha256(header.read_bytes()).hexdigest() != policy["header_sha256"]:
        raise ValueError(f"{policy['header']} differs from its pinned digest")
    if not includes_original_inline_asm(source) or uses_function_specific_normalizer(flags):
        return False
    code = C_COMMENT.sub(" ", (ROOT / source).read_text())
    return not (ANY_C_ASM.search(code) or ASSEMBLY_SOURCE_ESCAPE.search(code))


def uses_function_specific_normalizer(flags: str) -> bool:
    """Reject post-compiler instruction rewriting from genuine-C credit."""
    return any(
        flag.startswith("--normalizer-enable-")
        and flag not in GENERIC_ASSEMBLER_NORMALIZERS
        for flag in flags.split()
    )


def credit_excluded(source: str) -> bool:
    """Return whether a byte-exact unit is denied credit by an audited exclusion
    (for example codegen-only volatile steering); it stays in the assisted class."""
    if not CREDIT_EXCLUSIONS.is_file():
        return False
    return any(line.split("\t")[0] == source
               for line in CREDIT_EXCLUSIONS.read_text().splitlines()
               if line and not line.startswith("#"))


def manifest_ranges(paths: list[Path], suffix: str | None = None,
                    reject_instruction_asm: bool = False,
                    original_inline_asm: bool = False) -> list[tuple[int, int, str]]:
    ranges = []
    for path in paths:
        for number, line in enumerate(path.read_text().splitlines(), 1):
            if not line or line.startswith("#"):
                continue
            fields = line.split("\t")
            if len(fields) < 3:
                raise ValueError(f"{path}:{number}: malformed manifest row")
            start, size = int(fields[0], 0), int(fields[1], 0)
            if suffix is not None and not fields[2].endswith(suffix):
                continue
            flags = fields[3] if len(fields) >= 4 else ""
            if (reject_instruction_asm or original_inline_asm) and credit_excluded(fields[2]):
                continue
            if reject_instruction_asm and (
                contains_instruction_asm(fields[2])
                or uses_function_specific_normalizer(flags)
            ):
                continue
            if original_inline_asm and not is_original_inline_asm(fields[2], flags):
                continue
            if size <= 0:
                raise ValueError(f"{path}:{number}: size must be positive")
            ranges.append((start, start + size, fields[2]))
    ranges.sort()
    for left, right in zip(ranges, ranges[1:]):
        if right[0] < left[1]:
            raise ValueError(f"matching ranges overlap at 0x{right[0]:X}")
    return ranges


def original_inline_asm_ranges(paths: list[Path]) -> list[tuple[int, int, str]]:
    """Return exact C rows whose only assembly is the pinned FIXMUL/FIXMUL8 header."""
    return manifest_ranges(paths, ".c", original_inline_asm=True)


def assisted_c_ranges(paths: list[Path]) -> list[tuple[int, int, str]]:
    """Return C rows that rely on other instruction-level assembly assistance."""
    eligible = manifest_ranges(paths, ".c", reject_instruction_asm=True)
    original = original_inline_asm_ranges(paths)
    return [item for item in manifest_ranges(paths, ".c")
            if item not in eligible and item not in original]


def handwritten_asm_bytes() -> int:
    """Return bytes backed by pinned external handwritten-assembly evidence."""
    total = 0
    for number, line in enumerate(HANDWRITTEN_ASM_PROVENANCE.read_text().splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        fields = line.split("\t")
        if len(fields) != 6:
            raise ValueError(
                f"{HANDWRITTEN_ASM_PROVENANCE}:{number}: malformed provenance row"
            )
        size = int(fields[1], 0)
        if size <= 0 or not fields[2].endswith(".s") or not fields[4].startswith("https://"):
            raise ValueError(
                f"{HANDWRITTEN_ASM_PROVENANCE}:{number}: invalid provenance row"
            )
        total += size
    return total


def sdk_boot_sources() -> set[str]:
    """Handwritten SDK/boot assembly sources: pinned upstream provenance rows plus
    documented boot entries with no upstream file (config/us/sdk_boot_asm.tsv)."""
    sources = set()
    for path in (HANDWRITTEN_ASM_PROVENANCE, SDK_BOOT_EVIDENCE):
        if not path.is_file():
            continue
        for line in path.read_text().splitlines():
            if not line or line.startswith("#"):
                continue
            fields = line.split("\t")
            source = fields[2] if path == HANDWRITTEN_ASM_PROVENANCE else fields[0]
            if not source.endswith(".s"):
                raise ValueError(f"{path}: sdk/boot assembly source must be .s: {source}")
            sources.add(source)
    return sources


def sdk_boot_ranges(paths: list[Path]) -> list[tuple[int, int, str]]:
    """Byte-exact .s rows whose handwritten SDK/boot origin is documented."""
    allowed = sdk_boot_sources()
    return [item for item in manifest_ranges(paths, ".s") if item[2] in allowed]


def loader_functions() -> list[dict[str, object]]:
    functions = []
    for number, line in enumerate(LOADER_MAP.read_text().splitlines()[1:], 2):
        if not line:
            continue
        fields = line.split("\t")
        if len(fields) != 7:
            raise ValueError(f"{LOADER_MAP}:{number}: malformed row")
        if fields[4] not in ("code", "initialized_data"):
            raise ValueError(f"{LOADER_MAP}:{number}: unknown kind {fields[4]}")
        if fields[4] == "code" and int(fields[5]):
            functions.append({
                "name": fields[6],
                "vram": int(fields[2], 0),
                "rom": int(fields[0], 0),
                "size": int(fields[3], 0),
            })
    return functions


def covered(start: int, end: int,
            ranges: list[tuple[int, int, str]]) -> tuple[int, str | None]:
    spans = sorted((max(start, left), min(end, right), source)
                   for left, right, source in ranges if left < end and right > start)
    total = 0
    cursor = start
    source_path = None
    for left, right, source in spans:
        if right <= cursor:
            continue
        left = max(left, cursor)
        total += right - left
        cursor = right
        source_path = source_path or source
    return total, source_path


def aggregate_attribution() -> set[tuple[str, int, int, str]]:
    """(module, vram, size, source) of functions individually verified inside a multi-function row."""
    allowed = set()
    if not AGGREGATE_ATTRIBUTION.is_file():
        return allowed
    for number, line in enumerate(AGGREGATE_ATTRIBUTION.read_text().splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        fields = line.split("\t")
        if len(fields) != 8:
            raise ValueError(f"{AGGREGATE_ATTRIBUTION}:{number}: malformed row")
        allowed.add((fields[1], int(fields[2], 0), int(fields[3], 0), fields[4]))
    return allowed


ATTRIBUTED = None


def credited(module: str, function: dict[str, object], start: int, end: int,
             ranges: list[tuple[int, int, str]]) -> tuple[bool, int, str | None]:
    """A function is complete only when one C row owns exactly its range, or when a
    multi-function row owns it and the function is listed in the attribution table."""
    global ATTRIBUTED
    if ATTRIBUTED is None:
        ATTRIBUTED = aggregate_attribution()
    matched, source = covered(start, end, ranges)
    if matched != end - start:
        return False, matched, source
    owners = [(left, right, path) for left, right, path in ranges if left < end and right > start]
    if len(owners) == 1 and owners[0][0] == start and owners[0][1] == end:
        return True, matched, source
    if len(owners) == 1 and (module, int(function["vram"]), end - start, owners[0][2]) in ATTRIBUTED:
        return True, matched, source
    return False, matched, source


def catalogue(path: Path, minimum_vram: int | None = None) -> list[dict[str, object]]:
    section = tomllib.loads(path.read_text())["section"][0]
    functions = section["functions"]
    if minimum_vram is not None:
        functions = [function for function in functions
                     if function["vram"] >= minimum_vram]
    return functions


def function_unit(module: str, function: dict[str, object], rom_start: int,
                  ranges: list[tuple[int, int, str]],
                  inline_asm_ranges: list[tuple[int, int, str]] | None = None,
                  sdk_ranges: list[tuple[int, int, str]] | None = None
                  ) -> dict[str, object]:
    size = int(function["size"])
    complete, matched, source = credited(module, function, rom_start, rom_start + size, ranges)
    inline_complete, _inline_matched, inline_source = credited(
        module, function, rom_start, rom_start + size, inline_asm_ranges or [])
    original_inline_asm = not complete and inline_complete
    sdk_owner = [item for item in (sdk_ranges or [])
                 if item[0] <= rom_start and rom_start + size <= item[1]]
    sdk_boot_asm = not complete and not original_inline_asm and len(sdk_owner) == 1
    exact_complete = complete or original_inline_asm or sdk_boot_asm
    exact_matched = size if exact_complete else matched
    unit_measures = measures(size, exact_matched, 1, int(exact_complete))
    name = str(function["name"])
    return {
        "name": f"{module}/{name}",
        "measures": unit_measures,
        "functions": [{
            "name": name,
            "size": str(size),
            "fuzzy_match_percent": unit_measures["fuzzy_match_percent"],
            "address": str(function["vram"]),
            "metadata": {"virtual_address": str(function["vram"])},
        }],
        "metadata": {
            "complete": exact_complete,
            "ordinary_c": complete,
            "credit": ("ordinary_c" if complete else
                       "original_inline_asm" if original_inline_asm else
                       "sdk_boot_asm" if sdk_boot_asm else "none"),
            "source_path": (source or inline_source
                            or (sdk_owner[0][2] if sdk_boot_asm else None)
                            or f"asm/us/{module}/{name}.s"),
            "progress_categories": ["code"],
            "auto_generated": not exact_complete,
        },
    }


def build_report() -> dict[str, object]:
    config = tomllib.loads(CONFIG.read_text())
    image = config["image"]
    progress = config["progress"]
    manifests = [ROOT / path for path in progress["manifests"]]
    ranges = manifest_ranges(manifests, ".c", reject_instruction_asm=True)
    assembly_assisted_ranges = assisted_c_ranges(manifests)
    inline_asm_ranges = original_inline_asm_ranges(manifests)
    assembly_ranges = manifest_ranges(manifests, ".s")
    overlay_configs = progress.get("overlay_manifests", [])
    loader_paths = progress.get("loader_manifests")
    if loader_paths is None:
        loader_paths = [progress["loader_manifest"]]
    loader_manifest_paths = [ROOT / path for path in loader_paths]
    loader_ranges = manifest_ranges(loader_manifest_paths, ".c",
                                    reject_instruction_asm=True)
    loader_assisted_ranges = assisted_c_ranges(loader_manifest_paths)
    loader_inline_asm_ranges = original_inline_asm_ranges(loader_manifest_paths)
    loader_assembly_ranges = manifest_ranges(loader_manifest_paths, ".s")
    vram_base, rom_base = image["vram"], image["rom"]
    units = []
    inline_asm_code = (
        sum(end - start for start, end, _source in inline_asm_ranges)
        + sum(end - start for start, end, _source in loader_inline_asm_ranges))

    resident_functions = catalogue(ROOT / progress["resident_functions"], 0x8000047C)
    for function in resident_functions:
        rom_start = rom_base + int(function["vram"]) - vram_base
        units.append(function_unit("resident", function, rom_start, ranges,
                                   inline_asm_ranges, sdk_boot_ranges(manifests)))

    for overlay in overlay_configs:
        overlay_paths = [ROOT / overlay["path"]]
        if overlay.get("asm_path"):
            overlay_paths.append(ROOT / overlay["asm_path"])
        overlay_ranges = manifest_ranges(overlay_paths, ".c",
                                         reject_instruction_asm=True)
        overlay_inline_asm_ranges = original_inline_asm_ranges(overlay_paths)
        inline_asm_code += sum(end - start for start, end, _source
                               in overlay_inline_asm_ranges)
        functions = catalogue(ROOT / overlay["functions"])
        module = overlay["id"]
        for function in functions:
            rom_start = overlay["rom"] + int(function["vram"]) - overlay["vram"]
            units.append(function_unit(module, function, rom_start, overlay_ranges,
                                       overlay_inline_asm_ranges))

    for function in loader_functions():
        units.append(function_unit("boot_loader", function,
                                   int(function["rom"]), loader_ranges,
                                   loader_inline_asm_ranges,
                                   sdk_boot_ranges(loader_manifest_paths)))

    matched_code = (sum(end - start for start, end, _source in ranges) +
                    sum(end - start for overlay in overlay_configs
                        for start, end, _source in manifest_ranges(
                            [ROOT / overlay["path"]] +
                            ([ROOT / overlay["asm_path"]]
                             if overlay.get("asm_path") else []), ".c",
                            reject_instruction_asm=True)) +
                    sum(end - start for start, end, _source in loader_ranges))
    assembly_code = (sum(end - start for start, end, _source in assembly_ranges) +
                     sum(end - start for overlay in overlay_configs
                         for start, end, _source in manifest_ranges(
                             [ROOT / overlay["path"]] +
                             ([ROOT / overlay["asm_path"]]
                              if overlay.get("asm_path") else []), ".s")) +
                     sum(end - start for start, end, _source in loader_assembly_ranges))
    assembly_assisted_code = (
        sum(end - start for start, end, _source in assembly_assisted_ranges) +
        sum(end - start for overlay in overlay_configs
            for start, end, _source in assisted_c_ranges(
                [ROOT / overlay["path"]] +
                ([ROOT / overlay["asm_path"]]
                 if overlay.get("asm_path") else []))) +
        sum(end - start for start, end, _source in loader_assisted_ranges)
    )
    total_functions = len(units)
    exact_functions = sum(int(unit["measures"]["complete_units"])
                          for unit in units)
    ordinary_functions = sum(
        1 for unit in units if unit["metadata"]["credit"] == "ordinary_c")
    inline_asm_functions = sum(
        1 for unit in units
        if unit["metadata"]["credit"] == "original_inline_asm")
    if inline_asm_functions != progress.get("original_inline_asm_functions", 0):
        raise ValueError(
            "function catalogues disagree with configured original-inline-asm count: "
            f"catalogue={inline_asm_functions}, "
            f"configured={progress.get('original_inline_asm_functions', 0)}"
        )
    sdk_boot_functions = sum(
        1 for unit in units if unit["metadata"]["credit"] == "sdk_boot_asm")
    if sdk_boot_functions != progress.get("sdk_boot_asm_functions", 0):
        raise ValueError(
            "function catalogues disagree with configured sdk-boot-asm count: "
            f"catalogue={sdk_boot_functions}, "
            f"configured={progress.get('sdk_boot_asm_functions', 0)}"
        )
    if total_functions != image["total_functions"]:
        raise ValueError("function catalogues disagree with configured total")
    if ordinary_functions != progress["matched_functions"]:
        raise ValueError(
            "function catalogues disagree with configured matched count: "
            f"catalogue={ordinary_functions}, configured={progress['matched_functions']}"
        )
    if exact_functions != total_functions:
        raise ValueError(
            f"function catalogues still contain {total_functions - exact_functions} "
            "functions without an approved exact provenance class"
        )
    sdk_boot_code = sum(
        int(unit["functions"][0]["size"]) for unit in units
        if unit["metadata"]["credit"] == "sdk_boot_asm")
    function_code = sum(int(unit["functions"][0]["size"]) for unit in units)
    assembly_nonfunction_code = assembly_code - sdk_boot_code
    structural_code = image["code_size"] - function_code - assembly_nonfunction_code
    if structural_code != progress.get("linked_structural_code"):
        raise ValueError(
            "whole-program structural code accounting disagrees with configuration: "
            f"calculated={structural_code}, configured={progress.get('linked_structural_code')}"
        )
    whole_program_code = progress.get("whole_program_exact_code", 0)
    if whole_program_code != image["code_size"]:
        raise ValueError("whole-program exact-code claim does not cover the code denominator")
    categories = [
        {
            "id": "code",
            "name": "Decompiled C",
            "measures": measures(image["code_size"], matched_code,
                                 total_functions, ordinary_functions),
        },
        {
            "id": "assembly_reference",
            "name": "Matching assembly reference coverage",
            "measures": measures(image["code_size"], assembly_code, 0, 0),
        },
        {
            "id": "assembly_assisted_reference",
            "name": "Assembly-assisted C reference coverage",
            "measures": measures(image["code_size"], assembly_assisted_code, 0, 0),
        },
        {
            "id": "sdk_boot_asm",
            "name": "Exact handwritten SDK/boot assembly with documented provenance (not C)",
            "measures": measures(image["code_size"], sdk_boot_code,
                total_functions, sdk_boot_functions),
        },
        {
            "id": "original_inline_asm",
            "name": "Exact C using only the audited FIXMUL/FIXMUL8 inline-asm macros",
            "measures": measures(image["code_size"], inline_asm_code,
                                 total_functions, inline_asm_functions),
        },
        {
            "id": "linked_structure",
            "name": "Exact non-function executable-image structure",
            "measures": measures(image["code_size"], structural_code, 0, 0),
        },
        {
            "id": "program_data",
            "name": "Initialized program data",
            "measures": measures(0, 0, 0, 0, image["data_size"],
                                 progress["matched_data"]),
        },
    ]
    return {
        "measures": measures(image["code_size"], whole_program_code,
                             total_functions, exact_functions,
                             image["data_size"], progress["matched_data"]),
        "units": units,
        "version": 2,
        "categories": categories,
    }


def build_decomphub_report(report: dict[str, object]) -> dict[str, object]:
    config = tomllib.loads(CONFIG.read_text())
    inventory = dict(config["inventory"])
    expanded = ROOT / "build/us/extracted_records"
    tail_source = ROOT / "build/us/full-pack-inputs/tail-archive.json"
    if (expanded / "manifest.json").is_file() and tail_source.is_file():
        import asset_semantic_coverage
        asset_totals = asset_semantic_coverage.totals(
            asset_semantic_coverage.coverage(expanded, tail_source)
        )
        expected = {
            "semantic_asset_records": asset_totals["records"],
            "semantic_asset_expanded_bytes": asset_totals["bytes"],
            "authored_asset_bytes": asset_totals["semantic"],
            "derived_asset_structure_bytes": asset_totals["derived"],
            "non_source_asset_residue_bytes": asset_totals["residue"],
            "unclaimed_asset_bytes": asset_totals["unclaimed"],
        }
        mismatches = {key: (inventory.get(key), value)
                      for key, value in expected.items()
                      if inventory.get(key) != value}
        if mismatches:
            raise ValueError(f"asset inventory differs from source-derived accounting: {mismatches}")
        inventory.update(expected)
    totals = report["measures"]
    records = inventory["records"]
    return {
        "format": "decomphub.progress/v1",
        "repository": "https://github.com/TheGh0stShip/Madden-64",
        "tracks": [
            {
                "id": "whole-program-code",
                "label": "Byte-exact whole-program code",
                "scope": (
                    "Every byte in the USA Rev 0 loader, resident executable, and four "
                    "executable overlays, reproduced by the clean source link from ordinary C, "
                    "audited original inline-asm macros, proven handwritten assembly, or "
                    "explicit non-function linker structure."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(totals["matched_code"]),
                    "total": int(totals["total_code"]),
                    "unit": "bytes",
                },
            },
            {
                "id": "ipl3-boot-code",
                "label": "Source-built CIC-NUS-6102/7101 IPL3",
                "scope": (
                    "The complete cartridge IPL3 range at 0x40..0x1000, rebuilt "
                    "from provenance-established assembly with IDO 5.3 and "
                    "byte-compared with the retail cartridge; never counted as C."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": inventory["source_ipl3_asm_bytes"],
                    "total": inventory["source_ipl3_asm_bytes"],
                    "unit": "bytes",
                },
            },
            {
                "id": "matching-code",
                "label": "Matching decompiled C code",
                "scope": (
                    "USA Rev 0 (N8ME) loader, resident executable, and four "
                    "executable overlays; only byte-identical code compiled "
                    "from .c sources counts."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(next(
                        category["measures"]["matched_code"]
                        for category in report["categories"]
                        if category["id"] == "code"
                    )),
                    "total": int(totals["total_code"]),
                    "unit": "bytes",
                },
            },
            {
                "id": "assembly-reference",
                "label": "Matching assembly reference coverage",
                "scope": (
                    "Byte-identical .s units retained as disassembly and "
                    "reverse-engineering reference; excluded from C "
                    "decompilation progress."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(next(
                        category["measures"]["matched_code"]
                        for category in report["categories"]
                        if category["id"] == "assembly_reference"
                    )),
                    "total": int(totals["total_code"]),
                    "unit": "bytes",
                },
            },
            {
                "id": "assembly-assisted-reference",
                "label": "Assembly-assisted C reference coverage",
                "scope": (
                    "Byte-identical .c units with assembly constructs or "
                    "function-specific compiler-output rewrites; excluded "
                    "from C decompilation progress."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(next(
                        category["measures"]["matched_code"]
                        for category in report["categories"]
                        if category["id"] == "assembly_assisted_reference"
                    )),
                    "total": int(totals["total_code"]),
                    "unit": "bytes",
                },
            },
            {
                "id": "proven-handwritten-assembly",
                "label": "Proven handwritten assembly",
                "scope": (
                    "Byte-identical assembly whose identity and handwritten "
                    "origin are established by external source or documented assembler evidence; "
                    "tracked separately and never credited as decompiled C."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": handwritten_asm_bytes(),
                    "total": int(totals["total_code"]),
                    "unit": "bytes",
                },
            },
            {
                "id": "linked-structure",
                "label": "Exact non-function executable-image structure",
                "scope": (
                    "Executable-image bytes outside function catalogues and proven assembly "
                    "units, including typed headers/literal islands and audited linker padding; "
                    "reproduced by the same clean source link and reported separately from C."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(next(
                        category["measures"]["matched_code"]
                        for category in report["categories"]
                        if category["id"] == "linked_structure"
                    )),
                    "total": int(totals["total_code"]),
                    "unit": "bytes",
                },
            },
            {
                "id": "initialized-data",
                "label": "Matching initialized program data",
                "scope": (
                    "USA Rev 0 initialized data across the loader, resident "
                    "image, overlays, and overlay data records; only "
                    "byte-identical reconstructed data counts."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(totals["matched_data"]),
                    "total": int(totals["total_data"]),
                    "unit": "bytes",
                },
            },
            {
                "id": "matching-functions",
                "label": "Ordinary-C-only decompiled functions",
                "scope": (
                    "Audited candidate boundaries across the loader, resident "
                    "image, and four executable overlays; a function counts "
                    "only when its complete machine code is reproduced from "
                    "an ordinary compiled .c source. This track deliberately "
                    "excludes the exact original-inline-asm and SDK/boot "
                    "assembly classes shown in their own tracks."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(next(
                        category["measures"]["complete_units"]
                        for category in report["categories"]
                        if category["id"] == "code"
                    )),
                    "total": totals["total_functions"],
                    "unit": "functions",
                },
            },
            {
                "id": "original-inline-asm-code",
                "label": "Exact code using reconstructed original inline-asm macros",
                "scope": (
                    "Byte-exact code emitted from .c sources whose only assembly "
                    "is the pinned FIXMUL/FIXMUL8 macro header. Repeated fixed-register "
                    "instruction shapes establish the shared inline-macro class; no "
                    "claim is made about the historical macro spellings."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(next(
                        category["measures"]["complete_code"]
                        for category in report["categories"]
                        if category["id"] == "original_inline_asm"
                    )),
                    "total": int(totals["total_code"]),
                    "unit": "bytes",
                },
            },
            {
                "id": "original-inline-asm-functions",
                "label": "Exact C functions using reconstructed original inline-asm macros",
                "scope": (
                    "Functions reproduced exactly from .c sources whose only "
                    "assembly is the audited FIXMUL/FIXMUL8 macros of "
                    "include/fixmul.h, each use matching the reconstructed "
                    "shared macro expansion; reported separately and never counted as "
                    "ordinary C."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(next(
                        category["measures"]["complete_units"]
                        for category in report["categories"]
                        if category["id"] == "original_inline_asm"
                    )),
                    "total": totals["total_functions"],
                    "unit": "functions",
                },
            },
            {
                "id": "decompiled-functions-combined",
                "label": "Decompiled functions (ordinary C + original inline-asm macros)",
                "scope": (
                    "Sum of the ordinary C-decompiled and original-inline-asm "
                    "function tracks; this total is not an ordinary-C claim."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(next(
                        category["measures"]["complete_units"]
                        for category in report["categories"]
                        if category["id"] == "code"
                    )) + int(next(
                        category["measures"]["complete_units"]
                        for category in report["categories"]
                        if category["id"] == "original_inline_asm"
                    )),
                    "total": totals["total_functions"],
                    "unit": "functions",
                },
            },
            {
                "id": "sdk-boot-assembly-functions",
                "label": "Exact handwritten SDK/boot assembly functions",
                "scope": (
                    "Catalogue functions owned by byte-exact .s units of handwritten "
                    "libultra/boot assembly with pinned upstream provenance or documented "
                    "boot evidence; never counted as decompiled C."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": int(next(
                        category["measures"]["complete_units"]
                        for category in report["categories"]
                        if category["id"] == "sdk_boot_asm"
                    )),
                    "total": totals["total_functions"],
                    "unit": "functions",
                },
            },
            {
                "id": "exact-functions-all-classes",
                "label": "Byte-exact functions, all classes (ordinary C + original inline-asm macros + SDK/boot assembly)",
                "scope": (
                    "Sum of the ordinary C, original-inline-asm and SDK/boot assembly "
                    "function tracks; this is not an ordinary-C claim."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": totals["matched_functions"],
                    "total": totals["total_functions"],
                    "unit": "functions",
                },
            },
            {
                "id": "physical-rom-map",
                "label": "Physical ROM mapping",
                "scope": (
                    "Gap-free USA Rev 0 physical address map covering headers, "
                    "loader, packed program, overlays, archive tables, payloads, "
                    "and padding; this measures inventory coverage only."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": inventory["rom_size"],
                    "total": inventory["rom_size"],
                    "unit": "bytes",
                },
            },
            {
                "id": "archive-record-inventory",
                "label": "Archive record inventory",
                "scope": (
                    "All physical records in the fourteen non-empty USA Rev 0 "
                    "archives have audited table entries, logical lengths, and "
                    "aligned physical extents; this is not asset reconstruction."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": records,
                    "total": records,
                    "unit": "records",
                },
            },
            {
                "id": "physical-content-classification",
                "label": "Physical content classification",
                "scope": (
                    "Every archive record has a format-family classification "
                    "from ROM evidence; classification does not mean its payload "
                    "has been decoded, extracted, or reconstructed."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": records,
                    "total": records,
                    "unit": "records",
                },
            },
            {
                "id": "archive-payload-extraction",
                "label": "Lossless expanded archive payload extraction",
                "scope": (
                    "Every physical archive record is stripped of alignment, "
                    "expanded with the audited type-1 LZ decoder where needed, "
                    "and covered by stored and expanded SHA-256 provenance; "
                    "this does not claim semantic container reconstruction."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": inventory["expanded_payload_bytes"],
                    "total": inventory["expanded_payload_bytes"],
                    "unit": "bytes",
                },
            },
            {
                "id": "asset-reconstruction",
                "label": "Exact structured asset reconstruction",
                "scope": (
                    f"All {inventory['semantic_asset_records']} asset records have editable, "
                    "format-aware sources whose encoders reproduce every expanded byte. "
                    "Authored content, encoder-derived structure, and proven non-source "
                    "residue remain separately quantified below; no opaque expanded-payload "
                    "fallback receives credit."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": inventory["semantic_asset_expanded_bytes"],
                    "total": inventory["asset_expanded_bytes"],
                    "unit": "bytes",
                },
            },
            {
                "id": "authored-asset-content",
                "label": "Authored and standard-format asset content",
                "scope": (
                    "Every authored field, pixel, texel, sample-code frame, model element, "
                    "animation value, script operation, roster field and standard container "
                    "metadata byte represented in the structured asset sources."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": inventory["authored_asset_bytes"],
                    "total": inventory["authored_asset_bytes"],
                    "unit": "bytes",
                },
            },
            {
                "id": "derived-asset-structure",
                "label": "Encoder-derived asset structure",
                "scope": (
                    "Lengths, counts, offsets, standard zero fill and alignment regenerated "
                    "by the typed encoders rather than copied from extracted payloads."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": inventory["derived_asset_structure_bytes"],
                    "total": inventory["derived_asset_structure_bytes"],
                    "unit": "bytes",
                },
            },
            {
                "id": "non-source-asset-residue",
                "label": "Proven non-source asset residue",
                "scope": (
                    "Typed, explicitly reported bytes established as ignored format padding "
                    "or stale runtime/tool memory. They are preserved for retail exactness "
                    "and never presented as authored semantic content."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": inventory["non_source_asset_residue_bytes"],
                    "total": inventory["non_source_asset_residue_bytes"],
                    "unit": "bytes",
                },
            },
            {
                "id": "asset-byte-accounting",
                "label": "Complete asset byte accounting",
                "scope": (
                    "The authored, derived and non-source-residue buckets are disjoint and "
                    "sum to every expanded byte of all asset records; unclaimed bytes are zero."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": (inventory["authored_asset_bytes"]
                                  + inventory["derived_asset_structure_bytes"]
                                  + inventory["non_source_asset_residue_bytes"]),
                    "total": inventory["asset_expanded_bytes"],
                    "unit": "bytes",
                },
            },
            {
                "id": "source-lz-serialization",
                "label": "Source-reconstructed type-1 LZ serialization",
                "scope": (
                    "The reconstructed historical single-tree greedy compressor and 4 KiB "
                    "output-page serializer reproduce every main-archive and trailing-archive "
                    "compressed stream byte-for-byte without extracted token recipes."
                ),
                "measurement": {
                    "kind": "ratio",
                    "completed": inventory["source_lz_streams"],
                    "total": inventory["total_lz_streams"],
                    "unit": "streams",
                },
            },
        ],
    }


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=Path, default=ROOT / "build/report.json")
    parser.add_argument("--decomphub-output", type=Path,
                        default=DECOMPHUB_REPORT)
    args = parser.parse_args()
    report = build_report()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n")
    decomphub_report = build_decomphub_report(report)
    args.decomphub_output.parent.mkdir(parents=True, exist_ok=True)
    args.decomphub_output.write_text(json.dumps(decomphub_report, indent=2) + "\n")
    totals = report["measures"]
    print(f"wrote {args.output}: {totals['matched_code']} / {totals['total_code']} code bytes")
    print(f"wrote {args.decomphub_output}: {len(decomphub_report['tracks'])} scoped tracks")


if __name__ == "__main__":
    main()

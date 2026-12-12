#!/usr/bin/env python3
"""Build the provenance-established CIC-NUS-6102/7101 IPL3 boot block."""

from __future__ import annotations

import argparse
import hashlib
from pathlib import Path
from tempfile import TemporaryDirectory

from n64dk.elf import Elf
from n64dk.match.pipeline import BuildSpec, build
from n64dk.match.toolchain import load_config


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "src/boot/ipl3/ipl3.s"
LOAD_ADDRESS = 0xA4000040
SIZE = 0xFC0
SHA256 = "61e88238552c356c23d19409fe5570ee6910419586bc6fc740f638f761adc46e"
FLAGS = [
    "-Wab,-r4300_mul",
    "-non_shared",
    "-G", "0",
    "-verbose",
    "-fullwarn",
    "-Xcpluscomm",
    "-nostdinc",
    "-I", "src/boot/ipl3/include",
    "-mips2",
    "-o32",
    "-O2",
    "-DIPL3_6102_7101",
]


def compile_ipl3() -> bytes:
    config = load_config(ROOT)
    with TemporaryDirectory(prefix="madden64-ipl3-") as temporary:
        obj = build(SOURCE, BuildSpec("ido5.3", FLAGS), config,
                    Path(temporary), includes=[])
        result = Elf.load(obj).relocate(
            ".text", {".text": LOAD_ADDRESS}, {})
    actual = hashlib.sha256(result).hexdigest()
    if len(result) != SIZE or actual != SHA256:
        raise ValueError(
            f"IPL3 source produced {len(result)} bytes with SHA-256 {actual}; "
            f"expected {SIZE} bytes and {SHA256}")
    return result


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("output", type=Path)
    parser.add_argument(
        "--compare-rom", type=Path,
        help="also compare against ROM offsets 0x40..0x1000")
    args = parser.parse_args()

    result = compile_ipl3()
    if args.compare_rom is not None:
        retail = args.compare_rom.read_bytes()[0x40:0x1000]
        if result != retail:
            raise ValueError("compiled IPL3 differs from the supplied cartridge")
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(result)
    print(f"built exact CIC-NUS-6102/7101 IPL3: {args.output}")


if __name__ == "__main__":
    main()

# Madden Football 64 decompilation

[![Whole-program code](https://bytematch.dev/TheGh0stShip/Madden-64.svg?label=Whole-program%20code&measure=matched_code_percent)](https://bytematch.dev/TheGh0stShip/Madden-64)
[![Whole-program initialized data](https://bytematch.dev/TheGh0stShip/Madden-64.svg?label=Whole-program%20initialized%20data&category=program_data&measure=matched_data_percent)](https://bytematch.dev/TheGh0stShip/Madden-64)
[![Matching functions](https://bytematch.dev/TheGh0stShip/Madden-64.svg?label=Matching%20functions&measure=matched_functions)](https://bytematch.dev/TheGh0stShip/Madden-64)

Matching decompilation of **Madden Football 64** for Nintendo 64, USA Rev 0.
The project verifies the retail ROM, emulates the game's packed-program loader,
catalogues function and data boundaries, and byte-verifies reconstructed
translation units across the resident program and four executable overlays.

No ROM or extracted game data should be distributed with this project.

## Supported ROM

- Internal title: `MADDEN 64`
- Game code/revision: `N8ME`, Rev 0
- Format/size: big-endian `.z64`, 12 MiB
- CRC1/CRC2: `13836389` / `265B3C76`
- SHA-1: `b0de34b759f18ad86d39a4c68c9840d35ce25809`
- SHA-256: `39f25dad3af4782a909bf58d7127acae700ea7c6f17c48d39ab76fe331735d6f`

## Current evidence

Madden's IPL loads a packed block at ROM `0x1318..0x46C00`. Emulating the
game's decompressor recovers the initialized program at
`0x80000400..0x800776C0` (488,128 bytes), followed by BSS through
`0x8008B8E0`. The corrected resident-program catalogue has 1,366 provisional
function boundaries and identifies 147 libultra routines. Its compiler fingerprint is
predominantly KMC GCC, while detected library code is IDO-built.

A complete physical ROM sweep identifies 1,353 file records in fourteen
non-empty archives. It splits the loader, resident image, all discovered executable
overlay variants, their initialized-data tails, every archive table, each payload's logical
length, and alignment padding. See [the ROM layout audit](docs/ROM_LAYOUT.md)
for the gap-free map and per-archive counts and sizes.

Authoritative current totals are generated from the reviewed manifests into
[`decomphub.progress.json`](decomphub.progress.json); they are not duplicated as
hand-maintained prose here. `matched_functions` counts byte-exact genuine-C
units. `total_functions` counts provisional catalogue entries and can change as
new overlay variants or corrected boundaries are discovered. Automated
boundaries are research leads, not decompilation credit, until a source unit is
compiled and compared byte-for-byte. Historical reductions in matched counts
are provenance corrections that remove previously credited assembly or
function-specific compiler-output rewrites, not lost decompilation work.

## Commands

The local `n64-decomp-kit` checkout and the matching toolchains reused from the
BattleTanx project are the current development dependencies. Their locations
can be overridden through `N64DK_ROOT` and `N64DK_PYTHON`; toolchain paths are
configured in `n64dk.toml`.

The IDO exception-handler assembly also uses the pinned ultralib headers under
`.toolchain/ultralib/include`. [Pinned ultralib source](https://github.com/decompals/ultralib/tree/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/include)

```sh
make verify
make survey
make audit
make extract-assets
make match-c
make match-asm
make match
make check
make report
```

`make survey` writes ROM-derived artifacts under `build/us/survey`. Because the
retail program is packed, `make match` first creates
`build/us/main_unpacked.z64`, an analysis-only linear wrapper around the
recovered executable. It must never be mistaken for or distributed as a game
ROM.

`make extract-assets` verifies the cartridge, strips record alignment, expands
every type-1 LZ stream, and writes all 1,353 payloads plus SHA-256 provenance to
`build/us/extracted_records`. This proves lossless payload extraction; container
parsing and semantic asset reconstruction remain separate work.

`make match-c` is the decompilation gate and verifies only compiled `.c`
sources. `make match-asm` separately verifies assembly reference units.
`make match` runs both without combining their progress totals.

`make verify` checks the supplied retail ROM. The matching targets build and
compare individual units against that ROM and its unpacked images.

## Architecture

The target is the Nintendo 64's big-endian MIPS R4300 (o32 ABI), not the x86-64
development host. On-disk structures use explicit-width integers and explicit
big-endian decoding. Host tests do not by themselves prove target correctness;
matching status requires target compiler output to equal the recovered retail
program bytes.

## Progress tracking

Every push to `main` publishes an objdiff v2 artifact named `N8ME_report` and
uploads the same report to decmp.dev. The report is generated from the reviewed
matching manifests and audited ROM survey totals without requiring a copy of
the retail ROM. Public history and progress are available on
[ByteMatch](https://bytematch.dev/TheGh0stShip/Madden-64) and
[decmp.dev](https://decmp.dev/TheGh0stShip/Madden-64). The root
`.recomp.json` supplies the project metadata consumed by
[recomp.fyi](https://recomp.fyi/), and the project is indexed by
[unbaked.games](https://unbaked.games/games/madden-football-64/). DecompHub consumes the repository-owned
[scoped progress data](decomphub.progress.json); its tracks remain separate and
are never averaged into an overall percentage.

Progress is reported by evidence class; the code percentage is not an overall
project percentage. The repository-owned
[`decomphub.progress.json`](decomphub.progress.json) is the machine-readable
source of truth. Current audited measures (2026-12-11) are:

| Measure | Verified or identified | Scope | Progress |
|---|---:|---:|---:|
| Matching decompiled C code | 968,460 bytes | 1,082,496 bytes | 89.47% |
| Assembly-assisted C reference coverage | 11,740 bytes | 1,082,496 bytes | 1.08% |
| Matching assembly reference coverage | 26,556 bytes | 1,082,496 bytes | 2.45% |
| Proven handwritten assembly | 19,176 bytes | 1,082,496 bytes | 1.77% |
| Evidence-typed initialized data | 155,472 bytes | 155,472 bytes | 100% |
| Ordinary-C decompiled functions | 3,088 | 3,205 | 96.35% |
| Exact original-inline-asm functions | 69 | 3,205 | 2.15% |
| Decompiled functions, ordinary C + original macros | 3,157 | 3,205 | 98.50% |
| Exact SDK/boot assembly functions | 29 | 3,205 | 0.90% |
| Byte-exact functions, all evidence classes | 3,186 | 3,205 | 99.41% |
| Functions remaining | 19 | 3,205 | 0.59% |
| Physical ROM mapping | 12,582,912 bytes | 12,582,912 bytes | 100% |
| Archive record inventory | 1,353 records | 1,353 records | 100% |
| Physical content classification | 1,353 records | 1,353 records | 100% |
| Lossless expanded payload extraction | 14,918,923 bytes | 14,918,923 bytes | 100% |

The program denominator covers the loader, resident executable, four executable
overlay records, and their initialized data. Function boundaries remain subject
to refinement as control-flow and caller evidence improves. Matching `.s` units are retained as useful
reference coverage but never count as C decompilation. C units containing
instruction-emitting inline assembly are likewise tracked separately and receive
no C-decompilation credit. A donor repository, familiar SDK symbol, matching
assembly hash, or `.c` filename is not provenance for C: credit requires the
reviewed C source plus a reproducible compiler invocation and retail-byte hash.
Anything whose provenance cannot establish compiler-generated output from that
C source remains assembly reference coverage until it is truly decompiled.
Function boundaries remain
candidates until compiled C reconstruction proves them. ROM mapping and content classification are
research coverage, not decompilation credit: the 516 texture containers, 43
JPEGs, 262 models, 67 motions, 2 sprites, 237 audio streams, and 214 auxiliary
graphics records are inventoried but not counted as reconstructed assets.
There is deliberately no single “overall completion” percentage: combining
compiled code, linked data, and merely catalogued assets would overstate actual
reconstruction progress.

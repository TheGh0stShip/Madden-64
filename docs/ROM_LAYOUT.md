# ROM layout audit

Overlay matching uses generated `overlay_*_composite.z64` analysis images.
Each image retains the resident segment at its linked address and inserts one
overlay at its own linked address. This is required because overlay functions
can own jump tables and literal pools in resident `.rodata`; payload-only
images cannot verify both sections through one ROM-to-VRAM mapping. Generated
composite manifests rebase only the physical ROM offsets used by the matcher.
The canonical manifests and progress accounting remain payload-relative.

The retail cartridge is 12,582,912 bytes. A complete physical sweep identifies
the following gap-free top-level layout:

The unsigned 32-bit offset namespace is also accounted for explicitly. The
cartridge occupies `0x00000000..0x00C00000` (exclusive end). The interval
`0x00C00000..0x100000000` is outside the cartridge, so offsets
`0x00C00000..0xFFFFFFFF` contain no Madden Football 64 ROM bytes. These two
intervals total exactly 4,294,967,296 offsets. This offset-space audit is kept
separate from N64 virtual addresses, where the loader, resident program, and
mutually exclusive overlays are mapped at runtime.

| ROM range | Size | Purpose |
|---|---:|---|
| `0x000000..0x000040` | 64 | Semantic N64 cartridge header; derived CRC1/CRC2 |
| `0x000040..0x001000` | 4,032 | IPL3 boot block |
| `0x001000..0x0012D0` | 720 | Boot loader |
| `0x0012D0..0xBFE9D6` | 12,572,422 | Fifteen archive slots |
| `0xBFE9D6..0xBFEDBC` | 998 | Trailing four-record archive |
| `0xBFEDBC..0xC00000` | 4,676 | Unused tail padding |

The sixteen archive boundary addresses are embedded at the start of the
resident program. One adjacent pair is equal, leaving fourteen non-empty
archives. Every non-empty archive has a table of 12-byte file records followed
by two-byte-aligned payloads. The tables and payload extents account for every
byte in the archive region:

- 1,357 file records (1,353 main-archive and four trailing-archive records)
- 16,284 table bytes
- 12,557,136 stored payload bytes
- 12,556,507 logical payload bytes
- 629 alignment bytes
- no gaps or overlapping payloads

The complete physical-byte equation is therefore:

| Physical allocation | Bytes |
|---|---:|
| Semantic cartridge header | 64 |
| Source-built CIC-NUS-6102/7101 IPL3 | 4,032 |
| Boot loader | 720 |
| Archive record tables | 16,284 |
| Archive payload extents | 12,557,136 |
| Unused tail padding | 4,676 |
| **Complete ROM** | **12,582,912** |

Every byte has an exact ROM start and exclusive end in the gap-free
[`config/us/rom_map.tsv`](../config/us/rom_map.tsv). It includes the header,
loader, all fifteen archive tables, the logical contents and alignment of
every record, the trailing structure, and the final unused padding. The companion
[`config/us/rom_files.tsv`](../config/us/rom_files.tsv) retains the packed and
expanded sizes for each file record. The flat map contains 2,001 contiguous
intervals and covers addresses `0x000000..0xC00000` exactly once. Automated
tests regenerate both ledgers from the verified cartridge and reject any
difference.

The audit also reproduces the boot loader's type-1 LZ decoder. Decoding the
first file regenerates the surveyed resident program byte-for-byte after its
64-byte archive-boundary prefix.

The IPL3 range is no longer a pinned binary pack input. `make build-ipl3`
assembles [`src/boot/ipl3/ipl3.s`](../src/boot/ipl3/ipl3.s) with IDO 5.3 using
the original `-O2 -mips2 -o32` recipe, places `.text` at its RSP-DMEM address
`0xA4000040`, and requires SHA-256
`61e88238552c356c23d19409fe5570ee6910419586bc6fc740f638f761adc46e`.
The resulting 4,032 bytes are also compared directly with cartridge offsets
`0x40..0x1000` before the full packer accepts them. The source identity and
assembly provenance are documented in
[`assembly-provenance.md`](assembly-provenance.md#cic-nus-61027101-ipl3).

Each record's third table word supplies the logical stored length for compressed
records; uncompressed records use the expanded-length word. This separates 626
bytes of two-byte alignment from actual file content instead of charging the
padding to assets.

## Packing linked images

`make extract-pack-inputs` extracts the non-program bytes and the five type-1
LZ recipes under `build/us/pack-inputs`. A recipe records token lengths and
copy distances. Every literal in the packed program comes from the supplied
linked payload. Keep the extracted inputs private.

`make pack-rom` takes `boot.bin`, `resident.bin`, `overlay1.bin`,
`overlay2.bin`, `overlay4.bin`, and `overlay5.bin` from `build/us/linked`.
Use payloads without the analysis image headers. The resident payload must
include the original pre-boot prefix of 64 zero bytes. The loader overwrites
that prefix with the archive boundaries at runtime. The packer checks the
entire cartridge against the expected SHA-256 before writing
`build/us/madden64.z64`.

`make link-programs` uses the declared compilation units and linked addresses
to build all six payloads. It checks each owned span against its manifest
digest and requires complete ownership before compiling. It checks shared
sections against linked data and checks the duplicated early no-op bytes
against the actual compiled function. The current source tree has uncovered
ranges, so the link fails before writing payloads.

The ranges below link from 3,040 source units and match 1,131,753 bytes of the
expanded retail payloads. These links use the manifest's section placements
and symbol declarations. Where code references shared literals and switch
tables, the C code's compiler output agrees with the corresponding bytes
compiled from the resident data source. The retail payload is read after
linking, for the byte comparison.

Run `tools/verify_program_windows.py` in the Kit Python environment to
rebuild all declared source spans in each payload. Select `--image boot`,
`--image resident`, `--image overlay1`, `--image overlay2`,
`--image overlay4`, or `--image overlay5`. Boot compares against the
cartridge. The resident and overlay checks compare raw and composite images.
The resident header is zero in the packed program and receives an
independently compiled archive table in the composite. The verifier links
disjoint ranges and checks independently compiled companion data.

Place the [pinned Ultralib checkout](https://github.com/decompals/ultralib/tree/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd)
in `.toolchain/ultralib` for the resident IDO exception handler includes.
The linker accepts the assembly units covered by the existing provenance
ledger. Resident data-pointer bindings are scoped to the compiled source
that declares each pointer. Their fixture-checking replay covered 2,450
relocations across the original resident record and all four composites.
The link itself uses the declared addresses and compiles every emitted byte.
The [alignment ledger](../config/us/linked_text_alignment.tsv) adds 404 bytes
emitted after 60 verified code units. Each linked digest covers the
compiled body and its observed alignment. Function bodies and C progress
retain their original verified extents. The [section placement ledger](../config/us/linked_section_padding.tsv)
adds 55 bytes across the resident image and Overlays 1, 2, and 4. The link
computes their placement from the end of one compiled section and the
alignment of its successor. The resident RSP block uses a declared output
section boundary with eight-byte alignment.

Overlay 1 and Overlay 4 now replay every declared source span through these
ledgers. Their per-unit bindings preserve the calls observed in each physical
bank even where the same name has a different catalogue address. Overlay 1's
12,416-byte initialized tail uses ten external string objects exported by the
compiled resident data. The overlay tables that refer to resident objects
resolve each pointer within its compiled object's extent.

| Image | Linked range | Source units | Matching bytes |
| --- | --- | ---: | ---: |
| Boot | [2 linked ranges](../config/us/linked_boot_windows.tsv) | 7 | 700 |
| Resident | [60 linked ranges](../config/us/linked_resident_windows.tsv) | 1,229 | 449,176 |
| Overlay 1 | [19 linked ranges](../config/us/linked_overlay1_windows.tsv) | 544 | 220,028 |
| Overlay 2 | [6 linked ranges](../config/us/linked_overlay2_windows.tsv) | 619 | 234,982 |
| Overlay 4 | [25 linked ranges](../config/us/linked_overlay4_windows.tsv) | 262 | 91,352 |
| Overlay 5 | [11 linked ranges](../config/us/linked_overlay5_windows.tsv) | 379 | 135,515 |

The resident range starting at `0x8002BE5C` checks four independently
compiled switch tables totaling 164 bytes. It now links with the preceding
four packed-field handlers at `0x8002B624`. The type dispatcher passes
the stats row explicitly to each handler, as the matching callers do.

The resident window at `0x800165A0` includes the resource-file loader
at `0x80017030`. The loader handles archive-backed and in-memory
resources, decompresses on the original flag and header conditions, and
owns the same pixel and palette allocations as the verified callers.

The resident window at `0x8001D088` links the two packed glyph-line
renderers and four adjacent units. Their input byte cursor aliases the
writable font storage used by callers. The standard KMC schedule keeps
the palette stores before the glyph header reads.

The resident range starting at `0x8001E4B0` includes both matching
menu glyph writers. Each keeps the sampled pixel as an unsigned 16-bit
value before updating either nibble of the destination.

The resident window starting at `0x80036540` includes the packed-record
reader and its caller. The caller selects the packed path using the
record's two lengths. The stream offset setter and DMA wrapper both use
the cursor at `0x8008617C`, which the packed reader advances after each
chunk.

The resident colormap initializer at `0x80060178` uses the original
`create_colormap` logic and trace macros from IJG libjpeg 6a, adapted to
the project's 32-bit declarations and linked to the two adjacent helpers.
Building the original `jquant1.c` independently also reproduced 17 routines
over 4,320 bytes, plus 268 bytes of read-only data. The adapted routine
and its neighboring project sources link in the resident window starting
at `0x8005FF48`. [IJG 6a archive](https://www.ijg.org/files/jpegsrc.v6a.tar.gz)
[Original IJG README and license](licenses/libjpeg-6a-README)

The Overlay 4 window at `0x800D03DC` contains the callback at physical
`0x800D0598`, referenced by the resident table slot at `0x800729A0`.
Its signed heading conversion reproduces the retained half-turn comparison.
The four-byte message passed to the dispatcher retains the retail field
writes for each tag.

The Overlay 4 routine at physical `0x800DCDA4` owns one complete
`0x408`-byte body and replaces three provisional fragments. Its caller's
direct call and its return establish the range. The four alignment bytes after
the return delay slot are outside this source window.

The Overlay 2 data range starting at `0x8008BCF0` includes four bytes of
padding emitted after the switch table in `func_800AA6EC`. The linked range
and the four corresponding text owners match both Overlay 2 images.
The Overlay 2 range through `0x80099DF7` links using declared symbols and
seven independently compiled initialized slices totaling 340 bytes.
The settings routine at `0x8009652C` reads offset `0xF` through the same
40-byte record that the adjacent load and save routines copy. A separate
Overlay 2 window starting at `0x8009AC70` links through the last declared
text span and the 33,930-byte data tail. It checks 49 initialized slices
totaling 3,123 bytes and resolves the tail's pointers against bank-local
entries and the compiled resident and Overlay 5 data declarations. The
callback table also names the still-unmatched Overlay 2 entry
`0x80099DF8` and two independently linked Overlay 5 entries.

The Overlay 5 verifier now checks all declared program spans. Its range
at `0x800D20A0` includes independently reproduced resident tables with
code and data references. One table points into its own compiled literal
section. The tail data refers to three independently linked Overlay 2
callbacks. The routine at `0x800D5918`
has a complete function frame and reads a fifth argument from the caller stack.
Its caller remains unresolved in the surveyed images. The source link
starting at `0x800D785C` also checks four independently compiled resident
data slices totaling 492 bytes. Four separate bytes at `0x800DAF1C` remain
without a source owner. The next source link starts at `0x800DAF20` and
checks a 36-byte resident dispatch table at `0x800024C0`. The Overlay 5
switch routine
at `0x800D1CA8..0x800D2068` has a verified entry, return, and thirteen table
slots. Its fixed-point case bodies remain outside the compiled C ranges.

The Overlay 5 range starting at `0x800E12A0` checks four resident slices
totaling 116 bytes. The result selector owns an 11-entry switch table at
`0x80002EF8`. The compiler also emits four trailing alignment bytes, so the
manifest declares the table's 44 owned bytes.

The Overlay 5 initializer at `0x800D6BA4` checks its 32-byte initializer
against the resident object at `0x800021E0`. The selected-resource pointer
has one slot, and the manifest records the compiler options needed to
preserve the two field readbacks during resource setup.

In the early Overlay 5 ranges, the constructor at `0x800C925C` establishes
the `D_8008512C` resource pointer that the release routine reads. The
descriptor setup at `0x800CC388` writes through the compiled record at
`D_800E71B8`. Its eight-byte layout remains exact in the linked data.

The Overlay 5 menu label block contains 39 referenced strings occupying
492 bytes and 49 compiler-emitted alignment bytes between them. The preceding
eight-byte header and three bytes after the last string remain unowned. The
menu option descriptors in the linked tail use C pointer fields for the labels
and links. All 39 label addresses are emitted as source relocations in that tail.

`config/us/matching_compiler_sections.tsv` gives compiler-emitted data its own
placement and digest. Thirty-one Overlay 2 sections provide 2,109 bytes of
literals and switch tables. Each section and its referring C routine were
linked from the same source and independently compared with the retail image.

Once coverage is complete, `make rebuild-rom` links the payloads and packs
them using the previously extracted inputs. Neither step opens the retail ROM.

## Archive map

| ID | ROM range | Records | Table | Stored extent | Logical stored | Expanded | Contents |
|---:|---|---:|---:|---:|---:|---:|---|
| 0 | `0x0012D0..0x0A8AA8` | 6 | 72 | 685,968 | 685,965 | 1,237,248 | resident program, two overlays, overlay data |
| 1 | `0x0A8AA8..0x14BE18` | 152 | 1,824 | 666,704 | 666,643 | 839,218 | 124 textures, 3 JPEGs, 25 graphics auxiliaries |
| 2 | `0x14BE18..0x14BEA6` | 1 | 12 | 130 | 130 | 598 | texture |
| 3 | `0x14BEA6..0x2B0536` | 255 | 3,060 | 1,456,796 | 1,456,677 | 2,009,205 | 153 models, 102 graphics auxiliaries |
| 4 | `0x2B0536..0x2DFA40` | 58 | 696 | 193,106 | 193,087 | 268,256 | 18 textures, 40 graphics auxiliaries |
| 5 | `0x2DFA40..0x2E2E16` | 2 | 24 | 13,246 | 13,246 | 31,768 | gameplay tables |
| 6 | `0x2E2E16..0x2E7D66` | 11 | 132 | 20,172 | 20,171 | 23,020 | 9 textures, 2 JPEGs |
| 7 | `0x2E7D66..0x9BEF02` | 237 | 2,844 | 7,169,664 | 7,169,529 | 7,169,529 | audio streams |
| 8 | `0x9BEF02..0xA8AF94` | 134 | 1,608 | 834,122 | 834,060 | 1,202,652 | 109 models, 24 graphics auxiliaries, one empty record |
| 9 | `0xA8AF94..0xAB1B96` | 50 | 600 | 158,122 | 158,102 | 250,716 | 27 textures, 23 graphics auxiliaries |
| 10 | `0xAB1B96..0xB36B52` | 330 | 3,960 | 540,740 | 540,577 | 888,232 | 328 textures, 2 JPEGs |
| 11 | `0xB36B52..0xB514DA` | 45 | 540 | 108,396 | 108,374 | 132,216 | 9 textures, 36 JPEGs |
| 12 | `0xB514DA..0xB514DA` | 0 | 0 | 0 | 0 | 0 | deliberately empty slot |
| 13 | `0xB514DA..0xB7427E` | 2 | 24 | 142,732 | 142,732 | 270,845 | team and player databases |
| 14 | `0xB7427E..0xBFE9D6` | 70 | 840 | 566,288 | 566,267 | 595,420 | 67 motions, 2 sprites, one empty record |

## Content inventory

The following counts come from file signatures or the archive loader path.
Stored sizes include each file's alignment byte when present. Expanded sizes
come from the archive records and are independently checked for every type-1
LZ stream.

| Content | Files | Stored bytes | Expanded bytes |
|---|---:|---:|---:|
| Resident program image | 1 | 284,652 | 488,128 |
| Executable overlays | 2 | 207,034 | 371,936 |
| Overlay data blocks | 2 | 194,250 | 377,152 |
| Audio streams | 237 | 7,169,664 | 7,169,529 |
| JPEG image files | 43 | 233,596 | 233,696 |
| Texture files with canonical headers | 516 | 1,104,924 | 1,680,504 |
| `TNMF` model files | 262 | 1,823,646 | 2,612,424 |
| `TMot` animation files | 67 | 547,866 | 556,096 |
| `TSpr` sprite files | 2 | 18,420 | 39,324 |
| Auxiliary graphics records | 214 | 816,120 | 1,087,489 |
| Gameplay tables | 2 | 13,246 | 31,768 |
| Team/player databases | 2 | 142,732 | 270,845 |
| Program metadata | 1 | 32 | 32 |
| Empty records | 2 | 4 | 0 |

“Auxiliary graphics” is intentionally a physical classification: these records
are palettes, texel planes, lookup blocks, and other graphics-side companions,
but several are components of a larger logical asset. They are not inflated
into a speculative asset count. The audio archive count and byte extents are
exact; music, speech, ambience, and effects remain one stream class until the
sound-number tables are named from code.

Counts in this table are physical file-record counts, not claims about the
number of player-visible songs, sound effects, models, or texture surfaces.
One logical asset may use several records, and one container may hold several
internal elements. Semantic counts will only be promoted after their owning
tables and loader relationships are reconstructed.

## Whole-program accounting

The old 411,132-byte code scope was a contiguous resident text envelope, not an
executable-byte count. It included the archive pointer table and embedded data,
and it excluded the loader and both overlays. Walking each executable region
and subtracting identified in-text data gives:

| Module | Code bytes | Initialized data/metadata | Function candidates |
|---|---:|---:|---:|
| Boot loader | 644 | 76 | 5 |
| Resident image | 393,288 | 94,840 | 1,360 |
| Overlay record 1 | 226,792 | 12,416 | 592 |
| Overlay record 2 | 204,776 | 33,930 | 567 provisional |
| Overlay record 4 | 132,728 | 0 | 328 |
| Overlay record 5 | 124,268 | 14,178 | 380 provisional |
| Program metadata record | 0 | 32 | 0 |
| **Total** | **1,082,496** | **155,472** | **3,232 catalogued** |

Records 2 and 5 were formerly classified wholesale as overlay data. Instruction
decoding and control-flow evidence show that 329,044 of their bytes are MIPS
code; the final 24 bytes formerly assigned to Overlay 4 data are also an
executable epilogue. The initialized-data ledger preserves the complete old
484,540-byte scope and marks all 329,068 reclassified bytes explicitly.

The boot-loader total is partitioned byte-for-byte in
[`config/us/loader_map.tsv`](../config/us/loader_map.tsv). Its five instruction
ranges occupy 644 bytes; a 12-byte alignment block and the 64-byte archive
boundary table occupy the remaining 76 bytes. The audit verifies contiguous
coverage, the ROM-to-VRAM mapping, and all sixteen table values against the
resident copy before accepting these totals. The code accounting includes the
unreachable store word at `0x802005DC` and the two zero words aligning the
archive boundary table after the data-cache routine. Both sit outside the
function catalogue.

The resident BSS is a further 82,464 zero-initialized bytes. Function totals
are explicitly candidates until source/linker reconstruction proves every
boundary. The corrected resident count excludes nine archive-pointer words and
the first rodata word that the broad executable-envelope scan had mistaken for
functions. It also excludes two words inside the RSP bootstrap that had been
misidentified as CPU entry points. The preceding SDK filesystem function,
`__osPfsSelectBank`, emits four trailing bytes at `0x80050EA0..0x80050EA4`.
The four bytes at `0x80050EA4..0x80050EA8` are the output alignment before
the RSP block. The exact SDK inputs, the two preceding libultra objects,
and the original SN ELFCONV, PREFSECT and PSYLINK reproduce the entire range
`0x80050B14..0x80054768` with an eight-byte-aligned RSP output section.
PSYLINK leaves the four bytes between the compiled owners unwritten.
The source-link ledger generates zeros from this reproduced placement.
Madden's original linker script remains unavailable. The 208-byte
bootstrap follows, including its final alignment.
[SN Systems ELF conversion documentation](https://ultra64.ca/files/documentation/sn-systems/SN_Systems_PC_Development_System_for_the_Nintendo_64.pdf#page=32). All three SDK 1.21 graphics
programs then link from their [RSP assembly sources](assembly-provenance.md)
at `0x80050F78..0x80054768`. The source build keeps RSP execution addresses
separate from resident storage placement. The combined SP task source emits
the original four-byte compiler tail at `0x8004D9E4..0x8004D9E8`. The
original Nintendo IRIX 2.0I `sptask.o` and `bcopy.o` together match
`0x8004D6F8..0x8004DCF8` after relocation, with the zeros already in
the task object's text section. Regrouping the PFS delete, controller-pak
detection, and read/write sources in their original archive-member order
also reproduces their native 8-, 4-, and 4-byte tails. The source retains the original function
boundaries and leaves C byte credit unchanged.
[Nintendo IRIX SDK archive](https://ultra64.ca/resources/software-test/).
The expanded program rows
sum to 1,237,968 bytes including the loader, and the code/data split above sums
to the same value.

The overlay boundary reviews are retained in
[`config/us/overlay1_boundary_findings.tsv`](../config/us/overlay1_boundary_findings.tsv)
and
[`config/us/overlay4_boundary_findings.tsv`](../config/us/overlay4_boundary_findings.tsv).
Their 1,297 observations record the evidence behind non-obvious splits, including
embedded data, fall-through entries, shared epilogues, interior aliases, and
cross-boundary branches. These findings are diagnostic constraints rather than
additional functions; they prevent ambiguous sweep seeds from silently
inflating the public function count.

Run `make audit` to regenerate the ignored JSON, TSV, and Markdown reports under
`build/us/audit/` from a verified local ROM. The complete location ledger is
committed as [`config/us/rom_files.tsv`](../config/us/rom_files.tsv); the test
suite requires it to match a fresh audit exactly.

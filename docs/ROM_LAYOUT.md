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
| `0x000000..0x001000` | 4,096 | Header and IPL3 |
| `0x001000..0x0012D0` | 720 | Boot loader |
| `0x0012D0..0xBFE9D6` | 12,572,422 | Fifteen archive slots |
| `0xBFE9D6..0xC00000` | 5,674 | Unused tail padding |

The sixteen archive boundary addresses are embedded at the start of the
resident program. One adjacent pair is equal, leaving fourteen non-empty
archives. Every non-empty archive has a table of 12-byte file records followed
by two-byte-aligned payloads. The tables and payload extents account for every
byte in the archive region:

- 1,353 file records
- 16,236 table bytes
- 12,556,186 stored payload bytes
- 12,555,560 logical payload bytes
- 626 alignment bytes
- no gaps or overlapping payloads

The complete physical-byte equation is therefore:

| Physical allocation | Bytes |
|---|---:|
| Header and IPL3 | 4,096 |
| Boot loader | 720 |
| Archive record tables | 16,236 |
| Archive payload extents | 12,556,186 |
| Unused tail padding | 5,674 |
| **Complete ROM** | **12,582,912** |

Every byte has an exact ROM start and exclusive end in the gap-free
[`config/us/rom_map.tsv`](../config/us/rom_map.tsv). It includes the header,
loader, all fourteen archive tables, the logical contents and alignment of
every record, and the final unused padding. The companion
[`config/us/rom_files.tsv`](../config/us/rom_files.tsv) retains the packed and
expanded sizes for each file record. The flat map contains 1,992 contiguous
intervals and covers addresses `0x000000..0xC00000` exactly once. Automated
tests regenerate both ledgers from the verified cartridge and reject any
difference.

The audit also reproduces the boot loader's type-1 LZ decoder. Decoding the
first file regenerates the surveyed resident program byte-for-byte after its
64-byte archive-boundary prefix.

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

The ranges below link from 1,326 source units and match 483,975 bytes of the
expanded retail payloads. These links use the manifest's section placements
and symbol declarations. Where code references shared literals and switch
tables, the C code's compiler output agrees with the corresponding bytes
compiled from the resident data source. The retail payload is read after
linking, for the byte comparison.

| Image | Linked range | Source units | Matching bytes |
| --- | --- | ---: | ---: |
| Boot | `0x80200410–0x802005DB` | 2 | 460 |
| Resident | `0x80028744–0x80028A57` | 1 | 788 |
| Resident | `0x8002A358–0x8002BBAF` | 14 | 6,232 |
| Resident | `0x8002BE5C–0x8002C107` | 4 | 684 |
| Resident | `0x8003AE80–0x8003B02B` | 1 | 428 |
| Resident | `0x8003D8F4–0x8003DB27` | 1 | 564 |
| Resident | `0x80044530–0x80044693` | 1 | 356 |
| Resident | `0x800457F0–0x80045A87` | 5 | 664 |
| Resident | `0x8004F9E8–0x80050E9F` | 9 | 5,304 |
| Resident | `0x80054768–0x800561FB` | 29 | 6,804 |
| Resident | `0x80056A88–0x80058D73` | 17 | 8,940 |
| Resident | `0x8005DE58–0x8005F863` | 14 | 6,668 |
| Resident | `0x80060370–0x8006492B` | 66 | 17,852 |
| Overlay 1 | `0x8008B8E8–0x8008CEA3` | 2 | 5,564 |
| Overlay 1 | `0x8008D1EC–0x8008F317` | 4 | 8,492 |
| Overlay 1 | `0x8008F414–0x8008F5FF` | 3 | 492 |
| Overlay 1 | `0x800920B8–0x80092FDB` | 5 | 3,876 |
| Overlay 1 | `0x80093110–0x800933BB` | 4 | 684 |
| Overlay 1 | `0x80094030–0x80094287` | 2 | 600 |
| Overlay 1 | `0x80098178–0x800992AB` | 6 | 4,404 |
| Overlay 1 | `0x80099BD4–0x8009A767` | 4 | 2,964 |
| Overlay 1 | `0x8009B280–0x8009B78F` | 2 | 1,296 |
| Overlay 1 | `0x8009B980–0x8009BBE3` | 3 | 612 |
| Overlay 1 | `0x8009BCB0–0x8009C3BB` | 3 | 1,804 |
| Overlay 1 | `0x8009C448–0x8009C9E7` | 3 | 1,440 |
| Overlay 1 | `0x8009EC0C–0x8009F34F` | 6 | 1,860 |
| Overlay 1 | `0x8009F4D4–0x8009FC43` | 2 | 1,904 |
| Overlay 1 | `0x8009FC44–0x800A03E3` | 1 | 1,952 |
| Overlay 1 | `0x800A03E4–0x800A10E3` | 6 | 3,328 |
| Overlay 1 | `0x800A10E4–0x800A1843` | 7 | 1,888 |
| Overlay 1 | `0x800A1A84–0x800A1CDB` | 2 | 600 |
| Overlay 1 | `0x800A2EB4–0x800A365B` | 6 | 1,960 |
| Overlay 1 | `0x800A6FCC–0x800A7513` | 3 | 1,352 |
| Overlay 1 | `0x800A76E8–0x800A801F` | 2 | 2,360 |
| Overlay 1 | `0x800A8CC0–0x800A8F87` | 2 | 712 |
| Overlay 1 | `0x800A9330–0x800A9F97` | 4 | 3,176 |
| Overlay 1 | `0x800AA370–0x800AAC3F` | 1 | 2,256 |
| Overlay 1 | `0x800AFA30–0x800B086F` | 4 | 3,648 |
| Overlay 1 | `0x800B1E14–0x800B1E97` | 2 | 132 |
| Overlay 1 | `0x800B1F30–0x800B22A3` | 5 | 884 |
| Overlay 1 | `0x800B22A4–0x800B2393` | 2 | 240 |
| Overlay 1 | `0x800B28B4–0x800B2DF7` | 4 | 1,348 |
| Overlay 1 | `0x800B3548–0x800B5027` | 6 | 6,880 |
| Overlay 1 | `0x800B5028–0x800B59BF` | 3 | 2,456 |
| Overlay 1 | `0x800B5D88–0x800B5E7F` | 4 | 248 |
| Overlay 1 | `0x800B6CC0–0x800B6D6B` | 2 | 172 |
| Overlay 1 | `0x800B7004–0x800B74FB` | 5 | 1,272 |
| Overlay 1 | `0x800B7680–0x800B7A77` | 4 | 1,016 |
| Overlay 1 | `0x800BAA80–0x800BAC0B` | 2 | 396 |
| Overlay 1 | `0x800BB728–0x800BBA63` | 3 | 828 |
| Overlay 1 | `0x800BC004–0x800BCB73` | 6 | 2,928 |
| Overlay 1 | `0x800BCB74–0x800BCE9F` | 2 | 812 |
| Overlay 1 | `0x800BCF98–0x800BD853` | 7 | 2,236 |
| Overlay 1 | `0x800BDAE8–0x800BDF67` | 3 | 1,152 |
| Overlay 1 | `0x800BE980–0x800BEF33` | 5 | 1,460 |
| Overlay 1 | `0x800BF1C8–0x800BF96B` | 8 | 1,956 |
| Overlay 1 | `0x800C0AE4–0x800C0BBB` | 2 | 216 |
| Overlay 1 | `0x800C0C8C–0x800C1177` | 4 | 1,260 |
| Overlay 1 | `0x800C12B4–0x800C13FF` | 3 | 332 |
| Overlay 1 | `0x800C1608–0x800C1B5B` | 5 | 1,364 |
| Overlay 1 | `0x800C1EF8–0x800C1FA7` | 2 | 176 |
| Overlay 1 | `0x800C20F0–0x800C218F` | 2 | 160 |
| Overlay 1 | `0x800C2310–0x800C2D9F` | 2 | 2,704 |
| Overlay 2 | `0x8008B8E8–0x8008B917` | 1 | 48 |
| Overlay 2 | `0x8008B9FC–0x8008BA57` | 1 | 92 |
| Overlay 2 | `0x8008BA78–0x8008BAAB` | 1 | 52 |
| Overlay 2 | `0x8008BACC–0x8008BAEB` | 1 | 32 |
| Overlay 2 | `0x8008BAEC–0x8008BAF7` | 1 | 12 |
| Overlay 2 | `0x8008BAF8–0x8008BB03` | 1 | 12 |
| Overlay 2 | `0x8008BB04–0x8008BB07` | 1 | 4 |
| Overlay 2 | `0x8008BB5C–0x8008BB8B` | 1 | 48 |
| Overlay 2 | `0x8008BB90–0x8008BBAF` | 1 | 32 |
| Overlay 2 | `0x8008BCF0–0x8008BE03` | 5 | 276 |
| Overlay 2 | `0x8008BE68–0x8008BEA7` | 1 | 64 |
| Overlay 2 | `0x8008BF0C–0x8008BF1B` | 1 | 16 |
| Overlay 2 | `0x8008C07C–0x8008C09F` | 1 | 36 |
| Overlay 2 | `0x8008C10C–0x8008C10F` | 1 | 4 |
| Overlay 2 | `0x8008C21C–0x8008C243` | 1 | 40 |
| Overlay 2 | `0x8008C244–0x8008C277` | 1 | 52 |
| Overlay 2 | `0x8008C314–0x8008C337` | 1 | 36 |
| Overlay 2 | `0x8008C3A4–0x8008C3A5` | 1 | 2 |
| Overlay 2 | `0x8008C3A8–0x8008CE93` | 2 | 2,796 |
| Overlay 2 | `0x8008CE98–0x8008CEAD` | 1 | 22 |
| Overlay 2 | `0x8008CEB0–0x80099DF7` | 132 | 53,064 |
| Overlay 2 | `0x8009AC70–0x800BD8C7` | 434 | 142,424 |
| Overlay 4 | `0x800C6AD4–0x800C6FB3` | 1 | 1,248 |
| Overlay 4 | `0x800CC5C4–0x800CCA7B` | 7 | 1,208 |
| Overlay 4 | `0x800CDBD0–0x800CE507` | 1 | 2,360 |
| Overlay 4 | `0x800CFC44–0x800CFE27` | 1 | 484 |
| Overlay 4 | `0x800DC604–0x800DC653` | 1 | 80 |
| Overlay 4 | `0x800E1188–0x800E18CB` | 3 | 1,860 |
| Overlay 4 | `0x800E39BC–0x800E49EB` | 8 | 4,144 |
| Overlay 5 | `0x800C5F50–0x800C616C` | 1 | 541 |
| Overlay 5 | `0x800C6170–0x800C8593` | 23 | 9,252 |
| Overlay 5 | `0x800C8598–0x800C8DAB` | 19 | 2,068 |
| Overlay 5 | `0x800C8E1C–0x800CA507` | 18 | 5,868 |
| Overlay 5 | `0x800CA5CC–0x800CDAE3` | 33 | 13,592 |
| Overlay 5 | `0x800CDAE4–0x800CDDD7` | 2 | 756 |
| Overlay 5 | `0x800CDFF0–0x800D0CEB` | 21 | 11,516 |
| Overlay 5 | `0x800D2068–0x800D209B` | 1 | 52 |
| Overlay 5 | `0x800D20A0–0x800D6BA3` | 65 | 19,204 |
| Overlay 5 | `0x800D785C–0x800DAF1B` | 29 | 14,016 |
| Overlay 5 | `0x800DAF20–0x800DE8FB` | 52 | 14,812 |
| Overlay 5 | `0x800DE900–0x800E0B63` | 50 | 8,804 |
| Overlay 5 | `0x800E0B68–0x800E10D3` | 10 | 1,388 |
| Overlay 5 | `0x800E10D8–0x800E129B` | 3 | 452 |
| Overlay 5 | `0x800E12A0–0x800E3713` | 41 | 9,332 |
| Overlay 5 | `0x800E44B4–0x800E7C15` | 1 | 14,178 |

The resident range starting at `0x8002BE5C` checks four independently
compiled switch tables totaling 164 bytes.
The Overlay 2 data range starting at `0x8008BCF0` includes four bytes of
padding emitted after the switch table in `func_800AA6EC`. The linked range
and the four corresponding text owners match both Overlay 2 images.
The Overlay 2 range through `0x80099DF7` links using declared symbols and
seven independently compiled initialized slices totaling 340 bytes.
The settings routine at `0x8009652C` reads offset `0xF` through the same
40-byte record that the adjacent load and save routines copy. A separate
Overlay 2 window starting at `0x8009AC70` links through the last declared
text span using 49 independently
checked initialized slices totaling 3,123 bytes. The Overlay 5 range starting
at `0x800D20A0` checks eight independently compiled resident slices totaling
400 bytes. The routine at `0x800D5918`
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
| Resident image | 393,288 | 94,840 | 1,366 |
| Overlay record 1 | 226,792 | 12,416 | 960 |
| Overlay record 2 | 204,776 | 33,930 | 606 provisional |
| Overlay record 4 | 132,728 | 0 | 420 |
| Overlay record 5 | 124,268 | 14,178 | 408 provisional |
| Program metadata record | 0 | 32 | 0 |
| **Total** | **1,082,496** | **155,472** | **3,765 catalogued** |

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
functions. It also excludes two interior words in the 14,536-byte resident RSP
microcode/data region that had been misidentified as CPU entry points. The
region begins with eight alignment bytes, the standard 204-byte RSP task
bootstrap at `0x80050EA8..0x80050F74`, four more alignment bytes, and a
5,168-byte F3DEX FIFO graphics program at `0x80050F78..0x800523A8`. The
bootstrap is reconstructed and assembled byte-for-byte; the graphics boundary
is confirmed by an exact cross-image comparison but remains unmatched until a
source reconstruction is in-tree. Byte totals and ROM locations are exact.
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

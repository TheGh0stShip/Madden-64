# Assembly provenance

Assembly is retained only when external source evidence identifies the original
unit as handwritten assembly, or when the range is an alternate entry/shared
tail that cannot be owned by a standalone C function. A byte match by itself is
not provenance.

## Reconstructed original inline-assembly fixed-point macros

Seventy-three exact functions use the two fixed-point expressions reconstructed
in `include/fixmul.h`. They are deliberately **not** credited as ordinary C or
as standalone handwritten-assembly functions. They form the separate
`original_inline_asm` evidence class.

The provenance is internal, repeated instruction-shape evidence rather than a
surviving EA source file. Across unrelated resident and overlay translation
units, each mathematical operation appears as one of two invariant sequences:

- `FIXMUL` always uses `$t6/$t7` as scratch, reads both HI/LO, and combines the
  same complementary 16-bit shifts.
- `FIXMUL8` always performs two explicit arithmetic right shifts into `$t6/$t7`,
  multiplies those fixed registers, reads LO, and retains two explicit `nop`
  instructions after `mflo`.

Those fixed scratch registers, repeated shifts, and explicit post-`mflo` nops
persist across surrounding register-allocation contexts. Ordinary C compiled by
the project compiler does not emit that invariant shape; a source-level inline
assembly macro does. The same two sequences recur at every eligible site, while
their operands and surrounding C control flow vary. This is evidence for a
shared original macro family, though not for the historical macro spellings.

The reconstructed header is pinned by SHA-256 in
`config/us/progress.toml`. The report generator accepts a function into this
class only when its manifest row compiles exactly, its source includes that
pinned header, it uses no other instruction-emitting assembly, and it uses no
function-specific normalizer. Any other inline/register assembly remains
assembly-assisted or excluded. This narrow policy implements the project-owner
ruling to preserve the original macro behavior as a distinct class without
inflating ordinary-C progress.

## CIC-NUS-6102/7101 IPL3

Cartridge offsets `0x40..0x1000` are Nintendo's standard 4,032-byte
CIC-NUS-6102/7101 IPL3. The complete range has SHA-256
`61e88238552c356c23d19409fe5570ee6910419586bc6fc740f638f761adc46e`, the
known 6102/7101 identity, and byte-matches the pinned
[N64-IPL reconstruction](https://github.com/decompals/N64-IPL/blob/928f59089c18a95cbffa59938a18fa6032c5d78c/src/ipl3.s).
That upstream explicitly classifies `src/ipl3.s` as an IPL3 disassembly and
documents the IDO 5.3 `-O2` matching recipe. Madden's copy is retained as
handwritten boot assembly rather than credited as C.

`tools/build_ipl3.py` compiles the checked-in source with IDO 5.3, relocates
its `.text` to `0xA4000040`, and rejects any output other than the exact retail
size and digest. The whole-cartridge packer consumes that compiled result, not
an extracted IPL3 binary. `tests/test_build_ipl3.py` exercises the independent
source-build gate.

## Boot cache routines

The two cache routines in the boot loader are standard libultra assembly, not
KMC-generated game C. Their identities are fixed by their complete instruction
sequences, constants, cache operations, and control flow:

| Madden range | Identity | Upstream assembly evidence |
| --- | --- | --- |
| `0x802005E0..0x80200654` | `osInvalICache` | [`src/os/invalicache.s`](https://github.com/n64decomp/libreultra/blob/1aca5c13ca041cef86f8dc194b727361dad9c09b/src/os/invalicache.s) |
| `0x80200660..0x80200688` | `osWritebackDCacheAll` | [`src/os/writebackdcacheall.s`](https://github.com/n64decomp/libreultra/blob/1aca5c13ca041cef86f8dc194b727361dad9c09b/src/os/writebackdcacheall.s) |

Both referenced upstream units are explicitly `.s` sources. The first has the
same `0x4000` I-cache-size threshold, 32-byte line mask/step, hit-invalidate
loop, and full-cache index-invalidate loop. The second has the same KSEG0 base,
`0x2000` D-cache size, 16-byte line step, and index-writeback-invalidate loop.
Madden's reconstructed sources compile to the stored ROM SHA-256 values in
`config/us/matching_loader_asm_units.tsv`.

The 16-byte boot entry is not covered by this libultra evidence. It remains a
separate provenance obligation rather than being inferred handwritten merely
because it initializes the stack before calling C.

## Resident libultra assembly

The resident image also contains standard libultra units whose identities are
established by their complete instruction sequences and by pinned upstream
sources that are themselves `.s` files.  These are not credited as decompiled
C.  They are credited separately as proven handwritten assembly:

| Madden source | Identity | Upstream assembly evidence |
| --- | --- | --- |
| `src/libultra/exceptasm.s` | `__osException` | [`src/os/exceptasm.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/exceptasm.s) |
| `src/libultra/bcopy.s` | `bcopy` | [`src/libc/bcopy.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/libc/bcopy.s) |
| `src/libultra/bzero.s` | `bzero` | [`src/libc/bzero.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/libc/bzero.s) |
| `src/libultra/os_interrupt.s` | `__osGetSR` | [`src/os/getsr.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/getsr.s) |
| `src/libultra/os_interrupt.s` | `__osDisableInt`, `__osRestoreInt` | [`src/os/interrupt.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/interrupt.s) |
| `src/libultra/os_get_int_mask.s`, `os_set_int_mask.s` | `osGetIntMask`, `osSetIntMask` | [`getintmask.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/getintmask.s), [`setintmask.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/setintmask.s) |
| `src/libultra/os_inval_dcache.s`, `os_inval_icache.s` | `osInvalDCache`, `osInvalICache` | [`invaldcache.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/invaldcache.s), [`invalicache.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/invalicache.s) |
| `src/libultra/os_writeback_dcache.s`, `os_writeback_dcache_all.s` | `osWritebackDCache`, `osWritebackDCacheAll` | [`writebackdcache.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/writebackdcache.s), [`writebackdcacheall.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/writebackdcacheall.s) |
| `src/libultra/os_map_tlb_rdb.s`, `os_probe_tlb.s` | `osMapTLBRdb`, `__osProbeTLB` | [`maptlbrdb.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/maptlbrdb.s), [`probetlb.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/probetlb.s) |
| `src/libultra/os_set_fpc_csr.s`, `os_set_sr.s` | `__osSetFpcCsr`, `__osSetSR` | [`setfpccsr.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/setfpccsr.s), [`setsr.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/setsr.s) |
| `src/libultra/os_get_count.s`, `os_set_compare.s` | `osGetCount`, `__osSetCompare` | [`getcount.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/getcount.s), [`setcompare.s`](https://github.com/decompals/ultralib/blob/e24c836796df4bf520ff8b11a5c9d2cea3a66cbd/src/os/setcompare.s) |

The row-level evidence, exact Madden ranges, and pinned links are maintained in
`config/us/handwritten_asm_provenance.tsv`. It currently covers 19,176 bytes.
The assembly-reference track remains broader: an `.s` file is not promoted to
this proven-handwritten set merely because its bytes match the ROM.

## Resident Psy-Q startup

The resident entry at `0x80000440..0x8000047C` uses the handwritten SN Systems
`SNMAIN.S` template preserved in the released Frogger 2 Nintendo 64 source.
The source explicitly handles an empty BSS, increments the word pointer,
clears the preceding word in the loop branch's delay slot, calls the game,
and traps if that call returns. This sequence matches the complete Madden
entry when assembled with stack top `0x803FFFF0`, BSS bounds
`0x800776C0..0x8008B8E0`, and game entry `0x8002E6C8`. The GNU source keeps
the call as a relocation to the matching resident thread startup routine.
[Pinned SNMAIN.S source](https://github.com/HighwayFrogs/frogger2-n64/blob/883acffd611be1199d60bd2f889aaf8881801f02/N64/SNMAIN.S).

## RSP task bootstrap

The 208-byte range at `0x80050EA8..0x80050F78` contains the SDK's
`rspboot` and its final four alignment bytes. Its task-header offsets, DMA polling, yield handling and
jump to the loaded microcode agree with the independently reconstructed SDK
assembly. The reference reconstruction and Madden source each assemble all
51 instructions to the same bytes. The Nintendo reference identifies this
task bootstrap, and the SGI guide specifies its execution origin and the
period RSP assembly workflow. [SDK reference reconstruction](https://github.com/zeldaret/oot/blob/da4a1f661cc87c8a31b65310f8940a5c5f0927d6/rsp/rspboot.s) · [Nintendo function reference](https://ultra64.ca/files/documentation/online-manuals/man/n64man/ucode/rspboot.html) · [SGI RSP programmer's guide](https://ultra64.ca/files/documentation/silicon-graphics/SGI_Nintendo_64_RSP_Programmers_Guide.pdf#page=145).

Madden's GNU assembler recipe checks the RSP jump labels at their
`0x04001000` execution origin. Its object has no relocations, so the
resident source linker can place the same bytes in RDRAM unchanged.

## SDK graphics microcode 1.21

The original Nintendo OS/PC 2.0H SDK includes `GSPF3DEX.FIFO.O`,
`GSPL3DEX.FIFO.O`, and `GSPF3DLX.REJ.FIFO.O` under `USR/LIB/PR`.
The package changelog identifies these objects as the January 14, 1997
version 1.21 release, also named in each object's embedded DMEM banner.
All three original `.text` and `.data` sections match the raw resident
record and all four overlay composites. The original `RSPBOOT.O` also
matches the full bootstrap. The SDK ISO has SHA-256
`c6ec53fe3da3ca7d3e26e489f70e72a56ed7af04ba2d84092916764a9395a0a5`.
[Nintendo SDK archive](https://ultra64.ca/resources/software-test/).

SGI's graphics microcode build example assembles `gmain.s` and the graphics
overlay `.s` files with `rspasm`, combines their blocks with `buildtask`, and
packages the resulting text and data with `rsp2elf`. Its first DMEM table
records the assembler-defined IMEM destinations and the storage offsets and
lengths filled by `buildtask`. All twelve graphics blocks here follow that
layout. Their native RSP register operations, overlapping IMEM destinations,
and SDK ELF layout corroborate the assembly origin. The archived SDK objects
establish the identity and bytes. The `.s` files here reconstruct their executable
instructions with local labels and explicit delay slots. [SGI graphics overlay recipe](https://ultra64.ca/files/documentation/silicon-graphics/SGI_Nintendo_64_RSP_Programmers_Guide.pdf#page=138).

| Program | Madden text range | DMEM table in resident data | DMA blocks |
| --- | --- | --- | ---: |
| F3DEX | `0x80050F78..0x800523A8` | `0x80075D00` | 5 |
| L3DEX | `0x800523A8..0x80053398` | `0x80076500` | 2 |
| F3DLX.Rej | `0x80053398..0x80054768` | `0x80076D00` | 5 |

The source object lane assembles the blocks in their stored order at the IMEM
addresses supplied by the tables. The F3DLX.Rej source emits eight final
alignment bytes outside its last DMA block, as present in the original SDK
ELF text section. The [matching manifest](../config/us/matching_rsp_graphics_asm_units.tsv)
pins each assembled text digest. The [resident window verifier](../tools/verify_program_windows.py)
checks the linked output against both retail views. The SDK objects are
reference evidence used for provenance and byte comparison.

## Assembler compatibility is not handwritten code

The genuine-C report permits only generic emulation of the original assembler's
macro and literal behavior. `KMC-ABS-SYM-PAIR` is one such rule: for a bare
absolute load such as GCC's `lw $2,D_80087B64`, ASN64 used the load destination
as the `%hi` base (`lui $2`; `lw $2,%lo(...)($2)`). That dependency also fixes
the architecturally required load-delay scheduling. This rule depends only on
the instruction form, not on a function name, address, register allocation, or
desired target sequence.

`FP32-PAIR` is another generic ASN64 compatibility rule. With `-mfp32`, ASN64
materializes an `ldc1` or `sdc1` pseudo-operation as odd/even `lwc1` or
`swc1` words. The rule depends only on the pseudo-operation, register pair,
and addressing operand; it does not inspect a function name, target address,
or desired instruction sequence. Ordinary C using this assembler lane remains
eligible for matching-C credit.

Function-specific scheduling or instruction-rewrite normalizers remain excluded
from genuine-C progress. Their rows are retained only as assembly-assisted
reference coverage until their source produces the ROM instructions directly.

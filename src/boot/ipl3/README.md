# CIC-NUS-6102/7101 IPL3 source

`ipl3.s` and its assembly headers are the CIC-NUS-6102/7101 selection from
the [decompals/N64-IPL reconstruction at revision
`928f59089c18a95cbffa59938a18fa6032c5d78c`](https://github.com/decompals/N64-IPL/tree/928f59089c18a95cbffa59938a18fa6032c5d78c).
Only trailing whitespace was normalized when the files were imported.

Madden Football 64 uses that standard IPL3 verbatim at cartridge offsets
`0x40..0x1000`. `tools/build_ipl3.py` reproduces the upstream IDO 5.3 `-O2`,
MIPS II, o32 assembly recipe and relocates `.text` to `0xA4000040`. The build
must produce exactly 4,032 bytes with SHA-256
`61e88238552c356c23d19409fe5570ee6910419586bc6fc740f638f761adc46e`.

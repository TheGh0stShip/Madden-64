# Madden type-1 LZ reconstruction

Madden Football 64 uses a type-1 LZ stream for 961 main-archive records and four
trailing-archive records. `tools/madden_lzta.py` reconstructs the historical
compressor from expanded bytes alone. Both its C core and pure-Python fallback
produce all 965 stored streams byte-for-byte, including copy choices, literal
controls, zero-length literal no-ops, headers, and terminators.

The match finder is a single-root Okumura-style binary search tree with a 64 KiB
ring, 127-byte lookahead, greedy-longest parsing, minimum copy length three,
strictly-longer best-match updates, full-match replacement, and predecessor
deletion at the ring boundary. A single root is significant after the ring wraps:
predecessor promotion can reshape comparisons across first-byte groups and exactly
accounts for the long-stream tie choices.

The serializer models 4096-byte stored-output pages, counted from the five-byte
header. Literal controls/data and three-byte copy tokens do not cross a page end.
Literal runs split at 127 and at page boundaries; `0x80` no-op controls fill page
tails where required. This explains all adjacent literal controls observed in the
retail streams without per-record hints or extracted token recipes.

Verification:

```sh
PYTHONPATH=tools:<path-to-n64-decomp-kit> python3 tools/lzta_verify_all.py --jobs 8
MADDEN_LZTA_NO_C=1 PYTHONPATH=tools:<path-to-n64-decomp-kit> \
  python3 tools/lzta_verify_all.py --jobs 8
```

Each command must report `965/965 exact`. The complete packer and the incremental
program packer both call this encoder, and both rebuild the 12 MiB retail cartridge
with SHA-256 `39f25dad3af4782a909bf58d7127acae700ea7c6f17c48d39ab76fe331735d6f`.

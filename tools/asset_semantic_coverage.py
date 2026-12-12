#!/usr/bin/env python3
"""Exact three-way byte accounting of every expanded asset record.

Every byte of every asset record (all manifest kinds except program/overlay/empty
records) lands in exactly one bucket:

* ``semantic`` - authored content, standard container metadata and authored-but-unread
  fields (policy: these are source, not residue);
* ``derived``  - encoder-generated structure: constants, lengths/counts, offsets,
  alignment and fill that the encoder recomputes from the semantic model;
* ``residue``  - proven non-source bytes rebuilt verbatim (stale RAM, converter
  leftovers) that are reported, never credited.

Records whose family has no registered codec are ``unclaimed`` (a fourth, ideally
empty column) so the identity semantic+derived+residue+unclaimed == bytes always holds.

Accounting hook (implemented by codec modules, never hardcoded here)::

    module.account(binary: bytes) -> {"semantic": int, "derived": int, "residue": int}

The three values must be non-negative and sum to ``len(binary)``. Registered
codecs without an explicit hook fail closed.
"""

from __future__ import annotations

import argparse
import json
from collections import defaultdict
from pathlib import Path

import semantic_formats
import madden_tail_archive

NON_ASSET_KINDS = {"resident_program", "program_overlay", "overlay_data",
                   "program_metadata", "empty_record"}
BUCKETS = ("semantic", "derived", "residue", "unclaimed")
HOOK = "account"


def account_record(codec, binary: bytes) -> tuple[dict, bool]:
    """Return ({bucket: bytes}, used_hook) for one record; validates the identity."""
    size = len(binary)
    if codec is None:
        return {"semantic": 0, "derived": 0, "residue": 0, "unclaimed": size}, False
    hook = getattr(codec.load(), HOOK, None)
    if callable(hook):
        got = hook(binary)
        row = {k: int(got.get(k, 0)) for k in ("semantic", "derived", "residue")}
        extra = set(got) - {"semantic", "derived", "residue"}
        if extra:
            raise ValueError(f"{codec.module}.{HOOK} returned unknown buckets {extra}")
        used = True
    else:
        raise ValueError(f"{codec.module} has no explicit {HOOK} hook")
    row["unclaimed"] = 0
    if any(v < 0 for v in row.values()) or sum(row.values()) != size:
        raise ValueError(f"{codec.module} accounting {row} does not sum to {size}")
    return row, used


def coverage(expanded: Path, tail_source: Path | None = None) -> dict:
    manifest = json.loads((expanded / "manifest.json").read_text())
    table = defaultdict(lambda: {"records": 0, "bytes": 0, **{b: 0 for b in BUCKETS},
                                 "hook_records": 0, "codecs": set()})
    for item in manifest["entries"]:
        kind = item["kind"]
        if kind in NON_ASSET_KINDS:
            continue
        binary = (expanded / item["path"]).read_bytes()
        if len(binary) != item["expanded_size"]:
            raise ValueError(f"{item['path']} size differs from manifest")
        codec = semantic_formats.codec_for(kind, item["archive"], item["index"])
        acc, used = account_record(codec, binary)
        row = table[kind]
        row["records"] += 1
        row["bytes"] += len(binary)
        row["hook_records"] += used
        if codec is not None:
            row["codecs"].add(codec.module)
        for b in BUCKETS:
            row[b] += acc[b]
    if tail_source is None:
        tail_source = expanded.parent / "full-pack-inputs" / "tail-archive.json"
    if not tail_source.is_file():
        raise ValueError(f"missing trailing-archive semantic source: {tail_source}")
    hook = getattr(madden_tail_archive, "account", None)
    if not callable(hook):
        raise ValueError("madden_tail_archive has no explicit account hook")
    tail = hook(json.loads(tail_source.read_text()))
    required = {"records", "bytes", "semantic", "derived", "residue"}
    if not isinstance(tail, dict) or set(tail) != required:
        raise ValueError("madden_tail_archive.account returned invalid buckets")
    if (any(type(tail[key]) is not int or tail[key] < 0 for key in required)
            or tail["semantic"] + tail["derived"] + tail["residue"] != tail["bytes"]):
        raise ValueError("madden_tail_archive accounting identity failed")
    table["trailing_archive_assets"] = {
        "records": tail["records"], "bytes": tail["bytes"],
        "semantic": tail["semantic"], "derived": tail["derived"],
        "residue": tail["residue"], "unclaimed": 0,
        "hook_records": tail["records"], "codecs": {"madden_tail_archive"},
    }
    out = {}
    for kind, row in sorted(table.items()):
        row["codecs"] = sorted(row["codecs"])
        assert sum(row[b] for b in BUCKETS) == row["bytes"]
        out[kind] = row
    return out


def totals(rows: dict) -> dict:
    keys = ("records", "bytes", "hook_records", *BUCKETS)
    return {k: sum(r[k] for r in rows.values()) for k in keys}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("expanded", type=Path, nargs="?",
                        default=Path("build/us/extracted_records"))
    parser.add_argument("--json", action="store_true", help="emit JSON")
    args = parser.parse_args()
    rows = coverage(args.expanded)
    total = totals(rows)
    if args.json:
        print(json.dumps({"families": rows, "total": total}, indent=2))
        return 0
    head = f"{'family':20} {'recs':>5} {'bytes':>9} {'semantic':>9} {'derived':>9} " \
           f"{'residue':>8} {'unclaimed':>9}  hook"
    print(head)
    for kind, r in list(rows.items()) + [("total", total)]:
        mark = f"{r['hook_records']}/{r['records']}"
        print(f"{kind:20} {r['records']:5} {r['bytes']:9} {r['semantic']:9} "
              f"{r['derived']:9} {r['residue']:8} {r['unclaimed']:9}  {mark}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

#!/usr/bin/env python3
"""Verify a recipe-free type-1 LZ encoder against every retail stored stream.

Usage:
    python3 tools/lzta_verify_all.py --encoder madden_lzta:encode [--json out.json] [--jobs N]

The retail stored stream is read straight from the ROM (rom_start + logical_stored_size,
checked against the manifest sha256), so the comparison does not depend on recipes.
Expanded payloads come from build/us/extracted_records.  The four trailing-archive
streams are located by scanning the ROM after the last main record for the 4-row table.

The encoder is any ``module:function`` taking ``payload: bytes`` and returning the full
stored stream (header + tokens + terminator).  ``builtin:greedy`` is a simple greedy
reference encoder used for self-test.
"""

from __future__ import annotations

import argparse
import hashlib
import importlib
import importlib.util
import json
import os
import struct
import sys
from collections import Counter
from multiprocessing import Pool
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HEADER = b"\x01\x00\x00\x10\x00"
CLASSES = ("copy_distance_tie", "copy_length", "literal_split", "zero_literal_noop",
           "header", "terminator", "other")
DEFAULT_ROM = ROOT / "Madden Football 64 (USA).z64"
DEFAULT_RECORDS = ROOT / "build/us/extracted_records"


# ---------------------------------------------------------------- reference encoder

def greedy_encode(payload: bytes, max_chain: int = 256) -> bytes:
    """Greedy longest-match encoder (min 3, max 127, window 65535, maximal literal runs)."""
    n = len(payload)
    out = bytearray(HEADER)
    head: dict[bytes, int] = {}
    prev = [-1] * n
    lits = bytearray()

    def flush():
        i = 0
        while i < len(lits):
            chunk = lits[i:i + 127]
            out.append(0x80 | len(chunk))
            out.extend(chunk)
            i += 127
        lits.clear()

    def insert(p):
        if p + 3 <= n:
            k = payload[p:p + 3]
            prev[p] = head.get(k, -1)
            head[k] = p

    pos = 0
    while pos < n:
        best_len, best_dist = 0, 0
        if pos + 3 <= n:
            cand = head.get(payload[pos:pos + 3], -1)
            limit = min(127, n - pos)
            chain = 0
            while cand >= 0 and pos - cand <= 65535 and chain < max_chain:
                length = 3
                while length < limit and payload[cand + length] == payload[pos + length]:
                    length += 1
                if length > best_len:
                    best_len, best_dist = length, pos - cand
                    if length == limit:
                        break
                cand = prev[cand]
                chain += 1
        if best_len >= 3:
            flush()
            out.append(best_len)
            out += struct.pack("<H", best_dist)
            for p in range(pos, pos + best_len):
                insert(p)
            pos += best_len
        else:
            lits.append(payload[pos])
            insert(pos)
            pos += 1
    flush()
    out.append(0)
    return bytes(out)


# ---------------------------------------------------------------- tokenizer / taxonomy

def tokenize(stored: bytes):
    """Return (tokens, status).  Token = (kind, expanded_pos, length, distance, stored_off).

    kind is 'lit' or 'copy'.  status is 'ok', 'bad_header', 'unterminated', 'trailing',
    or 'invalid'.
    """
    if not stored.startswith(HEADER):
        return [], "bad_header"
    pos, out, toks = len(HEADER), 0, []
    while pos < len(stored):
        off = pos
        c = stored[pos]
        pos += 1
        if c == 0:
            return toks, ("ok" if pos == len(stored) else "trailing")
        count = c & 0x7F
        if c & 0x80:
            if pos + count > len(stored):
                return toks, "invalid"
            toks.append(("lit", out, count, 0, off))
            pos += count
        else:
            if pos + 2 > len(stored):
                return toks, "invalid"
            d = stored[pos] | (stored[pos + 1] << 8)
            if not 0 < d <= out:
                return toks, "invalid"
            toks.append(("copy", out, count, d, off))
            pos += 2
        out += count
    return toks, "unterminated"


def _classify_segment(a, b) -> str:
    if any(t[0] == "lit" and t[2] == 0 for t in a + b):
        return "zero_literal_noop"
    if all(t[0] == "lit" for t in a + b):
        return "literal_split"
    if (len(a) == 1 and len(b) == 1 and a[0][0] == b[0][0] == "copy"
            and a[0][2] == b[0][2]):
        return "copy_distance_tie"
    if any(t[0] == "copy" for t in a) and any(t[0] == "copy" for t in b):
        return "copy_length"
    return "other"


def compare(retail: bytes, ours: bytes) -> dict:
    """Byte compare plus a taxonomy of mismatched token regions."""
    result = {"exact": retail == ours, "first_diff": None,
              "retail_size": len(retail), "encoded_size": len(ours),
              "classes": {}, "first_class": None}
    if result["exact"]:
        return result
    n = min(len(retail), len(ours))
    first = next((i for i in range(n) if retail[i] != ours[i]), n)
    result["first_diff"] = first
    counts: Counter = Counter()
    first_class = None
    if retail[:5] != ours[:5]:
        counts["header"] += 1
        first_class = "header"
    ta, sa = tokenize(retail if retail[:5] == HEADER else HEADER + retail[5:])
    tb, sb = tokenize(ours if ours[:5] == HEADER else HEADER + ours[5:])
    if sa != "ok" or sb != "ok":
        counts["terminator"] += 1
    # walk both token lists, splitting at common token-start expanded positions
    i = j = 0
    while i < len(ta) or j < len(tb):
        if (i < len(ta) and j < len(tb) and ta[i][:4] == tb[j][:4]):
            i += 1
            j += 1
            continue
        start_a, start_b = i, j
        # advance until both sit on the same expanded position with the same
        # following token-start, consuming at least one token on some side
        while True:
            pa = ta[i][1] + ta[i][2] if i < len(ta) else None
            pb = tb[j][1] + tb[j][2] if j < len(tb) else None
            if pa is None and pb is None:
                i, j = len(ta), len(tb)
                break
            if pb is None or (pa is not None and pa < pb):
                i += 1
            elif pa is None or pb < pa:
                j += 1
            else:
                i += 1
                j += 1
            ca = ta[i][1] if i < len(ta) else None
            cb = tb[j][1] if j < len(tb) else None
            if ca == cb:
                # skip zero-length literal no-ops on either side into this segment
                while i < len(ta) and ta[i][0] == "lit" and ta[i][2] == 0:
                    i += 1
                while j < len(tb) and tb[j][0] == "lit" and tb[j][2] == 0:
                    j += 1
                break
        cls = _classify_segment(ta[start_a:i], tb[start_b:j])
        counts[cls] += 1
        if first_class is None:
            first_class = cls
    if not counts:
        counts["terminator" if retail[:n] == ours[:n] else "other"] += 1
    if first_class is None:
        first_class = next(iter(counts))
    result["classes"] = dict(counts)
    result["first_class"] = first_class
    return result


# ---------------------------------------------------------------- data sources

def load_streams(rom_path: Path, records_dir: Path, include_tail: bool = True):
    rom = rom_path.read_bytes()
    manifest = json.loads((records_dir / "manifest.json").read_text())
    streams = []
    max_end = 0
    for e in manifest["entries"]:
        max_end = max(max_end, e["rom_end"])
        if e["encoding"] != "lz-type-1":
            continue
        stored = rom[e["rom_start"]:e["rom_start"] + e["logical_stored_size"]]
        if hashlib.sha256(stored).hexdigest() != e["stored_sha256"]:
            raise SystemExit(f"ROM stored bytes do not match manifest for {e['path']}")
        streams.append({"name": e["path"], "payload_path": str(records_dir / e["path"]),
                        "retail": stored})
    if include_tail:
        streams.extend(locate_tail(rom, max_end))
    return streams


def locate_tail(rom: bytes, start: int):
    """Find the 4-row trailing archive (first u32 == 48) after the main records."""
    pos = start
    while True:
        pos = rom.find(b"\x00\x00\x00\x30", pos)
        if pos < 0:
            return []
        try:
            rows = [struct.unpack_from(">III", rom, pos + 12 * k) for k in range(4)]
            out = []
            for k, (off, size, flags) in enumerate(rows):
                if not flags & 0x80000000 or off < 48:
                    raise ValueError
                stored = rom[pos + off:pos + off + (flags & 0x7FFFFFFF)]
                toks, status = tokenize(stored)
                if status != "ok" or sum(t[2] for t in toks) != size:
                    raise ValueError
                out.append({"name": f"tail/stream_{k}", "retail": stored,
                            "payload": _expand(stored)})
            return out
        except (ValueError, struct.error):
            pos += 1


def _expand(stored: bytes) -> bytes:
    toks, _ = tokenize(stored)
    out = bytearray()
    for kind, _p, length, dist, off in toks:
        if kind == "lit":
            out += stored[off + 1:off + 1 + length]
        else:
            for _ in range(length):
                out.append(out[-dist])
    return bytes(out)


# ---------------------------------------------------------------- encoder loading / workers

def load_encoder(spec: str):
    if spec in ("builtin:greedy", "builtin"):
        return greedy_encode
    module_name, _, func = spec.partition(":")
    func = func or "encode"
    for p in (str(ROOT / "tools"), str(ROOT)):
        if p not in sys.path:
            sys.path.insert(0, p)
    kit = os.environ.get("N64DK_ROOT")
    if not kit:
        sibling = ROOT.parent / "n64-decomp-kit"
        if sibling.is_dir():
            kit = str(sibling)
    if kit and os.path.isdir(kit) and kit not in sys.path:
        sys.path.append(kit)
    if module_name.endswith(".py") or "/" in module_name:
        spec_obj = importlib.util.spec_from_file_location("_lzta_encoder", module_name)
        module = importlib.util.module_from_spec(spec_obj)
        spec_obj.loader.exec_module(module)
    else:
        module = importlib.import_module(module_name)
    return getattr(module, func)


def default_encoder_spec() -> str:
    return "madden_lzta:encode" if (ROOT / "tools/madden_lzta.py").exists() else "builtin:greedy"


_ENCODER = None


def _init(spec):
    global _ENCODER
    _ENCODER = load_encoder(spec)


def _work(item):
    payload = item.get("payload")
    if payload is None:
        payload = Path(item["payload_path"]).read_bytes()
    try:
        ours = bytes(_ENCODER(payload))
    except Exception as exc:  # report encoder failure as a mismatch
        return {"name": item["name"], "exact": False, "error": repr(exc),
                "first_diff": 0, "classes": {"other": 1}, "first_class": "other"}
    r = compare(item["retail"], ours)
    r["name"] = item["name"]
    return r


def run(spec: str, streams, jobs: int):
    if jobs <= 1:
        _init(spec)
        return [_work(s) for s in streams]
    # big streams first for load balance; restore order afterwards
    order = sorted(range(len(streams)), key=lambda k: -len(streams[k]["retail"]))
    with Pool(jobs, initializer=_init, initargs=(spec,)) as pool:
        res = pool.map(_work, [streams[k] for k in order], chunksize=1)
    out = [None] * len(streams)
    for k, r in zip(order, res):
        out[k] = r
    return out


def summarize(spec, results) -> dict:
    totals: Counter = Counter()
    firsts: Counter = Counter()
    for r in results:
        totals.update(r.get("classes", {}))
        if not r["exact"]:
            firsts[r["first_class"]] += 1
    exact = sum(r["exact"] for r in results)
    return {"encoder": spec, "streams": len(results), "exact": exact,
            "mismatched": len(results) - exact,
            "all_exact": exact == len(results),
            "class_totals": {c: totals.get(c, 0) for c in CLASSES},
            "first_class_counts": {c: firsts.get(c, 0) for c in CLASSES},
            "results": results}


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--encoder", default=None,
                    help="module:function (default madden_lzta:encode or builtin:greedy)")
    ap.add_argument("--json", type=Path)
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 1)
    ap.add_argument("--rom", type=Path, default=DEFAULT_ROM)
    ap.add_argument("--records", type=Path, default=DEFAULT_RECORDS)
    ap.add_argument("--no-tail", action="store_true")
    ap.add_argument("--limit", type=int, help="only verify the first N streams")
    args = ap.parse_args(argv)
    spec = args.encoder or default_encoder_spec()
    streams = load_streams(args.rom, args.records, not args.no_tail)
    if args.limit:
        streams = streams[:args.limit]
    report = summarize(spec, run(spec, streams, args.jobs))
    if args.json:
        args.json.write_text(json.dumps(report, indent=1))
    print(f"encoder {spec}: {report['exact']}/{report['streams']} exact")
    print("first-mismatch classes:", {k: v for k, v in report["first_class_counts"].items() if v})
    print("all mismatch regions:  ", {k: v for k, v in report["class_totals"].items() if v})
    return 0 if report["all_exact"] else 1


if __name__ == "__main__":
    sys.exit(main())

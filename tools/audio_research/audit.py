#!/usr/bin/env python3
"""Lane AU2: independent audit of tools/madden_audio.py against src/code/func_80004D34.c.

Re-implements the BRR decode straight from the C (own nibble table copied from
src/data/resident/data.c D_80064A04, own filter macros C0..C3, voice-state
carry across the loop jump) and compares with madden_audio.to_pcm on every
archive-7 record. Also reports per-record range/clipping, filter usage,
large inter-sample jumps, loop-point frame alignment and loop-seam continuity.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import madden_audio as ma  # noqa: E402

NIBBLE = (0, 1, 2, 3, 4, 5, 6, 7, -8, -7, -6, -5, -4, -3, -2, -1)  # D_80064A04
MAX_GAIN = 15          # audio_channel_process clamps gain to 0..15
OUT_SHIFT = 5          # STORE_PAIR: (s16)(accum >> 5)
S16_SAFE = (32767 << OUT_SHIFT) // MAX_GAIN  # single-voice no-wrap bound at max gain


def ref_decode(data: bytes, extra_loops: int = 0) -> tuple[list[int], int | None]:
    """Decode raw record as the runtime would; returns (samples, loop_sample_index)."""
    loop_off = data[0] | data[1] << 8
    base = 4
    pos, prev, older, out = base, 0, 0, []
    loop_idx = None if not loop_off else (loop_off // 9) * 16
    loops = 0
    while True:
        hdr = data[pos]
        res = []
        for b in data[pos + 1:pos + 9]:
            res += (NIBBLE[b >> 4], NIBBLE[b & 15])
        shift, filt = hdr >> 4, (hdr >> 2) & 3
        for r in res:
            if filt == 0:
                s = r << shift
            elif filt == 1:
                s = (r << shift) + ((prev * 15 << 4) >> 8)
            elif filt == 2:
                s = (r << shift) + (((prev * 61 << 3) - (older * 15 << 4)) >> 8)
            else:
                s = (r << shift) + (((prev * 115 << 2) - (older * 13 << 4)) >> 8)
            older, prev = prev, s
            out.append(s)
        pos += 9
        if hdr & 3:
            if hdr & 2 and loops < extra_loops:
                loops += 1
                pos = base + loop_off
                continue
            break
    return out, loop_idx


def audit(records: Path) -> dict:
    rows, fails = [], []
    for p in sorted(records.glob("record_*.audio.bin")):
        data = p.read_bytes()
        idx = int(p.name.split("_")[1].split(".")[0])
        s = ma.decode(data)
        ours = ma.to_pcm(s)
        ref, loop_idx = ref_decode(data)
        lo = data[0] | data[1] << 8
        row = {
            "record": idx, "frames": len(s.frames) + 1, "loop_offset": lo,
            "match_reference": ours == ref,
            "roundtrip": ma.encode(s) == data,
            "min": min(ref), "max": max(ref),
            "peak_over_s16": sum(1 for v in ref if not -32768 <= v <= 32767),
            "peak_over_gain15_safe": sum(1 for v in ref if abs(v) > S16_SAFE),
            "filters": [sum(1 for f in s.frames if f.filter == k) for k in range(4)],
            "max_jump": max((abs(a - b) for a, b in zip(ref, ref[1:])), default=0),
        }
        peak = max(1, max(abs(row["min"]), abs(row["max"])))
        row["max_jump_rel"] = round(row["max_jump"] / peak, 3)
        if lo:
            row["loop_frame_aligned"] = lo % 9 == 0
            looped, _ = ref_decode(data, extra_loops=1)
            n = len(ref)
            seam = abs(looped[n] - looped[n - 1]) if len(looped) > n else 0
            row["loop_seam_jump"] = seam
            row["loop_target_frame"] = lo // 9
        if not (row["match_reference"] and row["roundtrip"]) or (lo and lo % 9):
            fails.append(idx)
        rows.append(row)
    return {"count": len(rows), "failures": fails, "records": rows}


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--records", type=Path, default=Path("build/us/extracted_records/archive_07"))
    ap.add_argument("--json", type=Path)
    a = ap.parse_args()
    r = audit(a.records)
    if a.json:
        a.json.write_text(json.dumps(r, indent=1))
    recs = r["records"]
    print("records", r["count"], "failures", r["failures"])
    print("overflow s16 (pre-gain)", [x["record"] for x in recs if x["peak_over_s16"]])
    print("over gain-15 safe bound", [(x["record"], x["peak_over_gain15_safe"]) for x in recs if x["peak_over_gain15_safe"]])
    print("filter totals", [sum(x["filters"][k] for x in recs) for k in range(4)])
    print("top rel jumps", sorted(((x["max_jump_rel"], x["record"]) for x in recs), reverse=True)[:8])
    print("loops", [(x["record"], x["loop_offset"], x["loop_seam_jump"], x["max"]) for x in recs if x["loop_offset"]])


if __name__ == "__main__":
    main()

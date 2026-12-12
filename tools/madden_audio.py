#!/usr/bin/env python3
"""Decode and encode Madden Football 64 archive-7 audio_stream records.

Layout (verified on all 237 retail records):
  0x00 u16le loop_offset  byte offset from data start (record+4) to loop point; 0 = one-shot.
                          audio_bank_records_load.c:37-43 reads buf[1]<<8|buf[0] and sets
                          metadata = buf + loop_offset + 4. Retail: 0 (233) or 9 (records 0,1,2,46).
  0x02 u16le size_low16   (len(record) - 4) & 0xFFFF  -- derived, never stored
  0x04 ...  frames        9-byte SNES-style BRR frames (src/code/func_80004D34.c)
  byte 0  shift<<4 | filter<<2 | loop<<1 | end ; bytes 1..8 = 16 signed 4-bit residuals
Derived invariants (encode regenerates, decode raises on deviation):
  frame 0 is all-zero (9 zero bytes); only the last frame carries flags:
  end=1 always, loop=1 iff loop_offset != 0.
Loop consumer: audio_channel_process.c copies the bank record's loop pointer into AudioSlot+0x14,
which func_80004D34 uses as BrrVoice.loop. On the loop flag the voice jumps there and the predictor
state (previous/older) carries across the jump without a reset, so a WAV loop export must loop from
sample 16*(loop_offset/9) with state carried. Every retail record's to_pcm output fits in s16.
Sample rate 22050 Hz is not stored in the record; it is fixed by code: func_8003C8E0 (0x8003C8E0, mode 1)
calls func_800049F0(0x5622) which stores ctx->rate (D_80064A00+0); the audio thread func_80008CBC passes
ctx->rate to osAiSetFrequency (func_80045928). Mix frame = (22050/50+15)&~15 = 448 samples.
See docs/asset_lanes/audio_provenance.md.
"""

from __future__ import annotations

import argparse
import json
from dataclasses import dataclass, field
from pathlib import Path

JSON_FORMAT = "madden64-audio-stream/v2"
HEADER_SIZE = 4
FRAME_SIZE = 9
SAMPLES_PER_FRAME = 16
SAMPLE_RATE = 22050  # = 0x5622 passed to func_800049F0 -> osAiSetFrequency (audio_provenance.md)
# Static runtime consumer of an archive-7 record.  Derived from program source, not from index ranges:
#   ram_bank_sample   - `resource` field of a D_80074680 bank table (data.c), loaded into RAM by
#                       audio_bank_records_load (src/code/audio_bank_records_load.c:32-36)
#   rom_stream        - constant index passed to the ROM streamer audio_channel_prepare/func_8003D2D4
#                       or audio_channel_update/func_8003D464 (see ROM_STREAM_REFS)
#   ram_bank_sample+rom_stream - both (record 199: bank 2 slot 57 and 0xC4+rand(6) in func_800E2A28)
#   no_static_ref     - no constant reference found; the phrase queue D_80085C08 (filled by
#                       func_800BC2E4, drained into func_8003D464 at func_800BC3A4.c:35) is the only known
#                       dynamic path, but no caller/list reaching these indices has been located
CONSUMERS = ("ram_bank_sample", "rom_stream", "ram_bank_sample+rom_stream", "no_static_ref")
REPO_ROOT = Path(__file__).resolve().parents[1]
BANK_TABLE_SOURCE = REPO_ROOT / "src/data/resident/data.c"
ROM_STREAM_REFS = {
    63: "src/overlays/overlay2/func_800908B8.c:249 func_8003D2D4(0x3F, 1)",
    65: "src/overlays/overlay4/func_800E6290.c:536 func_8003D2D4(0x41, 0)",
    64: "game_session_update.c:115 audio_channel_prepare(MovieCue.audio) ; MovieCue D_8006A520 stride 0x30, .audio@+0x14: cue0 D_8006A534=64, cue1 D_8006A54C s16[12:14]=64",
    66: "game_session_update.c:115 audio_channel_prepare(MovieCue.audio) ; cue2 D_8006A54C s16[36:38]=66, cue3 D_8006A5C4[0]=66",
    0x98: "src/overlays/overlay4/func_800DAF84.c:152 func_8003D464(0x98)",
    **{i: "src/overlays/overlay4/func_800E2A28.c:83-92 D_80071814 = 0xC4+rand(6)/0xCA+rand(2)/0xCC+rand(2)"
       for i in range(0xC4, 0xCE)},
}


def bank_table_resources(source: Path = BANK_TABLE_SOURCE) -> dict[int, list[str]]:
    """Parse D_80074680's bank tables from data.c -> {resource: ["bank B slot S", ...]}."""
    import re
    text = source.read_text()
    m = re.search(r"D_80074680\[\d+\]\s*=\s*\{([^}]*)\}", text)
    if not m:
        raise ValueError("D_80074680 bank-table list not found")
    refs: dict[int, list[str]] = {}
    for bank, name in enumerate(re.findall(r"&(\w+)", m.group(1))):
        body = re.search(r"struct MappingEntry " + name + r"\[\d+\]\s*=\s*\{(.*?)\n\};", text, re.S)
        if not body:
            raise ValueError(f"bank table {name} not found")
        for slot, res in re.findall(r"\{\s*(-?\d+),\s*(-?\d+),", body.group(1)):
            if int(slot) == -1:
                break
            refs.setdefault(int(res), []).append(f"bank {bank} slot {slot}")
    return refs


def classify_consumer(index: int, bank_refs: dict[int, list[str]] | None = None) -> str:
    """Consumer of archive-7 record `index` from static program references (see CONSUMERS)."""
    refs = bank_table_resources() if bank_refs is None else bank_refs
    if index in refs:
        return "ram_bank_sample+rom_stream" if index in ROM_STREAM_REFS else "ram_bank_sample"
    if index in ROM_STREAM_REFS:
        return "rom_stream"
    return "no_static_ref"


@dataclass(frozen=True)
class Frame:
    shift: int                  # 0..15
    filter: int                 # 0..3 predictor filter
    residuals: tuple[int, ...]  # 16 values in -8..7


@dataclass(frozen=True)
class AudioStream:
    loop_offset: int            # u16; 0 = no loop
    frames: tuple[Frame, ...]   # audio frames after the implicit all-zero frame 0
    consumer: str | None = field(default=None, compare=False)  # annotation only

    def validate(self) -> None:
        if not _is_int(self.loop_offset):
            raise ValueError("loop_offset must be an int")
        if self.consumer is not None and self.consumer not in CONSUMERS:
            raise ValueError(f"unknown consumer {self.consumer!r}")
        if not 0 <= self.loop_offset <= 0xFFFF:
            raise ValueError("loop_offset must fit u16")
        if self.loop_offset % FRAME_SIZE or self.loop_offset > len(self.frames) * FRAME_SIZE:
            raise ValueError("loop_offset must point at a frame inside the stream")
        for f in self.frames:
            if not (_is_int(f.shift) and _is_int(f.filter) and all(_is_int(r) for r in f.residuals)):
                raise ValueError("frame fields must be ints")
            if not (0 <= f.shift < 16 and 0 <= f.filter < 4):
                raise ValueError("frame shift/filter out of range")
            if len(f.residuals) != SAMPLES_PER_FRAME or any(not -8 <= r < 8 for r in f.residuals):
                raise ValueError("frame must hold 16 signed 4-bit residuals")


def _is_int(v) -> bool:
    return isinstance(v, int) and not isinstance(v, bool)


def _s4(v: int) -> int:
    return v - 16 if v & 8 else v


def _predict(filt: int, prev: int, older: int) -> int:
    if filt == 0:
        return 0
    if filt == 1:
        return (prev * 15 << 4) >> 8
    if filt == 2:
        return ((prev * 61 << 3) - (older * 15 << 4)) >> 8
    return ((prev * 115 << 2) - (older * 13 << 4)) >> 8


def to_pcm(stream: AudioStream) -> list[int]:
    """Pre-gain s32 samples as reconstructed by func_80004D34 (no clamping), incl. frame 0.

    Single pass (does not follow loops). Retail peak |s| is 29244, so casting to s16 is safe.
    """
    out, prev, older = [0] * SAMPLES_PER_FRAME, 0, 0
    for f in stream.frames:
        for r in f.residuals:
            s = (r << f.shift) + _predict(f.filter, prev, older)
            older, prev = prev, s
            out.append(s)
    return out


def decode(data: bytes) -> AudioStream:
    if len(data) < HEADER_SIZE + FRAME_SIZE:
        raise ValueError("audio record shorter than header + zero frame")
    payload = len(data) - HEADER_SIZE
    if int.from_bytes(data[2:4], "little") != payload & 0xFFFF:
        raise ValueError("audio size field does not match payload size")
    if payload % FRAME_SIZE:
        raise ValueError("audio payload is not a whole number of 9-byte frames")
    if any(data[HEADER_SIZE:HEADER_SIZE + FRAME_SIZE]):
        raise ValueError("audio frame 0 is not all-zero")
    loop_offset = int.from_bytes(data[0:2], "little")
    n = payload // FRAME_SIZE
    frames = []
    for i in range(1, n):
        off = HEADER_SIZE + i * FRAME_SIZE
        c = data[off]
        want = (1 | (2 if loop_offset else 0)) if i == n - 1 else 0
        if c & 3 != want:
            raise ValueError(f"frame {i} loop/end flags {c & 3} != derived {want}")
        res = []
        for b in data[off + 1:off + FRAME_SIZE]:
            res += (_s4(b >> 4), _s4(b & 15))
        frames.append(Frame(c >> 4, (c >> 2) & 3, tuple(res)))
    if n == 1:
        raise ValueError("audio record has no flagged final frame")
    stream = AudioStream(loop_offset, tuple(frames))
    stream.validate()
    return stream


def encode(stream: AudioStream) -> bytes:
    stream.validate()
    if not stream.frames:
        raise ValueError("audio stream needs at least one frame")
    payload = (len(stream.frames) + 1) * FRAME_SIZE
    out = bytearray(stream.loop_offset.to_bytes(2, "little"))
    out += (payload & 0xFFFF).to_bytes(2, "little") + bytes(FRAME_SIZE)
    last = len(stream.frames) - 1
    for i, f in enumerate(stream.frames):
        flags = (1 | (2 if stream.loop_offset else 0)) if i == last else 0
        out.append((f.shift << 4) | (f.filter << 2) | flags)
        r = f.residuals
        out += bytes(((r[i] & 15) << 4) | (r[i + 1] & 15) for i in range(0, 16, 2))
    return bytes(out)


def account(data: bytes) -> dict:
    """Byte accounting: size_low16 (2) + all-zero frame 0 are regenerated by encode().

    loop_offset and every coded frame byte are semantic (the 2 loop/end flag
    bits are derived but share a byte with shift/filter, so the byte stays
    semantic).  decode() rejects any mutation of a derived byte.
    """
    stream = decode(data)
    if encode(stream) != data:
        raise ValueError("audio record does not round-trip")
    derived = 2 + FRAME_SIZE
    return {"semantic": len(data) - derived, "derived": derived, "residue": 0}

def to_json(stream: AudioStream, consumer: str | None = None) -> dict:
    doc = {
        "format": JSON_FORMAT,
        "codec": "brr",
        "sample_rate": SAMPLE_RATE,
        "loop_offset": stream.loop_offset,
    }
    consumer = consumer or stream.consumer
    if consumer:
        doc["consumer"] = consumer
    doc["frame_count"] = len(stream.frames)
    doc["frame_fields"] = ["shift", "filter", "r0..r15"]
    doc["frames"] = [[f.shift, f.filter, *f.residuals] for f in stream.frames]
    return doc


_JSON_KEYS = {"format", "codec", "sample_rate", "loop_offset", "consumer", "frame_count", "frame_fields", "frames"}


def from_json(doc: dict) -> AudioStream:
    """Strict inverse of to_json: every key/value is checked, nothing is coerced."""
    if not isinstance(doc, dict) or doc.get("format") != JSON_FORMAT:
        raise ValueError("unsupported audio JSON format")
    extra = set(doc) - _JSON_KEYS
    if extra:
        raise ValueError(f"unexpected audio JSON keys {sorted(extra)}")
    if doc.get("codec") != "brr" or doc.get("sample_rate") != SAMPLE_RATE:
        raise ValueError("audio JSON codec/sample_rate must be brr/22050")
    if doc.get("frame_fields") != ["shift", "filter", "r0..r15"]:
        raise ValueError("audio JSON frame_fields mismatch")
    rows = doc["frames"]
    if not isinstance(rows, list):
        raise ValueError("frames must be a list")
    frames = []
    for row in rows:
        if not isinstance(row, list) or len(row) != 2 + SAMPLES_PER_FRAME:
            raise ValueError("frame row must be [shift, filter, 16 residuals]")
        frames.append(Frame(row[0], row[1], tuple(row[2:])))
    if doc.get("frame_count") != len(frames):
        raise ValueError("frame_count mismatch")
    stream = AudioStream(doc["loop_offset"], tuple(frames), doc.get("consumer"))
    stream.validate()
    return stream


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    d = sub.add_parser("decode"); d.add_argument("input", type=Path); d.add_argument("output", type=Path)
    e = sub.add_parser("encode"); e.add_argument("input", type=Path); e.add_argument("output", type=Path)
    a = p.parse_args()
    if a.cmd == "decode":
        a.output.write_text(json.dumps(to_json(decode(a.input.read_bytes())), separators=(",", ":")) + "\n")
    else:
        a.output.write_bytes(encode(from_json(json.loads(a.input.read_text()))))


if __name__ == "__main__":
    main()

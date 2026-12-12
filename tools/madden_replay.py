#!/usr/bin/env python3
"""Archive-9 graphics_auxiliary codec (lanes RP1/RP16): recorded-play replays + delegates.

Archive 9 holds 23 records: palettes (a9/32), FLC animations (a9/11-26) and six
recorded-play replays (a9/44-49).  Palette/FLC records are delegated to
``madden_gfxaux_a`` (already semantic).  Replays are decoded here with every
packed word split into the bitfields of the runtime consumer (overlay1
func_800B5028/800B545C/800B56DC, recorder func_800B3548; RP7).  Names ending in
``_unverified`` are guesses; see docs/asset_lanes/RP16.md for evidence levels.

API: ``decode(bytes) -> dict``, ``encode(dict) -> bytes`` (registry dict_model).
"""
from __future__ import annotations

import argparse
import copy
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import madden_gfxaux_a as gfx  # noqa: E402

JSON_FORMAT = "madden64-replay/v2"
OBJECTS = 26          # 11 offense-group + 11 defense-group players + 4 officials (RP3/RP7)
PLAYERS = 22
# KeyRecord (func_800BB490.c): s32 pos[4]; u16 rot[4]; u16 @0x18; u16 @0x1A
# Lane 25: the camera-key interpolator func_800B71FC (src func_800BB920.c) lerps pos[0..2]
# (func_800B7420) and angles rot[0..2] (func_800B73A4) between keys and applies them to the
# view object D_8008A5F4 via func_8000CA20 (pos x/y/z) and func_8000C9AC (obj+0x10/12/14 rot).
EVENT = ">iiiIHHHHHH"
EVENT_NAMES = ("cam_x", "cam_y", "cam_z", "pad0",
               "cam_rot_x", "cam_rot_y", "cam_yaw", "pad1",
               "frame_count", "start_frame")
HEADER_FMT = ">IIHHHHii"
HEADER = ("frame_count", "event_count", "team_half_swap", "mirrored",
          "play_start_frame", "play_end_frame", "line_of_scrimmage", "first_down_line")
FILL = 0xAA
# Header bit/byte audit (RP18, tools/replay_research/rp18.py):
#  * mirrored (0x0A, u16): sole runtime producer is recorder init func_800B66A8 @800B670C
#    storing func_8000C8EC(team) == (obj+0x206 & 0x100) (src/code/object_flags.c:27); the
#    readers (800B7898, 800B79FC, 800BAE74; func_800B6AB8.c:137) only test != 0.  So the
#    field is a 1-bit flag held in bit 8; the other 15 bits are producer-guaranteed zero.
#  * 0x49 / 0x4A-0x4B: offline-saver constants (no ROM producer or reader, R8r4), identical
#    in all six records (0x0A, 0x0000) -> derived authoring constants, not stored.
#  * first_down_line (0x14, s16.16, 16 units/yard): recorder init func_800B66A8 @800B6768
#    stores D_8008793C (negated with line_of_scrimmage when mirrored).  D_8008793C is the
#    first-down line: set to LOS + 0xA00000 (10 yd) clamped to 0x3200000 (goal line, 800)
#    on a new set of downs (func_800A27F0.c:246, menu_scroll_initialize.c:26), and reset to
#    0x3200000 when the down D_80089320 == 0 (func_800A27F0.c:277).  Playback
#    func_800BAD34 (800BAD58/800BAD70/800BAE80) places the two chain markers at it and the
#    chain-start marker at it -/+ 10 yd.  Retail: 45/48 are 1st-and-10 (|FD-LOS| = 160),
#    47/49 later downs (143, 80).  a9/44 is the kickoff (no down yet), so its value
#    (LOS -320, FD -126) is the stale previous-possession line, not a contradiction.
#  * 0x48 play_kind_authoring (9 kickoff / 17 scrimmage) is NOT the a4 #46 play-script
#    kind (hdr[0] & 0x1F, func_800960B0.c:97): that is a formation id spread over 0..18
#    (17 occurs in only 6 of 185 scripts) and five different scrimmage plays would not all
#    share id 17; no ROM reader of 0x48 exists (R8r4), so the authoring name stands.
MIRROR_BIT = 0x100
SAVER_BYTE_49 = 0x0A
SAVER_RESERVED_4A = 0x0000


# --- bitfield helpers -------------------------------------------------------
def _s(v: int, bits: int) -> int:
    return v - (1 << bits) if v >> (bits - 1) & 1 else v


def _u(v: int, bits: int, name: str, signed: bool = False) -> int:
    lo, hi = (-(1 << (bits - 1)), (1 << (bits - 1)) - 1) if signed else (0, (1 << bits) - 1)
    if not lo <= v <= hi:
        raise ValueError(f"{name}={v} does not fit {'s' if signed else 'u'}{bits}")
    return v & ((1 << bits) - 1)


# (name, high bit, width, signed) -- widths are the bitfield structs of the matching
# overlay1 units func_800B9B80.c / func_800B9E00.c / func_800B974C.c / func_800B7C6C.c.
KEY_W0 = (("x", 31, 12, True), ("y", 19, 12, True), ("z", 7, 8, True))
# anim_bank: 2nd arg of func_800B4988 / masked_lookup_value (overlay1), forwarded as
# func_80034198(node, (bank << 8) & 0xFF00): bank 0/1/2 pick the built-in skeleton/anim
# tables D_80088630/D_80069AB8/D_80069A88, >=3 goes through the func_800349FC registry;
# pose_index is kept only if that lookup succeeds.  Only the low byte of the key's u16
# survives the mask, so bits 15-8 are never read; they are 0 in all 6 retail replays and
# are therefore a derived zero (rejected on decode if set), not residue.
KEY_W1 = (("pose_index", 31, 12, False), ("unused_nibble", 19, 4, False),
          ("anim_bank", 7, 8, False))
KEY_W1_UNREAD_MASK = 0x0000FF00
DELTA = (("dx", 31, 5, True), ("dy", 26, 5, True), ("dz", 21, 5, True),
         ("pose_index", 16, 10, False), ("anim_bank", 6, 7, False))
# Lane 25: icon_player_i -> D_80085E50[i] (func_800B5028); 0..21 = team*11+number (func_800BCB74),
# 31 = -1 = none; func_800BCFBC attaches icon D_80086C40[i]/D_80085D48[i] to that player.
# carrier_icon_slot -> D_80088076: icon slot (0-8) whose sprite D_8008B1F8[D_80089308[k]] is put
# on D_80086C60 (func_800B5028, func_800BCB74; 8 = default).  record_tick_delta is written by the
# recorder func_800B3548 as D_8008A5B4 (frame tick delta) + D_8007A244 and never read by playback.
_IND = tuple((f"icon_player_{i}", 31 - 5 * i, 5, False) for i in range(4))
FS_W0 = _IND + (("ball_y", 11, 12, True),)
FS_W1 = tuple((f"icon_player_{i}", 31 - 5 * (i - 4), 5, False) for i in range(4, 9)) + \
    (("sound_id", 6, 7, False),)
FS_W2 = (("ball_x", 31, 11, True), ("ball_z", 20, 10, False), ("record_tick_delta", 10, 4, False),
         ("carrier_icon_slot", 6, 4, False), ("sound_volume", 2, 3, False))
FS_W3 = (("rot_x_div4", 31, 10, False), ("rot_y_div4", 21, 10, False), ("rot_z_div4", 11, 10, False),
         ("visible", 1, 1, False), ("unused_bit", 0, 1, False))
FS = (FS_W0, FS_W1, FS_W2, FS_W3)
CARRIER = (("carrier_team", 7, 2, False), ("carrier_index", 5, 4, False),
           ("carrier_low_bits_stale", 1, 2, False))


def _unpack(word: int, spec) -> dict:
    return {n: (_s if sg else (lambda v, b: v))((word >> (hi - w + 1)) & ((1 << w) - 1), w)
            for n, hi, w, sg in spec}


def _pack(d: dict, spec) -> int:
    word = 0
    for n, hi, w, sg in spec:
        word |= _u(d[n], w, n, sg) << (hi - w + 1)
    return word


def _fs_unpack(words) -> dict:
    out = {}
    for w, spec in zip(words, FS):
        out.update(_unpack(w, spec))
    out["icon_player_slots"] = [out.pop(f"icon_player_{i}") for i in range(9)]
    return out


def _fs_pack(d: dict):
    flat = dict(d)
    if len(d["icon_player_slots"]) != 9:
        raise ValueError("icon_player_slots needs 9 entries")
    if d["visible"] != int(d["carrier_team"] == 3):
        raise ValueError("visible is derived from carrier_team (visible == carrier_team==3)")
    flat.update({f"icon_player_{i}": v for i, v in enumerate(d["icon_player_slots"])})
    return [_pack(flat, spec) for spec in FS]


def _pad(b: bytes):
    return None if b == bytes([FILL]) * len(b) else list(b)


def _unpad(p, n: int) -> bytes:
    if p is None:
        return bytes([FILL]) * n
    if len(p) != n:
        raise ValueError("padding length mismatch")
    return bytes(p)


# --- debug fill fold (round6 lane 24, from lane 2/3 research) ---------------
# a9/45-49 were captured from a buffer pre-filled with 0xAA (no ROM producer: lane02/03,
# R9r4).  Every never-written span and never-stored sub-byte bit then holds the bits of
# that one byte, so the JSON carries a single residue field ``debug_fill`` (8 bits) and
# the extents/sub-fields are derived.  a9/44 (stale RAM) keeps explicit residue fields.
FILL_SUBFIELDS = ("unused_nibble", "unused_bit", "carrier_low_bits_stale", "pad0", "pad1")


def fill_fields(f: int) -> dict:
    """Field values implied by memset(f) followed by bitfield stores."""
    w = int.from_bytes(bytes([f]) * 4, "big")
    return {"unused_nibble": (w >> 16) & 0xF, "unused_bit": w & 1,
            "carrier_low_bits_stale": f & 3, "pad0": w, "pad1": (w >> 16) & 0xFFFF}


def fold_fill(d: dict) -> dict:
    if d.get("subtype") != "recorded_play" or "debug_fill" in d:
        return d
    if any("stale_padding" in b or "facing_stale_padding" in b
           for b in d["keyframes"] + d["delta_frames"]):
        return d
    v = fill_fields(FILL)
    if not (all(e["unused_nibble"] == v["unused_nibble"] for b in d["keyframes"] for e in b["objects"])
            and all(s["unused_bit"] == v["unused_bit"]
                    and s["carrier_low_bits_stale"] == v["carrier_low_bits_stale"]
                    for s in d["frame_state"])
            and all(e["pad0"] == v["pad0"] and e["pad1"] == v["pad1"] for e in d["events"])):
        return d
    d = copy.deepcopy(d)
    for b in d["keyframes"]:
        for e in b["objects"]:
            del e["unused_nibble"]
    for s in d["frame_state"]:
        del s["unused_bit"], s["carrier_low_bits_stale"]
    for e in d["events"]:
        del e["pad0"], e["pad1"]
    d["debug_fill"] = FILL
    return d


def unfold_fill(d: dict) -> dict:
    """Inverse of fold_fill; rejects explicit residue alongside debug_fill."""
    if "debug_fill" not in d:
        return d
    d = copy.deepcopy(d)
    f = d.pop("debug_fill")
    if f != FILL:
        raise ValueError("debug_fill must be 0xAA (spans are emitted as the fill byte)")
    v = fill_fields(f)
    for b in d["keyframes"] + d["delta_frames"]:
        if "stale_padding" in b or "facing_stale_padding" in b:
            raise ValueError("explicit padding conflicts with debug_fill")
    groups = ([e for b in d["keyframes"] for e in b["objects"]], ("unused_nibble",)), \
        (d["frame_state"], ("unused_bit", "carrier_low_bits_stale")), (d["events"], ("pad0", "pad1"))
    for items, keys in groups:
        for it in items:
            for k in keys:
                if k in it:
                    raise ValueError(f"{k} is derived from debug_fill")
                it[k] = v[k]
    return d


def is_fill_folded(data: bytes) -> bool:
    """True when every residue position of a replay equals the 0xAA fill bits."""
    if not is_replay(data):
        return False
    return "debug_fill" in fold_fill(decode_replay(data) | {"subtype": "recorded_play"})


# --- replay -----------------------------------------------------------------
def is_replay(data: bytes) -> bool:
    try:
        return gfx.classify(data) == "keyed_stream"
    except Exception:
        return False


def frame_of_block(i: int, keys: int) -> int:
    """Timeline frame of object block i (func_800B974C.c dispatch, RP3)."""
    if i < keys:
        return 8 * i
    j = i - keys
    return 8 * (j // 7) + j % 7 + 1


def decode_replay(data: bytes) -> dict:
    h = struct.unpack_from(HEADER_FMT, data)
    frames, events = h[0], h[1]
    full = frames >> 3
    if len(data) != 0x4C + frames * (16 + 30 + 1) + full * 240 + (frames - full) * 120 + events * 28:
        raise ValueError("replay size does not fit frame/event counts")
    hdr = dict(zip(HEADER, h))
    if hdr["mirrored"] & ~MIRROR_BIT:
        raise ValueError("mirrored holds only bit 8 (func_8000C8EC mask 0x100)")
    hdr["mirrored"] = int(hdr["mirrored"] == MIRROR_BIT)
    if data[0x49] != SAVER_BYTE_49 or struct.unpack_from(">H", data, 0x4A)[0] != SAVER_RESERVED_4A:
        raise ValueError("header 0x49-0x4B differ from the saver constants 0A 0000")
    out = {"header": {k: v for k, v in hdr.items() if k not in ("frame_count", "event_count")},
           "slot_ids": list(struct.unpack_from(">22H", data, 0x18)),
           "sound_ids": list(data[0x44:0x48]),
           "play_kind_authoring": data[0x48]}
    o = 0x4C
    states = []
    for _ in range(frames):
        states.append(_fs_unpack(struct.unpack_from(">4I", data, o)))
        o += 16
    blocks = []
    for i in range(frames):
        if i < full:
            ents = []
            for k in range(OBJECTS):
                w0, w1 = struct.unpack_from(">II", data, o + 8 * k)
                if w1 & KEY_W1_UNREAD_MASK:
                    raise ValueError("keyframe anim_bank high byte (never read) is nonzero")
                ents.append({**_unpack(w0, KEY_W0), **_unpack(w1, KEY_W1)})
            o += 8 * OBJECTS
            pad = _pad(data[o:o + 32]); o += 32
        else:
            ents = [_unpack(w, DELTA) for w in struct.unpack_from(">26I", data, o)]
            o += 4 * OBJECTS
            pad = _pad(data[o:o + 16]); o += 16
        b = {"frame": frame_of_block(i, full), "objects": ents}
        if pad is not None:
            b["stale_padding"] = pad
        blocks.append(b)
    for b in blocks:                      # facing rows: same order as object blocks
        for e, v in zip(b["objects"], data[o:o + OBJECTS]):
            e["facing_div16"] = v
        p = _pad(data[o + OBJECTS:o + OBJECTS + 4])
        if p is not None:
            b["facing_stale_padding"] = p
        o += OBJECTS + 4
    for s in states:
        s.update(_unpack(data[o], CARRIER)); o += 1
    out["frame_state"] = states
    out["keyframes"] = blocks[:full]
    out["delta_frames"] = blocks[full:]
    out["events"] = [dict(zip(EVENT_NAMES, struct.unpack_from(EVENT, data, o + 28 * i)))
                     for i in range(events)]
    return out


def _check_events(ev, hdr) -> None:
    """Event timeline is a contiguous chain from play_start_frame to play_end_frame (V1 #7)."""
    if not ev:
        raise ValueError("replay needs at least one event")
    if ev[0]["start_frame"] != hdr["play_start_frame"]:
        raise ValueError("first event start_frame must equal play_start_frame")
    for a, b in zip(ev, ev[1:]):
        if a["start_frame"] + a["frame_count"] != b["start_frame"]:
            raise ValueError("event start_frame/frame_count chain broken")
    if ev[-1]["frame_count"] != 0 or ev[-1]["start_frame"] != hdr["play_end_frame"]:
        raise ValueError("last event must be frame_count 0 at play_end_frame")


def encode_replay(d: dict) -> bytes:
    d = unfold_fill(d)
    frames = len(d["frame_state"])
    full = len(d["keyframes"])
    if full != frames >> 3 or full + len(d["delta_frames"]) != frames:
        raise ValueError("need frame_count/8 keyframes plus the remaining delta frames")
    if len(d["sound_ids"]) != 4 or len(d["slot_ids"]) != 22:
        raise ValueError("header needs 4 sound_ids and 22 slot_ids")
    _check_events(d["events"], d["header"])
    h = dict(d["header"], frame_count=frames, event_count=len(d["events"]))
    if h["mirrored"] not in (0, 1):
        raise ValueError("mirrored is a 0/1 flag (stored as bit 8)")
    h["mirrored"] *= MIRROR_BIT
    out = bytearray(struct.pack(HEADER_FMT, *[h[n] for n in HEADER]))
    out += struct.pack(">22H", *d["slot_ids"]) + bytes(d["sound_ids"])
    out += struct.pack(">BBH", d["play_kind_authoring"], SAVER_BYTE_49, SAVER_RESERVED_4A)
    for s in d["frame_state"]:
        out += struct.pack(">4I", *_fs_pack(s))
    blocks = d["keyframes"] + d["delta_frames"]
    for i, b in enumerate(blocks):
        if b.get("frame", frame_of_block(i, full)) != frame_of_block(i, full):
            raise ValueError(f"block {i} frame label is derived ({frame_of_block(i, full)})")
        if len(b["objects"]) != OBJECTS:
            raise ValueError("object frame must hold 26 objects")
        if i < full:
            for e in b["objects"]:
                out += struct.pack(">II", _pack(e, KEY_W0), _pack(e, KEY_W1))
            out += _unpad(b.get("stale_padding"), 32)
        else:
            out += struct.pack(">26I", *[_pack(e, DELTA) for e in b["objects"]])
            out += _unpad(b.get("stale_padding"), 16)
    for b in blocks:
        out += bytes(e["facing_div16"] for e in b["objects"])
        out += _unpad(b.get("facing_stale_padding"), 4)
    out += bytes(_pack(s, CARRIER) for s in d["frame_state"])
    for e in d["events"]:
        out += struct.pack(EVENT, *[e[n] for n in EVENT_NAMES])
    return bytes(out)


# --- family API -------------------------------------------------------------
def decode(data: bytes) -> dict:
    if is_replay(data):
        out = {"format": JSON_FORMAT, "subtype": "recorded_play", **decode_replay(data)}
        out = fold_fill(out)
    else:
        out = {"format": JSON_FORMAT, "delegate": gfx.decode(data)}
    if encode(json.loads(json.dumps(out))) != data:
        raise AssertionError("replay round trip failed")
    return out


def encode(d: dict) -> bytes:
    if "delegate" in d:
        return gfx.encode(d["delegate"])
    if d.get("subtype") != "recorded_play":
        raise ValueError("unknown archive-9 subtype")
    return encode_replay(d)


def iter_family(root: Path):
    m = json.loads((root / "manifest.json").read_text())
    for e in (m["entries"] if isinstance(m, dict) else m):
        if e.get("kind") == "graphics_auxiliary" and e["archive"] == 9:
            yield e, (root / e["path"]).read_bytes()


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--root", default="build/us/extracted_records")
    args = ap.parse_args(argv)
    ok = total = 0
    kinds: dict = {}
    for _, data in iter_family(Path(args.root)):
        d = json.loads(json.dumps(decode(data)))
        total += 1
        ok += encode(d) == data
        k = d.get("subtype") or d["delegate"]["subtype"]
        kinds[k] = kinds.get(k, 0) + 1
    print(json.dumps({"byte_exact": ok, "total": total, "subtypes": kinds}))
    return 0 if ok == total else 1


def _unread_ranges(data: bytes):
    """Byte ranges copied by the loader (func_800BB490) but never read and never written
    by the recorder (round4 S9a/S9c, verified by R9): keyframe block +0xD0..0xF0,
    delta block +0x68..0x78, facing row +26..30, event pos[3]/rot[3]."""
    frames, events = struct.unpack_from(">II", data)
    full = frames >> 3
    o = 0x4C + 16 * frames
    out = []
    for i in range(frames):
        if i < full:
            out.append((o + 0xD0, 0x20))
            o += 0xF0
        else:
            out.append((o + 0x68, 0x10))
            o += 0x78
    for _ in range(frames):
        out.append((o + 26, 4))
        o += 30
    o += frames
    for _ in range(events):
        out += [(o + 12, 4), (o + 22, 2)]
        o += 28
    if o != len(data):
        raise ValueError("replay layout mismatch")
    return out


def runtime_residue_breakdown(data: bytes) -> dict:
    """Exact, bit-granular residue accounting for a replay (round4 S9a/S9c/R8/R9/R17).

    Residue = bits rebuilt verbatim that the game neither produces nor reads, counted
    for stale RAM (a9/44).  0xAA-filled records (a9/45-49) count only the 8-bit
    debug_fill; the extents below are then derived (fill_derived_bits):
      * never-written byte spans (_unread_ranges): keyframe +0xD0..0xF0, delta
        +0x68..0x78, facing row +26..30, event pad0 (+12, 4) and pad1 (+22, 2);
      * sub-byte fields: keyframe word1 bits 19-16 (u4 x 26 objects), frame_state
        word3 bit 0 (u1), carrier byte bits 1-0 (u2).
    Header 0x48-0x4B is NOT residue: saver-authored values (09/11, 0A, 0000), never
    0xAA (S9a, R8r4); 0x48 is the per-play play_kind_authoring field, 0x49-0x4B are
    derived saver constants (RP18).  Every other header bit (0x00-0x47) has a ROM reader
    (loader func_800BB490 + rp18 scan); mirrored bits 15-9/7-0 are producer-zero."""
    if not is_replay(data):
        return {"span_bytes": 0, "subbyte_bits": 0, "total_bits": 0}
    frames = struct.unpack_from(">I", data)[0]
    spans = sum(n for _, n in _unread_ranges(data))
    if is_fill_folded(data):
        # one named byte (debug_fill); extents and sub-byte bits are derived from it
        return {"span_bytes": 0, "subbyte_bits": 0, "debug_fill_bits": 8, "total_bits": 8,
                "fill_derived_bits": spans * 8 + (frames >> 3) * OBJECTS * 4 + frames * 3}
    sub = {"key_unused_nibble": (frames >> 3) * OBJECTS * 4,
           "frame_state_unused_bit": frames,
           "carrier_low_bits_stale": frames * 2}
    bits = sum(sub.values())
    return {"span_bytes": spans, "subbyte_bits": bits, **sub,
            "total_bits": spans * 8 + bits}


def runtime_residue_bits(data: bytes) -> int:
    return runtime_residue_breakdown(data)["total_bits"]


def runtime_residue_bytes(data: bytes) -> int:
    """Residue in bytes: exact total bits rounded up once (no per-field rounding)."""
    return (runtime_residue_bits(data) + 7) // 8


def bit_accounting(data: bytes) -> dict:
    """Exact semantic / derived / residue bit split of a replay (round6 lane 1).

    derived (encoder-rebuilt, not stored in JSON): frame_count+event_count (64, list
    lengths), mirrored bits 15-9/7-0 (15, producer zero), saver constants 0x49-0x4B (24),
    keyframe word1 bits 15-8 (8 per keyframe object, masked by func_80034198 caller),
    frame_state word3 bit 1 'visible' (1 per frame, == carrier_team==3);
    a9/45-49: every 0xAA span/sub-byte bit is derived from debug_fill (debug_fill_extent).
    residue: runtime_residue_breakdown (8 bits debug_fill for 45-49; recorder func_800B3548 never assigns SaveEntry.pad
    nor SaveFlags.unk; spans never written; a9/45-49 hold 0xAA there, a9/44 stale RAM).
    semantic: every remaining bit."""
    if not is_replay(data):
        return {}
    frames = struct.unpack_from(">I", data)[0]
    full = frames >> 3
    derived = {"counts": 64, "mirrored_zero_bits": 15, "saver_constants_49_4B": 24,
               "key_w1_unread_byte": 8 * OBJECTS * full, "visible_bit": frames}
    rb = runtime_residue_breakdown(data)
    if "fill_derived_bits" in rb:
        derived["debug_fill_extent"] = rb["fill_derived_bits"]
    res = rb["total_bits"]
    der = sum(derived.values())
    total = len(data) * 8
    return {"total_bits": total, "semantic_bits": total - der - res,
            "derived_bits": der, "derived": derived, "residue_bits": res}


def derived_positions(data: bytes) -> list[int]:
    """Whole bytes that encode_replay regenerates and decode rejects when altered:
    frame_count/event_count (0x00-0x07) and the saver constants 0x49-0x4B.  (The other
    derived bits in bit_accounting are sub-byte or fill extents; see account().)"""
    if not is_replay(data):
        return []
    decode_replay(data)
    return list(range(8)) + [0x49, 0x4A, 0x4B]


def account(data: bytes) -> dict:
    """Byte accounting from bit_accounting (lane 29).

    Rounding (bits -> bytes): residue = ceil(residue_bits / 8), identical to the
    registered runtime_residue_bytes; derived = floor(derived_bits / 8) (never credits a
    partial byte as derived); semantic = len - derived - residue, so the sum is exact and
    every rounding remainder lands in semantic.  Non-replay archive-9 records delegate
    to madden_gfxaux_a (account() if present, else its registered residue 0)."""
    if encode(decode(data)) != data:
        raise ValueError("archive-9 record does not round-trip")
    residue = runtime_residue_bytes(data)
    if not is_replay(data):
        hook = getattr(gfx, "account", None)
        if callable(hook):
            return hook(data)
        return {"semantic": len(data) - residue, "derived": 0, "residue": residue}
    bits = bit_accounting(data)
    if (bits["residue_bits"] + 7) // 8 != residue:
        raise AssertionError("bit_accounting residue disagrees with the registered hook")
    derived = min(bits["derived_bits"] // 8, len(data) - residue)
    return {"semantic": len(data) - derived - residue, "derived": derived, "residue": residue}


if __name__ == "__main__":
    sys.exit(main())

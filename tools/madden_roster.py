#!/usr/bin/env python3
"""Decode and encode Madden Football 64 roster databases (archive 13).

Two records share this module:

* record 0 -- team table: 125 fixed 0xD9-byte team records
  (``\\0ATLANTA...``); each ends in a 55-slot u16 player index table.
* record 1 -- player table: 6093 fixed 0x28-byte player records
  (``C. CHANDLER``) indexed by the team slot tables.

Player layout matches the runtime ``RosterPlayer`` used by
src/overlays/overlay5/func_800D20A0.c (position at +0x0E, attribute bytes
at +0x0F..+0x27, attribute 0 = weight-0x91, 0x12 = "HND" L/R column).
Field names are evidence-backed; see docs/asset_lanes/R3.md for file:line
citations and docs/asset_lanes/RG1.md for the adversarial audit (v3).
Naming rule: a semantic name only where a runtime consumer fixes the meaning;
``*_unverified`` = meaning inferred from retail data alone (no consumer);
``*_bias_XX``/``*_hidden`` = consumer known but purpose unclear.  Every byte is a named field; no raw payloads.
"""

from __future__ import annotations

import argparse
import json
import dataclasses
from dataclasses import asdict, dataclass, fields
from pathlib import Path


JSON_FORMAT = "madden64-roster/v6"
TEAM_SIZE = 0xD9
PLAYER_SIZE = 0x28
SLOT_COUNT = 55
EMPTY_SLOT = 0xFFFF
WEIGHT_BIAS = 0x91

# Position codes = resident name table D_8006D560 (src/data/resident/data.c:2672-2700).
# Codes 23/24 (KR/PR) are never stored; they are the flag bits below.
POSITIONS = (
    "QB", "HB", "FB", "WR", "TE", "LT", "LG", "C", "RG", "RT",
    "LE", "RE", "DT", "LOLB", "LILB", "RILB", "ROLB", "LCB", "RCB", "FS",
    "SS", "K", "P",
)
# +0x0E bit 7 = eligible kick returner (position 23 "KR"), bit 6 = punt
# returner (24 "PR"): src/code/gameplay_roster_update.c:58,67 and
# src/overlays/overlay5/func_800D4E68.c:81,122.
KR_BIT = 0x80
PR_BIT = 0x40
# Attribute index -> label, D_800E6BDC (src/data/overlay_5/tail_data.c:667) and
# src/data/resident/data.c:2702-2720.  Index 0 (WGT) and 1 (HGT) are decoded
# separately; 2..0x10 are the 0..255 ratings shown as value*100/253.
RATING_NAMES = (
    "agi", "spd", "awr", "cth", "car", "thp", "tha", "kpw", "kac",
    "btk", "tak", "imp", "pbk", "rbk", "inj",
)
RATING_OFFSET = 0x11

# (name, offset, width) fixed, NUL-padded strings in a team record.
TEAM_STRINGS = (
    ("name", 0x01, 21),
    ("city", 0x16, 21),
    ("state", 0x2B, 21),
    ("stadium_city", 0x40, 21),
    ("abbreviation", 0x55, 5),
)
# u8 fields between the strings and the slot table (0x5A..0x6A).
TEAM_BYTES = (
    ("reserved_5a", 0x5A), ("reserved_5b", 0x5B),
    ("flag_5c_dome_unverified", 0x5C), ("flag_5d_turf_unverified", 0x5D),
    ("ai_tendency_5e", 0x5E), ("ai_tendency_5f", 0x5F),
    ("conference", 0x60), ("division", 0x61), ("stadium_id", 0x62),
    ("temperature", 0x63), ("wind_chance", 0x64), ("rain_chance", 0x65),
    ("snow_chance", 0x66),
    ("cpu_defense_67", 0x67), ("cpu_offense_68", 0x68), ("team_rating_69_unverified", 0x69),
    ("choice_bias_6a", 0x6A),
)
SLOT_OFFSET = 0x6B

# Field accounting (lane 15 audit).  "fixed" = constant in all retail records and
# never read: structural, but still stored so arbitrary edits round-trip exactly.
# "inferred" = authored varying data with no runtime reader found; named from
# retail-data correlations (round 6 lane 7, confidence in the field comments).
# These are SOURCE fields, not residue.
FIXED_TEAM_BYTES = {"reserved_5a": 0, "reserved_5b": 0}
INFERRED_TEAM_BYTES = ("flag_5c_dome_unverified", "flag_5d_turf_unverified", "team_rating_69_unverified")
INFERRED_PLAYER_FIELDS = ("years_pro_unverified", "name_call_id_unverified")
NAME_SIZE = 0x0D


def _cstr(raw: bytes, what: str) -> str:
    text, _, tail = raw.partition(b"\0")
    if any(tail):
        raise ValueError(f"{what}: non-zero bytes after terminator")
    return text.decode("ascii")


def _pack_str(text: str, width: int, what: str) -> bytes:
    raw = text.encode("ascii")
    if len(raw) > width:
        raise ValueError(f"{what}: {text!r} longer than {width}")
    return raw.ljust(width, b"\0")


@dataclass
class Team:
    index: int
    name: str
    city: str
    state: str
    stadium_city: str
    abbreviation: str
    reserved_5a: int  # fixed 0 (125/125); inside the 0x6B header copied verbatim by audio_frame_header_copy.c; no reader
    reserved_5b: int  # fixed 0 (125/125); same as 5a
    flag_5c_dome_unverified: int  # 1 = 1997 dome teams; data correlation only, no reader
    flag_5d_turf_unverified: int  # 1 = turf teams; data only (TURF UI uses stadium table)
    ai_tendency_5e: int    # 0..29 weight, overlay4/func_800E0178.c:82
    ai_tendency_5f: int    # 0..29 weight, overlay4/func_800E0178.c:84
    conference: int        # 0 "CONF. B", 1 "CONF. A" (D_800BFAE8)
    division: int          # 0 EAST, 1 CENTRAL, 2 WEST (D_800BFAF0)
    stadium_id: int        # -> D_80087A92, overlay2/func_8009E254.c:63
    temperature: int       # deg F = 68 + value/20, overlay1/func_80094340.c:227
    wind_chance: int       # /255 -> WINDY, func_8009E254.c:59
    rain_chance: int       # /255 -> RAINY, func_8009E254.c:53
    snow_chance: int       # /255 -> SNOWY, func_8009E254.c:56
    cpu_defense_67: int  # 0..253; blended with func_8003B3A0 (defense rating, LE..SS) in ov5 func_800C7FF8.c:89; ov1 func_80092E60.c:150,156,193 CPU re-pick chance/repoll timer
    cpu_offense_68: int  # 0..253; blended with func_8003B02C (offense rating, QB..RT) in ov5 func_800C7FF8.c:91; ov1 func_8009215C.c:161 timer rand((255-v)>>3)+30
    team_rating_69_unverified: int  # 0x71..0xE5; no reader (D_80080C90+0x69 copied 1:1). MEDIUM-LOW: tracks team quality -- r=+0.46 vs cpu_offense_68, +0.40 vs mean(67,68), +0.39..0.47 vs roster-mean AWR/TAK/IMP/INJ; uncorrelated with weather/temperature/choice_bias
    choice_bias_6a: int   # func_800C7A0C.c:62 rand(256)<v-45 -> state 2 else 1; not proven coin toss
    slots: list  # 55 player indices or None for 0xFFFF


@dataclass
class Player:
    name: str
    jersey: int
    position: str
    kick_returner: bool  # +0x0E bit 7 (KR depth eligibility)
    punt_returner: bool  # +0x0E bit 6 (PR depth eligibility)
    weight_lbs: int      # attribute 0 (WGT) + 0x91
    height_in: int       # attribute 1 (HGT)
    ratings: dict        # attributes 2..0x10, +0x11..+0x1F, RATING_NAMES
    qb_throw_right: int  # attr 0x11, nonzero = right-arm throw anim (lane08: audio_sequence_channel_configure.c:83 -> obj+0x1B; func_800C473C.c:126-131 anim 0x18/0x19; menu_player_process.c:26-31); (+0x20): ov2 func_800B5790.c:33,40 renders it as v*100/253 but is absent from column tables D_800BFC8C/D_800BFD3C (tail_data.c:1330,1338); create-player writes it from tally+0x4E (func_800BAE88.c:55); 0 only for 6 lefty QBs
    hnd: int             # attribute 0x12 (+0x21, label "HND"): UI prints 0 "L", else "R"
    salary_code: int     # +0x22: func_800945D8 prints $(code*2.3)0K
    years_pro_unverified: int  # +0x23, 0..17; LOW-MEDIUM. Resident label "YRS. PRO:" (data.c:2421) is set on the player-card screens next to HT:/WT: (ov2 func_800A89B0.c:194, ov5 func_800C925C.c:202), value reader is in unconverted asm. Create-player zeroes it (func_800BAE88.c:61 -> rookie=0); 1997 rookies (Hanspard, Huntley) = 0; historical teams 30..124 default to 1 (4507/4542). Counter-evidence: Elway=1, Marino=4 do not match real tenure
    headshot_id_24: int  # +0x24 u16 BE -> func_800AE6E0/func_800D872C/func_800DA6B4 -> func_800D5290 slot (asm) -> archive-11 handle (D_8000042C=0xB0B36B52, 0x21C header) JPEG headshots into 0x2000 tex buffer; id->record map unresolved; 0 = none
    name_call_id_unverified: int  # +0x26 u16 BE, 0..904, 0 = none; HIGH that it is a surname-keyed id: 1086/1087 distinct names map to one value, every multi-name value shares a surname or homophone (ANDERSON/ANDERSEN=6, GARDNER/GARDINER=499, HANSON/HANSEN=105, GREEN/GREENE=100); 0 for 4385/4542 historical players. Purpose (announcer surname clip) inferred; create-player zeroes both bytes (func_800BAE88.c:59-60)


def decode_teams(data: bytes) -> list[Team]:
    if len(data) % TEAM_SIZE:
        raise ValueError("team table is not a multiple of 0xD9")
    teams = []
    for k in range(len(data) // TEAM_SIZE):
        r = data[k * TEAM_SIZE:(k + 1) * TEAM_SIZE]
        kw = {"index": r[0]}
        for name, off, width in TEAM_STRINGS:
            kw[name] = _cstr(r[off:off + width], f"team {k} {name}")
        for name, off in TEAM_BYTES:
            kw[name] = r[off]
        slots = []
        for i in range(SLOT_COUNT):
            v = int.from_bytes(r[SLOT_OFFSET + 2 * i:SLOT_OFFSET + 2 * i + 2], "big")
            slots.append(None if v == EMPTY_SLOT else v)
        kw["slots"] = slots
        teams.append(Team(**kw))
    return teams


def encode_teams(teams: list[Team]) -> bytes:
    out = bytearray()
    for t in teams:
        r = bytearray(TEAM_SIZE)
        r[0] = t.index
        for name, off, width in TEAM_STRINGS:
            r[off:off + width] = _pack_str(getattr(t, name), width, name)
        for name, off in TEAM_BYTES:
            r[off] = getattr(t, name)
        if len(t.slots) != SLOT_COUNT:
            raise ValueError("team needs exactly 55 slots")
        for i, v in enumerate(t.slots):
            r[SLOT_OFFSET + 2 * i:SLOT_OFFSET + 2 * i + 2] = (
                EMPTY_SLOT if v is None else v).to_bytes(2, "big")
        out += r
    return bytes(out)


def decode_players(data: bytes) -> list[Player]:
    if len(data) % PLAYER_SIZE:
        raise ValueError("player table is not a multiple of 0x28")
    players = []
    for k in range(len(data) // PLAYER_SIZE):
        p = data[k * PLAYER_SIZE:(k + 1) * PLAYER_SIZE]
        pos = p[0x0E] & 0x3F
        if pos >= len(POSITIONS):
            raise ValueError(f"player {k}: unknown position {pos}")
        players.append(Player(
            name=_cstr(p[:NAME_SIZE], f"player {k} name"),
            jersey=p[0x0D],
            position=POSITIONS[pos],
            kick_returner=bool(p[0x0E] & KR_BIT),
            punt_returner=bool(p[0x0E] & PR_BIT),
            weight_lbs=p[0x0F] + WEIGHT_BIAS,
            height_in=p[0x10],
            ratings={n: p[RATING_OFFSET + i] for i, n in enumerate(RATING_NAMES)},
            qb_throw_right=p[0x20],
            hnd=p[0x21],
            salary_code=p[0x22],
            years_pro_unverified=p[0x23],
            headshot_id_24=int.from_bytes(p[0x24:0x26], "big"),
            name_call_id_unverified=int.from_bytes(p[0x26:0x28], "big"),
        ))
    return players


def encode_players(players: list[Player]) -> bytes:
    out = bytearray()
    for pl in players:
        if set(pl.ratings) != set(RATING_NAMES):
            raise ValueError("player ratings must name exactly " + ",".join(RATING_NAMES))
        p = bytearray(_pack_str(pl.name, NAME_SIZE, "player name"))
        p.append(pl.jersey)
        p.append(POSITIONS.index(pl.position) | (KR_BIT if pl.kick_returner else 0)
                 | (PR_BIT if pl.punt_returner else 0))
        p.append(pl.weight_lbs - WEIGHT_BIAS)
        p.append(pl.height_in)
        p += bytes(pl.ratings[n] for n in RATING_NAMES)
        p += bytes([pl.qb_throw_right, pl.hnd, pl.salary_code, pl.years_pro_unverified])
        p += pl.headshot_id_24.to_bytes(2, "big")
        p += pl.name_call_id_unverified.to_bytes(2, "big")
        out += p
    return bytes(out)


def detect(data: bytes) -> str:
    if len(data) % TEAM_SIZE == 0 and data[:1] == b"\0" and data[1:2].isalpha():
        return "teams"
    if len(data) % PLAYER_SIZE == 0:
        return "players"
    raise ValueError("not a recognised roster record")


def to_json(data: bytes) -> dict:
    kind = detect(data)
    if kind == "teams":
        return {"format": JSON_FORMAT, "table": "teams",
                "teams": [asdict(t) for t in decode_teams(data)]}
    return {"format": JSON_FORMAT, "table": "players",
            "players": [asdict(p) for p in decode_players(data)]}


def from_json(doc: dict) -> bytes:
    if doc.get("format") != JSON_FORMAT:
        raise ValueError("unsupported roster JSON format")
    if doc["table"] == "teams":
        return encode_teams([Team(**t) for t in doc["teams"]])
    if doc["table"] == "players":
        return encode_players([Player(**p) for p in doc["players"]])
    raise ValueError("unknown roster table")


def unread_residue_bytes(data: bytes) -> int:
    """Residue bytes: none (round 6 lane 7).

    Every varying byte is an authored typed field (see INFERRED_* for the ones
    named from data correlations only).  Team 0x5A/0x5B are fixed-zero reserved
    structure (FIXED_TEAM_BYTES), still stored so edits round-trip.  No byte is
    proven never-initialised/stale memory, so none is residue.
    """
    detect(data)
    return 0


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest="cmd", required=True)
    d = sub.add_parser("decode"); d.add_argument("src"); d.add_argument("dst")
    e = sub.add_parser("encode"); e.add_argument("src"); e.add_argument("dst")
    a = ap.parse_args()
    if a.cmd == "decode":
        Path(a.dst).write_text(json.dumps(to_json(Path(a.src).read_bytes()), indent=1))
    else:
        Path(a.dst).write_bytes(from_json(json.loads(Path(a.src).read_text())))


def _string_fill(raw: bytes, base: int) -> list[int]:
    nul = raw.find(b"\0")
    return [] if nul < 0 else list(range(base + nul + 1, base + len(raw)))


def derived_positions(data: bytes) -> list[int]:
    """NUL fill after each string terminator: _pack_str regenerates it and _cstr rejects
    any non-zero byte there.  The terminator itself encodes the string length (an
    authored value) and stays semantic; records are fixed-size, so no counts/offsets."""
    out = []
    if detect(data) == "teams":
        for k in range(len(data) // TEAM_SIZE):
            base = k * TEAM_SIZE
            for _, off, width in TEAM_STRINGS:
                out += _string_fill(data[base + off:base + off + width], base + off)
    else:
        for k in range(len(data) // PLAYER_SIZE):
            base = k * PLAYER_SIZE
            out += _string_fill(data[base:base + NAME_SIZE], base)
    return out


def account(data: bytes) -> dict:
    """Byte accounting (lane 29): decode, require exact re-encode, derived = string NUL fill."""
    if from_json(json.loads(json.dumps(to_json(data)))) != data:
        raise ValueError("roster record does not round-trip")
    residue = unread_residue_bytes(data)
    derived = len(derived_positions(data))
    return {"semantic": len(data) - derived - residue, "derived": derived, "residue": residue}


if __name__ == "__main__":
    main()

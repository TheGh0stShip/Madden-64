import importlib.util
import json
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "madden_roster", ROOT / "tools/madden_roster.py"
)
ROSTER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = ROSTER
SPEC.loader.exec_module(ROSTER)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"


class MaddenRosterSyntheticTests(unittest.TestCase):
    def test_player_round_trip(self):
        raw = b"A. B".ljust(13, b"\0") + bytes([7, 0x40 | 3, 50, 72]) + bytes(range(16)) + b"\1" + bytes(6)
        self.assertEqual(len(raw), ROSTER.PLAYER_SIZE)
        p, = ROSTER.decode_players(raw)
        self.assertEqual((p.name, p.jersey, p.position, p.weight_lbs, p.height_in), ("A. B", 7, "WR", 195, 72))
        self.assertEqual((p.punt_returner, p.kick_returner, p.ratings["agi"], p.ratings["inj"]), (True, False, 0, 14))
        self.assertEqual((p.qb_throw_right, p.hnd), (15, 1))
        self.assertEqual(ROSTER.encode_players([p]), raw)

    def test_name_call_id_is_u16_be(self):
        raw = bytearray(b"A. B".ljust(13, b"\0") + bytes([7, 3, 50, 72]) + bytes(16) + b"\1" + bytes(6))
        raw[0x23], raw[0x26], raw[0x27] = 9, 0x03, 0x88
        p, = ROSTER.decode_players(bytes(raw))
        self.assertEqual((p.years_pro_unverified, p.name_call_id_unverified), (9, 0x388))
        p.name_call_id_unverified = 0xFFFF
        self.assertEqual(ROSTER.encode_players([p])[0x26:0x28], b"\xff\xff")

    def test_every_player_byte_is_a_field(self):
        # Flip each byte individually: decode must observe it and re-encode it exactly.
        base = b"A. B".ljust(13, b"\0") + bytes([7, 3, 50, 72]) + bytes(range(1, 16)) + bytes([9, 1, 20, 2, 0, 5, 1, 4])
        self.assertEqual(len(base), ROSTER.PLAYER_SIZE)
        ref = ROSTER.decode_players(base)[0]
        for off in range(0x0D, ROSTER.PLAYER_SIZE):
            raw = bytearray(base)
            raw[off] ^= 0x80 if off == 0x0E else 0x01
            p, = ROSTER.decode_players(bytes(raw))
            self.assertNotEqual(p, ref, hex(off))
            self.assertEqual(ROSTER.encode_players([p]), bytes(raw), hex(off))

    def test_team_round_trip_and_every_byte(self):
        r = bytearray(ROSTER.TEAM_SIZE)
        r[1:4] = b"ATL"
        r[0x6B:] = bytes([0xFF]) * 110
        r[0x6B:0x6D] = (5).to_bytes(2, "big")
        for off in range(0x5A, 0x6B):
            r[off] = off
        t, = ROSTER.decode_teams(bytes(r))
        self.assertEqual((t.slots[0], t.slots[1], t.choice_bias_6a, t.cpu_offense_68), (5, None, 0x6A, 0x68))
        self.assertEqual(ROSTER.encode_teams([t]), bytes(r))
        covered = {o for _, o in ROSTER.TEAM_BYTES} | {0}
        for _, o, w in ROSTER.TEAM_STRINGS:
            covered |= set(range(o, o + w))
        covered |= set(range(ROSTER.SLOT_OFFSET, ROSTER.TEAM_SIZE))
        self.assertEqual(covered, set(range(ROSTER.TEAM_SIZE)))

    def test_rejects_bad_input(self):
        raw = b"A. B".ljust(13, b"\0") + bytes(27)
        with self.assertRaises(ValueError):
            ROSTER.decode_players(raw[:-1])
        bad = bytearray(raw); bad[0x0E] = 23
        with self.assertRaises(ValueError):
            ROSTER.decode_players(bytes(bad))
        bad = bytearray(raw); bad[0x0B] = 1
        with self.assertRaises(ValueError):
            ROSTER.decode_players(bytes(bad))
        doc = ROSTER.to_json(raw)
        with self.assertRaises(ValueError):
            ROSTER.from_json(dict(doc, format="madden64-roster/v4"))
        doc["players"][0]["photo_id"] = 0
        with self.assertRaises(TypeError):
            ROSTER.from_json(doc)

    def test_no_unsupported_semantic_names(self):
        names = {f.name for f in ROSTER.dataclasses.fields(ROSTER.Team)} | {f.name for f in ROSTER.dataclasses.fields(ROSTER.Player)}
        for banned in ("dome_5c", "turf_5d", "coin_toss_bias", "ai_playcall_speed", "throwing_hand", "photo_id", "resource_id_24"):
            self.assertNotIn(banned, names)


    def test_field_accounting_partitions_unverified_fields(self):
        team = {f.name for f in ROSTER.dataclasses.fields(ROSTER.Team)}
        player = {f.name for f in ROSTER.dataclasses.fields(ROSTER.Player)}
        self.assertLessEqual(set(ROSTER.FIXED_TEAM_BYTES) | set(ROSTER.INFERRED_TEAM_BYTES), team)
        self.assertFalse(set(ROSTER.FIXED_TEAM_BYTES) & set(ROSTER.INFERRED_TEAM_BYTES))
        self.assertLessEqual(set(ROSTER.INFERRED_PLAYER_FIELDS), player)
        flagged = {n for n in team | player if n.startswith(("unk_", "reserved_", "attr_")) or n.endswith("_unverified")}
        self.assertEqual(flagged, set(ROSTER.FIXED_TEAM_BYTES) | set(ROSTER.INFERRED_TEAM_BYTES) | set(ROSTER.INFERRED_PLAYER_FIELDS))
        # Fixed bytes stay editable: a non-zero value still round-trips exactly.
        r = bytearray(ROSTER.TEAM_SIZE); r[1:4] = b"ATL"; r[0x6B:] = bytes([0xFF]) * 110; r[0x5A] = 7
        self.assertEqual(ROSTER.encode_teams(ROSTER.decode_teams(bytes(r))), bytes(r))

@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(), "expanded records not built")
class MaddenRosterRetailTests(unittest.TestCase):
    def test_every_record_round_trips(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [e for e in manifest["entries"] if e["kind"] == "roster_database"]
        self.assertEqual(len(entries), 2)
        tables = {}
        for e in entries:
            data = (EXPANDED_RECORDS / e["path"]).read_bytes()
            doc = json.loads(json.dumps(ROSTER.to_json(data)))
            self.assertEqual(ROSTER.from_json(doc), data, e["path"])
            tables[doc["table"]] = doc
        teams, players = tables["teams"]["teams"], tables["players"]["players"]
        self.assertEqual((len(teams), len(players)), (125, 6093))
        self.assertEqual(teams[0]["abbreviation"], "ATL")
        self.assertEqual(players[0]["name"], "C. CHANDLER")
        self.assertEqual(players[0]["position"], "QB")
        self.assertEqual(sum(p["qb_throw_right"] == 0 for p in players), 6)
        self.assertTrue(all(p["position"] == "QB" for p in players if p["qb_throw_right"] == 0))
        self.assertEqual(teams[10]["division"], 1)  # GREEN BAY: CENTRAL
        self.assertEqual({t["snow_chance"] for t in teams if t["flag_5c_dome_unverified"]}, {2})
        self.assertEqual({p["position"] for p in players if p["kick_returner"] or p["punt_returner"]} - {"HB", "FB", "WR", "TE", "LCB", "RCB", "FS", "SS", "LILB"}, set())
        self.assertEqual({t["reserved_5a"] for t in teams} | {t["reserved_5b"] for t in teams}, {0})
        self.assertEqual([t["index"] for t in teams], list(range(125)))
        self.assertEqual(sum(t["flag_5d_turf_unverified"] for t in teams), 55)
        self.assertEqual({t["temperature"] for t in teams if t["flag_5c_dome_unverified"]}, {255})
        self.assertEqual(sum(p["hnd"] == 0 for p in players), 596)
        self.assertEqual(sum(p["headshot_id_24"] == 0 for p in players), 5386)
        self.assertEqual(max(p["years_pro_unverified"] for p in players), 17)
        self.assertEqual(max(p["name_call_id_unverified"] for p in players), 904)
        hist = {s for t in teams[30:] for s in t["slots"] if s is not None}
        self.assertEqual(sum(players[s]["years_pro_unverified"] == 1 for s in hist), 4507)
        ids = {}
        for p in players:
            if p["name_call_id_unverified"]:
                ids.setdefault(p["name"], set()).add(p["name_call_id_unverified"])
        self.assertEqual(sum(len(v) > 1 for v in ids.values()), 1)  # M. CALDWELL (two players)
        self.assertEqual(ids["J. ANDERSON"], ids["M. ANDERSEN"])
        self.assertEqual(ROSTER.unread_residue_bytes((EXPANDED_RECORDS / entries[0]["path"]).read_bytes()), 0)
        flat = [s for t in teams for s in t["slots"] if s is not None]
        self.assertEqual(len(set(flat)), 5983)
        for t in teams:
            for s in t["slots"]:
                self.assertTrue(s is None or s < len(players))



_ACCT_ROOT = Path(__file__).resolve().parents[1] / "build/us/extracted_records"


def _lane29_records(module_name):
    sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
    import semantic_formats
    manifest = json.loads((_ACCT_ROOT / "manifest.json").read_text())
    for item in manifest["entries"]:
        codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
        if codec is not None and codec.module == module_name:
            yield item["path"], (_ACCT_ROOT / item["path"]).read_bytes()


@unittest.skipUnless((_ACCT_ROOT / "manifest.json").exists(), "extracted records missing")
class Lane29AccountTest(unittest.TestCase):
    """account() sums exactly, matches the registered residue hook, and every derived
    byte is regenerated or rejected when mutated (round 6 lane 29)."""

    def _roundtrip(self, data):
        if "madden_roster" == "madden_roster":
            return ROSTER.from_json(ROSTER.to_json(data))
        if "madden_roster" == "madden_jpeg":
            ROSTER.inspect(data)
            return data
        return ROSTER.encode(ROSTER.decode(data))

    def test_account_and_derived_mutation(self):
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
        import semantic_formats
        seen = 0
        for path, data in _lane29_records("madden_roster"):
            seen += 1
            acc = ROSTER.account(data)
            self.assertEqual(sum(acc.values()), len(data), path)
            self.assertTrue(all(v >= 0 for v in acc.values()), path)
            item = next(e for e in json.loads((_ACCT_ROOT / "manifest.json").read_text())["entries"]
                        if e["path"] == path) if seen == 1 else None
            if item is not None:
                codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
                self.assertEqual(acc["residue"], codec.residue_bytes(data), path)
            positions = ROSTER.derived_positions(data)
            if "madden_roster" != "madden_replay":
                self.assertEqual(acc["derived"], len(positions), path)
            for pos in positions[::max(1, len(positions) // 64)]:
                bad = bytearray(data)
                bad[pos] ^= 0xFF
                try:
                    out = self._roundtrip(bytes(bad))
                except (ValueError, AssertionError, KeyError, IndexError):
                    continue
                self.assertEqual(out, data, f"{path} derived byte 0x{pos:X} carried")
        self.assertGreater(seen, 0)


if __name__ == "__main__":
    unittest.main()

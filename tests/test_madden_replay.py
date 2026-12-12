import json, sys, unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import madden_replay as r

ROOT = Path(__file__).resolve().parents[1] / "build/us/extracted_records"
BANNED = ("raw", "hex", "base64", "blob")  # FLC reserved/oframe fields are derived by the encoder (lane 6)


def _keys(o):
    if isinstance(o, dict):
        for k, v in o.items():
            yield k
            yield from _keys(v)
    elif isinstance(o, list):
        for v in o:
            yield from _keys(v)


@unittest.skipUnless((ROOT / "manifest.json").exists(), "extracted records missing")
class ReplayTest(unittest.TestCase):
    def setUp(self):
        self.recs = list(r.iter_family(ROOT))

    def test_all_exact_and_named(self):
        self.assertEqual(len(self.recs), 23)
        for e, data in self.recs:
            d = json.loads(json.dumps(r.decode(data)))
            self.assertEqual(r.encode(d), data, e["path"])
            for k in _keys(d):
                self.assertFalse(any(b in k for b in BANNED), (e["path"], k))

    def test_replay_invariants(self):
        n = 0
        for e, data in self.recs:
            d = r.decode(data)
            if "delegate" in d:
                continue
            n += 1
            F = len(d["frame_state"])
            self.assertEqual(F % 8, 0)
            self.assertEqual(len(d["keyframes"]), F // 8)
            ev = d["events"]
            for a, b in zip(ev, ev[1:]):
                self.assertEqual(a["start_frame"] + a["frame_count"], b["start_frame"])
            self.assertEqual(ev[-1]["frame_count"], 0)
            self.assertEqual(ev[-1]["start_frame"], d["header"]["play_end_frame"])
            self.assertEqual(ev[0]["start_frame"], d["header"]["play_start_frame"])
            # dx/dy: 7 stored deltas + implicit 8th step (repeat last) reach the next key (RP3/RP7)
            K, D = d["keyframes"], d["delta_frames"]
            for g in range(len(K) - 1):
                for o in range(r.OBJECTS):
                    steps = [D[7 * g + t]["objects"][o] for t in range(7)]
                    for ax in ("x", "y"):
                        s = sum(e["d" + ax] for e in steps)
                        res = K[g + 1]["objects"][o][ax] - K[g]["objects"][o][ax] - s
                        self.assertLessEqual(abs(res), 2 * abs(steps[-1]["d" + ax]) + 7)
            self.assertEqual([b["frame"] for b in K], list(range(0, F, 8)))
            # frame_state ball: hidden exactly while someone carries it; then it sits on the carrier
            for s in d["frame_state"]:
                self.assertEqual(s["visible"], int(s["carrier_team"] == 3))
            for k in K:
                s = d["frame_state"][k["frame"]]
                if s["carrier_team"] != 3:
                    c = k["objects"][11 * s["carrier_team"] + s["carrier_index"]]
                    self.assertLessEqual(abs(c["x"] - s["ball_x"]), 4)
                    self.assertLessEqual(abs(c["y"] - s["ball_y"]), 4)
        self.assertEqual(n, 6)

    def test_bitfield_overflow_rejected(self):
        d = next(r.decode(x) for _, x in self.recs if r.is_replay(x))
        d["keyframes"][0]["objects"][0]["x"] = 5000
        with self.assertRaises(ValueError):
            r.encode(d)

    def test_header_derived_fields(self):
        for _, data in self.recs:
            if not r.is_replay(data):
                continue
            d = r.decode(data)
            self.assertIn(d["header"]["mirrored"], (0, 1))
            self.assertIn(d["play_kind_authoring"], (0x09, 0x11))
            bad = bytearray(data); bad[0x0B] = 1          # mirrored bit 0: never produced
            with self.assertRaises(ValueError):
                r.decode_replay(bytes(bad))
            bad = bytearray(data); bad[0x49] = 0x0B       # saver constant
            with self.assertRaises(ValueError):
                r.decode_replay(bytes(bad))
            d["header"]["mirrored"] = 2
            with self.assertRaises(ValueError):
                r.encode(d)

    def test_residue_exact_per_record(self):
        # (span_bytes, subbyte_bits, total_bits, bytes) -- header 0x48-0x4B excluded (S9a/R8r4)
        want = {44: (3398, 2432, 29616, 3702)}
        got = {}
        for e, data in self.recs:
            b = r.runtime_residue_breakdown(data)
            if not r.is_replay(data):
                self.assertEqual((b["total_bits"], r.runtime_residue_bytes(data)), (0, 0))
                continue
            idx = int(e["path"].split("_")[-1].split(".")[0])
            self.assertEqual(r.runtime_residue_bits(data), b["total_bits"])
            F = len(r.decode(data)["frame_state"])
            sub = (F // 8) * r.OBJECTS * 4 + F * 3
            spans = sum(n for _, n in r._unread_ranges(data))
            if idx == 44:
                got[idx] = (b["span_bytes"], b["subbyte_bits"], b["total_bits"],
                            r.runtime_residue_bytes(data))
                continue
            # 0xAA-filled records: one 8-bit debug_fill; extents derived
            for o, n in r._unread_ranges(data):
                self.assertEqual(data[o:o + n], bytes([r.FILL]) * n, (idx, o))
            self.assertEqual((b["total_bits"], b["debug_fill_bits"], r.runtime_residue_bytes(data)),
                             (8, 8, 1))
            self.assertEqual(b["fill_derived_bits"], spans * 8 + sub)
        self.assertEqual(got, want)

    def test_lane1_bit_accounting_a9_44(self):
        for e, data in self.recs:
            if not r.is_replay(data):
                continue
            a = r.bit_accounting(data)
            self.assertEqual(a["semantic_bits"] + a["derived_bits"] + a["residue_bits"],
                             len(data) * 8)
            if e["path"].endswith("record_0044.graphics.bin"):
                self.assertEqual((a["semantic_bits"], a["derived_bits"], a["residue_bits"]),
                                 (190113, 4207, 29616))

    def test_lane1_subbyte_residue_never_written(self):
        # 0xAA-filled records fold into debug_fill; unfolding regenerates the fill bits.
        for e, data in self.recs:
            if not r.is_replay(data) or e["path"].endswith("record_0044.graphics.bin"):
                continue
            d = r.unfold_fill(r.decode(data))
            self.assertTrue(all(s["unused_bit"] == 0 and s["carrier_low_bits_stale"] == 2
                                for s in d["frame_state"]))
            self.assertTrue(all(o["unused_nibble"] == 0xA for b in d["keyframes"]
                                for o in b["objects"]))

    def _replays(self):
        for e, data in self.recs:
            if r.is_replay(data):
                yield int(e["path"].split("_")[-1].split(".")[0]), data

    def test_lane24_debug_fill_folded(self):
        seen = set()
        for idx, data in self._replays():
            seen.add(idx)
            d = json.loads(json.dumps(r.decode(data)))
            keys = set(_keys(d))
            if idx == 44:
                self.assertNotIn("debug_fill", d)
                self.assertTrue({"pad0", "unused_bit", "stale_padding"} <= keys)
            else:
                self.assertEqual(d["debug_fill"], 0xAA)
                self.assertFalse(keys & set(r.FILL_SUBFIELDS) |
                                 (keys & {"stale_padding", "facing_stale_padding"}), idx)
            self.assertEqual(r.encode(d), data)
        self.assertEqual(seen, set(range(44, 50)))

    def test_lane24_debug_fill_tamper(self):
        muts = (lambda x: x.__setitem__("debug_fill", 0x55),
                lambda x: x.__setitem__("debug_fill", 0),
                lambda x: x["events"][0].__setitem__("pad0", 0xAAAAAAAA),
                lambda x: x["events"][0].__setitem__("pad1", 0xAAAA),
                lambda x: x["frame_state"][0].__setitem__("unused_bit", 0),
                lambda x: x["frame_state"][0].__setitem__("carrier_low_bits_stale", 2),
                lambda x: x["keyframes"][0]["objects"][0].__setitem__("unused_nibble", 10),
                lambda x: x["delta_frames"][0].__setitem__("stale_padding", [0xAA] * 16),
                lambda x: x["keyframes"][0].__setitem__("facing_stale_padding", [0xAA] * 4))
        for idx, data in self._replays():
            if idx == 44:
                continue
            base = json.loads(json.dumps(r.decode(data)))
            for i, m in enumerate(muts):
                d = json.loads(json.dumps(base)); m(d)
                with self.assertRaises(ValueError, msg=(idx, i)):
                    r.encode(d)
            # removing debug_fill leaves required residue fields missing -> rejected
            d = json.loads(json.dumps(base)); del d["debug_fill"]
            with self.assertRaises((KeyError, ValueError)):
                r.encode(d)

    def test_lane24_a44_not_folded_and_mutation_safe(self):
        data = dict(self._replays())[44]
        d = json.loads(json.dumps(r.decode(data)))
        d["debug_fill"] = 0xAA        # cannot be combined with explicit stale fields
        with self.assertRaises(ValueError):
            r.encode(d)
        self.assertFalse(r.is_fill_folded(data))
        # a single non-fill byte in a 45 span disables the fold but stays exact
        d45 = dict(self._replays())[45]
        o, _ = r._unread_ranges(d45)[0]
        t = bytearray(d45); t[o] = 0x00; t = bytes(t)
        dt = json.loads(json.dumps(r.decode(t)))
        self.assertNotIn("debug_fill", dt)
        self.assertEqual(r.encode(dt), t)
        self.assertEqual(r.runtime_residue_breakdown(t)["total_bits"], 27936)

    def test_lane24_bit_accounting_folded(self):
        for idx, data in self._replays():
            a = r.bit_accounting(data)
            self.assertEqual(a["semantic_bits"] + a["derived_bits"] + a["residue_bits"],
                             len(data) * 8)
            if idx != 44:
                self.assertEqual(a["residue_bits"], 8)
                self.assertIn("debug_fill_extent", a["derived"])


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
        if "madden_replay" == "madden_roster":
            return r.from_json(r.to_json(data))
        if "madden_replay" == "madden_jpeg":
            r.inspect(data)
            return data
        return r.encode(r.decode(data))

    def test_account_and_derived_mutation(self):
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
        import semantic_formats
        seen = 0
        for path, data in _lane29_records("madden_replay"):
            seen += 1
            acc = r.account(data)
            self.assertEqual(sum(acc.values()), len(data), path)
            self.assertTrue(all(v >= 0 for v in acc.values()), path)
            item = next(e for e in json.loads((_ACCT_ROOT / "manifest.json").read_text())["entries"]
                        if e["path"] == path) if seen == 1 else None
            if item is not None:
                codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
                self.assertEqual(acc["residue"], codec.residue_bytes(data), path)
            positions = r.derived_positions(data)
            if "madden_replay" != "madden_replay":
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

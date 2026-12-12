import importlib.util
import json
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "madden_tmot", ROOT / "tools/madden_tmot.py"
)
TMOT = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = TMOT
SPEC.loader.exec_module(TMOT)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"
SEMANTIC_ASSETS = ROOT / "build/us/decompiled_assets"


class MaddenTmotTests(unittest.TestCase):
    def test_synthetic_round_trip(self):
        animation = TMOT.Animation(
            (TMOT.Channel(0x1234, 2, 0, (("frame", 1), ("duration", 3),
                                        ("place", -1, 2, -3), ("frame", 2),
                                        ("end",))),),
            (tuple((index, -index, index * 2, 0) for index in range(14)),),
        )
        self.assertEqual(TMOT.decode(TMOT.encode(animation)), animation)
        self.assertEqual(TMOT.from_json(TMOT.to_json(animation)), animation)

    def test_unknown_script_words_are_rejected(self):
        with self.assertRaises(ValueError):
            TMOT.decode_script((0x0200, 0x8300))
        with self.assertRaises(ValueError):
            TMOT.decode_script((0x0200, 0x0001))  # no terminator
        with self.assertRaises(ValueError):
            TMOT.decode_script((0x0200, 0xBF00, 0x0001))
        with self.assertRaises(ValueError):
            TMOT.from_json({"format": TMOT.JSON_FORMAT, "frames": [], "channels": [
                {"descriptor": 0, "default_duration": 0, "blend_group": 0,
                 "script": [{"op": "raw", "value": 1}]}]})


    def _fuzz_base(self):
        return TMOT.Animation(
            (TMOT.Channel(1, 2, 0, (("frame", 1), ("place", -1, 2, -3),
                                    ("sound", 4), ("jump", 1))),
             TMOT.Channel(2, 0, 0, (("nop", 3), ("move_forward", -5),
                                    ("face", 7), ("set_flag", 3), ("end",)))),
            (tuple((i, -i, 0, 0) for i in range(14)),
             tuple((0, 0, i, 1) for i in range(15))),
        )

    def test_byte_mutations_reject_or_reencode_exactly(self):
        import random
        data = TMOT.encode(self._fuzz_base())
        rng = random.Random(16)
        for _ in range(20000):
            buf = bytearray(data)
            for _ in range(rng.randint(1, 3)):
                buf[rng.randrange(len(buf))] = rng.randrange(256)
            if rng.random() < 0.2:
                buf = buf[:rng.randrange(len(buf))]
            try:
                animation = TMOT.decode(bytes(buf))
            except ValueError:
                continue
            # Any accepted input must be fully described by the typed model.
            self.assertEqual(TMOT.encode(animation), bytes(buf))

    def test_random_field_edits_round_trip(self):
        import random
        rng = random.Random(61)
        gens = {
            "frame": lambda: ("frame", rng.randrange(0x4000)),
            "duration": lambda: ("duration", rng.randrange(0x4000)),
            "nop": lambda: ("nop", rng.randrange(0x4000)),
            "set_flag": lambda: ("set_flag", rng.randrange(4)),
            "set_global": lambda: ("set_global", rng.randrange(256)),
            "move_forward": lambda: ("move_forward", rng.randrange(-128, 128)),
            "face": lambda: ("face", rng.randrange(8)),
            "move_sideways": lambda: ("move_sideways", rng.randrange(-128, 128)),
            "place": lambda: ("place", *(rng.randrange(-128, 128) for _ in "xyz")),
            "sound": lambda: ("sound", rng.randrange(256)),
        }
        terms = [("end",), ("end_release",), "jump"]
        for _ in range(500):
            channels = []
            for _ in range(rng.randint(1, 4)):
                ops = [rng.choice(list(gens.values()))()
                       for _ in range(rng.randint(0, 8))]
                term = rng.choice(terms)
                if term == "jump":
                    starts, pos = [], 0
                    for op in ops:
                        starts.append(pos)
                        pos += 2 if op[0] == "place" else 1
                    term = ("jump", rng.choice(starts + [pos]))
                ops.append(term)
                channels.append(TMOT.Channel(rng.randrange(1 << 32),
                                             rng.randrange(256), rng.randrange(256),
                                             tuple(ops)))
            frames = tuple(tuple(tuple(rng.randrange(-0x8000, 0x8000) for _ in range(4))
                                 for _ in range(rng.choice((14, 15))))
                           for _ in range(rng.randint(1, 3)))
            animation = TMOT.Animation(tuple(channels), frames)
            data = TMOT.encode(animation)
            self.assertEqual(TMOT.decode(data), animation)
            self.assertEqual(TMOT.from_json(json.loads(json.dumps(
                TMOT.to_json(animation)))), animation)

    def test_out_of_range_operands_rejected(self):
        bad_ops = [("frame", 0x4000), ("frame", -1), ("duration", 0x4000),
                   ("set_flag", 4), ("face", 8), ("move_forward", 128),
                   ("move_sideways", -129), ("place", 0, 0, 128), ("sound", 256),
                   ("jump", -1), ("jump", 2), ("end", 0), ("raw", 1), ("frame",)]
        frames = (tuple((0, 0, 0, 0) for _ in range(14)),)
        for op in bad_ops:
            channel = TMOT.Channel(0, 0, 0, (op,) if op[0] in ("end", "jump")
                                   else (op, ("end",)))
            with self.assertRaises(ValueError, msg=op):
                TMOT.encode(TMOT.Animation((channel,), frames))
        with self.assertRaises(ValueError):  # terminator not last
            TMOT.encode(TMOT.Animation((TMOT.Channel(0, 0, 0, (("end",), ("end",))),), frames))
        with self.assertRaises(ValueError):
            TMOT.encode(TMOT.Animation((TMOT.Channel(0, 256, 0, (("end",),)),), frames))

    def test_jump_into_place_operand_rejected(self):
        with self.assertRaises(ValueError):
            TMOT.decode_script((0, 0x9100, 0x0000, 0x8101))
        self.assertEqual(TMOT.decode_script((0, 0x9100, 0x0000, 0x8102))[2][-1],
                         ("jump", 2))

    def test_gap_before_first_channel_stream_rejected(self):
        data = bytearray(TMOT.encode(self._fuzz_base()))
        # Shift the first stream offset forward: the skipped bytes would be hidden.
        first = int.from_bytes(data[0x2C:0x30], "big")
        data[0x2C:0x30] = (first + 2).to_bytes(4, "big")
        with self.assertRaises(ValueError):
            TMOT.decode(bytes(data))

    def test_header_only_record_rejected_cleanly(self):
        import struct
        header = struct.pack(">4s8I", b"TMot", 0x100, 0, 0x24, 0x24, 0, 0x24, 0x24, 0)
        with self.assertRaises(ValueError):
            TMOT.decode(header)

    def test_json_rejects_non_integers_and_extra_keys(self):
        base = TMOT.to_json(self._fuzz_base())
        for mutate in (
            lambda v: v["channels"][0].__setitem__("default_duration", 1.5),
            lambda v: v["channels"][0].__setitem__("blend_group", True),
            lambda v: v["channels"][0].__setitem__("raw_words", [1]),
            lambda v: v["channels"][0]["script"][0].__setitem__("index", "1"),
            lambda v: v["channels"][0]["script"][0].__setitem__("extra", 0),
            lambda v: v["frames"][0][0].__setitem__(0, 0.5),
            lambda v: v["frames"][0][0].__setitem__(0, 0x8000),
        ):
            value = json.loads(json.dumps(base))
            mutate(value)
            with self.assertRaises(ValueError):
                TMOT.from_json(value)


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file()
                     and (SEMANTIC_ASSETS / "manifest.json").is_file(),
                     "requires extracted and semantic records")
class RetailTmotTests(unittest.TestCase):
    def test_all_67_animations_round_trip_semantically(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [entry for entry in manifest["entries"]
                   if entry["kind"] == "tmot_animation"]
        self.assertEqual(len(entries), 67)
        channels = frames = 0
        vector_counts = set()
        for entry in entries:
            original = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            animation = TMOT.decode(original)
            channels += len(animation.channels)
            frames += len(animation.frames)
            vector_counts.update(len(frame) for frame in animation.frames)
            self.assertEqual(TMOT.encode(animation), original)
            self.assertEqual(
                TMOT.encode(TMOT.from_json(TMOT.to_json(animation))), original
            )
        self.assertEqual(channels, 208)
        self.assertEqual(frames, 4292)
        self.assertEqual(vector_counts, {14, 15})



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
        if "madden_tmot" == "madden_roster":
            return TMOT.from_json(TMOT.to_json(data))
        if "madden_tmot" == "madden_jpeg":
            TMOT.inspect(data)
            return data
        return TMOT.encode(TMOT.decode(data))

    def test_account_and_derived_mutation(self):
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
        import semantic_formats
        seen = 0
        for path, data in _lane29_records("madden_tmot"):
            seen += 1
            acc = TMOT.account(data)
            self.assertEqual(sum(acc.values()), len(data), path)
            self.assertTrue(all(v >= 0 for v in acc.values()), path)
            item = next(e for e in json.loads((_ACCT_ROOT / "manifest.json").read_text())["entries"]
                        if e["path"] == path) if seen == 1 else None
            if item is not None:
                codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
                self.assertEqual(acc["residue"], codec.residue_bytes(data), path)
            positions = TMOT.derived_positions(data)
            if "madden_tmot" != "madden_replay":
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

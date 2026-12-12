import collections
import importlib.util
import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("madden_audio", ROOT / "tools/madden_audio.py")
AUDIO = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = AUDIO
SPEC.loader.exec_module(AUDIO)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"


class MaddenAudioTests(unittest.TestCase):
    def test_synthetic_round_trip(self):
        stream = AUDIO.AudioStream(9, (AUDIO.Frame(9, 1, tuple(range(-8, 8))),))
        data = AUDIO.encode(stream)
        self.assertEqual(data[:4], bytes((9, 0, 18, 0)))
        self.assertEqual(data[4:13], bytes(9))
        self.assertEqual(data[13] & 3, 3)
        self.assertEqual(AUDIO.decode(data), stream)
        doc = AUDIO.to_json(stream, consumer="ram_bank_sample")
        self.assertEqual(doc["sample_rate"], 22050)
        self.assertEqual(AUDIO.from_json(doc), stream)

    def test_deviations_raise(self):
        good = AUDIO.encode(AUDIO.AudioStream(0, (AUDIO.Frame(1, 0, (0,) * 16),) * 2))
        for pos, val in ((4, 1), (13, 1), (22, 3), (2, 0)):
            bad = bytearray(good); bad[pos] = val
            with self.assertRaises(ValueError):
                AUDIO.decode(bytes(bad))
        with self.assertRaises(ValueError):
            AUDIO.encode(AUDIO.AudioStream(5, (AUDIO.Frame(1, 0, (0,) * 16),)))

    def test_frame_bit_layout_matches_func_80004D34(self):
        # header 0xA4: shift 10, filter 1, no flags; byte 0x8F -> high nibble first: -8, -1
        data = bytes((0, 0, 27, 0)) + bytes(9) + bytes((0xA4, 0x8F)) + bytes(7) + bytes((0x01,)) + bytes(8)
        s = AUDIO.decode(data)
        self.assertEqual((s.frames[0].shift, s.frames[0].filter), (10, 1))
        self.assertEqual(s.frames[0].residuals[:2], (-8, -1))
        self.assertEqual(s.frames[1].shift, 0)
        # sNibble table D_80064A04
        self.assertEqual([AUDIO._s4(i) for i in range(16)], [0, 1, 2, 3, 4, 5, 6, 7, -8, -7, -6, -5, -4, -3, -2, -1])

    def test_predictors_match_source_formulas(self):
        for p, o in ((1000, -300), (-7, 5), (32767, -32768)):
            self.assertEqual(AUDIO._predict(0, p, o), 0)
            self.assertEqual(AUDIO._predict(1, p, o), (p * 15 << 4) >> 8)
            self.assertEqual(AUDIO._predict(2, p, o), ((p * 61 << 3) - (o * 15 << 4)) >> 8)
            self.assertEqual(AUDIO._predict(3, p, o), ((p * 115 << 2) - (o * 13 << 4)) >> 8)
        pcm = AUDIO.to_pcm(AUDIO.AudioStream(0, (AUDIO.Frame(4, 1, (1,) + (0,) * 15),)))
        self.assertEqual(pcm[16:19], [16, 15, 14])

    def test_loop_offset_targets_frame(self):
        frames = (AUDIO.Frame(1, 0, (0,) * 16),) * 3
        for lo in (9, 18, 27):
            self.assertEqual(AUDIO.decode(AUDIO.encode(AUDIO.AudioStream(lo, frames))).loop_offset, lo)
        for lo in (36, 10, 0x10000, -9):
            with self.assertRaises(ValueError):
                AUDIO.encode(AUDIO.AudioStream(lo, frames))

    def test_strict_json_rejects_coercion_and_escapes(self):
        doc = AUDIO.to_json(AUDIO.AudioStream(0, (AUDIO.Frame(1, 2, (3,) * 16),)), consumer="rom_stream")
        AUDIO.from_json(doc)
        mutations = [
            ("frames", [[1.0, 2] + [3] * 16]), ("frames", [["1", 2] + [3] * 16]),
            ("frames", [[True, 2] + [3] * 16]), ("frames", "AAAA"), ("loop_offset", "0"),
            ("raw", "deadbeef"), ("codec", "pcm"), ("sample_rate", 44100), ("frame_count", 2),
            ("consumer", "bogus"), ("frame_fields", ["x"]),
        ]
        for key, val in mutations:
            bad = dict(doc); bad[key] = val
            with self.assertRaises(ValueError, msg=key):
                AUDIO.from_json(bad)

    def test_no_raw_payload_escape_in_source(self):
        src = (ROOT / "tools/madden_audio.py").read_text()
        for token in ("base64", ".hex(", "fromhex", "b64", "raw_"):
            self.assertNotIn(token, src)


class ConsumerEvidenceTests(unittest.TestCase):
    def test_rom_stream_citations_exist_in_source(self):
        root = AUDIO.REPO_ROOT
        for index, cite in AUDIO.ROM_STREAM_REFS.items():
            if not cite.startswith("src/"):
                continue
            path, rest = cite.split(":", 1)
            text = (root / path).read_text()
            self.assertTrue(f"0x{index:X}" in text or "0xC4" in text, cite)
        self.assertIn("func_8003D2D4(0x3F, 1)", (root / "src/overlays/overlay2/func_800908B8.c").read_text())
        self.assertIn("func_8003D2D4(0x41, 0)", (root / "src/overlays/overlay4/func_800E6290.c").read_text())
        self.assertIn("func_8003D464(0x98)", (root / "src/overlays/overlay4/func_800DAF84.c").read_text())
        data = (root / "src/data/resident/data.c").read_text()
        for needle in ("s32 D_8006A534 = 64;", "s32 D_8006A5C4[9] = { 66,",
                       "D_8006A54C[54] = { 0, 0, 0, 112, 0, 90, -32762, -24616, 0, 0, -32762, -24624, 0, 64,"):
            self.assertIn(needle, data)  # MovieCue.audio for cues 0..3 (game_session_update.c:115)
        self.assertIn("D_80074680[bank]", (root / "src/code/audio_bank_records_load.c").read_text())

    def test_classify_consumer_uses_evidence_not_ranges(self):
        refs = {5: ["bank 0 slot 0"], 199: ["bank 2 slot 57"]}
        self.assertEqual(AUDIO.classify_consumer(5, refs), "ram_bank_sample")
        self.assertEqual(AUDIO.classify_consumer(199, refs), "ram_bank_sample+rom_stream")
        self.assertEqual(AUDIO.classify_consumer(63, refs), "rom_stream")
        self.assertEqual(AUDIO.classify_consumer(10, refs), "no_static_ref")  # index range alone proves nothing


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(), "requires extracted records")
class RetailAudioTests(unittest.TestCase):
    def test_all_237_streams_round_trip(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [e for e in manifest["entries"] if e["kind"] == "audio_stream"]
        self.assertEqual(len(entries), 237)
        bank_refs = AUDIO.bank_table_resources()
        roles = collections.Counter(); flags = collections.Counter(); filters = collections.Counter()
        frames = truncated = peak = 0; shifts = set()
        for entry in entries:
            data = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            stream = AUDIO.decode(data)
            self.assertEqual(AUDIO.encode(stream), data, entry["path"])
            role = AUDIO.classify_consumer(entry["index"], bank_refs)
            roles[role] += 1
            doc = json.loads(json.dumps(AUDIO.to_json(stream, consumer=role)))
            self.assertTrue(all(isinstance(v, int) for row in doc["frames"] for v in row))
            self.assertEqual(AUDIO.encode(AUDIO.from_json(doc)), data, entry["path"])
            flags[stream.loop_offset] += 1; frames += len(stream.frames)
            truncated += len(data) - 4 > 0xFFFF
            for f in stream.frames:
                filters[f.filter] += 1; shifts.add(f.shift)
            peak = max(peak, max(abs(v) for v in AUDIO.to_pcm(stream)))
        self.assertEqual(dict(flags), {0: 233, 9: 4})
        self.assertEqual(truncated, 5)
        self.assertLessEqual(peak, 0x7FFF)  # AU2 #4: s16 cast is safe
        self.assertEqual(dict(roles), {"ram_bank_sample": 63, "ram_bank_sample+rom_stream": 1,
                                       "rom_stream": 14, "no_static_ref": 159})
        self.assertEqual(sorted(bank_refs), [*range(63), 199])
        self.assertEqual(bank_refs[199], ["bank 2 slot 57"])
        print(f"\naudio: 237/237 byte-exact, frames={frames}, loop_offsets={dict(flags)}, consumers={dict(roles)}, "
              f"filters={dict(sorted(filters.items()))}, shifts={min(shifts)}..{max(shifts)}, "
              f"length-truncated={truncated}, peak|pcm|={peak}")



class AudioAccountTests(unittest.TestCase):
    def test_account_and_derived_mutation_rejected(self):
        frame = AUDIO.Frame(3, 1, tuple(range(-8, 8)))
        data = AUDIO.encode(AUDIO.AudioStream(0, (frame, frame)))
        acc = AUDIO.account(data)
        self.assertEqual(acc, {"semantic": len(data) - 2 - AUDIO.FRAME_SIZE,
                               "derived": 2 + AUDIO.FRAME_SIZE, "residue": 0})
        for off in range(2, 4 + AUDIO.FRAME_SIZE):  # size_low16 + zero frame
            bad = bytearray(data)
            bad[off] ^= 0x01
            with self.assertRaises(ValueError, msg=off):
                AUDIO.account(bytes(bad))

if __name__ == "__main__":
    unittest.main()

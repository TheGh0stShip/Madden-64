import json
import random
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import madden_lzta as lz  # noqa: E402

DATA = ROOT / "build/us/extracted_records"
ROM = ROOT / "Madden Football 64 (USA).z64"


def samples():
    rng = random.Random(1234)
    out = [b"", b"a", b"ab", b"aaa", b"abcabcabc", bytes(1000), bytes(range(256)) * 3]
    for size in (50, 500, 5000):
        out.append(bytes(rng.randrange(4) for _ in range(size)))
        out.append(bytes(rng.randrange(256) for _ in range(size)))
    # long-window data exercising ring deletion and distances near 65535
    block = bytes(rng.randrange(256) for _ in range(300))
    filler = bytes(rng.randrange(256) for _ in range(65535 - 300))
    out.append(block + filler + block + bytes(rng.randrange(3) for _ in range(9000)))
    return out


class RoundTrip(unittest.TestCase):
    def test_python_roundtrip(self):
        for data in samples():
            stored = lz.encode(data, use_c=False)
            self.assertEqual(lz.decode(stored), data)

    def test_c_python_equivalence(self):
        if not lz.c_available():
            self.skipTest("C core unavailable")
        for data in samples():
            self.assertEqual(lz.encode(data, use_c=True), lz.encode(data, use_c=False))

    def test_hooks(self):
        data = samples()[8]
        ref = lz.encode(data, use_c=False)
        self.assertEqual(lz.encode(data, match_finder=lz.TreeMatchFinder), ref)
        singles = lz.encode(data, literal_policy=lambda p, s, n, nc: [1] * n)
        self.assertEqual(lz.decode(singles), data)
        with self.assertRaises(lz.LztaError):
            lz.encode(data, literal_policy=lambda p, s, n, nc: [])

    def test_literal_policy_generator_is_consumed_once(self):
        data = b"literal-only"
        stored = lz.encode(data, literal_policy=lambda p, s, n, nc: (x for x in (n,)))
        self.assertEqual(lz.decode(stored), data)

    def test_recipe_of_rejects_malformed_streams(self):
        malformed = (
            b"bad", lz.HEADER + b"\x82x", lz.HEADER + b"\x03\x01",
            lz.HEADER + b"\x03\x01\x00\x00", lz.HEADER + b"\x81x",
        )
        for stored in malformed:
            with self.subTest(stored=stored), self.assertRaises(lz.LztaError):
                lz.recipe_of(stored)

    def test_serializer_rejects_malformed_copy_tokens(self):
        payload = b"abcabc"
        malformed = (
            [(3, 3, 0)], [(3, 2, 3)], [(4, 3, 4)], [(7, 3, 3)],
            [(3, 3, 2)], [(3, 3, 3), (4, 2, 3)], [(True, 3, 3)],
        )
        for tokens in malformed:
            with self.subTest(tokens=tokens), self.assertRaises(lz.LztaError):
                lz.serialize_paged(payload, tokens)

    def test_greedy_matches_are_longest(self):
        data = samples()[7]
        for pos, length, distance in lz.parse(data, use_c=False)[:200]:
            best, dists = lz.all_longest_matches(data, pos)
            self.assertEqual(min(best, 127), length)
            self.assertIn(distance, dists)

    def test_oracle(self):
        self.assertEqual(lz.all_longest_matches(b"abcXabcYabc", 8), (3, [4, 8]))
        self.assertEqual(lz.all_longest_matches(b"abc", 0), (0, []))


@unittest.skipUnless((DATA / "manifest.json").exists() and ROM.exists(),
                     "build/ dataset or retail ROM missing")
class Dataset(unittest.TestCase):
    def entries(self):
        manifest = json.loads((DATA / "manifest.json").read_text())
        return [e for e in manifest["entries"] if e["encoding"] == "lz-type-1"]

    def test_roundtrip_and_score(self):
        retail_rom = ROM.read_bytes()
        entries = self.entries()
        for e in entries:
            payload = (DATA / e["path"]).read_bytes()
            stored = lz.encode(payload)
            self.assertEqual(lz.decode(stored), payload)
            target = retail_rom[e["rom_start"]:e["rom_start"] + e["logical_stored_size"]]
            self.assertEqual(stored, target)
        self.assertEqual(len(entries), 961)

    def test_c_python_equivalence_small_records(self):
        if not lz.c_available():
            self.skipTest("C core unavailable")
        small = sorted(self.entries(), key=lambda e: e["expanded_size"])
        for e in small[::120][:8]:
            payload = (DATA / e["path"]).read_bytes()
            self.assertEqual(lz.encode(payload, use_c=False), lz.encode(payload, use_c=True))


if __name__ == "__main__":
    unittest.main()

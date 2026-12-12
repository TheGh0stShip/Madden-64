import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import lzta_verify_all as v  # noqa: E402

H = v.HEADER


def lit(data):
    return bytes([0x80 | len(data)]) + data


def cp(length, dist):
    return bytes([length]) + dist.to_bytes(2, "little")


class TaxonomyTests(unittest.TestCase):
    def test_exact(self):
        s = H + lit(b"abc") + cp(3, 3) + b"\0"
        r = v.compare(s, s)
        self.assertTrue(r["exact"])
        self.assertIsNone(r["first_diff"])

    def test_distance_tie(self):
        a = H + lit(b"abcabc") + cp(3, 3) + b"\0"
        b = H + lit(b"abcabc") + cp(3, 6) + b"\0"
        r = v.compare(a, b)
        self.assertEqual(r["classes"], {"copy_distance_tie": 1})
        self.assertEqual(r["first_diff"], 13)

    def test_copy_length(self):
        a = H + lit(b"abcd") + cp(4, 4) + cp(3, 3) + b"\0"
        b = H + lit(b"abcd") + cp(3, 4) + cp(4, 4) + b"\0"
        self.assertEqual(v.compare(a, b)["first_class"], "copy_length")

    def test_literal_split(self):
        a = H + lit(b"abcdefghij") + lit(b"kl") + cp(3, 3) + b"\0"
        b = H + lit(b"abcdefghijkl") + cp(3, 3) + b"\0"
        r = v.compare(a, b)
        self.assertEqual(r["classes"], {"literal_split": 1})

    def test_zero_literal_noop(self):
        a = H + lit(b"abc") + lit(b"") + lit(b"") + cp(3, 3) + b"\0"
        b = H + lit(b"abc") + cp(3, 3) + b"\0"
        r = v.compare(a, b)
        self.assertEqual(r["classes"], {"zero_literal_noop": 1})

    def test_header(self):
        a = H + lit(b"x") + b"\0"
        b = b"\x01\x00\x00\x20\x00" + lit(b"x") + b"\0"
        self.assertEqual(v.compare(a, b)["classes"], {"header": 1})

    def test_terminator(self):
        a = H + lit(b"x") + b"\0"
        self.assertEqual(v.compare(a, a[:-1])["first_class"], "terminator")
        self.assertIn("terminator", v.compare(a, a + b"\0")["classes"])

    def test_resync_after_tie(self):
        a = H + lit(b"abcabc") + cp(3, 3) + lit(b"zz") + b"\0"
        b = H + lit(b"abcabc") + cp(3, 6) + lit(b"z") + lit(b"z") + b"\0"
        self.assertEqual(v.compare(a, b)["classes"],
                         {"copy_distance_tie": 1, "literal_split": 1})


class GreedyTests(unittest.TestCase):
    def test_roundtrip(self):
        for payload in (b"", b"a", b"abcabcabcabc" * 50, bytes(range(256)) * 3,
                        b"x" * 1000):
            stored = v.greedy_encode(payload)
            toks, status = v.tokenize(stored)
            self.assertEqual(status, "ok")
            self.assertEqual(v._expand(stored), payload)


if __name__ == "__main__":
    unittest.main()

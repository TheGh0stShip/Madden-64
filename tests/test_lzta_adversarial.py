"""Adversarial tests for Madden's EA type-1 LZ format."""

import importlib
import random
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from n64dk.assets import lzta  # noqa: E402

audit = importlib.import_module("audit_rom_layout")
madden_lzta = importlib.import_module("madden_lzta")
H = lzta.HEADER


def ref_encode(payload: bytes) -> bytes:
    """Small greedy reference encoder covering literal/copy decoder behavior."""
    out = bytearray(H)
    literals = bytearray()
    pos = 0

    def flush() -> None:
        while literals:
            chunk = literals[:127]
            del literals[:127]
            out.append(0x80 | len(chunk))
            out.extend(chunk)

    while pos < len(payload):
        best_len = best_distance = 0
        step = max(1, pos // 64) if pos > 512 else 1
        for distance in range(1, min(pos, 65535) + 1, step):
            length = 0
            while (length < 127 and pos + length < len(payload)
                   and payload[pos + length] == payload[pos + length - distance]):
                length += 1
            if length > best_len:
                best_len, best_distance = length, distance
        if best_len >= 3:
            flush()
            out.append(best_len)
            out += best_distance.to_bytes(2, "little")
            pos += best_len
        else:
            literals.append(payload[pos])
            pos += 1
    flush()
    out.append(0)
    return bytes(out)


class LztaAdversarialTests(unittest.TestCase):
    def assert_decoders_equal(self, stored: bytes, expected: bytes) -> None:
        self.assertEqual(lzta.decode(stored).data, expected)
        self.assertEqual(audit.decode_lzta(stored), expected)
        self.assertEqual(madden_lzta.decode(stored), expected)

    def assert_all_reject(self, stored: bytes) -> None:
        with self.assertRaises(lzta.LztaError):
            lzta.decode(stored)
        with self.assertRaises(audit.AuditError):
            audit.decode_lzta(stored)
        with self.assertRaises(Exception):
            madden_lzta.decode(stored)

    def test_malformed_inputs_are_rejected(self):
        for length in range(5):
            with self.subTest(header_length=length):
                self.assert_all_reject(H[:length])
        malformed = (
            H,
            b"\x02\x00\x00\x10\x00\x00",
            H + b"\x83abc",
            H + b"\x81a\x01\x01\x00",
            H + b"\x81a\x01\x00\x00\x00",
            H + b"\x81a\x01\x02\x00\x00",
            H + b"\x01\x01\x00\x00",
            H + b"\x81a\x02\x01",
            H + b"\x81a\x02",
            H + b"\x85ab",
            H + b"\xff" + b"x" * 126,
        )
        for stored in malformed:
            with self.subTest(stored=stored):
                self.assert_all_reject(stored)

    def test_edge_valid_streams(self):
        cases = (
            (H + b"\x00", b""),
            (H + b"\x80\x80\x81q\x80\x00", b"q"),
            (H + b"\x81A\x7f\x01\x00\x00", b"A" * 128),
            (H + b"\x82AB\x05\x02\x00\x00", b"ABABABA"),
        )
        for stored, expected in cases:
            with self.subTest(stored=stored):
                self.assert_decoders_equal(stored, expected)
        literal = bytes(range(127))
        self.assert_decoders_equal(H + b"\xff" + literal + b"\x7f\x7f\x00\x00",
                                   literal + literal)

    def test_window_boundary_and_output_limit(self):
        body = bytes(index & 0xFF for index in range(65535))
        stream = bytearray(H)
        for offset in range(0, len(body), 127):
            chunk = body[offset:offset + 127]
            stream.append(0x80 | len(chunk))
            stream += chunk
        stream += b"\x03\xff\xff\x00"
        output = lzta.decode(bytes(stream)).data
        self.assertEqual((len(output), output[-3:]), (65538, body[:3]))
        with self.assertRaises(lzta.LztaError):
            lzta.decode(H + b"\x81A\x7f\x01\x00\x00", max_output=127)
        with self.assertRaises(lzta.LztaError):
            lzta.decode(H + b"\x82ab\x00", max_output=1)

    def test_reference_roundtrips_and_madden_encoder(self):
        payloads = (b"", b"a", b"ab", b"abc", b"aaa", b"\0" * 300,
                    bytes(range(256)) * 3, b"xyz" * 500)
        for payload in payloads:
            with self.subTest(size=len(payload)):
                reference = ref_encode(payload)
                self.assert_decoders_equal(reference, payload)
                decoded = lzta.decode(reference)
                self.assertEqual(lzta.repack(payload, decoded.recipe), reference)
                encoded = madden_lzta.encode(payload)
                self.assert_decoders_equal(encoded, payload)

    def test_deterministic_fuzz_roundtrips(self):
        for seed in range(12):
            rng = random.Random(seed)
            alphabet = bytes(rng.sample(range(256), rng.choice((2, 4, 16, 256))))
            payload = bytes(rng.choice(alphabet) for _ in range(rng.randrange(3000)))
            with self.subTest(seed=seed):
                reference = ref_encode(payload)
                self.assert_decoders_equal(reference, payload)
                self.assertEqual(lzta.repack(payload, lzta.decode(reference).recipe),
                                 reference)

    def test_random_decoder_agreement(self):
        for seed in range(20):
            rng = random.Random(1000 + seed)
            stored = H + bytes(rng.randrange(256) for _ in range(rng.randrange(64)))
            try:
                first = lzta.decode(stored).data
            except lzta.LztaError:
                first = None
            try:
                second = audit.decode_lzta(stored)
            except audit.AuditError:
                second = None
            with self.subTest(seed=seed):
                self.assertEqual(first, second)

    def test_repack_rejects_tampered_payload(self):
        payload = b"abcabcabc"
        recipe = lzta.decode(ref_encode(payload)).recipe
        with self.assertRaises(lzta.LztaError):
            lzta.repack(b"abcabcabX", recipe)


if __name__ == "__main__":
    unittest.main()

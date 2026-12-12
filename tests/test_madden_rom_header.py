import importlib.util
import hashlib
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "madden_rom_header", ROOT / "tools/madden_rom_header.py")
HEADER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = HEADER
SPEC.loader.exec_module(HEADER)
ROM = ROOT / "Madden Football 64 (USA).z64"
SYNTH_KAT = (0x9EBFE7F5, 0x1C9DA09C)


@unittest.skipUnless(ROM.is_file(), "requires verified retail ROM")
class MaddenRomHeaderTests(unittest.TestCase):
    def test_header_round_trips_as_semantic_fields(self):
        rom = ROM.read_bytes()
        original = rom[:64]
        source = HEADER.decode(original)
        encoded = HEADER.encode(source)
        self.assertEqual(encoded[:0x10] + encoded[0x18:],
                         original[:0x10] + original[0x18:])
        self.assertEqual(encoded[0x10:0x18], bytes(8))
        self.assertEqual(HEADER.compute_crcs(rom), (0x13836389, 0x265B3C76))
        rebuilt = bytearray(rom)
        rebuilt[:64] = encoded
        self.assertEqual(HEADER.apply_crcs(rebuilt, source),
                         (0x13836389, 0x265B3C76))
        self.assertEqual(rebuilt[:64], original)
        self.assertEqual(source["title"], "MADDEN 64")
        self.assertEqual(source["entry_point"], "0x80200400")
        self.assertEqual(source["media_format"], "N")
        self.assertEqual(source["game_code"], "8ME")

    def test_crc_pin_rejects_changed_checksum_region(self):
        rom = bytearray(ROM.read_bytes())
        source = HEADER.decode(bytes(rom[:64]))
        rom[0x2000] ^= 1
        with self.assertRaisesRegex(ValueError, "differs from pin"):
            HEADER.apply_crcs(rom, source)

    def test_invalid_title_is_rejected(self):
        source = HEADER.decode(ROM.read_bytes()[:64])
        source["title"] = "X" * 21
        with self.assertRaisesRegex(ValueError, "title"):
            HEADER.encode(source)


def _synthetic_rom() -> bytearray:
    output = bytearray()
    counter = 0
    while len(output) < HEADER.CHECKSUM_END:
        output += hashlib.sha256(counter.to_bytes(4, "big")).digest()
        counter += 1
    return output[:HEADER.CHECKSUM_END]


class SyntheticCrcTests(unittest.TestCase):
    """ROM-free checksum tests with a fixed independently recorded answer."""

    def setUp(self):
        import zlib
        self.rom = _synthetic_rom()
        self.saved_fingerprint = HEADER.CIC_6102_IPL3_CRC32
        HEADER.CIC_6102_IPL3_CRC32 = zlib.crc32(self.rom[0x40:0x1000])

    def tearDown(self):
        HEADER.CIC_6102_IPL3_CRC32 = self.saved_fingerprint

    def test_known_answer(self):
        self.assertEqual(HEADER.compute_crcs(self.rom), SYNTH_KAT)

    def test_payload_bit_flip_changes_crc(self):
        self.rom[0x80000] ^= 1
        self.assertNotEqual(HEADER.compute_crcs(self.rom), SYNTH_KAT)

    def test_detect_cic_label_and_rejection(self):
        self.assertEqual(HEADER.detect_cic(self.rom), "6102/7101")
        self.rom[0x100] ^= 1
        with self.assertRaisesRegex(ValueError, "unsupported IPL3"):
            HEADER.detect_cic(self.rom)
        with self.assertRaisesRegex(ValueError, "too small"):
            HEADER.detect_cic(bytes(0x1000))

    def test_apply_writes_header_and_checks_pin(self):
        got = HEADER.apply_crcs(self.rom, {})
        self.assertEqual(bytes(self.rom[0x10:0x18]).hex(),
                         f"{got[0]:08x}{got[1]:08x}")
        with self.assertRaisesRegex(ValueError, "differs from pin"):
            HEADER.apply_crcs(self.rom, {
                "crc_pin": {"crc1": "0x0", "crc2": "0x0"},
            })

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "audio_research"))
import audit  # noqa: E402

RECORDS = ROOT / "build/us/extracted_records/archive_07"


class AudioAuditTest(unittest.TestCase):
    def test_nibble_table_matches_resident_data(self):
        src = (ROOT / "src/data/resident/data.c").read_text()
        self.assertIn("D_80064A04[17] = { 0, 1, 2, 3, 4, 5, 6, 7, -8, -7, -6, -5, -4, -3, -2, -1, 0 }", src)

    @unittest.skipUnless(RECORDS.is_dir(), "retail records not extracted")
    def test_all_records_match_reference_decoder(self):
        r = audit.audit(RECORDS)
        self.assertEqual(r["count"], 237)
        self.assertEqual(r["failures"], [])
        for row in r["records"]:
            self.assertEqual(row["peak_over_gain15_safe"], 0, row["record"])
            if row["loop_offset"]:
                self.assertTrue(row["loop_frame_aligned"])
                self.assertEqual(row["loop_target_frame"], 1)
                self.assertLess(row["loop_seam_jump"], 2000)

    @unittest.skipUnless(RECORDS.is_dir(), "retail records not extracted")
    def test_byte_accounting_has_no_opaque_residue(self):
        import madden_audio as m
        derived = semantic = total = 0
        for p in sorted(RECORDS.iterdir()):
            if not p.is_file():
                continue
            b = p.read_bytes()
            s = m.decode(b)
            self.assertEqual(m.encode(s), b)
            total += len(b)
            derived += 2 + m.FRAME_SIZE  # size_low16 + all-zero frame 0
            semantic += 2 + len(s.frames) * m.FRAME_SIZE  # loop_offset + frames (flag bits derived)
        self.assertGreater(total, 0, "no audio records found")
        self.assertEqual(derived + semantic, total)


if __name__ == "__main__":
    unittest.main()

import importlib.util
import shutil
import sys
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def load_module(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    sys.modules[name] = module
    spec.loader.exec_module(module)
    return module


LAYOUT = load_module("madden_record_layout", ROOT / "tools/madden_record_layout.py")
AUDIT = load_module("audit_rom_layout_for_source_layout",
                    ROOT / "tools/audit_rom_layout.py")
ROM = ROOT / "Madden Football 64 (USA).z64"
MAIN = ROOT / "build/us/survey/main_segment.bin"


class SourceLayoutTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.layout = LAYOUT.load_layout()

    def test_source_inventory_and_bounds(self):
        self.assertEqual(len(self.layout.records), 1353)
        self.assertEqual(len(self.layout.archives), 15)
        self.assertEqual(sum(row.records for row in self.layout.archives), 1353)
        self.assertEqual(self.layout.archives[12].records, 0)
        self.assertEqual(self.layout.archives[12].start,
                         self.layout.archives[12].end)
        self.assertEqual(self.layout.tail_start, 0xBFE9D6)
        self.assertEqual(self.layout.tail_size, 998)

    def test_flag_inventory(self):
        lz = [row for row in self.layout.records if row.encoding == "lz-type-1"]
        flagged_raw = [row for row in self.layout.records
                       if row.encoding == "raw" and row.flagged]
        self.assertEqual(len(lz), 961)
        self.assertTrue(all(row.flagged for row in lz))
        self.assertEqual(len(flagged_raw), 105)

    def test_every_physical_map_row_is_enforced(self):
        with tempfile.TemporaryDirectory() as temporary:
            config = Path(temporary)
            for name in ("rom_files.tsv", "rom_map.tsv", "flagged_raw_records.tsv"):
                shutil.copyfile(ROOT / "config/us" / name, config / name)
            path = config / "rom_map.tsv"
            text = path.read_text()
            text = text.replace("resident_program\t0\t0", "wrong_kind\t0\t0", 1)
            path.write_text(text)
            with self.assertRaisesRegex(ValueError, "main physical rows disagree"):
                LAYOUT.load_layout(config)

    @unittest.skipUnless(ROM.is_file() and MAIN.is_file(), "requires verified ROM survey")
    def test_all_rows_and_generated_tables_equal_retail(self):
        rom = AUDIT.load_rom(ROM)
        retail_records, retail_archives = AUDIT.parse_records(rom, MAIN.read_bytes())
        self.assertEqual(len(retail_records), len(self.layout.records))
        for source, retail in zip(self.layout.records, retail_records):
            self.assertEqual(
                (source.archive, source.index, source.rom_start, source.rom_end,
                 source.stored_extent, source.logical_stored_size,
                 source.alignment_bytes, source.expanded_size, source.flagged,
                 source.encoding, source.kind),
                (retail.archive, retail.index, retail.rom_start, retail.rom_end,
                 retail.stored_size, retail.logical_stored_size,
                 retail.alignment_bytes, retail.expanded_size, retail.flagged,
                 retail.encoding, retail.kind),
            )
        self.assertEqual(
            [(row.index, row.start, row.end, row.table_size, row.records)
             for row in self.layout.archives],
            [(row["index"], row["start"], row["end"], row["table_size"], row["records"])
             for row in retail_archives],
        )
        for archive in self.layout.archives:
            table = LAYOUT.archive_table(self.layout, archive)
            self.assertEqual(table, rom[archive.start:archive.start + len(table)])


if __name__ == "__main__":
    unittest.main()

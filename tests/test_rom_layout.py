import importlib.util
import hashlib
import json
import struct
import subprocess
import sys
import tomllib
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "audit_rom_layout", ROOT / "tools/audit_rom_layout.py"
)
AUDIT = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = AUDIT
SPEC.loader.exec_module(AUDIT)
ROM = ROOT / "Madden Football 64 (USA).z64"
MAIN = ROOT / "build/us/survey/main_segment.bin"
LEDGER = ROOT / "config/us/rom_files.tsv"
MAP = ROOT / "config/us/rom_map.tsv"
PROGRESS = ROOT / "config/us/progress.toml"
OVERLAY1_FINDINGS = ROOT / "config/us/overlay1_boundary_findings.tsv"
OVERLAY4_FINDINGS = ROOT / "config/us/overlay4_boundary_findings.tsv"
RESIDENT_FINDINGS = ROOT / "config/us/resident_boundary_findings.tsv"
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"


@unittest.skipUnless(ROM.is_file() and MAIN.is_file(), "requires verified ROM survey")
class RomLayoutTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.audit = AUDIT.build_audit(AUDIT.load_rom(ROM), MAIN.read_bytes())

    def test_archive_inventory(self):
        summary = self.audit["summary"]
        self.assertEqual(summary["archive_slots"], 16)
        self.assertEqual(summary["main_archive_slots"], 15)
        self.assertEqual(summary["nonempty_archives"], 15)
        self.assertEqual(summary["main_nonempty_archives"], 14)
        self.assertEqual(summary["records"], 1357)
        self.assertEqual(summary["main_archive_records"], 1353)
        self.assertEqual(summary["logical_payload_bytes"], 12556507)
        self.assertEqual(summary["alignment_bytes"], 629)
        self.assertEqual(summary["tail_structure_bytes"], 998)
        self.assertEqual(summary["tail_archive_records"], 4)
        self.assertEqual(summary["padding_bytes"], 4676)

    def test_archive_region_is_gap_free(self):
        summary = self.audit["summary"]
        self.assertEqual(summary["main_archive_table_bytes"]
                         + summary["main_archive_payload_bytes"],
                         0xBFE9D6 - 0x12D0)
        self.assertEqual(sum(region["end"] - region["start"]
                             for region in self.audit["regions"]), 0xC00000)
        self.assertEqual(self.audit["regions"][-2], {
            "start": 0xBFE9D6, "end": 0xBFEDBC, "kind": "trailing_archive"})
        self.assertEqual(self.audit["regions"][-1], {
            "start": 0xBFEDBC, "end": 0xC00000, "kind": "unused_padding"})

    def test_every_record_has_a_physical_content_class(self):
        counts = self.audit["summary"]["counts_by_kind"]
        self.assertNotIn("structured_data", counts)
        self.assertNotIn("binary_record", counts)
        self.assertEqual(sum(counts.values()), 1357)
        self.assertEqual(counts["tail_zero_fill"], 2)
        self.assertEqual(counts["tail_rgba5551"], 1)
        self.assertEqual(counts["tail_i4"], 1)
        self.assertEqual(counts["texture"], 516)
        self.assertEqual(counts["graphics_auxiliary"], 214)
        self.assertEqual(counts["audio_stream"], 237)

    def test_whole_program_accounting(self):
        program = self.audit["summary"]["program"]
        self.assertEqual(program["code_bytes"], 1082496)
        self.assertEqual(program["initialized_data_bytes"], 155472)
        self.assertEqual(program["function_candidates"], 3756)
        self.assertEqual(program["code_bytes"] + program["initialized_data_bytes"],
                         1237968)

    def test_boot_loader_map_is_complete(self):
        loader = self.audit["summary"]["program"]["loader"]
        self.assertEqual(loader["code_bytes"], 644)
        self.assertEqual(loader["initialized_data_bytes"], 76)
        self.assertEqual(loader["function_candidates"], 5)
        rows = self.audit["loader_map"]
        self.assertEqual(rows[0]["start"], 0x1000)
        self.assertEqual(rows[-1]["end"], 0x12D0)
        self.assertEqual(sum(row["size"] for row in rows), 720)

    def test_committed_record_ledger_is_current(self):
        self.assertEqual(LEDGER.read_text(), AUDIT.records_tsv(self.audit))

    def test_physical_map_is_gap_free_and_current(self):
        rows = AUDIT.physical_map(self.audit)
        self.assertEqual(rows[0]["rom_start"], 0)
        self.assertEqual(rows[-1]["rom_end"], 0xC00000)
        self.assertEqual(sum(row["rom_end"] - row["rom_start"] for row in rows),
                         0xC00000)
        self.assertEqual(MAP.read_text(), AUDIT.physical_map_tsv(self.audit))

    def test_complete_32_bit_offset_namespace_is_accounted_for(self):
        summary = AUDIT.address_space_summary(self.audit)
        self.assertEqual(summary["offset_start"], 0)
        self.assertEqual(summary["offset_end_exclusive"], 0x100000000)
        self.assertEqual(summary["last_offset"], 0xFFFFFFFF)
        self.assertEqual(summary["cartridge_end_exclusive"], 0xC00000)
        self.assertEqual(summary["cartridge_bytes"] +
                         summary["outside_cartridge_bytes"], 0x100000000)

    def test_public_inventory_totals_are_current(self):
        inventory = tomllib.loads(PROGRESS.read_text())["inventory"]
        summary = self.audit["summary"]
        mappings = {
            "audio": "audio_stream",
            "jpeg": "jpeg_image",
            "texture": "texture",
            "model": "tnmf_model",
            "animation": "tmot_animation",
            "sprite": "tspr_sprite",
            "graphics_auxiliary": "graphics_auxiliary",
            "gameplay_table": "gameplay_table",
            "roster_database": "roster_database",
        }
        self.assertEqual(inventory["rom_size"], self.audit["rom_size"])
        self.assertEqual(inventory["records"], summary["records"])
        for public_name, audit_name in mappings.items():
            self.assertEqual(inventory[f"{public_name}_records"],
                             summary["counts_by_kind"][audit_name])
            self.assertEqual(inventory[f"{public_name}_bytes"],
                             summary["stored_bytes_by_kind"][audit_name])

    def test_boot_lz_decoder_reproduces_main_image(self):
        rom = AUDIT.load_rom(ROM)
        first = self.audit["records"][0]
        decoded = AUDIT.decode_lzta(rom[first["rom_start"]:first["rom_end"]])
        main = MAIN.read_bytes()
        self.assertEqual(decoded[0x40:], main[0x40:])
        self.assertEqual(decoded[:0x40], bytes(0x40))

    def test_expanded_record_manifest_is_complete_and_current(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        self.assertEqual(manifest["format"], "madden64-expanded-records/v2")
        self.assertEqual(manifest["rom_sha256"], AUDIT.ROM_SHA256)
        self.assertEqual(manifest["records"], 1353)
        self.assertEqual(manifest["logical_stored_bytes"], 12555560)
        self.assertEqual(manifest["expanded_bytes"], 14918923)
        self.assertEqual(len(manifest["entries"]), 1353)

        expected_keys = {
            (record["archive"], record["index"])
            for record in self.audit["records"]
        }
        actual_keys = set()
        compressed = 0
        for entry in manifest["entries"]:
            key = (entry["archive"], entry["index"])
            self.assertNotIn(key, actual_keys)
            actual_keys.add(key)
            payload = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            self.assertEqual(len(payload), entry["expanded_size"])
            self.assertEqual(hashlib.sha256(payload).hexdigest(),
                             entry["expanded_sha256"])
            if entry["encoding"] == "lz-type-1":
                compressed += 1
                self.assertIsInstance(entry["recipe"], str)
                self.assertTrue((EXPANDED_RECORDS / entry["recipe"]).is_file())
            else:
                self.assertEqual(entry["encoding"], "raw")
                self.assertIsNone(entry["recipe"])
        self.assertEqual(actual_keys, expected_keys)
        self.assertEqual(compressed, 961)

    def test_overlay_composite_preserves_resident_and_overlay_addresses(self):
        subprocess.run(
            [sys.executable, str(ROOT / "tools/make_overlay_images.py")],
            cwd=ROOT,
            check=True,
        )
        image = (ROOT / "build/us/audit/overlay_5_composite.z64").read_bytes()
        payload = (
            ROOT
            / "build/us/extracted_records/archive_00/record_0005.overlay-data.bin"
        ).read_bytes()
        overlay_offset = 0x1000 + 0x800C5F48 - 0x80000400
        self.assertEqual(struct.unpack_from(">I", image, 8)[0], 0x80000400)
        self.assertEqual(image[0x1000:0x1040], MAIN.read_bytes()[:0x40])
        self.assertEqual(
            image[overlay_offset:overlay_offset + len(payload)], payload
        )
        canonical = (ROOT / "config/us/matching_overlay5_kmc_units.tsv")
        generated = (ROOT / "build/us/matching_overlay5_kmc_composite.tsv")
        canonical_row = canonical.read_text().splitlines()[1].split("\t")
        generated_row = generated.read_text().splitlines()[1].split("\t")
        self.assertEqual(
            int(generated_row[0], 0),
            int(canonical_row[0], 0) + 0x800C5F48 - 0x80000400,
        )
        self.assertEqual(generated_row[1:], canonical_row[1:])

    def test_overlay1_boundary_findings_are_well_formed(self):
        lines = OVERLAY1_FINDINGS.read_text().splitlines()
        self.assertEqual(lines[0], "address\tkind\tfunction\tdetail")
        self.assertEqual(len(lines) - 1, 898)
        allowed_kinds = {
            "branch_outside", "branch_to_entry", "confirmed_start", "cross_branch",
            "falls_through", "in_text_data", "interior_alias", "junk_start",
            "late_start", "merged_false_fragment", "rejected_start",
            "shared_epilogue", "shifted_duplicate", "start_in_delay_slot",
            "stray_words", "uncatalogued_head",
        }
        for line in lines[1:]:
            address, kind, _function, detail = line.split("\t", 3)
            self.assertGreaterEqual(int(address, 16), 0x80090004)
            self.assertLess(int(address, 16), 0x800C75EC)
            self.assertIn(kind, allowed_kinds)
            self.assertTrue(detail)

    def test_resident_rsp_region_is_not_catalogued_as_cpu_functions(self):
        lines = RESIDENT_FINDINGS.read_text().splitlines()
        self.assertEqual(lines[0], "address\tkind\tfunction\tdetail")
        self.assertEqual(len(lines) - 1, 12)
        self.assertIn("0x38C4-byte resident RSP microcode/data region", lines[1])
        fields = [line.split("\t", 3) for line in lines[1:]]
        self.assertEqual(fields[1][:3],
                         ["0x80050EA8", "rsp_text", "rspbootTextStart"])
        self.assertEqual(fields[2][:3],
                         ["0x80050F78", "rsp_text", "gspF3DEX_fifoTextStart"])
        self.assertFalse(any(
            function["vram"] in (0x80050ED8, 0x80050EF0)
            for function in tomllib.loads(
                (ROOT / "config/us/functions_resident.toml").read_text()
            )["section"][0]["functions"]
        ))

    def test_overlay4_boundary_findings_are_well_formed(self):
        lines = OVERLAY4_FINDINGS.read_text().splitlines()
        self.assertEqual(lines[0], "address\tkind\tfunction\tdetail")
        self.assertEqual(len(lines) - 1, 343)
        allowed_kinds = {
            "branch_outside", "branch_to_entry", "cross_branch",
            "confirmed_start", "falls_through", "in_text_data",
            "interior_alias", "internal_branch", "junk_start", "late_start",
            "merged_false_fragment", "rejected_start", "shared_epilogue",
            "start_in_delay_slot", "stray_words", "uncatalogued_head",
        }
        for line in lines[1:]:
            address, kind, _function, detail = line.split("\t", 3)
            self.assertGreaterEqual(int(address, 16), 0x800C77E8)
            self.assertLess(int(address, 16), 0x800E7E60)
            self.assertIn(kind, allowed_kinds)
            self.assertTrue(detail)


if __name__ == "__main__":
    unittest.main()

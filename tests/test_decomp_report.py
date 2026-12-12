import importlib.util
import json
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "generate_decomp_report", ROOT / "tools/generate_decomp_report.py"
)
REPORT = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(REPORT)


class DecompReportTests(unittest.TestCase):
    def test_instruction_emitting_inline_assembly_receives_no_c_credit(self):
        self.assertTrue(REPORT.contains_instruction_asm(
            "src/code/vector_fixed_scale.c"
        ))
        self.assertTrue(REPORT.contains_instruction_asm(
            "src/code/matrix_stack_transform_point.c"
        ))

    def test_assembly_escape_patterns_are_rejected(self):
        self.assertTrue(REPORT.AMBIGUOUS_ASM.search(
            '__asm__("" ".word 0");'
        ))
        self.assertTrue(REPORT.AMBIGUOUS_ASM.search(
            '__asm__(OPCODE);'
        ))
        self.assertTrue(REPORT.ASSEMBLY_SOURCE_ESCAPE.search(
            '#include "handwritten.s"'
        ))
        self.assertTrue(REPORT.ASSEMBLY_SOURCE_ESCAPE.search(
            '__attribute__((naked)) void function(void);'
        ))

    def test_original_inline_asm_is_separate_from_ordinary_c(self):
        # fixmul.h users never count as ordinary C, even without an asm comment.
        self.assertTrue(REPORT.includes_original_inline_asm(
            "src/code/display_frame_update.c"
        ))
        self.assertTrue(REPORT.contains_instruction_asm(
            "src/code/display_frame_update.c"
        ))
        self.assertTrue(REPORT.is_original_inline_asm(
            "src/code/display_frame_update.c", "-O2"
        ))
        # Register pinning or extra asm statements stay assembly-assisted.
        self.assertFalse(REPORT.is_original_inline_asm(
            "src/overlays/overlay1/object_list_reposition.c", "-O2"
        ))
        self.assertTrue(REPORT.is_original_inline_asm(
            "src/overlays/overlay4/func_800D6314.c", "-O2"
        ))
        # Genuine shared volatile (D_8008A5B4 via frame_delta.h) does not demote a unit.
        self.assertTrue(REPORT.is_original_inline_asm(
            "src/overlays/overlay1/func_800C4090.c", "-O2"
        ))

    def test_function_specific_normalizers_receive_no_c_credit(self):
        self.assertTrue(REPORT.uses_function_specific_normalizer(
            "--normalizer-enable-KMC-RECORD-MATRIX-CLEAR -O2"
        ))
        self.assertTrue(REPORT.uses_function_specific_normalizer(
            "--normalizer-enable-KMC-MENU-RESOURCE-STATE -O2"
        ))
        self.assertFalse(REPORT.uses_function_specific_normalizer(
            "--normalizer-enable-FP32-PAIR "
            "--normalizer-enable-KMC-ABS-SYM-PAIR "
            "--normalizer-enable-KMC-LID-PAIR "
            "--normalizer-enable-KMC-FP-PAIR-WORDS "
            "--normalizer-enable-KMC-LID-ALIGN4 -O2"
        ))

    def test_report_totals_match_reviewed_manifests(self):
        report = REPORT.build_report()
        totals = report["measures"]
        self.assertEqual(report["version"], 2)
        self.assertEqual(totals["total_code"], "1082496")
        self.assertEqual(totals["matched_code"], "1082496")
        self.assertEqual(totals["total_data"], "155472")
        self.assertEqual(totals["matched_data"], "155472")
        self.assertEqual(totals["total_functions"], 3205)
        self.assertEqual(totals["matched_functions"], 3205)
        categories = {item["id"]: item["measures"] for item in report["categories"]}
        self.assertEqual(set(categories), {
            "code", "assembly_reference", "assembly_assisted_reference",
            "sdk_boot_asm", "original_inline_asm", "linked_structure", "program_data",
        })
        self.assertEqual(categories["code"]["total_code"], "1082496")
        self.assertEqual(categories["code"]["matched_code"], "984300")
        self.assertEqual(categories["code"]["total_functions"], 3205)
        self.assertEqual(categories["code"]["matched_functions"], 3103)
        self.assertEqual(categories["assembly_reference"]["matched_code"], "19192")
        self.assertEqual(categories["assembly_assisted_reference"]["matched_code"], "0")
        self.assertEqual(categories["original_inline_asm"]["matched_code"], "72148")
        self.assertEqual(categories["original_inline_asm"]["matched_functions"], 73)
        self.assertEqual(categories["sdk_boot_asm"]["matched_code"], "4604")
        self.assertEqual(categories["sdk_boot_asm"]["matched_functions"], 29)
        self.assertEqual(categories["linked_structure"]["matched_code"], "6856")
        self.assertEqual(categories["program_data"]["total_code"], "0")
        self.assertEqual(categories["program_data"]["matched_code"], "0")
        self.assertEqual(categories["program_data"]["total_data"], "155472")
        self.assertEqual(categories["program_data"]["matched_data"], "155472")
        self.assertLessEqual(sum(int(unit["measures"]["total_code"])
                                 for unit in report["units"]), 1082496)
        self.assertEqual(sum(unit["measures"]["total_functions"]
                                 for unit in report["units"]), 3205)
        self.assertEqual(len(report["units"]), 3205)
        self.assertEqual(sum(unit["metadata"]["complete"]
                                 for unit in report["units"]), 3205)
        self.assertEqual(sum(unit["metadata"]["ordinary_c"]
                                 for unit in report["units"]), 3103)
        partial_units = {
            unit["name"]: (
                int(unit["measures"]["matched_code"]),
                int(unit["measures"]["total_code"]),
            )
            for unit in report["units"]
            if 0 < int(unit["measures"]["matched_code"])
            < int(unit["measures"]["total_code"])
        }
        self.assertEqual(partial_units, {})
        self.assertTrue(all(len(unit["functions"]) == 1
                            for unit in report["units"]))
        self.assertTrue(all("unmatched" not in unit["name"]
                            for unit in report["units"]))
        self.assertTrue(any(unit["metadata"]["complete"]
                            for unit in report["units"]))
        self.assertTrue(all(unit["metadata"]["complete"]
                            for unit in report["units"]))
        self.assertTrue(all(
            unit["metadata"]["source_path"].endswith(".c")
            for unit in report["units"]
            if unit["metadata"]["ordinary_c"]
        ))

    def test_cli_writes_valid_json(self):
        report = REPORT.build_report()
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "report.json"
            path.write_text(json.dumps(report))
            self.assertEqual(json.loads(path.read_text())["version"], 2)

    def test_decomphub_report_preserves_independent_scopes(self):
        report = REPORT.build_decomphub_report(REPORT.build_report())
        tracks = {track["id"]: track for track in report["tracks"]}
        self.assertEqual(report["format"], "decomphub.progress/v1")
        self.assertEqual(tracks["whole-program-code"]["measurement"], {
            "kind": "ratio", "completed": 1082496, "total": 1082496,
            "unit": "bytes",
        })
        self.assertEqual(tracks["ipl3-boot-code"]["measurement"], {
            "kind": "ratio", "completed": 4032, "total": 4032,
            "unit": "bytes",
        })
        self.assertEqual(tracks["matching-code"]["measurement"], {
            "kind": "ratio", "completed": 984300, "total": 1082496,
            "unit": "bytes",
        })
        self.assertEqual(tracks["initialized-data"]["measurement"], {
            "kind": "ratio", "completed": 155472, "total": 155472,
            "unit": "bytes",
        })
        self.assertEqual(tracks["matching-functions"]["measurement"], {
            "kind": "ratio", "completed": 3103, "total": 3205,
            "unit": "functions",
        })
        self.assertEqual(tracks["matching-functions"]["label"],
                         "Ordinary-C-only decompiled functions")
        self.assertIn("excludes the exact original-inline-asm",
                      tracks["matching-functions"]["scope"])
        self.assertEqual(tracks["assembly-reference"]["measurement"], {
            "kind": "ratio", "completed": 19192, "total": 1082496,
            "unit": "bytes",
        })
        self.assertEqual(tracks["assembly-assisted-reference"]["measurement"], {
            "kind": "ratio", "completed": 0, "total": 1082496,
            "unit": "bytes",
        })
        self.assertEqual(tracks["proven-handwritten-assembly"]["measurement"], {
            "kind": "ratio", "completed": 19176, "total": 1082496,
            "unit": "bytes",
        })
        self.assertEqual(tracks["linked-structure"]["measurement"], {
            "kind": "ratio", "completed": 6856, "total": 1082496,
            "unit": "bytes",
        })
        self.assertEqual(tracks["archive-payload-extraction"]["measurement"], {
            "kind": "ratio", "completed": 14921771, "total": 14921771,
            "unit": "bytes",
        })
        self.assertEqual(tracks["original-inline-asm-functions"]["measurement"], {
            "kind": "ratio", "completed": 73, "total": 3205,
            "unit": "functions",
        })
        self.assertEqual(tracks["original-inline-asm-code"]["measurement"], {
            "kind": "ratio", "completed": 72148, "total": 1082496,
            "unit": "bytes",
        })
        self.assertEqual(tracks["decompiled-functions-combined"]["measurement"], {
            "kind": "ratio", "completed": 3176, "total": 3205,
            "unit": "functions",
        })
        self.assertEqual(tracks["sdk-boot-assembly-functions"]["measurement"], {
            "kind": "ratio", "completed": 29, "total": 3205,
            "unit": "functions",
        })
        self.assertEqual(tracks["exact-functions-all-classes"]["measurement"], {
            "kind": "ratio", "completed": 3205, "total": 3205,
            "unit": "functions",
        })
        self.assertEqual(tracks["asset-reconstruction"]["measurement"], {
            "kind": "ratio", "completed": 13684523, "total": 13684523,
            "unit": "bytes",
        })
        self.assertEqual(tracks["authored-asset-content"]["measurement"], {
            "kind": "ratio", "completed": 13519868, "total": 13519868,
            "unit": "bytes",
        })
        self.assertEqual(tracks["derived-asset-structure"]["measurement"], {
            "kind": "ratio", "completed": 159845, "total": 159845,
            "unit": "bytes",
        })
        self.assertEqual(tracks["non-source-asset-residue"]["measurement"], {
            "kind": "ratio", "completed": 4810, "total": 4810,
            "unit": "bytes",
        })
        self.assertEqual(tracks["asset-byte-accounting"]["measurement"], {
            "kind": "ratio", "completed": 13684523, "total": 13684523,
            "unit": "bytes",
        })
        self.assertEqual(tracks["source-lz-serialization"]["measurement"], {
            "kind": "ratio", "completed": 965, "total": 965,
            "unit": "streams",
        })
        self.assertNotIn("overall", tracks)


if __name__ == "__main__":
    unittest.main()

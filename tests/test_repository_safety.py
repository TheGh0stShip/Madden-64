from pathlib import Path
import re
import subprocess
import unittest


ROOT = Path(__file__).resolve().parents[1]


def git_command(*args: str) -> list[str]:
    private_dir = ROOT / ".git-data"
    if private_dir.is_dir():
        return ["git", f"--git-dir={private_dir}", f"--work-tree={ROOT}", *args]
    return ["git", *args]


class RepositorySafetyTests(unittest.TestCase):
    def test_private_instruction_file_is_ignored(self) -> None:
        name = "AG" + "ENTS.md"
        result = subprocess.run(
            git_command("check-ignore", "-q", name), cwd=ROOT, check=False
        )
        self.assertEqual(result.returncode, 0)

    def test_tracked_files_contain_no_tool_metadata(self) -> None:
        blocked = (
            "ch" + "atgpt",
            "cl" + "aude",
            "anth" + "ropic",
            "co" + "dex",
            "l" + "lm",
        )
        tracked = subprocess.run(
            git_command("ls-files", "-z"), cwd=ROOT, check=True, capture_output=True
        ).stdout.split(b"\0")
        pattern = re.compile(r"\b(?:" + "|".join(blocked) + r")\b")
        violations = []
        for raw_name in tracked:
            if not raw_name:
                continue
            path = ROOT / raw_name.decode()
            lowered_name = path.name.lower()
            if lowered_name == ("ag" + "ents.md").lower():
                violations.append(str(path.relative_to(ROOT)))
                continue
            try:
                text = path.read_text(encoding="utf-8").lower()
            except (UnicodeDecodeError, OSError):
                continue
            if pattern.search(text):
                violations.append(str(path.relative_to(ROOT)))
        self.assertEqual(violations, [])

    def test_rom_derived_outputs_are_ignored(self) -> None:
        for name in (
            "build/us/main_unpacked.z64",
            "build/us/madden64.z64",
            "build/us/survey/main_segment.bin",
            "baseroms/example.z64",
            "Madden Football 64 (USA).z64",
        ):
            result = subprocess.run(
                git_command("check-ignore", "-q", "--no-index", name),
                cwd=ROOT,
                check=False,
            )
            self.assertEqual(result.returncode, 0, name)

    def test_no_rom_derived_files_are_tracked(self) -> None:
        tracked = subprocess.run(
            git_command("ls-files", "-z"), cwd=ROOT, check=True, capture_output=True
        ).stdout.decode().split("\0")
        bad = [
            name for name in tracked
            if name and (name.startswith(("build/", "baseroms/"))
                         or name.lower().endswith((".z64", ".n64", ".v64")))
        ]
        self.assertEqual(bad, [])


if __name__ == "__main__":
    unittest.main()

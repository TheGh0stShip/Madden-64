from __future__ import annotations

import hashlib
import os
import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
N64DK_ROOT = Path(os.environ.get("N64DK_ROOT", ROOT.parent / "n64-decomp-kit"))
N64DK_PYTHON = N64DK_ROOT / ".venv/bin/python"
EXPECTED_SHA256 = "61e88238552c356c23d19409fe5570ee6910419586bc6fc740f638f761adc46e"


class Ipl3Tests(unittest.TestCase):
    def test_source_rebuild(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            output = Path(temporary) / "ipl3.bin"
            subprocess.run(
                [str(N64DK_PYTHON), str(ROOT / "tools/build_ipl3.py"),
                 str(output)],
                cwd=ROOT,
                env={**os.environ, "PYTHONPATH": str(N64DK_ROOT)},
                check=True,
                capture_output=True,
                text=True,
            )
            result = output.read_bytes()
            self.assertEqual(len(result), 0xFC0)
            self.assertEqual(hashlib.sha256(result).hexdigest(), EXPECTED_SHA256)


if __name__ == "__main__":
    unittest.main()

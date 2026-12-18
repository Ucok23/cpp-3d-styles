"""Compiler selection and the studies that do not implement --control."""

import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SKILL = ROOT / "skills/code-to-video-cpp"
TOOL = ROOT / "tools/cxx"


def run(args, env=None):
    return subprocess.run(args, cwd=ROOT, env=env, text=True, capture_output=True)


class CompilerDriver(unittest.TestCase):
    def test_cxx_respects_override_and_prefers_clang(self):
        env = os.environ.copy()
        env["CXX"] = "g++"
        chosen = run([sys.executable, TOOL, "-v"], env)
        self.assertEqual(chosen.returncode, 0, chosen.stderr)
        self.assertIn("gcc", chosen.stderr.lower())
        env.pop("CXX", None)
        preferred = run([sys.executable, TOOL, "-v"], env)
        self.assertEqual(preferred.returncode, 0, preferred.stderr)
        if sys.platform == "darwin":
            return
        self.assertIn("clang", preferred.stderr.lower())

    def test_linux_rewrites_mcpu_and_refuses_frameworks(self):
        if sys.platform == "darwin":
            self.skipTest("macOS keeps the original flags, including frameworks")
        env = os.environ.copy()
        env["CXX"] = "g++"
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp) / "empty.o"
            built = run(
                [sys.executable, TOOL, "-std=c++20", "-mcpu=native", "-c", "-x", "c++", "/dev/null", "-o", str(out)],
                env,
            )
            self.assertEqual(built.returncode, 0, built.stderr)
            self.assertTrue(out.is_file())
        refused = run(
            [sys.executable, TOOL, "-framework", "CoreGraphics", "main.cpp"],
            env,
        )
        self.assertNotEqual(refused.returncode, 0)
        self.assertIn("macOS", refused.stderr)
        self.assertIn("Linux", refused.stderr)
        env["CXX"] = "clang++"
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "narrow.cpp"
            src.write_text("int main(){double x=1.25; float a[]={x}; return a[0]==0;}\n")
            out = Path(tmp) / "narrow.o"
            narrowed = run(
                [sys.executable, TOOL, "-std=c++20", "-c", str(src), "-o", str(out)],
                env,
            )
            self.assertEqual(narrowed.returncode, 0, narrowed.stderr)


class ControlFlag(unittest.TestCase):
    def test_studies_1_to_500_accept_control_and_503_does_not(self):
        shared = run([sys.executable, SKILL / "library/print_study.py", "--help"])
        self.assertEqual(shared.returncode, 0, shared.stderr)
        self.assertIn("--control", shared.stdout)
        self.assertIn("STUDY_CONTROL", shared.stdout)
        later = run(
            [sys.executable, SKILL / "library/source/126c/tools/print_study.py", "126c", "--control"]
        )
        self.assertNotEqual(later.returncode, 0)
        self.assertIn("1-500", later.stderr)


if __name__ == "__main__":
    unittest.main()

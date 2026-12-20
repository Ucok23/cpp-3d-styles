"""Exercise the cut, render ranges and public guide without fetching media or building C++."""
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT / "films/sora-in-cpp"
sys.path.insert(0, str(PROJECT / "tools"))
try:
    import film
    import extend
finally:
    sys.path.pop(0)

ORDER = "coffee train paris candle cliffs mammoths suv tokyo treadmill".split()


class SoraInCpp(unittest.TestCase):
    def test_final_cut(self):
        self.assertEqual(film.FPS, 30)
        self.assertEqual(film.EDIT["cut"], ORDER)
        self.assertEqual(list(film.SHOTS), ORDER + ["tokyo-wide"])
        self.assertEqual(len(film.EDIT["shots"]), 10)
        self.assertEqual(len({s["file"] for s in film.SHOTS.values()}), 10)
        self.assertEqual(sum(s["frames"] for s in film.CUT), 1350)
        self.assertEqual(film.SCORES, ("the-weight-of-water", "silent"))
        self.assertTrue((PROJECT / "music" / (film.SCORES[0] + ".cjs")).is_file())
        for key, s in film.SHOTS.items():
            with self.subTest(shot=key):
                self.assertEqual(s["frames"], 150)
                self.assertLessEqual(s["source_first"], s["start"])
                self.assertLessEqual(s["start"] + 149, s["source_last"])
                self.assertRegex(s["raw_sha256"], r"^[a-f0-9]{64}$")
                self.assertRegex(s["sha256"], r"^[a-f0-9]{64}$")
                self.assertIn(str(s["start"] + s["poster"]), film.command(s, s["poster"]))
                for invalid in (-1, 150):
                    with self.assertRaises(ValueError):
                        film.command(s, invalid)
                for name in ("build.sh", "render.sh", "frame.jpg", "README.md"):
                    self.assertTrue((film.folder(s) / name).is_file(), (key, name))

    def test_ranges_are_contiguous(self):
        lengths = [450, 256, 600, 256, 256, 150, 600, 1799, 599, 1098]
        for key, length in zip(ORDER + ["tokyo-wide"], lengths):
            with self.subTest(shot=key):
                first, last = extend.limits(key)
                self.assertEqual(last - first + 1, length)
                cursor = first
                for shot, offset, count in extend.batches(key, first, length):
                    self.assertEqual(cursor, offset)
                    self.assertGreater(count, 0)
                    self.assertLessEqual(count, shot.get("max_batch", length))
                    for k in ("width", "height", "format"):
                        self.assertEqual(shot[k], film.SHOTS[key][k])
                    cursor += count
                self.assertEqual(cursor, last + 1)
                for start, count in ((first - 1, 1), (first, 0), (last, 2)):
                    with self.assertRaises(ValueError):
                        list(extend.batches(key, start, count))
        cut = [(s["id"], start, n) for s, start, n in extend.batches("tokyo", 1096, 5)]
        self.assertEqual(cut, [("tokyo-wide", 1096, 2), ("tokyo", 1098, 3)])

    def test_guides_and_downloads(self):
        self.assertEqual((PROJECT / "LICENSE").read_bytes(), (ROOT / "LICENSE").read_bytes())
        guide = (PROJECT / "README.md").read_text(encoding="utf-8")
        clips = re.findall(r"/releases/download/[^/]+/([^)]+\.mp4)\)", guide)
        self.assertEqual(clips, ["sora-in-cpp.mp4", *[s["file"] for s in film.SHOTS.values()]])
        for s in film.SHOTS.values():
            self.assertIn(f'shots/{s["id"]}/frame.jpg', guide)
            self.assertIn(f'frames {s["start"]}–{s["start"] + s["frames"] - 1}', guide)
        for page in PROJECT.rglob("*.md"):
            for link in re.findall(r'\]\(([^)]+)\)|src="([^"]+)"', page.read_text(encoding="utf-8")):
                path = (link[0] or link[1]).split("#")[0]
                if path and "://" not in path:
                    self.assertTrue((page.parent / path).is_file(), (page, path))

    def test_cli_lists_and_guards(self):
        for script in ("film", "extend"):
            cli = [sys.executable, "-B", PROJECT / "tools" / (script + ".py")]
            result = subprocess.check_output(cli + ["--list"], cwd=ROOT, text=True)
            self.assertEqual([row.split()[0] for row in result.splitlines()], list(film.SHOTS))
        invalid = subprocess.run(cli + ["mammoths", "--start", "149", "--count", "2"],
                                 cwd=ROOT, text=True, capture_output=True)
        self.assertNotEqual(invalid.returncode, 0)
        self.assertIn("150–299", invalid.stderr)


if __name__ == "__main__":
    unittest.main()

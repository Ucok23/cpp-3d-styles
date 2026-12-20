#!/usr/bin/env python3
"""Pair a local reference and a C++ clip. No downloads or source footage included."""
import argparse
from fractions import Fraction
import json
from pathlib import Path
import subprocess
import tempfile

from film import FPS, SHOTS, folder, inspect


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("shot", choices=SHOTS)
    p.add_argument("reference", type=Path, help="full 30 fps original, beginning at frame 0")
    p.add_argument("output", type=Path, help="a new MP4 filename")
    p.add_argument("--clip", type=Path, help="use an existing C++ release clip")
    a = p.parse_args()
    shot = SHOTS[a.shot]
    clip = (a.clip or folder(shot) / "final.mp4").resolve()
    original, output = a.reference.resolve(), a.output.resolve()
    w, h, n = shot["width"], shot["height"], shot["frames"]
    if not original.is_file():
        p.error("Supply a local reference file.")
    if output.suffix.lower() != ".mp4" or output.exists():
        p.error("Choose an unused .mp4 path.")
    inspect(clip, w, h, n)
    meta = json.loads(subprocess.check_output([
        "ffprobe", "-v", "error", "-select_streams", "v:0", "-show_streams", "-of", "json", original
    ]))
    if not meta["streams"]:
        p.error("The reference has no video stream.")
    v = meta["streams"][0]
    if (v["width"], v["height"], Fraction(v["avg_frame_rate"])) != (w, h, FPS):
        p.error(f"Expected the complete {w} × {h}, {FPS} fps reference.")
    if "nb_frames" in v and int(v["nb_frames"]) < shot["start"] + n:
        p.error("The reference ends before this shot does.")
    output.parent.mkdir(parents=True, exist_ok=True)
    layout = (f"[0:v]trim=end_frame={n},settb=1/{FPS},setpts=N,setsar=1[left];"
              f"[1:v]settb=1/{FPS},setpts=N,setsar=1[right];"
              "[left][right]hstack=inputs=2:shortest=1[pair]")
    with tempfile.TemporaryDirectory(dir=output.parent) as d:
        tmp = Path(d) / "pair.mp4"
        subprocess.run([
            "ffmpeg", "-v", "error", "-xerror", "-nostdin",
            "-ss", f"{shot['start'] / FPS:.9f}", "-i", original, "-i", clip,
            "-filter_complex", layout, "-map", "[pair]", "-map_metadata", "-1", "-map_chapters", "-1",
            "-an", "-c:v", "libx264", "-preset", "fast", "-crf", "15",
            "-pix_fmt", "yuv420p", "-movflags", "+faststart", tmp
        ], check=True)
        inspect(tmp, w * 2, h, n)
        tmp.replace(output)
    print(output)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, FileNotFoundError, subprocess.CalledProcessError) as error:
        raise SystemExit(str(error)) from error

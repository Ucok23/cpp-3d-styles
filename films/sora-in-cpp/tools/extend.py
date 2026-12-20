#!/usr/bin/env python3
"""Render a longer silent excerpt on the original 30 fps clock, using the final C++ code."""
import argparse
from pathlib import Path
import subprocess
import tempfile

from film import FPS, OUT, SHOTS, folder, inspect


def sources(key):
    if key == "tokyo":
        return [SHOTS["tokyo-wide"], SHOTS["tokyo"]]
    return [SHOTS[key]]


def limits(key):
    shots = sources(key)
    return shots[0]["source_first"], shots[-1]["source_last"]


def batches(key, start, count):
    """Split at camera cuts and at the native executables' per-process limits."""
    low, high = limits(key)
    end = start + count
    if start < low or count < 1 or end > high + 1:
        raise ValueError(f"Choose a positive range within source frames {low}–{high}")
    for shot in sources(key):
        first = max(start, shot["source_first"])
        stop = min(end, shot["source_last"] + 1)
        while first < stop:
            n = min(stop - first, shot.get("max_batch", count))
            yield shot, first, n
            first += n


def render(key, start, count, output):
    jobs = list(batches(key, start, count))
    if output.suffix.lower() != ".mp4" or output.exists():
        raise ValueError("Choose an unused .mp4 path")
    w, h, fmt = (SHOTS[key][k] for k in ("width", "height", "format"))
    for name in dict.fromkeys(s["id"] for s, _, _ in jobs):
        subprocess.run(["./build.sh"], cwd=folder(SHOTS[name]), check=True)
    scale = "scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p"
    if fmt == "gray":
        scale = "scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p,lutyuv=u=128:v=128"
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as tmp:
        dest = Path(tmp) / "excerpt.mp4"
        cmd = [
            "ffmpeg", "-v", "error", "-xerror", "-nostdin", "-f", "rawvideo", "-pixel_format", fmt,
            "-video_size", f"{w}x{h}", "-framerate", str(FPS), "-i", "pipe:0", "-an",
            "-filter_threads", "1", "-vf", scale + ",setsar=1", "-c:v", "libx264",
            "-threads", "2", "-preset", "veryfast", "-crf", "15", "-g", "60", "-colorspace",
            "bt709", "-color_primaries", "bt709", "-color_trc", "bt709", "-movflags", "+faststart", dest,
        ]
        with subprocess.Popen(cmd, stdin=subprocess.PIPE) as encoder:
            with encoder.stdin:
                for shot, first, n in jobs:
                    print(f"{shot['id']} · {first}–{first + n - 1}", flush=True)
                    args = [a.format(first=first, count=n) for a in shot["command"]]
                    subprocess.run(args, cwd=folder(shot), stdout=encoder.stdin, check=True)
            if encoder.wait():
                raise RuntimeError("FFmpeg could not encode this range")
        inspect(dest, w, h, count)
        dest.replace(output)
    print(output)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("shot", choices=SHOTS, nargs="?")
    p.add_argument("--list", action="store_true", help="show the available ranges")
    p.add_argument("--start", type=int, help="absolute source frame, default first available")
    p.add_argument("--count", type=int, help="number of frames, default through the end")
    p.add_argument("--output", type=Path, help="a new MP4 filename")
    a = p.parse_args()
    if a.list:
        if any(v is not None for v in (a.shot, a.start, a.count, a.output)):
            p.error("Use --list alone")
        for key in SHOTS:
            low, high = limits(key)
            print(f"{key:12} {low:4}–{high:<4}   {(high - low + 1) / FPS:6.2f} s")
        return
    if not a.shot:
        p.error("Choose a shot or use --list")
    low, high = limits(a.shot)
    start = low if a.start is None else a.start
    count = high + 1 - start if a.count is None else a.count
    path = a.output or OUT / f"{a.shot}-{start:04d}-{start + count - 1:04d}.mp4"
    render(a.shot, start, count, path)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, RuntimeError, OSError, subprocess.CalledProcessError) as error:
        raise SystemExit(str(error)) from error

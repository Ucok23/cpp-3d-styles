#!/usr/bin/env python3
"""List, preview and assemble the nine C++ shots and the alternate Tokyo walk."""
import argparse
import hashlib
import json
import subprocess
import tempfile
from fractions import Fraction
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EDIT = json.loads((ROOT / "shots.json").read_text(encoding="utf-8"))
FPS = EDIT["fps"]
SHOTS = {shot["id"]: shot for shot in EDIT["shots"]}
CUT = [SHOTS[key] for key in EDIT["cut"]]
SCORES = ("the-weight-of-water", "silent")
OUT = ROOT / "out"


def folder(shot):
    return ROOT / "shots" / shot["id"]


def command(shot, index, count=1):
    if index < 0 or count < 1 or index + count > shot["frames"]:
        raise ValueError(f"Choose local frames between 0 and {shot['frames'] - 1}")
    return [arg.format(first=index + shot["start"], count=count) for arg in shot["command"]]


def preview(shot, index):
    """The native renderer emits exactly one raw exposure, with no video inputs."""
    args = command(shot, index)
    here = folder(shot)
    subprocess.run(["./build.sh"], cwd=here, check=True)
    pixels = subprocess.check_output(args, cwd=here)
    w, h = shot["width"], shot["height"]
    fmt = shot["format"]
    channels = 1 if fmt == "gray" else 3
    if len(pixels) != w * h * channels:
        raise RuntimeError(f"Expected {w} × {h} {fmt}. Got {len(pixels)} bytes")
    OUT.mkdir(exist_ok=True)
    output = OUT / f"{shot['id']}-{index:03d}.png"
    subprocess.run(["ffmpeg", "-v", "error", "-nostdin", "-y", "-f", "rawvideo",
                    "-video_size", f"{w}x{h}", "-pixel_format", fmt, "-i", "pipe:0",
                    "-frames:v", "1", output], input=pixels, check=True)
    print(output, flush=True)
    return hashlib.sha256(pixels).hexdigest()


def inspect(path, width, height, frames, sound=False, chapters=0):
    if not path.is_file():
        raise ValueError(f"Missing {path}. Render this shot or supply the release MP4s with --clips.")
    meta = json.loads(subprocess.check_output([
        "ffprobe", "-v", "error", "-show_streams", "-show_chapters", "-of", "json", path
    ]))
    video = [s for s in meta["streams"] if s["codec_type"] == "video"]
    audio = [s for s in meta["streams"] if s["codec_type"] == "audio"]
    if len(video) != 1 or len(audio) != int(sound):
        raise ValueError(f"Unexpected streams in {path}")
    v = video[0]
    if (v["width"], v["height"], int(v["nb_frames"]), Fraction(v["avg_frame_rate"])) != (
            width, height, frames, FPS) or abs(float(v["duration"]) - frames / FPS) > .001:
        raise ValueError(f"Check the frame size, count and rate of {path}")
    if sound:
        a = audio[0]
        if (a["channels"], int(a["sample_rate"])) != (2, 48000) or abs(
                float(a["duration"]) - frames / FPS) > .001:
            raise ValueError("Expected a complete 48 kHz stereo mix")
    if len(meta["chapters"]) != chapters:
        raise ValueError(f"Unexpected chapter count in {path}")
    if chapters:
        start = 0
        for ch, scene in zip(meta["chapters"], CUT):
            stop = start + scene["frames"]
            if (ch.get("tags", {}).get("title") != scene["title"]
                    or abs(float(ch["start_time"]) - start / FPS) > .001
                    or abs(float(ch["end_time"]) - stop / FPS) > .001):
                raise ValueError(f"Check chapter for {scene['id']}")
            start = stop


def assemble(clips, music, dest):
    """Use the nine silent C++ prints, preserving the full field of view of each."""
    sources = [clips / s["file"] if clips else folder(s) / "final.mp4" for s in CUT]
    args = ["ffmpeg", "-nostdin", "-v", "error", "-xerror", "-filter_complex_threads", "2"]
    filters = []
    marks = [";FFMETADATA1"]
    frames = 0
    for i, (s, source) in enumerate(zip(CUT, sources)):
        inspect(source, s["width"], s["height"], s["frames"])
        if dest.resolve() == source.resolve():
            raise ValueError("Choose an output separate from the individual clips")
        args.extend(["-threads", "2", "-i", source])
        filters.append(
            f"[{i}:v]scale=1920:1080:flags=lanczos:force_original_aspect_ratio=decrease:"
            "force_divisible_by=2,pad=1920:1080:(ow-iw)/2:(oh-ih)/2:black,"
            f"format=yuv420p,setsar=1,settb=1/{FPS},setpts=N[s{i}]"
        )
        marks += ["[CHAPTER]", f"TIMEBASE=1/{FPS}", f"START={frames}",
                  f"END={frames+s['frames']}", "title=" + s["title"]]
        frames += s["frames"]
    count = len(CUT)
    filters.append("".join(f"[s{i}]" for i in range(count)) + f"concat=n={count}:v=1:a=0[film]")
    dest.parent.mkdir(exist_ok=True, parents=True)
    with tempfile.TemporaryDirectory(dir=dest.parent) as tmp:
        chapterfile = Path(tmp) / "edit.ffmeta"
        chapterfile.write_text("\n".join(marks) + "\n", encoding="utf-8")
        output = Path(tmp) / "print.mp4"
        args += ["-f", "ffmetadata", "-i", chapterfile]
        if music:
            args += ["-i", music]
        args += ["-filter_complex", ";".join(filters), "-map", "[film]", "-map_metadata", str(count),
                 "-map_chapters", str(count), "-metadata", "title=Sora in C++",
                 "-metadata", "copyright=2026 petergpt and contributors · MIT License",
                 "-c:v", "libx264", "-threads", "5", "-preset", "fast", "-crf", "15",
                 "-g", "60", "-force_key_frames", "chapters", "-r", str(FPS),
                 "-color_primaries", "bt709", "-color_trc", "bt709", "-colorspace", "bt709"]
        if music:
            args += ["-map", f"{count+1}:a:0", "-c:a", "aac", "-b:a", "320k", "-ar", "48000"]
        subprocess.run([*args, "-movflags", "+faststart", output], check=True)
        inspect(output, 1920, 1080, frames, music is not None, count)
        output.replace(dest)
    print(dest)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("shot", nargs="?", choices=SHOTS, help="render this shot with its own render.sh")
    task = parser.add_mutually_exclusive_group()
    task.add_argument("--list", action="store_true", help="show source frame numbers")
    task.add_argument("--frame", type=int, help="preview a local frame, numbered 0 to 149")
    task.add_argument("--proof", action="store_true", help="compile and check a frame from all ten shots")
    task.add_argument("--assemble", action="store_true", help="join nine existing MP4s")
    task.add_argument("--all", action="store_true", help="render the nine shots and assemble them")
    parser.add_argument("--clips", type=Path, help="directory containing the nine downloaded MP4s")
    parser.add_argument("--score", choices=SCORES, default=SCORES[0])
    parser.add_argument("--output", type=Path, help="destination MP4 for the assembled film")
    a = parser.parse_args()
    if a.shot and any([a.assemble, a.all, a.proof, a.list]):
        parser.error("Use a shot name alone or with --frame")
    if a.clips and not a.assemble:
        parser.error("Use --clips with --assemble")
    if not (a.assemble or a.all) and (a.output or a.score != SCORES[0]):
        parser.error("Use --output and --score with --assemble or --all")
    if a.output and a.output.suffix.lower() != ".mp4":
        parser.error("Choose a .mp4 output path")
    if a.list:
        for s in EDIT["shots"]:
            print(f"{s['id']:12} {s['width']:4}x{s['height']:<4}  "
                  f"{s['start']:4}–{s['start'] + s['frames'] - 1:<4}  {s['title']}")
    elif a.proof:
        different = []
        for s in EDIT["shots"]:
            match = preview(s, s["poster"]) == s["raw_sha256"]
            print(s["id"], "exact match" if match else "different pixels, compare with the still", flush=True)
            if not match:
                different.append(s["id"])
        if different:
            raise ValueError("Pixel hashes differ for " + ", ".join(different))
    elif a.shot:
        s = SHOTS[a.shot]
        if a.frame is None:
            subprocess.run(["./render.sh"], cwd=folder(s), check=True)
        else:
            preview(s, a.frame)
    elif a.assemble or a.all:
        if a.all:
            for s in CUT:
                subprocess.run(["./render.sh"], cwd=folder(s), check=True)
        music = None
        if a.score != "silent":
            subprocess.run(["node", ROOT / "music/render.cjs"], check=True)
            music = OUT / (a.score + ".wav")
        assemble(a.clips, music, a.output or OUT / "sora-in-cpp.mp4")
    else:
        parser.error("Choose a shot or use --list, --proof, --assemble or --all")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, RuntimeError, subprocess.CalledProcessError, FileNotFoundError) as error:
        raise SystemExit(str(error)) from error

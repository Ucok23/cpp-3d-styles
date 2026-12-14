#!/usr/bin/env python3
"""Compile the style library on Linux and render a few preview frames.

Uses $CXX when it is set. Build scripts otherwise prefer clang++, then g++.
Apple-framework targets are expected to stop with an explanation.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LIBRARY = ROOT / "skills/code-to-video-cpp/library"
RECIPES = LIBRARY / "recipes"
APPLE = "Apple frameworks or Objective-C"


def run(cmd, cwd, env, timeout=240):
    return subprocess.run(
        cmd, cwd=cwd, env=env, text=True, capture_output=True, timeout=timeout
    )


def compile_script(path, env):
    result = run(["bash", str(path.name)], path.parent, env)
    log = (result.stdout + result.stderr).strip()
    return path, result.returncode, log


def compile_many(paths, env, jobs):
    failures = []
    skipped = []
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        futures = [pool.submit(compile_script, path, env) for path in paths]
        done = 0
        for future in as_completed(futures):
            path, code, log = future.result()
            done += 1
            rel = path.relative_to(ROOT)
            if code == 0:
                print(f"ok   {rel}", flush=True)
                continue
            if APPLE in log:
                skipped.append(rel)
                print(f"mac  {rel}", flush=True)
                continue
            failures.append((rel, log))
            print(f"FAIL {rel}", flush=True)
            if log:
                print(log[-2000:], flush=True)
    return failures, skipped


def style_builds():
    return sorted(LIBRARY.glob("source/**/build.sh"))


def preview(number, width, env):
    recipe = json.loads((RECIPES / f"{number}.json").read_text(encoding="utf-8"))
    frame = str(recipe["recipe"]["frame"])
    with tempfile.TemporaryDirectory(prefix=f"study-{number}-") as tmp:
        dest = Path(tmp) / "study"
        extracted = run(
            [sys.executable, str(ROOT / "styles.py"), "extract", str(number), str(dest)],
            ROOT,
            env,
        )
        if extracted.returncode:
            raise SystemExit(extracted.stderr or extracted.stdout)
        rendered = run(
            ["bash", "run.sh", "--preview", frame, "--width", str(width)],
            dest,
            env,
            timeout=600,
        )
        if rendered.returncode:
            raise SystemExit(rendered.stderr or rendered.stdout or f"preview {number} failed")
        pngs = list(dest.rglob("*.png"))
        if not pngs or pngs[0].read_bytes()[:8] != b"\x89PNG\r\n\x1a\n":
            raise SystemExit(f"preview {number} did not write a PNG\n{rendered.stdout}")
        print(f"preview {number} frame {frame} {pngs[0].stat().st_size} bytes", flush=True)


def example(env, cxx):
    with tempfile.TemporaryDirectory(prefix="enamel-") as tmp:
        lamp = Path(tmp) / "lamp"
        check = Path(tmp) / "check"
        folder = ROOT / "examples/wet-enamel"
        built = run([cxx, "-std=c++20", "-O3", "-pthread", "main.cpp", "-o", str(lamp)], folder, env)
        if built.returncode:
            raise SystemExit(built.stderr)
        tested = run([cxx, "-std=c++20", "-O2", "test.cpp", "-o", str(check)], folder, env)
        if tested.returncode:
            raise SystemExit(tested.stderr)
        ran = run([str(check)], folder, env)
        if ran.returncode:
            raise SystemExit(ran.stderr or ran.stdout)
        print("ok   examples/wet-enamel", flush=True)


def expect_apple(path, env):
    result = run(["bash", path.name], path.parent, env)
    log = result.stdout + result.stderr
    if result.returncode == 0 or APPLE not in log:
        raise SystemExit(f"{path} should stop because it needs Apple frameworks.\n{log[-1500:]}")
    print(f"mac  {path.relative_to(ROOT)}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, default=max(1, min(4, os.cpu_count() or 2)))
    parser.add_argument("--width", type=int, default=512)
    parser.add_argument("--skip-preview", action="store_true")
    parser.add_argument("--styles-only", action="store_true")
    args = parser.parse_args()
    env = os.environ.copy()
    cxx = env.get("CXX") or ("clang++" if shutil.which("clang++") else "g++")
    print(f"compiler {cxx}", flush=True)
    failures, skipped = compile_many(style_builds(), env, args.jobs)
    if failures:
        raise SystemExit(f"{len(failures)} style builds failed")
    if skipped:
        raise SystemExit(f"style builds should not need Apple frameworks: {skipped}")
    print(f"styles {len(style_builds())}", flush=True)
    example(env, cxx)
    if args.styles_only:
        return
    films = [
        ROOT / "films/parkour/build.sh",
        ROOT / "films/parkour/reveal/build.sh",
        ROOT / "films/parkour/test.sh",
        ROOT / "films/night-shift/common/build.sh",
        ROOT / "films/night-shift/film08/stage/build.sh",
        ROOT / "films/night-shift/film08/sound/build.sh",
        ROOT / "films/night-shift/film19/folio/build.sh",
        ROOT / "films/night-shift/film19/court/build.sh",
        ROOT / "films/night-shift/film19/parley/build.sh",
        ROOT / "films/night-shift/film19/charge/build.sh",
        ROOT / "films/night-shift/film19/bravura/build.sh",
        ROOT / "films/night-shift/film19/revel/build.sh",
        ROOT / "films/twelve-steps-from-the-sea/market/build.sh",
        ROOT / "films/twelve-steps-from-the-sea/pace/build.sh",
        ROOT / "films/twelve-steps-from-the-sea/finish/build.sh",
    ]
    film_failures, _ = compile_many(films, env, args.jobs)
    if film_failures:
        raise SystemExit(f"{len(film_failures)} film builds failed")
    expect_apple(ROOT / "films/twelve-steps-from-the-sea/tram/build.sh", env)
    expect_apple(ROOT / "films/twelve-steps-from-the-sea/watch/build.sh", env)
    if args.skip_preview:
        return
    for number in (1, 113, 503):
        preview(number, args.width, env)


if __name__ == "__main__":
    main()

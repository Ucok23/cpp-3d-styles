# Build a Night Shift film

Start in `films/night-shift` or the `night-shift` folder from the [source ZIP](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/night-shift-source.zip). Keep [common](common/) and [tools](tools/) beside the film directories. All the pictures and sounds come from code. Once the tools are installed, you can work offline.

## Choose a shot

Python 3 alone can list the [films](README.md#the-films) and their shots. Times are minutes, seconds and frames at 24 fps. Film numbers follow the original programme. Use the shot ID exactly as printed. In film 04, `010` and `10` are different shots.

```sh
python3 tools/studio.py --list
python3 tools/studio.py 08 --list
```

For rendering, use Python 3.11 or later, a C++20 compiler, FFmpeg with libx264 and AAC, and ffprobe on your path. The Python tools use the standard library.

- **Apple Silicon Mac** — Install the Xcode Command Line Tools with `xcode-select --install` if needed. This is the build environment for all 13 films. Many cameras use CoreGraphics, CoreText and the fonts on the Mac. The score programs use local ad hoc signing with `codesign`. No developer account is needed.
- **Linux** — Try the conductor below or [The Battle of the Ford](film19/). The conductor shot and the camera and score checks for film 19 have run on Debian with g++ 12 and FFmpeg 5.1. Other shots in film 08 use Apple frameworks and stop with an explanation instead of a compiler error. For the portable builds the tools use g++ by default. Set `CXX` to a different C++20 compiler if needed. `shasum` is not required; the ash cache accepts `sha256sum`.

## See one frame, then play the shot

The conductor has just worked out where the noise is coming from. Watch the baton and his open hand. The PNG is frame 32 of the edited shot, using zero-based numbering.

```sh
python3 tools/studio.py 08 --preview 07 --frame 32
python3 tools/studio.py 08 --preview 07
```

Open **`work/08/640/07-decision-032.png`** and **`work/08/640/07-decision.sound.mp4`**. The first command only makes a still. The second renders all 66 frames and takes the same 2.75 seconds from the full score. Both use the same camera, edit and finishing pass. The [performance notes](film08/ACTING.md) explain the gesture and the [sound notes](film08/CUT.md) show how to hear the wrapper by itself.

For a frame from every shot, run `python3 tools/studio.py 08 --stills` on a Mac. Each film page also gives the command for its cover frame.

## Make and check a complete film

On a Mac, start with the smaller version. Substitute a different film number to build another title. The two commands must use the same width.

```sh
python3 tools/studio.py 08 --render --width 640
python3 tools/validate.py 08 --width 640
```

Open **`work/08/640/preview.mp4`**. The validator checks every video timestamp, the audio packets and the decoded picture and sound. It writes `audit.json` beside `print.json`. The `review` list identifies edits worth watching, including intentional holds or cuts to black.

For the original size, omit `--width` on both commands. The final MP4 goes to **`cinema/`**. Set aside room for the encoded shots, the assembled film and any earlier prints. The first build of [Bread](film11/) also computes two ash simulations and caches them in `film11/caldera/.ash/`.

- Check progress in another terminal with `python3 tools/status.py 08 --width 640`. For the native size, omit the width.
- Re-run the render to resume. The tool checks completed clips against the current renderer, settings and file hash. Use `--force` to replace cached shots. If the assembled film changes, the previous version is kept under `work/08/640/prior/` for this example.
- The default is one shot at a time and two encoder threads. Use `--jobs 2` to render two shots together if you have enough memory. A camera may use several threads itself.
- Use `--no-build` only when the required programs are already built and their sources have not changed. Compilers, system fonts and encoders can affect the exact output.

## How the cut works

[Film 08’s edit](film08/cut.json) is a useful example. Each entry names a camera directory in `unit`, an action in `shot` and a length in `frames`. The studio builds that directory with `sh build.sh`. The camera writes RGB frames to standard output. Any `layers` process those frames in order. The [printer](common/print.cpp) applies the grade and grain unless the shot sets `raw`.

For shot `07`, the camera plays frames 78 through 143 of a 144-frame take. The printer sees frames 0 through 65 of the cut. The `start` and `total` fields keep the actor on the original clock. The optional `grain_start` preserves the position in the grain sequence. Some shots also rely on headers and tables in neighbouring directories.

The `audio_unit` names the C++ score. It synthesises 48 kHz stereo as two 32-bit floats per sample pair. There are exactly 2,000 pairs per picture frame. A preview takes its section from the whole performance so sustained notes, effects and random seeds agree with the full cut. If you change the edit, check the score cues as well. For edits with `aac_preroll`, recompute it as `(-total_frames * 2000) % 1024` to finish on an AAC block boundary.

## Check a change without rendering every frame

```sh
python3 tools/proof.py 08
python3 tools/proof.py --all
```

The first command checks one film. The second checks all 13 on a Mac. Each builds the cameras, renders the midpoint of every shot, synthesises the whole score and records hashes in `work/NN/checks/success.json`. On Linux, run `python3 tools/proof.py 19` for the 50-shot film.

Three smaller checks exercise specific movements and drawings on a Mac.

```sh
make -C film02/tessera marks
sh film03/awake/build.sh test
sh film08/stage/maestro/check.sh
```

[Film index](README.md) · [MIT licence](LICENSE)

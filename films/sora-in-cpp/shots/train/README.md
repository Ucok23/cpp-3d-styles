# Train window

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/02-train-reflections.mp4) · [How the train window bends a reflection](glass.hpp)

![A passenger reflected over passing rooftops](frame.jpg)

A C++20 procedural study of the Tokyo suburban train reflection from OpenAI’s February 2024 Sora reveal. The selected five seconds cover source frames 60 through 209 inclusive, from 2.000 seconds up to 7.000 seconds. The renderer reads no files, uses no external assets and emits 150 silent 1280 × 720 RGB24 frames at 30 fps. Camera movement, timing, foreground architecture, reflected people and the passing dark wall are hand-blocked from observation.

## Render

Run these commands from this directory with a C++20 compiler, FFmpeg and ffprobe installed.

```sh
./render.sh                               # five seconds, frames 60–209 to final.mp4
./render.sh 119 18 reflection.mp4         # full-size frames 119 to 136 inclusive
TRAIN_SAMPLES=5 ./render.sh 104 60 excerpt.mp4
```

Each invocation builds from source, streams RGB frames to the encoder, checks the frame count and then replaces the destination. `TRAIN_SAMPLES` controls the number of shutter samples for the exterior. The default is eight. The C++ program uses one CPU worker and the encoder uses one thread.

Frame arguments use the original clip’s zero-based 30 fps clock. Output frame 0 corresponds to source frame 60. The face best clears the wall near source frame 128, which is output frame 68. For a clean benchmark run `./build.sh`, then `./train 125 6 > /dev/null` to render six full-size frames. For diagnostics, `./train START COUNT STEP` samples at regular intervals and `./train --frames 60 128 209` selects individual frames. Both emit uncompressed RGB24 to standard output.

## Construction

- `base.hpp` implements the scanline triangle rasterizer and floating-point filtering.
- `town.hpp` assembles streets, rooftops, railings and foliage. `crest.hpp` places a terrace of houses along the ridge. `dormer.hpp` and `northstreet.hpp` describe the roof opening and the lane behind it. `sky_occlusion.hpp` computes diffuse illumination on the 3D geometry. `materials.hpp` shades plaster, clear and frosted glass and the folds of roof tiles.
- `coach.hpp` places and animates the passengers. The near wrist and fingers pivot around the phone as it rises. `portrait.hpp`, `orbit.hpp`, `hands.hpp` and `skin.hpp` construct the face, lids, gaze and articulated grips. `opposite.hpp` adds the far view through the other set of doors. `glass.hpp` accounts for successive reflections between panes.
- `optics.hpp` holds the camera path, lens calibration, overhead conductors and window surround. `atmosphere.hpp` integrates light through a volumetric cloud field. `viaduct.hpp` adds the rapidly passing obstruction and branches.
- `main.cpp` integrates the exterior exposure on a 2616 × 1377 virtual sensor, projects the image through the lens and combines reflected and transmitted light.

This is an approximation. The passenger likenesses, motion of the hands, distant houses, reflections in daylight and cloud contours differ from the original. The renderer uses no source pixels, extracted frames, imported meshes or audio. The reference watermark is omitted.

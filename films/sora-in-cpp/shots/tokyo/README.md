# Tokyo night walk

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/08-tokyo-at-night.mp4) · [How the glasses sit on the moving face](eyewear.hpp)

![Street lights reflected in a woman’s sunglasses](frame.jpg)

The selected shot runs from 49.000 to 54.000 seconds of the Sora film. During these five seconds the woman turns from profile to face the camera, raises her chin to look past it and turns back as the camera pulls away. The print covers source frames 1470 through 1619 inclusive at 30 fps, with no audio.

## Rebuild

Use this directory with its `portrait/` subfolder intact. The [portrait performance](portrait/performance.hpp) and [wardrobe](portrait/wardrobe.hpp) are specific to this camera. Use Bash, a C++20 compiler, FFmpeg with libx264 and ffprobe. The scripts default to clang++. Set `CXX` to select another compiler. Run in that folder.

```sh
chmod +x build.sh render.sh
./render.sh
```

The script builds `tokyo`, streams RGB24 into FFmpeg and verifies the 150-frame count before replacing `final.mp4`. The output is 1920 × 1080 H.264, yuv420p, BT.709. Both the renderer and encoder run single-threaded. The compiler targets the host CPU, so tiny floating-point differences are possible across architectures.

## Short tests

The frame index is the absolute zero-based index in the original film. This command renders a 21-frame turn at full size.

```sh
./render.sh 1548 21 turn.mp4
```

For a single frame, the executable takes a start index, count and width. The height follows the 16∶9 aspect ratio. Width must be divisible by 16 and in the range 128 to 1920.

```sh
./build.sh
./tokyo 1554 1 1920 | ffmpeg -v error -f rawvideo -pixel_format rgb24 \
  -video_size 1920x1080 -framerate 30 -i pipe:0 -frames:v 1 shot.png
```

## How it works

The C++ renderer generates every frame. It uses hand-authored pose and camera curves, a deforming head and neck, procedural skin scattering, independently swinging earrings and a jacket fitted over the shoulders. Twelve flexible guides drive the loose hair. Each lapel bends around its snaps and rolls over a sewn edge. The hair and coat use short physical simulations to carry motion beyond the head turn.

A second 3D street camera feeds the curved sunglass reflections. The main street has illuminated shop interiors, glowing signs, an arcade and wet pavement. The exposure model integrates camera and subject motion and samples several poses during the fastest turns. Both the history used by the simulation and the shutter samples are computed from absolute time, so a shot can start anywhere in the range.

The original video was used to study framing, timing and movement and to check the result. No reference, textures, fonts or other assets are read by the renderer. The portrait build covers frames 1098 through 1798. For frames before the portrait cut, use the [wide walk](../tokyo-wide/README.md).

## Remaining differences

The face is an approximation. Cheek and lip contours, ear detail and the jaw shadow differ visibly during the turn. Hair can separate into smooth bundles. Light streaks in the sunglasses, the shop signs, pavement reflections and the folds in the jacket also differ from the original.

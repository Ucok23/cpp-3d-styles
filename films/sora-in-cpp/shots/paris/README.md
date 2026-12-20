# The café window

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/03-man-by-the-window.mp4) · [How the lip curves beneath the moustache](mouth.h)

![A man in a cap with light on his glasses](frame.jpg)

A silent five-second C++20 portrait study. The native print is 150 frames at 1920 × 1080 and 30 fps. It begins at 10.500 seconds of the original performance, on frame 315, and ends after frame 464 at 15.500 seconds. His eyes dip, meet the viewer briefly, then blink as his lower lip moves.

This edition uses a downturned resting mouth. The projecting lip follows the jaw, with a soft shadow from the moustache. The outer hairs drop with both corners and the lip rolls forward as the mouth opens.

## Building and printing

Use a C++20 compiler, Bash, FFmpeg and FFprobe. Run inside this directory or a clean copy containing the .h files, portrait.cpp, build.sh and render.sh.

```sh
./render.sh                          # full print to final.mp4
./render.sh 369 30 test.mp4          # 30 full-size frames starting at source frame 369
./render.sh 365 24 look.mp4 960 2    # smaller preview, one instant per exposure
./build.sh                           # builds the standalone portrait executable
./portrait 369 10 1920 0 3 > /dev/null
```

The executable writes raw RGB24 in top-down raster order to standard output. Frame numbers are absolute on the original clock, so output frame 0 corresponds to source frame 315. The code retains the full 600-frame performance timing. Arguments are the zero-based source start, frame count, width, optional additional yaw in degrees, and quality from 1 to 3. The shell script takes start, count, filename, width and quality. Prints are limited to 150 frames. Width must be an even multiple of 16 between 160 and 1920. The script prints at quality 3 by default. The binary defaults to 2 for fast single-instant measurements.

Quality 3 evaluates three instants across a shutter exposure, with four spatial samples per pixel at each instant. The head, eyes, hair, mouth, street, glasses and their reflections move at every sample. Diffuse skin and hair share the illumination calculated at the center of that exposure. Quality 2 retains the spatial samples. Quality 1 uses one spatial and one temporal sample. All three use the physical lights, deformed actor, deep fibre shadows, refractive glasses and finite aperture. FFmpeg streams the silent H.264 print. FFprobe verifies the frame count before an existing print is replaced.

## What the code builds

The actor has a lofted skull, separate moving eyes, eyelids, nose, ears, mouth, wool cap, layered hair and shoulders. Curves for the head turn and nod are independent of the operator’s sway, which is shared with the window and the street. Separate controls guide gaze, eyelid closures, cheek compression, jaw and lip movement. Bending modes driven by local acceleration move the beard, nape and coat. Each exposure rebuilds the window, warm interior and ceiling shadow buffers, including optical density through the hair. A two-scale diffusion model and an angular interface reflection light the face. The spectacles have two curved dielectric interfaces. Refraction, weak dispersion, front and rear reflections and translucent frames all sample the live scene. The visible iris is refracted through the rotating wet corneal cap. A separately modeled tear margin follows the lower eyelid. The street contains animated people, outdoor seating, an awning and passing reflections. A car crosses earlier in the longer performance.

The original footage was used to study motion, proportions, material appearance and lighting, then to assess the result. There are no input media, meshes, motion files, textures, fonts or trained models. The executable needs no files at runtime.

The likeness, eye catchlights, small folds of the ear and skin, strand placement, reflection timing and distant street activity remain approximations. The camera uses weak perspective at portrait distance. This study omits the source watermark.

# Candle

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/04-candle.mp4) · [How the fingers curl near the flame](paw.hpp)

![A small furry creature reaching for a flame](frame.jpg)

A silent C++20 reconstruction of the single shot with the curious creature and a melting red candle. In this five-second cut the creature reaches toward the flame, squints and quickly draws its paw back. The flame stays lit.

## Reproduce the film

From this folder on macOS, with Clang, FFprobe and FFmpeg with libx264 in PATH, run one of the following commands.

```sh
./render.sh
./render.sh 65 8 sample.mp4
./render.sh 34 75 reach.mp4
```

The default pass writes `final.mp4` at 1920 × 1088 and 30 fps. The selected cut is exactly 150 frames. It starts at source frame 15 and ends after frame 164, spanning 0.5 to 5.5 seconds of the original. All frame arguments are zero-based absolute source indices. The short commands select frames 65–72 or 34–108 at the same quality. The script compiles in a temporary directory, pipes RGB directly to the encoder, checks frame count and renames the new print only after the checks succeed.

For a raw benchmark, run `./build.sh` once. The binary arguments select the absolute first frame, count, width and quality. With no arguments it writes the selected 150 RGB frames.

```sh
./candle 65 8 1920 2 > /dev/null
./candle 65 8 1920 3 > /dev/null
```

Quality 2 is the selected setting. Each frame is rendered directly at native resolution at one shutter instant, with fractional coverage for each hair. Quality 3 is an optional slower pass with four spatial samples per pixel and one to five shutter samples depending on the travel of the limbs, head and eyelids.

## Construction

Only `candle.cpp`, the local C++ headers, `build.sh` and `render.sh` are needed for the film. No captured images, sound, imported models or texture files are read. I used the reference for visual comparison, timing and measurements of anatomical landmarks.

The skull deforms around the moving lids and jaw. The fingertips bend over a cupped palm. An orthographic ray traces this surface and sums the thickness of intervening tissue between it and the flame. The fur is made of individually rooted curves following moving guides. A volume tracks light passing through the coat, and depth-sorted edge coverage lets the fine hairs cross the eyes and mouth. The melting rim, fluted wax, wick and emitting flame are procedural geometry. Lens blur operates on scene-linear light before encoding.

The closest comparisons are the first reach and the squint. Finger contact and the quick withdrawal, the far eye during the squint, the direction of individual tufts and details of wax runoff still differ from the source. The single shutter sample leaves less motion blur in the fastest gestures. The clip is an approximation.

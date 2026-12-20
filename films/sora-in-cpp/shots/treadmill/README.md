# Backward jogger

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/09-treadmill.mp4) · [How each foot lands and rolls off the belt](strides.h)

![A runner and a treadmill against a black background](frame.jpg)

A silent, black-and-white C++ study of the [treadmill clip](https://cdn.openai.com/sora/videos/backward-jogger.mp4) from [OpenAI’s Sora launch](https://openai.com/index/sora/). The print covers the first five seconds of the launch clip, frames 0–149 at 1920 × 1080 and 30 fps. The motion controls retain the original 599-frame timeline.

## Rebuild

Copy `*.h`, `treadmill.cpp`, `build.sh` and `render.sh` into an empty directory. The only requirements are a C++17 compiler, Bash, FFmpeg with libx264 and ffprobe. No input footage or other assets are required.

```bash
./build.sh
./render.sh 36 43 check.mp4
./render.sh
```

The short test renders full-size frames 36 through 78, including the unusual leg overlap. Arguments are the absolute zero-based source frame, frame count (up to 150) and output filename. The last command renders the 150-frame cut and replaces `final.mp4` once the frame count passes verification. A late start computes the preceding cloth motion as well so cuts retain their momentum.

For a view from another angle, run `./render.sh 66 12 oblique.mp4 0.46`. The default shutter evaluates five three-dimensional poses per frame over 43.5% of a frame interval. For denser sampling use `SHUTTER_SAMPLES=7 ./render.sh 66 12 fine.mp4`. Options are 1, 3, 5 and 7 spatial and temporal samples per pixel. The executable `./treadmill 0 10 0 5` sends ten full-range 8-bit gray frames to standard output. The wrapper encodes a silent H.264 movie with BT.709 video levels.

## Performance and light

The runner faces away from the controls. The camera pans and rolls while his pace, leading shoulder and fore-aft position change. Briefly near four seconds, a sliver of the studio diffuser enters the top-right corner. During the first five seconds the same leg seems to emerge in front twice. The model transfers the action between two fixed-length legs as the shoes overlap. The sole flattens under pressure and the ankle rolls from the outside heel toward the forefoot. During the longest strides a small gap opens under both shoes. Each shoulder blade slides around the rib cage, the elbow clears the shirt during retraction and the wrists turn slightly after the upper arms reverse.

The head, eyelids, fingers, arm contours, shoes and treadmill are three-dimensional surfaces authored in C++. The cotton tee and trousers use separate sewn meshes with stretch, shear, curvature, contact and buckling constraints. A 90 Hz simulation lets the fabric settle after each landing. The studio light passes through a hierarchy of the moving triangles to calculate shadows, diffuse bounce and thin-skin transmission. A second projection catches the wheels and silver deck in the rough floor. The lens spreads defocused light from the moving surfaces according to their depth at each shutter sample. The film uses the `code-to-video-cpp` workflow. The source clip was used only to observe and measure motion and to compare renders.

## Limits

This is an approximation. The face, hair, wrist turns, fabric folds, rail reflections and wall shadow still differ. At the repeated lead, the reference changes leg identity in ways a continuous skeleton can only approximate. The original watermark is omitted.

# Woolly mammoths

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/06-mammoths.mp4) · [How a footfall shifts weight through the shoulders](kinetics.h)

![Three mammoths walking through snow](frame.jpg)

This five-second C++17 film reconstructs the second half of OpenAI’s ten-second [Sora mammoth reference](https://cdn.openai.com/sora/videos/wooly-mammoth.mp4). Every pixel in the C++ film is rendered from procedural geometry, light and motion. The source video was used to study the shot, measure its timing and check results. It never enters the renderer. The reference audio measured silent, so the print has no audio stream. The H.264 print is 1920 × 1080 at 30 fps with BT.709 color.

## Run

Frame numbers refer to the original 30 fps clock. The cut begins at source frame 150 (5 seconds), ends at frame 299 and contains exactly 150 frames. Output frames 0 through 149 correspond to source frames 150 through 299. Motion and contact history before frame 150 are computed in C++ so that the herd is already moving at the first exposure.

Build prerequisites are Clang, a standard C++ library, FFmpeg with libx264 and ffprobe. Run these commands from this directory.

- `./render.sh` builds and streams the 150 selected frames into `final.mp4` at 1920×1080 and 30 fps.
- `./render.sh 236 12 sample.mp4` builds and renders twelve full-size frames from frame 236 through 247 inclusive.
- `./render.sh 240 60 surge.mp4` renders the last two seconds.
- `./render.sh 150 150 motion-blur.mp4 3` optionally renders the full five seconds with three moving shutter samples. The extra samples take about three times as long.
- `./build.sh` builds only. `./render 236 12 2 > /dev/null` evaluates the same 12 frames without an encoder.
- `./render 299 1 2 | ffmpeg -v error -f rawvideo -pix_fmt rgb24 -s 1920x1080 -i - -frames:v 1 -threads 1 last.png` saves the last frame.

The first two arguments of the C++ program are the starting frame and count. The third sets samples per axis on the herd. This print uses 2, giving four spatial samples per pixel on the animals at the center of each frame. The single shutter moment was chosen to fit the revised deadline. It leaves less motion blur than the optional three-moment mode. The fourth argument sets frame stride, the fifth sets the output size divisor and the sixth chooses 1 or 3 shutter moments. The renderer is single-threaded, runs in memory and writes packed RGB24 to stdout. Only the headers, main.cpp, build.sh and render.sh are needed in a fresh directory.

## How the shot is built

- `herd.h` and `kinetics.h` define the three bodies, their individual motion, articulated feet and weight transfer. The head carries a pair of rigid asymmetric tusks from `ivory.h`. A field of displaced skin from `hide.h` moves with the trunk.
- `groom.h` and `wool.h` attach clumped coats, brow locks, lashes and guard hairs to the moving skin. Opposed short curls form the brows. The long cords above the wrist follow the shank, then slide over the turning knuckle. Each strand contributes to an optical depth volume that shadows neighboring hairs and the body. `inertia.h` integrates the recent motion of fourteen attachment points to bend the different lengths of wool.
- `valley.h` and `ridge.h` build fractured terrain, 3D spruce whorls and a displaced snow surface with wind drifts and hollows. Stacked rock faces fracture along inclined beds. Each tree samples the changing sunlight through the surrounding crowns at eight heights. The valley is built once per render with overscan for the camera tilt.
- `storm.h` and `powder.h` integrate three depth layers of sunlit powder. `tracks.h` reconstructs the pressed snow and rolling lip at forefoot and hind foot contacts. Lumps of ice leave the curled foot with its velocity before drag and gravity pull them down. A pressure wake under the lifted sole disturbs the uppermost grains between stamps. The storm computes its own small random lattices in memory to shade the rising eddies.
- `bounce.h` transports light through a moving lattice around each animal. The sources are generated at render time from its hide, hair, tusks, shaded snow and surrounding sky. The solver uses 26 incident directions and stores the lowest two angular orders.
- `camera.h`, `alpine.h` and `compose.h` implement projection, depth, shadow buffers, mesh and strand rasterization and the optical resolve. The optional 164° shutter mode rebuilds the geometry, lighting and weather at each sample and integrates the result in linear light. `occlusion.h` rejects ribbons behind the opaque surfaces after all strands have contributed to shadows and indirect lighting.
- `main.cpp` drives the frame loop. No external assets, environment maps, models, fonts or texture files are required.

The reconstruction has known differences from the footage. The eyelids, upper trunk grooves, amount of sunlight through the coat and proportions of the two trailing animals still differ. Snow impact and the avalanche evolve independently in the C++ simulation, so individual snowflakes, cutouts in the cloud and drifting edges do not coincide exactly. The terrain, trees and ice grains are procedural. The reference watermark is omitted.

# SUV in the dust

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/07-mountain-road.mp4) · [How dust spreads behind the wheels](dust.hpp)

![Dust trailing a white SUV on a forest road](frame.jpg)

This silent C++20 study follows the white SUV through a mountain pass for five seconds. It covers frames 360–509 of the OpenAI Sora reference, from 12.000 to 17.000 seconds at the native 30 fps and 1280 × 720 raster. The chase camera swings around the rear door as the road turns. The shot follows the bright gravel approach through the moving canopy shadow and the burst of dust on the far side of the bend.

## Reproduce a print

Run from this folder on macOS with Apple Clang, Bash, FFmpeg and FFprobe on PATH. After the build, the first test times three full-size frames. The second encodes a six-frame passage at the hairpin.

```sh
./build.sh
./suv 435 3 > /dev/null
./render.sh 435 6 short.mp4
./render.sh
```

The final command renders the selected 150 frames to `final.mp4`. The optional arguments to `render.sh` are the zero-based first frame, frame count, output filename and H.264 CRF. Frame numbers remain absolute on the original timeline. Frame 435 is 2.5 seconds into this cut. The default CRF is 15. Encoding uses the BT.709 conversion matrix, limited range and one thread. A frame-count check precedes replacement of the destination.

The executable accepts `FIRST COUNT WIDTH STRIDE QUALITY` and emits packed RGB24 rows to stdout. Both interfaces cap an individual print at 150 frames. The first frame defaults to 360 and quality defaults to 3. Timing goes to stderr. A quality of 1 produces a single centered exposure. A quality of 2 takes four spatial samples. Higher values integrate separate shutter, pupil and sensor samples. For example, `./suv 450 60 1280 1 3` computes three samples for each of the last 60 frames of the cut.

The program is deterministic for any starting frame. Copy only the headers, `main.cpp`, `build.sh` and `render.sh` to reproduce it in a clean folder. No reference, asset, cache, network connection or input file is opened by the renderer. FFmpeg receives the rendered RGB stream.

## Construction

- `core.hpp` implements the vector math, procedural fields, depth buffer and perspective-correct rasterizer.
- `drive.hpp` and `shot.hpp` describe the road survey and chase rig. Measured changes in bearing, scale, elevation, roll and body motion are interpolated continuously.
- `truck.hpp` builds the chassis, rolling wheels, suspension, spare, alloy vents, lamp housings, door fittings, visor lettering, rails and cargo case. An orthographic depth pass casts the vehicle shadow. `rear_glass.hpp` traces reflected geometry and samples the environment from the glass.
- `ground.hpp`, `washed_road.hpp` and `opening.hpp` define the graded road, granular material and eroded drainage channels. `fault.hpp`, `east_face.hpp`, `strata.hpp` and `talus.hpp` build the rock face, folded beds, broken ledges and detached rock fragments.
- `forest.hpp`, `understory.hpp`, `verge.hpp` and `awns.hpp` grow the trees, jointed leaf shoots, dry stems and ground litter. `divide.hpp`, `west_range.hpp` and `western.hpp` define the overlapping ranges behind the valley and their tree lines.
- `sunspace.hpp`, `radiance.hpp`, `sun.hpp`, `shade.hpp` and `canopy.hpp` calculate solar visibility, canopy shade and skylight. The roof, wheels, suspended dust and ground receive light separately.
- `wake.hpp` advances tire parcels on a 120 Hz clock. `draught.hpp` and `shear.hpp` describe the pressure vortices and fine fractions. `dust.hpp` integrates extinction and self-shadowing to the depth of the scene. `exposure.hpp` and `optics.hpp` integrate the finite aperture and 13.4 ms shutter.

## Comparing the cut

The reference was used for offline observation and physical measurements. This is a reconstruction. The distant ridge, open sky and spacing of pines differ in the opening. The truck catches stronger highlights on the spare and rack. The dust sheets break up and spread at different moments, particularly where the vehicle passes under the fork. The Sora watermark is excluded.

Compare frame 390 at 1.00 seconds in this cut to 13.00 seconds in the reference. Frame 450 at 3.00 seconds shows the canopy crossing. Frame 498 at 4.60 seconds shows the gravel on the right shoulder after the bend.

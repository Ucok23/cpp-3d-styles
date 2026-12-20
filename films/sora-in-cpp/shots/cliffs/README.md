# Big Sur · C++ reference study

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/05-big-sur.mp4) · [How a moving grid follows a breaking wave](roller.hpp)

![White surf breaking below the coastal highway](frame.jpg)

This five-second cut covers source frames 60 through 209 inclusive, from 2.000 s up to 7.000 s. The silent film has 150 frames at 1920 × 1088 and 30 frames per second. All terrain, architecture, vegetation, motion, surf, lighting, and texture are synthesized from C++ code. The renderer reads no content files.

## Rebuild

Use a C++20 compiler and a recent FFmpeg with libx264 plus ffprobe. Both scripts switch to their own directory.

```bash
./build.sh
./cliffs 60 3 > /dev/null
./render.sh 120 8 breaker.mp4
./render.sh
```

The executable and render script take an absolute, zero-based source frame and count. The default range starts at frame 60 and ends after frame 209. Explicit arguments can also render diagnostic ranges in the original 256-frame timeline. It writes tightly packed, top-down RGB24 to standard output, with diagnostics on standard error. The raw benchmark above discards three full-size frames. The third command encodes eight full-size frames from the middle of the wave. The fluid solver advances through preceding times even when only a short range is requested. Running `render.sh` without arguments rebuilds and writes `final.mp4`.

For a smaller pressure-solver proof use `./cliffs 60 150 960 1 flow` for 960 × 544 RGB24. The optional parameters after count set width, temporal step, and rendering mode. The default `flow` mode uses 47 cm cells and samples every output pixel at native resolution. The optional `master` mode uses 38 cm cells and four image samples per pixel. The modes `native`, `cinema` and `fast` substitute an analytic crest for terrain and lighting checks.

## Method

A cubic camera path follows the orbit estimated from the lighthouse, road, reefs and tall offshore stack. The bluff has separate contours at the waterline, rock shelves and rim. The cliff combines an eroded surface with individual wedges of stone set into slanting beds. Separate canopies cast shadows down the face. Several directional visibility passes estimate sunlight, sky illumination and reflected colour. The tiny figures by the lighthouse move on the graded terrace.

Three wind-wave spectra travel at gravity and capillary phase speeds. A second view of the geometry below the waterline supplies broken reflections of the shore. Two overhead views measure the submerged reef and the distance to dry land.

The primary breaker turns over inside a moving volume. Particles carry momentum and air content. A face-centred pressure solver projects their velocities against each other and the submerged reef. A reconstructed free surface encloses the curling lip. A separate 60 Hz shallow-water solver drives run-up, impact jets and wetness. A wider grid transports bubbles in the outgoing current and returning wash. A separate 33 cm grid carries the thin foam sheets with a bounded cubic interpolant.

A software rasterizer samples the scene at 1920 × 1088. The camera model integrates the footprint of each output pixel over an estimated 144° shutter and compresses the highlights. At the curling crest, local water velocity supplies the motion blur. FFmpeg encodes the resulting frames.

This is an independently synthesized reconstruction. The fractures, shrubs, foam, small rocks and their shadows differ from the source. The camera path and surf timing approximate the source. The original watermark is omitted.

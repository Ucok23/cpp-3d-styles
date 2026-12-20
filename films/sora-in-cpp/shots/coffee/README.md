# Ships in coffee

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/01-ships-in-coffee.mp4) · [How each hull leaves a wake](circulation.hpp)

![Two miniature sailing ships in foaming coffee](frame.jpg)

A five-second C++20 study of two miniature sailing ships in a cup of coffee. The delivered frames cover **5.600 to 10.600 seconds** of the original. The first rendered frame is source exposure 168. The last is exposure 317 at 10.5667 seconds. All geometry, textures, light and motion are computed from source code. The renderer has no runtime image, footage, font, model, texture or motion-file inputs.

## Reproduce

Use Clang, the C++20 standard library, Bash, FFmpeg with libx264, and ffprobe. The clean build needs only the .cpp, .hpp and .sh files in this directory.

```sh
./render.sh                           # 150 frames, 1920 × 1080 at 30 fps
FIRST=192 COUNT=15 ./render.sh excerpt.mp4
WIDTH=960 SSAA=1 EXPOSURES=1 FIRST=168 COUNT=150 ./render.sh rehearsal.mp4

./build.sh
./coffee 1920 1080 192 8 1 2 2 >/dev/null
```

`FIRST` always addresses the original 450-frame scene. `COUNT` sets how many frames to render. The C++ arguments are width, height, zero-based first frame, count, stride, geometry samples per axis and shutter samples. The last three are optional. The release script uses one render worker and one encoder thread, both at low priority. It streams RGB24, encodes silent H.264 with BT.709 color metadata, checks the decoded frame count, then replaces the destination.

The delivered MP4 is a frame-accurate excerpt from a longer native C++ render. The script renders those same 150 exposures directly. H.264 compression can differ slightly between the two encodes.

## Construction

- `blocking.hpp` choreographs heading, heel, trim, apparent scale and deck sightlines. Controls were fitted to hand-observed mast, gun, sail and bowsprit landmarks.
- `ship.hpp`, `blackdeck.hpp`, `silverdeck.hpp` and `brigging.hpp` build bent strakes, rails, planked wells, spars, tackles, suspended weights, wind-loaded cloth and working flags in three dimensions. `surface.hpp` and `blackFinish.hpp` shade the materials. The skull and braid emblems are mathematical strokes in sail coordinates.
- `circulation.hpp` integrates a shallow-water model at 120 Hz with moving displacement boundaries under both hulls. Foam packets are advected in the current. Seeking to a later starting frame advances these dynamics from the same initial state.
- `current.hpp`, `waves.hpp`, `sea.hpp`, `suspension.hpp` and `breaker.hpp` model travelling swells, the pressure ridges and the foam film stretched between the wakes. `swell.hpp` supplies both the occluding crest and the pressure sampled by each hull during the second pass. `returning.hpp` shades its draining face.
- `window.hpp` and `skylight.hpp` calculate the daylight reflected in the liquid. `spray.hpp` and `jets.hpp` trace bubbles and droplets.
- `raster.hpp` resolves subpixel visibility and contact with the moving liquid. `shimmer.hpp` casts reflected rays at the vessels. `softbox.hpp` integrates window light, indirect illumination and soft contact shadows. `optics.hpp` resolves the macro focus planes and integrates two exposures over a 168-degree shutter.

This is a reconstruction. Individual ripples, bubbles, sail markings, fine rigging and fittings differ. The source briefly holds its motion every sixth frame. The C++ simulation advances uniformly at 30 fps. The far ship’s changing proportions and the cup’s shifting shape are interpreted with animated geometry. The reference watermark is omitted.

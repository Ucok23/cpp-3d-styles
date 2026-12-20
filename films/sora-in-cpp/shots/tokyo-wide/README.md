# Tokyo at night · Wide walk

[All shots](../../README.md#the-shots) · [Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/extra-tokyo-wide.mp4) · [How heel strikes set the rhythm of the walk](performance.hpp)

![A woman in a red dress walking along a wet Tokyo street](frame.jpg)

This C++20 scene follows the full-body shot in [OpenAI’s Tokyo walk](https://openai.com/index/sora/) from 12 through 17 seconds. It renders 150 frames at 1920 × 1080 and 30 fps. It shares the [Tokyo renderer](../tokyo/tokyo.cpp) with the portrait. Keep the two folders side by side. This build uses its own [performance](performance.hpp) and [wardrobe](wardrobe.hpp) for frames 0 through 1097.

Run `./render.sh` from this directory on a Mac with Clang and FFmpeg. The result is `final.mp4`. For a shorter sample use `./render.sh 365 45 sample.mp4`. After `./build.sh`, the command `./tokyo 365 1 1920 > frame.rgb` emits one RGB24 frame.

The heel contact times, the width of each step and the change of direction are keyed in the gait and wardrobe code. The knee follows a two-link solve between hip and ankle. Foot angle, shoulder rotation, the load of the bag and skirt movement change through each step. The street, the figures, rain reflections, clothing, lettering and camera are constructed in code. The renderer reads no external visual assets.

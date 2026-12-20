# Sora in C++

[**Watch the 45-second film with sound**](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/sora-in-cpp.mp4) · [Download the source ZIP](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/sora-in-cpp-source.zip) · [Music and editor](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/sora-in-cpp-music.zip) · [All downloads](https://github.com/petergpt/cpp-3d-styles/releases/tag/sora-in-cpp-v1.0.0)

What makes two toy ships feel heavy enough to move the coffee? How does a passing wall change the face reflected in a train window? We took nine scenes from [OpenAI’s Sora launch](https://openai.com/index/sora/) and rebuilt them in C++, five seconds at a time.

Each renderer builds the scene and draws the frames on the CPU. We studied the originals for framing, timing and movement. No input video, textures, models, fonts or other visual assets are needed to render. The stills below come from the C++ clips.

## The shots

Pick a frame for build instructions or follow the link below its title to the code. Each individual MP4 is silent and runs for 150 frames at 30 fps. The wide Tokyo walk is a separate angle outside the nine-shot edit.

| Frame | Shot and source | Clip |
| --- | --- | --- |
| [<img src="shots/coffee/frame.jpg" width="196" alt="Two miniature sailing ships in foaming coffee">](shots/coffee/README.md) | **0:00 · [Ships in coffee](shots/coffee/README.md)**<br>[How each hull leaves a wake](shots/coffee/circulation.hpp)<br>`coffee` · 1920 × 1080 · frames 168–317 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/01-ships-in-coffee.mp4) |
| [<img src="shots/train/frame.jpg" width="196" alt="A passenger reflected over passing rooftops">](shots/train/README.md) | **0:05 · [Tokyo train reflections](shots/train/README.md)**<br>[How the train window bends a reflection](shots/train/glass.hpp)<br>`train` · 1280 × 720 · frames 60–209 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/02-train-reflections.mp4) |
| [<img src="shots/paris/frame.jpg" width="196" alt="A man in a cap with light on his glasses">](shots/paris/README.md) | **0:10 · [Man by the window](shots/paris/README.md)**<br>[How the lip curves beneath the moustache](shots/paris/mouth.h)<br>`paris` · 1920 × 1080 · frames 315–464 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/03-man-by-the-window.mp4) |
| [<img src="shots/candle/frame.jpg" width="196" alt="A small furry creature reaching for a flame">](shots/candle/README.md) | **0:15 · [The creature and the candle](shots/candle/README.md)**<br>[How the fingers curl near the flame](shots/candle/paw.hpp)<br>`candle` · 1920 × 1088 · frames 15–164 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/04-candle.mp4) |
| [<img src="shots/cliffs/frame.jpg" width="196" alt="White surf breaking below the coastal highway">](shots/cliffs/README.md) | **0:20 · [Big Sur](shots/cliffs/README.md)**<br>[How a moving grid follows a breaking wave](shots/cliffs/roller.hpp)<br>`cliffs` · 1920 × 1088 · frames 60–209 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/05-big-sur.mp4) |
| [<img src="shots/mammoths/frame.jpg" width="196" alt="Three mammoths walking through snow">](shots/mammoths/README.md) | **0:25 · [Woolly mammoths](shots/mammoths/README.md)**<br>[How a footfall shifts weight through the shoulders](shots/mammoths/kinetics.h)<br>`mammoths` · 1920 × 1080 · frames 150–299 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/06-mammoths.mp4) |
| [<img src="shots/suv/frame.jpg" width="196" alt="Dust trailing a white SUV on a forest road">](shots/suv/README.md) | **0:30 · [Mountain road](shots/suv/README.md)**<br>[How dust spreads behind the wheels](shots/suv/dust.hpp)<br>`suv` · 1280 × 720 · frames 360–509 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/07-mountain-road.mp4) |
| [<img src="shots/tokyo/frame.jpg" width="196" alt="Street lights reflected in a woman’s sunglasses">](shots/tokyo/README.md) | **0:35 · [Tokyo at night](shots/tokyo/README.md)**<br>[How the glasses sit on the moving face](shots/tokyo/eyewear.hpp)<br>`tokyo` · 1920 × 1080 · frames 1470–1619 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/08-tokyo-at-night.mp4) |
| [<img src="shots/treadmill/frame.jpg" width="196" alt="A runner and a treadmill against a black background">](shots/treadmill/README.md) | **0:40 · [Running backwards](shots/treadmill/README.md)**<br>[How each foot lands and rolls off the belt](shots/treadmill/strides.h)<br>`treadmill` · 1920 × 1080 · frames 0–149 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/09-treadmill.mp4) |
| [<img src="shots/tokyo-wide/frame.jpg" width="196" alt="A woman in a red dress walking along a wet Tokyo street">](shots/tokyo-wide/README.md) | **Extra · [Tokyo, wide walk](shots/tokyo-wide/README.md)**<br>[How heel strikes set the rhythm of the walk](shots/tokyo-wide/performance.hpp)<br>`tokyo-wide` · 1920 × 1080 · frames 360–509 | [MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/extra-tokyo-wide.mp4) |

## Render a frame

Use Python 3.9+, Bash, a C++20 compiler, FFmpeg with libx264 and ffprobe. The score also uses Node.js. No package installation is required once those tools are available. The release was built on Apple silicon with Apple Clang 21, FFmpeg 8.1.2 and Node 24.

From `films/sora-in-cpp` or the extracted `sora-in-cpp` folder, try the reflection as the passenger comes into view.

```sh
python3 tools/film.py --list
python3 tools/film.py train --frame 70
```

Open `out/train-070.png`. The frame number here is relative to the five-second clip, so frame 70 is frame 130 on the original clock. To print the whole clip, run `python3 tools/film.py train`. It writes `shots/train/final.mp4`.

## Render a longer range

Eight scenes have additional motion in the same C++ code. These ranges use absolute frame numbers at 30 fps. The five-second selections above are the finished clips. Framing, motion and detail outside those selections can vary.

```sh
python3 tools/extend.py --list
python3 tools/extend.py coffee --start 90 --count 300
python3 tools/extend.py tokyo --start 1068 --count 60
```

The first render gives ten seconds of the ships. The second spans the cut from the wide walk to the portrait on frame 1098. Omit both options to render a scene’s entire available range. The command writes a silent MP4 in `out/` and leaves existing prints intact. Keep `shots/tokyo` and `shots/tokyo-wide` together. They share a renderer with separate motion and clothing for each angle.

| Scene | Available source frames, inclusive | Duration |
| --- | ---: | ---: |
| Ships in coffee | 0–449 | 15.00 s |
| Train reflections, candle, Big Sur | 0–255 each | 8.53 s each |
| Man by the window, mountain road | 0–599 each | 20.00 s each |
| Tokyo, wide and close together | 0–1798 | 59.97 s |
| Running backwards | 0–598 | 19.97 s |
| Mammoths | 150–299 | 5.00 s |

## Rebuild the film and music

The quickest route is to put the nine numbered MP4s in a folder named `clips`, keeping their filenames. The first command below synthesises the score, puts chapter marks at the cuts and writes `out/sora-in-cpp.mp4`. The second renders all nine scenes from scratch, which can take hours. Choose one.

```sh
python3 tools/film.py --assemble --clips ./clips
python3 tools/film.py --all
```

The edit runs for 1,350 frames at 1920 × 1080. The train and mountain road are enlarged from 720p. The two 1088-line shots are fitted without cropping. Add `--score silent` to omit the music and skip Node.js.

[The Weight of Water](music/the-weight-of-water.md) follows the cut from the splash at frame 85 to the final footfalls. Run `node music/render.cjs` for the 24-bit, 48 kHz stereo WAV and an offline score editor in `out/`. Open `the-weight-of-water.html` in a browser or change the [composition](music/the-weight-of-water.cjs) and render again.

## Check a build

- `python3 tools/film.py --proof` compiles each renderer and checks one native frame per clip against the raw pixel hashes in [shots.json](shots.json). Compiler and CPU differences can change individual pixels. Compare the PNGs in `out/` with the stills above if a hash differs.
- The [release checksums](https://github.com/petergpt/cpp-3d-styles/releases/download/sora-in-cpp-v1.0.0/SHA256SUMS) identify the exact downloads. New H.264 encodes may differ even when the raw frames match.
- To compare against a reference you have locally, use `python3 tools/compare.py train /path/to/train-window.mp4 out/pair.mp4 --clip clips/02-train-reflections.mp4`. Supply the full 30 fps reference at the listed dimensions. The tool lines up the source on the left and the C++ render on the right.

## Licence

The [MIT licence](LICENSE) covers the code, documentation, original C++ film, individual renders, stills, music and editor, including copies in the [release](https://github.com/petergpt/cpp-3d-styles/releases/tag/sora-in-cpp-v1.0.0). Include the copyright and permission notice when redistributing copies or substantial portions.

This is an independent study. OpenAI’s footage and logos are excluded from the release and the licence. No rights to third-party material, trademarks or a person’s likeness are granted.

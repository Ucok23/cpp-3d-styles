# The Weight of Water

Original 45-second instrumental cue for *Sora in C++*. Start the first sample on frame 0 at 30 fps. The first horn call rises D to A, leans into B♭ and falls to F. Over the coast, B natural and F♯ brighten the same shape.

| Seconds | Frame | Picture and score |
|---:|---:|---|
| 0.000 | 0 | The ships meet low horns, brass and rolling drums in D minor. |
| 2.833 | 85 | A wave hits on the wide B♭ chord and drum flam. |
| 5.000 | 150 | Short cello bows pick up the motion of the passing train. |
| 7.300 | 219 | The window darkens and opens. Air crosses into a piano chord. |
| 10.000 | 300 | The portrait stops the rhythm. The piano carries the horn call. |
| 15.000 | 450 | An upward roll and divided strings catch the candlelight. |
| 17.000 | 510 | The paw reaches. A first glimpse of G major fades into the breath before the coast. |
| 20.000 | 600 | Full brass and strings take the call to open water. |
| 25.000 | 750 | Low skins and bowed basses mark the mammoths. Eight strokes move closer together. |
| 30.000 | 900 | The SUV takes over with quick divided running figures and a rising countermelody. |
| 35.000 | 1050 | Tokyo strips away the orchestra for a wide, cool F♯ minor chord and a syncopated pulse. |
| 40.000 | 1200 | Running rhythm brings back the brass call in D major. |
| 43.846 | ≈1315 | One last full chord, then the natural tail fades through frame 1349. |

The cut grid is in seconds. The music changes speed inside it, including a 96 BPM pulse for Tokyo and 13 equal subdivisions across the runner's five seconds.

## Sources

The [score](the-weight-of-water.cjs) includes the drum, sub-bass, air, stick and electronic voices. The [synthesis engine](engine.cjs) supplies strings, brass and piano. All the sound comes from code. The picture sets the timings.

Run `node music/render.cjs` from the film directory to make a 48 kHz stereo WAV and an editable, offline browser session. Open `out/the-weight-of-water.html` to try a change to the score.

#!/bin/bash
# Usage ./render.sh [first_frame [count [path.mp4 [moments]]]]
# The production renderer reads no files and writes top-to-bottom RGB24.
set -euo pipefail
cd "$(dirname "$0")"
first=${1:-150}
count=${2:-150}
moments=${4:-1}
if ! [[ "$first" =~ ^[0-9]+$ && "$count" =~ ^[0-9]+$ ]]; then
  echo "Provide integer frame numbers" >&2
  exit 2
fi
if [[ "$moments" != 1 && "$moments" != 3 ]]; then
  echo "Choose one or three shutter samples" >&2
  exit 2
fi
if (( count < 1 || first < 150 || first + count > 300 )); then
  echo "Range must be within source frames 150 through 299" >&2
  exit 2
fi
if (( first == 150 && count == 150 )); then
  out=${3:-final.mp4}
else
  out=${3:-range-$first-$count.mp4}
fi
if [[ "$out" != *.mp4 ]]; then
  echo "Output needs an .mp4 extension" >&2
  exit 2
fi
tmp=${out%.mp4}.part-$$.mp4
trap 'if [ -e "$tmp" ]; then unlink "$tmp"; fi' EXIT
nice -n 6 ./build.sh
unset NO_LAND NO_FUR NO_CLOUD SOLO MASK NO_BOUNCE ALL_STRANDS ALL_SAMPLES FRESH_SNOW FRESH_EDDIES NO_SHEEN NO_WHORL RIGID_LOCKS
nice -n 6 ./render "$first" "$count" 2 1 1 "$moments" | nice -n 6 ffmpeg -nostdin -v error -xerror -threads 1 -f rawvideo -pixel_format rgb24 \
 -video_size 1920x1080 -framerate 30 -i pipe:0 -an -filter_threads 1 \
 -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p,setsar=1' \
 -c:v libx264 -threads 1 -preset veryfast -crf 15 -g 60 -colorspace bt709 -color_primaries bt709 -color_trc bt709 \
 -movflags +faststart "$tmp"
frames=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$tmp")
if [[ "$frames" != "$count" ]]; then
  echo "Encoder received $frames frames, expected $count. Retained any previous print." >&2
  exit 1
fi
mv -f "$tmp" "$out"

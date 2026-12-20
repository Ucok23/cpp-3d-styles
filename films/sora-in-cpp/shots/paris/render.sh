#!/bin/bash
# Standalone silent H.264 print. No source folder or content files are needed.
set -euo pipefail
cd "$(dirname "$0")"
first=${1:-315}
count=${2:-150}
out=${3:-final.mp4}
width=${4:-1920}
quality=${5:-3}
if [[ ! "$count" =~ ^[1-9][0-9]*$ || "$count" -gt 150 ]]; then
  echo 'Use a frame count from 1 to 150.' >&2
  exit 2
fi
height=$((width*9/16))
if [[ "$out" == "final.mp4" && ( "$first" != "315" || "$count" != "150" || "$width" != "1920" ) ]]; then
  echo 'Name the test print separately, e.g. ./render.sh 369 30 test.mp4' >&2
  exit 2
fi
tmp="${out%.mp4}.tmp-$$.mp4"
exe="./portrait-$$"
trap 'for f in "$tmp" "$exe"; do if [ -f "$f" ]; then unlink "$f"; fi; done' EXIT
./build.sh "$exe"
nice -n 5 "$exe" "$first" "$count" "$width" 0 "$quality" | nice -n 5 ffmpeg -nostdin -v error -xerror -f rawvideo -pixel_format rgb24 -video_size "${width}x${height}" -framerate 30 -i pipe:0 -an \
 -filter_threads 1 -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p,setsar=1' \
 -c:v libx264 -threads 1 -preset veryfast -crf 15 -g 30 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -bsf:v h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1 -movflags +faststart "$tmp"
actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$tmp")
if [[ "$actual" != "$count" ]]; then echo "Frame count was $actual, expected $count" >&2; exit 1; fi
mv -f "$tmp" "$out"

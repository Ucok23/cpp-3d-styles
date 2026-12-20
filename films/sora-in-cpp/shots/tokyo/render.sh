#!/bin/bash
# Optional short proof: ./render.sh 1548 18 turn.mp4
set -euo pipefail
cd "$(dirname "$0")"
case $# in
  0) first=1470; count=150; out="final.mp4";;
  3) first=$1; count=$2; out=$3
     if [[ "${out##*/}" == final.mp4 || "$out" != *.mp4 || "$out" == -* ]]; then
        echo 'Give the test clip its own .mp4 name.' >&2; exit 2
     fi;;
  *) echo 'Use ./render.sh or ./render.sh START COUNT OUTPUT.mp4' >&2; exit 2;;
esac
command -v ffmpeg >/dev/null
command -v ffprobe >/dev/null
./build.sh
tmp="${out%.mp4}.writing-$$.mp4"
trap 'if [ -e "$tmp" ]; then unlink "$tmp"; fi' EXIT
./tokyo "$first" "$count" 1920 |
  ffmpeg -nostdin -v error -xerror -f rawvideo -pixel_format rgb24 -video_size 1920x1080 -framerate 30 -i pipe:0 -an \
    -filter_threads 1 -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p,setsar=1' \
    -c:v libx264 -threads 1 -preset veryfast -crf 16 -g 60 -colorspace bt709 -color_primaries bt709 -color_trc bt709 \
    -movflags +faststart "$tmp"
actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$tmp")
if [[ "$actual" != "$count" ]]; then
    echo "Got $actual frames, expected $count. Keeping the previous film." >&2; exit 1
fi
mv -f "$tmp" "$out"

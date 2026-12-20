#!/bin/bash
# Usage: ./render.sh [first_frame [count [output.mp4 [oblique_offset]]]]
set -euo pipefail
cd "$(dirname "$0")"
first=${1:-0}
count=${2:-$((150 - first))}
out=${3:-final.mp4}
angle=${4:-0}
samples=${SHUTTER_SAMPLES:-5}
# All offsets are absolute frame numbers on the original timeline.
if (( first < 0 || count < 1 || count > 150 || first + count > 599 )); then
    printf '%s\n' 'Choose a valid range of up to 150 frames on the original timeline.' >&2
    exit 2
fi
if [[ "$out" == final.mp4 && ( "$first" != 0 || "$count" != 150 || "$angle" != 0 ) ]]; then
    printf '%s\n' 'Please use a distinct output filename for a short test.' >&2
    exit 2
fi
[ -x ./treadmill ] || ./build.sh
for s in treadmill.cpp *.h; do if [[ "$s" -nt ./treadmill ]]; then ./build.sh; break; fi; done
tmp="${out%.mp4}.working-$$.mp4"
trap 'if [ -e "$tmp" ]; then unlink "$tmp"; fi' EXIT
nice -n 8 ./treadmill "$first" "$count" "$angle" "$samples" |
nice -n 8 ffmpeg -nostdin -v error -xerror -f rawvideo -pixel_format gray -video_size 1920x1080 -framerate 30 -i pipe:0 -an \
    -filter_threads 1 -vf 'scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p,lutyuv=u=128:v=128,setsar=1,setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709' \
    -c:v libx264 -preset veryfast -threads 1 -g 60 -crf 15 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart "$tmp"
actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$tmp")
[ "$actual" = "$count" ]
mv -f "$tmp" "$out"

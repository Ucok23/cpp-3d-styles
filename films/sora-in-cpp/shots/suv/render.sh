#!/bin/bash
# Build an independent C++ renderer and stream a contiguous full-size range.
# FIRST is absolute on the original 30 fps clock. Last argument controls H.264 constant quality.
set -euo pipefail
cd "$(dirname "$0")"
first=${1:-360}
count=${2:-150}
out=${3:-final.mp4}
crf=${4:-15}
[[ $first =~ ^[0-9]+$ && $count =~ ^[0-9]+$ && $out == *.mp4 ]] || exit 2
first=$((10#$first))
count=$((10#$count))
(( first >= 0 && first < 600 )) || exit 2
if (( $# < 2 && first+count > 600 )); then count=$((600-first)); fi
(( count > 0 && count <= 150 && first+count <= 600 )) || exit 2
./build.sh
tmp="${out%.mp4}.part-$$.mp4"
trap 'if [ -e "$tmp" ]; then unlink "$tmp"; fi' EXIT
nice -n 6 ./suv "$first" "$count" | nice -n 6 ffmpeg -nostdin -v error -xerror -f rawvideo -pixel_format rgb24 -video_size 1280x720 -framerate 30 -i pipe:0 -an \
  -filter_threads 1 -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p,setsar=1' \
  -c:v libx264 -threads 1 -preset veryfast -crf "$crf" -g 60 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart "$tmp"
actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$tmp")
[[ "$actual" == "$count" ]] || exit 3
mv -f "$tmp" "$out"

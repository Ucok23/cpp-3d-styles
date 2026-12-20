#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
first=${1:-60}
count=${2:-$((210-first))}
dest=${3:-final.mp4}
if [[ "$dest" == "final.mp4" && ("$first" != "60" || "$count" != "150") ]]; then dest="sample-$first-$count.mp4"; fi
tmp="${dest%.mp4}.part-$$.mp4"
trap 'if [ -e "$tmp" ]; then unlink "$tmp"; fi' EXIT
./build.sh
./train "$first" "$count" | ffmpeg -nostdin -v error -xerror -threads 1 -f rawvideo -pixel_format rgb24 -video_size 1280x720 -framerate 30 -i pipe:0 -an -filter_threads 1 -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p,setsar=1' -c:v libx264 -threads 1 -preset veryfast -crf 15 -g 60 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart "$tmp"
actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$tmp")
[[ "$actual" == "$count" ]]
mv -f "$tmp" "$dest"

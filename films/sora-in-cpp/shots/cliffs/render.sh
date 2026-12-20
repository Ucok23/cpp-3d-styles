#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
first=${1:-60}
if ! [[ "$first" =~ ^[0-9]{1,3}$ && "${2:-1}" =~ ^[0-9]{1,3}$ ]]; then
 echo "Frame indices and counts must be decimal numbers." >&2
 exit 2
fi
first=$((10#$first))
if [ -n "${2:-}" ]; then count=$((10#$2)); else count=$((210-first)); fi
out=${3:-final.mp4}
if ((first<0 || count<1 || first+count>256)); then echo "Choose a range within frames 0 through 255." >&2;exit 2; fi
tmp="${out%.mp4}.writing-$$.mp4"
trap 'if [ -e "$tmp" ]; then unlink "$tmp"; fi' EXIT
nice -n 6 ./build.sh
nice -n 6 ./cliffs "$first" "$count" | \
 nice -n 6 ffmpeg -nostdin -v error -xerror -f rawvideo -pixel_format rgb24 -video_size 1920x1088 -framerate 30 -i pipe:0 -an \
  -filter_threads 1 -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p,setsar=1' \
  -c:v libx264 -threads 1 -preset fast -crf 15 -g 60 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart "$tmp"
actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$tmp")
if [ "$actual" != "$count" ]; then echo "Render incomplete. Previous output preserved." >&2; exit 1; fi
mv -f "$tmp" "$out"

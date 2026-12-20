#!/bin/bash
# Build without any reference path or content files. Native RGB goes directly to the encoder.
set -euo pipefail
cd "$(dirname "$0")"
# Absolute source frames. The selected five seconds are [15,165).
first=${1:-15}
count=${2:-150}
out=${3:-final.mp4}
if ! [[ $first =~ ^[0-9]+$ && $count =~ ^[0-9]+$ ]] || (( first < 0 || count < 1 || first+count > 256 ));then
 echo "usage: ./render.sh [first_frame frame_count output.mp4]" >&2
 exit 2
fi
if [[ $out == final.mp4 && ( $first != 15 || $count != 150 ) ]]; then
 echo "Choose a separate filename for a render outside the selected cut." >&2
 exit 2
fi
tmpdir=$(mktemp -d "${TMPDIR:-/tmp}/candlestudy.XXXXXX")
tmp="${out%.mp4}.encoding-$$.mp4"
trap 'if [[ -e $tmp ]]; then unlink "$tmp"; fi; if [[ -e "$tmpdir/render" ]]; then unlink "$tmpdir/render"; fi; rmdir "$tmpdir"' EXIT
./build.sh "$tmpdir/render"
nice -n 5 "$tmpdir/render" "$first" "$count" 1920 2 |
 nice -n 5 ffmpeg -nostdin -loglevel error -xerror -f rawvideo -pix_fmt rgb24 -video_size 1920x1088 -framerate 30 -i pipe:0 -an \
 -filter_threads 1 -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p,setsar=1' \
 -c:v libx264 -threads 1 -preset fast -crf 14 -g 60 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart "$tmp"
actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$tmp")
if [[ $actual != "$count" ]]; then echo "Frame count mismatch. Previous output preserved." >&2;exit 1;fi
mv -f "$tmp" "$out"

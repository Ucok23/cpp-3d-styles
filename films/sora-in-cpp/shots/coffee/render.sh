#!/bin/bash
# A self-contained, reproducible pipe. No reference material is read.
# FIRST is always an absolute, zero-based exposure in the 450-frame scene.
# The delivered five-second section runs from exposure 168 through 317.
set -euo pipefail
cd "$(dirname "$0")"
width=${WIDTH:-1920}
height=$(( width * 9 / 16 ))
first=${FIRST:-168}
count=${COUNT:-150}
ss=${SSAA:-2}
shutter=${EXPOSURES:-2}
priority=${PRIORITY:-5}
dest=${1:-final.mp4}
tmp="${dest%.mp4}.work-$$.mp4"
trap 'if [ -f "$tmp" ]; then unlink "$tmp"; fi' EXIT
nice -n "$priority" ./build.sh
nice -n "$priority" ./coffee "$width" "$height" "$first" "$count" 1 "$ss" "$shutter" |
 nice -n "$priority" ffmpeg -nostdin -v error -xerror -f rawvideo -pix_fmt rgb24 -s "${width}x${height}" -framerate 30 -i pipe:0 -an \
 -filter_threads 1 -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p,setsar=1,setparams=range=limited:color_primaries=bt709:color_trc=bt709:colorspace=bt709' \
 -c:v libx264 -crf "${CRF:-15}" -preset veryfast -threads 1 -colorspace bt709 -color_trc bt709 -color_primaries bt709 -g 60 \
 -bsf:v h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1 -movflags +faststart "$tmp"
got=$(nice -n "$priority" ffprobe -threads 1 -v error -count_frames -select_streams v:0 -show_entries stream=nb_read_frames -of default=nw=1:nk=1 "$tmp")
if [[ $got != "$count" ]]; then
 echo "Incomplete stream. Expected $count frames, found $got." >&2
 exit 1
fi
mv -f "$tmp" "$dest"

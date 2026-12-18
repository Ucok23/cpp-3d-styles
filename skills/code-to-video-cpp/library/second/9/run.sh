#!/usr/bin/env bash
set -euo pipefail

# Portable C++ driver. $CXX, otherwise clang++, otherwise g++.
# In a checkout, tools/cxx drops Apple-only flags on other systems.
cxx() {
  if [ -z "${_CXX_TOOL:-}" ]; then
    _cxx_dir=$PWD
    while [ ! -f "$_cxx_dir/tools/cxx" ] && [ "$_cxx_dir" != "/" ]; do
      _cxx_dir=$(dirname "$_cxx_dir")
    done
    _CXX_TOOL=$_cxx_dir/tools/cxx
  fi
  if [ -f "$_CXX_TOOL" ]; then
    "$_CXX_TOOL" "$@"
  else
    if [ -z "${CXX:-}" ]; then
      if command -v clang++ >/dev/null 2>&1; then
        CXX=clang++
      elif command -v g++ >/dev/null 2>&1; then
        CXX=g++
      else
        echo "Need clang++ or g++. Set CXX to a C++20 compiler." >&2
        return 1
      fi
    fi
    if [ "$(uname -s)" != Darwin ]; then
      case " $* " in
        *" -framework "*|*" -fobjc-arc "*)
          echo "This build uses Apple frameworks or Objective-C (Core Graphics, Core Text, Metal, or Foundation)." >&2
          echo "It compiles on macOS with Xcode. There is no Linux fallback for this target." >&2
          echo "See README.md under Linux for the studies and shots that build here." >&2
          return 1
          ;;
      esac
      _cxx_narrow=
      case "$($CXX --version 2>&1)" in
        *clang*) _cxx_narrow=-Wno-c++11-narrowing ;;
      esac
      "$CXX" "$@" $_cxx_narrow
    else
      "$CXX" "$@"
    fi
  fi
}
cd "$(dirname "$0")"
unset HOLD NO_EXPOSURE OBLIQUE STUDY_CONTROL

frames=144
if [[ $# == 0 ]]; then
    first=0
    count=$frames
    out=transfer.mp4
elif [[ $# == 2 && $1 == --preview && $2 =~ ^[0-9]{1,3}$ && 10#$2 -lt $frames ]]; then
    first=$((10#$2))
    count=1
    out=preview-$first.png
else
    echo "Use bash run.sh or bash run.sh --preview FRAME (0 to $((frames-1)))" >&2
    exit 2
fi
if [[ -e $out || -L $out ]]; then
    echo "Move $out or choose a fresh folder before rendering." >&2
    exit 1
fi

temp=$(mktemp -d .render.XXXXXXXX)
trap 'rm -rf "$temp"' EXIT
cxx -std=c++20 -O3 -ffast-math -fno-math-errno -Wall -Wextra -Wno-unused-parameter main.cpp -o "$temp/render"
source_args=(-nostdin -hide_banner -loglevel error -filter_threads 1 -threads 1
             -f rawvideo -pix_fmt rgb24 -s 1024x576 -framerate 24 -i pipe:0 -an)
if [[ $count == 1 ]]; then
    encode=(-frames:v 1 -threads 1 -c:v png)
else
    encode=(-vf scale=out_color_matrix=bt709:out_range=tv,format=yuv420p -c:v libx264 -threads 1 -tune film -preset fast -crf 14 -g 24 -colorspace bt709 -color_trc bt709 -color_primaries bt709 -movflags +faststart -metadata title=Matins)
fi
"$temp/render" 1024 576 "$first" "$count" 2 |
    ffmpeg "${source_args[@]}" "${encode[@]}" "$temp/$out"
if [[ $count != 1 ]]; then
    actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames \
        -of default=nw=1:nk=1 "$temp/$out")
    [[ $actual == "$count" ]] || { echo "Incomplete film" >&2; exit 1; }
fi
ln "$temp/$out" "$out"
echo "$out"

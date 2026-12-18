#!/bin/sh
set -eu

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
build_dir=$(mktemp -d "$PWD/.build.XXXXXX")
trap 'rm -rf -- "$build_dir"' EXIT
TMPDIR="$build_dir" cxx -std=c++17 -O3 -ffp-contract=fast -Wall -Wextra -Wpedantic -DNDEBUG render.cpp -o "$build_dir/render"
sh ../../common/install-score.sh "$build_dir/render"

# Optional standalone AAC mix for this edit.
[ "${1-}" = "--print" ] || exit 0
python3 - <<'PY'
from pathlib import Path
import subprocess,tempfile
with tempfile.TemporaryFile(dir='.') as pcm, open('final-render.txt','wb') as render_log:
    subprocess.run(['./render','57.5'],stdout=pcm,stderr=render_log,check=True)
    assert pcm.tell()==2760000*8,pcm.tell()
    pcm.seek(0)
    with open('final-loudness.txt','wb') as meter:
        subprocess.run(['ffmpeg','-hide_banner','-nostdin','-y','-filter_threads','1',
            '-f','f32le','-ar','48000','-ac','2','-i','pipe:0',
            '-af','ebur128=peak=true:framelog=verbose,adelay=704S:all=1',
            '-c:a','aac','-b:a','256k','-threads','1',
            '-output_ts_offset','-0.014666666666666667','-avoid_negative_ts','disabled',
            '-movie_timescale','48000','-movflags','+faststart',
            '-metadata','title=CONCERTO FOR CELLOPHANE - Sugar Paper C++ Soundtrack',
            'mix.writing.m4a'],stdin=pcm,stderr=meter,check=True)
    Path('mix.writing.m4a').replace('mix.m4a')
PY

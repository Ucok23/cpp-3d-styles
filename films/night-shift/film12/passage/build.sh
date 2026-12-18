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
python3 - <<'PY'
from pathlib import Path
import re, sys, os
root=Path('..')
work=Path('.study')
units=dict(salon='salon.cpp',arras='fray.cpp',garden='main.cpp',red='axis.cpp',sea='main.cpp')
choice="stage"
seen=set()
def emit(dst,raw):
    dst.parent.mkdir(exist_ok=True,parents=True)
    if dst.is_file() and dst.read_bytes()==raw: return
    tmp=dst.with_suffix(dst.suffix+'.%s.tmp'%os.getpid())
    tmp.write_bytes(raw)
    tmp.replace(dst)
def source(rel):
    rel=Path(os.path.normpath(rel))
    if rel in seen:return
    seen.add(rel)
    if rel==Path('dog/dog.hpp'):
        emit(work/rel,b'#pragma once\n#include "../../../hound/dog.hpp"\n')
        return
    if rel.parts[0] not in units or '..' in rel.parts: raise ValueError(rel)
    src=(root/rel).read_bytes();emit(work/rel,src)
    for dep in re.findall(rb'^\s*#\s*include\s*"([^"]+)"',src,re.M):
        source(rel.parent/dep.decode())
for unit,entry in units.items():
    if unit not in ("sea","salon"):continue
    if choice in ('all','stage',unit):
        source(Path(unit)/entry)
        source(Path(unit)/'build.sh')
PY
flags="-std=c++20 -Wno-c++11-narrowing -ffast-math -fno-math-errno -DNDEBUG -O3 -Wno-deprecated-anon-enum-enum-conversion"
out=./.build-$$
trap 'rm -f "$out" "$out.o" "$out.sea.o"' EXIT
cxx $flags -c tide.cpp -o "$out.sea.o"
cxx $flags -c portal.cpp -o "$out.o"
cxx "$out.o" "$out.sea.o" -framework CoreFoundation -framework CoreText -framework CoreGraphics -o "$out"
mv -f "$out" render

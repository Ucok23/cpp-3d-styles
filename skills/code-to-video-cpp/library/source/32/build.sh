#!/bin/bash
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
mkdir -p scratch
objects=()
for source in ./*.cpp; do
    obj=scratch/$(basename "$source" .cpp).o
    rebuild=0
    for path in "$source" build.sh palette.hpp actor.hpp tailor.hpp sala.hpp $(awk -F'"' '/^#include "/ {print $2}' "$source"); do
        if [[ ! -f "$obj" || "$path" -nt "$obj" ]]; then rebuild=1; fi
    done
    if [[ $rebuild == 1 ]]; then
        cxx -std=c++20 -O3 -ffast-math -fno-math-errno -c "$source" -o "$obj"
    fi
    objects+=("$obj")
done
cxx -std=c++20 -O3 "${objects[@]}" -o "scratch/renderer-$$"
mv "scratch/renderer-$$" render

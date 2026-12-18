#!/bin/sh
# Solve the two filmed flows once per source revision. Nothing outside
# this directory is needed, and the cache may be removed and re-baked.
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
export LC_ALL=C
compiler=cxx
opts='-std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG -Wall -Wextra'
mkdir -p .ash
work=$(mktemp -d .ash/work.XXXXXXXX)
trap 'rm -rf "$work"' EXIT
trap 'exit 1' INT HUP TERM
filesum() {
    # shasum on macOS, sha256sum on Linux. Both print the SHA-256 and the name.
    if command -v shasum >/dev/null 2>&1; then
        shasum -a 256 "$@"
    else
        sha256sum "$@"
    fi
}
digest() {
    filesum "$1" > "$work/digest" || return 1
    cut -d' ' -f1 < "$work/digest"
}
signature() {
    "$compiler" $opts -MM "$1.cpp" > "$work/inputs" || return 1
    # Local headers have whitespace-free relative paths.
    deps=$(sed -e '1s/^[^:]*://' -e 's/\\$//' "$work/inputs")
    {
        "$compiler" --version || return 1
        printf '%s\n' "$opts" "$@"
        filesum $deps
    } > "$work/material" || return 1
    digest "$work/material"
}
verify() {
    [ -s "$1" ] && [ -s "$2" ] && [ "$(digest "$1")" = "$(cat "$2")" ]
}
bake() {
    tag=$(signature "$1") || return 1
    file=".ash/$1-$tag.bin"
    if ! verify "$file" "$file.sha"; then
        "$compiler" $opts "$1.cpp" -o "$work/bake" || return 1
        # The integrator writes the index last and reads back every frame.
        "$work/bake" "$work/flow.bin" >&2 || return $?
        digest "$work/flow.bin" > "$work/flow.sha" || return 1
        mv -f "$work/flow.bin" "$file" || return 1
        mv -f "$work/flow.sha" "$file.sha" || return 1
    fi
    printf '%s\n' "$file"
}
high=$(bake advance)
low=$(bake street)
key=$(signature main "$high" "$low")
if ! [ -x render ] || ! verify render ".ash/render-$key.sha"; then
    "$compiler" $opts "-DASH_FILE=\"$high\"" "-DSKIRT_FILE=\"$low\"" main.cpp -o "$work/negative"
    digest "$work/negative" > "$work/negative.sha"
    mv -f "$work/negative" render
    mv -f "$work/negative.sha" ".ash/render-$key.sha"
fi

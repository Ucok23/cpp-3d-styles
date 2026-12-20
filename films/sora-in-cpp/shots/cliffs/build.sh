#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
compiler="${CXX:-clang++}"
flags=(-std=c++20 -O3 -ffast-math)
case "$(uname -m)" in arm64|aarch64) flags+=(-mcpu=native);; x86_64) flags+=(-march=native);; esac
"$compiler" "${flags[@]}" main.cpp -o cliffs

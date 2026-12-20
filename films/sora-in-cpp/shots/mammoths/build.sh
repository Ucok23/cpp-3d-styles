#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
case "$(uname -m)" in arm64|aarch64) arch=-mcpu=native;; *) arch=-march=native;; esac
"${CXX:-clang++}" -O3 -std=c++17 "$arch" -ffast-math -ffp-contract=fast -fno-math-errno -DNDEBUG main.cpp -o render

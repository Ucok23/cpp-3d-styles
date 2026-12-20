#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
"${CXX:-c++}" -std=c++20 -O3 -ffast-math -march=native portrait.cpp -o "${1:-portrait}"

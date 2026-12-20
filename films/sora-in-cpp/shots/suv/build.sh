#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
"${CXX:-clang++}" -std=c++20 -O3 -ffast-math -DNDEBUG -Wall -Wextra main.cpp -o suv

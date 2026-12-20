#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
nice -n 8 "${CXX:-c++}" -std=c++17 -O3 -ffast-math -Wno-unused-parameter -Wall treadmill.cpp -o treadmill

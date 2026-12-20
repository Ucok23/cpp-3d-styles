#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
case "$(uname -m)" in arm64|aarch64) arch=-mcpu=native;; *) arch=-march=native;; esac
nice -n 10 "${CXX:-clang++}" -std=c++20 -O3 -ffast-math "$arch" candle.cpp -o "${1:-candle}"

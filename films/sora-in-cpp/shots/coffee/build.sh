#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
case "$(uname -m)" in arm64|aarch64) arch=-mcpu=native;; *) arch=-march=native;; esac
"${CXX:-clang++}" -O3 "$arch" -ffast-math -std=c++20 -Wall -Wextra -Wno-unused-parameter coffee.cpp -o coffee

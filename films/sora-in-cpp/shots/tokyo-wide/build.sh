#!/bin/sh
set -eu
cd "$(dirname "$0")"
case "$(uname -m)" in arm64|aarch64) arch=-mcpu=native;; *) arch=-march=native;; esac
tmp="./tokyo.compile-$$"
trap 'if [ -e "$tmp" ]; then unlink "$tmp"; fi' EXIT
"${CXX:-clang++}" -std=c++20 -O3 -ffast-math -fno-math-errno "$arch" -DTOKYO_WIDE -I. -I../tokyo ../tokyo/tokyo.cpp -o "$tmp"
mv -f "$tmp" ./tokyo

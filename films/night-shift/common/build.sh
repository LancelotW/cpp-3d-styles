#!/bin/sh
set -eu
cd "$(dirname "$0")"
arch=-march=native
case "$(uname -m)" in arm64|aarch64) arch=-mcpu=native ;; esac
"${CXX:-clang++}" -O3 -std=c++20 "$arch" -ffast-math -DNDEBUG print.cpp -o render.new
mv -f render.new render

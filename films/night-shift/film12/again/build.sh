#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -Wno-c++11-narrowing -Wno-deprecated-anon-enum-enum-conversion \
  -O3 -ffast-math -fno-math-errno -framework CoreFoundation -framework CoreText \
  -framework CoreGraphics again.cpp -o render.tmp
mv render.tmp render

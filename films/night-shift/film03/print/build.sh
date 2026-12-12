#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp="render.tmp.$$"
trap 'rm -f "$tmp"' EXIT
clang++ -O3 -std=c++17 -ffast-math -fno-math-errno -DNDEBUG main.cpp -o "$tmp" \
  -framework CoreGraphics -framework CoreFoundation -framework CoreText
mv "$tmp" render

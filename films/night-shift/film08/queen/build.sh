#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=".render-$$.tmp"
trap 'rm -f "$out"' EXIT
clang++ -std=c++20 -O3 -DNDEBUG -march=native -ffast-math -fno-math-errno \
  -Wno-deprecated-anon-enum-enum-conversion unit.cpp gloves.cpp \
  -framework CoreText -framework CoreFoundation -framework CoreGraphics -o "$out"
mv "$out" render

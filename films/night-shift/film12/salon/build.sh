#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -Wno-c++11-narrowing -ffast-math -fno-math-errno -O3 -Wno-deprecated-anon-enum-enum-conversion -framework CoreFoundation -framework CoreText -framework CoreGraphics salon.cpp -o render.tmp
mv render.tmp render

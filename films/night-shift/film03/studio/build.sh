#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -Wno-deprecated-anon-enum-enum-conversion -O3 -ffast-math -fno-math-errno -framework CoreText -framework CoreGraphics -framework CoreFoundation unit.cpp -o render.tmp
mv render.tmp render

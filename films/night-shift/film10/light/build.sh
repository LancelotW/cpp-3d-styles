#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -mcpu=native -O3 -ffast-math -DNDEBUG title.cpp -framework CoreText -framework CoreFoundation -framework CoreGraphics -o render.new
mv -f render.new render

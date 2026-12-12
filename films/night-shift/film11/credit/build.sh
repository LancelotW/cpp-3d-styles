#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -O3 -std=c++20 -mcpu=native -ffast-math -DNDEBUG credit.cpp -o render.new -framework CoreGraphics -framework CoreFoundation -framework CoreText
mv -f render.new render

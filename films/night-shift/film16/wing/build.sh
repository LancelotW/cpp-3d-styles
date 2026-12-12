#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -mcpu=native -ffast-math -Wall -DNDEBUG trespass.cpp -o render.new -framework CoreFoundation -framework CoreText -framework CoreGraphics
mv -f render.new render

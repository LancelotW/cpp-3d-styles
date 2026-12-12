#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -ffast-math -O3 -march=native -fno-math-errno -DNDEBUG main.cpp -o render.new
mv -f render.new render

#!/bin/sh
set -eu
cd "$(dirname "$0")"
out="render.$$.tmp"
trap 'rm -f "$out"' EXIT
clang++ -std=c++20 -O3 -ffast-math -DNDEBUG -march=native -fno-math-errno main.cpp -framework CoreGraphics -o "$out"
mv "$out" render

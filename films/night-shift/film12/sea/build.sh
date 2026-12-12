#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=render.tmp.$$
trap 'rm -f "$out"' EXIT
clang++ -std=c++20 -O3 -DNDEBUG -ffast-math main.cpp -o "$out" -framework CoreGraphics -framework CoreFoundation
mv "$out" render

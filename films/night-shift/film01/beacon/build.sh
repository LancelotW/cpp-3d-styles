#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d .build.XXXXXXXX)
trap 'rm -f "$tmp/render"; rmdir "$tmp"' EXIT
clang++ -std=c++17 -O3 -ffast-math -fno-math-errno -mcpu=native -Wall -Wextra render.cpp -o "$tmp/render"
mv "$tmp/render" render

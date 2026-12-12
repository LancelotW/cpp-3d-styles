#!/bin/sh
set -eu
# Keep the basename stable for the macOS linker’s signing identifier.
stage=$(mktemp -d .build.XXXXXXXX)
tmp="$stage/render"
trap 'rm -f "$tmp"; rmdir "$stage"' EXIT
clang++ -O3 -std=c++17 -ffast-math -fno-math-errno -mcpu=native -Wno-c++11-narrowing render.cpp -o "$tmp"
mv -f "$tmp" render

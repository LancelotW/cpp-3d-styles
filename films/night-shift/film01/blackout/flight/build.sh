#!/bin/sh
set -eu
export LC_ALL=C
# Keep the basename stable for the macOS linker’s signing identifier.
stage=$(mktemp -d .build.XXXXXXXX)
tmp="$stage/render"
trap 'rm -f "$tmp"; rmdir "$stage"' EXIT
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG -Wno-narrowing -Wno-deprecated-declarations -o "$tmp" main.cpp -framework CoreFoundation -framework CoreGraphics -framework CoreText
mv -f "$tmp" render

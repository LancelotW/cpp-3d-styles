#!/bin/sh
set -eu
cd "$(dirname "$0")"
export LC_ALL=C
source=${1:-main}
out=${2:-render}
tmp=".gift-$$"
trap 'rm -f "$tmp"' EXIT
/usr/bin/clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG \
  -DSHORE_SPIRAL -DSHORE_BLOCK -DSHORE_HERMIT -DSHORE_SURF \
  -Wno-narrowing -Wno-deprecated-declarations -o "$tmp" "$source.cpp" \
  -framework CoreFoundation -framework CoreGraphics -framework CoreText
mv -f "$tmp" "$out"

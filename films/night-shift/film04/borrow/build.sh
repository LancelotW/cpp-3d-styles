#!/bin/sh
set -eu
export LC_ALL=C
cd "$(dirname "$0")"
source="${1:-main}"
dest="${2:-render}"
base=$(basename "$dest")
out="$(dirname "$dest")/.$base-$$"
trap 'rm -f "$out"' EXIT
/usr/bin/clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG -DSHORE_SPIRAL -DSHORE_BLOCK -DSHORE_HERMIT -DSHORE_SURF -Wno-narrowing -Wno-deprecated-declarations -mcpu=native -o "$out" "$source.cpp" -framework CoreFoundation -framework CoreGraphics -framework CoreText
mv -f "$out" "$dest"

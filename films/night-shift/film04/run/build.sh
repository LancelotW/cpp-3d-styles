#!/bin/sh
set -eu
cd "$(dirname "$0")"
export LC_ALL=C
name=main
dest=render
if test "$#" -gt 0; then name="$1"; fi
if test "$#" -gt 1; then dest="$2"; fi
src="$name.cpp"
scratch=$(mktemp -d ./.room.XXXXXX)
trap 'rm -f "$scratch/camera"; rmdir "$scratch"' EXIT
/usr/bin/clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG \
 -DSHORE_SPIRAL -DSHORE_BLOCK -DSHORE_HERMIT -DSHORE_SURF \
 -Wno-narrowing -Wno-deprecated-declarations -o "$scratch/camera" "$src" \
 -framework CoreFoundation -framework CoreGraphics -framework CoreText
/usr/bin/codesign --verify "$scratch/camera"
mv -f "$scratch/camera" "$dest"

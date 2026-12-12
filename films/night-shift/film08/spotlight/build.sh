#!/bin/sh
set -eu
cd "$(dirname "$0")"
scratch=$(mktemp -d ./.spot-build.XXXXXX)
trap 'rm -f "$scratch/CellophaneSpotlight" "$scratch/check.rgb"; rmdir "$scratch"' EXIT
clang++ -std=c++20 -Wno-deprecated-anon-enum-enum-conversion -O3 -ffast-math -fno-math-errno -framework CoreText -framework CoreGraphics -framework CoreFoundation unit.cpp -o "$scratch/CellophaneSpotlight"
/usr/bin/codesign --verify "$scratch/CellophaneSpotlight"
"$scratch/CellophaneSpotlight" who 180 108 96 31 1 > "$scratch/check.rgb"
test "$(wc -c < "$scratch/check.rgb")" -eq 58320
mv -f "$scratch/CellophaneSpotlight" render

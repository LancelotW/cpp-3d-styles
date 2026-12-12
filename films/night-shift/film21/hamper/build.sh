#!/bin/sh
set -eu
cd "$(dirname "$0")"
scratch=$(mktemp -d ./.lido.XXXXXX)
trap 'rm -f "$scratch/Hamper" "$scratch/proof.rgb"; rmdir "$scratch"' EXIT
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -Wno-deprecated-anon-enum-enum-conversion -framework CoreText -framework CoreGraphics -framework CoreFoundation unit.cpp -o "$scratch/Hamper"
/usr/bin/codesign --verify "$scratch/Hamper"
"$scratch/Hamper" programme 173 90 72 0 1 > "$scratch/proof.rgb"
test "$(wc -c < "$scratch/proof.rgb")" -eq 46710
mv -f "$scratch/Hamper" render

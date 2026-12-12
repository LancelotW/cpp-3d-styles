#!/bin/sh
set -eu
cd "$(dirname "$0")"
scratch=$(mktemp -d ./.stadium-build.XXXXXX)
trap 'rm -f "$scratch/FiftySeventhStadium" "$scratch/check.rgb"; rm -rf "$scratch/FiftySeventhStadium.dSYM"; rmdir "$scratch"' EXIT
clang++ -O2 -std=c++20 -mcpu=native -fno-omit-frame-pointer -gline-tables-only -ffp-contract=off -fstack-protector-strong -Wall -Wextra -Wno-deprecated-declarations -framework CoreGraphics -framework CoreFoundation stadium.cpp -o "$scratch/FiftySeventhStadium"
/usr/bin/codesign --verify "$scratch/FiftySeventhStadium"
"$scratch/FiftySeventhStadium" gate 128 64 168 130 1 > "$scratch/check.rgb"
test "$(wc -c < "$scratch/check.rgb")" -eq 24576
mv -f "$scratch/FiftySeventhStadium" render

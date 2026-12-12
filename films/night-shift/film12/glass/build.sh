#!/bin/sh
set -eu
cd "$(dirname "$0")"
dst="./.engraver-$$"
trap 'rm -f "$dst"' EXIT
clang++ -std=c++20 -O3 -mcpu=native -ffast-math -Wall epilogue.cpp -framework CoreText -framework CoreGraphics -framework CoreFoundation -o "$dst"
mv -f "$dst" render

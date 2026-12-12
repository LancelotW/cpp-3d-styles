#!/bin/sh
set -eu
cd "$(dirname "$0")"
out="./.type-$$"
trap 'rm -f "$out"' EXIT
clang++ -std=c++20 -O3 -mcpu=native -ffast-math -Wall -DNDEBUG report.cpp -o "$out" -framework CoreFoundation -framework CoreText -framework CoreGraphics
mv -f "$out" render

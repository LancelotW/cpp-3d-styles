#!/bin/sh
set -eu
cd "$(dirname "$0")"
exe=./.exchange-$$
trap 'rm -f "$exe"' EXIT
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG -mcpu=native main.cpp -framework CoreText -framework CoreFoundation -framework CoreGraphics -o "$exe"
mv "$exe" render

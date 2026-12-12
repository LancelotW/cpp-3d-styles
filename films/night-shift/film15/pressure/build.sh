#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -mcpu=native -ffast-math -Wall -DNDEBUG below.cpp -o new-render -framework CoreGraphics -framework CoreFoundation -framework CoreText
mv -f new-render render

#!/bin/sh
set -eu
clang++ -O3 -std=c++17 -ffast-math -fno-math-errno -mcpu=native -Wno-c++11-narrowing render.cpp -framework CoreGraphics -framework CoreText -framework CoreFoundation -o render

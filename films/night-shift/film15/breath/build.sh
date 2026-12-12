#!/bin/sh
set -eu
dst="./.camera-$$"
trap 'rm -f "$dst"' EXIT HUP INT TERM
/usr/bin/clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG -Wall -Wextra -Wpedantic -o "$dst" vigil.cpp
mv -f "$dst" render

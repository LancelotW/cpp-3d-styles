#!/bin/sh
set -eu
cd "$(dirname "$0")"
dst="./.negative-$$"
trap 'rm -f "$dst"' EXIT
/usr/bin/clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG -Wall -Wextra -o "$dst" main.cpp
mv -f "$dst" render

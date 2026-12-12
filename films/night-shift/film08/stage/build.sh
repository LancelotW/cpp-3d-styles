#!/bin/sh
set -eu
cd "$(dirname "$0")"
out="render.$$.tmp"
trap 'rm -f "$out"' EXIT
"${CXX:-clang++}" -std=c++20 -O3 -DNDEBUG -march=native -ffast-math -fno-math-errno main.cpp -o "$out"
mv "$out" render

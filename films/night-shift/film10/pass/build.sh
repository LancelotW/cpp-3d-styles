#!/bin/sh
set -eu
cd "$(dirname "$0")"
out="${1:-render}"
clang++ -std=c++20 -O3 -mcpu=native -ffast-math -fno-math-errno -fno-exceptions -fno-rtti -DNDEBUG "${2:-render.cpp}" -o "$out.new"
mv "$out.new" "$out"

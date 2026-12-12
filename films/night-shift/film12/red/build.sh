#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=".artist-$$"
trap 'rm -f "$out"' EXIT
clang++ -O3 -mcpu=native -std=c++20 -ffp-contract=off -Wall axis.cpp -framework CoreGraphics -framework CoreFoundation -o "$out"
mv -f "$out" render

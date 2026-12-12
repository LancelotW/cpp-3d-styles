#!/bin/sh
set -eu
cd "$(dirname "$0")"
out="./.example-$$"
trap 'rm -f "$out"' EXIT
clang++ -std=c++20 -O2 -ffp-contract=off -Wall -Wextra -Wpedantic example.cpp -framework CoreGraphics -framework CoreFoundation -o "$out"
mv -f "$out" render

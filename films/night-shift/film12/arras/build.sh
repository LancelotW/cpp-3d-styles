#!/bin/sh
set -eu
cd "$(dirname "$0")"
b=$(mktemp -d ./.build.XXXXXX)
trap 'rm -f "$b/fray"; rmdir "$b"' EXIT
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -march=native fray.cpp -framework CoreGraphics -framework CoreFoundation -o "$b/fray"
/usr/bin/codesign --verify "$b/fray"
mv -f "$b/fray" render

#!/bin/sh
set -eu
cd "$(dirname "$0")"
d=$(mktemp -d "./.awake-XXXXXX")
trap 'rm -rf "$d"' EXIT
cp ../print/*.h ../print/main.cpp "$d/"
cp crane_act.h lens.h weather.h "$d/"
compile() {
 clang++ -std=c++17 -O3 -ffast-math -fno-math-errno -DNDEBUG -I../print "$1" -o "$2" -framework CoreGraphics -framework CoreFoundation -framework CoreText
}
if [ "${1:-}" = "test" ]; then
 cp qa/static.cpp "$d/"
 compile "$d/static.cpp" "$d/verify"
 "$d/verify"
fi
compile "$d/main.cpp" "$d/render"
mv "$d/render" render

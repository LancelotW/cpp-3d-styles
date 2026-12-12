#!/bin/sh
set -eu
cd "$(dirname "$0")"
out="${1:-render}"
target="$out.new.$$"
trap 'rm -f "$target"' EXIT
clang++ -std=c++20 -O3 -mcpu=native -ffast-math -fno-math-errno -fno-rtti -fno-exceptions -DNDEBUG "${2:-render.cpp}" dough/bread.cpp -framework CoreText -framework CoreFoundation -framework CoreGraphics -o "$target"
if test -x /usr/bin/codesign; then
    /usr/bin/codesign --force --sign - --identifier org.nightshift.bread.gallery "$target"
fi
mv "$target" "$out"

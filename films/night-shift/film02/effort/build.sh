#!/bin/sh
set -eu
cd "$(dirname "$0")"
set --
for source in *.cpp; do
  case "$source" in test*) continue;; esac
  set -- "$@" "$source"
done
candidate="./.render-$$"
trap 'rm -f "$candidate"' EXIT
clang++ -std=c++17 -O3 -ffast-math -fno-math-errno -DNDEBUG -framework CoreText -framework CoreGraphics -framework CoreFoundation "$@" -o "$candidate"
mv "$candidate" ./render

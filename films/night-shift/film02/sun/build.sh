#!/bin/sh
set -eu
cd "$(dirname "$0")"
bin="./.render-$$"
trap 'rm -f "$bin"' EXIT
"${CXX:-clang++}" -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG \
   -I../lobby -I../tessera -framework CoreText -framework CoreGraphics -framework CoreFoundation \
   render.cpp ../lobby/geometry.cpp ../lobby/hall.cpp -o "$bin"
mv "$bin" render

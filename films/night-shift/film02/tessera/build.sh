#!/bin/sh
set -eu
cd "$(dirname "$0")"
candidate="./.render-$$"
trap 'rm -f "$candidate"' EXIT
"${CXX:-clang++}" -std=c++17 -O3 -ffast-math -fno-math-errno -DNDEBUG \
    -I../lobby -framework CoreText -framework CoreGraphics -framework CoreFoundation \
    render.cpp camera.cpp atelier.cpp hotel.cpp ../lobby/geometry.cpp -o "$candidate"
mv "$candidate" ./render

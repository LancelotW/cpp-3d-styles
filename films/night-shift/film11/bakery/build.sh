#!/bin/sh
set -eu
cd "$(dirname "$0")"
candidate="./.render-$$"
trap 'rm -f "$candidate"' EXIT
clang++ -std=c++17 -O3 -ffast-math -fno-math-errno -mcpu=native -DNDEBUG lathe.cpp cues.cpp stage.cpp bakery.cpp house.cpp vitrine.cpp render.cpp dough/*.cpp -framework CoreText -framework CoreFoundation -framework CoreGraphics -o "$candidate"
mv "$candidate" "${TARGET:-render}"

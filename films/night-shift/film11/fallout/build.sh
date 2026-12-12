#!/bin/sh
set -eu
cd "$(dirname "$0")"
candidate="./.render-$$"
trap 'rm -f "$candidate"' EXIT
clang++ -std=c++17 -O3 -ffast-math -fno-math-errno -mcpu=native -DNDEBUG "${SOURCE:-render.cpp}" -o "$candidate"
if [ "$(uname -s)" = Darwin ] && [ -x /usr/bin/codesign ];then
    /usr/bin/codesign -f -s - --identifier org.nightshift.bread.fallout "$candidate"
fi
mv "$candidate" "${TARGET:-render}"

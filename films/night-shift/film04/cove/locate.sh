#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d ./.footprints.XXXXXX)
trap 'rm -rf "$tmp"' EXIT
printf '%s\n' '// Computed by locate.sh from the walking rigs. Values are sample, crab, pan and force.' > "$tmp/steps.hpp"
for rig in PRELUDE WASH QUEUE FIT FINALE
do
    flags="-DSHORE_SPIRAL -DSHORE_BLOCK -DSHORE_HERMIT -DSHORE_SURF"
    if [ "$rig" = WASH ]; then flags=""; fi
    /usr/bin/clang++ -std=c++20 -O2 -ffast-math -fno-math-errno -DNDEBUG \
        $flags "-D$rig" \
        -Wno-narrowing -Wno-deprecated-declarations -o "$tmp/marks" footprints.cpp \
        -framework CoreFoundation -framework CoreGraphics -framework CoreText
    echo "// $rig" >> "$tmp/steps.hpp"
    "$tmp/marks" >> "$tmp/steps.hpp"
done
mv "$tmp/steps.hpp" steps.hpp

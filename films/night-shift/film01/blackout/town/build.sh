#!/bin/sh
set -eu
flags="-std=c++20 -O3 -ffast-math -ffp-contract=fast -march=native -DNDEBUG"
objects=""
for source in town.cpp rover.cpp place.cpp landscape.cpp raster.cpp camera.cpp; do
    object="${source%.cpp}.o"
    for dependency in "$source" *.h *.inc build.sh; do
       if [ ! -f "$object" ] || [ "$dependency" -nt "$object" ]; then
          clang++ $flags -c "$source" -o "$object"; break
       fi
    done
    objects="$objects $object"
done
exec clang++ $flags $objects -o render

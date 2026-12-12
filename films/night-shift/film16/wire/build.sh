#!/bin/sh
set -eu
cd "$(dirname "$0")"
exec /usr/bin/clang++ -std=c++20 -O3 -DNDEBUG -march=native -ffast-math -fno-math-errno -ffp-contract=fast \
    main.cpp camera.cpp engrave.cpp pigment.cpp wire.cpp city/city.cpp twins/twins.cpp \
    performer/performer.cpp gull/gull.cpp -o render

#!/bin/sh
set -eu
cd "$(dirname "$0")"
exec /usr/bin/clang++ -std=c++20 -O3 -ffast-math -ffp-contract=fast -march=native -DNDEBUG \
  main.cpp flight.cpp harbour.cpp roof.cpp dancer.cpp spot.cpp \
  ../wire/engrave.cpp ../wire/camera.cpp ../wire/wire.cpp -o render

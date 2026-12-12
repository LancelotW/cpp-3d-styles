#!/bin/sh
set -eu
exec clang++ -std=c++20 -O3 -DNDEBUG -fno-math-errno main.cpp -o render

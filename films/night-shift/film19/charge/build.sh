#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=./.edition-$$
trap 'rm -f "$tmp"' EXIT
"${CXX:-clang++}" -std=c++20 -O3 -DNDEBUG -fno-math-errno print.cpp -o "$tmp"
mv "$tmp" ./render

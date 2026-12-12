#!/bin/sh
set -eu
cd "$(dirname "$0")"
build_dir=$(mktemp -d "$PWD/.build.XXXXXX")
trap 'rm -rf -- "$build_dir"' EXIT
export TMPDIR="$build_dir"
# Use the same arithmetic as intercept to recover the flock's paths.
"${CXX:-clang++}" -std=c++20 -O3 -mcpu=native -ffast-math -fno-math-errno -fno-exceptions -fno-rtti -DNDEBUG -c footfalls.cpp -o "$build_dir/footfalls.o"
"${CXX:-clang++}" -std=c++20 -O3 -ffp-contract=fast -Wall -Wextra -Wpedantic -DNDEBUG render.cpp "$build_dir/footfalls.o" -o "$build_dir/render"
sh ../../common/install-score.sh "$build_dir/render"

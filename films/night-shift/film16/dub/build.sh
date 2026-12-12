#!/bin/sh
set -eu
cd "$(dirname "$0")"
build_dir=$(mktemp -d "$PWD/.build.XXXXXX")
trap 'rm -rf -- "$build_dir"' EXIT
TMPDIR="$build_dir" "${CXX:-clang++}" -std=c++20 -O3 -ffp-contract=fast -Wall -Wextra -Wpedantic -DNDEBUG render.cpp -o "$build_dir/render"
sh ../../common/install-score.sh "$build_dir/render"

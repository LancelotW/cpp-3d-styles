#!/bin/sh
set -eu
cd "$(dirname "$0")"
arch=-march=native
case "$(uname -m)" in arm64|aarch64) arch=-mcpu=native ;; esac
"${CXX:-clang++}" -O3 -std=c++20 "$arch" -fno-math-errno -DNDEBUG -fno-exceptions -fno-rtti render.cpp -o render.new
mv render.new render

#!/bin/sh
# Full-geometry rehearsal without rendering. Run from the maestro directory.
set -eu
cd "$(dirname "$0")"
command="./.audit-$$"
trap 'rm -f "$command"' EXIT
clang++ -std=c++20 -O2 -march=native -fno-math-errno audit.cpp -o "$command"
"$command"

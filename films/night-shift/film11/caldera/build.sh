#!/bin/sh
# Solve the two filmed flows once per source revision. Nothing outside
# this directory is needed, and the cache may be removed and re-baked.
set -eu
cd "$(dirname "$0")"
export LC_ALL=C
compiler=/usr/bin/clang++
opts='-std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG -Wall -Wextra'
mkdir -p .ash
work=$(mktemp -d .ash/work.XXXXXXXX)
trap 'rm -rf "$work"' EXIT
trap 'exit 1' INT HUP TERM
digest() {
    /usr/bin/shasum -a 256 "$1" > "$work/digest" || return 1
    cut -d' ' -f1 < "$work/digest"
}
signature() {
    "$compiler" $opts -MM "$1.cpp" > "$work/inputs" || return 1
    # Local headers have whitespace-free relative paths.
    deps=$(sed -e '1s/^[^:]*://' -e 's/\\$//' "$work/inputs")
    {
        "$compiler" --version || return 1
        printf '%s\n' "$opts" "$@"
        /usr/bin/shasum -a 256 $deps
    } > "$work/material" || return 1
    digest "$work/material"
}
verify() {
    [ -s "$1" ] && [ -s "$2" ] && [ "$(digest "$1")" = "$(cat "$2")" ]
}
bake() {
    tag=$(signature "$1") || return 1
    file=".ash/$1-$tag.bin"
    if ! verify "$file" "$file.sha"; then
        "$compiler" $opts "$1.cpp" -o "$work/bake" || return 1
        # The integrator writes the index last and reads back every frame.
        "$work/bake" "$work/flow.bin" >&2 || return $?
        digest "$work/flow.bin" > "$work/flow.sha" || return 1
        mv -f "$work/flow.bin" "$file" || return 1
        mv -f "$work/flow.sha" "$file.sha" || return 1
    fi
    printf '%s\n' "$file"
}
high=$(bake advance)
low=$(bake street)
key=$(signature main "$high" "$low")
if ! [ -x render ] || ! verify render ".ash/render-$key.sha"; then
    "$compiler" $opts "-DASH_FILE=\"$high\"" "-DSKIRT_FILE=\"$low\"" main.cpp -o "$work/negative"
    digest "$work/negative" > "$work/negative.sha"
    mv -f "$work/negative" render
    mv -f "$work/negative.sha" ".ash/render-$key.sha"
fi

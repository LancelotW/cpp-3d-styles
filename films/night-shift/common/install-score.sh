#!/bin/sh
# Publish the fresh executable atomically, just like the picture units.
set -eu
binary=$1
if [ "$(uname -s)" = Darwin ]; then
    # Separate identities for the local score programs. No signing account needed.
    id="org.nightshift.$(basename "$(dirname "$PWD")").$(basename "$PWD")"
    codesign --force --sign - --identifier "$id" "$binary"
    codesign --verify --strict "$binary"
fi
mv -f "$binary" render

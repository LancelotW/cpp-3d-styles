#!/bin/sh
set -eu
cd "$(dirname "$0")"
python3 - <<'PY'
from pathlib import Path
import re, sys, os
root=Path('..')
work=Path('.study')
units=dict(salon='salon.cpp',arras='fray.cpp',garden='main.cpp',red='axis.cpp',sea='main.cpp')
choice="stage"
seen=set()
def emit(dst,raw):
    dst.parent.mkdir(exist_ok=True,parents=True)
    if dst.is_file() and dst.read_bytes()==raw: return
    tmp=dst.with_suffix(dst.suffix+'.%s.tmp'%os.getpid())
    tmp.write_bytes(raw)
    tmp.replace(dst)
def source(rel):
    rel=Path(os.path.normpath(rel))
    if rel in seen:return
    seen.add(rel)
    if rel==Path('dog/dog.hpp'):
        emit(work/rel,b'#pragma once\n#include "../../../hound/dog.hpp"\n')
        return
    if rel.parts[0] not in units or '..' in rel.parts: raise ValueError(rel)
    src=(root/rel).read_bytes();emit(work/rel,src)
    for dep in re.findall(rb'^\s*#\s*include\s*"([^"]+)"',src,re.M):
        source(rel.parent/dep.decode())
for unit,entry in units.items():
    if unit not in ("sea","salon"):continue
    if choice in ('all','stage',unit):
        source(Path(unit)/entry)
        source(Path(unit)/'build.sh')
PY
flags="-std=c++20 -Wno-c++11-narrowing -ffast-math -fno-math-errno -DNDEBUG -O3 -Wno-deprecated-anon-enum-enum-conversion"
out=./.build-$$
trap 'rm -f "$out" "$out.o" "$out.sea.o"' EXIT
clang++ $flags -c tide.cpp -o "$out.sea.o"
clang++ $flags -c portal.cpp -o "$out.o"
clang++ "$out.o" "$out.sea.o" -framework CoreFoundation -framework CoreText -framework CoreGraphics -o "$out"
mv -f "$out" render

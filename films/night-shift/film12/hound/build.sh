#!/bin/sh
# The original camera sources and dog stay read-only. Each private camera
# retains its own optimisation, precision and raster settings.
set -eu
cd "$(dirname "$0")"
if [ "$#" -eq 0 ] || [ "$1" = stage ]; then
  set -- "${1:-all}"
else
  case "$1" in salon|arras|garden|red|sea) ;; *) exit 2;; esac
fi
python3 - "$1" <<'PY'
from pathlib import Path
import re, sys, os
root=Path('..')
work=Path('.study')
units=dict(salon='salon.cpp',arras='fray.cpp',garden='main.cpp',red='axis.cpp',sea='main.cpp')
choice=sys.argv[1]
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
        emit(work/rel,b'#pragma once\n#include "../../dog.hpp"\n')
        return
    if rel.parts[0] not in units or '..' in rel.parts: raise ValueError(rel)
    src=(root/rel).read_bytes();emit(work/rel,src)
    for dep in re.findall(rb'^\s*#\s*include\s*"([^"]+)"',src,re.M):
        source(rel.parent/dep.decode())
for unit,entry in units.items():
    if choice in ('all','stage',unit):
        source(Path(unit)/entry)
        source(Path(unit)/'build.sh')
PY
if [ "$1" = stage ]; then exit 0; fi
if [ "$1" = all ]; then set -- salon arras garden red sea; fi
for name in "$@"; do
  sh ".study/$name/build.sh"
  mv -f ".study/$name/render" "render-$name"
done
cat >"render.$$.tmp" <<'RUN'
#!/bin/sh
set -eu
case "${1:-}" in
    closing|freedom|return|morning|fish|--stills) unit=salon ;;
    fray) unit=arras ;;
    stairs) unit=garden ;;
    axis) unit=red ;;
    wave) unit=sea ;;
    *) printf '%s\n' 'Usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT' >&2;exit 2 ;;
esac
exec "$(dirname "$0")/render-$unit" "$@"
RUN
chmod +x "render.$$.tmp"
mv -f "render.$$.tmp" render

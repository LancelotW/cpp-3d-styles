#!/bin/sh
set -eu
cd "$(dirname "$0")"
build_dir=$(mktemp -d "$PWD/.build.XXXXXX")
trap 'rm -rf -- "$build_dir"' EXIT
TMPDIR="$build_dir" "${CXX:-clang++}" -std=c++17 -O3 -ffp-contract=fast -Wall -Wextra -Wpedantic -DNDEBUG render.cpp -o "$build_dir/render"
sh ../../common/install-score.sh "$build_dir/render"

# Optional standalone AAC mix for this edit.
[ "${1-}" = "--print" ] || exit 0
python3 - <<'PY'
from pathlib import Path
import subprocess,tempfile
with tempfile.TemporaryFile(dir='.') as pcm, open('final-render.txt','wb') as render_log:
    subprocess.run(['./render','57.5'],stdout=pcm,stderr=render_log,check=True)
    assert pcm.tell()==2760000*8,pcm.tell()
    pcm.seek(0)
    with open('final-loudness.txt','wb') as meter:
        subprocess.run(['ffmpeg','-hide_banner','-nostdin','-y','-filter_threads','1',
            '-f','f32le','-ar','48000','-ac','2','-i','pipe:0',
            '-af','ebur128=peak=true:framelog=verbose,adelay=704S:all=1',
            '-c:a','aac','-b:a','256k','-threads','1',
            '-output_ts_offset','-0.014666666666666667','-avoid_negative_ts','disabled',
            '-movie_timescale','48000','-movflags','+faststart',
            '-metadata','title=CONCERTO FOR CELLOPHANE - Sugar Paper C++ Soundtrack',
            'mix.writing.m4a'],stdin=pcm,stderr=meter,check=True)
    Path('mix.writing.m4a').replace('mix.m4a')
PY

#!/bin/sh
set -eu
cd "$(dirname "$0")"
build_dir=$(mktemp -d "$PWD/.build.XXXXXX")
trap 'rm -rf -- "$build_dir"' EXIT
TMPDIR="$build_dir" "${CXX:-clang++}" -std=c++17 -O3 -ffp-contract=fast -Wall -Wextra -Wpedantic -DNDEBUG render.cpp -o "$build_dir/render"
mv -f "$build_dir/render" render
if [ "$(uname -s)" = Darwin ]; then
    codesign --force --sign - --identifier org.nightshift.fetch.clean render
fi

# Optional standalone AAC mix for this edit.
[ "${1-}" = "--print" ] || exit 0
unset SCORE_STEM
python3 - "${2:-mix.m4a}" <<'PY'
import pathlib, subprocess, sys, tempfile
name = pathlib.Path(sys.argv[1])
if name.name != str(name) or name.suffix != '.m4a':
    raise SystemExit('Use a local .m4a filename.')
prefix = 'final' if name.name == 'mix.m4a' else name.stem
# Run one worker at a time: render PCM completely, then encode it.
# The 256 added samples are removed by the verified MP4 priming edit;
# AAC decodes to exactly 114 s and source sample zero stays sample zero.
with tempfile.TemporaryDirectory(prefix='.print-', dir='.') as tmp:
    pcm = pathlib.Path(tmp) / 'mix.f32'
    with pcm.open('wb') as output, open(prefix+'-render.txt','wb') as log:
        subprocess.run(['./render','114'], stdout=output, stderr=log, check=True)
    if pcm.stat().st_size != 114*48000*8:
        raise SystemExit('Incorrect PCM length.')
    with open(prefix+'-loudness.txt','wb') as log:
        subprocess.run(['ffmpeg','-hide_banner','-y','-filter_threads','1',
            '-f','f32le','-ar','48000','-ac','2','-i',str(pcm),
            '-af','ebur128=peak=true:framelog=verbose,adelay=256S:all=1',
            '-c:a','aac','-b:a','256k','-threads','1',
            '-output_ts_offset','-0.005333333333333333',
            '-avoid_negative_ts','disabled','-movie_timescale','48000',
            '-movflags','+faststart','-metadata',
            'title=FETCH - Clean Opening - Original C++ Soundtrack',str(name)],
            stderr=log, check=True)
print(pathlib.Path(prefix+'-render.txt').read_text(), end='')
print(pathlib.Path(prefix+'-loudness.txt').read_text()[-660:])
PY

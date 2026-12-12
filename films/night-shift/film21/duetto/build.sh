#!/bin/sh
set -eu
cd "$(dirname "$0")"
build_dir=$(mktemp -d "$PWD/.build.XXXXXX")
trap 'rm -rf -- "$build_dir"' EXIT
TMPDIR="$build_dir" "${CXX:-clang++}" -std=c++17 -O3 -ffp-contract=fast -Wall -Wextra -Wpedantic -DNDEBUG render.cpp retained.cpp -o "$build_dir/render"
sh ../../common/install-score.sh "$build_dir/render"
[ "${1-}" = "--print" ] || exit 0
unset SCORE_STEM
python3 - "${2:-mix.m4a}" <<'PY'
import datetime,hashlib,json,os,pathlib,subprocess,sys,tempfile
name=pathlib.Path(sys.argv[1])
if name.name!=str(name) or name.suffix!='.m4a':raise SystemExit('Use a local .m4a filename.')
prefix='final' if name.name=='mix.m4a' else name.stem
def sha(data):return hashlib.sha256(data).hexdigest()
source=subprocess.run(['./render','120'],stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True)
pathlib.Path(prefix+'-render.txt').write_bytes(source.stderr)
assert len(source.stdout)==120*48000*8
prefix_sha=sha(source.stdout[:15264000])
retained=subprocess.run(['./render','--original'],stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True)
reference_sha=sha(retained.stdout[:15264000])
assert reference_sha=='51839c68a41fdd6c3bcf3d0682e9feeb39a4e8fbb98b9c8b4f793e6408777d43','The retained opening changed.'
with tempfile.TemporaryDirectory(prefix='.print-',dir='.') as temporary:
    encoded=pathlib.Path(temporary)/name.name
    p=subprocess.run(['ffmpeg','-hide_banner','-nostdin','-y','-threads','1','-filter_threads','1',
        '-f','f32le','-ar','48000','-ac','2','-i','pipe:0','-af','ebur128=peak=true:framelog=verbose',
        '-c:a','aac','-b:a','256k','-threads','1','-movie_timescale','48000','-movflags','+faststart',
        '-metadata','title=THE FLYING BELLINIS - TOGETHER',str(encoded)],input=source.stdout,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True)
    pathlib.Path(prefix+'-loudness.txt').write_bytes(p.stderr)
    os.chmod(encoded,0o644);encoded.replace(name)
record={'utc':datetime.datetime.now(datetime.timezone.utc).isoformat(),'duration_seconds':120,'sample_rate':48000,'channels':2,
        'sample_frames':5760000,'pcm_format':'f32le','pcm_bytes':46080000,'pcm_sha256':sha(source.stdout),
        'aac_file':name.name,'aac_sha256':sha(name.read_bytes()),'aac_bytes':name.stat().st_size,'aac_target_bitrate':256000,
        'additional_mux_gain_db':0,'additional_mux_offset_samples':0,'source_gain_db':8.0,'music_balance_db':-2.4,
        'reference_prefix_seconds':39.75,'reference_prefix_pcm_bytes':15264000,'reference_prefix_pcm_sha256':reference_sha,
        'new_prefix_pcm_sha256':prefix_sha,'preserved_prefix_byte_identical':prefix_sha==reference_sha}
pathlib.Path(prefix+'-source.json').write_text(json.dumps(record,indent=2)+'\n')
print(source.stderr.decode(),end='');print(p.stderr.decode().split('Summary:')[-1][-650:])
PY

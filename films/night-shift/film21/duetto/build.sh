#!/bin/sh
set -eu

# Portable C++ driver. $CXX, otherwise clang++, otherwise g++.
# In a checkout, tools/cxx drops Apple-only flags on other systems.
cxx() {
  if [ -z "${_CXX_TOOL:-}" ]; then
    _cxx_dir=$PWD
    while [ ! -f "$_cxx_dir/tools/cxx" ] && [ "$_cxx_dir" != "/" ]; do
      _cxx_dir=$(dirname "$_cxx_dir")
    done
    _CXX_TOOL=$_cxx_dir/tools/cxx
  fi
  if [ -f "$_CXX_TOOL" ]; then
    "$_CXX_TOOL" "$@"
  else
    if [ -z "${CXX:-}" ]; then
      if command -v clang++ >/dev/null 2>&1; then
        CXX=clang++
      elif command -v g++ >/dev/null 2>&1; then
        CXX=g++
      else
        echo "Need clang++ or g++. Set CXX to a C++20 compiler." >&2
        return 1
      fi
    fi
    if [ "$(uname -s)" != Darwin ]; then
      case " $* " in
        *" -framework "*|*" -fobjc-arc "*)
          echo "This build uses Apple frameworks or Objective-C (Core Graphics, Core Text, Metal, or Foundation)." >&2
          echo "It compiles on macOS with Xcode. There is no Linux fallback for this target." >&2
          echo "See README.md under Linux for the studies and shots that build here." >&2
          return 1
          ;;
      esac
      _cxx_narrow=
      case "$($CXX --version 2>&1)" in
        *clang*) _cxx_narrow=-Wno-c++11-narrowing ;;
      esac
      "$CXX" "$@" $_cxx_narrow
    else
      "$CXX" "$@"
    fi
  fi
}
cd "$(dirname "$0")"
build_dir=$(mktemp -d "$PWD/.build.XXXXXX")
trap 'rm -rf -- "$build_dir"' EXIT
TMPDIR="$build_dir" cxx -std=c++17 -O3 -ffp-contract=fast -Wall -Wextra -Wpedantic -DNDEBUG render.cpp retained.cpp -o "$build_dir/render"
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

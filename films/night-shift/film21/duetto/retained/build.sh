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
TMPDIR="$build_dir" cxx -std=c++17 -O3 -ffp-contract=fast -Wall -Wextra -Wpedantic -DNDEBUG render.cpp -o "$build_dir/render"
mv -f "$build_dir/render" render
if [ "$(uname -s)" = Darwin ]; then
    codesign --force --sign - --identifier org.nightshift.flyingbellinis.sound render
fi
[ "${1-}" = "--print" ] || exit 0
unset SCORE_STEM
python3 - "${2:-mix.m4a}" <<'PY'
import hashlib, json, pathlib, re, subprocess, sys, tempfile
name=pathlib.Path(sys.argv[1])
if name.name != str(name) or name.suffix != '.m4a':
    raise SystemExit('Use a local .m4a filename.')
prefix='final' if name.name=='mix.m4a' else name.stem
def sha(path):
    h=hashlib.sha256()
    with open(path,'rb') as source:
        for block in iter(lambda: source.read(1048576),b''):
            h.update(block)
    return h.hexdigest()
with tempfile.TemporaryDirectory(prefix='.print-',dir='.') as tmp:
    pcm=pathlib.Path(tmp)/'mix.f32'
    encoded=pathlib.Path(tmp)/name.name
    with pcm.open('wb') as output,open(prefix+'-render.txt','wb') as log:
        subprocess.run(['./render','96'],stdout=output,stderr=log,check=True)
    if pcm.stat().st_size != 96*48000*8:
        raise SystemExit('Incorrect PCM length.')
    pcm_sha=sha(pcm)
    with open(prefix+'-loudness.txt','wb') as log:
        subprocess.run(['ffmpeg','-hide_banner','-y','-filter_threads','1',
            '-f','f32le','-ar','48000','-ac','2','-i',str(pcm),
            '-af','ebur128=peak=true:framelog=verbose','-c:a','aac','-b:a','256k','-threads','1',
            '-movie_timescale','48000','-movflags','+faststart','-metadata',
            'title=THE FLYING BELLINIS - Original C++ Soundtrack',str(encoded)],stderr=log,check=True)
    encoded.replace(name)
source=pathlib.Path('render.cpp').read_text()
record={'duration_seconds':96,'sample_rate':48000,'channels':2,'sample_frames':4608000,
        'pcm_format':'f32le','pcm_bytes':36864000,'pcm_sha256':pcm_sha,
        'aac_file':name.name,'aac_sha256':sha(name),'aac_target_bitrate':256000,
        'additional_mux_gain_db':0,'additional_mux_offset_samples':0,
        'source_gain_db':float(re.search(r'PRINT_GAIN_DB=([-0-9.]+)',source).group(1)),
        'music_balance_db':float(re.search(r'MUSIC_BALANCE_DB=([-0-9.]+)',source).group(1))}
pathlib.Path(prefix+'-source.json').write_text(json.dumps(record,indent=2)+'\n')
print(pathlib.Path(prefix+'-render.txt').read_text(),end='')
print(pathlib.Path(prefix+'-loudness.txt').read_text()[-660:])
PY

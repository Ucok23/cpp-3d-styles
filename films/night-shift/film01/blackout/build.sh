#!/bin/sh
set -eu
cd "$(dirname "$0")"
# The editor fingerprints ./render. Include the selected executables' content
# in the dispatcher so that a lighting change also invalidates that fingerprint.
for unit in ${1:-field flight town}
do
  case "$unit" in field|flight|town) ;; *) exit 2 ;; esac
  (cd "$unit"; sh build.sh)
done
{
  echo '#!/bin/sh'
  for unit in field flight town
  do
    if [ -x "$unit/render" ]; then
      printf '# '
      if command -v shasum >/dev/null 2>&1; then
        shasum -a 256 "$unit/render"
      else
        sha256sum "$unit/render"
      fi
    fi
  done
  cat <<'LAUNCHER'
set -eu
case "${1:-}" in
  normal|lead|runway|inbound|wink) unit=field ;;
  horizon|abort|circle|land|answer) unit=flight ;;
  outage|follow|stream) unit=town ;;
  *) echo "Unknown exterior shot" >&2; exit 2 ;;
esac
exec "$(dirname "$0")/$unit/render" "$@"
LAUNCHER
} > .dispatch-$$
chmod 755 .dispatch-$$
mv .dispatch-$$ render

#!/bin/bash
# Runs gccone.sh over every decomp source (or the given files) in parallel and summarises the failures.
# usage: tools/portable/gccall.sh [-j N] [--list] [src/<file>.c ...]   (from the repository root)
# Without files: every `git ls-files 'src/*.c'`. Prints one FAIL block per failing file (its first
# error lines) and a final "gccall: N files, F failing" line; exit status 1 when any file fails.
# Port-replaced files (the port's PORT_REPLACED list) may fail here without being decomp-side defects:
# check the list in the port's src/tools/compile_game.py before fixing one.
J=16
if [ "$1" = -j ]; then J=$2; shift 2; fi
if [ $# -eq 0 ]; then set -- $(git ls-files 'src/*.c'); fi
S=$(dirname "$0")
OUT=$(mktemp -d)
printf '%s\n' "$@" | xargs -P "$J" -I{} sh -c 'f="{}"; "$1/gccone.sh" "$f" > "$2/$(echo "$f" | tr / _).log" 2>&1' _ "$S" "$OUT"
N=$#; F=0
for l in "$OUT"/*.log; do
  if grep -q '^FAIL' "$l"; then F=$((F+1)); cat "$l"; fi
done
echo "gccall: $N files, $F failing"
rm -rf "$OUT"
[ "$F" -eq 0 ]

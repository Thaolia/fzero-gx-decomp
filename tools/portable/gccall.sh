#!/bin/bash
# Runs gccone.sh over every decomp source (or the given files) in parallel and summarises the failures.
# usage: tools/portable/gccall.sh [-j N] [--version GFZE01|GFZP01|GFZJ01] [src/<file>.c ...]   (from the repository root)
# Without files: every `git ls-files 'src/*.c'` that exists on disk (a file deleted but not committed is skipped, a new one counts). Prints one FAIL block per failing file (its first
# error lines) and a final "gccall: N files, F failing" line; exit status 1 when any file fails.
# --version V compiles every file with that region's defines (regional files: only their V fragments;
# without it a regional file is compiled for both GFZP01 and GFZJ01).
# GCC_WARN=1 (environment, see gccone.sh): also prints the log of every file that has warnings, and
# the final line counts them ("N files, F failing, K with warnings"); the exit status ignores warnings.
# Port-replaced files (the port's PORT_REPLACED list) may fail here without being decomp-side defects:
# check the list in the port's src/tools/compile_game.py before fixing one.
case "$1" in -h|--help) sed -n '2,12p' "$0"; exit 0 ;; esac   # r10: --help was taken for a source file
J=16
if [ "$1" = -j ]; then J=$2; shift 2; fi
VER=
if [ "$1" = --version ]; then VER="--version $2"; shift 2; fi
# tracked files that still exist (a deletion not yet committed is listed by ls-files) plus the new ones not yet added
if [ $# -eq 0 ]; then set -- $(git ls-files -c -o --exclude-standard 'src/*.c' | sort -u | while read -r f; do [ -f "$f" ] && echo "$f"; done); fi
S=$(dirname "$0")
OUT=$(mktemp -d)
printf '%s\n' "$@" | xargs -P "$J" -I{} sh -c 'f="{}"; "$1/gccone.sh" $3 "$f" > "$2/$(echo "$f" | tr / _).log" 2>&1' _ "$S" "$OUT" "$VER"
N=$#; F=0; K=0
for l in "$OUT"/*.log; do
  if grep -q '^FAIL' "$l"; then F=$((F+1)); cat "$l"
  elif [ -n "$GCC_WARN" ] && grep -q 'warning' "$l"; then K=$((K+1)); cat "$l"; fi
done
if [ -n "$GCC_WARN" ]; then echo "gccall: $N files, $F failing, $K with warnings"; else echo "gccall: $N files, $F failing"; fi
rm -rf "$OUT"
[ "$F" -eq 0 ]

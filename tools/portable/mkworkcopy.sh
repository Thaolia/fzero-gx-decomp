#!/bin/bash
# mkworkcopy.sh DIR [--src REPO] [--link-base] [--no-regional]
#
# One command for the private work copy an agent measures in (unitcheck, tumatch, regcheck, gccone, rel_hoist --patch, tu_patch check),
# so that the original checkout and its build are never touched. Run it from anywhere; REPO defaults to the checkout this script lives in.
#
#   DIR           new directory (must not exist or be empty); ~450 MB (233 MB of build/GFZE01, 82 MB state/, the clone), 15-20 s
#   --link-base   link .fzgx/portable/mwcc_base instead of copying it (34 MB); the baseline then moves when the original's does
#   --no-regional skip build/GFZP01 and build/GFZJ01 (regcheck / gccone --version GFZP01 then fail)
#
# What the copy holds (everything a measuring tool reads from the tree; none of it is written back):
#   - `git clone --local` of REPO at its HEAD (no remote: `git show HEAD:...`, `git apply -R` and tu_patch check work;
#     uncommitted changes of REPO are NOT in the copy, it is HEAD);
#   - copies build/compilers, build/binutils and build/tools (~210 MB; links let download_tool rewrite the repository's own) and links orig to REPO's (read-only input, large);
#   - a copy of build/GFZE01 (split configs, asm, generated units, objects: the tools write their scratch files there),
#     build/GFZP01 and build/GFZJ01 (include/ and the version splits only), build.ninja, compile_commands.json, and objdiff.json taken
#     from build/GFZE01/ (the root file belongs to whichever version was configured last);
#   - .fzgx/workcopy, the marker that lets rel_hoist_check.py edit the tree temporarily;
#   - .fzgx: the asm indexes, ledger.db, portable/mwcc_base (the MWCC baseline unitcheck compares with), portable/port_include, and the link
#     portable/port to the port checkout (read-only; $FZGX_PORT if set, else REPO's own link).
# Nothing runs ninja, configure.py or dtk. Delete the copy with your own tools when done (this script never removes anything).
set -eu
SRC=$(cd "$(dirname "$0")/../.." && pwd); LINKBASE=0; REG=1; DST=
while [ $# -gt 0 ]; do
  case "$1" in
    --src) SRC=$(cd "$2" && pwd); shift 2 ;;
    --link-base) LINKBASE=1; shift ;;
    --no-regional) REG=0; shift ;;
    -h|--help) sed -n '2,20p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
    -*) echo "unknown option $1" >&2; exit 2 ;;
    *) DST=$1; shift ;;
  esac
done
[ -n "$DST" ] || { echo "usage: mkworkcopy.sh DIR [--src REPO] [--link-base] [--no-regional]" >&2; exit 2; }
[ -d "$SRC/.git" ] && [ -d "$SRC/build/GFZE01" ] || { echo "$SRC is not a built checkout (.git or build/GFZE01 missing)" >&2; exit 2; }
if [ -e "$DST" ] && [ -n "$(ls -A "$DST" 2>/dev/null)" ]; then echo "$DST exists and is not empty" >&2; exit 2; fi
mkdir -p "$DST"; DST=$(cd "$DST" && pwd)
case "$DST/" in "$SRC"/*) echo "refusing a copy inside the original ($SRC)" >&2; exit 2 ;; esac
CP="cp -a --reflink=auto"; N="nice -n 15"

echo "== git clone (HEAD $(git -C "$SRC" rev-parse --short HEAD))"
$N git clone -q --local "$SRC" "$DST" 2> >(grep -v "^warning: \(source repository is shallow\|--local is ignored\)" >&2)
git -C "$DST" remote remove origin   # nothing in the copy can push or fetch
printf '/orig\n/build/compilers\n/build/binutils\n/build/tools\n' >> "$DST/.git/info/exclude"   # the links are not tracked files
echo "== links"
mkdir -p "$DST/build" "$DST/.fzgx/portable"
# copies, not links: the copy runs ninja, whose download_tool rewrites build/tools, build/binutils and
# build/compilers/info.txt in place when it sees a version mismatch (r760: it rewrote the repository's own tools through the links)
for l in compilers binutils tools; do cp -a "$SRC/build/$l" "$DST/build/$l"; done
[ -e "$SRC/orig" ] && ln -s "$(readlink -f "$SRC/orig")" "$DST/orig"
PORT=${FZGX_PORT:-$(readlink -f "$SRC/.fzgx/portable/port" 2>/dev/null || true)}
[ -n "$PORT" ] && [ -d "$PORT" ] && ln -s "$PORT" "$DST/.fzgx/portable/port" || echo "(no port checkout found: gccone/portcheck need FZGX_PORT)"
echo "== build/GFZE01, versions, generated files"
$N $CP "$SRC/build/GFZE01" "$DST/build/GFZE01"
if [ $REG = 1 ]; then
  for v in GFZP01 GFZJ01; do
    [ -d "$SRC/build/$v" ] || continue
    mkdir -p "$DST/build/$v"
    for e in include splits config.yml; do [ -e "$SRC/build/$v/$e" ] && $CP "$SRC/build/$v/$e" "$DST/build/$v/$e"; done
  done
fi
for f in build.ninja objdiff.json compile_commands.json; do [ -e "$SRC/$f" ] && $CP "$SRC/$f" "$DST/$f"; done
# objdiff.json at the root is the text of the LAST `configure.py --version V` (a gate that stopped on GFZP01 leaves 939 units of 4410: tumatch then
# has no flags and no target for the GFZE01-only units); build/GFZE01/objdiff.json is the GFZE01 one, written by the same call
[ -e "$SRC/build/GFZE01/objdiff.json" ] && $CP "$SRC/build/GFZE01/objdiff.json" "$DST/objdiff.json"
echo "== .fzgx"
for f in "$SRC"/.fzgx/asm_index_*.json "$SRC"/.fzgx/ledger.db "$SRC"/.fzgx/obj_index_*.json; do [ -e "$f" ] && $CP "$f" "$DST/.fzgx/"; done
[ -d "$SRC/.fzgx/portable/port_include" ] && $CP "$SRC/.fzgx/portable/port_include" "$DST/.fzgx/portable/port_include"
if [ -d "$SRC/.fzgx/portable/mwcc_base" ]; then
  if [ $LINKBASE = 1 ]; then ln -s "$SRC/.fzgx/portable/mwcc_base" "$DST/.fzgx/portable/mwcc_base"
  else $CP "$SRC/.fzgx/portable/mwcc_base" "$DST/.fzgx/portable/mwcc_base"; fi
else echo "(no .fzgx/portable/mwcc_base in the original: unitcheck has no baseline)"; fi
printf '%s\n' "$SRC" > "$DST/.fzgx/workcopy"   # marker: tools that edit the tree temporarily (rel_hoist_check.py) run only in a copy
echo "== done: $(du -sh "$DST" | cut -f1) in $DST (the links to the compilers are not counted)"
echo "   cd $DST && git status --short   (must print nothing)"
echo "   baseline of the original: $(git -C "$SRC" status --porcelain --untracked-files=no | wc -l) tracked change(s) not copied"

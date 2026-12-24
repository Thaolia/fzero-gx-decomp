#!/bin/bash
# mkworkcopy.sh DIR [--src REPO] [--link-base] [--no-regional] [--with-diff] [--with-untracked] [--min-free GB]
# mkworkcopy.sh --list DIR
# mkworkcopy.sh --selftest
#
# One command for the private work copy an agent measures in (unitcheck, tumatch, regcheck, gccone, rel_hoist --patch, tu_patch check),
# so that the original checkout and its build are never touched. Run it from anywhere; REPO defaults to the checkout this script lives in.
#
#   DIR           new directory (must not exist or be empty); ~750 MB with --link-base (735 MB measured 2026-12-23), 15-20 s; a build adds to it
#   --min-free GB refuse (exit 2, nothing created) when the filesystem of DIR has less than GB GiB free; default 8, or
#                 $MKWORKCOPY_MIN_FREE_GB; 0 turns the floor off (the flag wins over the variable)
#   --list DIR    print the work copies under DIR (up to 5 levels), largest first: size, what deleting frees (less than the size when
#                 the clone's git objects are hard links to the original), date, origin, and the command that deletes it, for the OWNER
#                 to run. Nothing is deleted. A copy that a process runs in at that moment (its working directory) is marked IN USE and
#                 gets no command; a copy that stopped half way (no marker) is marked incomplete. About 2 min for 40 copies.
#                 Agents cannot run `rm -r` here, so old copies pile up until the disk is full (r900)
#   --link-base   link .fzgx/portable/mwcc_base instead of copying it (34 MB); the baseline then moves when the original's does
#   --no-regional skip build/GFZP01 and build/GFZJ01 (regcheck / gccone --version GFZP01 then fail)
#   --with-diff   after the clone, apply `git diff HEAD` of REPO's TRACKED files (not .claude/**, not untracked files) to the copy's working tree
#                 (unstaged, so `git diff` in the copy shows exactly them) and list the applied files; the patch is kept in .fzgx/with_diff.patch.
#                 The patch is first checked against HEAD with a scratch index: if it would not apply cleanly the script stops BEFORE it
#                 creates anything (exit 2). Without this flag the copy is HEAD and the changes of REPO are not in it.
#   --with-untracked  also copy every untracked, non-ignored file of REPO (new files `git diff` cannot show: new tools, test examples), except
#                 .claude/**, `*~` backups, `*.orig` / `*.rej` leftovers of `patch` (r15: examples.json.orig of round 14 travelled into every copy),
#                 __pycache__, build/ .fzgx/ orig/ outputs; each copy is verified with `cmp` (a link by its target) and the
#                 script stops with exit 2 on the first mismatch. Independent of --with-diff.
#   With --with-diff or --with-untracked the last lines compare the two trees: the md5 of `git diff HEAD` (tracked, .claude excluded) and the
#                 list of untracked files with their md5 in REPO and in the copy, and print `trees: EQUAL` or `trees: DIFFERENT` (the copy
#                 is not what the lead has, do not measure in it).
#   --selftest    builds a throw-away repository (a tracked change, an untracked file, an ignored one, a `*~` one) and checks the flags above,
#                 the free-space floor and --list
#                 on it; MKWORKCOPY_UNDER_TEST=SCRIPT runs the same checks on another copy of the script (the proof against the old one).
#
# What the copy holds (everything a measuring tool reads from the tree; none of it is written back):
#   - `git clone --local` of REPO at its HEAD (no remote: `git show HEAD:...`, `git apply -R` and tu_patch check work;
#     uncommitted changes of REPO are NOT in the copy unless --with-diff, it is HEAD);
#   - copies build/compilers, build/binutils and build/tools (~210 MB; links let download_tool rewrite the repository's own) and links orig to REPO's (read-only input, large);
#   - a copy of build/GFZE01 (split configs, asm, generated units, objects: the tools write their scratch files there),
#     build/GFZP01 and build/GFZJ01 (include/ and the version splits only), build.ninja, compile_commands.json, and objdiff.json taken
#     from build/GFZE01/ (the root file belongs to whichever version was configured last);
#   - .fzgx/workcopy, the marker that lets rel_hoist_check.py edit the tree temporarily, and the empty file .fzgx_workcopy at the root
#     (untracked, excluded), the marker bgrun.sh looks for before it runs a chain that contains ninja / configure.py / dtk / gate.py;
#   - .fzgx: the asm indexes, ledger.db, portable/mwcc_base (the MWCC baseline unitcheck compares with), portable/port_include, and the link
#     portable/port to the port checkout (read-only; $FZGX_PORT if set, else REPO's own link).
# Nothing runs ninja, configure.py or dtk. Delete the copy with your own tools when done (this script never removes anything but its own --with-diff temp files).
set -eu
# Untracked, non-ignored files of tree $1 that a copy takes along (NUL separated). Never .claude/**, editor backups, `patch` leftovers, caches or build products.
untracked_list() {
  git -C "$1" ls-files --others --exclude-standard -z | while IFS= read -r -d '' f; do
    case "$f" in .claude/*|build/*|.fzgx/*|orig/*|*~|*.orig|*.rej|__pycache__/*|*/__pycache__/*) continue ;; esac
    printf '%s\0' "$f"
  done
}
# "md5  path" of every such file, sorted (a link: its target), for the EQUAL / DIFFERENT line
untracked_sums() {
  untracked_list "$1" | sort -z | while IFS= read -r -d '' f; do
    if [ -L "$1/$f" ]; then printf 'link:%s  %s\n' "$(readlink "$1/$f")" "$f"; else printf '%s  %s\n' "$(md5sum < "$1/$f" | cut -d' ' -f1)" "$f"; fi
  done
}
# a link by its target, any other file by cmp
same_file() {
  if [ -L "$1" ]; then [ -L "$2" ] && [ "$(readlink "$1")" = "$(readlink "$2")" ]; else [ ! -L "$2" ] && cmp -s "$1" "$2"; fi
}
tracked_md5() { git -C "$1" diff HEAD --binary --no-renames -- . ':(exclude).claude' | md5sum | cut -d' ' -f1; }

# KiB free on the filesystem that would hold $1 (its nearest existing parent: $1 need not exist)
free_kb() {
  local d=$1
  while [ ! -e "$d" ]; do d=$(dirname "$d"); done
  df -Pk "$d" | awk 'NR == 2 { print $4 }'
}

# "pid<TAB>working directory" of every process we can read, taken once: one readlink per process and per copy would take minutes
all_cwds() {
  find /proc -maxdepth 2 -name cwd -path '/proc/[0-9]*' -printf '%h\t%l\n' 2>/dev/null | sed 's|^/proc/||' || true
}

# Work copies under $1: the marker written at the end of a copy (.fzgx_workcopy or .fzgx/workcopy), or, for a copy that stopped half way,
# the exclude lines written right after the clone. A checkout without either (the original) is never listed. Largest first. Never deletes.
list_copies() {
  local top d root state from pid n=0 total=0 cwds rows= size frees when
  [ -d "$1" ] || { echo "--list: $1 is not a directory" >&2; return 2; }
  top=$(cd "$1" && pwd -P)
  cwds=$(all_cwds)
  while IFS= read -r -d '' d; do
    root=${d%/.git}
    if [ -e "$root/.fzgx_workcopy" ] || [ -e "$root/.fzgx/workcopy" ]; then state=-
    elif grep -qx '/build/compilers' "$root/.git/info/exclude" 2>/dev/null && grep -qx '/orig' "$root/.git/info/exclude"; then state=incomplete
    else continue; fi
    # one walk: KiB used (each inode once, as du) and KiB freed by deleting (directories, and files with no other link)
    read -r size frees < <(find "$root" -printf '%y %n %i %k\n' 2>/dev/null |
      awk '!seen[$3]++ { t += $4; if ($1 == "d" || $2 == 1) f += $4 } END { print t + 0, f + 0 }')
    rows+="$frees"$'\t'"$size"$'\t'"$state"$'\t'"$root"$'\n'
  done < <(find "$top" -maxdepth 6 \( -name .git -type d -print0 -prune \) -o \( -type d \( -name build -o -name src -o -name orig \) -prune \))
  while IFS=$'\t' read -r frees size state root; do
    [ -n "$root" ] || continue
    [ "$state" = - ] && state= || state="$state "
    from=$(cat "$root/.fzgx/workcopy" 2>/dev/null || echo '?')
    when=$(date -r "$root" '+%F %H:%M')
    n=$((n + 1)); total=$((total + frees))
    echo "$root"
    echo "  ${state}size $((size / 1024)) MB, frees ~$((frees / 1024)) MB, modified $when, copy of $from"
    pid=$(printf '%s\n' "$cwds" | awk -F '\t' -v r="$root" '$2 == r || index($2, r "/") == 1 { print $1; exit }')
    if [ -n "$pid" ]; then echo "  IN USE (pid $pid runs in it): no command"
    else printf '  rm -rf -- %q\n' "$root"; fi
  done < <(printf '%s' "$rows" | sort -t $'\t' -k1,1nr -k4,4)
  echo "$n work cop$([ $n = 1 ] && echo y || echo ies) under $top, ~$(awk -v k="$total" 'BEGIN { printf "%.1f", k / 1048576 }') GB to free; nothing was deleted"
  echo "free now: $(awk -v k="$(free_kb "$top")" 'BEGIN { printf "%.1f", k / 1048576 }') GB"
  echo "IN USE only sees a process that runs in the copy right now: check that no session still needs a copy before deleting it"
}

selftest() {
  local T UT R fail=0 chk
  export MKWORKCOPY_MIN_FREE_GB=0   # the copies of the checks below are tiny: a full disk must not fail them; the floor has its own checks
  UT=${MKWORKCOPY_UNDER_TEST:-$0}; UT=$(cd "$(dirname "$UT")" && pwd)/$(basename "$UT")
  T=$(mktemp -d "${TMPDIR:-/tmp}/mkworkcopy_selftest.XXXXXX"); R=$T/repo
  mkdir -p "$R/tools/portable" "$R/build/GFZE01" "$R/build/compilers" "$R/build/binutils" "$R/build/tools" "$R/.claude" "$R/pkg/__pycache__"
  git -C "$R" init -q; git -C "$R" config user.email t@t; git -C "$R" config user.name t
  printf 'build/\n*.o\n' > "$R/.gitignore"; printf 'one\n' > "$R/tracked.txt"
  git -C "$R" add -A; git -C "$R" commit -qm base
  printf 'two\n' > "$R/tracked.txt"                           # the tracked change
  mkdir -p "$R/new/dir"; printf 'new\n' > "$R/new/dir/example.json"; printf 'bin\000\377' > "$R/new/dir/blob.bin"; ln -s example.json "$R/new/dir/link"
  printf 'n\n' > "$R/intent.txt"; git -C "$R" add -N intent.txt   # a new file the lead made visible to `git diff` with git add -N
  printf 'x\n' > "$R/new/dir/example.json.orig"; printf 'x\n' > "$R/new/dir/hunk.rej"       # leftovers of `patch -F3`
  printf 'x\n' > "$R/ignored.o"; printf 'x\n' > "$R/new/dir/backup~"; printf 'x\n' > "$R/.claude/settings.local.json"; printf 'x\n' > "$R/pkg/__pycache__/m.pyc"
  chk() { if [ "$2" = ok ]; then echo "ok   $1"; else echo "FAIL $1"; fail=1; fi; }
  # 1. --with-diff alone: the untracked files are not copied and the summary must say so (the old script printed no comparison at all)
  "$UT" "$T/a" --src "$R" --with-diff > "$T/a.log" 2>&1 || { cat "$T/a.log"; fail=1; }
  [ "$(cat "$T/a/tracked.txt" 2>/dev/null)" = two ] && chk "--with-diff: tracked change applied" ok || chk "--with-diff: tracked change applied" no
  [ ! -e "$T/a/new/dir/example.json" ] && chk "--with-diff alone: untracked file not copied" ok || chk "--with-diff alone: untracked file not copied" no
  grep -q '^trees: DIFFERENT' "$T/a.log" && chk "--with-diff alone: summary says DIFFERENT" ok || chk "--with-diff alone: summary says DIFFERENT" no
  [ "$(cat "$T/a/intent.txt" 2>/dev/null)" = n ] && chk "--with-diff: git add -N file applied" ok || chk "--with-diff: git add -N file applied" no
  # 2. --with-untracked: every non-excluded untracked file, byte-identical, the excluded ones absent, summary EQUAL
  "$UT" "$T/b" --src "$R" --with-diff --with-untracked > "$T/b.log" 2>&1 || { cat "$T/b.log"; fail=1; }
  cmp -s "$R/new/dir/example.json" "$T/b/new/dir/example.json" && cmp -s "$R/new/dir/blob.bin" "$T/b/new/dir/blob.bin" \
    && chk "--with-untracked: new files copied (cmp equal)" ok || chk "--with-untracked: new files copied (cmp equal)" no
  [ "$(readlink "$T/b/new/dir/link" 2>/dev/null)" = example.json ] && chk "--with-untracked: link copied as a link" ok || chk "--with-untracked: link copied as a link" no
  [ ! -e "$T/b/new/dir/example.json.orig" ] && [ ! -e "$T/b/new/dir/hunk.rej" ] \
    && chk "--with-untracked: *.orig and *.rej leftovers not copied" ok || chk "--with-untracked: *.orig and *.rej leftovers not copied" no
  [ ! -e "$T/b/ignored.o" ] && [ ! -e "$T/b/new/dir/backup~" ] && [ ! -e "$T/b/.claude/settings.local.json" ] && [ ! -e "$T/b/pkg/__pycache__/m.pyc" ] \
    && chk "--with-untracked: ignored, *~, .claude and __pycache__ files not copied" ok || chk "--with-untracked: ignored, *~, .claude and __pycache__ files not copied" no
  grep -q '^trees: EQUAL' "$T/b.log" && chk "--with-untracked: summary says EQUAL" ok || chk "--with-untracked: summary says EQUAL" no
  # 3. the comparison itself: a copy whose file was changed afterwards must be called DIFFERENT
  [ -d "$T/b" ] && printf 'edited\n' > "$T/b/new/dir/example.json"
  [ -d "$T/b" ] && [ "$(untracked_sums "$R" | md5sum)" != "$(untracked_sums "$T/b" | md5sum)" ] && chk "a changed untracked file changes the compared list" ok || chk "a changed untracked file changes the compared list" no
  # 4. the free-space floor: refused with its own message and nothing created (the flag, then the variable), and the flag wins
  local rc=0
  "$UT" "$T/f/deeper" --src "$R" --min-free 999999999 > "$T/f.log" 2>&1 || rc=$?
  [ $rc = 2 ] && grep -q 'GB free.*no copy was made' "$T/f.log" && [ ! -e "$T/f" ] \
    && chk "--min-free: under the floor, exit 2, message, nothing created" ok || chk "--min-free: under the floor, exit 2, message, nothing created" no
  rc=0; MKWORKCOPY_MIN_FREE_GB=999999999 "$UT" "$T/g" --src "$R" > "$T/g.log" 2>&1 || rc=$?
  [ $rc = 2 ] && grep -q 'GB free.*no copy was made' "$T/g.log" && [ ! -e "$T/g" ] \
    && chk "MKWORKCOPY_MIN_FREE_GB: the variable sets the floor" ok || chk "MKWORKCOPY_MIN_FREE_GB: the variable sets the floor" no
  rc=0; MKWORKCOPY_MIN_FREE_GB=999999999 "$UT" "$T/c d" --src "$R" --min-free 0 > "$T/c.log" 2>&1 || rc=$?
  [ $rc = 0 ] && [ -f "$T/c d/tracked.txt" ] && chk "--min-free 0 overrides the variable: the copy is made" ok || chk "--min-free 0 overrides the variable: the copy is made" no
  # 5. --list: the copies (one with a space in its name, one that stopped half way), never the original; a quoted command; nothing deleted
  mkdir -p "$T/half"; git -C "$T/half" init -q; printf '/orig\n/build/compilers\n' >> "$T/half/.git/info/exclude"
  rc=0; "$UT" --list "$T" > "$T/l.log" 2>&1 || rc=$?
  [ $rc = 0 ] && grep -qx "$T/a" "$T/l.log" && grep -qx "$T/b" "$T/l.log" && grep -qx "$T/c d" "$T/l.log" && chk "--list: the copies are listed" ok || chk "--list: the copies are listed" no
  grep -qx "$T/half" "$T/l.log" && grep -A1 -x "$T/half" "$T/l.log" | grep -q '^  incomplete size' && chk "--list: a copy without marker is listed as incomplete" ok || chk "--list: a copy without marker is listed as incomplete" no
  grep -q 'nothing was deleted' "$T/l.log" && ! grep -qx "$R" "$T/l.log" && chk "--list: the original is not listed" ok || chk "--list: the original is not listed" no
  local cmd got
  cmd=$(grep -A2 -x "$T/c d" "$T/l.log" | tail -1); got=
  case "$cmd" in "  rm -rf -- "*) eval "set -- ${cmd#  rm -rf -- }"; [ $# = 1 ] && got=$1 ;; esac
  [ "$got" = "$T/c d" ] && chk "--list: the printed command names exactly the copy (quoted)" ok || chk "--list: the printed command names exactly the copy (quoted)" no
  [ -d "$T/a" ] && [ -d "$T/b" ] && [ -d "$T/c d" ] && [ -d "$T/half" ] && chk "--list: every copy is still there" ok || chk "--list: every copy is still there" no
  if [ -d "$T/a" ]; then
    local sp
    (cd "$T/a" && exec sleep 60) & sp=$!
    sleep 0.3; "$UT" --list "$T" > "$T/u.log" 2>&1 || true
    kill "$sp" 2>/dev/null; wait "$sp" 2>/dev/null || true
    grep -A2 -x "$T/a" "$T/u.log" | grep -q "IN USE (pid $sp " && ! grep -q "rm -rf -- $T/a\$" "$T/u.log" \
      && chk "--list: a copy in use gets no command" ok || chk "--list: a copy in use gets no command" no
  else chk "--list: a copy in use gets no command" no; fi
  echo "selftest: $([ $fail = 0 ] && echo PASS || echo FAIL) (scratch $T, delete it with your own tools)"
  return $fail
}
SRC=$(cd "$(dirname "$0")/../.." && pwd); LINKBASE=0; REG=1; WITHDIFF=0; WITHUNTR=0; SELFTEST=0; DST=; LIST=
MINFREE=${MKWORKCOPY_MIN_FREE_GB:-8}
while [ $# -gt 0 ]; do
  case "$1" in
    --src) SRC=$(cd "$2" && pwd); shift 2 ;;
    --link-base) LINKBASE=1; shift ;;
    --no-regional) REG=0; shift ;;
    --with-diff) WITHDIFF=1; shift ;;
    --with-untracked) WITHUNTR=1; shift ;;
    --selftest) SELFTEST=1; shift ;;
    --min-free) MINFREE=${2:-}; shift 2 || { echo "--min-free needs a number of GB" >&2; exit 2; } ;;
    --list) LIST=${2:-}; shift 2 || { echo "--list needs a directory" >&2; exit 2; } ;;
    -h|--help) awk 'NR > 1 { if (!/^#/) exit; sub(/^# ?/, ""); print }' "$0"; exit 0 ;;
    -*) echo "unknown option $1" >&2; exit 2 ;;
    *) DST=$1; shift ;;
  esac
done
if [ $SELFTEST = 1 ]; then selftest; exit $?; fi
if [ -n "$LIST" ]; then list_copies "$LIST"; exit $?; fi
[ -n "$DST" ] || { echo "usage: mkworkcopy.sh DIR [--src REPO] [--link-base] [--no-regional] [--with-diff] [--with-untracked] [--min-free GB]  |  --list DIR  |  --selftest" >&2; exit 2; }
[ -d "$SRC/.git" ] && [ -d "$SRC/build/GFZE01" ] || { echo "$SRC is not a built checkout (.git or build/GFZE01 missing)" >&2; exit 2; }
if [ -e "$DST" ] && [ -n "$(ls -A "$DST" 2>/dev/null)" ]; then echo "$DST exists and is not empty" >&2; exit 2; fi
case "$MINFREE" in ''|*[!0-9]*) echo "--min-free / MKWORKCOPY_MIN_FREE_GB: a whole number of GB, not '$MINFREE'" >&2; exit 2 ;; esac
# before anything is created (the temp files of --with-diff too)
FREE=$(free_kb "$DST")
if [ "$FREE" -lt $((10#$MINFREE * 1048576)) ]; then
  echo "only $(awk -v k="$FREE" 'BEGIN { printf "%.1f", k / 1048576 }') GB free on the filesystem of $DST (floor $MINFREE GB): no copy was made." >&2
  echo "old work copies: mkworkcopy.sh --list DIR (prints what the owner can delete); to copy anyway: --min-free 0" >&2
  exit 2
fi
PATCH=; IDX=
trap 'rm -f "$PATCH" "$IDX" "$IDX.err"' EXIT   # only its own temp files of --with-diff ("" when unused)
if [ $WITHDIFF = 1 ]; then
  # before anything is created: the patch must exist and apply to HEAD (checked on a scratch index, no work tree needed)
  PATCH=$(mktemp "${TMPDIR:-/tmp}/mkworkcopy_diff.XXXXXX"); IDX=$(mktemp "${TMPDIR:-/tmp}/mkworkcopy_idx.XXXXXX")
  git -C "$SRC" diff HEAD --binary --no-renames -- . ':(exclude).claude' > "$PATCH" || { echo "--with-diff: git diff failed in $SRC" >&2; exit 2; }
  if [ -s "$PATCH" ]; then
    if ! { GIT_INDEX_FILE=$IDX git -C "$SRC" read-tree HEAD && GIT_INDEX_FILE=$IDX git -C "$SRC" apply --cached --check "$PATCH"; } 2> "$IDX.err"; then
      echo "--with-diff: the diff of $SRC against HEAD does not apply cleanly to HEAD; no copy was made:" >&2; sed 's/^/  /' "$IDX.err" >&2; exit 2
    fi
  fi
fi
mkdir -p "$DST"; DST=$(cd "$DST" && pwd)
case "$DST/" in "$SRC"/*) echo "refusing a copy inside the original ($SRC)" >&2; exit 2 ;; esac
CP="cp -a --reflink=auto"; N="nice -n 15"

echo "== git clone (HEAD $(git -C "$SRC" rev-parse --short HEAD))"
$N git clone -q --local "$SRC" "$DST" 2> >(grep -v "^warning: \(source repository is shallow\|--local is ignored\)" >&2)
git -C "$DST" remote remove origin   # nothing in the copy can push or fetch
printf '/orig\n/build/compilers\n/build/binutils\n/build/tools\n' >> "$DST/.git/info/exclude"   # the links are not tracked files
if [ $WITHDIFF = 1 ]; then
  echo "== --with-diff"
  mkdir -p "$DST/.fzgx"; cp "$PATCH" "$DST/.fzgx/with_diff.patch"
  if [ -s "$PATCH" ]; then
    git -C "$DST" apply --binary "$PATCH" || { echo "--with-diff: the patch did not apply to the clone ($DST holds the clone at HEAD; the copy is incomplete, do not use it)" >&2; exit 2; }
    # files the patch adds are intent-to-add, as in REPO, so that `git diff` of the copy shows them too
    git -C "$SRC" diff HEAD --no-renames --diff-filter=A --name-only -z -- . ':(exclude).claude' | xargs -0 -r git -C "$DST" add -N --
    git -C "$DST" diff HEAD --name-status | sed 's/^/   applied /'
    echo "   $(git -C "$DST" diff HEAD --name-only | wc -l) tracked file(s) of $SRC applied (.claude/** and untracked files are not part of it)"
  else
    echo "   nothing to apply: $SRC has no tracked change outside .claude/**"
  fi
fi
if [ $WITHUNTR = 1 ]; then
  echo "== --with-untracked"
  UN=0
  while IFS= read -r -d '' f; do
    mkdir -p "$DST/$(dirname "$f")"; cp -a --no-dereference "$SRC/$f" "$DST/$f"
    same_file "$SRC/$f" "$DST/$f" || { echo "--with-untracked: $f differs after the copy (the copy in $DST is incomplete, do not use it)" >&2; exit 2; }
    echo "   copied  $f"; UN=$((UN + 1))
  done < <(untracked_list "$SRC")
  LEFT=$(git -C "$SRC" ls-files --others --exclude-standard | grep -E '\.(orig|rej)$' || true)
  [ -z "$LEFT" ] || echo "   not copied, leftovers of patch in $SRC (delete them with your own tools): $(printf '%s' "$LEFT" | tr '\n' ' ')"
  echo "   $UN untracked file(s) of $SRC copied and cmp-verified (.claude/**, *~, *.orig, *.rej, __pycache__, build/ .fzgx/ orig/ and ignored files are not part of it)"
fi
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
: > "$DST/.fzgx_workcopy"; printf '/.fzgx_workcopy\n' >> "$DST/.git/info/exclude"   # marker for bgrun.sh: a chain with ninja/configure.py/dtk runs only in a root that has it
printf '%s\n' "$SRC" > "$DST/.fzgx/workcopy"   # marker: tools that edit the tree temporarily (rel_hoist_check.py) run only in a copy
echo "== done: $(du -sh "$DST" | cut -f1) in $DST (the links to the compilers are not counted)"
if [ $WITHDIFF = 1 ]; then echo "   cd $DST && git status --short   (must list exactly the --with-diff files above)"
else echo "   cd $DST && git status --short   (must print nothing)"; fi
if [ $WITHDIFF = 1 ]; then echo "   not copied from the original: $(git -C "$SRC" status --porcelain --untracked-files=no -- .claude | wc -l) tracked change(s) under .claude/, and its untracked files"
else echo "   baseline of the original: $(git -C "$SRC" status --porcelain --untracked-files=no | wc -l) tracked change(s) not copied"; fi
if [ $WITHDIFF = 1 ] || [ $WITHUNTR = 1 ]; then
  echo "== trees"
  TS=$(tracked_md5 "$SRC"); TD=$(tracked_md5 "$DST"); US=$(untracked_sums "$SRC"); UD=$(untracked_sums "$DST")
  echo "   tracked diff md5   original $TS   copy $TD"
  echo "   untracked files    original $(printf '%s' "$US" | grep -c .)   copy $(printf '%s' "$UD" | grep -c .)"
  if [ "$TS" = "$TD" ] && [ "$US" = "$UD" ]; then echo "trees: EQUAL"
  else
    echo "trees: DIFFERENT"
    diff <(printf '%s\n' "$US") <(printf '%s\n' "$UD") | sed 's/^/   untracked /' | head -20 || true
    [ "$TS" = "$TD" ] || echo "   the tracked diffs differ (a file added with git add -N or a staged new file is an untracked file in the copy)"
  fi
fi

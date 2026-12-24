#!/bin/bash
# Compile decomp sources with the Switch port's GCC flags (its compile_game.py) for AArch64 LP64.
# usage: tools/portable/gccone.sh [--warn] [--whole] [--version GFZE01|GFZP01|GFZJ01] src/<file>.c [...]   (from the repository root)
# Prints OK/FAIL per file (first 40 error lines on failure) and the undefined fzgx/offset/primer
# symbols of each object (--undefined: every undefined symbol, the names the port's link would still have to find elsewhere). --warn also prints the pointer/integer conversion warnings.
# --version selects the region defines (BUILD_VERSION=0/1/2, VERSION_<v>, build/<v>/include) like
# configure.py; default GFZE01. A *_regional.c file is PAL/JP only and is not one compilable file (each
# block carries its own prologue): it is compiled as the fragment units of config/GFZE01/regional_fragments.json
# (tools/portable/regunits.py), the way the build does, for the given version or, without --version, for
# both GFZP01 and GFZJ01. Errors then point into the generated unit (named in the FAIL line), not the TU.
# A whole-file fragment (src/**/data/regional/*.c, *_jp*.c, ...) or a `compile_source` file is, without --version, compiled for the
# versions that build it (and GFZE01 when units.json does): the label then ends in [GFZP01] / [GFZJ01] (regioncc.py --versions-of).
# Every PAL/JP file at once, both compilers: python3 tools/portable/regioncc.py.
# --whole: a *_regional.c file is compiled as ONE translation unit, the file itself, the way the Switch port compiles it (default versions
# GFZP01 and GFZJ01 as above); the fragment mode misses errors that come from the blocks sharing one prologue.
# GCC_WARN=1 (environment): instead of -w, enable the host-bug warning set (GCC_WARN_FLAGS below:
# aggressive-loop-optimizations, stringop-overflow, array-bounds, maybe-uninitialized, return-type,
# restrict, ...) and print every warning, with the port's -fno-strict-aliasing (GCC_WARN=alias: without it,
# so that -Wstrict-aliasing reports). Default stays -w. The flags are the port's, from portflags.json (portflags.py --check).
# FZGX_PORT: the port checkout (default: the local link .fzgx/portable/port); DEVKITA64: its toolchain.
S=$(cd "$(dirname "$0")" && pwd); D=$(pwd); P=${FZGX_PORT:-$D/.fzgx/portable/port}; G=${DEVKITA64:-/opt/devkitpro/devkitA64}/bin
W=-w; V=; UNDEF='fzgx|offset|primer'; WHOLE=
GCC_WARN_FLAGS="-Waggressive-loop-optimizations -Wstringop-overflow=2 -Warray-bounds=2 -Wuninitialized -Wmaybe-uninitialized -Wreturn-type -Wsequence-point -Wrestrict -Wstrict-aliasing=2 -Wshift-count-overflow -Wint-in-bool-context -Wmemset-elt-size -Wsizeof-pointer-memaccess -Wformat -Wnonnull"
PAT=warning; PF=()
# The flags are the port's (tools/portable/portflags.json: compile_game.py of the port), -fno-strict-aliasing included.
# GCC_WARN=1 compiles with them but for the ones that switch a reported warning off (portflags consumer gccone-warn);
# GCC_WARN=alias also drops -fno-strict-aliasing, which makes -Wstrict-aliasing report.
[ -n "$GCC_WARN" ] && { W="$GCC_WARN_FLAGS"; PAT='warning|note:'; PF=(--consumer gccone-warn); [ "$GCC_WARN" = alias ] && PF+=(--exclude -fno-strict-aliasing); }
declare -A FLS
GCC_ID=
while [ $# -gt 0 ]; do
  case "$1" in
    -h|--help) sed -n '2,16p' "$0"; exit 0 ;;   # r10
    --undefined) UNDEF=.; shift ;;
    --whole) WHOLE=1; shift ;;
    --warn) W="-Wint-to-pointer-cast -Wpointer-to-int-cast -Wincompatible-pointer-types -Wint-conversion"; shift ;;
    --version) V=$2; shift 2 ;;
    *) break ;;
  esac
done
rc=0; E=$(mktemp -d)
cc_run() { # cc_run VERSION SRC LABEL [DEPFILE]: compile, print OK/FAIL and what follows it
  local ver=$1 src=$2 label=$3 dep=$4
  local INC=$D/.fzgx/portable/port_include/$ver
  local o=$E/$(basename "$src" .c).o
  local FL; eval "FL=(${FLS[$ver]})"
  local MD=(); [ -n "$dep" ] && MD=(-MD -MF "$dep")
  # -w is replaced by $W (the warning set of the mode), the rest is the port's list
  if "$G/aarch64-none-elf-gcc" "${FL[@]}" $W -I "$D/include" -I "$INC" "${MD[@]}" -c "$src" -o "$o" 2>"$E/err"; then
    echo "OK $label"; grep -E "$PAT" "$E/err"
    "$G/aarch64-none-elf-nm" -u "$o" | grep -E "$UNDEF" | sed 's/^/   undefined: /'
  else echo "FAIL $label"; head -40 "$E/err"; rc=1; fi
}
# FZGX_GCC_CACHE=DIR (auditall.py's gccall): a source that compiled OK is not compiled again while its command line, the compiler
# and every file GCC read for it (-MD, content sha1) are unchanged: the output is replayed. A failure is never kept (an include that
# was missing is not in the dependency list), nor a generated regional unit (a temporary path).
cc() { # cc VERSION SRC LABEL
  local ver=$1 src=$2 label=$3
  local INC=$D/.fzgx/portable/port_include/$ver
  mkdir -p "$INC"
  cp -u "$D/build/$ver/include/sdk_addresses.h" "$INC/" || { echo "run configure.py first"; exit 2; }
  local C=${FZGX_GCC_CACHE:-} key=
  if [ -z "${FLS[$ver]}" ]; then
    # the flag list is a function of portflags.py/.json, the version, the port path and the mode: kept next to the outputs, so that a
    # warm run does not start a Python per source
    local fk=
    if [ -n "$C" ]; then
      mkdir -p "$C"
      fk=$C/flags.$(cat "$S/portflags.py" "$S/portflags.json" <(printf '%s\n' "$ver" "$P" "${PF[@]}") | sha1sum | cut -c1-16)
      [ -f "$fk" ] && FLS[$ver]=$(cat "$fk")
    fi
    if [ -z "${FLS[$ver]}" ]; then
      FLS[$ver]=$(python3 "$S/portflags.py" --shell --version "$ver" --port "$P" --exclude -w "${PF[@]}") || exit 2
      [ -n "$fk" ] && printf '%s' "${FLS[$ver]}" > "$fk"
    fi
  fi
  if [ -n "$C" ] && [ "$src" = "$D/${label% \[*\]}" ]; then
    [ -n "$GCC_ID" ] || GCC_ID=$("$G/aarch64-none-elf-gcc" --version | head -1; "$G/aarch64-none-elf-nm" --version | head -1)
    key=$(printf '%s\n' "$GCC_ID" "$ver" "$W" "$PAT" "$UNDEF" "${FLS[$ver]}" "$D" "$src" "$label" | sha1sum | cut -c1-40)
    if [ -f "$C/$key.out" ] && [ -f "$C/$key.dep" ] && sha1sum -c --quiet "$C/$key.dep" >/dev/null 2>&1; then
      cat "$C/$key.out"; return
    fi
  fi
  if [ -z "$key" ]; then cc_run "$ver" "$src" "$label"; return; fi
  mkdir -p "$C"
  cc_run "$ver" "$src" "$label" "$E/dep.d" > "$E/out"
  cat "$E/out"
  if [ "$(head -c 3 "$E/out")" = OK\  ]; then
    sed -e 's/^[^:]*://' -e 's/\\$//' "$E/dep.d" | tr -s ' \n' '\n\n' | grep -v '^$' | sort -u | xargs sha1sum > "$E/dep.sha" 2>/dev/null \
      && cp "$E/dep.sha" "$C/$key.dep.$$" && cp "$E/out" "$C/$key.out.$$" && mv "$C/$key.dep.$$" "$C/$key.dep" && mv "$C/$key.out.$$" "$C/$key.out"
  fi
}
for f in "$@"; do
  case "$f" in
    *_regional.c)
      for ver in ${V:-GFZP01 GFZJ01}; do
        if [ -n "$WHOLE" ]; then cc "$ver" "$D/$f" "$f [$ver whole]"; continue; fi
        for u in $(python3 "$D/tools/portable/regunits.py" "$E/$ver" "$ver" "$f"); do
          cc "$ver" "$u" "$f [$ver $(basename "$u")]"
        done
      done ;;
    *)
      vers=${V:-GFZE01}
      # without --version a file the fragments name is compiled with its versions' defines (r900: a *_jp.c file was compiled
      # as GFZE01, so its OK said nothing about the only version that builds it)
      if [ -z "$V" ] && grep -qF "\"${f#src/}\"" "$D/config/GFZE01/regional_fragments.json" 2>/dev/null; then
        vers=
        for ver in $(python3 "$S/regioncc.py" --versions-of "$f"); do
          if [ "$ver" = GFZE01 ] || [ -f "$D/build/$ver/include/sdk_addresses.h" ]; then vers="$vers $ver"
          else echo "NOTE $f: not compiled for $ver (configure.py --version $ver has not run here)"; fi
        done
        [ -n "$vers" ] || { echo "NOTE $f: compiled with GFZE01's defines instead"; vers=GFZE01; }
      fi
      for ver in $vers; do
        if [ "$ver" = GFZE01 ]; then cc "$ver" "$D/$f" "$f"; else cc "$ver" "$D/$f" "$f [$ver]"; fi
      done ;;
  esac
done
rm -rf "$E"; exit $rc

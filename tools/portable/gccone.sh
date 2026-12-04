#!/bin/bash
# Compile decomp sources with the Switch port's GCC flags (its compile_game.py) for AArch64 LP64.
# usage: tools/portable/gccone.sh [--warn] [--version GFZE01|GFZP01|GFZJ01] src/<file>.c [...]   (from the repository root)
# Prints OK/FAIL per file (first 40 error lines on failure) and the undefined fzgx/offset/primer
# symbols of each object. --warn also prints the pointer/integer conversion warnings.
# --version selects the region defines (BUILD_VERSION=0/1/2, VERSION_<v>, build/<v>/include) like
# configure.py; default GFZE01. A *_regional.c file is PAL/JP only and is not one compilable file (each
# block carries its own prologue): it is compiled as the fragment units of config/GFZE01/regional_fragments.json
# (tools/portable/regunits.py), the way the build does, for the given version or, without --version, for
# both GFZP01 and GFZJ01. Errors then point into the generated unit (named in the FAIL line), not the TU.
# GCC_WARN=1 (environment): instead of -w, enable the host-bug warning set (GCC_WARN_FLAGS below:
# aggressive-loop-optimizations, stringop-overflow, array-bounds, maybe-uninitialized, return-type,
# restrict, ...) and print every warning, with the port's -fno-strict-aliasing (GCC_WARN=alias: without it,
# so that -Wstrict-aliasing reports). Default stays -w and the flags of the port-less build.
# FZGX_PORT: the port checkout (default: the local link .fzgx/portable/port); DEVKITA64: its toolchain.
D=$(pwd); P=${FZGX_PORT:-$D/.fzgx/portable/port}; G=${DEVKITA64:-/opt/devkitpro/devkitA64}/bin
W=-w; V=
GCC_WARN_FLAGS="-Waggressive-loop-optimizations -Wstringop-overflow=2 -Warray-bounds=2 -Wuninitialized -Wmaybe-uninitialized -Wreturn-type -Wsequence-point -Wrestrict -Wstrict-aliasing=2 -Wshift-count-overflow -Wint-in-bool-context -Wmemset-elt-size -Wsizeof-pointer-memaccess -Wformat -Wnonnull"
PAT=warning; AL=
# The port builds with -fno-strict-aliasing (compile_game.py); GCC_WARN=1 does the same so that warnings
# are the port's. GCC_WARN=alias keeps GCC's default strict aliasing, which makes -Wstrict-aliasing report.
[ -n "$GCC_WARN" ] && { W="$GCC_WARN_FLAGS"; PAT='warning|note:'; [ "$GCC_WARN" = alias ] || AL=-fno-strict-aliasing; }
while [ $# -gt 0 ]; do
  case "$1" in
    --warn) W="-Wint-to-pointer-cast -Wpointer-to-int-cast -Wincompatible-pointer-types -Wint-conversion"; shift ;;
    --version) V=$2; shift 2 ;;
    *) break ;;
  esac
done
rc=0; E=$(mktemp -d)
cc() { # cc VERSION SRC LABEL
  local ver=$1 src=$2 label=$3 num=0
  [ "$ver" = GFZP01 ] && num=1; [ "$ver" = GFZJ01 ] && num=2
  local INC=$D/.fzgx/portable/port_include/$ver
  mkdir -p "$INC"
  cp -u "$D/build/$ver/include/sdk_addresses.h" "$INC/" || { echo "run configure.py first"; exit 2; }
  local o=$E/$(basename "$src" .c).o
  if "$G/aarch64-none-elf-gcc" -std=gnu11 -O2 -g0 -fsigned-char -ffunction-sections -fdata-sections \
     -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE -fcommon -D__SWITCH__ -nostdinc -ffreestanding \
     -fno-builtin $AL $W -Werror=implicit-function-declaration -include "$P/src/compat/mwcc_intrinsics.h" -I "$P/src/compat" \
     -I "$D/include" -I "$INC" -DBUILD_VERSION=$num -DVERSION_$ver -DNDEBUG=1 '-D__declspec(x)=' -c "$src" -o "$o" 2>"$E/err"; then
    echo "OK $label"; grep -E "$PAT" "$E/err"
    "$G/aarch64-none-elf-nm" -u "$o" | grep -E 'fzgx|offset|primer' | sed 's/^/   undefined: /'
  else echo "FAIL $label"; head -40 "$E/err"; rc=1; fi
}
for f in "$@"; do
  case "$f" in
    *_regional.c)
      for ver in ${V:-GFZP01 GFZJ01}; do
        for u in $(python3 "$D/tools/portable/regunits.py" "$E/$ver" "$ver" "$f"); do
          cc "$ver" "$u" "$f [$ver $(basename "$u")]"
        done
      done ;;
    *) cc "${V:-GFZE01}" "$D/$f" "$f" ;;
  esac
done
rm -rf "$E"; exit $rc

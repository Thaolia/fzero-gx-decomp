#!/bin/bash
# Compile decomp sources with the Switch port's GCC flags (its compile_game.py) for AArch64 LP64.
# usage: tools/portable/gccone.sh [--warn] src/<file>.c [...]   (run from the repository root)
# Prints OK/FAIL per file (first 40 error lines on failure) and the undefined fzgx/offset/primer
# symbols of each object. --warn also prints the pointer/integer conversion warnings.
# FZGX_PORT: the port checkout (default: the local link .fzgx/portable/port); DEVKITA64: its toolchain.
D=$(pwd); P=${FZGX_PORT:-$D/.fzgx/portable/port}; G=${DEVKITA64:-/opt/devkitpro/devkitA64}/bin
W=-w
if [ "$1" = --warn ]; then
  W="-Wint-to-pointer-cast -Wpointer-to-int-cast -Wincompatible-pointer-types -Wint-conversion"; shift
fi
INC=$D/.fzgx/portable/port_include
mkdir -p "$INC"
cp -u "$D/build/GFZE01/include/sdk_addresses.h" "$INC/" || { echo "run configure.py first"; exit 2; }
rc=0; E=$(mktemp -d)
for f in "$@"; do
  o=$E/$(basename "$f" .c).o
  if "$G/aarch64-none-elf-gcc" -std=gnu11 -O2 -g0 -fsigned-char -ffunction-sections -fdata-sections \
     -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE -fcommon -D__SWITCH__ -nostdinc -ffreestanding \
     -fno-builtin $W -Werror=implicit-function-declaration -include "$P/src/compat/mwcc_intrinsics.h" -I "$P/src/compat" \
     -I "$D/include" -I "$INC" -DBUILD_VERSION=0 -DVERSION_GFZE01 -DNDEBUG=1 '-D__declspec(x)=' -c "$D/$f" -o "$o" 2>"$E/err"; then
    echo "OK $f"; grep -E "warning" "$E/err"
    "$G/aarch64-none-elf-nm" -u "$o" | grep -E 'fzgx|offset|primer' | sed 's/^/   undefined: /'
  else echo "FAIL $f"; head -40 "$E/err"; rc=1; fi
done
rm -rf "$E"; exit $rc

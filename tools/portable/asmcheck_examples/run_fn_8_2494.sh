#!/bin/bash
# Worked example of tools/portable/asmcheck.py: PAL title fn_8_2494 (the update hook of the 50/60 Hz screen, host-only C in
# src/rel/title/title.c) against its retail asm, then the same run on a copy of title.c with one constant changed (0x9A -> 0x9B),
# which must FAIL with a readable diff. Read-only on the repository; scratch files in a temporary directory.
# usage (repository root): tools/portable/asmcheck_examples/run_fn_8_2494.sh [BUILD_ROOT]   (BUILD_ROOT: the build/ directory that holds
#   GFZP01/<module>/asm, default ./build)
set -u
HERE=$(cd "$(dirname "$0")" && pwd); ROOT=$(cd "$HERE/../../.." && pwd); BUILD=${1:-$ROOT/build}
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
SRC=src/rel/title/title.c
run() { (cd "$ROOT" && python3 tools/portable/asmcheck.py fn_8_2494 --module title --version GFZP01 --host-source "$1" --include "$ROOT/src/rel/title" \
          --spec tools/portable/asmcheck_examples/title_fn_8_2494.json --build-root "$BUILD" --show 3); }
echo "== 1. the host C as committed (expected: PASS)"
run "$ROOT/$SRC"; rc1=$?
echo; echo "== 2. a copy with the constant changed (expected: FAIL with a diff)"
cp "$ROOT/$SRC" "$T/title.c"
sed -i 's/lbl_1_bss_96A = 0x9A;/lbl_1_bss_96A = 0x9B;/' "$T/title.c"
cmp -s "$ROOT/$SRC" "$T/title.c" && { echo "the sed changed nothing: the example is stale"; exit 2; }
diff "$ROOT/$SRC" "$T/title.c" | sed 's/^/   /'
run "$T/title.c"; rc2=$?
echo; echo "result: committed C rc=$rc1 (want 0), changed copy rc=$rc2 (want 1)"
[ "$rc1" = 0 ] && [ "$rc2" = 1 ]

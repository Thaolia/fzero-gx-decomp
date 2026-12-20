# asmcheck: verify PAL / JP host-only C against the retail asm

PAL (and JP) code that has no matching C is written as host-only C read against the retail PowerPC asm; MWCC does not
build it for that version, so nothing proves the C equals the asm. `tools/portable/asmcheck.py` runs the retail asm of one function
(a small PowerPC interpreter over the words of `orig/<V>/files/*.rel`, relocations applied) and the host C (compiled natively with
the port's flags) on the same inputs and compares the ordered log of calls to stubbed callees, the return value and the fields of
the objects the function touches. It is read-only on the repository (scratch files in a temporary directory).

Files: `tools/portable/asmcheck.py` (CLI, spec, harness, report; its docstring is the spec reference), `asmcheck_ppc.py` (the
interpreter; its docstring lists the opcodes and what is not modelled), `asmcheck_rel.py` (symbols.txt, asm listings, REL / DOL
images, relocations), `tools/portable/asmcheck_examples/` (specs and the worked example script).

## Verifying the next PAL-only function

1. `python3 tools/portable/asmcheck.py FN --module M --version GFZP01 --skeleton` prints a spec skeleton: the callees and objects the
   asm refers to, each with the place its relocation record gives (`_at`); `symbols.txt` names can be stale (`lbl_1_bss_96A` of
   PAL is at `.bss+0x972`, `fn_8006CE1C` at `0x8006E408`), the tool never reads an address from a name suffix and stops when
   `symbols.txt` and the relocations disagree about a name.
2. Fill in the spec: argument kinds, inputs (lists, ranges, random), the objects with their fields (retail offset and kind, the
   host C expression), seeds, callee argument kinds and returns. For a callee whose C prototype is not what the kinds give, add
   `"proto"`.
3. `python3 tools/portable/asmcheck.py FN --module M --version GFZP01 --host-source src/rel/M/tu.c --spec spec.json`
   (`--build-root` names the directory that holds `GFZP01/<module>/asm` when the work copy has none). Exit 0 = every case equal.
4. Mutate a copy of the host C (a constant, a comparison) and check the tool FAILS: a PASS proves nothing until the spec has been
   seen to catch a change (`--dump N` prints both sides of case N; `--trace N` the retail instructions executed).
   `tools/portable/asmcheck_examples/run_fn_8_2494.sh` does this for PAL `fn_8_2494`.

## Worked example (PAL title, 2026-12-19)

`fn_8_2494` (update hook of the 50/60 Hz screen, "A4 lot" block of `src/rel/title/title.c`): 42 cases (`unk_6` of the 12-byte
main_rel object in {0, 1, 2, 3, -1, 32767, -32768} x the `s16` return of `rgn_fn_1_A728C` in {0, 1, -1, 32768, 65536, -32768}), the
object `lbl_1_bss_96A` compared: PASS. With `0x9A` changed to `0x9B` in a copy: 30 of 42 cases differ, for example

    CASE 1  mode=0, upd=1
      lbl_1_bss_96A.scene: retail 154 (0x9a)   host 155 (0x9b)

`fn_8_2454` (float argument read from `.rodata`, a call guarded by a branch): 7 cases PASS. `fn_8_5C14` (the language-dependent code
table search of A3, 209 instructions with loops, 7,968 cases over 8 language values, spec from
`asmcheck_examples/make_title_fn_8_5C14_spec.py`): PASS, the result of A3's earlier harness
reproduced by the tool; changing the length of one table in the host copy fails with
`return value: retail "res_a_de+0x1f"   host "res_b_de+0x20"`.

## How the interpreter was checked

Against `qemu-ppc-static -cpu 750` (scratch harness, not in the tree): 9,000 random snippets of 1 to 4 instructions (integer ALU,
carry, rotates, compares and CR logic, loads / stores incl. update and byte-reversed forms, divisions, FP arithmetic and fused
forms, `fsel`, conversions, conditional / CTR branches) on random register, FPR, CR and XER.CA state, every register, FPR, CR,
CA and the buffer compared: 0 differences once `fsel` (operand order) was fixed, which the first run found. `stfs` of a double that is not a
single rounds to nearest (as qemu); real hardware truncates (Dolphin's `ConvertToSingle`), MWCC code does `frsp` first.
`lmw`/`stmw`, `lwarx`-class and the SPR/CR moves other than the ones listed were not differentially tested.

## What a PASS does not prove

Only the listed cases; the callees are stubs (their effects are what the spec's returns and logs say); floats compare exactly unless
`float_tol`; the host is x86-64 SSE, not AArch64 (no fma contraction is tested); host memory the spec does not name is not
compared (the retail side reports every write outside the stack, the spec objects and the allocated blocks, the host side cannot);
`.bss` and unnamed objects start as zeros; the interpreter models neither XER.SO/OV, FPSCR, paired singles, `fres` / `frsqrte`,
stack arguments, `dcbz` and cache control nor exceptions (an opcode it does not model stops the run, naming the opcode and the
address); a host callee the spec does not stub traps the harness.

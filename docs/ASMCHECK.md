# asmcheck: verify PAL / JP host-only C against the retail asm

PAL (and JP) code that has no matching C is written as host-only C read against the retail PowerPC asm; MWCC does not
build it for that version, so nothing proves the C equals the asm. `tools/portable/asmcheck.py` runs the retail asm of one function
(a small PowerPC interpreter over the words of `orig/<V>/files/*.rel`, relocations applied) and the host C (compiled natively with
the port's flags) on the same inputs and compares the ordered log of calls to stubbed callees, the return value and the fields of
the objects the function touches. It is read-only on the repository (scratch files in a temporary directory).

Files: `tools/portable/asmcheck.py` (CLI, spec, harness, report; its docstring is the spec reference), `asmcheck_ppc.py` (the
interpreter; its docstring lists the opcodes and what is not modelled), `asmcheck_rel.py` (symbols.txt, asm listings, REL / DOL
images, relocations), `tools/portable/asmcheck_examples/` (specs, host C, one JSON file per example in `examples.d/` and its runner `run_examples.py`).

## Verifying the next PAL-only function

1. `python3 tools/portable/asmcheck.py FN --module M --version GFZP01 --skeleton` prints a spec skeleton: the callees and objects the
   asm refers to, each with the place its relocation record gives (`_at`); `symbols.txt` names can be stale (`lbl_1_bss_96A` of
   PAL is at `.bss+0x972`, `fn_8006CE1C` at `0x8006E408`), the tool never reads an address from a name suffix and stops when
   `symbols.txt` and the relocations disagree about a name.
2. Fill in the spec: argument kinds, inputs (lists, ranges, random), the objects with their fields (retail offset and kind, the
   host C expression), seeds, callee argument kinds and returns. For a callee whose C prototype is not what the kinds give, add
   `"proto"`.
3. `python3 tools/portable/asmcheck.py FN --module M --version GFZP01 --host-source src/rel/M/tu.c --spec spec.json`
   (a work copy has no `build/GFZP01/config.json`, no asm listings and may have no `orig/`: `--build-root MAIN/build`, `--orig-root MAIN/orig`;
   or `--root MAIN --host-root WORKCOPY` when the retail inputs live in one tree and the host C and its headers in another; see `--help`).
   Exit 0 = every case equal.
4. Mutate a copy of the host C (a constant, a comparison) and check the tool FAILS: a PASS proves nothing until the spec has been
   seen to catch a change (`--dump N` prints both sides of case N; `--trace N` the retail instructions executed).
   `tools/portable/asmcheck_examples/run_examples.py` does this for every example of `examples.d/` (one `NAME.json` per example, so two agents never edit the same file; a legacy `examples.json` list is still read first, `--split LEGACY.json` moves its entries; `--list`; `--only NAME`;
   `--quick` samples the mutants; `--tool-dir DIR` tests another copy of the tool, for example `git show OLD:tools/portable/asmcheck*.py`
   in a scratch directory: an example that needs a new feature then shows BAD with the old tool's message). `run_fn_8_2494.sh` is the
   original single example.

## What the tool handles (round 13)

- **Frame helpers.** `bl _savegpr_N / _restgpr_N / _savefpr_N / _restfpr_N` (recognised by the words at the call target, `stw|lwz|stfd|lfd rK,
  (K-32)*size(r11)` up to r31/f31 and `blr`, never by a name: PAL symbols.txt has `__save_gpr+0x8`) are executed as the function's own
  code: no log event, no poisoned register, the saved registers really go to / come from the frame. A spec entry for one is unused (a note).
- **Paired singles (round 14).** Every FPR has two slots: ps0 (the double the scalar instructions use) and ps1 (a single, or *undefined*). `psq_l /
  psq_lu / psq_st / psq_stu / psq_lx / psq_stx / psq_lux / psq_stux` with qr0 (unquantized singles; W = 1 loads one float and sets ps1 = 1.0,
  stores one), and `ps_add sub mul div madd msub nmadd nmsub muls0 muls1 madds0 madds1 sum0 sum1 sel merge00 merge01 merge10 merge11 mr neg abs
  nabs cmpu0 cmpo0 cmpu1 cmpo1` (every result rounded to single per slot, fused forms with the exact product) run as written; MWCC's f14..f31
  frame saves (`stfd` + `psq_st`, `psq_l` + `lfd`) are just instances of this, no pattern is recognised any more. What defines ps1: `lfs` family
  (both slots; the SDK's `PSMTXIdentity` only produces an identity because of it: example `ps_PSMTXIdentity`), `psq_l`, the ps ops. `lfd` leaves it
  alone (MWCC's frame restore needs that), a scalar arithmetic result or a callee's volatile registers leave it *undefined* (None): arithmetic,
  compares or a merge of the value into ps0 that reads an undefined ps1 stops the run with the instruction's address, a `psq_st` of it writes the
  poison word `0x7FC0DEAD` (a frame save of a caller's register round-trips). A merge or any other instruction that makes an undefined ps1
  DATA (ps0 of a result) stops the run; one that only moves it into ps1 (`ps_mr`, the ps1 half of a merge) keeps it undefined. Refused with the
  reason: any GQR other than qr0 (`psq_l ... qr2`; example `refuse_paired_single_data`), `ps_res`, `ps_rsqrte`, record forms. Why qr0 only: the PAL
  DOL's `__OSPSInit` and `mathutil_init` set GQR0 to 0 (unquantized singles) and nothing else writes it but `OSLoadContext`'s restore of a saved
  value; `mathutil_init` also sets GQR2..5 to the u8 / u16 / s8 / s16 pairs `0x00040004 ...`, which would make the 530 `psq_* qr1..7` sites of the
  listings (of 7,931 `psq_*` in all, counted by address) runnable (not done).
  `asmcheck_ppc.py --selftest` checks the semantics against values written out by hand.
- **Where a callee is.** spec key `"at": "main_rel:.text:0x4A140"`; a branch that has no relocation record (inside one REL, every call of a
  DOL function) gives its target and name itself, and a name that symbols.txt places elsewhere is a STALE NAME error; a name only the asm
  listings carry (`# .text:0x.. | 0xADDR |` + `.fn|.obj|.sym name`, live units only) is the last resort and is reported as `[asm listing]`; two
  different addresses for one name (`@123`) are an error. `--skeleton` lists these callees and leaves the frame helpers out.
- **Module `main` (the DOL)** for the function itself: words from `orig/<V>/sys/main.dol`, listing from `build/<V>/asm`. r2 / r13 are the SDA
  bases the game sets in `__init_registers` (read from its `lis/ori` words, not from a table): USA `0x801AEE40 / 0x801AE3C0`, PAL
  `0x801B2320 / 0x801B1820`; each agrees with the displacement of every `SYMBOL@sda21` instruction of its DOL listing (1,429 + 4,314 for USA,
  1,364 + 6,009 for PAL: `run_examples.py --only sda_bases`). JP has no `orig/GFZJ01/sys/main.dol` here: a DOL function of it is refused
  with a message.
- **Spec additions.** callee `"effect": "memset" | "memcpy"` (the stub does it, on both sides), callee arg `"ign"` (register skipped) and
  `{"kind": "pkt", "fields": [{"off", "kind", "host_off"}]}` (a struct behind a pointer, field values logged); `"unregistered": "ok"` (a
  pointer into no registered object is not compared by value, counted in the report); a `normalize` rule that rewrites a line to `""` drops
  the event (a retail-only call such as `__cvt_fp2unsigned`); `proto` names the HOST function; host events are compared whole (not cut to
  the argument count).

## What the tool handles (round 14)

- **A callee that writes through pointer arguments.** Callee arg `{"kind": "out", "fields": [{"off", "kind", "value", "host_off"}, ...], "log":
  "none" | "ptr" | "old"}`: the stub stores each field through the pointer (a NULL pointer: nothing), on both sides, after logging. `value` is a
  number, `"$var"`, `{"values": [..]}` / `{"counter": [start, step]}` (by call number), `{"obj"|"func": label}` or null (a pointer kind). `log`
  `"none"` (default) logs nothing for the pointer (a pointer into the caller's frame is no registered object), `"ptr"` its label, `"old"` the
  fields BEFORE the stores (an in / out record). Examples `out_fn_1_156198` (a 32-byte record), `stack_fn_1_2A500` (a 12-byte record and a float).
- **A callee the host TU defines itself.** Callee key `"host_defined": true`: the tool compiles a copy of the TU (`#line` keeps the diagnostics)
  with the DEFINITION of that function renamed `ac_def_<name>` (found outside comments, strings and directives as `name ( ... ) {`; prototypes
  and calls keep the name), so the TU's own functions call the spec's stub. The callee's `proto` is declared just before each renamed
  definition, so a static helper defined above its caller with no prototype of its own still has one (example `host_defined_static_helper`);
  give a `proto` that matches the TU's declaration. Without the flag the harness stops with `redefinition of 'f'` and a hint naming the callee
  (example `host_defined_flag_missing`). A definition inside an included header is not renamed (the tool says so when it finds none in the
  source). Example `font_fn_1_4B1D4_whole_tu` runs round 12's F4 spec against the WHOLE `src/rel/main_rel/font.c` (no cut copy: six callees
  defined by that TU, two inside `#if` arms) and passes with the same mutants.
- **Stack arguments.** Beyond r3..r10 / f1..f8 (EABI) a callee argument is read from the caller's parameter area, `8(r1)` up, 4-byte slots,
  doubles 8-aligned (a prototyped `f32` is a 4-byte single; in the variadic part of a `proto` it is a promoted double); the function's own
  arguments are written there the same way. Examples `stack_in_fn_1_128B60` (ten pointer arguments, two on the stack), `stack_fn_1_2A500`
  (a ten-argument callee). **Variadic functions:** `"function": {"variadic": true}` sets CR1.EQ as the caller would (an FPR argument is present), so the
  prologue's `bne cr1` save of f1..f8 runs or not; callee arg `{"kind": "va", "args": ["s32", "f64", "str", ...]}` reads the EABI `va_list` the
  function built (`{gpr, fpr, pad, overflow area, register save area}`) and logs the values; the host stub receives a `__builtin_va_list` (the proto
  names it) and reads the same kinds with `va_arg`. Examples `va_OSReport_regs` / `_overflow` / `_none` (the PAL DOL `OSReport`).
- **Smaller.** Callee `"returns": {"obj"|"func": label, "off"}` for a getter that returns a pointer; a double compared in a call log prints with 17
  digits when 9 are not exact (the logs are compared as text: a `f64` argument that differed at the tenth digit used to pass, so an earlier
  proof of a double argument could now FAIL); an integral double the host prints without a point (`1e10`) is read back as a float. Scalar
  floating-point results, single-precision ones too, leave ps1 undefined (conservative: a refusal or a FAIL, never a false PASS).

## Limits that remain

When a spec stubs `memset` / `memcpy`, every call to them that GCC emits in the host TU on its own (a zero initialiser, a struct copy) reaches the
stub and shows as an extra event: the harness itself copies with byte loops, not libc. `fres` / `frsqrte` / `ps_res` / `ps_rsqrte` (Gekko's
estimate tables: `include/fzgx_ppcfp.h` holds a frsqrte table under an owner warning not to extend or copy it, there is none for fres), XER.SO / OV
(`addo` ...), FPSCR, `bcl`, string / cache instructions and quantized paired singles stay unmodelled (the tool refuses). Over every PAL listing
(6,083 `.s` files): no OE=1 instruction exists, `fres` 1 site, `frsqrte` 11, `mffs` 16, `mtfsf` 17, `mcrxr` 2, `ps_res` / `ps_rsqrte` none: the first
three are SDK math, the rest OS / library code, none of it a host arm today (`PSMTXQuat` needs `fres`). A `va` argument reads
at most the kinds the spec lists: a callee that decides from a format string how many it reads needs one spec per format.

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
`.bss` and unnamed objects start as zeros; the interpreter models neither XER.SO/OV, FPSCR, quantized paired singles (GQR != 0), `fres` / `frsqrte`,
`dcbz` and cache control nor exceptions; whether a scalar single-precision result also fills ps1 is not modelled (reading it stops the run) (an opcode it does not model stops the run, naming the opcode and the
address); a host callee the spec does not stub traps the harness.

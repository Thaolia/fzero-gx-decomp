# Assembly and compiler-diff device policy

Owner-directed source-faithful reconstruction standard, updated 2026-11-16.
This supersedes the blanket rules that whole assembly functions must be split into
`.s` files and that inline kernels must be moved out of C translation units.

The deciding questions are **what was the original implementation language and
organization, and what does this game's retail object prove?** A `.c` suffix does
not make a function natural C, and a matching hash does not prove source fidelity.
See [the pinned convention survey](RECONSTRUCTION_STANDARDS.md).

## 1. Evidence for original assembly

SDK, runtime, MetroTRK and middleware sources can legitimately contain whole
assembly functions and assembly blocks inside C functions. Reconstructing their
original form is not a compiler-diff device.

Record evidence next to the implementation and in reviewed provenance. Useful
positive evidence includes:

- a version-compatible SDK/middleware reference showing that routine or block as
  assembly, cross-checked against this game's instructions and relocations;
- copied or patched exception-vector/trampoline fragments, entry labels, privileged
  machine-state operations, or context saves that must precede a C prologue;
- an instruction form, register contract or update chain shown by a concrete MWCC
  probe not to arise from the proposed C or intrinsic implementation.

A tiny leaf with no stack frame, an unfamiliar instruction, a difficult allocation
mismatch, or another project's assembly workaround alone is not proof. Do not
classify every `mfspr`, carry operation or paired-single instruction as necessarily
hand-written: account for compiler intrinsics and generated forms.

Prefer a genuine compiler intrinsic when it fits the original source abstraction
and matches. Measure its effects on scheduling and registers. Do not split or
rewrite a known original mixed C/assembly routine solely to make it look like C;
do not replace ordinary compiler-generated C with assembly because it is easier.

## 2. Preferred reconstruction form

1. **Original C or C++:** reconstruct natural source in the original language, with
   shared types, meaningful operations and the measured compiler/ABI settings.
2. **Original CodeWarrior assembly functions in a C/C++ translation unit:** keep
   `asm` functions, `nofralloc`, operand parameters and entry labels alongside the
   related C when evidence supports that organization. Preserve static linkage and
   native data/literal ownership. Whole-TU fidelity is preferred over artificial
   splits; a split is an incremental build technique, not the final goal.
3. **Original inline assembly:** keep the block in its original C function. Use a
   shared header macro or inline helper where the original abstraction was shared
   or evidence supports it, not as a mandatory hiding place for all assembly.
4. **Original standalone assembler:** retain a `.s` unit with `asm: true` in
   `units.json`. Existing verified standalone reconstructions remain valid; migrate
   them only through a reviewed, compiler-backed change with positive evidence.
5. **Uncertain language or organization:** preserve the verified reconstruction,
   record the uncertainty and investigate. Another game's SDK version is a lead,
   not authority to copy its body, layout, pragma, assertion or compiler options.

Original assembly commonly appears in architecture-register helpers, cache and
context routines, runtime save/restore stubs, exception entry, and paired-single
math. This is a reason to investigate those families, not blanket approval of them.

### Scoped enforcement and OS.c

`config/original_assembly.json` records reviewed C-source assembly spans by source
path, enclosing function, form and SHA-256 of the comment/whitespace-independent
assembly tokens. A3 checks whole CodeWarrior asm functions as well as inline blocks.
An added, changed, moved, duplicated or missing registered body requires review;
there is no file-wide exemption and `fzgx-allow: A3` cannot authorize one.
This is a review guard, not an exhaustive C preprocessor or a replacement for the
compiler and retail oracle. Header kernels remain reviewed shared infrastructure.

The accepted OS.c form is one mixed translation unit: `__OSDBIntegrator`,
`__OSDBJump`, `__OSFPRInit`, `OSExceptionVector` and
`OSDefaultExceptionHandler` remain original assembly functions. `__OSPSInit`
retains its C calls/prologue/epilogue and original GQR-reset block. Their copied
fragment boundaries and the original small-data/literal layout remain intact.
No per-file lint exemption or artificial OS split is needed.

Runner-bound matchers still must not introduce assembly or modify the registry.
Original-assembly additions, migrations and header kernels are reviewed changes
made through a PR or an owner-directed manual session. Preserve attribution and
follow [the source-import policy](SOURCE_IMPORT_POLICY.md).

## 3. Compiler-diff devices

A device is a construct whose sole purpose is to steer compiler output and that
the original plausibly did not contain: dead compares/stores, inert identity
helpers, fake parameter/local copies, value-preserving bit tricks, unjustified
`volatile`, padding or pragmas used solely to force an allocation/schedule.
An original ABI declaration, SDK `register` operand, hardware `volatile`, genuine
representation union or evidenced SDK pragma is not a device merely by spelling.

- New device-free reconstruction is the preferred deliverable. A matching device
  is not natural-C completion. Do not weaken guards or relabel debt to claim it.
- Existing accepted devices remain tracked debt; do not regress a verified match
  simply to remove a marker. A reviewed debt change must be explicitly identified
  as a device, not ordinary source progress.
- Every device has a comment starting `WARNING: compiler-diff device, not original
  code`, giving the honest form and measured residual (rows or words). Device
  changes identify themselves in commit and PR titles.
- Assembly inserted solely to steer the compiler, such as dead register writes,
  is not original assembly. A scoped original-assembly entry cannot legitimize it.
- Layout placeholders (owner, 2026-12-07): an invented, never-called `static` function whose only purpose
  is to make MWCC lay out a TU's `.bss` in retail order is a device and carries the marker comment. It is
  accepted for a TU hoist only when the hoist lowers the total number of devices (the TU's own removed
  devices exceed the placeholders it adds, as `main_rel/load.c`: 7 devices become 4). Decide per TU; the
  gate's device count (`grep -r "compiler-diff device" src include | wc -l`, 841 at 2026-12-07) must go down,
  never up, and a placeholder that only moves the count is refused.
- Pool-order helpers (owner, 2026-12-08): a `static` helper under `#pragma auto_inline on` that makes MWCC create a pool literal
  before the function that uses it (retail pooled it earlier) is a device and carries the marker. The owner accepted +2 for the
  `main_rel/camera_c.c` hoist (`camera_reset_view`, `camera_sway_half`: 835 -> 837) after a search for a natural spelling
  (`static inline`, `inline`, plain `static` under `-inline auto`/`on,auto`/`auto,deferred`, `auto_inline off` on the callers) found none;
  the gate runs with `--devices 837`. This is an exception per TU, not a rule: the total must still go down afterwards.
- Regional-fragment cost accepted for `main_rel/spline_d.c` (owner, 2026-12-08). The TU's units build for different regions (E, E+P,
  E+P+J), so `rel_hoist` leaves the PAL/JP units in `spline_d_regional.c`, which copies the blocks and their 13 marked devices
  (`rlwnm` / one-field flag): 14 markers in `spline_d.c` + 13 in the fragment, total 835 -> 848 on the r700 copy (+13); the shipped r710 recut (two TUs, see PORTABLE_TYPES r710) measures 847: the 12 `rlwnm` markers
  and the one-field flag helper `spline_flag_set` copied into `spline_d_b_regional.c` (+12 +1 over the 834 left after the hoist removed `GXColor`).
  The owner accepted that rise for this hoist (it removes 10 units, the `.fzgxpool` primer, `FZGX_OWNER` and four `.bss` import units, and the
  `.bss` order needs no placeholder) on the same terms as `camera_c` (+2): an exception for this TU, not a rule; the total must still
  go down afterwards. The way down is the 14 markers themselves (every one retired from `spline_d.c` also disappears from the fragment, so it
  is worth two); gate runs with `--devices 848` until then. A hoist next to units that also build PAL/JP must count `<tu>_regional.c`
  before it is proposed (`rel_hoist_check.py` step 6 gives the real delta).
- `.bss`-order helpers (owner, 2026-12-08, r710): a plain `static` helper that MWCC inlines into its caller and that exists to name the
  `.bss` objects in retail's first-use order (`sfdmpv_copy_bufs`, `sfdmpv_copy_pair` in `sfd_mpv.c`, `fn_12_388C4_format` in `mwsfdlib.c`) is
  treated like the pool-order helpers below: no marker, an extension of the r690 rule to the `.bss` order. It is not a placeholder (it is called).
- Dead retail statics with a retail trace (owner, 2026-12-11, r790): `get_tex_id` and `font_test` in `main_rel/font.c` are functions the original wrote
  and the link stripped (retail holds their strings and constants: the error text `ARAM FONT SEARCH ERROR at get_tex_id` in `.data 1C39C`; the magenta colour,
  240.0f, 0.09f, 0.095f and "It's Font\nTest." for `font_test`). Their bodies and `font_test`'s name are reconstructions, so they are written as
  ordinary code with a plain comment ("Original dead static") and no marker: 794 -> 792. `font_int_to_float` has no name or string trace (only a
  `.rodata 10F8` constant), so it stays a marked placeholder. `strip_allow.txt` lines 50 and 53 still say "placeholder".
- The `__rlwnm` intrinsic is original code (owner, 2026-12-08, r710). A variable-count bit test that no C spelling reproduces (24 spellings measured
  for `fn_1_F89E4`, `fn_1_F8CF0`, `fn_1_F8C50`: none identical) is written with the `__rlwnm` intrinsic and carries no marker, as already in
  `story_mode_b.c`, `emblem.c`, `toolkit_regional.c`, `sel.c` and `emb_memcard_b.c`. The 12 sites of `spline_d_b.c` and their 12 copies in
  `spline_d_b_regional.c` lose their markers (total 846 -> 822); `coli.c` and `coli_b.c` were reviewed with the same reading the same day (owner: "coli.c et coli_b.c: revoir les rlwnm"): their 4 markers
  (`coli_bit`, the constant-amount `li/rlwnm` in `fn_1_17098`, and the two in `coli_b.c`) are plain comments now, MWCC byte change 0, total 821 -> 817.
  The 22 others followed on the owner's go ("go pour les 22 autres rlwnm"): `objput.c` (13), `rob.c` (4), `car.c` (2), `game.c`, `effect.c`, `name_entry.c` (1 each) are plain
  comments too, 817 -> 795, MWCC byte change 0. The 23rd site, `memcard.c` `fn_1_ABB4C`'s `__rlwnm(..., 0, 31, 31)` (rotate by a zero register), followed on the owner's go the next day: 795 -> 794. No marked `__rlwnm` remains. The one-field flag helper `spline_flag_set` (`fn_1_F7F48`, a `static inline` helper that keeps `cond` in r6;
  19 spellings measured, only it gives the same bytes) is likewise accepted as original code, unmarked (-2: 822 -> 820).
- Hoist of `main_rel/cloth.c` at +1 device (owner, 2026-12-08, r710): the retail zero vectors 0x77F8 and 0x7804 must be NON-const objects placed in
  `.rodata` (`__declspec(section ".rodata") static CasVec`; a `const` object makes MWCC load the three words before the loop and `fn_1_10161C` falls to 87.7 %),
  which keeps a `compiler-diff device` marker (precedent: `car.c` `zero_7C`/`zero_88`, `font.c` `lbl_1_rodata_26B8`). The owner accepted the +1 for this hoist
  (3 units -> 1, `cloth_a.c` merged into `cloth.c`, `fn_1_1030D4` already cut to `bg_common.c`): an exception for this TU, not a rule; total 820 -> 821.
- Plain `static` helpers defined above their caller (owner, 2026-12-08): a `static` function under `-inline auto` (no `auto_inline on`) that the
  retail pool order shows was defined before its caller and inlined into it (`main_rel/screen_effect_b.c`: `fn_1_7B2E8_bounds`, whose
  `sum[3]` image retail creates before the `LoadArgs` image, and `fn_1_7B558_models`, whose 63.0f and colour literals retail creates before
  427.0f) is ordinary C the original may have written and carries no marker; neither does the initialised local nobody reads (`unread_image`,
  the 20-byte image 0x3354..0x3368) which has the same precedent as `unread_6F0` in `story_mode.c`. This is not the `auto_inline on` case above.
- r800 owner go (2026-12-12, "j'approuve le tout pour r800/lot5"): seven readings applied, 787 -> 777, MWCC byte change 0 (both versions `16 files OK`). `__rlwinm` is original code like `__rlwnm` (`coli.c` 4046, 4512, 2 markers); the `__fmadds` intrinsic is original code (`enemy_ctrl.c` `cpu_madd`, 1); `game.c` `fn_1_2C768` is an original dead static whose empty varargs stub stands for the stripped debug printer (retail strings, no caller: the `get_tex_id` case, 1); the four `car.c` placeholder pairs carry one marker each instead of two (4 removed); the marker of `fn_12_3E394.c` that sat on no construct is a plain comment (1); `GXInit.c`'s whole-file `#pragma peephole off` is the unit's own flag `-opt nopeephole` in `units.json` (as `dol/axfx/chorus.c`; 1). Host-only, not a marker: `car.c` `fn_1_8472C` and `fn_1_84860` clamp the garage index to 0..3 under `#ifndef __MWERKS__` (NULL takes the default-colour path; retail reads whatever lies there).
- PAL regional copies repeat the markers of the USA block they copy (owner go, 2026-12-13, "go pour les 10 unites interview et customize"; lot 30 of PAL round 2): the three `customize` units that
  carry a marker (`_epilog` `EPILOG_*`, `fn_3_ACF4.c` `fn_3_BA74`'s `#pragma opt_common_subs off`, `toolkit_b/fn_3_2BFB4.c` `TB_*`) are cut as GFZP01 fragments with the marker line unchanged, so 777 -> 780.
  The same go covers the ten `interview` units (lot 26) whose prologue carries the marked groups `IV_DATA`, `IV_S16` / `IV_P` / `IV_STR` and `FONT_COLOR_ARG`: copied with their markers into `interview_pal_regional.c`, +4, so 780 -> 784 (the gate runs with `--devices 784`).
  The count of lines grows with every such copy; the copy is not a new device, the same construct steers MWCC for PAL's bytes.
- PAL round 3 add-ons (owner go, 2026-12-14, "go intégrer les patchs"; lots 32, 36, 37 of r810): `main_rel/game.c` is cut as 18 whole-TU fragments (`game_pal32k_regional.c`, the USA TU with every function outside the run placed in `.fzgxpool`) that copy the 14 marker lines of `game.c`, 784 -> 798, replacing the 21 code-only fragments of option A (+49 functions over A);
  `sel_static_disp` `fn_1_136174` and `fn_1_13A9B8` (PAL's source reads `if (id != 5) return;`) copy the 4 marker lines of the prologue items they need (`FONT_COLOR_BYTES/WORD`, `FN_1_4CF3C_ARGS`), 798 -> 802; `include/dolphin/ax.h` gets PAL's 0xF4-byte `AXPB` under `VERSION_GFZP01` (no marker). The gate runs with `--devices 802`.
  The `.fzgxpool` redirect of the whole-TU fragments is build scaffolding of the same kind as the pool primers, not a marker.
- PAL round 4 held patches (owner go, 2026-12-14, "intègre tout, commit et push dès que la gate passe", given after the round-4 report that listed them; lots 40-43 of r810), 802 -> 841:
  `lot41_devgo` (`avdisp_mat` / `avdisp_state` / `avdisp_tail` fragments copy 7 marker lines, +44 functions), `lot42_devgo` (`render_util`, `msghndlr` whole-run fragments copy 4 marker lines, +18),
  `lot43_devgo` (`sel_pal43k_regional.c` 4 and `sel_b_pal43k_regional.c` 24 marker lines, replacing the marker-free `*_pal43w_regional.c` of lot 43, +38 functions);
  `lot40_vk`: `ACCESSORY_NO_DRAW_ID` in `src/rel/main_rel/accessory.c` is 184 under USA and 185 under `VERSION_GFZP01` (the one version-keyed edit of a USA TU for this lot, no marker, USA objects identical), so `accessory.c` is built whole for PAL (it replaces the code-only `accessory_pal40_regional.c` and the lot-40 `fn_1_1166EC` PAL name; the 4 `face` fragments are the same as before).
  The gate runs with `--devices 841`. Still held and still needing their own go: the other marker-carrying TUs, `GXInit` / `GXMisc`, the asm bodies lint A3 refuses, and any asm hoist.
- PAL round 5 held patch `lot54_pilotpoint_devgo` (owner go, 2026-12-14, "intègre tout, commit et push", given after the round-5 report that listed it), 841 -> 850: `src/rel/pilotpoint/pilotpoint_pal54k_regional.c` is the USA `pilotpoint.c` as a whole-TU PAL fragment (11 fragments, +22 functions), so it carries the 9 marker lines of that TU. `lot50_align` and `lot55_splitsfix` of the same go copy no marker. The gate runs with `--devices 850`. Still held and still needing their own go: the other marker-carrying TUs, the asm bodies lint A3 refuses, and any asm hoist.
- Removing a device is real remaining work. Replacements still need the full
  compiler, object, relocation, lint and sixteen-target hash gates.

Inventory both `WARNING: compiler-diff device` and `WARNING: device` in `src/` and
`include/`. Marker counts are not a count of distinct devices or affected functions;
unmarked constructs still need review.

## 4. What "done" means

The active target is USA GFZE01. Completion requires:

1. all functions and data in its sixteen executables match;
2. natural C/C++ wherever the original used C/C++;
3. original assembly only with evidence and an appropriate reconstruction form;
4. zero compiler-diff devices, with readable shared types and reproducible ownership.

Other regions require their own legally obtained inputs and separate verification.
Executable parity alone does not prove source-owned data or reconstructed assets.

## 5. Metrics

Report binary matching, source form and device debt separately:

- **Binary match:** regenerated objdiff report and all sixteen independent hashes;
  identify any retail fallback objects rather than treating them as authored source.
- **C-authored credit:** `fzgx sync`, then `fzgx honest`; this excludes registered
  original asm functions, mixed functions and standalone assembly. It can still
  include unclassified header kernels and compiler-diff devices, so it is not a
  certified device-free natural-C total.
- **Assembly/mixed source:** the current configured function inventory, ledger
  `asm` status and per-function `source_form`. Mixed C/assembly is distinguished
  from whole-function and standalone assembly, regardless of file suffix.
- **Device debt:** marked spots and files, plus any audited unmarked debt. A
  device-free total needs a separate audit; do not infer it from C file counts.

Historical ledger rows include retired symbols. Use the current retail-function
inventory for denominators, and preserve all historical provenance when syncing.

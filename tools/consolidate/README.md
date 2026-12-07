# TU consolidation tools

Deterministic passes that merge adjacent matched units into larger compile units and retire
`noprologue` blocks. Each candidate is accepted only when the compiled object is unchanged
(per-function `.text` bytes and relocations, or the whole unit's section bytes, relocations and
defined symbols); the full gate (`gate.sh`: three region builds + `fzgx lint`) still decides.
Run from the repository root; dry-run first.

| script | what it does |
|---|---|
| `consolidate_all.sh` | runs every merger below with `--apply` until the unit count stops falling |
| `apply_unpooled_all_v3.py [--dry-run]` | merges adjacent unpooled `.text`-only runs (REL, dol/, movie_module/) |
| `apply_reloc_derived_multi_primer.py [--dry-run]` | pooled REL merges; pool maps re-derived from relocations |
| `apply_reloc_derived_dol_mm.py [--dry-run]` | the same for dol/ and movie_module/ |
| `apply_multisection_rels.py`, `apply_multisection_dol_mm.py` | merges whose `.data/.rodata/.bss` must also be contiguous |
| `nopro_retire.py [--fix] [--apply] [TU...]` | drops `noprologue` when the prologue-deduped block leaves the unit's object identical; `--fix` reconciles duplicate/retyped declarations (`declfix.py`, cast views disabled) |
| `devprobe.py` | removes each pragma device's pragma and reports whether the unit's object is unchanged |
| `devprobe_tokens.py` | the same for `volatile` and one-member-carrier devices |
| `unitcmp.py [--version V] FILE...` | every unit of FILE, git HEAD vs working tree, in all regions of its `matching_for` |
| `pragma_prune.py [--apply] FILE...` | removes optimizer pragmas that leave every unit (all regions) unchanged |
| `tuflag.py [--all]`, `apply_tuflag.py` | is a pragma kind really a TU-wide build flag? (all units of the TU, all regions) |
| `tuversion.py` | strips all optimizer pragmas of a TU and tries each compiler version x fp_contract |
| `pairdiag.py`, `merge_prep.py` | why adjacent clean units of a TU do not merge; reconcile their declarations |
| `steer_prune.py --kind K [--apply]` | removes steering that no longer changes any object: `volatile`, one-member `carrier`s, `register`, `castview` (`*(T *)&x`), `pcast` (`(T)(e)`), `icast` (`(T)x`), `ptrcast` (`(T *)e`), `plus0`, `derefaddr` (`*&x`), `parens` (`((x))`), `soloparen` (`(x)`), `unusedlocal` (declarations inside function bodies whose name is never used); per block, bisected on failure, all regions |
| `pragma_rank.py`, `pragma_diff.py`, `trysrc.py` | rank pragma setters by words changed; show the asm diff; try a hand rewrite (scoped to one function) against the unit object |
| `tu_data.py CAND UNIT SECTION LO` | a candidate's data section against retail, relocated words masked, before `tu_own_data.py` |
| `rel_hoist.py rel/MODULE/TU.c [--symbols] [--apply]` | the hoist step of a block-format REL TU whose source already defines its owned objects once under their retail names (no `__fzgx_obj_`/`__fzgx_offset_` copies, no `.fzgxpool` primers): compiles the TU, derives the `.text/.rodata/.data/.bss` ranges of ONE unit (retail bytes of `.rodata/.data` compared, link-stripped static helpers listed in `strip_allow.txt`), deletes or trims the data-import units those ranges overlap (source, splits, `state/dataimports`), writes the unit and, with `--symbols`, the object sizes/names into `symbols.txt`, then links under the build lock and puts everything back if the hash fails; `--patch OUT.patch [--patch-base REV|DIR]` writes the run as one minimal patch (`git apply --unidiff-zero`, independent of other TUs' patches: `python3 tools/fzgx/tu_patch.py check *.patch`); refusals say where to cut (restarted literal pool, straddling import, neighbour readers) |
| `rel_data_split.py rel/MODULE/data/U.c SYM... [--apply]` | the REL twin of `data_split.py`: splits a hand-owned data-import unit at object boundaries (cut at the start and the end of a range a TU is about to own: `rel_hoist.py` trims a head or a tail of an import unit but refuses one that straddles the range); the parts keep the preamble, symbols and import records follow by address, new units join `hand_owned.json`; the unit text is read by `datatext.py` (plain blocks, bare `.bss` definitions, `#ifdef __MWERKS__` groups; a cut inside an X-retail owner view is refused), `--list` shows the cut points |
| `rel_import_defs.py rel/MODULE/TU.c --range SEC:LO-HI [--skip A,B] [--check] [--splice]` | turns data-import units (or, for a symbol with no importer unit, its retail bytes and the `data:` attribute of symbols.txt) into the plain definitions a hoisted TU owns: no `__declspec(section)`, no `aligned()`, `static const` in `.rodata`, `explicit_zero_data` only around all-zero objects, scalar `.bss` objects with `= 0`, typed `data/*.h` includes and extern lists carried over, objects ordered by retail address; `--check` compiles the block alone with the TU's profile and compares every object (section, offset, size) and the `.rodata/.data` bytes (relocated words masked) with retail; `--splice` inserts it before the first `fzgx:begin`. `rel_hoist_src.py` calls it for the aggregates it could not spell |
| `rel_hoist_src.py rel/MODULE/TU.c [--static-helpers] [--check] [--headers]` | proposes the source half of the hoist: maps each scaffolding alias (`<fn>__fzgx_obj_*`, `__fzgx_pad_*`, `__fzgx_offset_*`) to its retail name, emits the definitions by address with `= 0` on scalars, drops the `#ifdef` groups and primers and prints the header type changes; lists what stays manual; `--check` compiles the proposal as one object and ends with a numbered TO DO list (what stays manual, header types, the measured refusals of `rel_hoist.py`) or `READY` |
| `rel_pool_literals.py rel/MODULE/TU.c [--retire] [--strings\|--strings-offsets] [--check] [--score] [--out FILE]` | turns the reads of the retail literal pool (`lbl_<m>_rodata_XXXX`: scalars, `[k]`, `p->member` through a local pointer, `*(f32 *)&..`, `(uptr)p + k`, `P32(..)` macros, scaffold `fzgx_pool_*` objects) into the f32/f64 literals at their use sites, the value from the RETAIL bytes (libclang, 32-bit probe + `__MWERKS__`). An address that escapes, a table indexed by a variable, an aggregate copy, an integer word and a `volatile` read stay and are listed; a name the port's `#else` branch still uses is pinned (the output compiles for the port: gccone). Deletes the pointer aliases, the unreferenced declarations and, with `--retire`, the `.fzgxpool` primers (kept when they hold an aggregate initialiser; `--retire-measured` keeps them when that places more entries in retail order). `--strings` also turns pointers to retail `.rodata` strings into literals (`--strings-offsets`: also `base + offset` ones, which retail sometimes addresses off the base: sfx_lib.c). `--check`: whole-TU compile, `.rodata` against retail (entries out of order, retail words with no literal and why); `--score`: per-function match before/after. Measured: get_line.c pre-hoist text with `--retire` and `static inline` -> `static`: `.text/.rodata/.data` identical to the hoisted file (no float read there: the primer alone); mwsfdsl.c pre-hoist text with `--strings-offsets`: `.rodata` size identical, one function keeps `base` for the port; on the 7 open TUs the conversion is mechanical but not yet a match (`--score` drops a few functions: literals now held in registers or addressed off a base, order of first use) |
| `rel_bss_order.py rel/MODULE/TU.c [--file TEXT] [--pre REV\|FILE] [--out FILE]` | compiles a hoisted TU WITHOUT a bss-order placeholder, lists the `.bss` objects MWCC put out of retail's order (with the function that touches each first) and the device total (`compiler-diff device` markers of src/ and include/) with the pre-hoist text and with the hoisted text plus the placeholder; only when the total goes DOWN it writes `static void bss_order(void)` (one sequential store per uninitialised object, retail order, device marker, no `fzgx_` prefix) before the first block, compiles again and prints the `strip_allow.txt` line; zero-initialised scalars (definition order) are reported, not touched |
| `tu_split_file.py rel/M/TU.c FIRST NEW.c` / `--prepend-to DEST` / `--append-to DEST [--last LAST]` / `--reprologue [--apply]` | cuts the tail of a TU into a new file, moves a tail to the front of the next TU or the head to the end of the previous one (all the blocks: the two TUs merge); units.json order, splits.txt, tus.json and the ledger follow; the pasted prologue of a moved unit is pruned to what its blocks use and compiled against the original; a head file left with only `noprologue` blocks gets `#include "types.h"` as prologue |
| `data_split.py dol/data/U.c SYM... [--apply]` | splits a data-import unit at object boundaries (a unit is aligned to its most aligned object, so a trimmed unit can need splitting first) |
| `rename_regions.py MAP.json` | after `fzgx rename --map`: restores units.json order and versions and renames in the region symbol files and TU maps |
| `tu_cut.py SRC OUT FN...` | cuts a source down to some function definitions (declarations and static inlines kept), to split a unit that crosses TUs |
| `tu_reverse.py SRC OUT` | writes a file's definitions in reverse order (MSL's source order under `-inline deferred`), hoisting declarations and keeping each function's pragmas |
| `tu_order.py CAND UNIT` | the function order a candidate emits, against retail's (tu_regions.py compares by name only) |
| `s2cw.py dol/NAME.s ...` | drafts CodeWarrior `asm` functions (`nofralloc`, real names and scope from symbols.txt, in-function `.sym` labels as `entry`, mfspr/mtspr numbers decoded from the instruction word, small-data operands as `la rD, sym(r13)` / `sym`) from standalone `.s` units, for mixed C/asm TUs; give real prototypes, declare small-data objects with their size (an unsized extern gets an ADDR16 relocation, not SDA21), compare with `tu_regions.py`, register the spans in `config/original_assembly.json` |
| `pool_merge.py CAND UNIT --from A,B` | the `pool` map for a candidate that merges pool-mapped units: literals matched by section and bytes; a value two old units map to different retail symbols means two TUs |
| `gate.sh` | GFZP01/GFZJ01/GFZE01 builds + lint |

Helpers: `apply_pooled_all.py` (ELF/relocation parsing), `apply_smart_dol_mm.py` (C file merge
with struct-tag renaming), `apply_dol_and_mm.py`, `apply_nopro_smart.py` (prologue-aware block
cleaning), `objsig.py` (order-independent object signature).

`devprobe.ninja_units()` parses build.ninja for the configured version; every check that matters
compiles each unit for all regions in its `matching_for` (flags differ only in `-DVERSION_*`).
Run from a GFZE01-configured tree, and still run `gate.sh`.

Measured limits (2026-11-20): with merges at a fixed point, the remaining `noprologue` blocks
disagree with their prologue on real types. Cast views (`(*(T *)&sym)`) would retire ~50 more
but were rejected as less natural than the self-contained block. All 36 pragma-device sites
change the object when the pragma is removed.
- Whole-TU `-fp_contract off` explains every fp_contract pragma of 13 TUs (applied); other
  `-opt no*` flags reproduce a few files but are not plausible build settings (not applied).
- No compiler version (1.2.5n..2.7, fp_contract on/off) reproduces stcoli/accessory/pilotpoint
  with their optimizer pragmas stripped (3 of 68 pragma-affected units): the ~850 remaining
  setters steer individual functions and need source-shape work.
- name_entry's volatile target-pointer devices: `volatile` is redundant but a no-op pointer cast
  (`*(T **)ref`) is still required, so the device stays; `x--` replaces a volatile reload of x.
- steer_prune results (2026-11-20): carriers 24, volatile 128 (hardware/buffer/primer
  volatiles excluded by pattern), register 67, castview 993, pcast 4600, icast 3126, ptrcast 4209,
  plus0 280, derefaddr 394, parens 653, soloparen 1267 in the RELs; in lifted dol/fn_* files without
  SDK-imported symbols: pcast 602, icast 363, ptrcast 647, plus0 245, derefaddr 57, parens 102,
  soloparen 395, carrier 4 (volatile/register are not pruned in the DOL).
  Remaining instances change code. A member access is not always equivalent to the lifter's
  byte view: in car_test fn_1_7D6B8 only 7 of 16 offsets convert with an identical object.

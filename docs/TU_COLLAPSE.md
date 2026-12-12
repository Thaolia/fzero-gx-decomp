# Whole-TU collapse workstream

Synthetic `.fzgxpool` layout primers are the largest known-scaffolding category (939 of the 960 owner functions in `docs/DEVICE_CENSUS.md`, 2026-11-17). They exist because each function block compiles as its own unit and cannot reproduce its translation unit's literal pool or section-base addressing. Removing them one function at a time is a measured negative frontier. A TU that compiles and links as one object (`fzgx tu-check`, `tutrial`, `collapse`) produces those layouts natively, so collapsing whole TUs is the main route to removing primers, per-function pragmas and `noprologue` scaffolding together. Collapsing alone does not retire the per-function devices, though: one pass removing each of the 75 marked devices, directives and carriers in 14 already-collapsed units retired one marked device and one carrier; the others still differ (see "Collapsed-unit inverse pass" in `docs/DEVICE_CENSUS.md`). Primers disappear with the collapse; the other devices need source recovery.

## Survey (2026-11-16)

`state/repairs/tu-whole-compile-survey-20261116.jsonl.gz` records, for every un-collapsed TU, its block count, census debt counts and whole-file compile result:

- 21 TUs are already collapsed. The other 70 TUs have all functions matched, but **none compiles as one file**. Every one stops at its first conflicting declaration (`-maxerrors 1`), so the first error does not show how far a TU is from compiling.
- 4,273 blocks remain, 1,406 of them `noprologue`. Primers are concentrated: the ten heaviest files hold 7,620 of 10,630 definitions (`sel.c` 2,301, `effect.c` 1,054, `effect_car.c` 702, `accessory.c` 608, `pilotpoint.c` 606, `toolkit.c` 599).
- After normalizing the module default (`-` = GC/1.3.2 for RELs), 23 of 70 TUs use one compiler profile. Only 136 functions need another (88 GC/1.3, 28 GC/2.5, 8 GC/2.0, plus a few flag variants). Each one blocks a single-profile whole-TU compile and needs its own investigation.

## Pilot: bg_tow.c / rep_memcard.c boundary

The TU map gave bg_tow.c seven functions, but only `fn_1_154410` belongs there (it panics with `"bg_tow.c"`). `fn_1_154708`-`fn_1_1549B8` belong to rep_memcard.c. Their data includes the `"rep_memcard.c"` file string passed with line 0x73, the `REP_MEMCARD_*` state names and `"RepMemcardEvent"`. rep_memcard's state table at 0x49A18 lists `fn_1_1548A8`, `fn_1_154930` and `fn_1_1549B8` together with `fn_1_154A08` and `fn_1_154BE4`, across the old boundary. The map now starts rep_memcard.c at 0x154708, with data from 0x49A18. `fzgx tu-regroup` moved exactly those six blocks, byte-identical and relink-verified. Unused rep_memcard declarations were pruned from bg_tow.c, and the ledger snapshot changes only those six unit paths.

The literal pool and handler table then showed that bg_tow.c also started too late. Retail's background handler table `lbl_1_data_2A9B8` has nine handlers per background, and bg_tow's entry is `fn_1_153988`, `15398C`, `1539D0`, `153A28`, `153AAC`, `153AB0`, `153AF4`, `1543E8` and `154410`. The helpers `153AF8`-`154164` are called only from those handlers, and `153B24`/`153D74` use bg_tow's literal pool `lbl_1_rodata_D508`, which already backed `fn_1_154410`. `fn_1_154410` panics at bg_tow.c lines 482-527, so most of that file precedes it, and `fn_1_152FAC` ends exactly at 0x153988. bg_tow.c therefore starts at 0x153988, and regroup moved those 15 functions from bg_aur.c byte-identically.

The remaining "bg_aur.c" range still mixes TUs. bg_aur's own handler entry is `fn_1_150500`-`fn_1_15176C`, which starts before the mapped range. `fn_1_151AF0`-`fn_1_152FAC` are a separate library used by customize and sel, and no evidence names it yet, so that range keeps its current mapping.

Without its primer, the one-function bg_tow.c compiled whole but fell to 99.49% and could not place its literals. Its pool belonged to the larger TU above, so a wrong TU boundary can also be what makes a primer necessary.

**bg_tow.c now compiles as one file and matches 16/16 inside that compile**, the first un-collapsed TU to do so. Its moved blocks carried bg_aur's whole old prologue. Removing 294 extern declarations no block referenced changed no code and let tutruth unify 15 of 16 blocks. `fn_1_1540B0` was the last self-contained block (93%, an r27/r28 swap from passing the object as `u32`). It now takes the shared object type and copies the constant vector as a struct, and it matches under the TU prologue. The file has no `noprologue` blocks left. Bodies replay from `state/repairs/bgtow-whole-tu-20261116.sources.json.gz`.

That intermediate version still needed a primer: without it `fn_1_154410` dropped to 99.51% and the strings no longer filled the `.data` range. **Resolved in `93147f1cb`:** all 16 functions now build in one unit without a pool map or primer. The unit owns retail `.rodata` at `0xD508–0xD598` and `.data` at `0x46408–0x46468`. Use it as a control for recovering real literal and aggregate ownership rather than stripping primer bodies in isolation.

The pilot also showed what each TU needs before it can collapse:

1. **Correct ownership**: TU boundaries, then regenerated TU headers. Regenerating moves declarations; a block that redeclares a symbol with another type (for example a scalar `lbl_1_data_49A18` against the header's `u32[5]`) and data units or import records that name the old header must follow in the same change.
2. **One declaration per symbol**: `fzgx tutruth`. Lifter-style blocks (register-mirroring locals, private struct views over the TU's section base) cannot follow shared declarations and stay self-contained. They need natural reconstruction, usually as real file-scope statics in retail order, which is also the original source shape.
3. **One compiler profile**, then `tutrial` per-function scoring and `collapse` with the full link hash as the oracle.

## Next batch: unify declarations before moving storage

An initial whole-file compile on current GFZE01 found declaration conflicts in all nine single-profile candidates probed (`effect_car`, `bg_lig`, `bg_cas`, `ranking`, `face`, `bitmap`, `car_test`, `custom_memcard`, `rob`). Use `bg_lig` as the bounded pilot (40 functions, with its first two already grouped). Resolve declarations using the definition, caller use and retail object width; compare edited functions before moving on. Once the whole file compiles, score every function and check the native data extents and relocation owners before re-registering any range. Expand to other files only after a linked, primer-free range lands.

In `bg_lig`, removing an unused copy-helper prototype, replacing one-word struct views of `lbl_801A66A0` with its measured `u32` object, and using the signed result type of `fn_1_66B8` preserve the linked binaries. The five `fn_1_681C` callers now share a byte-sized index and an untyped output pointer: the callee masks the index to eight bits and writes a 12-byte result. Widening the caller declaration to `u32` instead changed instructions in four callers; the byte-sized declaration preserves all five. The declared return type of `fn_1_DA6A8` was also reconciled with its `void` definition.

The state setup block now uses the same local declarations as the rest of `bg_lig`, and `bg_san`'s `fn_1_DA3A0` definition no longer claims two float inputs that its body and callers never use. The `fn_1_D9D8C` state/model types are still local views, not a shared layout recovery. The current first whole-file blocker is now incompatible private arrays named `fzgx_pool_table1`, emitted by separate function primers. Recover their common retail literal ownership before attempting to link the whole file; merely renaming the arrays would retain the synthetic copies.

Negative controls: compiling without the existing primers changed five instruction words in `title:fn_8_0` (literal-base displacements) and twenty in `sel:fn_10_261E4`. Neither edit was retained. This favors native pool ownership over more isolated primer deletions.

The two lighting render paths and `background.c` now share the 0x40-byte `BackgroundQuad` layout. The GX declarations agree with the DOL definitions, and the callback forward declaration agrees with its current body. Changing the callback body's argument and introducing a new source-pointer local changed the linked REL, so those variants were not retained.

The scratch whole-file probe now compiles all 40 registered `bg_lig` functions with its eight primer regions removed, preserving the live velocity helper and `lig_down` initializer. Against the extracted retail objects, 31 have identical instruction words; nine differ. Six have equal-size bodies with differences confined to the lower instruction halfwords, which is a lead for literal/relocation analysis, not proof of a relocation-only mismatch. `fn_1_D8D58` has equal size but also differs in upper halfwords. `fn_1_D83E4` and `fn_1_D8878` grow by six and eight words, respectively. Next compare the six equal-shape functions' load displacements and relocation targets against the measured retail pool before changing splits. This probe is not a linked match; production still uses its existing primers and splits.

Follow-up: the six equal-shape functions' 113 differing words are all `lwz`, `lfs`, or `lfd` displacements, and all 113 loads read the same bytes as retail. Naming the `fn_1_D8D58` entry's flag word and declaring its zero temporary before its one temporary preserves the retail build and eliminates that function's register swaps in the whole-file probe. Its 13 remaining differences are also verified same-payload load displacements. This comparison resolves each function's retail base (`0x6360` or `0x6490`) and checks the scratch object's `.rodata` HA/LO pair before comparing the loaded bytes. The scratch compiler uses one 0x1b0-byte section and coalesces nine pairs of retail load slots observed across the original six functions; the measured retail extent is 0x2c8 bytes. A uniform relocation rebase cannot recover those separate slots.

The two instruction-count differences came from compiler settings leaking across the former function boundaries. Resetting `fp_contract` after `fn_1_D7758` removes six extra instructions from each of `fn_1_D83E4` and `fn_1_D8878`; resetting `opt_propagation` after `fn_1_D83E4` removes the two extra register moves still present in `fn_1_D8878`. Both resets are now in the source. All 40 probe functions have retail instruction counts: 31 match after masking relocation fields, and the remaining nine differ at 151 load displacements. Resolving the retail and probe pool bases shows that all 151 loads read the same bytes as retail. This narrows the observed instruction differences to pool layout; it does not establish full relocation equality or a linked match.

The whole-file probe has 395 code relocation sites with matching function-relative positions and types. Of these, 355 retain the same symbol and addend; 18 refer to the two strings and jump table that MWCC emits at their retail `.data` offsets under local names (all 11 table relocations match); the remaining 22 are retail `.rodata` references replaced by local pool references. The leading 14 functions are now one production object without a primer or pool map: `.text 0xD5C70–0xD6748`, existing `.rodata 0x6328–0x6358` and `.data 0x3DBE8–0x3DC38`. The compiler emits the existing 0x30 read-only bytes and 0x4c initialized data bytes; the linked extent includes four trailing zero bytes. The `0x6358` constant remains external. All 16 linked USA artifacts still match. This is a verified partial build grouping, not an asserted original TU boundary.

Two more exact partial groups are now in production: nine functions at `.text 0xD720C–0xD7758` and two at `.text 0xD8EEC–0xD8FC4`. Both emit retail-identical masked instruction words. The first retains the existing `fn_1_D7274` binding to `lbl_1_rodata_64A0`, with the private symbol renamed from `@33` to `@37` by the grouped compile. The second needs no pool binding. No retail data splits moved, and all 16 linked USA artifacts still match.

Boundary control: compiling only the prefix before `fn_1_D720C` leaves all 57 displacement differences in `fn_1_D6748` and `fn_1_D6C10`. Compiling those two functions alone without primers gives `fn_1_D6748` retail-identical masked words and leaves 15 differing load displacements in `fn_1_D6C10`. Keeping the primers in that pair instead gives 16 differing words in `fn_1_D6C10` and expands the emitted pool to `0x148` bytes, so neither direct merge is ready. Trace the first-use order of `fn_1_D6C10`'s scalar constants and velocity aggregate against the 0x130-byte retail object at `0x6360`. Neither experiment establishes an original TU boundary.

In the standalone `fn_1_D6C10` unit, only one of 38 individual scalar primer-assignment removals preserved both code and all `0x130` pool bytes: the `0.0f` assignment in `fzgx_pool_prime2`. The compiler still emits the slot at `+0x10`. Its removal renumbers many private literals, but none of their 22 individual bindings is referenced by live code: the two pool relocations target `...rodata.0` and the loads use fixed offsets. After dropping the discarded primer section, retargeting only the base preserves all 1,532 unmasked `.text` bytes and all 25 code relocation tuples. The production map now contains only that base binding; no splits moved.

The two-function probe's `.rodata` agrees with retail through `+0x6b`. It puts the zero-velocity aggregate at `+0x68`, where retail instead has a nonzero word at `+0x6c`; retail's zero-velocity loads are at `+0xdc/+0xe0/+0xe4`. All 15 displacement differences occur at or beyond this divergence. The retail `800.0f` and `60.0f` loads also interrupt the later sequence at `+0x80` and `+0xa0`; moving the zero vector alone would not repair that order. In the standalone production unit, replacing the zero-vector primer/helper pair with one named `static const` vector kept all 0x130 `.rodata` bytes but shortened the function from 383 to 379 words. Keep the helper and primer for now. The obsolete C view of `lbl_1_rodata_6360` was dead and is removed; the compiled pool binding is unchanged.

The spawn routine and its `bg_san.c` caller now share the `Vec3 *` declaration. The caller's entry begins with a position vector and still has its flag word at `+0x20` and stride `0x24`. The primer-free whole-file probe still compiles after the type change, with the same 24 displacement differences in `fn_1_D6C10`. Without the remaining `0.05` primer, swapping arithmetic operands, hoisting a local, and extracting the addition into an inline helper all left the same two swapped pool slots. Further lexical-only rewrites are unlikely to help; investigate what makes MWCC emit a literal before the first live use instead.

A relocation scan of the indexed retail `main_rel` objects found only the pool-base pairs in `fn_1_D6748` and `fn_1_D6C10`. The former's pool loads end at `+0x60` (8 bytes); the latter loads `800.0f` at `+0x80` for the spawn cutoff and `60.0f` at `+0xa0` for lifetime scaling. No load through either base accounts for the nonzero word at `+0x6c` or the other intervening nonzero slots. This identifies current retail users, not the original producers of the unread bytes; adding more neighboring functions to the probe is not justified by a direct reference. At the pool tail, deleting only the primed `0.02` leaves the compiler to emit it from the particle size calculation at `+0x128`, with all 383 masked words and 0x130 pool bytes unchanged. The literal's private symbol changes from `@154` to `@252`, so the binding must follow it without changing the retail target. Deleting both tail assignments swaps the two doubles at `+0x120/+0x128` and changes two loads. Keep the `0.05` primer until native C reproduces that order as well.

Using the shared `Vec3` layout for `lbl_8006E1C0` and preserving the `f32` return of the in-place normalize helper `lbl_8006D668` clears the vector declaration conflicts without changing the USA binaries. `fn_1_D7EF4` and its callers now share the 0x30-byte `LigParticle` layout. The scratch probe must retain `lig_down`, a live vector initializer inside a primer region, when dropping the layout-only code. Retail's `fn_1_58C4` reads an unsigned byte and takes no arguments. Declaring a byte return at all `bg_lig` call sites changed code in nine functions under MWCC, so the linked build keeps a consistent local `s32` declaration, with explicit unsigned comparisons where retail uses `cmplwi`. This is not a global ABI cleanup. The scratch probe gets past that conflict and an unused duplicate `LigEvent` typedef; shared header declarations now also resolve the `fn_1_D8CA8` and `fn_1_D8D08` state-pointer conflicts, preserving the existing 0xac-byte entry stride and all linked bytes. The callback queue and traversal (`fn_1_D8784`, `fn_1_D8EEC`) now also use shared declarations. The primer-free probe gets past those declarations and an unused duplicate declaration of `fn_1_5448C`. It next stops at `fn_1_D8D58`, where the caller and definition use different state views and the name `LigObject` is reused for other layouts.

The primer-free scratch build gets past `lbl_1_data_2A7E0`, `fn_1_D79E4`, and `fn_1_D7A10`: the spawn block uses the shared global declaration, the clear helper's forward declaration agrees with its definition, and the segment update has one tagged parameter type. It now also gets past the draw-entry and callback declarations (`fn_1_D7B7C`, `fn_1_D7C44`) and the conflicting culling and allocation declarations (`fn_1_54E34`, `fn_1_548AC`). The production build still uses the original split and primers. The candidate retail pool at `0x6360–0x6628` is covered by five contiguous objects with no relocations inside their payloads; this is extent evidence, not proof of a native compiler-emitted pool.

The `fn_1_D8D58` caller and definition now share the same state and entry types in `bg_lig.h`. Both local `LigVec` definitions now use the shared `Vec3` layout, resolving the camera-helper declaration conflicts. Keep the local math helpers at their existing declaration sites: moving the shared offset helper to the common header changed MWCC's anonymous literal labels in unrelated blocks and invalidated their pool maps. Distinct local names preserve the current builds. The caller now uses `fn_1_D83E4`'s tagged state type and unsigned index. The two render blocks also agree on the matrix helpers' pointer declarations and the Z-rotation argument (both retail callers load it with `lha`). The primer-free probe gets past those conflicts and stops at `fn_1_9EDE8`, whose callers use different render-packet types.

### `bg_lig.c` pilot closure: `0x6360` emission proof, `lbl_1_data_2ABAC` boundary, and 24-function primer-free group

1. **Why `fn_1_D6748` + `fn_1_D6C10` (`lbl_1_rodata_6360`, `0x6360..0x6490`, `0x130` bytes) cannot merge without a primer**:
   - MWCC emits a function's local aggregate initializers (`Vec3 zero = {0.0f, 0.0f, 0.0f}`) into `...rodata.0` during front-end parsing *before* the back-end emits that function's new scalar float/double literals.
   - `fn_1_D6748` (called by `fn_1_D41D8`) accounts for `+0x000..+0x067` of `lbl_1_rodata_6360` (`Vec3 {0, 0, 0}` at `+0x000..+0x00b` followed by its 15 scalar literals in exact first-use order).
   - `fn_1_D6C10` (called by `fn_1_DCB10`) has its local aggregate initializer `Vec3 {0, 0, 0}` at `+0x0dc..+0x0e7`, and all 10 of `fn_1_D6C10`'s unique scalar literals (`20.0f`, `0.09`, `30.0`, `10.0f`, `1.5f`, `0.02f`, `0.1`, `221.0f`, `0.05`, `0.02`) follow in exact first-use order at `+0x0e8..+0x12f`.
   - Consequently, the `0x74`-byte middle region `+0x068..+0x0db` (`Vec3 {0, 1, 0}`, `Vec3 {0, 0, 0}`, `800.0f`, `0.008`, `10.0`, `50.0`, `60.0f`, `2.5f`, `85.0f`, `21.0f`, `0.04`, `0.08f`, `182.04444885253906`, `1.5`, `Vec3 {0, 1, 0}`) was emitted into `...rodata.0` *before* `fn_1_D6C10` was compiled—by dead-stripped unreferenced particle-spawner function(s) between `fn_1_D6748` (`bg_lig` particle helper) and `fn_1_D6C10` (`bg_por` particle helper called by `fn_1_DCB10`) whose `.text` was stripped by `mwld` while their pooled `...rodata.0` entries remained and were reused by `fn_1_D6C10` (`800.0f` at `+0x080`, `60.0f` at `+0x0a0`, `182.04444885253906` at `+0x0c0`).
   - `fn_1_D6748`'s `units.json` pool map was simplified from 17 entries down to the single base binding `"pool": {"...rodata.0": "lbl_1_rodata_6360"}`.
2. **True stage TU boundary between `0x6360` and `0x6490` from `lbl_1_data_2ABAC`**:
   - Like `bg_tow.c` (whose `OSPanic("bg_tow.c", ...)` sits in its 9th handler `fn_1_154410`), each background stage TU registers 9 handlers in the stage handler table `lbl_1_data_2ABAC`. `bg_lig.c`'s 9th/last handler is `fn_1_D5C70` (which panics with `"bg_lig.c"` at lines `0x577`/`0x57e`).
   - `fn_1_D720C .. fn_1_DA6A8` (29 functions: 9 stage handlers `fn_1_D720C`, `fn_1_D7274`, `fn_1_D744C`, `fn_1_D74C4`, `fn_1_D75CC`, `fn_1_D7688`, `fn_1_D76EC`, `fn_1_D8F4C`, `fn_1_D8FC4` plus their 20 helpers, currently split across the second half of `src/rel/main_rel/bg_lig.c` and the head of `src/rel/main_rel/bg_san.c`) form a single retail stage TU (`bg_san`) sharing `.rodata` `0x6490..0x6628` (`0x198` bytes), `.data` `0x3DC50..0x3DC70`, and `.bss` `0x7AD78..0x7ADB8`.
   - This explains why the old 40-function whole-file `bg_lig.c` probe coalesced 9 literal pairs: `0x6360` (`fn_1_D6748..fn_1_D6C10`) and `0x6490` (`fn_1_D720C..fn_1_DA6A8`) belong to separate retail TUs with separate `.rodata` pools.
3. **Production consolidation of the 24-function `fn_1_D720C .. fn_1_D8F4C` group**:
   - All 24 trailing functions of `src/rel/main_rel/bg_lig.c` (`fn_1_D720C .. fn_1_D8F4C`, `.text 0x000D720C..0x000D8FC4`) are now consolidated into a single production compile unit (`rel/main_rel/bg_lig/fn_1_D720C.c`) with zero `.fzgxpool` layout primers, retiring all 7 remaining primers in that range (`fn_1_D7758`, `fn_1_D7A10`, `fn_1_D7C44`, `fn_1_D7EF4`, `fn_1_D83E4`, `fn_1_D8878`, `fn_1_D8D58`) and replacing the external `.rodata` array workarounds in `fn_1_D720C`, `fn_1_D7B7C`, `fn_1_D7EF4`, and `fn_1_D8784` with natural local initializers and literals.
   - `src/rel/main_rel/bg_lig.c` is now consolidated from 19 production units down to 5 (`fn_1_D3C00.c` [6 fns], `fn_1_D52DC.c` [8 fns], `fn_1_D6748.c` [1 fn], `fn_1_D6C10.c` [1 fn], `fn_1_D720C.c` [24 fns]), reducing `.fzgxpool` primer blocks in `bg_lig.c` from 8 down to 1 (`fn_1_D6C10`, caused by dead-stripped TU pool entries). All 16 USA binaries and `fzgx lint` pass.

### `bg_lig.c` / `bg_san.c` boundary realignment and 73-function `bg_san.c` native-ownership consolidation

- Realigned `bg_lig.c` (`0x000D5C70..0x000D720C`, 16 functions `fn_1_D5C70..fn_1_D6C10`) and `bg_san.c` (`0x000D720C..0x000DCBF4`, 73 functions `fn_1_D720C..fn_1_DCB9C`) in `config/GFZE01/main_rel/tus.json` and moved the 24 `fn_1_D720C..fn_1_D8F4C` blocks from `src/rel/main_rel/bg_lig.c` to `src/rel/main_rel/bg_san.c`, matching retail handler table `lbl_1_data_2ABAC`. `bg_lig.c` now compiles cleanly whole via `fzgx tu-check rel/main_rel/bg_lig.c` and builds in 3 production units (`fn_1_D5C70.c` [14 fns], `fn_1_D6748.c` [1 fn], `fn_1_D6C10.c` [1 fn], 1 primer remaining).
- Consolidated all 73 `bg_san.c` functions from 50 build units (`rel/main_rel/bg_lig/fn_1_D720C.c` plus 49 old `rel/main_rel/bg_san/*.c` units) into **4 primer-free native-ownership units**: `fn_1_D720C.c` (29 fns, `.rodata 0x6490..0x6628`, `.data 0x3DC50..0x3DC70`, `.bss 0x7AD78..0x7ADB8`), `fn_1_DA7B8.c` (12 fns, `.rodata 0x6628..0x6638`), `fn_1_DAD68.c` (16 fns, `.rodata 0x6638..0x66D0`, `.data 0x3DC70..0x3DC78`, `.bss 0x7ADB8..0x7ADE8`), and `fn_1_DC204.c` (16 fns, `.rodata 0x66D0..0x6750`).
- Retired all 6 `.fzgxpool` primer blocks (`fn_1_D9224`, `fn_1_D9D8C`, `fn_1_DB268`, `fn_1_DB53C`, `fn_1_DB9B0`, `fn_1_DC764`) and all 8 `"pool"` maps across `bg_san.c` (`1,373 -> 1,365` `mwcc_pool` units), deleted `src/rel/main_rel/data/{lbl_1_bss_7AD78,lbl_1_bss_7ADB8}.c`, trimmed `lbl_1_rodata_6358.c` (`0x6358..0x6490`) and `lbl_1_data_3DC38.c` (`0x3DC38..0x3DC50`), and removed 17 migrated data-import records from `state/dataimports/GFZE01.json` (plus `lbl_1_data_3DC70` `size:0x8 -> size:0x4` in `symbols.txt` / `s32` in `bg_san.h`).
- The `fn_1_72648` declarations now agree with its parameterless definition in `screen_effect.c`. Dropping the superfluous argument in `fn_1_DC2F8` preserves the `fn_1_DC204` group's instruction bytes and relocations. Whole-file `tu-check` now reaches the `fn_1_103090` conflict: the TU prologue uses `void *`, the earlier block declarations use a lighting-entry view, and the definition in `cloth.c` uses `ClothState *`. The four production groups are unchanged.

### `effect_car.c`: native resource setup and registration group

- Retail setup `fn_1_680F8` and registration `fn_1_68248` are adjacent (`.text 0x680F8..0x68284`) and reference the same `"effect_car.c"` filename with line numbers `0xC7` and `0xE2`. Setup is also the sole retail user of the `0x60`-byte BSS object at `0x6C878`. The following function, `fn_1_68284`, uses the literal pool at `0x2D70`; it is not part of this build group.
- The two functions now compile together with GC/1.3.2, owning `.data 0x1D8A8..0x1D8B8` and `.bss 0x6C878..0x6C8D8` directly. The compiled `.text` is identical to the extracted `0x18C` bytes, with the same 18 relocation offsets, types, symbols and addends. The compiler emits the exact 13-byte filename and 96-byte BSS extent; the three trailing initialized-section alignment bytes are zero in retail and match at link time. Both standalone data sources and their import records were removed. This group uses no pool map or primer and retires none elsewhere. All 16 hashes and lint pass.
- Production units fell from 37 to 36 without claiming that the prefix is a separate original TU. The common prologue and the self-contained `fn_1_68284` block now use a single `CarObject` declaration and the shared `Vec3`/`Vec3f` definitions. The whole-file probe now stops at the duplicate `EventNode` definition.

### `bg_cas.c`: declaration and boundary checks

- `lbl_1_data_2ABAC` registers `fn_1_FA6C0` through `fn_1_FB798` as the nine `bg_cas` handlers; the last handler passes `"bg_cas.c"` to `OSPanic`. The next nine-entry row starts at `fn_1_FE5E0`, inside the current `bg_cas.c` mapping. Trace its helpers and pool users before treating all 81 functions as one original TU.
- The first two production groups, headed by `fn_1_FA6C0` and `fn_1_FB870`, now use the same three-float `Vec3` definition. The latter group also declares the `u32` length that `fn_80008BEC` actually takes. Their existing `.rodata`, `.data` and `.bss` splits are unchanged and all 16 retail hashes pass. Whole-file `tu-check` now reaches the conflict over the pointer argument and return type of `GXLoadTexMtxImm`; the two groups have not been merged.

### `ranking.c`: native conversion constants in `fn_1_1598C4`

- The `0.0999000967f` scale and MWCC's unsigned integer-to-float conversion constant belong to the same 16-byte retail slice, `.rodata 0xDAE8..0xDAF8`. With an ordinary float literal, GC/1.3.2 emits both constants and the natural four-byte alignment gap in retail order. An explicit `const` definition instead duplicates the float when MWCC folds the reference.
- The unit now owns that slice natively, with identical 540 instruction bytes and all 30 relocations after resolving local constants by address. The `.rodata` bytes also match exactly. The neighboring imported ranges remain unchanged in content and have separate owners on each side. Two import records and one pool map were retired; no `.fzgxpool` helper was involved. All 16 retail hashes and lint pass.

### `bg_for.c`: compiler profile alignment

- The draw routines pass the shared `Vec3` layout to `fn_8006EE70`, matching its DOL definition. Consumers of `lbl_1_rodata_6780` agree on its read-only declaration and keep their existing pool views. The byte-copy, vector-normalization, translation, and matrix-angle callers now agree on their declarations. The whole-file probe reaches a duplicate `fzgx_pool_prime1` definition in `fn_1_DEDC4`. No storage changed hands.
- GC/1.3.2 scratch builds without primers preserved `.text` size in all eight primer-bearing units but matched none. Six units changed only floating-point load displacements, including eight in `fn_1_E1A00` and ten in `fn_1_DF6AC`. `fn_1_DE4B0` and `fn_1_DEDC4` also changed other instructions. These experiments did not alter production source or pool maps.
- `fn_1_DF6AC` now loads −1, 0, and 1 directly from offsets `0x0`, `0x20`, and `0x28` of the existing retail pool at `lbl_1_rodata_6780`. Keeping a single pool pointer and naming the computed weight preserves the retail loads and multiply operand order. All 1,296 instruction bytes and 23 relocations match; the unit emits no local pool and no longer uses a primer or pool map. The shared storage is unchanged.
- `fn_1_E07B8` also reads the existing pool directly, including the three slide constants at offsets `0xF8`, `0xFC`, and `0x100`. A named intermediate for the initial scale preserves the original two-multiply sequence and register order. All 3,152 instruction bytes and 44 relocations match without a local pool, primer, or pool map. The shared storage is unchanged.

#### Finding the next shared-pool batch

After building GFZE01, run `python3 tools/fzgx.py poolcensus --json`. It groups units by module and retail pool base when the extracted `.text` has one zero-addend HA/LO pair to that base and no relocation to another symbol named by the pool map. At the current baseline, 449 of 1,362 pool-mapped units meet that screen. The largest cohorts are `main_rel:lbl_1_rodata_2950` (72), `sel:lbl_10_rodata_158` (40), and `main_rel:lbl_1_rodata_2D70` (28).

Recover the constant layout once per pool. For each consumer, prove the base register and load widths, then check the retail bytes at each effective offset. Use direct read-only references where the source allows it, as in `fn_1_DF6AC` and `fn_1_E07B8`. A census hit is not proof that the compiler will keep the same register allocation or that the entire pool can move. Keep units with compiler-emitted conversion biases or structural codegen differences out of the first batch. In `bg_for.c`, `fn_1_DD890` still differs at its integer-to-float conversion, `fn_1_E1A00` grows by two instructions, and `fn_1_DFBBC` retains register differences despite recovering its retail pool offsets. None of those probes was applied. Require exact instruction and relocation comparisons per unit and the 16-image hash gate on the combined batch before landing.
- `fn_1_DD4DC`, the only explicitly pinned GC/1.3 unit in this mapping, produces a byte-identical object with GC/1.3.2 under the same production flags (948 bytes of `.text`, 64 relocation entries). It now uses the same compiler as its neighbors. No unit or pool ownership changed.
- The whole-file probe uses the shared course-state definition from `globals.h`, keeping the spotlight view at offset `0x3C`, and no longer redeclares the owned camera BSS object with an unused partial type. After removing unused `fn_8006F1F0` declarations and reconciling the draw-helper declarations, it reached `fn_1_DD890`. That block now shares the object layout and prototype used by `fn_1_DD4DC`. It passes matrix addresses directly to `lbl_8006DFE8`, whose retail entry reads a full matrix through the incoming pointer. The rotation helpers now consistently take the callers' signed angle values and declare no return value, matching their matrix-update role. Whole-file compilation next stops at the conflicting vector-pointer declaration of `fn_8006EE70`.
- `fn_1_E1934` walks adjacent objects and calls `fn_1_E1408` on each pair. Correcting that call's declaration to the callee's `s32` return and tagged pointer arguments lets the adjacent functions build together without data sections or pool rewriting. The GC/1.3.2 group owns `.text 0xE1408..0xE1A00` (1,528 bytes); its instruction bytes and all 16 linked hashes match retail. This reduces the mapping from 16 to 15 units without asserting a separate original TU.
- `fn_1_DD4DC` calls the adjacent draw helper `fn_1_DCFA4` with the object address in `r3`; the old float parameter was unused. The two functions first matched as a pair (2,284 instruction bytes and 133 relocations) and now build with the preceding spotlight and camera functions. The six-function GC/1.3.2 group owns `.text 0xDCBF4..0xDD890`: all 3,228 instruction bytes and 166 resolved relocations match. Its existing `.rodata 0x6750..0x6780`, `.data 0x3DC78..0x3DC98`, and `.bss 0x7ADE8..0x7AE88` are unchanged; the last three `.data` bytes are linker alignment. The draw functions still reference the following retail pool externally.
- `fn_1_DDF80` and `fn_1_DE180` use the same vector helpers and three constants at offsets `0x0`, `0x20`, and `0x28` from `lbl_1_rodata_6780`. They now share the vector and pool-view types and build as one GC/1.3.2 unit owning `.text 0xDDF80..0xDE4B0`. All 1,328 instruction bytes and 19 relocations match. This group emits no data and still references the retail pool externally. The mapping now has 12 production units.

### `effect_car.c` prologue unification, `bg_san.c` TU boundary proof, and `stcoli.c` shared-pool retirements

- `effect_car.c`: removed 24 unused copied `car_types.h` declarations and unified all 11 `noprologue` blocks (`fn_1_68284`, `fn_1_68B6C`, `fn_1_694A4`, `fn_1_69BCC`, `fn_1_6A7A4`, `fn_1_6C87C`, `fn_1_6DD68`, `fn_1_6E320`, `fn_1_6F288`, `fn_1_6FFA0`, `fn_1_71024`) with the common prologue, leaving zero `noprologue` blocks and simplifying their 11 `units.json` pool maps to the single live `...rodata.0 -> lbl_1_rodata_2D70` base binding. Whole-file `fzgx tu-check` now advances to the duplicate `fzgx_pool_prime1` definition. A scratch primer-free whole-file GC/1.3.2 compile succeeds for all 37 functions (`0x360` bytes of `.rodata`, 31/37 at retail `.text` size; the remaining six size differences correspond to unreset per-block optimizer pragmas). Production units and splits remain unchanged until native `lbl_1_rodata_2D70` ownership is verified.
- `bg_san.c`: inspecting retail `.rodata` across the four already primer-free units (`fn_1_D720C` `0x6490`, `fn_1_DA7B8` `0x6628`, `fn_1_DAD68` `0x6638`, `fn_1_DC204` `0x66D0`) shows each unit emits its own separate `0.0f` and `1.0f` literals, proving they are four distinct original translation units that must remain separate.
- `stcoli.c`: retired five `.fzgxpool` primers and their `mwcc_pool` maps (`1,362 -> 1,357`) via proved direct read-only references to `lbl_1_rodata_6C8` (`fn_1_16E68`, `fn_1_17920`, `fn_1_216F0`, `fn_1_21950`) and `lbl_1_rodata_840` (`fn_1_2BD30`). Each emits zero local `.rodata`, matches retail 100.0% in `objdiff-cli` under GC/1.3.2, and passes all 16 GFZE01 retail hashes and `fzgx lint` with zero findings. Shared retail storage is unchanged.
- Cross-module shared-pool cohort retirements (`1,357 -> 1,351` `mwcc_pool` units): retired six additional `.fzgxpool` primers and their `mwcc_pool` maps via proved direct read-only references to their retail pools: `customize:fn_3_106FC` (`lbl_3_rodata_288`), `sel:fn_10_1A760` (`lbl_10_rodata_158`), `main_rel:fn_1_9C724` (`lbl_1_rodata_41F0`), `main_rel:fn_1_10A8D0` and `main_rel:fn_1_1188CC` (`lbl_1_rodata_7AB8`), and `main_rel:fn_1_E733C` (`lbl_1_rodata_6780`, GC/1.3). Each emits zero local `.rodata`, matches retail 100.0%, and passes all 16 GFZE01 hashes and `fzgx lint` with zero findings. Shared retail storage is unchanged.
- Additional `main_rel` shared-pool retirements (`1,351 -> 1,348` `mwcc_pool` units): retired three more `.fzgxpool` primers and their `mwcc_pool` maps via proved direct read-only references: `fn_1_1185B4` (`accessory.c`, `lbl_1_rodata_7AB8`), `fn_1_61370` (`effect.c`, `lbl_1_rodata_2950`), and `fn_1_A888` (`camera.c`, `lbl_1_rodata_200`). Each emits zero local `.rodata`, matches retail 100.0% under GC/1.3.2, and passes all 16 GFZE01 hashes and `fzgx lint` with zero findings. Shared retail storage is unchanged.
- `bg_cas.c` native TU consolidation (`1,348 -> 1,338` `mwcc_pool` units; `10,952 -> 10,937` total units): consolidated the 17-function contiguous retail TU `fn_1_FE5E0..fn_1_10069C` (`0x0FE5E0..0x1011CC`, `0x2BEC` bytes `.text`) into a single primer-free native unit `rel/main_rel/bg_cas/fn_1_FE5E0.c` owning its `0x150`-byte `.rodata` pool (`0x76A8..0x77F8`, previously `lbl_1_rodata_76A8[84]` in `lbl_1_rodata_7650.c`). Retired 10 `mwcc_pool` maps, 9 `.fzgxpool` primers, 16 build units, and the `lbl_1_rodata_76A8` external data import; split `lbl_1_rodata_7650.c` into `lbl_1_rodata_7650.c` (`0x7650..0x76A8`) and `lbl_1_rodata_77F8.c` (`0x77F8..0x7A50`); exposed the retail secondary entry point `mathutil_mtxA_rotate_z_s_c` (`0x8006E430`) in `src/dol/mathutil_mtxA_rotate_z.s` and `config/GFZE01/symbols.txt`. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `effect_car.c` 9-function prefix consolidation (`1,338 -> 1,334` `mwcc_pool` units; `10,937 -> 10,930` total units): consolidated `fn_1_680F8..fn_1_6A7A4` (`0x0680F8..0x06AF70`, 9 functions, retaining `.data 0x1D8A8..0x1D8B8` and `.bss 0x6C878..0x6C8D8`) into a single primer-free GC/1.3.2 unit `rel/main_rel/effect_car/fn_1_680F8.c` with ternary `clampf`, retiring 5 `.fzgxpool` primers (`fn_1_68284`, `fn_1_68B6C`, `fn_1_694A4`, `fn_1_69BCC`, `fn_1_6A7A4`), 4 `mwcc_pool` maps (keeping the single `...rodata.0 -> lbl_1_rodata_2D70` base because trailing `fn_1_6C87C..fn_1_723E0` share `lbl_1_rodata_2D70` across dead-stripped retail pool entries starting at `+0x14C`), and 7 build units. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `face.c` 15-function consolidation (`1,334 -> 1,333` `mwcc_pool` units; `10,930 -> 10,915` total units): consolidated `fn_1_D2D24..fn_1_D2FB0` (`0x0D2D24..0x0D2FC0`, 9 functions) into `rel/main_rel/face/fn_1_D2D24.c` and the 6-function debug-window loader TU `fn_1_D2FC0..fn_1_D31E0` (`0x0D2FC0..0x0D3214`) into `rel/main_rel/face/fn_1_D2FC0.c` owning `.data 0x3DB40..0x3DBC0` natively. Retired 1 `.fzgxpool` string primer, 1 `mwcc_pool` map, 3 `noprologue` blocks, 15 build units, `src/rel/main_rel/data/{lbl_1_data_3DB40,lbl_1_data_3DB58}.c`, and 3 migrated data-import records. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `bitmap.c` 21-function TU consolidation (`1,333 -> 1,332` `mwcc_pool` units; `10,915 -> 10,895` total units): consolidated all 21 bitmap functions `fn_1_47AD4..fn_1_48780` (`0x047AD4..0x0487EC`) into a single primer-free, pool-map-free GC/1.3.2 unit `rel/main_rel/bitmap/fn_1_47AD4.c` (using `lbl_1_data_1A364` directly for `".lz"`). Retired 1 `mwcc_pool` map, 7 `noprologue` blocks, and 20 build units. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `ranking.c` 60-function consolidation (`10,895 -> 10,837` total units): consolidated the 33-function unpooled run `fn_1_156198..fn_1_156B18` (`0x156198..0x156C08`) into `rel/main_rel/ranking/fn_1_156198.c` and the 27-function tail run `fn_1_159440..fn_1_15B698` (`0x159440..0x15B70C`, retaining native `.rodata 0x0000DAE8..0x0000DAF8`) into `rel/main_rel/ranking/fn_1_159440.c`, both under GC/1.3.2. Retired 58 build units and 6 `noprologue` blocks (`fn_1_156218`, `fn_1_1567A8`, `fn_1_1568C4`, `fn_1_1596DC`, `fn_1_159804`, `fn_1_1598C4`). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `spline.c` 105-function consolidation (`10,837 -> 10,737` total units): consolidated 5 contiguous unpooled GC/1.3.2 runs — `fn_1_F4F08..fn_1_F5B84` (14 fns, `0x0F4F08..0x0F5B88`), `fn_1_F7B2C..fn_1_F9C6C` (58 fns, `0x0F7B2C..0x0F9CA0`), `fn_1_F9CD0..fn_1_F9E4C` (12 fns, `0x0F9CD0..0x0F9E80`), `fn_1_F9FB4..fn_1_FA180` (11 fns, `0x0F9FB4..0x0FA1A8`), and `fn_1_FA450..fn_1_FA69C` (10 fns, `0x0FA450..0x0FA6C0`) — retiring 100 build units and 6 `noprologue` blocks (`fn_1_F8AFC`, `fn_1_F8C50`, `fn_1_F8E30`, `fn_1_FA01C`, `fn_1_FA0A0`, `fn_1_FA0BC`). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `main_rel` zero-edit unpooled consolidation (`10,737 -> 9,869` total units): consolidated 245 compiler-verified contiguous unpooled GC/1.3.2 runs (1,113 functions -> 245 build units, retiring 868 build units) across 34 `main_rel` TUs (`car`, `font`, `memcard`, `sel_static_disp`, `effect`, `phys`, `archive`, `game`, `_prolog`, `camera`, `ghost`, `stcoli`, `enemy_ctrl`, `replay`, `load`, `driver`, `sound`, etc.). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- Secondary-REL zero-edit unpooled consolidation (`9,869 -> 9,824` total units): consolidated 27 compiler-verified contiguous unpooled GC/1.3.2 runs (72 functions -> 27 build units, retiring 45 build units) across `customize`, `interview`, `option`, `sel`, and `title`. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `ranking.c` primer-free 35-function consolidation + `main_rel` `noprologue`-bridging batch (`1,332 -> 1,331` `mwcc_pool` units; `9,824 -> 9,810` total units): extended `rel/main_rel/ranking/fn_1_156198.c` to `fn_1_156198..fn_1_156D9C` (`0x156198..0x156F54`), generating the 56-byte `lbl_1_rodata_D8C8` prefix (`0xD8C8..0xD900`) natively without `.fzgxpool` primers (retiring 2 primers, 1 `mwcc_pool` map, and `fn_1_156D9C`'s `noprologue`), and bridged 6 `noprologue` runs across `font`, `live_camera`, `sel_static_disp`, and `bg_common` (retiring 14 build units and 10 `noprologue` blocks total). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `main_rel` `noprologue` retirement + `effect.c` `fn_1_59514..fn_1_5962C` primer-free prefix (`1,331 -> 1,330` `mwcc_pool` units; `9,810 -> 9,774` total units): retired 51 `noprologue` blocks across 20 `main_rel` TUs and merged 23 newly contiguous unpooled runs (retiring 35 build units), plus merged `effect/fn_1_59514..fn_1_5962C` primer-free (exact 64-byte `lbl_1_rodata_2950` prefix, retiring 1 `.fzgxpool` primer, 1 `mwcc_pool` map, and 1 build unit). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- Dolphin SDK (`main.dol`, GC/1.2.5n) 22-TU consolidation (`9,774 -> 9,703` total units): consolidated 93 functions across 22 same-TU Dolphin SDK runs — including `EXIBios` (`SetExiInterruptMask..EXIGetID`, 23->1), `dvdlow` (`DVDLowSeek..DVDLowReset`, 10->1), `CARDBios` (`TimeoutHandler..__CARDEraseSector`, 7->1), `OSInterrupt` (`__OSInterruptInit..__OSDispatchInterrupt`, 5->1), `Pad` (`SPEC0_MakeStatus..PADSetAnalogMode`, 4->1), `CARDBlock` (`EraseCallback..__CARDUpdateFatBlock`, 4->1), `OSRtc`, `dvdfs`, `Padclamp`, `ai`, `dsp`, `CARDStat`, `OSFont`, `OSLink`, `OSMemory`, `dsp_task`, `CARDDelete`, and `GXFifo` — retiring 71 build units and single-function `.c` files. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `main.dol` (`GC/1.3.2` & `GC/2.0p1`) + `movie_module` consolidation (`9,703 -> 9,468` total units): consolidated 92 compiler-verified contiguous unpooled runs in `src/dol/` (retiring 180 build units and `.c` files) and 25 runs in `src/rel/movie_module/` (retiring 55 build units and `.c` files) — 235 build units and single-function `.c` files retired total. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.

### `sasnd`: typed TUs that own their data (2026-11-23)

`sasnd_mix.c`, `sasnd_track.c` and `sasnd_voice.c` are single units on the shared layouts in `include/sasnd/sasnd.h`, and each owns its `.sdata2`; `sasnd_voice.c` also owns `.rodata 0x800929D8..0x80092B38`. `tools/consolidate/tu_own_data.py` moves a verified range into a collapsed DOL unit. Measured while building them:

- A plain `static` helper creates its literals at its definition even when every call is inlined, and the link strips its code. `static inline` does not. Moving the zone, pitch and ratio helpers of `sasnd_track.c` to plain statics reproduced the retail pool with no primer or pool map.
- `tu_try.py` compiles a candidate with the first unit's compiler. In a run mixing GC/1.3 and GC/1.3.2, check the candidate under each before trusting a diff: one false table-addressing difference in `sasnd_voice.c` came from this.
- A caller can need a different declaration from the definition's. `fn_8005C7C0` and `fn_8005C9D8` match only with a block-scope integer-returning declaration of the later `s16 fn_8005D258`.
- All five mapped sasnd TUs are now one unit each and need no literal remap. `sasnd_core.c` owns its strings, the fade and wave tables, `.sdata2 0x801A7328..0x801A7350`, `.bss 0x801932A8..0x80199670` and `.sbss 0x801A6C78..0x801A6C88`. `tools/consolidate/tu_install.py` installs a candidate when `tu_try.py` cannot express a unit's pool selectors.
- One layout primer remains, in `sasnd_core.c`. Uninitialized objects are emitted in first-access order, which does not produce retail's `.bss` order. `= {0}` gives the retail order but moves the objects to `.data`, with or without `explicit_zero_data off`. Find the retail access that sets this order before removing the primer.
- PAL's sound data differs: the bank level offset is at 0x60 and `SndRegion` is four bytes longer, both recorded in the header. `fn_80060724`, `fn_80060950` and `fn_80060BDC` match PAL under that layout. `fn_80060C54` has further code differences, so the track and voice objects are USA and Japan only for now.

### Render TUs before `heap.c` (2026-11-23)

`0x80007A44..0x80008E34` is two TUs: `src/dol/render/render_clear.c` (5 functions) and `render_util.c` (12 functions plus the USA stub `fn_80008E30`, which stays its own USA-only unit). The names are descriptive placeholders: the retail DOL has no `render*.c` filename anchor, and the AX cross-reference has no source filename for `fn_80007CDC`. Both build under GC/2.5 and own their `.sdata2`; `render_clear.c` also owns `.sbss 0x801A6728`. Its color at `.sdata 0x801A6408` is still in the shared data unit `lbl_801A63C0.c`.

- A TU's `.sdata2` starts on an 8-byte boundary and the object before it does not include the padding. The empty word at `0x801A6F0C` separates the two TUs: one compile packs the next literal there.
- Split ends must stop at the last object. A region symbol without a size takes the distance to the next symbol, so shortening a USA object also needs `size:` on the Japan and PAL symbol.
- `fn_80008E30` is empty in USA, absent in Japan and a real function in PAL that reads this TU's literal `0x801A6F20`. `render_util.c` therefore builds for USA and Japan, and PAL links it from retail assembly.
- `fn_80008C20` keeps one marked `opt_propagation off` device. `fn_80007B68` spells out the steps of `fn_80007AB4`, because calling it swaps two stack copies.

### AHX: seven typed TUs (2026-11-23)

The AHX range `0x8004FF68..0x8005466C` is seven TUs in `src/dol/ahx/`: `ahx_bits.c`, `ahx_decode.c`, `ahx_adxt.c`, `ahx_transform.c`, `ahx_synth.c`, `ahx_synthobj.c` and `ahx_player.c`. The file names are placeholders. All 63 functions build from one unit per TU under GC/1.3.2 with `-sdata 0 -sdata2 0`, in USA, Japan and PAL, and every TU with `.rodata` owns it. `ahx_bits.c` also owns its `.bss`.

- Three of the boundaries come from data alone: `0.0f` repeats at `.rodata 0x80091338`, the version string starts on the 8-byte boundary `0x80091358`, and `.bss` jumps from `0x8018710C` to `0x80187110`.
- `-sdata 0` replaces the old array and pad declarations that kept these globals out of small data.
- The remaining `.bss` of `ahx_decode.c`, `ahx_synthobj.c` and `ahx_player.c` stays in data units: first-access order would not reproduce retail's object order without a primer.
- Marked optimizer devices remain in `fn_800501F4`, `fn_80050698`, `fn_80051448` and `fn_80053A84`.

### DOL `.text` TU map complete (2026-11-23)

`state/tumap/GFZE01_main.json` now assigns all 2,230 DOL functions to 259 TUs. The map is a draft in one respect: where no data bounds a TU, its extent is positional and its `notes` say so, and names without a retail or donor source are placeholders. That covers `sasnd_ctrl.c`, `render_*.c`, `lg_view.c`, `exi2.c` and the AHX and sasnd files.

- `sasnd_ctrl.c` holds the last 19 sasnd functions as one typed unit for USA and Japan. `fn_80064FDC` is still a lifted body with byte offsets.
- `dol_tu_split.py --pooled` splits units that carry literal bindings. The historical blockers were `dol/trk/serpoll.c`, `dol/adx/adx_tlk.c` and `dol/fn_8007FE70.c`. A 2026-11-27 audit of `units.json` against this map finds no DOL code unit spanning multiple known `.text` TU owners; unknown owners are not evidence of a boundary.

### Sample REL TU map (2026-11-27)

`config/GFZE01/sample/tus.json` records a provisional single-TU grouping for the four
functions covering the module's complete `.text` section (`0x0..0x730`) and its five-byte
`.rodata` section. The retail REL has no `*.c` filename anchor; the only readable string is
the `.rodata` object referenced by `_prolog`. The grouping follows the current matched source
unit, but the original filename and internal TU boundary are not independently proven. This
map is ownership evidence only and does not change build splits.

### DOL startup and interrupt-vector ownership

[`GFZE01_main_init.json`](../state/tumap/GFZE01_main_init.json) records the six
TU ranges covering the DOL's `.init` code and vector table (`0x80003100..0x80005544`),
which the `.text` map did not count. The pinned MarioClub_us split and symbol
tables agree with the addresses and sizes of all 15 tracked entries, treating
the vector table as an assembly table rather than C. GFZE01 retail-object
relocations confirm the `TRK_fill_mem` call, the reset-vector branch at table
offset `0x100`, and the reset routine's call to `OSResetSystem`. The map
identifies three `.init` ranges with siblings in the `.text` map. The trailing
`_rom_copy_info` and `_bss_init_info` linker tables are not TU code. This is
ownership evidence only: source names, split extents, compilation and linkage
are unchanged.

The consolidation TU guard reads this map alongside the `.text` map. Its
`text_map_file` entries identify the same owner across sections; other `.init`
owners remain distinct when checking candidate merges.

`dol/trk/mem_TRK.c` owns the two `.init` wrappers and the `.text` fill routine
in one GC/1.3.2 object. Keeping the fill definition after the wrappers retains
the retail call instead of inlining it. USA, Japan and PAL have the same
wrapper bytes apart from the branch displacement to their respective fill
symbols, and identical fill bodies. All three builds now compile the wrappers
from source rather than using retail fallback in Japan and PAL.

`dol/__mem.c` now owns the 0x138-byte runtime `.init` range in all three regions:
`memset`, `__fill_mem`, and `memcpy`. The first wrapper retains its call when
the fill routine is defined later in the file. The regional `__fill_mem`
symbols are at `0x80003488`: the branch in each retail `memset` targets that
address, and the entire range has identical bytes in the three DOLs.

The reset entry at `0x80005518` now builds in `dol/trk/dolphin_trk.c` with its
six `.text` siblings in USA and Japan. The `.init` entry and all six existing
functions match in both builds; PAL's existing retail fallback for this TU
is unchanged. The interrupt-vector assembly remains a separate owner.

`dol/runtime/__ppc_eabi_init.c` reunites the two `.init` assembly routines
and the three constructor/exit routines in `.text` under GC/1.2.5n. The
hardware-enable and cache-flush assembly bodies are translated from the
existing matched GX assembly; the SDK reference corroborates their form and
ownership. All three regions now link the full compiled unit, including
the two startup routines that were retail fallback in Japan and PAL.

`dol/__start.c` restores the six-entry, 0x300-byte startup code unit in all
three regions. The regional DOL headers use the same entry address, and
the differences in the startup instructions resolve to named call targets,
the stack and SDA bases, and `Debug_BBA`.
It retains the weak assembler entry and frameless register setup next to the
four C routines. GC/1.2.5n emits the two BBA small-data relocations at byte
offset +2 within the same instruction rather than +0; their type, target and
linked bytes are unchanged. The original owner now defines `Debug_BBA` as a
normal `u8` in `.sbss`; the USA `Reschedule` data import retains its separate
word and preceding extent. The linker still supplies the copy/BSS tables.

### AV system data and regional source coverage

The three existing AV system compile units now emit the USA `.data` span
`0x8015A860..0x8015ABC0` (864 bytes including alignment). The display setup
passes three arrays of 16-byte vertex format records to `fn_800726C0`; the
cache and its callers now use the same record type. The allocator diagnostics
share the `avsystem.c` filename base. The model loader's three literals are
emitted together by MWCC, with the first string exported for `avload.c`.
The three generated data-import units no longer supply these bytes.

The 31 functions now link from source in all regions, replacing eight retail
fallback functions in Japan and 31 in PAL. The PAL TV-mode switch has a
32-byte longer body: retail calls `OSGetEuRgb60Mode` and selects one of two
60-byte render-mode records. The function name is corroborated by
`libs/dolphin/os/OSRtc.c` in SwareJonge/mkdd at
`2a9eb75fefd75c649c0488742db931571cbd7812`; the call targets, flags and mode
records come from the PAL DOL. `split_resize_for` checks the corresponding
symbol-size change and all shared addresses when placing the split. The new
PAL source branch also renumbers three private float literals; `pool_for`
selects their verified PAL bindings without altering the USA/Japan map.

All code bytes and relocations match after resolving the compiler's local
`.data` base alias to the retail name at the same offset. The compile units
remain separate: putting them in one compiler invocation shifted the latter
two string bases and changed their base-relative instructions. This is a data
ownership and regional source-coverage milestone, not a complete TU collapse.

### USA main.rel consolidation and Japan/PAL source retention

The USA memory-card, second selection-display, font and sprite consolidations
use new whole-object splits. `config/GFZE01/regional_fragments.json` retains the
previously verified Japan/PAL compiler inputs instead of letting DTK silently
replace them with retail fallback. Those entries carry the old split extents in
USA coordinates; configure translates them using each region's symbol map.
Unlike `units.json`, the fragment manifest never selects units for USA. Remove
its entries and source containers when the replacement whole object is proven
to match the corresponding regions.

The strip allowlist records helpers for which no retail text survives. The
font/sprite and selection-panel placeholders preserve data layout only; their
bodies are not credited reconstructions. A bulk probe that replaced the five
font/sprite placeholders with explicit objects failed the retail hash gate.
These helpers remain compiler-diff debt, not portable replacements for the
unavailable original bodies.

### AV loader diagnostics and location strings

`avload.c` now defines six writable strings in its native `.data` range
`0x8015ABC0..0x8015AC68` (168 bytes including alignment). Their bindings and
extents come from the USA retail DOL, and uses are in the loader's allocation,
error-reporting and texture paths. The two 21-entry display lookup tables that
follow remain a separate matching import starting at `0x8015AC68`; their
contents and references are unchanged. Japan and PAL previously used retail
fallback for the six strings. The loader has the same `.text` and `.data`
match against fresh regional extraction in all three releases, and is linked
from the compiler output rather than the extracted object in each release.

### AV display lookup tables and vectors

The USA display-head fragment now defines the two 21-entry lookup tables
(`0x8015AC68..0x8015AD10`); the material fragment defines three look-at vectors
(`0x8015AD10..0x8015AD38`) using the shared `Vec3` type. The last vector retains
its measured trailing word without assigning it a semantic role. The original
split objects and consumers establish the extents and ordering. These are
ownership transfers into matching source fragments, not a claim that all of
`avdisp.c` builds as one TU. Japan and PAL keep their existing build selection.

The adjacent 288-byte diagnostic span (`0x8015AD38..0x8015AE58`) now compiles
with `avdisp_tail.c` in USA. The first string and the typed diagnostics object
retain their separate retail symbols. Combining them into one aggregate had
added an `addi` in `fn_80077B14` and `fn_80077B64`; the separate symbol allows
both material warning paths to use an ordinary `OSReport(const char *, ...)`
call and match retail text. The display tail now performs the original
base-relative arithmetic on a 32-bit DOL address rather than forming pointers
outside the first string. It still depends on the two objects being adjacent.

`avdisp_mat.c` now defines its typed 96-byte state in BSS in USA. The matrix
fragment retains its existing layout primer for matching code generation; a
plain external declaration changed the code in `fn_800756B0`, so that probe was
not adopted. The state transfer does not claim to remove that primer.

## MSL is built with `-inline deferred` (2026-11-24)

In USA and PAL, `exit.c` owns its 64-entry `__atexit_funcs` callback table and
`alloc.c` owns its default pool. The pool initializer in retail clears 52 bytes;
the old 56-byte import also covered the four bytes before the next 8-byte-aligned
object. The split still preserves that alignment gap.

The four MSL exit-state words and the byte-sized allocation initialization
flag now build from `exit.c` and `alloc.c` in USA and PAL. The destructor
chain head builds with its typed linked-list walker in USA. The console
initialization flag is defined with its writer in USA. The zero-valued
operands used by `log` and `log10` are defined as doubles in their respective
units in all three builds. These transfers retain the measured small-BSS
ordering and alignment gaps. The shared `errno` storage remains separate;
its consumers establish its use, not its original translation unit.

### MetroTRK and debugger-driver small BSS

The DDH and GDEV initialization flags, EXI2 callback, and six debugger-driver
state objects now compile with their users in USA, Japan, and PAL. The three
flags and callback slots that formerly had oversized standalone definitions
retain their split extents and following padding. The EXI2 callback must use
16-byte alignment: PAL's slot is at `0x801AA2F0`, and overaligning it shifts
the following small-data addresses by 16 bytes. The existing pair at
`lbl_801A6E18` is built separately in all regions to retain both symbols in
the gap. Ninja links all five objects from source; each `.sbss` split matches
the freshly extracted retail object, and all regional retail hashes pass.

`nubinit.c` now links from source in all three releases and owns the endian
flag in ordinary BSS. The retail PAL banner is v2.6; USA and Japan use v2.0.
The input-pending slot now has its pointer type and builds from source in
all three regions. Keep it in a separate small-BSS unit: compiling `nubinit.c`
with `-sdata 0` preserves its retail HA/LO loads of the two typed globals, but
would place a pointer defined in that same unit in ordinary BSS. The slot
retains 32-byte alignment in USA and 16-byte alignment in Japan and PAL.

The event queue, three message buffers, and serial-poll state now build in
`nubevent.c`, `msgbuf.c`, and `serpoll.c` in all three regions. The support
state also builds with `support.c` in all three regions. Together these definitions replace two
standalone BSS imports. The support definition explicitly selects ordinary
BSS through MWCC's `.data` section declaration: an unqualified definition
landed in small BSS and shifted the linked layout.

In USA, `serpoll.c` also owns its eleven trace strings at `.rodata`
`0x800956C0..0x80095850`. Ordinary literals under GC/1.3.2 with `-str readonly`
produce the retail first-use order: 393 initialized bytes followed by seven
verified zero alignment bytes. This replaces six private string arrays and
five byte-offset format-string accesses, removes eleven pointer-to-integer
casts, and retires the standalone byte-array import and pool binding. All
sixteen USA target hashes pass; Japan/PAL retail inputs were unavailable for
this ownership change. Reproduction evidence is in
[`serpoll-native-rodata-20261127.json`](../state/repairs/serpoll-native-rodata-20261127.json).

PAL's final support routine (`fn_8008AD00`) preserves the reply status on a
length mismatch instead of synthesizing the USA/Japan status. Its retail
function is `0x220` bytes, `0x20` shorter than the other variants. The PAL
split translates its verified final-function extent without excluding any
shared function or the support BSS object.

### MSL stream and decimal state

The standard-stream table (`__files`, 320 bytes) is owned by `ansi_files.c`
in USA and PAL. The retail `.data` contains three initialized 80-byte stream
records and a fourth zero record; each populated row has two buffer addresses,
three console callbacks and a link to the next row. The structure and callback
types follow the stream consumers rather than a flattened import. PAL's
`0x8015D858` table and its targets were checked against the original DOL.
The three 256-byte console buffers also belong to `ansi_files.c`; their BSS
extent is bracketed by independent neighboring objects in both USA and PAL.
The build keeps those neighbors in their previous order and compiles the
stream table and buffers without pool remapping. Japan retains its previous
fallback.

The eight-entry decimal powers table at `0x8015AF98` is now private to
`ansi_fp.c`, its only source consumer. It precedes that object's switch tables
in `.data`, rather than sharing an imported object with the stream records.
The compiled `.text` and `.data` match in USA and PAL; Japan retains its
existing fallback for `ansi_fp.c`.

MWCC's `-inline auto,deferred` emits a file's functions in reverse source order and can inline a
function defined later in the file. MSL's retail TUs are laid out last-defined-first (string.c starts
with strstr and strtok, FILE_POS.c with fseek, _fseek, ftell), and FILE_POS.c's `_fseek` inlines
`_ftell`, which only deferred inlining allows. Written in MSL's source order and compiled with
`-inline auto,deferred`, string, scanf, printf, file_io, ansi_files, direct_io, buffer_io, mem,
strtoul, strtold, GCN_Mem_Alloc and FILE_POS reproduce retail; `tools/consolidate/tu_reverse.py`
reverses an address-ordered file and `tu_order.py` checks the emitted order. Reordering renumbers
`@N` literals, so pooled units need their maps re-derived (`tu_try.py ... --apply`).

### MetroTRK message handlers

`msghndlr.c` now builds all eight mapped functions as one GC/1.3.2 object in USA and Japan.
The SerialIO handler's three literals occupy the first `0x34` bytes of the message-handler
string pool, immediately before `DoContinue` at `lbl_800958C4`. Disabling small data and
compiling the strings read-only preserves the handler's existing HA/LO pair and leaves the
seven other functions and their `.data` jump tables unchanged. The single remaining pool
binding is to `lbl_80095890`; read-only data ownership did not move. PAL coverage is unchanged.

### Profile REL ownership evidence

The GFZE01 `profile.c` map covers the 41 functions in the REL's contiguous `0x0..0x6D48`
text range. `tools/seeds/debug_strings.py --module profile` finds the `profile.c` string at
section 5 offset `0x82BF8` through `_epilog`'s direct references. That seed omits `_prolog`:
its retail instructions at `0x88` and `0x450`, `0x474`, and `0x4F0` instead reach the same
string as `.data + 0x80000 + 0x2BF8` for three allocations. It also wires profile callbacks
from the next code group and uses the same BSS base as `_epilog`. These observations place
the entry point in the same map; the remaining helper extents are inferred from the single
filename anchor and module limits. No compile units or data ownership changed.

### movie_module: Sofdec TU map and recut (2026-11-27)

`tools/consolidate/tumap_movie.py` maps movie_module onto MK Deception's GQNE5D `libmwsfdg.a`
link order (CC0 dtk config): 78 TUs, 789 of 791 functions (`_prolog`/`_epilog` are the entry
prefix). A global alignment by function size, with 104 forced anchors (equal names and the
Sofdec import bindings), gives 484 equal-size pairs and 77 contiguous objects in donor order;
the 23 runs it leaves between two objects are decided in the script's `GAPS` table from
.rodata/.bss relocations, CRI error strings (they name their function) and the static call
graph. GX's Sofdec is SFD/GC 1.852 (May 2003), older than the donor: objects carry extra
functions and lack others, and `mpvabdec.o` links between `mpv_umc` and `mpv_mcy`.

`tools/consolidate/rel_tu_batch.py movie_module --recut --apply` cut the 37 units that crossed
those boundaries into per-TU pieces (each checked against its old unit), and the TU guard now
reads every REL `tus.json`, so the consolidators merge only within TUs. Result: crossing units
45 -> 8, one-unit TUs 16 -> 25, code units 303 -> 312. Most TUs still fail as one file: the
lifted blocks declare shared callees and globals with conflicting types (`strncmp(u32, u32,
u32)` against `strncmp(void *, char *, s32)`, pointer arguments passed as `u32`, two struct
views of one global). That is declaration reconciliation (`fzgx tutruth` after `fzgx tu-migrate
--module movie_module`, or donor C), not another merge pass. The remaining crossing units: five
whose pool maps bind section selectors (`...rodata.0`, `...bss.0`, which `tu_try.py` cannot
rebind), and `fn_12_1EF80`, `fn_12_30930`, `fn_12_670C` (data splits or assembly).

Follow-up (same day): `decl_prune.py` removed 1,992 leftover declarations from the recut pieces
(object-identical), `rel_tu_migrate.py` moved 35 multi-unit Sofdec TUs into block-format TU
files, and `fzgx tutruth` + `relmerge.py` collapsed nine of them to one unit each (sud_lib,
sfd_mem, sfd_pl2, sfd_set, sfd_uo, sfd_vom, uty_tmr, mwstm, mwsfdsvm); movie_module
code units 312 -> 292. tutruth assumed one block per unit; two fixes make multi-block units
work (restore a unit whole, carry private-type renames into the unit's later blocks). What still
fails is the same assumption elsewhere: a later block of a multi-function unit inherits the
earlier block's declarations, so tutruth sees no old declaration to adapt its calls from
(`fn_12_24A88(arg0, 0xff000a01)` against a pointer prototype) and the unit's joined text no
longer compiles. Next: split those units into one function per unit before tutruth (each block
then carries its own declarations, the model tutruth verifies), or teach tutruth to read a
block's inherited declarations from its unit.

### REL TU pipeline on the older game TUs (2026-11-27)

`rel_unit_split.py` -> `fzgx tutruth` -> `relmerge.py` collapsed 15 Sofdec TUs, but over 25 of the
39 multi-unit TU files in `main_rel`, `customize`, `title` and `option` it merged none (every
attempt was rolled back; the 14 largest files were not tried). The failures point at three
limits, none of them a matter of more attempts:

- `tutruth` verifies each rewritten block in USA only. These TU files also feed Japan and PAL,
  and a USA-identical rewrite changed PAL `main_rel.rel` in three of them. Its oracle needs the
  regional builds before its rewrites can be trusted here.
- TU files that define data under their prologue (`option/_prolog.c`) end up defining the same
  objects in several units (`multiply-defined: lbl_4_data_*`). Definitions must stay with one
  unit until the TU is one unit.
- Where blocks disagree beyond what call-site casts and renames fix, `tutruth` restores them
  self-contained: the result has no fewer `noprologue` blocks, and the driver discards it.

`relmerge.py` now retains Japan/PAL units as regional fragments when a merge is USA-only, so
once `tutruth` passes in all regions these files can merge without losing regional source.

### Regional reconciliation and native REL data ownership

`tutruth` checks each complete generated unit against its production object in every region
the unit already builds for. Run `tools/consolidate/gate.sh` first to populate the regional
profiles and production objects. Reconciliation compares the emitted sections, symbol layout,
alignment and relocations after applying the existing pool bindings. Numbered private names
can change only when the same relocation sites and full object comparison prove the new map.
Failed groups restore their old source, including exactly one copy of their original prologue.
Simple named prologue storage stays with the unit whose split already owns it; other units
see declarations only. These checks supplement, not replace, the three-region linked hashes.

The first measured collapse after this change is Sofdec `mpv_err.c`: four functions in
`.text` `0xA660..0xA7B0`, one GC/1.3.2 object, no pool map and no isolated blocks. The
shared declarations retain the TU's private inline helper instead of making it an extern.
All three regions retain source coverage for the four functions.

For `mwsfdfrm.c`, the split-first candidate did not recombine: the loader's standalone error
call declares a different variadic ABI. Reconcile the original grouped units instead when
their combined objects verify: four units stay four while isolated blocks fall from ten to
two. The unit containing that call keeps its original source and compiler profile.

The same grouped retry retired all thirteen isolated blocks in `sfd_con.c`. The next pass
resolved the whole-file declaration conflict: both callers now declare `fn_12_6B28` with
the opaque `MovieEntry` return pointee used by its reconstructed definition. GC/1.3.2 with
`-use_lmw_stmw on` compiles the thirteen functions at `.text` `0x22FBC..0x23F00` as one unit
instead of six. All thirteen functions match the freshly split retail objects in USA, PAL,
and Japan, and all three linked hash gates pass. No pool map or regional fragments are needed.

The smallest-first sweep also reconciled `sfx_cnv.c`: 16 to 2 isolated blocks with fourteen
compile units both before and after. The candidate did not collapse to a single object;
only the declaration sharing is retained, with all three hash and lint gates passing.

Two more declaration-only changes preserve the existing splits. `dct_ac.c` uses the existing
typed transform and inverse-table declarations and retires two isolated blocks. Its proposed
three-to-one merge failed the PAL build because the pool retargeter could not empty a private
section; the original splits remain. A follow-up compiled the same merged source under the
three production region profiles. All three derived the same two literal bindings and the
same `.bss` section-base binding. After applying them, `.rodata` and `.fzgxpool` were empty,
but `.bss` still contained `0x404` bytes: the wrapper now refers directly to the in-object
definition of `lbl_12_bss_798`, whereas the initializer uses the section base. The actual
blocker is the local storage that cannot be discarded, not PAL-only literal numbering.
Replacing the transform's zero literal with an extern changes its relocation layout and
does not solve this. The successful follow-up moved the `0x798..0xBA0` BSS split into the
single `dct_ac.c` unit, removed the now-obsolete BSS retargeting and retired the standalone
import. The existing table definitions occupy `0x404` bytes, with the next split starting
at the original aligned boundary. The initializer's `...bss.0` relocations resolve to the
same address as `lbl_12_bss_798`; the raw objdiff score does not recognize that equivalence.
All three regions build the merged unit from source and match the linked retail hashes.
`bg_for.c` drops from thirteen to five isolated blocks
at the original twelve units. Its split-first candidate had fourteen units, and combining
the original groups still hits the duplicate `Fn183D28Vec3` typedef. The accepted rewrite
rebinds two renumbered MWCC literals without changing their retail targets.

Reconciliation against the original twelve `mwsfdsfx.c` units retires 23 isolated blocks
(32 to 9). The split-first variant leaves more units and was rejected. The whole-file compile
still exposes incompatible `MWSFSVM_Error` declarations between groups; no split or compiler
profile changes are part of the retained result. All three region builds and hashes pass.

`main_rel/driver.c` shares four more isolated blocks (12 to 8) across its existing eight
units. A whole-file build still rejects the conflicting private declarations of
`lbl_1_bss_6F648`; the original splits and compiler settings remain in place.

For large TUs, `fzgx tutruth TU --repair-budget N` limits optional declaration-repair trials.
Zero skips the search after the initial reconciliation; it does not skip the initial or
final regional object checks. The JSON reports `repair_trials` and `repair_budget_reached`.
Use this mode for a first sweep and revisit useful failures with a higher budget. The split
`interview.c` replay finished in 60 seconds at budget zero, with all 60 intermediate units
verified under their matching regional profiles, but all 79 blocks remained isolated. That
result is not a merge or a reason to retain the intermediate splits.

At its original fourteen units, `movie_module/sfd_tim.c` drops from 37 to 15 isolated
blocks using three repair trials. All three regional hash and lint gates pass at the
existing splits. Whole-file probes still reject the duplicate `MovieModule_u2` tag.

The smallest-first sweep now has a terminal result for all 63 multi-unit REL files from
the `df39b67f1` inventory. The unbounded driver recorded results through index 55; a
separate, zero-repair-budget replay covered indices 56–62. The split-first path retained
three candidates: `mpv_err.c` collapsed to one unit, while `sfx_cnv.c` and `driver.c`
reduced isolation at their original unit counts. The other sixty split-first candidates
were discarded. This does not count the separate grouped and manual passes, including the
verified `sfd_con.c` collapse. Interview and the last six files did not qualify for
retention. A completed sweep is not equivalent to completing R1: 61 of 145 mapped REL
source files still build as multiple units. Use the rejected object or compiler diagnostics
to select the next repair rather than repeating the same split-first pass unchanged.

`movie_module/sfd_see.c` now builds as one unit instead of two. The analysis and
estimation helpers had duplicate private names despite taking different reconstructed
views of the handle. Naming the estimation helpers separately removes that collision
without changing their bodies or compiler settings. The merged USA text range is
`0x2D008..0x2D500`; all five functions match their freshly extracted retail objects
in USA, Japan and PAL. No new pool bindings were needed.

`movie_module/cftfx.c` now builds as one unit instead of two. The conversion
routines shared eight identical BSS definitions, each duplicated with its own
ordering primer in the old split. The merged file keeps one copy and uses the
second group's existing GC/1.3.2 `-use_lmw_stmw on` profile. All 12 functions
match fresh retail objects in USA, Japan and PAL. The BSS and constant pool
still link through existing retail data splits; the merge is not a transfer
of data ownership.

The subsequent `cftfx.c` ownership transfer assigns `.bss` `0x1E088..0x1E3DC`
to its existing code unit. In the old split, the `0x354`-byte opaque import
provided storage for the section-base remap; the conversion routines were its
only recorded consumers. The source already defines the two matrices, three
pointers and three conversion tables. Fresh MWCC objects in all three regions
emit them at offsets `0x0`, `0x24`, `0x48`, `0x4C`, `0x50`, `0x54`, `0x154`
and `0x254` respectively, filling the whole range. Retire the opaque import and
BSS retarget only; the constant pool and existing ordering primer remain.

Two more Sofdec code units now own their BSS. `mwsfdsvm.c` owns the error buffer
and server state at `0x1B8A0..0x1B9B0`, formerly three standalone imports.
`DCT_FsriInitSparseTbl.c` owns the `float[64][64]` table at `0xDB0..0x4DB0`;
the neighboring `0xBA8..0xDB0` import was left alone. Both use ordinary BSS
definitions with the existing alignment requirements, without the importer's
section overrides. The compiled objects filled the transferred ranges, and
every function in the two units matched retail in USA, Japan and PAL.

In `movie_module/mpv_hdec.c`, `MPV_MoveChunk` now uses the shared Sofdec
stream declarations in `sofdec/sj.h`. Removing its obsolete isolation marker
leaves the existing group intact: both `MPV_MoveChunk` and `fn_12_ABDC` match
retail in all three regional objects.

The two `customize/emblem.c` groups share `EmbColor` without duplicating the
editor's help table or BSS. The storage stays in the first group's block;
eight canvas blocks use the shared prologue. Both USA objects are byte-identical
to their pre-change builds, and Japan/PAL coverage is unchanged. A single
object still changes four instruction words in `fn_3_14778` and was not kept.

Four `movie_module/sfd_buf.c` blocks (`fn_12_21D40`, `fn_12_224FC`,
`fn_12_22FB4`, and `fn_12_22FB8`) now include the shared prologue. The three
affected compile units are byte-identical to their baseline objects in every
region. The whole-file probe still stops at conflicting `fn_12_2F210`
declarations; the compile-unit count is unchanged.

`tools/consolidate/rel_own_data.py` transfers whole adjacent import units into a specified
one-unit REL TU. It checks contiguity and matching regional coverage, carries over the existing
typed definitions in retail order, and verifies the moved symbols against fresh compiled and
retail split objects in addition to the three-region link gate. For a private string already
emitted by the TU, `--native-literal` retires the duplicate import and pool binding without
changing the source spelling that produces the retail code.

- `sample/_prolog.c` takes `.rodata` `0x0..0x5` in USA and PAL. `_prolog` is the import's
  only consumer, and the existing GC/1.3.2 literal (`@33`) emits the five bytes at offset zero
  without the pool fixup. The attempted named-array spelling shortened PAL `_prolog` by one
  instruction and was rejected. NTSC-J continues to use its prior fallback.
- `main_rel/burner.c` extends USA `.data` from `0x27DE0..0x27E08` to `0x27DE0..0x27E20`.
  Its filename anchor `lbl_1_data_27E08` (9 bytes) and `lbl_1_data_27E14` (12 bytes of existing
  zero-initialized storage) follow the 40-byte object already in the TU. GC/1.3.2 emits the
  moved objects at section offsets `0x28` and `0x34`. This preserves the imported C types and
  layout, without claiming to recover the zero object's purpose; regional fallback is unchanged.

### Partial contiguous REL TU collapses (`tutruth` + `relmerge --keep`, 2026-11-27)

`tools/fzgx/tutruth.py` now parses function-pointer parameter lists in prototypes (nested
parentheses in `PROTO_RE`) and prefixes colliding block-private `static`/`inline` helpers and
pool primers with `<block>_` so merged compiles do not fail on duplicate local helper names.
Pairing `tutruth` with `relmerge.py --keep` over the longest contiguous non-reverted run
collapsed four additional multi-unit REL TUs (`code_units` 1407 -> 1395, `noprologue` 603 -> 601),
all verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/main_rel/bg_cas_b.c`: 3 -> 2 units (merged 2 contiguous units; remaining unit `fn_1_FB870`
  owns `.rodata`/`.bss` and defines `lbl_1_bss_84454[5]` against an extern struct view).
- `rel/movie_module/sfd_lib.c`: 5 -> 2 units (merged 7 split units into one).
- `rel/movie_module/mwsfdsl.c`: 10 -> 6 units (merged 8 split units into one).
- `rel/movie_module/sfd_mps.c`: 12 -> 8 units (merged 5 split units into one).

Remaining blockers logged on the unmerged small/medium game and Sofdec TUs: `emblem.c`
(`fn_3_14778` 4 words differ), `option/_prolog.c` (`fn_4_ABB0`/`fn_4_AC58` 14/3 words differ
under GC/2.5; `fn_4_0` kept self-contained), `screen_effect.c` (`fn_1_76A94` redeclared),
`screen_effect_b.c` (`Sig_fn_1_556F8_Fn1_556F8Object` redeclared + regional mismatch),
`driver.c` (`static lbl_1_bss_6F648` vs extern), `enemy_ctrl.c` (`lbl_1_bss_7AC48` + regional
mismatch), `sfd_hds.c`/`sfx_cnv.c` (reloc layout differs), `sfd_trn.c` (function size/padding
mismatch), and `mwsfdfrm.c`/`mwsfdsfx.c` (`MWSFSVM_Error` signature conflict).

### Full `sfd_trn.c` collapse and ready contiguous-run sweep (2026-11-27)

Closing the leaked `#pragma opt_propagation off` after `fn_12_2F63C` in `rel/movie_module/sfd_trn.c`
restored the 1-instruction diff in `fn_12_2F730`/`fn_12_2F7AC` and collapsed `sfd_trn.c` from
4 units to 1 unit (`rel_tu_files_one_unit` 87 -> 88). Sweeping all 36 remaining multi-unit REL TUs
for existing contiguous non-`noprologue` runs with `relmerge.py --keep` eliminated 39 total code
units (`code_units` 1395 -> 1356, `pool_remapped_units` 592 -> 590), all verified across `GFZP01`,
`GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/movie_module/sfd_trn.c`: 4 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/sfx_cnv.c`: 14 -> 4 units
- `rel/movie_module/mwsfdsfx.c`: 12 -> 4 units
- `rel/movie_module/sfd_mps.c`: 8 -> 4 units
- `rel/movie_module/mwsfdfrm.c`: 4 -> 2 units
- `rel/movie_module/mwsfdlib.c`: 4 -> 3 units
- `rel/movie_module/sfd_tim.c`: 14 -> 13 units
- `rel/main_rel/ghost.c`: 46 -> 42 units (Japan/PAL retained in `ghost_regional.c`)
- `rel/main_rel/sound.c`: 39 -> 37 units (Japan/PAL retained in `sound_regional.c`)
- `rel/main_rel/camera.c`: 20 -> 19 units (Japan/PAL retained in `camera_regional.c`)
- `rel/main_rel/bg_for.c`: 12 -> 11 units (Japan/PAL retained in `bg_for_regional.c`)
- `rel/main_rel/bg_win.c`: 17 -> 16 units (Japan/PAL retained in `bg_win_regional.c`)
- `rel/main_rel/sel_static_disp_c.c`: 53 -> 52 units (Japan/PAL retained in `sel_static_disp_c_regional.c`)

A follow-up greedy maximal-sub-run sweep (plus canonicalizing all `STB_LOCAL` symbol names by
`(section, offset)` in `tools/fzgx/tutruth_build.py`'s `link_signature`) eliminated 6 more code
units (`code_units` 1356 -> 1350, `pool_remapped_units` 590 -> 588) across `GFZP01`/`GFZJ01`/`GFZE01`
and `fzgx lint` (0 findings):

- `rel/customize/_prolog.c`: 53 -> 51 units (Japan/PAL retained in `customize/_prolog_regional.c`)
- `rel/main_rel/driver.c`: 8 -> 6 units (Japan/PAL retained in `driver_regional.c`)
- `rel/main_rel/bg_common.c`: 14 -> 13 units (Japan/PAL retained in `bg_common_regional.c`)
- `rel/interview/interview.c`: 52 -> 51 units

### Static-helper deduplication and `main_rel` collapse batch (2026-11-27)

Prefixing colliding block-private `static`/`inline` helpers and pool primers across 21 multi-unit
REL TUs followed by `fzgx tutruth --repair-budget 0` + greedy `relmerge.py --keep` eliminated
10 more `main_rel` code units (`code_units` 1350 -> 1340, `pool_remapped_units` 588 -> 587),
verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/main_rel/camera_c.c`: 16 -> 14 units
- `rel/main_rel/screen_effect_b.c`: 12 -> 10 units
- `rel/main_rel/background.c`: 17 -> 15 units
- `rel/main_rel/ghost.c`: 42 -> 40 units
- `rel/main_rel/camera.c`: 19 -> 18 units
- `rel/main_rel/sound.c`: 37 -> 36 units

### Full `mwsfdfrm.c` collapse and adjacent REL data ownership (2026-11-27)

Retiring the remaining two isolated blocks (`fn_12_3379C`, `fn_12_33874`) in
`rel/movie_module/mwsfdfrm.c` (removing duplicate `Sig_fn_12_2D470_MovieModuleState` and dead
`MWSFSVM_Error` return capture) collapsed `mwsfdfrm.c` from 2 units to 1 unit
(`rel_tu_files_one_unit` 88 -> 89, `code_units` 1340 -> 1339). In the same verified batch,
`tools/consolidate/rel_own_data.py` transferred two adjacent standalone data imports into their
owning one-unit REL TUs (`data_units` 3444 -> 3442), verified across `GFZP01`/`GFZJ01`/`GFZE01`,
exact compiled/retail symbol extents, and `fzgx lint` (0 findings):

- `rel/main_rel/accessory_b.c` absorbed `rel/main_rel/data/lbl_1_bss_897A0.c` (`.bss 0x89760..`, 2 symbols).
- `rel/title/title.c` absorbed `rel/title/data/lbl_8_data_7E50.c` (`.data 0x0..0x7E60`, 2 symbols).

A follow-up exclusive-consumer `rel_own_data.py` batch transferred seven more standalone `.bss`/`.data`
imports into their owning one-unit REL TUs (`data_units` 3442 -> 3435), verified across
`GFZP01`/`GFZJ01`/`GFZE01`, compiled/retail symbol extents, and `fzgx lint` (0 findings):

- `rel/movie_module/mpv_err.c` <- `lbl_12_bss_4E60.c`
- `rel/movie_module/fn_12_4F3C.c` <- `lbl_12_data_0.c`
- `rel/movie_module/fn_12_A374.c` <- `lbl_12_data_68.c`
- `rel/movie_module/sfd_con.c` <- `lbl_12_bss_69B0.c`
- `rel/main_rel/background_c.c` <- `lbl_1_bss_6EA80.c`
- `rel/main_rel/bitmap.c` <- `lbl_1_bss_3E000.c`
- `rel/main_rel/ranking_d.c` <- `lbl_1_bss_8F588.c`

Five additional exclusive `.bss`/`.data` imports transferred into their owning one-unit REL TUs
(`data_units` 3435 -> 3430), verified across `GFZP01`/`GFZJ01`/`GFZE01`, compiled/retail symbol
extents, and `fzgx lint` (0 findings):

- `rel/sel/record.c` <- `lbl_10_data_6BD0.c`
- `rel/movie_module/sfd_con.c` <- `lbl_12_bss_7250.c`
- `rel/main_rel/ptclput.c` <- `lbl_1_bss_6EA88.c`
- `rel/main_rel/custom_memcard.c` <- `lbl_1_data_41930.c`
- `rel/main_rel/ranking_d.c` <- `lbl_1_bss_8F878.c`

### `profile.c` block-format migration and initial merge (2026-11-27)

`tools/consolidate/rel_tu_migrate.py profile --apply` migrated all 20 standalone `src/rel/profile/*.c`
units (41 functions) into the canonical block-format TU `src/rel/profile/profile.c` (`rel_tu_files`
145 -> 146). Running `fzgx tutruth rel/profile/profile.c --repair-budget 10` (prefixing 40 colliding
static helpers) and `relmerge.py --keep` merged 2 contiguous units (`profile`: 20 -> 19 units,
`code_units` 1339 -> 1338), verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings).

### Partial `movie_module` TU migration and 26-unit collapse batch (2026-11-27)

Added `--partial` mode to `tools/consolidate/rel_tu_migrate.py` so non-crossing, non-`asm` C units
of mapped REL TUs can migrate into block-format TU files without waiting on a single crossing/asm
neighbor. Migrating 13 remaining `movie_module` TUs (75 standalone C files -> 13 TU files,
`rel_tu_files` 146 -> 159) and running `fzgx tutruth --repair-budget 10` + greedy `relmerge.py --keep`
eliminated 26 `movie_module` code units (`code_units` 1338 -> 1312, `rel_tu_files_one_unit` 89 -> 93),
verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/movie_module/mps_get.c`: 3 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/mpv_cdec.c`: 5 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/mwsfdply.c`: 5 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/mwsfdsst.c`: 3 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/sfd_mpv.c`: 17 -> 13 units
- `rel/movie_module/mwsfdset.c`: 7 -> 3 units
- `rel/movie_module/mps_lib.c`: 4 -> 2 units
- `rel/movie_module/mpv_lib.c`: 4 -> 2 units
- `rel/movie_module/mps_dec.c`: 4 -> 3 units
- `rel/movie_module/sfh_main.c`: 3 -> 2 units

Follow-up Sofdec collapses + DOL pragma cleanup (`code_units` 1312 -> 1306, `rel_tu_files_one_unit`
93 -> 94, `devices` 523 -> 521, `pragma_setters` 626 -> 620), verified across `GFZP01`, `GFZJ01`,
`GFZE01`, and `fzgx lint` (0 findings):

- `rel/movie_module/mps_lib.c`: 2 -> 1 unit (full 1-unit collapse after renaming colliding `static inline fn_12_6C78`)
- `rel/movie_module/dct_fsri.c`: 3 -> 2 units (under `GC/2.7`)
- `rel/movie_module/mpv_umc.c`: 7 -> 5 units (forward-declared `MovieModule` in prologue)
- `rel/movie_module/sfd_adxt.c`: 10 -> 8 units (forward-declared Sofdec handle structs in prologue)
- `dol/gx/GXInit.c`: removed three redundant `#pragma peephole off` / `reset` pairs (`devprobe.py`: `SAME`)

Breaking below 1,300 code units (`code_units` 1306 -> 1299, `rel_tu_files_one_unit` 94 -> 95),
verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/movie_module/mps_dec.c`: 3 -> 1 unit (full 1-unit collapse under `GC/1.3.2 -use_lmw_stmw on` after `#undef`-guarding per-block `READ_BITS`/`READ_BIT`/`SKIP_BITS` macros)
- `rel/movie_module/sfd_ply.c`: 14 -> 9 units (forward-declared Sofdec handle structs in prologue + `tutruth` + greedy `relmerge --keep`)

### `tutruth` / `relmerge` fixes and 20-unit REL collapse batch (2026-11-28)

Three targeted fixes in `tools/fzgx/tutruth.py` (recursive `#include` scanning for `hdecl`, collision-free `fresh_type_name()` when renaming colliding block typedefs, and preserving `prologue_storage` types over conflicting externs) plus three fixes in `tools/consolidate/relmerge.py` (appending new fragments into existing `*_regional.c` containers, validating non-empty pool maps with `poolfix.py` before accepting a merge, and rejecting local `@N` pool targets) eliminated 20 REL code units (`code_units` 1262 -> 1242, `pool_remapped_units` 584 -> 580, `noprologue` 859 -> 857), verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings):

- `rel/main_rel/sel_static_disp.c`: 46 -> 40 units (appended Japan/PAL fragments to `sel_static_disp_regional.c`)
- `rel/customize/emb_paste_editor.c`: 18 -> 13 units (`tutruth` `noprologue` 14 -> 10 + 2-unit and 5-unit merges; Japan/PAL retained in `emb_paste_editor_regional.c`)
- `rel/movie_module/sfd_ply.c`: 9 -> 6 units (4-unit merge `fn_12_2C640..fn_12_2CD44`)
- `rel/main_rel/load.c`: 19 -> 17 units (appended Japan/PAL fragments to `load_regional.c`)
- `rel/main_rel/bg_for.c`: 11 -> 10 units (appended Japan/PAL fragments to `bg_for_regional.c`)
- `rel/main_rel/camera_b.c`: 7 -> 6 units (appended Japan/PAL fragments to `camera_b_regional.c`)
- `rel/main_rel/get_line.c`: 3 -> 2 units (`fn_1_1071E8..fn_1_10780C`)
- `rel/customize/toolkit.c`: 13 -> 12 units (`fn_3_1BA20..fn_3_1BF08`)

Follow-up declaration reconciliation (`fn_1_F5D94`, `fn_1_4270C`, `fn_1_4300C`, `fn_1_12F118`, `fn_1_36AD0`, `fn_80008BA8`, `fn_1_4D0D4`) + greedy `relmerge.py --keep` eliminated 6 more REL code units (`code_units` 1242 -> 1236, `pool_remapped_units` 580 -> 578), verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings):

- `rel/main_rel/archive.c`: 35 -> 31 units (3-unit merge `fn_1_12C5E4..fn_1_12CB04` + 2-unit merges `fn_1_12CCB0..fn_1_12CEA8`, `fn_1_12E424..fn_1_12ECA8`)
- `rel/main_rel/spline.c`: 16 -> 15 units (`fn_1_F4F08..fn_1_F5D94`)
- `rel/main_rel/motasglist_b.c`: 11 -> 9 units (`fn_1_4270C..fn_1_42AD0..fn_1_4300C`)
- `rel/main_rel/live_camera.c`: 21 -> 20 units (`fn_1_10AF0..fn_1_1138C`)
- `rel/title/operation.c`: 31 -> 30 units (`fn_8_988C..fn_8_9B04`)

### DOL `ax_rna.c` 6->1 collapse, 6 REL collapses, and 42 R5 `addr_to_int` removals (2026-11-28)

Verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings) — `code_units` 1233 -> 1222 (`main` 287 -> 282, `main_rel` 526 -> 520), `dol_tus_one_unit` 255 -> 256 / 259, `pool_remapped_units` 577 -> 573, `addr_to_int` 322 -> 280:

- `dol/adx/ax_rna.c`: collapsed all 6 contiguous C units (`dol/AXRNA_SetAdjsfreqFlg.c`, `dol/axrna_end_trans.c`, `dol/AXRNA_Destroy.c`, `dol/AXRNA_Create.c`, `dol/axrna_voice_drop.c`, `dol/AXRNA_Init.c`, `0x8005A668..0x8005BE68`, 23 functions) into 1 TU under `GC/1.3.2` (`-sdata 0 -sdata2 0 -str reuse,readonly -use_lmw_stmw on -inline on,noauto`), reducing pool-remapped units by 2.
- `dol/av/avsystem.c` (blocker documented): retail `.text` disassembly proves `avsystem.c` (`...data.0` = `0x8015A860`), `fn_80070AC0.c` (`...data.0` = `0x8015AA78`), and `fn_80070E1C.c` (`...data.0` = `0x8015AB70`) were 3 separate retail TUs with distinct `.data` string-pool bases; `THPDec.c` and `avdisp.c` remain split by interleaved asm units.
- `rel/main_rel/` (6 units collapsed): `archive.c` 31 -> 29 (`fn_1_12A8A4..fn_1_12A9BC`, `fn_1_12BF7C..fn_1_12C0EC`), `motasglist_b.c` 9 -> 7 (`fn_1_442D8..fn_1_44A74`), `live_camera.c` 20 -> 19 (`fn_1_11ABC..fn_1_11C08`), `bg_common.c` 13 -> 12 (`fn_1_105BD8..fn_1_105CC8`).
- R5 `addr_to_int` cleanup (-42): removed 16 redundant `(T *)(u32)&x` casts across 9 REL files and typed `DVDClose`, `fn_1_6DD68`, `fn_1_53FE4`, `fn_1_F7870`, and `fn_1_53C9C` call sites across `memcard.c`, `effect_car.c`, `sel_b.c`, `sel_static_disp_b.c`, `custom_memcard.c`, and `profile.c`.

### Breaking below 1,200 code units: 32 REL units collapsed, 48 `noprologue` retired, 16 `addr_to_int` removed (2026-11-28)

Verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings) — `code_units` 1222 -> 1190 (`main_rel` 520 -> 502, `movie_module` 177 -> 163), `pool_remapped_units` 573 -> 568, `noprologue` 857 -> 809, `addr_to_int` 280 -> 264:

- `rel/main_rel/bg_cas_b.c`: 2 -> 1 unit (full 1-unit TU collapse after dropping unused `bg_cas.h` include and reconciling `fn_800734A8`/`fn_80073A58`/`fn_800745A4` externs)
- `rel/main_rel/sound.c`: 36 -> 26 units (`tutruth` `noprologue` 53 -> 23 + two 4->1 merges and four 2->1 merges)
- `rel/main_rel/camera.c`: 18 -> 12 units (`tutruth` `noprologue` 38 -> 17 + 6->1 and 2->1 merges)
- `rel/main_rel/background.c`: 15 -> 14 units (`tutruth` `noprologue` 26 -> 19 + 2->1 merge)
- `rel/movie_module/mwsfdsvr.c`: 7 -> 3 units (`tutruth` + reconciled `fn_12_3AB00`/`fn_8004E580`/`fn_12_34CC8`/`fn_12_38DBC` + 5->1 merge)
- `rel/movie_module/sfd_mpv.c`: 13 -> 9 units (`tutruth` + 4->1 and 2->1 merges)
- `rel/movie_module/mpv_dec.c`: 5 -> 3 units (`tutruth` + 3->1 merge)
- `rel/movie_module/sfd_tim.c`: 13 -> 11 units (`tutruth` + 3->1 merge)
- `rel/movie_module/mwsfdsl.c`: 6 -> 5 units (`tutruth` + reconciled `MWSFSVM_Error`/`fn_80056730`/`fn_12_3A36C` + 2->1 merge)
- `rel/movie_module/mwsfdcre.c`: 6 -> 5 units (`tutruth` + 2->1 merge)
- Additional `tutruth` `noprologue` retirements in `screen_effect.c`, `screen_effect_b.c`, `phys.c`, `mpv_hdec.c`, `sfd_adxt.c`.
- R5 `addr_to_int` cleanup (-16): eliminated all 14 `addr_to_int` casts in `rel/main_rel/live_camera.c` (14 -> 0) and 2 in `rel/option/_prolog.c` (`fn_1_B9DE8`/`fn_1_C0510`).

### `tutruth`/`relmerge` fixes + 34-unit collapse in `bg_cas_c`, `bg_cas_d`, `sel_static_disp_c` (2026-11-28)

Two tooling fixes unlocked 34 more REL code-unit collapses (`code_units` 1190 -> 1156, `main_rel` 502 -> 468, `pool_remapped_units` 568 -> 564, `noprologue` 809 -> 768), verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings):

- `tools/fzgx/tutruth.py`: `prologue_storage()` now converts non-`extern` prologue data definitions owned by another split unit (e.g., `lbl_1_bss_84428`, `lbl_1_data_3EED0`, `lbl_1_data_3EF30` owned by `bg_cas/fn_1_FA6C0.c`) into `extern` declarations instead of leaving them in the shared prologue.
- `tools/consolidate/relmerge.py`: `regional()` now skips fragments whose symbols are already retained in `*_regional.c`, enabling multi-pass merges without duplicate-definition errors.
- `rel/main_rel/bg_cas_c.c`: 23 -> 6 units (`tutruth` `noprologue` 23 -> 3 + 4->1, 7->1, 9->1 merges)
- `rel/main_rel/bg_cas_d.c`: 16 -> 3 units (`tutruth` `noprologue` 32 -> 0 + 8 pair merges + middle 6->1 merge)
- `rel/main_rel/sel_static_disp_c.c`: 46 -> 42 units (`tutruth` `noprologue` 75 -> 59 + four 2->1 merges)

### Breaking below 1,150 code units: 9 more REL collapses + 14 R5 `addr_to_int` removals (2026-11-28)

Verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings) — `code_units` 1156 -> 1147 (`main_rel` 468 -> 459), `pool_remapped_units` 564 -> 561, `addr_to_int` 264 -> 250:

- `rel/main_rel/archive.c`: 29 -> 23 units (two 3->1 merges + two 2->1 merges)
- `rel/main_rel/live_camera.c`: 19 -> 17 units (two 2->1 merges)
- `rel/main_rel/bg_win.c`: 16 -> 15 units (2->1 merge)
- R5 `addr_to_int` cleanup (-14): converted all 7 field-address getters in `rel/main_rel/car.c` from `u32` to `void *` (7 -> 0), replaced 4 `.fzgxpool` primer `(u32)&` touches in `rel/customize/emb_memcard.c`, and typed `lbl_8006D5A4`'s 2nd parameter as `void *` in `rel/main_rel/coli_b.c` (-3).

### Breaking below 200 `addr_to_int` casts (-51) + 3 second-pass REL collapses (2026-11-28)

Verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings) — `code_units` 1147 -> 1144 (`main_rel` 459 -> 456), `pool_remapped_units` 561 -> 560, `addr_to_int` 250 -> 199:

- Second-pass greedy merges: `rel/main_rel/sel_static_disp_c.c` 42 -> 40 (-2), `rel/main_rel/sound.c` 26 -> 25 (-1).
- R5 `addr_to_int` cleanup (-51): removed 26 redundant `(u32)&fn_*` casts across 7 REL files (and fixed 4 misdeclared `extern s32 fn_*;` function symbols in `option/_prolog.c` and `title/operation.c` to `extern void fn_*(void);`), plus 25 deref-load `v = (u32)&sym; v = *(u32 *)v;` collapses across `customize/_prolog.c` (-10), `memcard.c` (-10), `profile.c` (-4), and `sel_static_disp_c.c` (-1).

## Hoist: one unit that owns its code and its data (r620 pilot, r630 procedure)

A block-format REL TU whose functions are separate units carries per-function scaffolding: object copies
(`<fn>__fzgx_obj_<owner>`), pads (`__fzgx_pad_<ADDR>`), interior views (`<owner>__fzgx_offset_<N>`), pool objects
(`fzgx_pool_*`) and `.fzgxpool` primer functions that fix MWCC's section layout. The hoist replaces them by ONE
definition per object under its retail name and makes the TU one unit (`.text/.rodata/.data/.bss`). Steps, in order:

0. (r670) `python3 tools/consolidate/rel_diag.py TU [--measure]` first: read-only, per TU the devices a hoist could remove (an upper
   bound), the classified blockers (scaffold, pool, views, headertype, aggregate, strings, window, bounds, foreign, profile) and
   the next command for each. The dominant blocker is `redeclared`: a header type against the scaffold type (`typedefs.json` plus
   `fzgx headers --only`). Objects another TU owns: `rel_hoist_src.py --extern` declares them `extern` instead of defining them.
1. `python3 tools/consolidate/rel_hoist_src.py rel/MODULE/TU.c [--static-helpers] --out NEW.c --check` proposes the source
   half: it maps every alias to the retail object it stands for (the owner's name, or `lbl_<m>_<section>_<ADDR>` for an
   address inside a symbol dtk could not split), emits the definitions sorted by address (`= 0` on scalars), deletes the
   alias groups, primers and `extern` lines and renames the uses. It prints what stays manual: pool objects
   (`fzgx_pool_*`), aggregates in `.bss`/`.data`, type changes the header must follow (`typedefs.json` then
   `fzgx headers --only SYM --write`), new names for `symbols.txt` (`rel_hoist.py --symbols` writes them).
   Before it, when the TU reads the retail pool through `lbl_<m>_rodata_*` (an unhoisted TU with `fzgx_pool_*` scaffolding), run `python3 tools/consolidate/rel_pool_literals.py rel/MODULE/TU.c --retire [--strings] --check --score --out NEW.c` first (the reads become the literals the original wrote, the primers go, what stays and the pool order against retail are printed), then this step on `--file NEW.c`; `tools/consolidate/rel_bss_order.py` measures the `.bss` order of the result and writes the placeholder only when the device total goes down (r650).
2. Measure, never assume: `python3 tools/portable/tumatch.py --only TU` (every function exact/pool, `reloc` only for
   bindings into the TU's own sections) and the compiled sections against retail (`rel_hoist.py` does it: rodata/data bytes
   with relocated words masked, bss size, `.text` minus link-stripped helpers). `static inline` helpers may need plain
   `static` (the literal pool is then pooled at the definition, as retail has it); the dead out-of-line copy goes to
   `strip_allow.txt`.
3. `python3 tools/consolidate/rel_hoist.py rel/MODULE/TU.c --symbols --apply`: ranges, data-import units deleted or
   trimmed, unit + split, symbols, link under the build lock with rollback. Then `tools/consolidate/gate.sh` (three regions),
   `fzgx lint`, unitcheck of every includer, regcheck, gccone.

4. Several TUs of one module at once (r640): run each in its own copy with `--patch OUT.patch` (`rel_hoist.py`, `fzgx tu-collapse`): one patch per TU against the pristine state (`--patch-base`), units.json records replaced by span, one leading and no trailing context line, applied with `git apply --unidiff-zero` and proven order-independent by `python3 tools/fzgx/tu_patch.py check *.patch`; a refusal names the cut (restarted literal pool: the function to cut `tus.json` at; straddling data import: the exact `rel_data_split.py` command; neighbour functions that read a symbol of the range) and `rel_hoist_src.py --check` ends with a TO DO list or `READY`.

MWCC rules that decide whether a TU can be hoisted (measured r630, GC/1.3.2, `-inline auto`):

* A scalar with an initialiser (`int x = 0;`) goes to `.bss` in DEFINITION order, before every uninitialised object. An
  aggregate with an initialiser (`= {0}`, `= {}`, `= ""`, a struct/union, even `static`, even `#pragma explicit_zero_data
  off`) goes to `.data`. An uninitialised object goes to `.bss` in the order the code FIRST USES it (IR order, not
  textual declaration order), whatever `static`/`__declspec(section ".data")` says. So a `.bss` array can be placed only
  where the first use already comes in retail order. When it does not (`mwsfdlib.c`: retail has errstr, errcnt, errcode;
  `fn_12_388C4` touches errcode, errcnt, errstr) a local pointer or a `(void)` mention does not help (the first changes the
  code, the second is dropped before numbering); what works is a static function BEFORE the first user that touches the
  objects in retail order, the pattern of `sel_static_disp_b.c`'s placeholders (retail has no copy, the link strips it,
  `strip_allow.txt`): only the order of the accesses is known, not a body. Not a marked device; say so in the commit.
* An uninitialised object that no function names (a retail object the code never touches: `load.c` `3DFF8`, `3DFFC`) goes after
  all the used ones, in REVERSE definition order (3 probe objects, GC/1.3.2 `-O4,p`, r660): define such objects in descending retail
  order, no placeholder needed (`rel_bss_order.py` prints it). A TU whose `.bss` needs a placeholder only because its first user is
  not retail's may have the wrong cut: `tools/fzgx/tuboundary.py --module M` (`neighbour_sharing`) names a tail that reads the
  neighbour's cluster (r660: `motasglist_b.c`'s `fn_1_4502C`/`fn_1_451D4` initialise load.c's state; moved to `load.c`, whose first
  user then orders the `.bss` objects by itself and `load_bss_order` (a device) is gone, 836 -> 835).
* A non-`static` `const` object goes to `.data`; a `static const` one to `.rodata` (data units use
  `__declspec(section ".rodata")`).
* Objects of a TU's own sections are addressed off ONE base (`...bss.0`, `...rodata.0`, base plus displacement), so a
  function that touches several of them only matches when the TU DEFINES them (extern objects are addressed one by one).
  Separate retail objects cannot be replaced by one struct or array seen through views: MWCC folds the object address
  into one register (`addi r4,r31,16; lwz r5,128(r4)` instead of `lwz r4,144(r31)`). Register roles of locals that held
  a view (`int *errcode = ..; errcode += count;`) may need the direct form (`log[count] = error;`).
* String literals are pooled in first-use order, floats at the first function that uses them; `#pragma readonly_strings
  on` is a TU-wide setting (put it at the top: literals before it go to `.data`).
* Not hoistable as one unit: a TU whose `.rodata` literal pool RESTARTS (a constant such as 20.0f or 0.5f appears again
  after the objects of a later function, which the whole-TU compile dedupes: retail built two TUs; `bg_cas_d.c` from
  `fn_1_10161C` on, whose `.data` also holds the string `cloth.c` and whose `lbl_1_rodata_77F8` `cloth.c` reads as a
  struct: the recut belongs to tus.json), and a range that lies inside a data-import unit (split the unit at the two
  boundaries first: `rel_hoist.py` says where; the head keeps the name, the tail gets `<module>/data/<first object>.c`,
  `state/dataimports` records, `hand_owned.json` and the preamble of the unit).
* A unit without `matching_for` is built for every region: `rel_hoist.py` keeps it that way, and a GFZP01 link is then a real
  proof; a unit that says `["GFZE01"]` only proves USA. GFZJ01 cannot be linked here (no `orig/GFZJ01`).

The rules are probe results on GC/1.3.2 `-inline auto` (REL flags), 2026-12-06.

Pool creation order (r660, `main_rel/spline_b.c` hoisted without primer: 34 literals in retail order, five functions at 100 %): a `.rodata` literal lands
in the order MWCC CREATES it, which is not always the order it is written. Four measured rules, each one a source spelling with identical code:

* A plain `static` helper pools its literals where it is DEFINED (above its callers), a `static inline` one where it is expanded: the helper's
  linkage is part of the order (`--static-helpers` makes every helper plain `static`; flip the ones whose literal retail pools at the use).
* An inline-expanded call creates its arguments' literals before its body's, whatever the parameter order, and a variable that holds the
  operand does too: `t = X; r = clamp(t, lo, hi);` and `clamp(X, 1.5f, 2.0f)` create X's literals (`v5 - 2.0f`) before the bounds.
* A ternary whose first test assigns the operand creates the bounds first: `b = (a = X) < LO ? LO : a > HI ? HI : a;`. The repeated-operand
  macro `x < lo ? lo : x > hi ? hi : x` does it too but changes registers and the place of the int-to-float conversion that follows (96.4 %).
* When the operand is itself an inline call (`F(...)`), the call's literals still come first: put the ternary in a plain `static` helper defined
  above the function (its bounds are created at the definition).

`python3 tools/consolidate/rel_pool_order.py rel/MODULE/TU.c --try --score` measures the order against retail and applies these rewrites
greedily (measured: all four swaps of spline_b in one run, ~25 s). Not reproducible by it: a literal whose first use retail makes inside
an expression MWCC lowers in another order (report the lines it prints).

Measured r630: `main_rel/get_line.c` pre-state through `rel_hoist_src.py --static-helpers` gives a TU whose object is byte
identical to the pilot's hand patch (sections `.text .rodata .data`, `.bss` size). `movie_module/mwsfdlib.c` is hoisted
(literals in `fn_12_388C4`, plain `static` helpers with `mwPlySfdInit` first, separate error-log objects, the placeholder
above, the rodata unit `lbl_12_rodata_0.c` cut at `0x2270`/`0x2480`): GFZE01 and GFZP01 link `16 files OK`.

### Round tooling that replaces the r640 chores (r650)

* **units.json order.** `Project.save_units` no longer re-sorts the file (units.json is not sorted: 52 neighbours are out of
  order and movie_module comes twice; the sort rewrote 9,384 lines to change two fields). `stable_unit_order` keeps the stored
  order: a unit already stored keeps its place and takes the new content, a unit that replaces units of the same `tu` (a collapse,
  a hoist, a split) takes the place of the first one it replaces, any other new unit goes before the first stored unit of its
  module that sorts after it. `save_units(load_units())` is byte-identical; `dump_units` never sorted; `pool_renumber.py` now
  writes through `dump_units` (its own serializer produced the same text).
* **tu_split_file.py.** `--append-to DEST [--last LAST]` moves the head of a TU to the END of the TU before it (`--prepend-to`
  moves the tail to the front of the TU after it); all the blocks merge two TUs (the file and its tus.json entry go).
  A moved unit that took the old prologue gets only the declarations its blocks name (decl_prune's closure, ~460 lines instead of
  ~870 for the sel_static_disp_c tail) and, with `build.ninja`, is compiled against the original in every region before anything
  is written. When every block left in the head file is `noprologue` (and none of its units is collapsed), its prologue is dead
  text and becomes `#include "types.h"`: the option/_prolog.c split of r640 gives the same file (1 line, 4 device markers gone).
* **Cut or renamed TUs and the baselines.** `--rename OLD:NEW[,NEW2]` (tumatch, tucensus, auditall; `tools/portable/_rekey.py`
  offline for every triage file) re-files the rows of OLD under the file that holds the function now, so a cut is not a LOST and a
  NEW. Checked on r640: 25/25 tumatch rows and 30/30 audit keys the round moved by hand are reproduced, none invented; the
  rows it cannot place are listed (AMBIG) or stay (module-level keys). `auditall.py --auto-rename` pairs the keys that differ only by
  their file when the function moved. A regional copy (toolkit.c / toolkit_regional.c: the function is a block of both) keeps its
  rows in OLD.
* **Integration.** `python3 tools/portable/integrate_patches.py [--list ORDER.txt] PATCH...` applies the patches in order
  (`--unidiff-zero` for the TU tools' patches, detected from the header), reports each conflict with the earlier patch that touched
  the file, and runs `gate.py --versions GFZE01,GFZP01` (configure, ninja, shasum, MWCC compare, lint, portcheck, tucensus,
  devices). `--check-only` dry-runs the whole list on a scratch copy of the touched files, `--rollback` reverses what it
  applied (`git apply -R`), `--reject` is opt-in. A zero-context patch applied twice is applied twice (it matches by line
  number): `--independent` (`tu_patch.py check`) is the proof that the set is independent.

### Import conversion and the five overlapped TUs (r640, 2026-12-07)

`tools/consolidate/rel_import_defs.py` is the bridge between the data imports and a hoisted TU. The importer's text (one
`__declspec(section ".data") ... __attribute__((aligned(8))) = ...;` per object, pragma wrapped, with the typed headers and
extern list of its whole unit) is not what MWCC lays out like the original, and the TU kept `fzgx_pool_init_*` / `_native_*`
unions of the same retail words instead. The tool rewrites each requested object to its plain definition (see the README
row), falls back to the retail bytes plus the `data:` attribute of symbols.txt when no importer unit exists (rodata float
tables of enemy_ctrl: `static const f32 lbl_1_rodata_5394[14]`), and `--check` is the fidelity proof of the conversion alone.
Measured on 120 random importer units of main_rel: 116 reproduce retail exactly (sections, offsets, sizes, bytes); the 4
others are a `.rodata` scalar pair MWCC reorders (a literal-pool entry: the TU regenerates it, `--skip` it), a `.bss`
pair whose retail gap is an `aligned(4)` pad (two TUs' objects), a hand-owned unit whose preprocessor trick renames the
object, and a rodata block ordered by first use. A float/double scalar in `.rodata` and a string pool struct are literals
the compile regenerates (get_line.c dropped them): the tool marks the scalars, `rel_hoist.py` says when one is surplus.
`rel_hoist_src.py` now takes the aggregate definitions from it (it printed "no definition-order spelling" before), leaves an
object the file already defines under its retail name where it is, and inserts the block before the first function block
(after the prologue's typedefs: `E3C38Vec`/`CpuPairs` were used before their typedef). get_line.c's pre-hoist text gives
the same object as before.

Measured state of the five TUs (GC/1.3.2 `-inline auto`, GFZE01), none hoistable yet:

* `enemy_ctrl.c`: units mix `-fp_contract off` (fn_1_C47B4) and no flag; the four others compile byte-identically with the
  MWCC flag `-fp_contract off` (unify the profile in units.json, no device). Blocked by the pool primer: retail `.rodata`
  holds four f64 literals no retail code reads (0.00390625, 1.2, 1.05, 1.025: statics of the original file inlined into
  fn_1_C4ABC and stripped by the link), 223 words of fn_1_C4ABC move without it, and the owner has not allowed an invented
  static function. Also `lbl_1_bss_7AC48` is `CpuSlot *` in the prologue and a pointer/count pair in fn_1_C3A0C (`memcard.h`
  declares `Obj_1_bss_7AC48`); the strings OVERTAKE..LAP at 0x3D138 lie before the tus.json `.data` window (0x3D230) of the TU
  and `memcard.h` counts their refs as memcard.c's: the first functions (fn_1_C3A0C..fn_1_C42F4) may belong to another TU.
* `motasglist_b.c`: the whole scaffolding is the load state of fn_1_442D8 (`lbl_1_bss_384C0..3DD30`, two `fzgx_pool_gap_`
  objects it does not touch). The headers type it as the structs of load.c (`LoadRun`, `LoadTable` one 0x5800 object where the
  scaffold has `LoadEntry[0x400]` and `LoadCommand[0x200]` as two), so defining the retail objects changes `load.h` /
  `load_state.h` for load.c and load_regional.c. Probe (fn_1_442D8's text, objects under their retail names, no primer):
  with `= 0` scalars all 13 scalars come first (definition order) and the 3 arrays after, with all scalars uninitialised the
  order is first use (`384D8, 3C4D8, 3DCD8, 3DCDC, 384C8, 384D0, 3DCE0, 384CC, 3DCE4 ...`): neither is retail's interleaving,
  which only the `fzgx_bss_layout` primer (an invented function) orders. rel_hoist's start (lowest exclusive symbol) is
  0x384CC, not the first defined object 0x384C0: it needs a `--start SEC=ADDR`.
* `phys.c`: 18 units (7 all-region, 11 USA), profile ok; 5 header types change (6 header lines: `lbl_1_data_3DC98`, `lbl_1_bss_7AE88`,
  `7AEB8`, `7B180`, `7B188`) and ~100 `fzgx_pool_*` objects stay manual. tus.json gives the TU `.data` from 0x3DDB4 while its
  exclusive objects start at 0x3DC98 (inside bg_for's window, whose fn_1_E1A00 unit owns 0x3DCE0..0x3DDA8): a window to recut first.
* `effect_car.c`: 18 USA units, one profile; 384 `fzgx_pool_table_*` + 192 `fzgx_pool_prime*` + 180 `_keep*` objects are literal
  pool stand-ins (they vanish only if the code's own literals reproduce `lbl_1_rodata_2D70`; the per-function pool maps are
  the reason they exist) and `fn_1_6C87C__fzgx_pool_dir_init`, `fn_1_6DD68__fzgx_pool_ofs_init`, `fn_1_6E62C__fzgx_pool_offset_init`
  are read by the code (real `static const` objects, no importer unit, 3 of them). The TU's exclusive `.bss` objects are
  `lbl_1_bss_6C878` (its own 0x60 bytes) and `lbl_1_bss_6F3A4` (`f32[30]`, 0x2B2C bytes further, inside the shared import
  `lbl_1_bss_6F318`): `rel_hoist.py` takes the lowest exclusive symbol as the start and one size, which cannot describe two
  windows, so it needs a `--start SEC=ADDR` (and, here, `6F3A4` stays an extern of another TU's `.bss`).
* `sel_static_disp_c.c`: fn_1_14E2DC..fn_1_14EA74 (11 functions) are GC/2.0 and differ under GC/1.3.2 (measured): one TU cannot
  carry two compilers. Needs those functions to match under 1.3.2 (`tuversion.py`) or a tus.json recut at 0x14E2DC.


### The `head` key in a hoist, `= 0` prefixes and interior views (r660)

Recipe for a retail run that the host builds as ONE object (`T obj __asm__("lbl_...")` plus `#define lbl_... (obj.member)`) and MWCC sees
as separate objects (the hoisted unit's own definitions), measured on `load.c`'s `LoadRun`:

1. `typedefs.json`: `"lbl_..._HEAD": {"head": {"tag": "T", "host": ["0"], "size": "0x...", "fields": {"0": "u32"}}}` (`host` lists the members
   every build keeps, the rest of the run exists under `__MWERKS__` only; `symbol_type` then declares `extern T lbl_..._HEAD;`). Drop the
   hand-written `typedef` and its `extern` from the hand-owned header, and the symbol's entry from `structs.SHARED_TYPE_HEADERS`.
2. `fzgx headers --module M --tu TU.c --only lbl_..._HEAD --write` inside `flock .fzgx/portable/headers.lock`: the typedef (guarded by
   `FZGX_TYPEDEF_T`) and the extern are written into the TU's generated header. A file that included only the hand header and used the
   symbol (a `noprologue` PAL/JP fragment of `*_regional.c`) must include the generated header too: `regcheck.py` says which (`undefined
   identifier`); `load_regional.c` `fn_1_45E98` was the one.
3. The host definition of the object stays in the hoisted unit (`T obj __asm__("lbl_...");` and one `#define` per retail name on a member,
   after the set-aside `#define lbl_... lbl_..._hdr` of the include block): the original text names the retail objects as scalars and
   arrays, so the host cannot define the run under the name of its head. `head` removes the hand-owned struct and its `#ifdef __MWERKS__`
   padding, not the host definition.

`rel_bss_order.py` tries, before any placeholder, the spelling that costs no device: MWCC puts a zero initialised scalar before every
uninitialised object, in definition order, so when retail's FIRST objects are scalars it keeps `= 0` on the first K scalars of retail
order and removes it from the other ones (smallest K whose object has retail's `.bss` order; `--no-zero-prefix` switches it off).
It cannot move an aggregate or an object in the middle of retail's order. Probe on `camera_c.c` (r660; a stand-in TU with placeholder types whose functions touch the objects in the TEXT order of the file, to be
confirmed by `rel_bss_order.py` on the hoisted text, since `-inline auto` can change the IR order): the first uses in the file are
`camera_state, 103C, 1040, 1044, flag_0, flag_1, 1014, 104C, 1010, 108C, 10C0, 10D8`, retail has `1010, 1014, 1015, camera_state, 103C, ...`;
`f32 lbl_1_bss_1010 = 0.0f; u8 lbl_1_bss_1014 = 0; u8 lbl_1_bss_1015 = 0;` (the byte at 0x1015 is a real, unnamed object the code
writes; 0x1016..0x1017 and 0x104A..0x104B are alignment padding) and every other object uninitialised gives retail's 13 offsets in the probe, no
placeholder. The device total does not change (camera_c.c holds no marker).

`camera_c.c` state (r660, not hoisted): the `.bss` order does not look like the obstacle (probe above). What remains: the 30 functions view
`camera_state` and `lbl_1_bss_10D8` through 8 different local struct types (`CamKey`, `B870Camera`, `BD54Camera`, `CameraPreset`,
`C3B8CamKey`, `C770CamKey`...) that need one real `CameraState`/`CameraParameters` (field types `f32` for `Vec3`, `s16` roll) in
`typedefs.json` and the bodies rewritten against it; `.data` holds `lbl_1_data_4068` (`u16 0xF000`, two bytes of menu state) and the
format strings of `fn_1_C10C`/`fn_1_CC5C` (about 30 Shift-JIS and ASCII strings that must become literals in first-use order:
`rel_pool_literals --strings` handles `.rodata` only); `.rodata` window 0x498..0x4E0: with the scaffolding retired the whole-file compile has no literal for the retail words at
0x4A0..0x4A8 (`3f000000 00000000`) and 0x4B4 (`00000000`) (`rel_pool_literals.py --check`). The 14 units mix `matching_for` (8 GFZE01-only, 6 all
regions): the PAL/JP ones become fragments of `camera_regional.c`.

`operation.c` measured state (r660): `rel_hoist_src.py --check` stops at 82 unsupported scaffolding names (`fzgx_pool_table*`,
`fzgx_pool_data_lbl_8_data_7E50*`, `fzgx_pool_lbl_8_bss_3D0_gap_*`, `fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_*` views), 5 `.bss` aggregates, 160 data objects
typed `u8[]` from a view and the 2,498 scaffolding mentions of 50 functions. The data frontier: `title.c` defines `lbl_8_data_7E50` and
`7E54` (title.c:10285, 10291; the unit `title/_prolog.c` owns `.data 0..0x7E60`) and `operation.c` only views them, while tus.json starts the
`operation.c` window at 0x8AD4 and its first own object is `lbl_8_data_7E60` (title.c names no object of 0x7E60..0x8AD4, checked): keep `lbl_8_data_7E50`/`7E54` as `extern` (title.c defines them; `rel_hoist_src.py --extern-sym lbl_8_data_7E50,lbl_8_data_7E54` keeps them out, found in r700) and recut the
window at 0x7E60 before counting the data imports.

### screen_effect_b: hoist of a TU with many pool-order constraints (r690, 2026-12-08)

- Code between a `fzgx:end` and the next `fzgx:begin` (or after the last block) was thrown away by `tufile.parse`/`render`: a hoist measured through
  `tutrial.compile_tu` (`rel_hoist`, `rel_pool_*`, `rel_bss_order`) compiled a text without it while `tumatch`, `tucensus` and `tu-check` compile the
  file as it is (a probe on `alloc.c` with `char probe_lost[7] = "abcdef";` after the last block: `.data` 575 B through the render path, 583 B in the
  file), which is how the two never-read strings `"FC"` and `"ROAD_MDL_NOCOLI"` hid 0x15 `.data` bytes from every measurement of r680. Since r700 the
  code stays on the block it follows (`Block.after`, emitted by `TuFile.render`, ignored by the per-block units: their MWCC bytes are unchanged) and
  `tufile.trailers_note` says so in `tumatch`, `tucensus`, `tu-check` and `rel_hoist`. It also was a data loss: `background.c` (111 lines of host
  `_Static_assert`s after its last block) would have lost them on the next `submit`.
- A hoist removes the import units: every retail symbol of their ranges that code outside the TU reads, or that the object only
  declares, must be defined by the TU under its retail name (MWCC) and by the port (GCC). Check the undefined symbols of the GCC object
  against the range symbols and the globals of the MWCC object. A host-only object that a removed unit defined (`ScreenFadeState
  screen_fade`, with its `CHECK_OFFSET`/`CHECK_SIZE`) moves into the `#else` branch of the hoisted TU.
- Regional fragment: drop from the end of the prologue the devices no regional block uses (`SEB_STR_*`), then the `decl_prune` closure
  and the empty `#ifdef`s; the proof is `regcheck.py` (PAL/JP, HEAD against the copy). `rel_hoist` already writes the `collapsed` record.
- MWCC creates a function's local aggregate images and float literals when it parses and generates that function: a plain `static` helper
  defined above its caller (`-inline auto` expands it, the out-of-line copy is stripped by `strip_allow.txt`) moves its images earlier, which
  is how retail's pool order is reproduced without `#pragma auto_inline on`. Reading the retail order tells where the original defined it.
- `#pragma opt_propagation off` leaks to the rest of the TU until a `reset`; in a hoisted TU that is the cause of `fdivs`/`fmr` residuals
  in functions far below the one that set it.
- An object the retail code reaches through a base register but that the TU defines larger than its real extent (`lbl_1_bss_6D600` as 0x20
  bytes read up to 0x19C through a view) makes MWCC lose the independence of the accesses (`lha` after `stw`, `addi r3,r30,0; lbz 1(r3)`):
  split it into the separate retail objects and name them in the code.
- `rel_bss_order.py` announces a drop but its generated placeholder leaves objects displaced when the arrays count as initialised; write the
  placeholder by hand and check the offsets against retail.

### The hoist check: one command on a work copy (r700)

`tools/portable/mkworkcopy.sh DIR` makes the private copy the measuring tools need (a `git clone` of HEAD, links to `build/compilers`, `binutils`,
`tools` and `orig`, a copy of `build/GFZE01` and of its `objdiff.json`, `.fzgx` indexes and the MWCC baseline, the link to the port; about 450 MB,
15-20 s) and writes `.fzgx/workcopy`. In it:

    python3 tools/consolidate/rel_hoist_check.py rel/MODULE/TU.c --text HOIST.c [--force] [--prune-regional] [--no-verify] [--out DIR]

1. the text (code between blocks is reported, `fzgx:` markers balanced); 2. `tumatch` of the text as ONE object against HEAD's units; 3. the strict
plan of `rel_hoist.py --text` (with `--force`, an incomplete text is planned on retail extents: the refusals print as `FORCED:` and the patch is a
measurement aid, `--apply` is refused) and, per retail range of the plan, the object size, the differing words of `.rodata`/`.data` (relocated words
masked), the `.text` functions of another size and the link-stripped helpers; 4. every retail symbol of those ranges that code outside the TU reads
(or that the object only declares) against the globals of the MWCC object and against the undefined symbols of the port's GCC object
(`gccone.sh --undefined`), plus the definitions the dropped import units kept for the host (non-MWCC branches) that the text no longer defines (the
`ScreenFadeState screen_fade` of r690); 5. `rel_hoist.py --text --symbols --patch` and `tu_patch.py check`; 6. the patch applied, then regcheck of
the regional fragment, gccone of the TU and the fragment, the device count (working tree before and after), lint and `auditall --files`, then
reverted. `src/<TU>` is rewritten during steps 2 and 6 and always put back. `--base DIR` replaces HEAD as the pristine state when the copy is not at a
clean HEAD. Proof on the r690 pre-hoist state with the delivered text: the strict plan accepts it, the patch reproduces `units.json`, `splits.txt`,
`symbols.txt` (including `lbl_1_bss_6D600 ... data:byte`), `strip_allow.txt`, `regional_fragments.json`, the data-import records and
`screen_effect_b_regional.c` of d4d8ded7 byte for byte (`--prune-regional` also drops the device macros no regional block names: `SEB_STR_*`), regcheck
4 objects 0 difference, gccone OK, lint 0.

`rel_bss_order.py` now reads the declarator's own `=` (an array size was taken for an initialiser, so every array was
"initialised" and the generated placeholder left six objects displaced) and reports `offsets in the compiled object: N of M equal retail's` besides the
order; exit 1 when an offset differs. `Project.objdiff_units` reads `build/<V>/objdiff.json`: the root `objdiff.json` is the text of the LAST
`configure.py --version`, and a gate that stopped on GFZP01 leaves 939 of 4410 units (tumatch: TypeError / `nocompile` for the GFZE01-only ones);
`tumatch` and `tucensus` now stop with the missing unit's name instead.


### spline_d / spline_e and the windows of r700 (2026-12-08)

- A TU whose `.rodata` shows the same conversion constant twice is two translation units. Retail pools 2^52 twice in the spline code (0x6E30 for `fn_1_F75D8`, 0x7478 for `fn_1_FA1D8`) and MWCC pools it once per TU; the only other main_rel TU that repeats a conversion constant is `sel_static_disp_c.c`. So `spline_d.c` is recut at `fn_1_FA1D8` into `spline_e.c` (11 functions, 0xFA1D8..0xFA6C0, USA only), and `spline_e.c` is hoisted. Check: scan retail `.rodata` for `4330000000000000` / `4330000080000000` and list the TUs that read each copy.
- After the recut: `rel_hoist_src.py --extern --static-helpers --check`, `rel_import_defs.py --range .data:LO-HI --check`, then replace by hand what the importer's header struct hides: a retail string in front of a pointer table is a separate object, and a `char *` table over string objects of `.data` is a table of literals.
- Verification beyond `rel_hoist`: compare the whole-TU object with retail instruction by instruction (relocated fields masked, section-relative targets resolved with the retail range starts). That is what showed that `rel_hoist` strict accepted the single-TU `spline_d` plan whose link would have read the 2^52 constant at 0x6E30 instead of 0x7478 (the final `.rodata` range shrinks to the object's, the tail stays in the import unit). Hardened in r710: `rel_hoist.pool_escapes` refuses (and `diagnose` lists) a plan where a removed unit's `pool` table (`@N` -> retail `.rodata` symbol) names a symbol outside the final range while the object pools a literal of the same bytes inside it; the single-TU `spline_d` plan now stops with `fn_1_FA1D8.c: pool `@39` -> lbl_1_rodata_7478 ... the object pools the same constant at 0x6e30`, and the delivered hoists (camera_c, screen_effect_b, load, driver, get_line, toolkit, spline_e) report no escape.
- A hoisted unit built for E only next to units that also build PAL/JP costs one copy of each of their marked devices in `<tu>_regional.c`: `spline_d.c` would go 835 -> 848, so its hoist is held (ready: `spline_d_hoisted_HELD`, owner decision needed).
- `tus.json` windows by proof, no byte moved: `title.c` ends its `.data` at 0x7E60 and `operation.c` starts there (158 objects read only by operation.c); `phys.c` ends at 0x3E358 and `ghost.c` starts there; `toolkit.c` [0x3618, 0x3D50] and `toolkit_b.c` [0x3D50, 0x4BB4]. `tools/seeds/debug_strings.py --write` is a seed generator: since r710 it refuses (exit 2, nothing written) to overwrite a `tus.json` that differs from its output (recuts, hand-set windows) and `--force` keeps only the `.data` windows of the TUs it knows.
- bg_for.c and phys.c are ONE retail TU (one `.rodata` pool 0x6750..0x6B30, eight constants read by both, `fn_1_E1A00`'s jump table in phys's `.data`); the retail TU "bg_for.c" is the group `bg_san_d` (`fn_1_DCBF4` asserts with the string `"bg_for.c"`, 0x3DC78, which only it reads) and the merged TU is "phys.c". The merge was first tried with 131 MWCC errors (`fn_1_DD890`, `fn_1_9E14C`, `E3C38Vec`, `lbl_1_rodata_6780`); after the reconciliation of the local types and the pool declaration (`FZGX_POOL_6780_DECLARED`) it compiles, and the owner applied it on 2026-12-08: `bg_for.c` no longer exists, its functions are in `phys.c` (`bg_for_regional.c` keeps the PAL/JP fragments). Cost: `tumatch` 4,005 -> 4,004 (`fn_1_E252C`, triaged `pool-primer-order`).
- mpv_umc.c: the 0x28 bytes `rel_diag` reports missing are the asm unit `fn_12_12564` in the middle of the TU: no hoist (asm). sfd_mpv.c: refused, the `.bss` placeholder would raise the total 835 -> 836 (retail order 96A0, 96A4, 96E4, 96EC, 9710 is the reverse of first use). Lead: one 0x70-byte object. cloth.c: `fn_1_1030D4` reads the first three literals of bg_common's pool (78D0..78D8) and belongs to `bg_common.c`.

### operation, toolkit_b, mpv_umc and the cloth/bg_common `.data` window (r720, 2026-12-09)

Three hoists were measured, none delivered; the window of `cloth.c` was proved and applied.

- **operation.c (held).** Hoist removes 0 devices (the scaffold is unmarked: 2,048 `__fzgx_obj_`/`__fzgx_offset_` mentions, 445 `fzgx_pool_*`,
  754 `FZGX_OWNER`); best case 794 -> 794 (793 if the `C9A8_STR` marker falls). Regional copy of the `FN_1_9E14C` group costs +5 with the old
  `rel_hoist` (the group is written on two lines and sits in the blocks, not in the prologue) and 0 with `drop_unused_devices_everywhere`
  (applied). The `.bss` placeholder is not measured: probably +1 (`3CC` is first used after `544`, retail has it between `2C0` and `3D0`).
  The `title.c` / `operation.c` cut of r700 is wrong: `fn_8_663C` passes `"operation.c"` (0x8AD4) to the allocator and addresses `.bss` base `2A8`
  and `.data` base `7E50` as section bases (the anchor missed it because the access is `7E50 + off`), so the `.data` window of operation starts
  at 0x7E50, not 0x7E60 (`NON` at 7E50 and `MASTER RECV` at 7E54 are its first objects); `fn_8_5C54` and `fn_8_5FD4` address `2AC`/`2B0` object by
  object (externs) and stay in `title.c`. Start of operation.c to decide among 0x6558, 0x6594 and 0x663C (7, 3 or 2 tumatch rows move, 2 `leakpair`
  audit keys of `fn_8_663C`); a recut touches `title.c`, `title/_prolog.c` and `tus.json`. The pool of operation is [0x160, <0x360[, not the
  0x190..0x340 window of `rel_pool_literals`. `rel_hoist_src` defects: `lbl_1_` prefix in module title, `2C0` emitted as `u8[0xC]` (retail 0x10C), `3D0`
  as `s32` (retail 0x170), 82 unsupported scaffold names, 7 header types to fix (`2A8 2AC 2B0 2C0 3CC 3D0 550`). `rel_diag` files `C9A8_STR` as
  `other` (its `RE_STRBASE` only accepts parameters named `base`/`off`).
- **toolkit_b.c (held).** One retail TU (the three doubles of the window occur once). With the primers and the 284 unreferenced tables removed, 269
  of 276 `.rodata` entries sit in retail order; 174 retail bytes in 11 gaps have no compiled literal (the first, 0x768..0x77B: `0.7f` and four colour
  words read by no code, created before every literal of `fn_3_1C278`), 7 entries are created in another order. 14 functions read the pool through
  views and macros (`FN_3_273F4_POOL`, `TOOLKIT_B_POOL768`, `FN_3_268D0_POOL`, `RF`/`RW`/`PW`); `fn_3_21300` has `.data` pool views; 102 `.data`
  definitions and 3 header types are missing; `fn_3_29508`, `29C94`, `2AAF4` and `2B268` differ by register allocation. Devices: 4 in the TU; regional
  fragment for `fn_3_1F81C` (E+J) and `fn_3_28378` (all) costs 0 with `--prune-regional`, +3 without; `TB_*` (`fn_3_2BFB4`) might fall (-1,
  untested); net estimate -1..+2. Tool defects: `rel_pool_literals --retire` converts 1 read of 76 (macro-expanded sites print `lines [0]`),
  `rel_hoist_src` drops scaffold tables the code still references, `rel_diag` does not see devices written in macros.
- **mpv_umc.c (hoisted, owner go 2026-12-09: asm function in `src/`).** An asm unit cannot stay next to a hoisted TU: `fn_12_12564` opens a 0x28-byte hole in the
  only `.text` (`rel_hoist` strict: ".text ranges of the units are not contiguous"). The tested way is to make it an `asm` function of the TU
  (precedents `fn_1_892CC` in `car.c`, `fn_1_9DFB8` in `background_b.c`; `.s` removed, `original_assembly.json` entry, the port keeps its C
  `fzgx_platform_set_gqr`): 0 marker, devices 794 -> 794, the object's `.text` has 0 differing word against retail, the 13 other functions are
  instruction- and relocation-identical. Evidence it is not C: `gqr_put5(0x3F073F04)` compiles to `lis; addi`, never `li; oris`, and `__mtspr(917, x)`
  is an external call. The owner approved it (asm in `src/`, ASM_POLICY section 2). The same road is open for `fn_12_52E8` (dct_fsri.c),
  `fn_12_D0B8` (mpv_lib.c), `fn_12_33664`/`fn_12_33698` (uty_ppc.c), `fn_12_3CB74`/`fn_12_3D144` (cftyp422_ppc.c), each with its own evidence.
  `rel_hoist_check` refuses a hoist that needs a config preparation ("patch not independent of the pristine tree"): checked by hand.
  Applied after the owner's go ("go mpv_umc"): `fn_12_12564` is an `asm` function of `mpv_umc.c` (`#ifdef __MWERKS__` asm body, the port keeps its
  C `fzgx_platform_set_gqr`), `src/rel/movie_module/fn_12_12564.s` is deleted, `config/original_assembly.json` has the reviewed span, the three units
  of the TU (`fn_12_112D4`, `fn_12_12564`, `fn_12_1258C`) are one split `rel/movie_module/mpv_umc.c` (0x112D4..0x126B0). Gate: devices 794 -> 794,
  mwcc 4,371 -> 4,370 units with 4,369 common objects and 0 differing, 16/16 on GFZE01 and GFZP01. `tumatch`: the TU leaves the census (148 -> 147 TU,
  4,004 / 4,322 -> 3,991 / 4,309: its 13 functions all matched), no dead triage entry; the baseline keeps its 13 rows (as for every hoisted TU).
- **cloth.c / bg_common.c `.data` window: proved, applied.** A TU addresses its `.data` objects and literals from `...data.0` (the start of its own
  section), so a function that loads `lbl_1_data_X` and then reads `r + 0xFC`, `r + 0x1C4` (its `__FILE__` string) proves that X is the start of that
  TU's `.data`: `fn_1_10688C` loads `lbl_1_data_3F188` and reaches `"bg_common.c"` at 0x3F34C, the hoisted `cloth` object ends at 0x3F188. The window
  of `cloth.c` is [0x3EFB8, 0x3F188] and `bg_common.c` starts there (both `tus.json`). `fn_1_102FD0` reading `lbl_1_data_3F244` by name is an ordinary
  external reference to a bg_common global, not a proof of ownership. Lead (not measured): the seven functions 102FD0..1030A4 are `bg_common.c`
  (they register `fn_1_106DB4` with the table at 3F244). The declarations of the five objects stay in `cloth.h` until they are moved to
  `bg_common.h` (`fzgx headers --tu` is noisy, `--only` moves nothing between headers): the window is inert until then.

### title.c / operation.c recut, cloth/bg_common data ownership, movie_module asm units, toolkit_b (r730, 2026-12-09)

- **title.c / operation.c recut at `fn_8_5C54` (applied).** The cut of r700 (0x67F8) and the three candidates of r720 (0x6558, 0x6594, 0x663C) were wrong or
  unproved. Proved: `fn_8_663C` is operation.c (it addresses `.bss` from `...bss.0` = 0x2A8, `.data` from 0x7E50, and `"operation.c"` is `7E50 + 0xC84`),
  so the `.data` window of operation.c starts at 0x7E50 (the `NON`/`MASTER RECV` block is duplicated: 0x0 for title, 0x7E50 for operation). `fn_8_5B44`
  (title) reads `lbl_8_data_0` as its base. Strong: `fn_8_5C4C`/`5C50` are the last two entries of title's state table (`.data` 0x318). Best supported, NOT
  proved: `fn_8_5C54` and `fn_8_5FD4` are operation.c (their only callers are operation functions `8E00`, `988C`, `8C48`; the buffer they read (2B0/2AC) is
  allocated and freed with `"operation.c"` in `68F4`/`69D8`; they install `6594`/`67B0`, twins of `663C`/`67F8`; MWCC's first-use `.bss` order needs one
  `= 0` scalar (2A8) for a start at 5C54 against three (2A8, 2AC, 2B0) for a start at 6558/6594/663C, a model measured by a probe, not a proof). r720's
  argument "5C54/5FD4 address 2AC/2B0 object by object, so they are externs" is wrong: MWCC addresses 2 objects of its own TU by name and 3 or more
  through `...bss.0`. The 2^52 constants duplicated in title's `.rodata` (0x90/0x98 and 0x188) confirm two TUs but do not place the cut.
  Recut: `title.c` ends at `fn_8_5C50` (`.text` 0x82C..0x5C54, `.data` 0..0x7E50), operation.c starts at `fn_8_5C54` (unit `rel/title/operation/fn_8_5C54.c`,
  9 functions, 0x5C54..0x67F8, GFZE01 only, `-fp_contract off` like its 30 neighbours); `lbl_8_data_7E50`/`7E54` leave title.c for the data unit
  `rel/title/data/lbl_8_data_7E50.c`. The `fn_1_3EB78` device moves with its caller (title 7 -> 6 markers, operation 5 -> 6, total 794). Measured: the 53
  functions of the old title unit are byte- and relocation-identical (44 in title, 9 in operation); unitcheck 41 units, 3 differ (the new text and data units,
  `title/_prolog.o`, by design); the 10 PAL/JP objects of the all-region units equal; tucensus 5/5; tumatch 0 lost. Hoist of operation.c: still held (no hoisted
  text exists, `rel_diag` removable <= 0, and the `.bss` tail 3CC/3D0/540/544/550/554/555 is out of first-use order for every cut, so a placeholder (+1) would
  remove nothing); title.c: removable <= 1, 7 blockers (scaffold, pool, views, headertype, strings, window `lbl_8_data_318`, foreign).
- **cloth.c / bg_common.c `.data`: ownership moved (applied).** The five objects the cut at 0x3F188 gives to `bg_common.c` (`lbl_1_data_3F188`, `3F244`,
  `3F284`, `3F28C`, `3F2EC`) are declared in `bg_common.h`, generated by `fzgx headers --tu bg_common.c --move-from cloth.c --only ...` (new option,
  `structs.move_symbols`); `cloth.h` keeps `3F17C`; `cloth.c` includes `bg_common.h` for `lbl_1_data_3F244` (only `fn_1_102FD0` reads it). The same cut had
  left `tus.json` with `bg_common.c` [0x3F188, 0x3F510] and `get_line.c` [0x3F510, 0x3F510] while `splits.txt` gives `get_line.c` `.data 0x3F428..0x3F510`
  (the jump table 3F408..3F428 closes bg_common): GFZE01 windows are now [0x3F188, 0x3F428) and [0x3F428, 0x3F510) (set from `splits.txt`; `debug_strings.py
  --write` would not know them); GFZP01's `tus.json` is a coarse map left for another lot. Open lead: the seven functions 102FD0..1030A4 are probably
  bg_common.c (they call only bg_common code and reset its state) but nothing in the bytes decides (no literal, no static, relocations do not tell a global of
  another TU from the TU's own): no recut. The +1 of cloth.c is its non-const `.rodata` zero vectors and does not depend on this; the bg_common.c hoist stays net
  <= +1 (removable 0, regional +1, 4 blockers).
- **movie_module asm units (r730).** `mpv_lib.c` is hoisted without `fn_12_D0B8` (config only, applied): the `-O4,s` flag of the `fn_12_CF2C` unit was redundant
  with the blocks' `#pragma optimize_for_size`, the strict plan accepts `.text` 0xCAB4..0xD0B8, the 8 functions have 0 differing words, devices 794, units 2 -> 1;
  `fn_12_D0B8` is NOT whole-function asm (compiler frame `stwu`, `stmw r27`, calls, unrolled loops, around an inline `mfspr r0, 920` block that a C probe reproduces)
  and stays a `.s` unit at the TU's edge until its `.bss` window (4E78, 527C, 5280, 528C) is cut and a C match exists (29 of 221 words differ in the probe).
  `fn_12_3CB74`/`3D144` (cftyp422_ppc.c) are likewise compiler frames and loops (`stfd`+`psq_st`, `stmw r15`, `srawi/addze`, spills) around inline GQR4 code: not
  migrated as asm; the TU is not hoistable (`MWSST_StartSj.c` crosses the mwsfdsst/cftyp422 cut at 0x3BEF0, `fzgx_pool_*` scaffolding, `.bss` window 1CC80). Applied
  after the owner's go ("go integre le reste", 2026-12-09), with the defaults of the preparation: `uty_ppc.c` (new TU file from `fn_12_336CC.c`;
  `fn_12_33664`/`33698` as `asm` functions or one inline `asm` block over register variables, the same bytes; membership of `fn_12_336CC` is "inferred" in
  `tus.json`; 3 units -> 1, `.text` 0x33664..0x3379C, 0 differing words, devices 794; `fn_12_336CC` stays in the TU, its membership remains "inferred") and `dct_fsri.c` (`fn_12_52E8` as an `asm` function, the data unit `lbl_12_rodata_4E8` cut at 0x610/0x668,
  `lbl_12_rodata_610[8]` defined in the TU; 4 units -> 2, devices 794, 9/9 functions identical word by word, hoisted with the tu_base compiler GC/2.7; the gate sees `lbl_12_rodata_4E8.o` as the one differing object: the data unit was cut; `state/dataimports/{GFZE01,hand_owned}.json` follow). Both have an `original_assembly.json` entry (A3).
- **toolkit_b.c (customize, 41 functions): measured, still held.** The "269 of 276" of r720 counted the ~90 `fzgx_*prime*` functions of `.fzgxpool` that its
  purge left in; clean base: 283 entries, 277 in order, 11 gaps. They close without a device by a helper `fn_3_1C278_lead` and four unread image locals in
  `fn_3_1C278`, `SET_COLOR` of `fn_3_1D338` in direct expressions, dead `Vec` locals in `fn_3_20B3C`/`fn_3_21300`, block-scope `Rgba` locals in `fn_3_273F4`,
  a helper `fn_3_2AAF4_scale`. The register-allocation drift (29508, 29C94, 2AAF4, 2B268) has one cause: the `#pragma opt_propagation off` of `fn_3_28EBC` has no
  `reset` (HEAD, ~line 4752); the reset is neutral per unit (34 units, 0 differ) and needed once the TU is one object. As one object: 36/41 functions at 100 % (12/41
  before). Held because: the dead zero word 0xE10 needs an unreferenced `static const` (a marked device, +1); the `TB_*` spelling is not proved neutral (fn_3_2BFB4);
  `lbl_3_bss_A248C` must be retyped in the shared `toolkit.h` (`typedefs.json`, then every includer rechecked); fn_3_21300/2C290/2C73C/2BFB4 need the TU's own
  `.data` definitions (102 objects); fn_3_29508 needs an `s16` prototype before the definition (a marked device). Projection 794 -> 794 with one more marker: not
  deliverable. After a future hoist the 4 `toolkit_b.c` entries of `tumatch_triage.json` are dead (`tumatch.py --prune-triage`). Tool: `rel_pool_literals` now
  accepts call sites of macros whose body is `(p)->m` (63 of 76 pool reads converted instead of 1; mutation test; emb_memcard_b +2, emb_paste_editor +1).
- **M-149 (port, console crash at 08f383034).** Car type 50 is a custom machine: `fn_1_3F5F8` guards its preload with `car <= 40`, `fn_1_34E08` does not for the
  player's slot, so retail reads entry 50 of the 41-entry name table at a 4-byte stride, which is entry 9 of the next table (a code address), and copies garbage
  that names no archive; on the host the neighbour is the string `"fats"`, which strcpy dereferences. Host-only helper `fzgx_car_name` in `car.c` (`#ifndef
  __MWERKS__`; an empty name gives `_p.arc.lz`, not found either) used by `fn_1_7F518` and `fn_1_7F58C`; the MWCC branch is unchanged. Hypothesis, not measured:
  retail copies instruction bytes into the 32-byte `name` buffer, which may overflow depending on where the first NUL falls. Not run on the console.

### Config-only hoists of one-unit TUs (r740, lot 3, 2026-12-09)

- Census (`rel_diag --measure` + `rel_hoist_check --no-verify` on a work copy, 145 block TUs not hoisted): 73 TUs (1,645 functions, every one matching at TU level) have a strict hoist plan
  that is CONFIG ONLY: the unit already owns `.text/.rodata/.data/.bss` as one `collapsed` unit (`rel/<m>/<tu>/<first fn>.c`), the hoist renames its source to `rel/<m>/<tu>.c`
  (3 hunks: `splits.txt`, two in `units.json`: `source`, `tu` -> `collapsed`). 72 are refused: 38 scaffold (`__fzgx_obj_`/`fzgx_pool_*` left in the object), 7 regional pool
  bindings, 5 two compiler profiles, 3 no plan (interview.c 147 k lines timeout, background_b.c, sel_b.c), 19 a range/alignment/section refusal (alloc, alloc_b, car, game_b,
  motasglist, motasglist_b, ord_tbl, ranking_b, sprite, stcoli, sfd_adxt, sfd_tim, mwsfdfrm, mwsfdply, pilotpoint, replay_mode, story_mode, bg_san_d, background_c).
- Proof stronger than `rel_hoist` strict (r700 lesson): the hoisted unit compiled as built by `unitcheck` (MWCC, GFZE01) has, section by section, the same bytes (`.text .rodata .data .sdata... .rela*`; `.bss` by size), the same symbols (name, value, size, info, section: FILE entries
  left out) and the same `.comment` as the baseline object of the collapsed unit it replaces, for 73 of 73 (`elfsame.py` does not compare the string tables, `.symtab`
  as bytes, `.mwcats.text` or `.line`; GFZE01 only: PAL/JP are proved by the integrator's GFZP01 link and, for fragments, `regcheck`); and, against the RETAIL split object, function by function (`objcmp.py`, relocations resolved to retail addresses): effect.c 190 functions / 1,631 text relocations,
  `.rodata` 263 words, `.data` 1,156 words and 345 relocations, 0 difference; accessory.c 101 / 2,631, `.data` 1,069 words + 313 relocations, 0; font.c 76 / 610, `.rodata` 685
  relocations, `.data` 424, 0 (the object keeps the five stripped helpers, `strip_allow.txt`).
- Applied in r740: `main_rel/effect.c` (190 functions, 34 devices in the file, USA only), `main_rel/accessory.c` (101 functions, 4 devices, USA only) and `main_rel/font.c` (76 functions, 9 PAL/JP fragment objects, regcheck 0 difference), the font hoist WITHOUT the owner decision below: devices 794 -> 794 (a
  hoist of a TU whose scaffolding is already gone removes nothing: `rel_diag`'s "removable" is an upper bound that does not apply here), `tuboundary --tu` 0 hit, gccone OK, lint 0,
  auditall --files 0 new. 
- Known: `tus.json` windows of `avline.c` [0x1c68c, 0x1d62c] and `effect.c` [0x1d62c, 0x1d8a8] disagree with `splits.txt` (avline `.data` 0x1c670..0x1c698, effect 0x1c698..0x1d8a8):
  the six objects 0x1c698..0x1d62c are read only by effect.c. The hoist follows `splits.txt` (unchanged by it); the `tus.json` fix is a separate lot (diagnostic metadata).
- Census: `tucensus` 145 -> 142 TU (effect, accessory, font); their rows stay in the baselines as for the other hoisted TUs.
- Not applied: the other 70 strict plans (`all/*.patch`; no step 6 of `rel_hoist_check`, no GFZP01 compile of the 38 E+J+P TUs) and the font.c owner decision (the two dead statics `get_tex_id` and `font_test` are
  original code that the link strips, 794 -> 792 if their markers become plain comments; retail `.data` holds their strings and no retail code references them).

### cloth.c / bg_common.c recut at fn_1_102FD0 (r740, lot 4, 2026-12-09)

`fn_1_102FD0 .. fn_1_1030A4` (seven functions, `.text` 0x102FD0..0x1030D4) leave cloth.c and head bg_common.c. Grade of evidence: call-graph closure and data ownership, not bytes (like the title/operation recut of r730):
the ten cloth.c functions neither call them nor touch an object of bg_common; the seven touch no object of cloth.c; the six bg_common functions they call have no other caller; `lbl_1_data_3F244` (`ClothPartRule[8]`), in
bg_common's `.data` window, is read only by `fn_1_102FD0`; `fn_1_103090`/`fn_1_1030A4` are the ctor/dtor of `LightClothEntry` with `fn_1_1030D4`/`fn_1_103264` and the same four callers. Measured on the old cloth.o against the two new objects:
head `.text` 0x1B1C B and 183 relocations, tail 0x104 B and 17 relocations, `.rodata` 0xD4 and `.data` 0x1CC identical. The gate needs `--accept` (cloth.o shrinks, one unit is new, no function byte changes). Replay: `lot4_truth/recut_cloth_bg_common.py`
(tus.json, splits.txt, units.json, both sources, two dataimports citations), then `_rekey.py --rename rel/main_rel/cloth.c:rel/main_rel/bg_common.c --write` (19 fn keys). `fn_12_336CC` stays in uty_ppc.c: inferred, the evidence leans to mwsfdfrm.c
(a twin of `fn_12_3379C`, same four callees; the flag `-use_lmw_stmw on` it needs does not separate the two). `GFZP01` `tus.json` is an unmaintained snapshot in E coordinates, no tool reads it.


### Config-only hoists (no source change), the other 70 (r760, lot 5, 2026-12-10)

- What: the 70 strict plans of r740 that were not applied (effect, accessory, font went in r740). Each is the same three-hunk config edit (the three integrated in r740 needed nothing more: `83efa46a` touches for them only `splits.txt` and `units.json`, no `tus.json`, ledger or baseline) (`splits.txt` header, `units.json` `source`,
  `tu` -> `collapsed`; 13 of them also carry the plan's range hunk: ten `.bss align:8 -> align:32` (`car_colchg`, `avline`, `burner`, `enemy_ctrl_b`, `game`, `mdlload`, `memcard`, `rob`,
  `option/name_entry`, `story_mode_b`) and four extents (`sfd_ply` `.data` end +4, `mdlload` `.rodata` end +4, `option/_prolog_c` `.bss` end +4, `emb_memcard` `.bss` end 0x7EDC0 -> 0x7EDA4); `option/name_entry`
  adds one blank line at the end of `option/splits.txt`; two units keep no `collapsed` key: `avline`, `som`). The patches of r740 are line-numbered and moved with the tree: they are now replayed by
  `hoist_lots.py`, which locates every edit by CONTENT inside the block of the unit (found by its `"source"` line), checks the preconditions, is idempotent and never re-serialises `units.json`
  (`--lots 1,2,...`, `--tus`, `--skip`, `--check`). Its result is byte for byte the result of the 70 r740 patches applied to HEAD (diff of the two trees: empty).
- Measured on one work copy, 10 cumulative lots (each lot = everything before it + its TUs; `configure.py` + `ninja build/GFZE01/ok` + `build/GFZP01/ok` after every lot): **GFZE01 `16 files OK` after
  each of the 10 lots; GFZP01 `16 files OK` after every lot that changes its graph (lots 1, 2, 3, 7, 9, 10: the 36 E+J+P TUs and `memcard`), `ninja: no work to do` after the E-only lots 4, 5, 6, 8 (the
  graph of the P build does not read their units); `mwcc_objs.py compare` against the HEAD objects: `differing 0` on every common object (4,359 ... 4,302), and the only objects absent from one side are
  exactly the renamed units (`<tu>/<first fn>.o` -> `<tu>.o`: 13, 22, 32, 40, 47, 51, 58, 65, 66, 70, checked against the plan's old and new names); every one of the 70 pairs is `elfsame.py` identical
  (sections `.text .rodata .data .sdata... .rela*` byte for byte, `.bss` size, symbols name/value/size/info/section, `.comment`); devices `grep` 794 after each lot.** Lot 9 was first measured in an
  output directory that still held the objects of the previous pass (4,376 objects "after"): the numbers above are from a fresh directory.
- Step 6 of `rel_hoist_check.py` on the pristine tree for ALL 70 TUs (about 9 s each): strict plan accepted, `devices: 794 -> 794`, `gccone` OK, `gccone --warn` no new line, lint 0, `auditall --files` 0 new,
  `regcheck` 28 + 19 regional objects (memcard, sel_static_disp_b) 0 differ; the patch the tool writes has the same `-`/`+` lines as r740's for the 70 (a config-only hoist leaves the text of the TU alone, so
  gccone/auditall/devices cannot move: this is a confirmation, not new information). Whole tree, measured on the copy at lots 1..9 (the 66 deliverable) AND at lots 1..10: `uv run tools/fzgx.py lint` 0 finding, `devicecheck.py --expect 794` 0 error (794), `triagecheck.py` 0 dead,
  `auditall.py --wiring` 0 problem (config-only, independent of the lot); `tucensus.py` 142 -> **76 TU at lots 1..9** (76 pass, 0 failure key) and 72 at lots 1..10 (72 pass); `tumatch.py` **76 TU, 2,372 / 2,690 functions
  (88.2 %), OPEN 0, 0 left the census without a hoist, exit 0 at lots 1..9**, 72 TU 2,337 / 2,655 (88.0 %) at lots 1..10 (the 4 lot-10 TUs match 35 of 35 on their own: `--only` 18/18, 1/1, 5/5, 11/11). The 1,278 functions of the
  70 TUs leave the census; tumatch keeps the rows of hoisted TUs in the baseline on purpose (86 TUs / 2,111 rows at lots 1..9); `state/portable/*_baseline.json` need no key change (no failure key, no row lost).
- Classification (docs of the lot: `classification.md`): 66 deliverable (lots 1-9), 4 "to examine" (lot 10), 0 refused. The four: `enemy_ctrl_c` (last function `fn_1_D123C` reads `lbl_1_data_3D670`, which only
  `face.c` reads otherwise), `relocation` (the last function of `sound.c`, `fn_1_A5AA0`, reads `lbl_1_bss_6F5C0/6F5C4`, which only `relocation.c` reads otherwise), `mwsfdsst` (`fn_12_3B65C` reads
  `lbl_12_rodata_2E10/2E68`, only `cftyp422_ppc.c` otherwise): `tuboundary.py --module` names the cut of each of them as probably wrong, a hoist would name the unit after a cut that a recut has to move;
  `emb_memcard` (68 `FZGX_OWNER` aliases, 58 view-typed objects owned elsewhere, stale window): the rename removes nothing. They are byte-identical like the others and link; the owner decides.
  `mps_lib` and `sel_static_disp_b` carry a weaker plan note (an object their first/last functions share with a neighbour, no "only" reader, `tuboundary` 0 hit): delivered, flagged "reserve".
- Not proved: GFZJ01 is not linkable here (no `orig/GFZJ01`). The 3 E+J TUs (`avline`, `bg_lig`, `car_test`) and the 36 E+J+P ones keep their `matching_for` and their source; what changes is the name of the unit and,
  for the 13 listed above, a split extent or alignment. J is argued, not linked: for all 70 `rel_hoist_check` step 1 says "no code between blocks" (the whole-file source is the text the per-block units compile), and
  the GFZE01 object of the hoisted unit is `elfsame` identical to the old one. Subsets of a lot are not measured (the units are disjoint, so a subset is expected to hold; the lots are proved as prefixes).
- `emb_memcard` also hands back 28 bytes of `.bss` (0x7EDC0 -> 0x7EDA4): `symbols.txt` has no object in 0x7EDA4..0x7EDC0 (`lbl_3_bss_7EDA0` size 4 ends at 0x7EDA4, `lbl_3_bss_7EDC0` is the next one, read by
  `emb_memcard_b`, the `tuboundary` hit `emb_memcard_b | emb_paste_editor`): alignment padding is the likely reading (HYPOTHESIS); the link is `16 files OK` with it.

### Three cuts that tuboundary named, moved (r770, lot 4, 2026-12-10)

- What: the three TUs that r760 held (`enemy_ctrl_c`, `relocation`, `mwsfdsst`: `tuboundary.py --module` named their cut as probably wrong) had a wrong cut, not a wrong plan. One function crosses each boundary: `fn_1_D123C` (the last function of `enemy_ctrl_c.c`; reads `lbl_1_data_3D670`, which only `face.c` reads otherwise) moves to `face.c`; `fn_1_A5AA0` (the last function of `sound.c`; reads `lbl_1_bss_6F5C0/6F5C4`, which only `relocation.c` reads otherwise) moves to `relocation.c`; `MWSST_StartSj` (the first function of the unit `MWSST_StartSj.c`, which was really the head of `cftyp422_ppc`) moves to `mwsfdsst.c`, and the rest of that unit is renamed `cftyp422_ppc.c` (`.text 0x3B65C..0x3CB74`).
- Config: `splits.txt` (`enemy_ctrl_c` ends at 0xD123C and `face` starts there; `sound` ends at 0xA5AA0 and the new unit `relocation/fn_1_A5AA0` takes 0xA5AA0..0xA5C98; `mwsfdsst` 0x3B15C..0x3B65C), `tus.json`, `units.json`, `ledger.json`, `state/dataimports/GFZE01.json` and `movie_module/data/lbl_12_rodata_2D28.c` (one line each, the unit names), `tumatch_baseline.json` (`face` 24 -> 25 rows, `enemy_ctrl_c` 18 -> 17, `relocation` 1 -> 2, `sound` 46/67 -> 45/66, `mwsfdsst` 5 -> 6; the three moved functions keep the status `exact`), `audit_baseline.json`, `leakpair_triage.json`, `fpfuse_triage.json` follow the new file names. Source: the function bodies move between files, byte for byte.
- Measured: GFZE01 and GFZP01 `16 files OK`, gate 16/16 `shasum` on both, `mwcc_objs.py compare` against the previous objects: 4 objects differ (`enemy_ctrl_c/fn_1_D0D88`, `face/fn_1_D1780`, `sound/fn_1_A5590`, `mwsfdsst/MWSST_Pause`: their extent changed), 1 gone (`MWSST_StartSj.o`), 2 new (`relocation/fn_1_A5AA0.o`, `cftyp422_ppc.o`): exactly the moved functions; devices 794; `tucensus` 76 TU 0 failure; `tumatch` 76 TU, 2,373 / 2,691 functions (88.2 %), OPEN 0.
- Not applied: the config-only hoists of the three TUs after the recut (`rel_hoist_check.py` accepts them: `enemy_ctrl_c` 15 hunks E only, `mwsfdsst` 14 hunks E+J+P, `relocation` 17 hunks E only with `relocation_regional.c`); the unit rename `face/fn_1_D1780.c` -> `face/fn_1_D123C.c`; the `cftyp422_ppc` hoist needs an owner go for its asm (see ASM_POLICY). `emb_memcard` stays held.

## The hoists after the three recuts (r780, lot 4, 2026-12-11)

- Applied: the config-only hoists that r770 left open, measured on HEAD after the recut (pristine, one TU at a time, `rel_hoist_check.py` strict plan accepted): `enemy_ctrl_c` (3 hunks, GFZE01 only), `mwsfdsst` (3 hunks, E+J+P) and `relocation` (7 hunks: USA unit `relocation.c` over `0xA5AA0..0xA5D88` + `relocation_regional.c` for `fn_1_A5C98` on J/P, `regional_fragments.json`). The r770 counts (15/14/17) included the recut itself. GFZE01 and GFZP01 `16 files OK`; `mwcc_objs.py compare` `differing 0` (4373 -> 4372 units: 5 gone, 4 new; `enemy_ctrl_c` and `mwsfdsst` identical section by section; `relocation`: the `.text` (504 + 240 bytes) and the 51 relocations of the two old objects equal the new one); devices 794 -> 794; `tumatch` 76 TU 2373/2691 -> 73 TU 2348/2666 (OPEN 0: the 25 functions of the three TUs leave the census, `tumatch_baseline.json` unchanged); `tucensus` no new failure. The gate needed `--accept` once (the unit set changed). `idxunder_triage.json` got the twin entry for `relocation_regional.c` `fn_1_A5C98`.
- `face`: the unit file `face/fn_1_D1780.c` is renamed `face/fn_1_D123C.c` (config + ledger, objects identical). NOT hoisted: the strict plan refuses (scaffolding `fn_1_D1780__fzgx_obj_lbl_1_bss_7ACD8`, `_7ACE5`, `_7ACE8`, `fn_1_D1780__fzgx_pool_lbl_1_bss_7ACD8_gap_7ACE6`, `lbl_1_bss_7ACE0__fzgx_offset_4`, `fzgx_bss_layout`): the `.bss` owner objects must be hoisted into the source first, a source job. The mentions of `face/fn_1_D1780.c` above are now historical.
- Not applied: `sound` (25 per-function units, 45/66 at TU level), `cftyp422_ppc` (asm, needs the owner's go).

## Hoists with a data-unit split (r790, lot 4, 2026-12-11)

- Census (`rel_hoist_check.py --no-verify` with the TU's own text as the hoisted text, work copy of HEAD): the 41 one-unit TUs of the 73 in `tumatch` (all but `emb_memcard`, `customize`, which was interrupted, and `bg_lig_b`/`operation_b`, which do not match at TU level) and `sel_b`, which was interrupted. Of these, 39 match 100 % at TU level in step 2 (so most refusals below are plan refusals, not codegen). Two have a strict plan once the data unit that holds their `.rodata` is split at the TU's range (`rel_data_split.py`, the tool's own advice): `background_b` and `ranking_b`.
- Applied: `main_rel/background_b.c` (2 functions, `.text 0x9dda8..0x9e14c`, `.rodata 0x42a0..0x42c0`; data unit `lbl_1_rodata_41F0.c` cut at `lbl_1_rodata_42A0`/`lbl_1_rodata_42C0`, the middle part is the TU's) and `main_rel/ranking_b.c` (8 functions, `.text 0x1577d0..0x1586a8`, `.rodata 0xd920..0xd958`, `.data 0x4c788..0x4c7d0`, `.bss 0x8f568..0x8f588`; data unit `lbl_1_rodata_D5B8.c` cut at `lbl_1_rodata_D920`/`lbl_1_rodata_D958`). Both GFZE01 only. Measured on a work copy of HEAD: GFZE01 and GFZP01 `16 files OK`; `mwcc_objs.py compare` `before 4372 after 4374 common 4370 differing 2`: the two differing objects are the trimmed data units `lbl_1_rodata_41F0.o` and `lbl_1_rodata_D5B8.o` (`.rodata` of the old object = new head + the TU's object (+ 4 zero bytes of alignment padding at 0x42bc for `background_b`) + new tail, byte for byte), `background_b.o` is identical to its old object section by section, relocations and symbols; `ranking_b.o` has the same `.text`, `.rodata` and `.data` bytes as `ranking_b/fn_1_1577D0.o`, only its relocations and symbol table differ (the one read of `lbl_1_rodata_D920` is now a pooled `0.0f` literal: 65 -> 64 symbols); devices 794 -> 794 (`devicecheck.py --expect 794`), lint 0, `triagecheck` 0 dead, `linkcheck --staged` adds 0 row, `gccone` OK, `auditall --files` 0 new (both `rel_hoist_check` step 6). `tumatch`: 73 TU 2348/2666 -> 71 TU 2338/2656 (computed from the r780 per-TU rows of HEAD: the 10 functions of the two TUs were all exact/pool; `tumatch --only` confirms both TUs left the census). The gate needs `--accept` once (the unit set changed). `ranking_b.c` reads its first pool literal as `0.0f` instead of `extern f32 lbl_1_rodata_D920` (the object was an extern of the data unit that the hoist drops; the literal pools at the same address, the 14 `.rodata` words are identical and 8/8 functions match at TU level).
- Not applied (blocking object, measured with the TU's own text):
  - `own` pool binding (units.json `own`/`pool`; `rel_hoist.py` stops with "regional pool bindings need a manual look"; measured here with that one guard bypassed in a throwaway copy): `coli_b` (`lbl_1_rodata_84C`: `0.0f` as a literal leaves `fn_1_25A14` at 99.66 % regalloc, a file-scope `const f32` lands before the pool and starts `.rodata` at 0x84c; the named-read device stays), `coli` (`lbl_1_rodata_6C8[14]` view + `lbl_1_rodata_6D0`, 2 `own` literal reads, not counted as devices here; the plan is otherwise accepted but the text has an unbalanced `fzgx:begin/end` and the same named-literal read as coli_b), `bg_cas` (`fzgx_pool_primer3`), `accessory_b` (`mathutil_mtxA_rotate_z__fzgx_offset_C`), `winning` (`fzgx_pool_prime_suffix`), `sel` (`.fzgxpool` primer section); `sel_b` was interrupted (not measured).
  - Range / cut (the TU map and the retail range disagree: a recut first): `alloc_b` (boundary after `fn_1_5948`, `.rodata` start 0x18c), `alloc` (`.data` start 0x33cc alignment 8), `car` (`.rodata` start 0x3d34 alignment 8), `sfd_tim` (`.rodata` start 0xe34), `sprite` (`.rodata` differs at 0x2750, objects read by ord_tbl/frustum/objput/shadowmap), `game_b` (`.data` ends at 0x676f, objects read by motasglist/load), `motasglist` (pool first-use order, 0x43300000 before 1.0f), `ord_tbl` and `stcoli` (`.bss` shared with other TUs), `mwsfdfrm` (`.data` 0x31 B shared), `mwsfdply` (`.rodata` ends 0x2488), `sfd_adxt` (`.rodata` differs at 0xa50), `replay_mode` (`.data` end 0xc8), `pilotpoint` (`.data` end 0x647c), `story_mode` (`.data` end 0x26e43), `background_c` (pool restart: `@78 -> lbl_1_rodata_42D4` outside the range).
  - Scaffolding (owner objects to hoist into the source first): `face`, `title`, `title/_prolog`, `ranking`, `ranking_c`, `replay`, `car_test_b`, `cftfx`, `dct_ac`, `mpv_hdec`, `mpv_vlc`, `mwsfdsfx`, `sfx_cnv`, `name_entry_b`; `sfd_lib` has one unmarked interior view (`fn_12_24C48__lbl_12_bss_7C5C__fzgx_offset_4`) and its `.bss` order needs a placeholder (+1 device, refused by the placeholder rule).
  - Not measured: every multi-unit TU (`rel_hoist_check.py` was run on the one-unit TUs only; the multi-unit ones are listed by the r740 census as scaffold/profile refusals), `customize`, `emb_memcard`, `cftyp422_ppc` (asm, owner go), `font`.

## r790: `emb_memcard` hoisted (owner go 2026-12-11)

`customize/fn_3_BD98.c` is now `rel/customize/emb_memcard.c` (`tu` collapsed; config-only: `splits.txt`, `units.json`). Measured by the r790 lot 5: strict plan accepted with 0 problems, all 11 functions match as one object, `.rodata` 0 of 5 words differ, `.data` 0 of 57, devices 794 -> 794, no regional fragment (the unit is USA-only), `mwcc_objs compare` differing 0 (the renamed pair is identical: sections, relocations, symbols), GFZE01 and GFZP01 `16 files OK`. The `.bss` end goes 0x7EDC0 -> 0x7EDA4: the next split `data/lbl_3_bss_7EDC0.c` is `align:32`, so the link is unchanged. The scaffolding stays (68 `FZGX_OWNER` aliases in the host `#else` arm, 136 `__fzgx_` mentions, one `fzgx_pool_sink` extern, one device marker): the rename removes none of it. `state/ledger.json` keeps the old unit name, as for the r760 hoists.

## r800: three whole-module TUs hoisted (config only)

`pilotpoint/pilotpoint.c` (68 functions), `story/story_mode.c` (61) and `replay/replay_mode.c` (19) are hoisted, GFZE01 only (the three units are `matching_for ["GFZE01"]`: no source change, no regional fragment). Each unit is renamed from `rel/<m>/<m>/_prolog.c` (`fn_13_0.c` for replay) to `rel/<m>/<tu>.c`, `tu` becomes `collapsed`, `.bss align:8 -> 32` in `splits.txt` as for the ten of r760.

- Why r790 refused them: the module is one TU and `splits.txt` already gave the unit the whole `.data` from 0, but the `data` window of `tus.json` was only the window of the anchor references (pilotpoint 0x2fb0.., story_mode 0x13a3c.., replay_mode 0x48..) and `rel_hoist._tu_cluster` keeps only the run of symbols that overlaps that window, so the range started in the middle of `.data`. The fix is the metadata (`data` is `[0, end]` in the three `tus.json`, the class of the avline/effect window of r740); no function moves.
- `pilotpoint/symbols.txt`: six symbols with the wrong module number (`lbl_5_data_200/A9C/AC0/AE0/B74/BF8` -> `lbl_14_*`, nothing else names them) and 26 dtk symbols cut into separate objects (`rel_hoist.py --symbols`). `story/symbols.txt`: `lbl_7_data_13A58` size 0x388 -> 0x344.
- `replay_mode` needs the tool extension of `tools/consolidate/rel_hoist.py` (`data_ranges` also takes the `.data` objects that no function of the module reads and that lie inside the TU's `data` window: `lbl_13_data_0/8/10`, `58`, `74`, `78` are dead strings and tables addressed through the section base, so they are no "exclusive symbol" and the range started at 0x18). Applied together with the hoist (the patch `rel_hoist_check` produces is byte identical with and without the scratch edit).
- Measured (lot 3, work copy of a3ffdbce, one TU at a time with `rel_hoist_check.py`): strict plan accepted, 0 problems, 68/68, 61/61 and 19/19 functions as one object, `.rodata` / `.data` 0 differing words (pilotpoint 339 + 3405, story 480 + 20470, replay 7 + 44), no retail symbol of the ranges used from outside, `tu_patch.py check` 3 patches 0 conflicts; the new unit compiled with `mwcc_objs.compile_unit` against the baseline object of the replaced unit: `.text .rodata .data .comment` byte for byte, `.bss` size and alignment, `.rela.*` entry for entry, symbols 1038/1038, 488/488, 124/124 (`unitcheck` cannot be used: the unit name changes). Devices unchanged, no placeholder. `rel_hoist_check` step 6 (`auditall --files`) timed out under load for all three: the text is untouched, so no audit row can move. Census (computed, `tumatch` not re-run): 71 TU 2338/2656 -> 68 TU 2190/2508.
- `state/ledger.json` and `state/repairs/*.json` keep the old unit names, as at r760.

### r800 rejects (strict plan with the TU's own text, as printed)

- Alignment or range start: `alloc_b` (`.rodata` start 0x18c; `fn_1_5948` reads alloc.c's `lbl_1_data_32A8`: the cut belongs after it), `alloc` (`.data` start 0x33cc; 33 + 18 functions read the same 19 objects), `car` (`.rodata` start 0x3d34; `lbl_1_data_1F318` read by car_test.c, `lbl_1_bss_6D82C` by archive/ghost/sel_static_disp_c), `sfd_tim` (`.rodata` start 0xe34).
- Literal pool order: `motasglist` (differs at 0xf30), `motasglist_b` (0xf50), `sfd_adxt` (0xa50), `mwsfdply` (`.rodata` ends 0x2488, differs at 0x2480): retail has 1.0f / 0.0f / `45323131` where the object has 0x43300000 first; candidates for `rel_pool_order.py --try` (not tried). `background_c`: pool restart (`@78`, `@79` outside the range). `sprite`: differs at 0x2750; `lbl_1_rodata_2870..28B0` read by ord_tbl, frustum, objput, shadowmap; `.bss` 4E6A8.. read by enemy_ctrl_b.
- Shared data or bss: `game_b` (`.data` ends at 0x676f, not a symbol boundary; `lbl_1_data_6710/6720` read by motasglist, `6730` by load), `bg_san_d` (`.bss` 0xa0 B, `lbl_1_bss_3BE0` also read by background, bg_aur, bg_cas), `stcoli`, `ord_tbl` (`.bss` 0x8000 B), `mwsfdfrm` (`.data` 0x31 B without an exclusive symbol).
- Pool bindings: `coli`, `coli_b` (`own` / `pool_for` need a manual look; `coli` also has an unbalanced `fzgx:begin/end`). `regional/objput.c` is already one unit.
- Scaffold blockers, not re-measured: `face` (owner go needed), `title`, `ranking`, `ranking_c`, `replay`, `car_test_b`, `cftfx`, `dct_ac`, `mpv_hdec`, `mpv_vlc`, `mwsfdsfx`, `sfx_cnv`, `sfd_lib`, `name_entry_b`, `bg_cas`, `accessory_b`, `winning`, `sel`, `sel_b`, `bg_lig_b`, `bg_aur`, `camera_b`, `custom_memcard`, and every multi-unit TU.

### r810: `main_rel/game_b.c` hoisted (config only)

- Census: the strict plan (`rel_hoist_check.py --no-verify`, the TU's own text, work copy of HEAD 25f0bcc5) was re-run on 39 one-unit block TUs (38 measured, `sel_b` timed out)
  that r790/r800 had refused or not measured, and on 12 multi-unit TUs (11 measured, `background` timed out). Exactly one is accepted now: `game_b` (13 functions, `.text 0x40f54..0x41518`,
  `.data 0x6640..0x6710`, `.bss 0x38450..0x384b8`, GFZE01 only). The r790 refusal ("`.data` ends at 0x676f, objects read by motasglist/load") no longer
  holds: `splits.txt` already gives the unit `.data` up to 0x6710 (a symbol boundary; `lbl_1_data_6710/6720/6730` belong to `motasglist`/`load`), the TU
  object has 0xcf B against retail's 0xd0 (the range ends on the next retail symbol boundary), 0 of 51 words differ.
- The hoist: unit `rel/main_rel/game_b/fn_1_40F54.c` -> `rel/main_rel/game_b.c`, `tu` -> `collapsed` (the r740/r760 three-hunk form). `.bss` stays `align:8`
  (0x38450 is not 32-aligned, so no `align:32` hunk). Four `.bss` objects of the range (`lbl_1_bss_38454/38458/38460/384B4`) are read by other TUs: the plan
  prints them as notes (the TU defines them, the others read them as globals), not problems.
- Measured (work copy, `configure.py` + `ninja` of my own, GFZE01 and GFZP01): `ninja build/GFZE01/ok` -> `16 files OK`, `ninja build/GFZP01/ok` -> `16 files OK`
  (E-only unit: the P graph is untouched); `mwcc_objs.py compile` of the whole tree before and after, `compare`: `before 4374 after 4374 common 4373 differing 0`,
  only before `game_b/fn_1_40F54.o`, only after `game_b.o`; the renamed pair has `.text .data .bss .comment .rela.text .rela.data` byte for byte (1476 / 207 / 104 /
  484 / 1008 / 84 bytes), 36 defined symbols equal, relocations equal; only `.symtab`/`.strtab` differ (the object's own file name). `rel_hoist_check.py` step 6
  on the pristine tree: `tu_patch check` 1 patch 0 conflicts, devices 777 -> 777, `gccone` OK, `gccone --warn` 0 warning lines, lint 0, `auditall --files`
  `OK (1185s, 8 audits, 0 new)` (the long time is the machine load). Step 2 on the pristine tree: 13 / 13 functions match as one object. `devicecheck.py --expect 777` 0 error. `tumatch --only game_b`: "a hoisted (collapsed) TU is one unit
  and is not in this census"; its 13 rows stay in `tumatch_baseline.json` (all `exact`), as for the other hoisted TUs. The gate needs `--accept` (the unit set
  changed). `state/ledger.json` keeps the old unit name (as at r760/r800).
- A whole-tree `tumatch.py` was started and stopped after 39 min under load 25 (not completed). Census (computed from the baseline rows): 68 TU 2190 / 2508 -> 67 TU 2177 / 2495.
- Why `unitcheck` was not used: the unit name changes; the comparison is the compile-tree compare above.

### r810 rejects (strict plan with the TU's own text, 2026-12-12; first refusal as printed)

Whole-module or one-unit TUs, all matching at TU level (the function count is "N / N functions match" unless noted):

- Scaffolding (owner objects to hoist into the source first, a source job): `bg_lig_b` (`fn_1_D6748__fzgx_pool_table*`), `car_test_b` (`__fzgx_obj_lbl_1_bss_6D620/6D7F4`),
  `ranking` and `ranking_c` (`__fzgx_obj_*`, `fzgx_pool_primer*`), `replay` (`__fzgx_obj_lbl_1_bss_7EFD0..`), `customize` and `emb_memcard_b` (`__fzgx_offset_0`),
  `cftfx`, `dct_ac`, `mpv_hdec`, `mpv_vlc`, `mwsfdsfx`, `sfd_lib`, `sfx_cnv`, `sel/name_entry_b`, `title/_prolog` (also an unbalanced `fzgx:begin/end`), `title/title`,
  `title/operation_b`; multi-unit `bg_cas_c`, `screen_effect`, `custom_memcard`, `effect_car`, `bg_common`, `live_camera`, `operation_c` (several of them also have
  functions that do not match as one object: 20/23, 33/36, 26/27, 15/37, 27/35, 29/37, 4/7).
- `own` / `pool_for` bindings ("regional pool bindings need a manual look", `rel_hoist.py` line 326, a guard that stays): `bg_cas`, `coli`, `coli_b`, `accessory_b`,
  `sel/sel`, `winning` (its `.fzgxpool` primer `fzgx_pool_prime_suffix` writes 9.0f and 1.04f that no retail code reads: the object would carry the primer),
  multi-unit `camera_b`.
- Alignment of the range start: `alloc_b` (`.rodata` 0x18c), `alloc` (`.data` 0x33cc), `car` (`.rodata` 0x3d34), `sfd_tim` (`.rodata` 0xe34).
- Pool order / end: `motasglist` (`.rodata` differs at 0xf30: the three floats `lbl_1_rodata_F30/F34/F38` are named extern reads, the retail words live in the data
  import unit `lbl_1_rodata_F30.c`, outside the unit's split 0xF40..0xF50; `rel_pool_literals.py --check --score` turns the three reads into literals and puts the 5
  compiled objects in retail order, but `fn_1_41E34` drops 100.0 -> 72.4 %, so it is not applied), `motasglist_b` (0xf50), `sfd_adxt` (0xa50), `mwsfdply` (`.rodata`
  ends 0x2488 not a symbol boundary; the object pools one 8-byte conversion constant where retail has the string `45323131`: not an ordering problem,
  `rel_pool_order.py --try --score` finds nothing to move), `sprite` (0x2750), `background_c` (pool restart `@78 -> lbl_1_rodata_42D4` outside the range).
- Shared `.bss`/`.data`: `bg_san_d` (`lbl_1_bss_3BE0` also read by background, bg_aur, bg_cas), `ord_tbl`, `stcoli`, `mwsfdfrm` (`.data` 0x31 B with no exclusive symbol).
- Two compiler profiles: `bg_aur` (18/20), `bg_win` (22/33).
- Not measured: `sel_b` (91 functions: 600 s timeout of the step 2 compile under load 20+), `background` (420 s timeout), `customize/_prolog` (51 units, stopped), the other
  multi-unit TUs (r740 census: scaffold or two profiles). `profile` and `interview` (whole-module TUs): `rel_diag.py --module M --all --measure` says the text does
  not compile as one unit (`profile`: `identifier 'lbl_16_data_0' redeclared ... char[6][2048]`; `interview`: `identifier 'lbl_17_data_0' redeclared ... unsigned char[420]`),
  so both stay source jobs; `sample` (4 functions, one unit `rel/sample/_prolog.c`, E+P) has no block TU (`rel_diag` finds 0 TU) and its TU name `sample.c` is
  provisional (no filename anchor, see "Sample REL TU map"): a rename would claim an unproven name.
- `face` was not started (owner go).

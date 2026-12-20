# Who owns a symbol in a region build, and what the USA fallback may hide (GFZP01, GFZJ01)

Request 3 and 4 of M-160 of the port. A region (PAL, JP) is built from the units that match it (`matching_for`) plus the regional
fragments (`config/GFZE01/regional_fragments.json`); every other range stays the retail object. The Switch port compiles the **files**
that `tools/portable/version_manifest.py --version V` lists. A whole translation unit defines every block it carries, also the blocks of
units the version does not select, so one symbol can be defined by several compile files and the port has to choose. This page says what
the decomp knows about that choice. Measured at HEAD `4e6283bd`, GFZP01, with the port's GCC flags; JP is untouched (no `orig/GFZJ01`,
nothing here changes a JP mark).

| file | made by | what |
|---|---|---|
| `docs/pal_ownership_GFZP01.json` | `pal_ownership.py --version GFZP01 --defs --out ...` | owner of every symbol + every multiply-defined symbol with its definitions, roles and the recommended pick |
| `docs/pal_ownership_GFZJ01.json` | `pal_ownership.py --version GFZJ01 --out ...` | the owner table only (config, no compiler); JP is unverified, the table says what `matching_for` says |
| `docs/pal_differs.json` | `pal_differs.py --version GFZP01 --out ...` | the symbols the USA fallback stands for, with class and evidence |

```sh
python3 tools/portable/pal_ownership.py --version GFZP01 --defs --out docs/pal_ownership_GFZP01.json   # 3,650 GCC compiles the first time (niced, cached)
python3 tools/portable/pal_ownership.py --version GFZJ01 --out docs/pal_ownership_GFZJ01.json
python3 tools/portable/pal_differs.py --version GFZP01 --out docs/pal_differs.json                       # reads build/GFZE01/**/asm and build/GFZP01/**/asm
python3 tools/portable/pal_ownership.py --version GFZP01 --defs --check docs/pal_ownership_GFZP01.json   # exit 1 when a file is stale
python3 tools/portable/pal_differs.py --version GFZP01 --check docs/pal_differs.json
python3 tools/portable/pal_ownership.py --version GFZP01 --defs --symbol AXARTServiceSound               # one symbol: owner, definitions, pick
```

`--defs` needs the port checkout and devkitA64; run from the decomp root. Regenerate after every round that touches `units.json`,
`regional_fragments.json` or a file the version compiles (the tables hold file indexes, not names alone).

## Request 3: ownership

### The rule, and where it is exact

**The owner of `(module, symbol)` is the compile file of the one unit, selected for the version, whose `symbols` list holds it.** The key
is the pair: `_prolog`, `_epilog` and the other REL entry points exist in every module (the port renames them per module anyway).

This is exact, not a guess, because of how the decomp builds a region: `configure.py` selects units by `(module, source)`, each unit is
one split range of the retail file, and dtk refuses overlapping splits. Measured over every selected unit: **0 `(module, symbol)` is
listed by two units** in GFZP01 (17,213 symbols, 4,446 units, 3,648 compile files) and in GFZJ01 (3,368 symbols, 665 units); the field
`listed_twice` of each table is that count. The owner of a listed symbol is therefore always one file; the reason is `u` (a unit of
`units.json`: 10,834 symbols) or `f` (a fragment of `regional_fragments.json`: 6,379). The port's phrase "else a fragment" is never needed
to decide a **listed** name.

`AXARTServiceSound` is the example of the request: only `axartsound_pal66_r1.c` lists it. `axartsound_pal42_r1.c` also defines it (the
out-of-run copy that lot 42 keeps in `.fzgxpool`), the two definitions are byte-equal on AArch64 (size, bytes, relocations), and the owner
is `pal66`. It is decided by ownership, not by position; position would give the same code here.

What can still go wrong for a listed symbol (all measured, `defs.basis`):

- **the owner has no host object** (17 symbols, `owner_no_object`): its compile file is an asm unit (`fn_80078538`, `fn_8003AB08`,
  `fn_8008AFF0`, `fn_12_3CB74` ...: GNU as, no GCC object) or defines the object only under `__MWERKS__` (`lbl_3_rodata_740`,
  `lbl_7_rodata_0`, `lbl_1_rodata_26F8` ... "MWCC-only in their run"). Another file defines it for the host (a host-only C twin of the
  asm, or the PAL source that already carried the object): `pick` is that file. If several define it they are byte-equal (5 names).
- **the shadows differ from the owner** (313 names, `listed` + `equivalent: false`): the USA block of a TU, or a fragment of another
  run, defines the same name with other code (`GXLoadTexObj`, `GXPeekZ`, `fn_3_33A0`: PAL 152 bytes, USA 148). Here the listing is the only
  thing that picks the PAL definition; never take the first definition seen.
- the owner file does not compile with GCC: `dol/av/mmu.c` and `dol/os/OSLink.c` (`gcc_failed` lists them; at this HEAD they are the only
  two of 3,637 files, the nine fragments of request 2 compile now).

### Where it is a convention (nobody lists the name)

3,603 names are strongly defined by more than one compile file. 1,230 are listed (above). The other 2,373 are listed by **no** unit of the
version: they come from the USA blocks that a whole-TU file carries for units the version does not select, from out-of-run copies of USA
functions that fragments keep for the TU's context, and from scaffolding (layout objects, primers, gap objects) the generator writes. For
those the decomp has no ownership, so the table gives each definition a role and compares the definitions:

| role | meaning |
|---|---|
| `o` owner | the file of the listing unit |
| `s` shadow | listed for the version, another file owns it |
| `f` foreign_version | the block is listed only by a fragment of **another** version (JP-only blocks inside a `*_regional.c` that PAL also compiles whole) |
| `u` usa_block | listed only by a USA unit (status `matching`, `matching_for` without the version): USA code in a file the version compiles |
| `c` copy | listed by nobody: out-of-run copy, scaffold, primer, compiler local |

Results (names, after dropping foreign blocks):

- **2,233 + 6 names: every definition is the same** (size, bytes, relocation targets; `equivalent: true`): the code and data are
  interchangeable. This covers 105 of the 232 multiply defined `*fzgx_pool_*` primers (the "256" of the request, 232 at this HEAD) and all
  2,111 multiply defined game names that no unit lists (out-of-run copies equal to the USA block). **Equal does not mean interchangeable
  when the copies touch file-local state**: `symbol_sig` marks a relocation against a `static` .bss/.data of the file (`local_state: true`),
  and compares a static function by its code. 89 rows carry the mark (48 listed names, 39 single definitions, and two multiply defined
  names without an owner, `VIGetCurrentLine` and `VIGetNextField`): for the two, the copies are equal and each reads its own file's state,
  so the right pick is the file whose other functions share that state (the memcard counters of M-160 were this class); the table picks the
  first definer and does not decide it. Read-only literals stay masked (`<local>`): two copies that point at different literals of the
  same size compare equal.
- **132 scaffold names** `<fn>_gap_*`, `<fn>__fzgx_pool_*`, `<fn>__fzgx_obj_*` (`fn_17_1DA4__fzgx_pool_gap_1A4`, `fn_3_5500_gap_BC` ...): they
  belong to the function `<fn>` that they lay out, so the owner is the owner of `<fn>` (`basis: scaffold_of`). 114 are equal across
  definitions; **18 differ**: the PAL layout file (`interview_pal_regional.c`, `_prolog_pal_regional.c`, `background_pal_regional.c`,
  `ghost_pal_regional.c`, `toolkit_b_pal_regional.c`) defines the object with PAL's size (`fn_17_1DA4__fzgx_pool_gap_1A4` 413,544 bytes
  there, 404,372 in `interview_pal46_regional.c` and `interview.c`; `fn_3_5500_gap_BC` 10,412 against 3,524). The table's `pick` is the
  owner of `<fn>` in all 18. **Measured consequence: none today.** `read_in_definers` is 0 for all 18 (no relocation of any definer's object
  points at them) and `referenced_by` is 0 (no other compile file leaves them undefined): on the host they are dead layout objects that
  only cost `.bss`, so the choice is harmless until some host code reads them; the PAL-layout file is the right one then.
- **14 names have a foreign-version definition.** `font_b_regional.c`, `font_regional.c`, `camera_b_regional.c` and `sel_static_disp_regional.c`
  are `*_regional.c` TUs that carry JP-only fragments next to PAL ones, and the port compiles such a file whole. Their JP blocks are strong
  definitions in the PAL link. Eight of the names have another definition (`fn_1_AEB8`: `camera_b_regional.c` JP block against the USA block
  in `camera_b.c`, which differ; `fn_1_138144`; `fn_1_5158C`, `fn_1_5233C`, `fn_1_53B14`, `fn_1_53BD8`, `fn_1_53C9C`, `fn_1_53E40` against
  the copies in `sprite_pal56w_regional.c`): the foreign block must lose. **Six have no other definition** (`fn_1_4B1D4`, `fn_1_4DC20`,
  `fn_1_4DC6C`, `fn_1_4DCB8`, `fn_1_50A90`, `fn_1_51564`): the JP code is the only strong definition and shadows the USA fallback; their
  `pick` is null (`foreign_only`) and the USA object is the right definition for the port until a PAL one exists. A rule that prefers a fragment's definition over a USA block ("else a fragment") can pick the JP block in these 14 cases (the port's code
  was not read; the rule is the one the request describes).
- 2,186 names have one definition and no owner (`only_definer`: USA blocks, copies); 116 scaffold names have one.

So the port's rule is **right for every listed symbol** (1,230 multiply defined + 14,831 single) and **a convention elsewhere**; the
conventions that fail are the 14 foreign names (a JP block can win) and, harmlessly today, the 18 scaffold names whose definitions differ. The table gives the pick for all of
them; `ambiguous` (no rule decides) occurs 0 times.

JP: the owner table is the same code path and holds 3,368 symbols with 0 listed twice. The `defs` part was not run for JP (the JP
files are unverified and `orig/GFZJ01` is absent).

### Table format

`pal_ownership_<V>.json`, compact JSON, keys sorted:

- `files`: `[{file, module, kind, fragment}]`, the compile files of the version (version_manifest rows); every other field indexes this list.
- `units`: unit sources; `owners`: `{module: {symbol: [file index, "u"|"f", unit index]}}` (all listed symbols).
- `defs` (only with `--defs`): `{symbol: {pick: file index|null, basis, equivalent, definers: ["<file index>:<role>", ...]}}`, one row per
  symbol that is multiply defined or whose only definition is not its owner's (5,928 rows; `_prolog`/`_epilog`/`main` are left out).
  `basis`: `listed`, `owner_no_object`, `scaffold_of`, `only_definer`, `equivalent`, `foreign_only` (`ambiguous` is defined and never occurs).
  `equivalent` compares size, bytes and relocation targets of the definers other than foreign ones (see `local_state` above for what a
  relocation against a local symbol compares as). `referenced_by`: compile files that leave the name undefined; `read_in_definers` (rows that
  differ only): relocations of the definers' own objects that point at the name; `local_state`: the definition touches a file-local
  writable object.
- `gcc_failed`, `listed_not_defined` (159 symbols a selected unit lists and no compiled file defines at all: asm units, data units whose
  C is MWCC-only, the two files that do not compile; the port stubs or falls back for them), `counts`.

Limits: the table is made from `nm` of GCC objects with `-ffunction-sections -fdata-sections`, so it sees what the port's flags define;
a symbol defined only under another define is not listed. Common symbols (`u32 x;` tentative definitions, 946 listed ones) merge by
linker rule and are not counted as definitions. Sections are compared per symbol; a definition that reads another object differently
through a macro compares equal if the generated code is.

## Request 4: what the USA fallback may hide

The 898 of the request is `17,401 - 16,503` at an older HEAD. At this HEAD **889 USA symbols are listed by no unit or fragment of GFZP01**
(17,401 USA symbols, 16,512 of them listed; 572 are code, 317 data). The manifest's own 17,213 (98.9 %) counts 701 PAL-only symbols as
"functions built from C" (title shows 615 of 600): it is not a coverage of the USA set. `docs/pal_differs.json` has three sets:

- `usa_unlisted` (889): the USA symbols the port's fallback stands for. `host` says what the port holds today: `weak_usa_fallback` (no PAL
  compiled file defines it: 264 code, 316 data) or a strong definition inside a PAL-compiled file (`usa_block` 114, `copy` 188, `foreign_version` 6: code; USA code that is
  **not** the weak fallback and that the port keeps strong).
- `pal_listed_only` (701): symbols a unit lists that have no USA name (all `pal_split` data fragments; C exists).
- `pal_retail_only` (299): PAL retail functions of the asm that no unit lists and no USA name pairs with: no MWCC-built C and no USA fallback. 8 have host-only C (`host.file`: `fn_8003A7C4` in `GXTransform_pal57_r1.c`, the `sasnd_core_pal42_r1.c` functions ...); the rest have nothing (`fn_8006A3A4`, `fn_80061D38`, `fn_80061DA8`, `fn_1_A721C`, `rgn_fn_1_A728C` are stubbed by the port today).

Classes, never invented (`unknown` is the default):

| class | proof |
|---|---|
| `identical` | the retail asm of the USA function and its PAL twin is instruction-exact: same mnemonics, registers, immediates and displacements; symbol operands and `.L_` branch targets paired 1:1. **Code only**: callees and the tables a function reads may still differ |
| `differs` | `symbols.txt` sizes (both given) differ, or the retail asm differs (rows and "mnemonics differ" given), or the function carries a PAL arm (the file compiled with `-DVERSION_GFZP01` gives another section than with `-DVERSION_GFZE01`), or `docs/NRO_REGIONS.md` says so (title paragraphs, cited in the row) |
| `equivalent` | was `differs` by the retail asm, but `paltwin.py` proves that every differing row reads equal bytes in the two retail files (a load or the address of an object in `.rodata` / `.sdata2`, whole object of known size for an address), pairs a twin callee or reference, or is an alignment nop, or is the base of a literal pool or table (`pool-shift`: every use of the register, on every path, is a plain load that reads equal bytes). No PAL arm is needed. Never given to a row that `symbols.txt` sizes, a docs statement or an existing `version_arm` made `differs`; the row's `twin` field holds the kinds |
| `equivalent_initial` | the same, with some references to objects of `.data` / `.sdata` (kinds `...-mut`): the initial bytes are equal, the behaviour is alike only while both versions evolve those objects alike. Weaker than `equivalent`; read the function first |
| `reviewed` | was `differs`, and a person read the two retail functions: an entry of `tools/portable/pal_differs_triage.json` (verdict `no_arm_needed`, with reason, evidence and round, keyed by module / PAL name / USA name and a digest of the two functions' text) says the PAL code behaves like the USA code. Not counted in `summary.differs_without_arm`. A `held` entry leaves the row `differs` and attaches the reason (`triage`), an `arm_written` one needs a detected host arm; an entry whose row or digest no longer matches (or whose `depends_on` value of `main.dol` changed) fails `pal_differs.py` and `--check`. A caller of a renamed callee that differs without an arm is not cleared (`twin.open_callees`) |
| `pal_only` | no USA name and the best mnemonic-sequence similarity with a USA function of the module is below 0.60 (**a convention**: a heavily changed USA function can score below it; the number is in the row), or the symbol is in a `pal_split` fragment |
| `unknown` | everything else: PAL twin not located, data of equal size (bytes are not compared), shapes that match several functions |

Fields of the pairing check (tool version 4, round 12; a pair made by name is not a proof that the two functions are alike):

| field | meaning |
|---|---|
| `pair_suspect` (row) | the same-name pair (USA name with the PAL function of that name) has opcode ratio < 0.8 and `paltwin.pairing` found a better partner. `verdict` `repaired`: the name pair was dropped, the USA row pairs with `better` (a mutual best orphan of ratio >= 0.9, no tie, callees and referrers agree) and the PAL function that only shares the name is a `pal_retail_only` row carrying the same field (`fn_1_AB4F4`: PAL loader of 290 insns, the USA callback's twin is `fn_1_ABFD0`; `fn_80022BF4`: PAL 17 insns, the twin is `fn_80023854`); `candidate`: the better partner lacks a proof (`better.why_not_repaired`), the pair is kept; `split`: the function of that name in one version is the two consecutive symbols of the other, the pair is kept |
| `name_pair_audit` | every same-name pair below opcode ratio 0.8 (module, name, ratio, sizes, size ratio, callees, verdict `repaired` / `split` / `candidate` / `kept`, the row class it has); `kept` = no better partner exists (an SDK function that changed between versions, or a function that is genuinely different) |
| `pair_candidates` | mutual best pairs of ratio >= 0.8 that no row uses, and, down to 0.6, those whose call graph proves them (`callgraph`: at least two callees all shared, the referrers the same): ratio, sizes, callees and callers agreement, `why` it is not a pair, the class of the two rows, `used_by_a_row`. Information only: no class, count or `differs_without_arm` depends on it |

The PAL twin is found by name (`config/GFZP01` symbols.txt address -> the PAL asm), else by a unique masked shape (mnemonics and registers,
numbers and symbols masked, unique on both sides, at least 4 instructions: `region_config.py` step 2). A twin by similarity is only recorded
(`similar`), never used for a class.

Numbers at this HEAD (summary of the file):

`usa_unlisted`, 889 USA symbols (the port's "898"):

| | identical | differs | pal_only | unknown | total |
|---|---|---|---|---|---|
| code | 124 | 313 | 0 | 135 | 572 |
| data | 0 | 0 | 0 | 317 | 317 |

Code by what the port holds (`host`) and by class (`arm`: the same file compiled with `-DVERSION_GFZP01` gives another code than with `-DVERSION_GFZE01`):

| host | identical | differs, no arm | differs, arm | unknown | total |
|---|---|---|---|---|---|
| strong, copy | 22 | 103 | 9 | 54 | 188 |
| strong, foreign block only (no pick) | 2 | 2 | 0 | 2 | 6 |
| strong, usa_block | 17 | 68 | 3 | 26 | 114 |
| weak USA fallback | 83 | 100 | 28 | 53 | 264 |

The 313 code `differs`: 298 by the retail asm (178 with the same mnemonics, where registers, numbers or branch targets differ; 120 with other mnemonics or another length), 1 by a `symbols.txt` size, 40 by a host PAL arm, 9 with a statement of `docs/NRO_REGIONS.md` (the sets overlap; for the title twins the asm compare decides and the statement is evidence: `fn_8_D630` / `fn_8_DA40`, which the two title paragraphs of the document describe differently, differ in 2 of 463 rows). Rows whose only mismatch is a symbol operand (a name pairing, a `+offset`, an `@suffix`: the `reloc-name` trap of lot 16) would stay `unknown`; **0 rows are in that case here**. `identical` needs the whole function exact, so a function that differs in one displacement of a data base register is `differs` even if its behaviour is the same: read `asm_diff.first` before concluding.

The 317 data symbols are all `unknown`: 250 have no PAL symbol of that name in `config/GFZP01` (PAL names the object otherwise), 62 have one with no size to compare, 5 one of the same size; bytes are not compared, so no data class is claimed (a `symbols.txt` size that differs would be `differs`: none does).

`pal_retail_only`, 299 PAL retail functions that no unit lists and no USA name pairs with (the asm of 2026-12-16): 49 `pal_only`, 246 `unknown` (the masked shape matches several functions, fewer than 4 instructions, or a USA function is 0.60 or more similar: the nearest is in `similar`), 3 `differs`, 1 `identical` (twin by unique masked shape). **8 of them have host C** (`host.file`: host-only definitions read against the asm, e.g. `fn_8003A7C4` in `GXTransform_pal57_r1.c`); the other 291 have none (`fn_8006A3A4`, `fn_80061D38`, `fn_80061DA8`, `fn_1_A721C`, `rgn_fn_1_A728C` among them).

`arm_files_outside_manifest`: `dol/axfx/reverb_hi.c` (2), `dol/axfx/reverb_std.c` (2), `dol/gx/GXAttr.c` (6), `dol/gx/GXInit.c` (5), `dol/sasnd/sasnd_ctrl.c` (2), `dol/sasnd/sasnd_fx.c` (1), `dol/sasnd/sasnd_voice.c` (2), `rel/title/_prolog.c` (1), `rel/title/operation_c.c` (3), `rel/title/title.c` (4).

How to use it: for a function the port gets from `usa_unlisted`, `class: differs` with `host.version_arm: false` means PAL retail code differs
and the host C is the same for both versions: **the fallback hides the difference** (the C has no PAL arm). With `version_arm: true` the
difference exists in the C and is reachable only if the file is compiled with `-DVERSION_GFZP01`: `arm_files_outside_manifest` lists the
files that carry such an arm and are **not** in the PAL manifest (`dol/gx/GXInit.c`, `dol/gx/GXAttr.c`, `dol/sasnd/*`, `dol/axfx/reverb_*`,
`rel/title/title.c`, `operation_c.c`, `_prolog.c`): a port that links their USA objects with `-DVERSION_GFZE01` loses the PAL arms the
decomp wrote. `identical` functions are safe to take from USA as far as their code goes.

What the file is not: `sweep.json` (version_sweep.py's output: alignment class, PAL-only text, owner decisions) lived in a lot's work copy
and is not in the tree; its reasons are not reconstructed. The classes come from the retail asm and the config. The PAL asm in
`build/GFZP01/**/asm` exists only for the ranges that were not C when that build last ran (`build.asm_newest`); a symbol that became C
since is listed by a unit and leaves `usa_unlisted` on the next run. JP has no table (`pal_differs.py --version GFZJ01` would need
`build/GFZJ01` asm, absent).

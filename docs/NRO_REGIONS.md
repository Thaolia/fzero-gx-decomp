# Three regions in one Switch executable: what the decomp provides, what is missing

The build model of the versions (units, `matching_for`, derived splits) is `docs/REGIONS.md`; this page is about packaging them into one port executable.

Owner question (2026-12-13): can one NRO carry USA (GFZE01), PAL (GFZP01) and JP (GFZJ01) and choose before the game starts?
The launcher already recognises the three disc IDs (`discscan.c`); the game code is compiled for GFZE01 only
(`compile_game.py`: `-DVERSION_GFZE01`, `BUILT_GAME_ID`). This page is the decomp side of that question.

## The manifest

`python3 tools/portable/version_manifest.py [--out FILE] [--version V] [--unverified V]` prints and writes, per version, the C files a
port compiles (relative to `src/`, with the module, the kind and the function count), the defines (`-DBUILD_VERSION=<index>`,
`-DVERSION_<ID>`), the SDK address table (`config/<ID>/ldscript.tpl`), the dtk module list of `config/<ID>/config.yml` and whether
`orig/<ID>` exists here. It applies configure.py's selection rules (`unit_matches`, `matching_for`, regional fragments), so it cannot
drift from what the decomp links; it exits 1 if a selected file is missing under `src/`.

## What it says (r810 after the PAL sweep, its second pass, the regional fragments and PAL round 2, 17,401 functions in USA)

| Version | files | units | functions built from C | share | disc here |
|---|---|---|---|---|---|
| GFZE01 (USA) | 3,881 | 4,389 | 17,401 | 100 % | yes |
| GFZP01 (PAL) | 3,587 | 4,385 | 16,503 | 94.8 % | yes |
| GFZJ01 (JP) | 405 (33 regional fragments) | 665 | 3,368 | 19.4 % | no |

By module after round 2 (PAL; JP is as in the sweep: `main` 38.0 %, `main_rel` 8.4 %, `customize` 8.4 %, `option` 1.3 %, `interview` 2.1 %, `title` 2.2 %, `profile` 0.5 %, the rest 0 % but `movie_module` and `car_colchg` 100 %):
`movie_module` 100 %, `car_colchg` 100 %, `sample` 100 %, `main` (the DOL) 77.4 %, `main_rel` 62.0 %, `story` 66.2 %, `sel` 47.4 %, `interview` 51.1 %, `option` 55.1 %, `title` 30.7 %,
`customize` 26.1 %, `profile` 14.1 %, and 0 % for `pilotpoint`, `winning`, `replay`, `movie`. After the sweep (before round 2) PAL was `main` 59.0 %, `main_rel` 13.3 %.
`main` 28.6 %, `main_rel` 7.4 %); the first pass (600 units) made it 24.0 % (4,174), the second pass (210 more units, lot 18) 27.4 % (4,773); the regional fragments of lot 19 (below) 28.0 % (4,871); PAL round 2 (lots 20 to 29, below) 56.9 % (9,896), with lot 24 60.8 % (10,579), with the owner's go for the 13 device-marked units (lots 30 and 31) 61.0 % (10,612; round 3 below: 63.2 %, 11,004; the commit message of 0088513a says 10,603 / 60.9 %, which is wrong: 10,579 + 21 + 12 = 10,612).

A USA-only unit is *not verified* for the other version, not *different*: PAL and JP build only the units that match their retail bytes
(`matching_for`, default every version) from the USA splits moved to their addresses, and the rest of their code is the retail object.
Where PAL differs from USA the fix is a regional fragment (`*_regional.c`), as for the 160 existing ones.

## The PAL sweep (r810, `tools/portable/version_sweep.py`)

The sweep ran in a work copy (`tools/portable/version_sweep.py`; it refuses the main tree). What it measured on PAL (GFZP01); the 600 units it verified
(first pass, lot 16) and the 210 of the second pass (lot 18, below) are enabled in `config/GFZE01/units.json` (`matching_for` gains GFZP01); the tables
in this subsection are the first pass unless a row says lot 18:

| Step | Units | Notes |
|---|---|---|
| USA units not selected for PAL | 3,924 | 3,850 USA-only + 74 USA/JP, of which 12 asm units are excluded (their `.s` is the USA split) |
| placeable (configure.py's delta rule + dtk's function sizes) | 1,263 (392 code, 871 data) | 2,661 are not (table below) |
| compiled for PAL (`-DVERSION_GFZP01`) | 1,263 | 0 compile errors: nothing in the placeable set has an `#if VERSION` that fails to build |
| 100 % by objdiff (code, data, relocations as objdiff compares them) | 964 (213 code units / 948 functions, 751 data units) | 299 do not (below) |
| also linked: dtk splits, `ninja build/GFZP01/ok` prints `16 files OK` | **600** (40 code units / 208 functions, 560 data units) | 363 refused by the link, 1 by dtk's split |

Share of the game built from C for PAL, version_manifest.py's measure (symbols of every unit, data units included), with the 600 units
enabled (`version_manifest.py`: 0 problems; GFZE01 and GFZJ01 unchanged):

| | before | after |
|---|---|---|
| total | 2,910 / 17,401 (16.7 %) | **4,174 / 17,401 (24.0 %)** |
| main (DOL) | 1,026 / 3,589 (28.6 %) | 1,841 (51.3 %) |
| main_rel | 767 / 10,374 (7.4 %) | 1,140 (11.0 %) |
| customize / interview / title / sel | 52 / 10 / 12 / 0 | 87 / 24 / 32 / 7 |

Code functions only (units that are not data; USA total 7,395): 2,697 (36.5 %) -> 2,905 (39.3 %). The other 4,106 code functions are not
verified for PAL; the sweep says why for each unit (`sweep.json`).

### Second pass (r810 lot 18): 210 more units, 27.4 %

Measured in fresh work copies of HEAD fe6f680f, each result by `ninja build/GFZP01/ok` + `dtk shasum -q -c config/GFZP01/build.sha1` (`16 files OK`):

| Step | Units tried | Units verified | How |
|---|---|---|---|
| the 146 "nm-predicted" code units (lot 16's predictor) | 146 | **144** (144 code units, 466 functions) | 134 link as they are; 10 need `pool_for.GFZP01` (below). 2 stay out: `main_rel/car_test_b/fn_1_7E8F4.c` (calls `fn_80072014`, which PAL's symbols place between two anchors that moved by +5644 and +5700: PAL inserted 56 bytes of code there and the address cannot be derived from names) and `main_rel/background_c/fn_1_9E14C.c` (`lbl_1_bss_6EA88`, named by the linker, not mapped) |
| layout-flagged units whose size differs only by trailing padding (`layout: .X is 0xN bytes compiled, 0xM in the retail object`) | 69 (39 DOL, 30 REL) | **66** (65 data, 1 code; 133 functions) | `--no-layout`, one link round, then the decomp's own halving. Refused: `dol/data/Reschedule.c` (main.dol differs), `main_rel/data/lbl_1_bss_8E520.c` (main_rel differs), `main_rel/sound/fn_1_A02F0.c` (`fn_1_A04C4` undefined) |
| layout-flagged units whose compiled section is more aligned than the retail start (`aligned 16/32 compiled, starts at 0x...`) | 64 | 0 | not link-tested: mwld would move the section, so the DOL / REL layout after it drifts (`RunQueue.c` was the measured case in lot 16). Rule-based, not measured one by one |
| 49 `reloc-name` code units | 49 (14 with every name pair addable) | **0** | see below |

PAL after both passes: `version_manifest.py` 4,773 / 17,401 (27.4 %), 0 problems; code functions only 3,380 of 7,395 (45.7 %; data functions 1,393). GFZE01
unchanged: `16 files OK`, all 4,750 compiled USA objects byte-identical to the main tree's, `fzgx lint` 0 findings, `devicecheck.py --expect 777` 777.

What the pass corrected in lot 16's reading:

- **The nm predictor was wrong for 144 of its 146 drops.** `unresolved` (version_sweep.py) listed every undefined symbol of an object, including the ones
  that only the `.fzgxpool` layout primer references (`fzgx_pool_*`, `*_fzgx_bss_layout`, `...bss.0`: mwld ignores that section and `poolfix`
  empties it, on USA as on PAL) and the linker-script symbols (`_stack_addr`, `__ArenaLo`: `ldscript.tpl` defines them). It now reads the relocation
  targets (`objdump -r`, minus `[.fzgxpool]`) and the `ldscript.tpl` names. The "99 private literal pools need `pool_for.GFZP01`" figure was a
  false reading: the unit's `pool` map names USA retail symbols, and PAL's `symbols.txt` already carries those names at the PAL addresses
  (107 of the 137 maps translated for the pool units equal the USA `pool` map). Without any `pool_for`, 134 of the 144 link.
- **10 units need `pool_for.GFZP01`** (the `pool` map binds a USA name PAL does not have): `background/fn_1_9C724.c`, `background/fn_1_9CC40.c`,
  `bg_common/fn_1_103264.c`, `bg_common/fn_1_1050D0.c`, `phys/fn_1_DEDC4.c`, `phys/fn_1_DF2A4.c`, `bg_win/fn_1_15DFD4.c`, `effect_car/fn_1_6DD68.c`,
  `ghost/fn_1_EE530.c`, `ghost/fn_1_F23E8.c`. The maps are derived, not guessed: each USA name is moved to PAL by the delta of the named symbols
  on both sides of it (`config/GFZE01` against `config/GFZP01`) and bound to the PAL symbol dtk's own analysis puts at that address; the link hash is the gate.
  Two of them bind into the middle of a PAL function (`fn_8006E294` -> `fn_8006E250+0x44`, `fn_8006E2B0` -> `fn_8006E250+0x60`): PAL's symbol table
  has one function symbol (`fn_8006E250`) covering the addresses where USA names `fn_8006E294` and `fn_8006E2B0`, and the call lands at the same address; both link byte-exact.
- **`reloc-name` was a misreading: none of the 49 units is a naming job.** `name_tokens` read the `x` of a hex immediate (`0x2b4`) as a symbol name. Every one
  of the 49 has displacement differences as well: 21 have no relocation difference at all, 27 differ in relocation names only (plus the displacements), one in addends (`ghost/fn_1_EF978.c`). Example `ghost/fn_1_EEB44.c`:
  `stw r0, 0x2b4(r30)` against `0x1d8(r30)`, PAL's data layout behind a base register. The 24 distinct USA -> PAL name pairs are 1:1 and 15 of them
  were added to a work copy's `config/GFZP01` symbols.txt (the other 9: sizes differ in USA and PAL, a PAL name is already given, or the USA name is a
  PAL auto name of another object); with them the 49 stay at 600 -> 600 verified (5 refused before the link, 34 for a missing name or `pool_for`, 10 by hash), and
  the 14 units whose every pair was added are all refused too (4 before the link, 10 by hash; the one inspected, `ghost/fn_1_EEB44.c`, still differs in the displacement rows). Nothing was added to `config/GFZP01`. These units are regional-fragment work,
  not renames; the regex is fixed, so the next `report` puts them in `reloc-addend` / `reg`.

Why the unplaceable units cannot be tried yet (2,661 units; `plan` reasons):

| reason | code units | data units | meaning |
|---|---|---|---|
| `noname` | 53 | 2,405 (main_rel 2,204) | no symbol of the unit's range is named in `config/GFZP01/**/symbols.txt`: nothing anchors the address move. This is the whole data side of main_rel |
| `size` | 84 | 24 | a function (or object) of the range has another size in PAL, or a moved edge would cut one (dtk refuses it): the unit cannot match as a whole, it is a regional-fragment case |
| `shift` | 23 | 19 | the named symbols of the range move by different amounts (PAL inserted or removed code inside the range) |
| `covered` | 37 | 1 | the moved range overlaps one that a regional fragment or a verified unit owns |
| `asm` | 12 | | assembly unit |
| `malformed` / `nosplit` / `split` | 1 | 2 | `splits.txt` has two headers in one block (`dol/data/DummyCommandBlock.c`, configure.py would exit); a unit with no split; one refused by dtk |

Why 299 placeable units do not match (units; `report` causes, from the instruction rows of `objdiff-cli diff` of every function below 100 %):

| cause | code units | functions in them | meaning |
|---|---|---|---|
| `reloc-name` | 49 | 88 | same code, only symbol names differ: PAL's symbol is named otherwise (auto name `lbl_3_data_1A40` where USA says `lbl_3_data_35A8`). Lot 16 read this as a naming job; lot 18 measured that it is not: every one of the 49 also differs in hex displacements (second pass above), 0 gained |
| `reloc-addend` | 46 | 77 | same code and names, an offset into a section symbol differs: PAL's data layout (a PAL-specific value or an array of another length) |
| `reg` | 42 | 194 | same opcode, operands differ, no relocation on the row: registers, immediates, branch targets. **Register allocation was not separated from constants and offsets**; the rows looked at are constants and section-base displacements (`replay_mode.c` `li r5, 0xaa` against `0xa9`: a PAL constant; `_epilog` `addi r5, r31, 0x2d40` against `0x11dc`), which same source and compiler do not change by allocation. Splitting the bucket needs the sweep build state again (`enable`, `build`, `report`, then `finalize` with the saved drop files) |
| `insn` | 2 | | a real code difference: `live_camera/fn_1_F3D0.c`, `pilotpoint.c` (10 functions, 99.96 % and up) |
| `data` (a data section below 100 %) | 40 | | |
| data units | 120 | | `.sbss` 37, `.bss` 36, `.data` 33, `.rodata` 6, `.sdata` 5 |

Why 364 of the 964 objdiff matches are not in the 600 (363 refused in the link run, 1 by dtk's split). **600 is a verified lower bound: only 18 of
the 364 were refused by a link or hash measured on that unit; 345 were dropped by a predictor and never linked on their own.** The reason is in
`link_dropped.json` of the sweep output directory (`.fzgx/portable/sweep` of the work copy, not committed); the classes:

| how it was dropped | code / data units | what it is |
|---|---|---|
| static, before the first link: section size or alignment differs from the retail object (`layout:`) | 3 / 131 | conservative: a size that differs only by trailing padding is flagged too. 131 data units match at 100 % by objdiff and may well link; lot 18: the 69 whose size differs by trailing padding were link-tested (66 verified); the 64 flagged for alignment were not (second pass above) |
| static, before the first link: a PAL symbol inside the range is not defined by the compiled object (`symbol ... is not defined`) | 21 / 44 | interior labels dtk names (and other splits reference) that the object does not define. A first-sweep cross-check found 51 of 65 such units also named by link errors |
| nm-predicted (`undefined X (no module defines it)`): one link error showed that a compiled object leaves a symbol undefined, every unit whose object has an undefined symbol that no retail object of PAL and no other unit defines went in the same round | 146 / 0 | lot 18: a predictor error (primer-only and linker-script symbols were counted), 144 of the 146 link; 10 need `pool_for.GFZP01` (second pass above) |
| link-measured: a linker `undefined` that names the unit | 3 / 12 | |
| link-measured: DOL layout drift read from main.elf | 0 / 2 | `dol/data/RunQueue.c` (-0x8F8 bytes: mwld dead-strips the object's other symbols, PAL's symbols.txt has no `force_active` for them) and `TRK_Use_BBA.c` |
| link-measured: hash by halving / dtk's split | 0 / 1, 0 / 1 | `dol/data/lbl_801A6F40.c` makes main.dol differ; `dol/data/lbl_8012B6F8.c` leaves 8 bytes between two data splits (dtk: `Unsplit data in .data`) |

So the PAL work in order of return (lot 18's measurements): (1) regional fragments for the near misses below (the 49 `reloc-name` units are among them: PAL's data layout moves struct
fields behind base registers); (2) name the PAL symbols for the `noname` data (2,405 data units, 53 code units) and the 21 `symbol ... is not defined` code units; (3) `force_active` and scope attributes in
`config/GFZP01` for the remaining data units; (4) the 64 alignment-flagged data units, only if their retail start can be aligned.

Regional-fragment candidates (code units that do not match because of `reg` / `insn` / `reloc-addend` rows): 90 units, 124 functions at >= 95 %
(114 of them at >= 99.9 %). Largest groups: `pilotpoint/pilotpoint.c` 10 (insn), `replay/replay_mode.c` 5, `customize/customize/fn_3_ACF4.c` 4,
`main_rel/sel_static_disp/fn_1_13F72C.c` 4, `profile/profile/fn_16_18CC.c` 4, `interview/interview/fn_17_4858.c` 3, `dol/dvd/dvdfs.c` 3,
`main_rel/sound/fn_1_A4BC8.c` 3. The full list is the end of `version_sweep.py tables`.

### Regional fragments for the near misses (r810 lot 19): 12 units, 98 functions, 28.0 %

The near misses of the sweep are not naming jobs and not register allocation: the rows are the PAL values of the same C (assert line numbers, masks such as
`0x28000000` -> `0x24000000`, data-layout offsets) and the names PAL's symbol tables give the same objects. A PAL fragment is the existing mechanism
(`config/GFZE01/regional_fragments.json`, `matching_for: [GFZP01]`, `regional_split` = the USA split lines): a copy of the USA blocks of the unit in a
`<tu>_pal_regional.c` (block units: the TU's prologue is copied with the device-marker items removed, a block that needs one is not cut) or, for a unit that is
one whole source file, a copy `regional/<file>.c` named by the fragment's own `source` (a pool unit leaves the compile groups by `source`; `compile_source`
does not take it out, which is why these fragments do not use it). The values in the copy are PAL's, read from the PAL retail object: the objdiff rows of the
unit (our immediate or displacement against retail's) and the relocation tables of our object against the retail object of the range (`objdump -r`). The
symbol names PAL gives otherwise (auto names such as `lbl_17_data_66224` where USA says `lbl_17_data_63E50`, `bootInfo_801A9D78`, `fn_4_BBB0` for a function the
unit defines) go in the fragment's `pool` map (`tools/fzgx/poolfix.py`: a value `=NAME` renames a symbol the unit defines).

Measured in a work copy of HEAD 10416c4a: `ninja build/GFZP01/ok` prints `16 files OK` and `dtk shasum -q -c config/GFZP01/build.sha1` exits 0 with the 12 fragments;
`version_manifest.py` 0 problems, GFZP01 4,871 / 17,401 (28.0 %), code functions 3,478 of 7,395 (47.0 %); GFZE01 and GFZJ01 unchanged (the fragments are not read for
USA), `devicecheck.py --expect 777`, `fzgx lint` 0 findings.

| unit | functions | what PAL differs in |
|---|---|---|
| `dol/dvd/dvd.c` | 45 | the assert line of two functions (USA `0x287`, PAL `0x28a`); PAL names `bootInfo_801A9D78`, `DVDInitialized_801A9DB0`, `FirstTimeInBootrom_801A9DAC`, `lbl_801A9934` |
| `dol/dvd/dvdfs.c` | 14 | assert lines of three functions (`0x2e6` -> `0x2ea`, `0x32c` -> `0x330`, `0x17b` -> `0x17f`, ...); names `lbl_801A9920`, `lbl_801267E8`; the function PAL names `fn_8001804C` (a callback table of the SDK refers to it) |
| `rel/option/_prolog_c.c` | 10 | the constant `0x28000000` -> `0x24000000` (`lis r3, 0x2800` -> `0x2400`); two function names (`fn_4_BBB0`, `fn_4_BBF4`) |
| `rel/title/name_entry.c` | 3 | the assert line `0x562` -> `0x5ca`, names |
| `rel/main_rel/sel_static_disp/fn_1_13F72C.c` | 11 | four constants of four functions (`0x14f9` -> `0x1524`, `0x150b` -> `0x1536`, `0x1528` -> `0x1553`, `0x153e` -> `0x1569`) |
| `rel/interview/interview/{_prolog,fn_17_3160,fn_17_3E08,fn_17_602C}.c` | 10 | assert lines (`0x81d` -> `0x831`, `0x9e8` -> `0x9fc`, `0xed7` -> `0xeeb`, `0x240` -> `0x254`, `0x241` -> `0x255`), `0xc5` -> `0xc6`; names `lbl_17_data_66224`, `lbl_17_data_66750`, `lbl_17_data_6674C` |
| `rel/main_rel/sel_static_disp_c/fn_1_14F344.c` | 3 | one offset (`0x24c4` -> `0x2510`), name `lbl_1_rodata_CF48` |
| `rel/main_rel/live_camera/fn_1_FA84.c` | 1 | `0x5c0`..`0x5c2` -> `0x605`..`0x607` |
| `rel/title/operation_c/fn_8_FC5C.c` | 1 | five offsets (`0xa0` -> `0x210`, `0xc8` -> `0x238`, ...), names `lbl_8_data_13898`, `lbl_8_rodata_10D0`, `fn_8_DA40` |

What stays open, with the reason measured (`$S/lot19/notes.md` has the unit list):

- objdiff's 100 % is not the gate: it matched `lbl_17_data_6437C` against `lbl_17_data_66750` (same bytes) and only the link (`Failed to find symbol ... in any module`) said no.
  The relocation tables of the object and of the retail object of the range are the check that found them; run the link.
- `rel/replay/replay_mode.c` (19 functions) and `rel/pilotpoint/pilotpoint.c` (68 functions): objdiff 100 % with the PAL constants (`0xa7` -> `0xa8`: an id shifted by one) but
  the files carry 5 and 9 device markers (a copy would raise 777 to 791), and the object is not the retail one: our `.text` is `0x84` bytes larger (the static `menu_panel` is
  a function of ours, absent in PAL), so they are not closable by constants.
- 68 further near-miss units (of the 89 of the list; 12 landed, 9 below) whose rows are data-layout offsets inside a section scaffold (`fn_3_5500.gap_BC[0xE80 - 0xBC]`, `_prolog.c`) or the shared literal pool
  (`lfd f29, 0x98(r30)` -> `0xa0`, `toolkit_b.c`, `profile.c`): PAL's object sizes and pool order differ, the primer and the gaps need PAL's layout object by object.
- 9 units not cut: 6 whose blocks or prologue carry a device marker: `fn_3_ACF4.c`, `fn_17_4E50.c`, `fn_1_F6A8.c`, `fn_1_A2A70.c`, `fn_1_A4BC8.c`, `fn_16_18CC.c`; `OSResetSW.c` (a
  mask and a split symbol that PAL names apart: `lbl_801A67E8+0x4` is `lbl_801A9C9C`).

### PAL round 2 (r810 lots 20 to 29): 28.0 % -> 60.8 %

Ten agents worked ten disjoint lists of the unplaced units in work copies of HEAD 8556d5ac (lot 24, the alignment-flagged and `symbol ... is not defined` units, reported after the first nine had been integrated (e72c1fb0, 56.9 %) and was merged in a second commit, 60.8 %). Each lot passed its own gate (PAL `16 files OK` and `dtk shasum` 0, USA `16 files OK` and all 4,750 compiled
USA objects `cmp`-equal to the main tree's, `fzgx lint` 0, 777 devices); the nine delivered patches were then merged by script into one copy, which passed the same gate, and applied to the
tree, where `gate.py` passed (166 s). Gains are the lots' own measurements added up: they equal the merged copy's manifest (4,871 + 5,025 = 9,896; with lot 24, +685 less 2 for a fragment dropped at the merge, 10,579).

| lot | what | PAL functions gained | how |
|---|---|---|---|
| 20 | DOL `noname` units (137) | +154 (104 units) | PAL address found by content (USA bytes, relocations masked, searched in the PAL `main.dol`), PAL symbol named with the USA name in `config/GFZP01/symbols.txt` |
| 21, 22 | `main_rel` `noname` data (2,188 units) | +1,965 / +1,825 (782 / 826 units) | same, in the PAL `main.rel`; 992 + 928 units have a unique full-length match, the others are placed by the object order between named neighbours; 857 of 857 symbols HEAD already named agree with the content-derived addresses |
| 23 | `noname` of the other modules + the 22 `symbol ... is not defined` units | +223 (74 units) | the second class is one cause: the PAL range holds a dtk auto name where the object has the USA name; the PAL-side rename (`USA_NAME = .sec:0xADDR`) or `pool_for` `=NAME` fixes 17 of 22 |
| 25 | `customize` near misses | +37 (28 fragments) | regional fragments with PAL's layout offsets and pool primers rebuilt from PAL's `.rodata` (`customize.rel` equals the retail sha1) |
| 26 | near misses of interview / profile / sel / title / main_rel | +49 (24 fragments) | same; `fn_16_4E90` converts `2.0f / (u16)fn_1_486C4(...)` (PAL: unsigned 16 bit) |
| 27 | DOL `size` units (42) | +229 (63 fragments) | sub-interval fragments (`regional_split` = the contiguous identical functions, `source` = a copy of the USA file without the others); `dvdlow.c` as natural C (`DVDLowClearCallback` clears `WaitingCoverClose`, `size:0x1C`) |
| 28 | REL `size` units (42) | +394 | PAL has no `size:` on its data objects, so dtk stretches them to the next symbol: 7 `size:` lines and renames in `config/GFZP01` place 5 whole units; new "code only" fragments (101, 330 functions, data stays the retail object's); 9 fragments that overlapped the new whole units lose GFZP01 |
| 29 | `shift` and `covered` units (80) | +149 | 28 whole units replace the fragments that owned part of their range; 59 fragments lose GFZP01; `fn_80072014` is `rgn_fn_80073620` in PAL (the relocation of the PAL object of the range at the same offsets), which also unblocks `car_test_b/fn_1_7E8F4.c` |
| 30 | the 3 device-marked `customize` units of lot 25 (owner go, "go pour les 10 unites interview et customize") | +12 (3 fragments) | `_epilog.c`, `fn_3_ACF4.c` (10 functions), `toolkit_b/fn_3_2BFB4.c` as PAL copies that keep the marker line of their USA block: 777 -> 780 devices (the marker is a real compiler-steering construct: the `EPILOG_*` and `TB_*` data views, `#pragma opt_common_subs off`); PAL values as in lot 25 (`.data` object at 0xC8 ends at 0x2CC8, assert lines +0x25, pool members 0x234/0x434/0x694, `0x24000000`) |
| 31 | the 10 `interview` units of lot 26 that need marked prologue items (owner go, same words) | +21 (10 fragments) | the prologue groups `IV_DATA`, `IV_S16` / `IV_P` / `IV_STR` and `FONT_COLOR_ARG` are copied with their marker lines into `interview_pal_regional.c`: 780 -> 784 devices (781 alone); every unit 100 % by objdiff and by the PAL link. The `IV_DATA` host branch in that copy still uses USA address thresholds, so a host build of PAL would land in the wrong objects with PAL's +0x23D4 offsets: drop it before a PAL host build (nothing compiles that file today). r840: for six functions (`fn_17_3F0`, `2D5C`, `48D0`, `66C0`, `6B2C`, `6D60`) PAL = USA + 0x23D4, so the USA thresholds are wrong for them in a host build of PAL |

What the merge needed (so the next round does not rediscover it): the lots' own copies each named PAL addresses with USA names, and a pool map elsewhere still pointed at the old dtk auto name
(`lbl_1_bss_6F730`, `LastResetEnd_801A9D18`, ...): seven entries were dropped (the key is now the PAL name itself) and three `...data.0` entries were pointed at the new name. After merging all lots,
build PAL once and read the link errors: they name the pair. `version_sweep.py`'s size probe is only refreshed by the mtime of `config/GFZP01/symbols.txt`, so `touch` it after editing a module's
`symbols.txt` (two lots lost over a thousand units to that stale probe); `layout_risks` reports only the first reason per unit; `verify` overwrites `plan.json` with the bisect state. None of these is fixed in the tool.

What stays open, measured:

- **Alignment** (lot 24 lowered `aligned(N)` to the PAL address's lowest set bit in 55 data fragments, which closes the `.sbss` / `.bss` units; the rest is about 500 `.data` units of lots 21 and 22): the PAL start address is 4 mod 8 and MWCC's `.data` section alignment is always 8 (`aligned(1/4/8)` and `pack(1/4)` all give `2**3`); enabling them together made `main_rel.rel`, `customize.rel`
  and `profile.rel` differ. Closing it needs one object of the run at an 8-aligned PAL address or a new mechanism: owner decision.
- **Content differs in PAL**: 53 units of lot 23 (the cheapest, `custom_memcard/fn_1_1312F0`, differs in four `lis` constants), the 12 language-table units and 59 USA-only language-string units of `main_rel` (`GER`/`FRE`/`SPA`/`ITA`), SDK build-stamp strings, GX (`GXData` +0xB8 from 0x410),
  `CARDStatEx`, `GXPerf`, `sasnd_fx`: regional-fragment or matching work.
- **Collapsed REL TUs with data of their own** (`game` 133 functions, `rob` 55, `toolkit` 34, `winning` 39, `title` 30, `load` 25, `screen_effect_b` 21, `emblem` 17): their PAL text matches by content but the old regional prologue plus the USA blocks does not compile (three tries of three); text-only pieces are needed.
- **Needs an owner go** (each would raise the 777 devices, or touches `config/original_assembly.json`): 13 + 65 DOL functions behind marked macros (777 -> 792 at least),
  9 block-level markers (`fn_17_4E50`, `fn_1_F6A8`, `fn_1_A2A70`, `fn_1_A4BC8`, `fn_16_18CC`, `fn_1_9BBE4`, `fn_1_EB8F4`, `fn_1_ED540`, `fn_1_14A328`), `replay_mode.c` and `pilotpoint.c` (14 markers; PAL has 0x84 fewer bytes of code), 17 asm bodies of lot 27 refused by lint A3 (the registry is keyed by path; their sha256 equal the registry's) and 4 asm functions of lot 29 (`InitMetroTRK`, `_BBA`, `fn_80024E6C`, `fn_80025004`), `camera_c/fn_1_B870`.
- **`lbl_80095EC0`** (DOL): placed, but `assets/lbl_80095EC0.inc` is extracted by `config/GFZE01/config.yml` and `config/GFZP01/config.yml` has no such entry.
- **Weakest evidence**: 31 lot 20 units rest on content inside a named-neighbour window only (sdata2 constants 0.0, 1.0, 3.0: the link cannot tell two identical 8-byte slots apart); the PAL `.bss` placements of lots 21 to 23 rest on the relocation chain and named neighbours, since `.bss` has no bytes.
- **Audit**: the PAL copies repeat USA findings under their own paths (379 new rows at `med` or above, 391 of the 422 path mentions in regional copies; the three outside them are `T-narrow` rows for `lbl_3_bss_21960` passed through `u32` in `CARDUnlock.c` and `archive.c`, USA files this commit does not touch; not investigated); the baseline was refreshed, none of the new rows is triaged. Nothing here is compiled by the port yet.
- JP is untouched: no JP mark was added or changed (no `orig/GFZJ01`).

### Lot 24 (PAL round 2): the "symbol not defined" and alignment-flagged units, +685 alone (5,556 / 17,401 on 8556d5ac), 10,579 with the other lots

The 107 units that the second pass left as predicted (43 whose static check said `symbol ... is not defined by the compiled object`, 64 flagged `aligned 16/32 compiled, starts at 0x...`)
were link-tested one class at a time in a work copy of HEAD 8556d5ac (`ninja build/GFZP01/ok` + `dtk shasum -q -c config/GFZP01/build.sha1`; GFZE01 unchanged, 4,750 USA objects byte-identical,
777 devices). Result: PAL 4,871 -> **5,556 / 17,401 (31.9 %)**; code functions 3,478 -> 3,670 of 7,395 (49.6 %).

- **The "symbol not defined" check over-predicts and is not a reason by itself.** 40 of the 43 link. The dtk analysis of PAL names interior labels that the compiled object does not
  define; what matters is whether another object references that name. Four classes, each measured by the link:
  1. *PAL auto name against USA name* (25 units, 239 symbols): the retail PAL objects refer to `lbl_1_data_46170` (dtk's name at the PAL address) and the object defines the USA name
     (`lbl_1_data_3DCA0`) at the same offset: `rel make` stops with `Failed to find symbol ... in any module`. Fix: `pool_for.GFZP01` with `USANAME: =PALNAME` (poolfix renames the definition; the
     PAL symbol is the one dtk's analysis puts at start + offset of the object, same section; where dtk sizes the PAL symbol as one object for several USA symbols the address decides).
  2. *Compiler locals* (jumptables `jumptable_1_data_33EC`, string literals `@149`): referenced only by the unit itself; nothing to do (the link is the gate).
  3. *USA name equal to a dtk auto name at another PAL address* (`multiply-defined lbl_1_data_1DABC`, `screen_effect/fn_1_727BC.c`): two `rgn_` lines in `config/GFZP01/main_rel/symbols.txt`
     (the convention of `tools/region_config.py`, REGIONS.md) rename the PAL auto symbols.
  4. *USA interior labels of the DOL* (`fn_8006E2B0`, `lbl_8006D2AC`, `lbl_8006D8E4`, `mathutil_mtxA_rotate_z_s_c`, `lbl_8006D89C`): `pool_for` binding `fn_8006E250+0x60` etc. (second pass), or, for
     `main_rel/shadowmap.c` (private literals, so poolfix cannot empty `.rodata`: the build fails), a `lbl_8006D89C = .text:0x8006EE88; // type:label` line in `config/GFZP01/symbols.txt`
     (USA has the same label).
  Refused: `data/lbl_1_data_3E538.c` (plf `.data` +4 at the unit, PAL start `0x46AE4`; still +4 with the alignment lowered, see below), `data/lbl_1_bss_8E540.c` (`.bss` +16, and `lbl_1_bss_8E548` falls in an 8-byte hole
  between two splits because the neighbour `lbl_1_bss_8E548.c` is not a PAL match), `sel_static_disp/fn_1_13FB24.c` (`main_rel.rel` differs; the plf shows +8 at `lbl_1_data_45230.c` `.data`, cause not isolated).
  40 units: 17 code units (192 functions), 23 data units (390 symbols).
- **The 64 alignment-flagged units, measured.** Plain (USA source as it is) none links: 34 DOL `.sbss` units: 27 `main.dol` hash (each alone, halving), 7 `undefined` (a symbol in an 8..16-byte hole
  that dtk makes no auto split for; for `lbl_801A6C60.c` the neighbour `lbl_801A6C58.c` is not an objdiff match for PAL, the other six were not checked one by one); 28 `main_rel` units (26 `.bss`, 2 `.data`) and 2 `title` `.bss`: each alone makes `main_rel.rel` / `title.rel` differ, the plf
  address of the unit's first symbol moves by 8, 24, 16... bytes (`.bss` padding in front of it; every later symbol follows). Cause: the USA data import writes `__attribute__((aligned(32)))` (the USA
  address's alignment, e.g. `lbl_801A66E0`) and mwld pads the section to it; the PAL retail start (`0x108`, `0x801A9B88`) is not aligned so, i.e. the retail object had no such alignment.
- **Fix: PAL data fragments with the alignment lowered.** `src/<dir>/regional/<unit>.c` = the USA file with every `aligned(N)` set to min(N, lowest set bit of the PAL address of that symbol); fragment
  entry as the lot 19 ones (`matching_for [GFZP01]`, `data: true`, `regional_split` = the USA split with `align:` lowered, `pool` for renames). Nothing else differs from the USA file (checked by
  diff with the numbers masked). **55 fragments: 27 DOL `.sbss`, 26 `main_rel` `.bss`, 2 `title` `.bss`**, `16 files OK`. Left: the 7 DOL units above (holes), and 2 `main_rel` `.data` units
  (`lbl_1_data_2CC30`, `lbl_1_data_3E530`) and `lbl_1_data_3E538`: `.data` +4 still with `aligned(4)` (the object's own alignment is 8, cause not isolated).
- **How to read a refusal in the REL**: link with the candidates and compare, per unit, the plf address of its first symbol with the PAL address (`delta`); a unit where `delta` changes against the
  previous unit padded the section (a victim after it keeps the new delta without padding itself). `dtk rel make` reports `Failed to find symbol X in any module` for a name the retail objects
  need and no object defines; the hole case shows as `undefined: 'X'` from mwld for the DOL.


Merging lot 24 with the others found two cross-lot collisions, both in the config and not in the code: its `pool_for` entry `lbl_1_data_6D0C: =lbl_1_data_78F4` (unit `lbl_1_data_6CA0.c`) renamed the object to dtk's old auto name, but lots 21 and 22
now name that PAL address `lbl_1_data_6D0C` and the auto name is the USA name of another unit (`multiply-defined`): dropped; and its fragment `dol/data/regional/lbl_801A6C00.c` (PAL `.sbss` 0x801AA0D0..0x801AA0D8) leaves an 8-byte hole once lot 20 enables `lbl_801A6C10` at 0x801AA0E0, so
the retail `GXCPInterruptHandler` object refers to an undefined `lbl_801AA0D8`: the fragment (2 symbols) was dropped. After merging lots, link PAL and read the errors.

### PAL round 3 (r810 lots 32 to 37): 61.0 % -> 63.2 %, 63.6 % with the add-ons

Six agents on the residuals the round 2 reports measured, work copies of db0e9e87; the six patches were merged by script (`merge.py`: units.json three-way, fragments per entry, `symbols.txt` by diff ops) and gated together without a collision this time
(PAL and USA `16 files OK`, 4,750 USA objects cmp-equal, 784 devices, `gate.py` --devices 784). Gains add up exactly: 10,612 + 84 + 80 + 75 + 55 + 69 + 29 = 11,004.

| lot | what | PAL functions gained | how |
|---|---|---|---|
| 32 | `main_rel/game.c` (158 functions, 133 identical in PAL) | +84 (21 code-only fragments, option A) | text-only fragments with static and inline helpers redefined inside the blocks that use them; `chk3.py` compares only the fragment's own functions |
| 33 | `rob.c`, `load.c`, `customize/emblem.c` | +80 (21 fragments) | the TU's data definitions are kept as a scaffold plus a `.fzgxpool` primer for the `.bss` order (an `extern` declaration addresses the data off the wrong base: 12 of 21 fragments failed that way); `relmap_k.py` builds each pool map from the retail relocation tables |
| 34 | `toolkit.c`, `winning/_prolog.c`, `title/_prolog.c`, `screen_effect_b.c` | +75 (30 fragments) | code-only fragments with `extern` data (68), seven scaffold fragments of `winning`, 11 `blr` stubs named by PAL symbol lines |
| 35 | the `size` residuals of lot 28 (option, sel, story, ranking_b, rep_memcard) | +55 (36 fragments) | the section scaffold of lot 33 for the TUs addressed off one base register; `gapfix.py` inserts `fzgx_gap_*` filler objects until each `.data` / `.rodata` object has the USA offset |
| 36 | DOL libraries: GX and `lbl_80095EC0` | +69 (28 fragments + 1 unit) | `GXData` is version-keyed in `include/dolphin/gx/GXPriv.h` (PAL has three texture-region arrays and no `nextTexRgn` counters, size 0x5B0): 30 functions need only the header, 15 are a `__rlwimi` spelling (PAL's later SDK), 23 are natural C; `config/GFZP01/config.yml` gets the `extract:` entry for `lbl_80095EC0` (bytes equal at shift 0x1EE0) |
| 37 | content-differs units (sound, custom_memcard, rep_memcard, spline_e, one title data unit) | +29 | four whole `sound` units (`sound.c` already carries the PAL source, the units were refused for function sizes and missing PAL names: config only), seven code-only fragments, `rep_memcard` (PAL wraps two values in `fn_80008E30`) and `spline_e` `fn_1_FA61C` (`|= 1` where USA has `&= 0xfe`) as natural C |

Add-ons (owner go, 2026-12-14, "go intégrer les patchs"): three patches that had been held are applied on top, **11,004 -> 11,062 of 17,401 (63.6 %)**, 802 devices (`gate.py --devices 802`), USA bytes unchanged (4,374 MWCC units compared with the baseline, 0 differ), PAL and USA `dtk shasum` 16/16:

| lot | add-on | PAL functions | devices |
|---|---|---|---|
| 32 | `lot32_devgo.patch` replaces option A: `game.c` as 18 whole-TU fragments (`game_pal32k_regional.c`: the USA TU, every function outside the fragment's run placed in `.fzgxpool` through `FZGX_IN(i)` windows given by `-DFZGX_LO` / `-DFZGX_HI`, the data defined so retail's one-base addressing and literal-pool order come out); 133 of 158 functions, the 21 code-only fragments and `game_pal32_regional.c` are removed | +49 over A (84 -> 133) | +14 (784 -> 798): the 14 marker lines of `game.c` |
| 36 | `lot36_ax.patch`: PAL's `AXPB` is 0xF4 bytes (`pad[25]`, `AXVPB` 0x22C) under `VERSION_GFZP01` in `include/dolphin/ax.h`; `AXOut` 3, `AXVPB` 2, `delay` 2 as 4 fragments, `fn_80022EA4` / `fn_80025C70` get their PAL sizes in `config/GFZP01/symbols.txt` | +7 | 0 |
| 37 | `lot37_trial_sel_markers.patch`: `sel_static_disp` `fn_1_136174` and `fn_1_13A9B8` (PAL reads `if (id != 5) return;` where USA has `id == 0`), 2 fragments, the prologue items they need carry 4 markers | +2 | +4 (798 -> 802) |

The whole-TU fragment (lot 32) is not a `compiler-diff device` marker: the `.fzgxpool` redirect is scaffolding of the same kind as the pool primers (`devicecensus` counts primers, `devicecheck` does not). The 24 `game.c` functions with PAL values (a data layout that is not a constant shift) and `fn_1_2F294` (other size) stay out.
`portcheck` is not part of this gate (as in the round-3 gate): `regcheck` compares HEAD's text with the working tree, a new fragment file has no HEAD object and is reported as `DIFF`; the bytes of every fragment are proven by the PAL `dtk shasum`, and the GCC / ppc32 probes of the new files are `OK`.

Still waiting for an owner decision: the device-marked blocks of every lot (`rob.c` 11, `winning` / `title` 7, `custom_memcard` 5, `sound` 4, DOL `GXInit` / `avdisp_*` / `msghndlr` / `render_util` / `game_main_disc`), the `GXGetViewportv` and `targimpl` asm hoists, the 17 + 4 asm bodies that lint A3 refuses.
Decisions that were taken as the owner's existing ones (primers and gap objects stay unmarked, like the `.bss`-order primers of lots 25 and 33): the scaffold data of lots 33, 34, 35 and the `fzgx_gap_*` objects of lot 35 (13 gap objects and 7 primer functions in 5 files); if they are counted, `lot34_extern_only.patch` gives lot 34 without them (+68 instead of +75).

What round 3 measured (so the next one starts here):

- **Literal pool order** is the next lever: about 70 functions (lot 35: 38 plus most of its class (b), 97 functions with PAL values; lot 34: about 30) fail because retail loads floats and strings through one base register (`lfs f0,0(r30)` against `40(r30)`) and the `@N` literals are laid out in first-use order over the whole TU: a rodata pool primer built from PAL's `.rodata` object by object.
- **Static helpers kept as separate functions** (lot 35, 37 functions): the fragment object has more function symbols than retail (`fn_4_EA0`: 6 against 2): retail inlined and deleted the TU's static helpers; `static` on the prototypes did not fix it, cause not found.
- **`game.c`**: the 49 functions outside option A needed the TU-wide layout, which includes the literals of the 14 device-marked functions (now built by the whole-TU fragments, see the add-ons); 24 more have PAL values (data displacements, PAL's layout inside the TU is not a constant shift); `fn_1_2F294` has another size.
- **Language strings** (`main_rel` `.data` 0x2B2B8..0x2BD30, 59 of 65 USA units absent from PAL, the PAL block is 0x3A8 bytes against 0xA9C, six different deltas inside it): a fragment needs explicit PAL `.data` ranges, a mechanism configure.py does not have.
- **Jump tables** at a non-32-aligned PAL address (`GXGetVtxDesc`, `fn_80039954`) and where PAL has one table for USA's two (`sound/fn_1_A116C`, `A0D7C`) cannot link as fragments.
- **`GXInit.c` no longer compiles under `-DVERSION_GFZP01`** (the `nextTexRgn` counters are gone from the PAL `GXData`): it is not PAL-enabled, so the gate is unaffected, but a PAL host build and the next sweep build need a PAL variant of `GXInit`.
  *(M-160, `GXInit` PAL: `GXInit.c` now has a `VERSION_GFZP01` arm, see the paragraph after the `.rodata` one below.)*
- **Audit rows of round 3** (167 new at `med` or above, 16 fixed, baseline refreshed, open and not triaged): the PAL copies again, among them the ones to clean before a PAL host build: `D-size` x5 on `sel_b.c` (the USA headers declare `lbl_10_bss_517EC` 416 bytes, the PAL scaffold of `sel_pal35_regional.c` defines 400; the same class as `lbl_8_data_A1E8`), `G-gcc` x18 in `sel_pal35_regional.c` and x6 in `load_pal33_regional.c` (the scaffold does not compile under GCC: `lbl_1_bss_3DFF8` undeclared), `U-idx` x4 in `GXTev_pal36_r1.c`, `R-buffer` x3. One unstable key (`X-lp64` on an object a PAL copy defines: its path, the reached extent and the access count were witnesses) is closed by three `KEY_RULES` lines in `tools/portable/auditall.py`; the baseline had no `X-lp64` key, so nothing was migrated.
- The pool maps of lots 32 to 37 bind PAL names that dtk generates (no `symbols.txt` line): lot 32 10 names, lot 33 2, lot 34 19, lot 35 13, lot 37 11 (`delta.json` of each lot, `pool_depends_on_pal_names`); a later lot that names those addresses with the USA name has to follow with the pool entries.

### PAL round 4 (r810 lots 38 to 47): 63.6 % -> 71.9 %

Ten agents on the TUs that PAL did not build (census per TU first), work copies of 9e2559a4, merged by script (`merge.py`, then one cross-lot fixup) and gated together:
PAL and USA `16 files OK`, 4,750 USA objects cmp-equal, 802 devices (no marker copied, no go needed), lint 0, `gate.py --devices 802 --no-portcheck` (the held patches below were applied afterwards, see "Held patches applied").
**11,062 -> 12,355 of 17,401.** Gains: 246 + 253 + 58 + 76 + 113 + 47 + 100 + 64 + 78 + 259 = 1,294, minus 1 (lots 45 and 46 both cut `customize` `fn_3_1A0F4`: dtk refuses the overlapping split, the lot 46 entry was dropped) = 1,293.

| lot | TUs | gain | how |
|---|---|---|---|
| 38 | `main_rel/car.c` (246) | +246 | one line: `matching_for` += GFZP01 on the collapsed unit |
| 39 | `effect.c`, `bg_san.c`, `mdlload.c` | +253 | whole units + 54 PAL names for 4-byte `blr` stubs + the 8-byte `lbl_1_bss_7AD58` unit (below dtk's split alignment) |
| 40 | `accessory.c`, `face.c` | +58 | 33 code-only scaffold fragments (accessory 39, face 19) |
| 41 | DOL `av` / `adx` | +76 | whole units `adx_rnaa`, `adx_tlk`, `adx_tsvr`, `avdisp_mtx` |
| 42 | DOL residuals | +113 | 5 whole units (OS, mix, AXAux, ...) + 22 fragments (VI, OSRtc, `sasnd_*`, `OSResetSW` natural C: PAL masks `GameChoice & 0x1F`); out-of-run functions stay defined in `.fzgxpool` |
| 43 | `sel.c`, `sel_b.c` | +47 | 26 whole-TU fragments, marker-free variant (marked blocks become prototypes, `fillers43.py` restores the literals and strings they leave) |
| 44 | `ranking`, `ranking_d`, `ghost`, `memcard` | +100 | 2 whole units (+ a `pool_for` and 23 stub names), 15 fragments |
| 45 | `enemy_ctrl_b`, `story_mode`, `screen_effect_b`, `toolkit`, `sound` | +64 | 1 whole unit (+47), 10 code-only fragments; the literal-pool primer closes 1 function |
| 46 | `customize`, `title`, `winning`, `interview`, `profile`, `option` | +78 (+77 merged) | 3 whole units, 35 fragments (K&R definition fix, 14 stub names, 15 functions that differ by an immediate, natural C in the PAL copy) |
| 47 | `pilotpoint`, `replay`, `movie`, `bg_*`, `light`, `spline`, ... | +259 | 13 whole units, 45 fragments (52 functions as whole-TU fragments of marker-free TUs), 28 PAL names |

What the round measured:

- **Most of the "PAL differs" backlog was a build-side false negative**: lot 16's sweep marked units `nomatch, cause: data` because retail PAL carries dtk auto names where USA has its own; the functions were 100 % and the link was clean. A `matching_for` line (plus PAL names for unnamed 4-byte stubs, `rgn_` lines where a USA name equals the auto name of another PAL object) enables the whole unit. `toolkit_b/fn_3_23A1C` is the counter-example: it links but `customize.rel` differs by 193 bytes, because the function really has PAL values.
- **A unit without a `matching_for` key is built for every version** (`configure.py`). The coordinator's per-TU census counted explicit marks only, so `phys.c`, `archive.c`, `camera.c`, `mathutil.c`, `lg.c` and others showed as missing and were not. Count PAL coverage from the manifest, not from `matching_for`.
- **Lot 35's "ghost" functions** (static helpers MWCC inlines everywhere keep an out-of-line copy that retail's link strips) were the cause of its 37 rejected functions: lot 45 has `chk3.py` plus a ghost cut in `relmap_f.py` (in `$S/lot45/tools`), and a K&R `#ifdef __MWERKS__` copy fix; the 37 functions are not retried yet.
- **Literal-pool primer** (the round-3 lever) closes 1 function: the remaining pool-order failures are negative displacement deltas (retail puts literals and strings between named objects), which needs a per-section layout solver; about 66 functions in the lot 46 modules (48 data displacements, 18 literal pool) and 25 in lot 45.

What the merge needed (three cross-lot fixes; the lots were gated alone with `ninja build/GFZP01/ok`, the gate runs the full `ninja` that also generates `build/GFZP01/report.json`):

- lots 45 and 46 both cut `customize` `fn_3_1A0F4` (`toolkit_pal45` and `toolkit_pal46` fragments, same range): dtk refuses the overlap (`Split 0:0x0001A1E0..0x0001A2A4 overlaps with previous split`); the lot 46 entry is dropped (`fixups4.py`).
- `objdiff-cli report` failed with `Symbol gap_03_00005D4A_rodata size out of section bounds (2136 > 2132)`: enabling `enemy_ctrl_b` (lot 45) moves the end of `enemy_ctrl.c`'s PAL `.rodata` split to 0x5D4C, dtk reads the 4-byte `lbl_1_rodata_59B8` at 0x5D48 as the 2-byte string "E" and fills the rest with a 6-byte gap symbol that crosses the split end. `data:4byte` on that line of `config/GFZP01/main_rel/symbols.txt` stops the string reading (bytes unchanged, PAL `dtk shasum` 16/16). A lot that enables a unit next to a `.rodata` object dtk reads as a string needs a full `ninja` (report included), not only `build/GFZP01/ok`.
- `auditall`: eight `X-def` keys held the path of a PAL copy and an access count (unstable); `KEY_RULES` gets the three `X-def` lines next to the `X-lp64` ones, baseline migrated and refreshed.

Held patches applied (owner go, 2026-12-14, "intègre tout, commit et push dès que la gate passe", given after the report that listed them): **12,355 -> 12,517 of 17,401 (71.9 %)**, 802 -> 841 devices, `gate.py --devices 841 --no-portcheck` PASS (4,374 MWCC units common 4,374 differing 0, PAL and USA `dtk shasum` 16/16, linkcheck 3,784 linked, lint 0, devicecheck OK).
- `lot41_devgo` (`avdisp_mat` 33, `avdisp_state` 1, `avdisp_tail` 10: +44, 7 marker lines copied), `lot42_devgo` (`render_util` 12 + `msghndlr` 6: +18, 4 markers),
  `lot43_devgo` (every clean `sel` / `sel_b` function: +38 over lot 43, 28 markers; it replaces the marker-free `sel_pal43w_regional.c` / `sel_b_pal43w_regional.c` and their 26 fragment entries by 33 entries of `sel_pal43k_regional.c` / `sel_b_pal43k_regional.c`),
  `lot40_vk` (`accessory.c` built whole for PAL: +62 over lot 40, `ACCESSORY_NO_DRAW_ID` is 184 under USA and 185 under `VERSION_GFZP01`, USA objects identical; it replaces the code-only `accessory_pal40_regional.c` and the `fn_1_1166EC` PAL name, the 4 `face` fragments are kept).
  Integration: non-JSON parts with `git apply --index --exclude=config/GFZE01/regional_fragments.json`, fragment entries merged by script (`integrate5.py`: 822 -> 806 entries, 59 replaced entries dropped, 43 added). Policy record in `docs/ASM_POLICY.md`.

Still held, each needing its own owner decision: the marker-carrying TUs the lots list (`memcard` 27 markers / 6 clean functions behind 4; `winning` 8, `title` 6 + 8, `option/_prolog_b` 10, `option/name_entry` 13, `interview` 7, `profile` 5, `pilotpoint` 9, `replay` 5, `burner` 5, `sprite` 4, ...; `GXInit` 2 and `GXMisc` 2 functions; the asm bodies lint A3 refuses: `targimpl` 11, `chorus` 2, `reverb` 3, `dolphin_trk` 2, `Reset`, `DecrementerExceptionHandler`, 9 asm units).
Unmarked as before: primers, gap objects, data scaffolds and `fillers43` (11 + 116 filler objects).

Open for the next round: the layout solver (about 90 functions), the 37 ghost functions of lot 35, `burner` / `background_b` / `bg_san_c` / `bg_san_d` / `bg_tow` / `game_b` as whole units after retargeting the pool maps of `sound`, `phys`, `load_pal33`, `ranking_b_pal35` (about +20), `game_main_disc` (PAL `.data` 0xBD0 against 0x200), `face` as a whole unit (the `"fze."` string and two relocations), jump tables at non-32-aligned PAL addresses, PAL-different code (about 95 DOL, 36 customize-side functions with another PAL length).
The pool maps of lots 39 to 47 bind dtk auto names (`pool_name_dependencies` in each `delta.json`: lot 44 `fn_1_A1FE8` and `lbl_1_bss_7D5EE`, lot 42 `__GXData` and four more, lot 47 80 names, lot 46 14, lot 43 `lbl_10_data_F00`); `fn_17_72BC` and the `fn_17_2D24` pool edit of lot 46 travel together.

### PAL round 5 (r810 lots 48 to 57): 71.9 % -> 90.9 %

Ten agents on disjoint slices of the 4,884 symbols PAL still did not build (4,045 of them in data units, the manifest counts data objects like functions; 839 in code), work copies of 9d0c8d95, merged by script (`merge5.py`, `fixups5.py`) into one copy and gated there, then applied to the tree:
PAL and USA `16 files OK`, 4,750 USA objects cmp-equal, 841 devices (no marker copied, no go needed), lint 0, full `ninja` (objdiff report included), `gate.py --devices 841 --no-portcheck`.
**12,517 -> 15,809 of 17,401.** Gains: 607 + 554 + 151 + 550 + 498 + 379 + 159 + 297 + 62 + 35 = 3,292, equal to the merged copy's manifest.

| lot | slice | gain | how |
|---|---|---|---|
| 48 | `main_rel` `.data` 0x20000-0x2FFFF | +607 | one run fragment of 522 symbols that starts at the first symbol with an 8-aligned PAL address (the units start 4 mod 8), each `aligned(N)` lowered to the lowest set bit of the PAL address; 85 symbols as whole units with 72 + 92 PAL names, 11 `rgn_` lines |
| 49 | `main_rel` `.data` 0x30000-0x3FFFF | +554 | the same run mechanism (524 symbols in one fragment: USA 0x300BC..0x33EF0 sits at one delta 0x64C), 5 small fragments for the language strings, 4 whole units, 4 PAL-valued pointer tables |
| 50 | `main_rel` `.data` 0x0-0x1FFFF, 0x40000+ | +151 | 14 whole units + 21 fragments; the alignment fragments of this lot (+412) are held, see below |
| 51 | `main_rel` `.rodata`, `.bss`, code `_prolog` to `game` | +550 | 23 data units whole, 4 code units whole (`burner`, `bg_san_c`, `bg_san_d`, `background_b`), 16 data fragments (`rodata_83C0` in 8 pieces), 2 `bitmap` fragments, 361 PAL names |
| 52 | `customize` | +498 | 76 data fragments with pad objects (260 bytes of PAL retail bytes, linked) that take a run from 4 mod 8 to the 8-aligned start, 3 whole `.bss` units |
| 53 | `title`, `winning`, `movie`, `replay` | +379 | 8 sub-interval data fragments for `lbl_8_rodata_0` / `lbl_8_data_8420` at five/three PAL deltas, 5 whole units, 2 `replay` code fragments |
| 54 | `profile`, `interview`, `sel`, `pilotpoint`, `option`, `story` | +159 | "window" fragments for `.rodata` / `.bss` (a PAL-named anchor gives the delta, PAL-only words inside), whole units; `.data` windows do not work (a fragment that ends at 4 mod 8 pushes the next object by 4) |
| 55 | DOL data units | +297 | 69 whole units + 41 data fragments; 172 PAL `symbols.txt` lines got the USA `size:` / attributes (PAL names objects without a size, dtk then makes 1-byte plus gap symbols) |
| 56 | `main_rel` code `ghost` to `sprite` | +62 | marker-free whole-TU fragments (lot 43 mechanism), memcard assert lines as natural C in the PAL copy, K&R fix |
| 57 | DOL code | +35 | 23 sub-range fragments (the GX SDK writes register fields with `__rlwimi`, USA has them macro-expanded) |

**The alignment question of round 2 is answered without a device.** PAL data objects start at 4 mod 8 while MWCC aligns `.data` / `.rodata` / `.bss` sections to 8 whatever `aligned(N)` says, so a unit cut at such an address is pushed by 4 bytes. What works, measured by lots 48, 49, 52, 55: a regional fragment whose first object sits at an 8-aligned PAL address (the cut moves to the first symbol that has one, or a 4-byte lead pad / `fzgx_gap_<ADDR>` object is put in front), with every `aligned(N)` of the USA definitions lowered to the lowest set bit of the object's PAL address. One 524-symbol run linked byte-exact at the first try. A fragment may end at 4 mod 8 or inside the padding after its last object; for `.rodata` / `.bss` windows work too (lot 54), for `.data` the next object moves by 4.

What the merge needed (four cross-lot fixes; each lot was gated alone, the merged copy found these):

- lots 55 and 57 both inserted lines after `lbl_8012B368` in `config/GFZP01/symbols.txt`: `merge5.py` unions two pure insertions at the same place, ordered by address.
- lot 55 names PAL `0x801AA0D8` with the USA name `lbl_801A6C08`, which removes the dtk auto name `lbl_801AA0D8` that lot 57's `GXFifo_pal57_r1` bound by `pool`: link error `undefined: lbl_801AA0D8`; the entry is dropped (the USA name is the PAL name now). The same for six `fn_1_DB298`-style targets of lot 48's `2A9B8` `pool_for`, which lot 51 names with USA names at the same PAL addresses (`fn_1_DAD68` ...): the six entries are dropped.
- lot 51 renames PAL `0x46178` / `0x46188` to `rgn_lbl_1_data_46178` / `46188` (the USA names go to 0x503E0 / 0x503F0), while lot 49's pointer-table unit `lbl_1_data_3DCC8` bound the auto names: `main_rel.rel` differed by two relocations (target 0x503E0 for 0x46178). The two `pool_for` entries now point at `rgn_lbl_1_data_46178` / `46188`.
- a check of every `pool` / `pool_for` target against the merged `symbols.txt` (`poolcheck.py`, scratch) is cheap and finds the first two classes before the link does; the third needs the byte compare of the REL.

Held patches applied (owner go, 2026-12-14, "intègre tout, commit et push", given after the round-5 report that listed them): **15,809 -> 16,248 of 17,401 (93.4 %)**, 841 -> 850 devices; merged into the round-5 copy and gated there (PAL and USA `16 files OK`, 4,750 USA objects cmp-equal, full `ninja` exit 0, lint 0, `devicecheck.py --expect 850` OK), then `gate.py --devices 850 --no-portcheck` on the tree:
- `lot50_align` +412 (30 fragments of `src/rel/main_rel/data/regional/*_pal50.c`, each starting with a 4 or 12 byte `fzgx_gap_<ADDR>` PAL filler; the straddled PAL symbols gain `size:`): the lot-50 base patch is part of round 5, so the patch was merged as the difference between `HEAD + lot50.patch` and `HEAD + lot50.patch + lot50_align.patch`. Its USA names for PAL `0x4A20C` / `0x4A284` (`lbl_1_data_41374`, `lbl_1_data_4139C`, with `size:0x8`) replace the size-less lines lot 51 had added for the same names and addresses (one definition per name and address; the `rgn_` lines of lot 50 at `4A1FC`, `4A20C`, `4A284` are removed by the patch).
- `lot55_splitsfix` +5 (one blank line in `config/GFZE01/splits.txt`, the PAL name `lbl_8015CEB0` at `.bss` `0x8015F8B0`, `matching_for` += `GFZP01` for the `bb2Buf` and `lbl_801A7918` data units).
- `lot54_pilotpoint_devgo` +22 (`src/rel/pilotpoint/pilotpoint_pal54k_regional.c`, 11 fragments; the 9 marker lines of `pilotpoint.c` are copied, recorded in `docs/ASM_POLICY.md`).
- the 83 pad objects of lot 52 (PAL retail bytes inside USA-derived C, linked) stay.
Still held, each needing its own patch and decision: the marker-carrying material the lots list (`customize` `lbl_3_data_32F0` 1 marker; `memcard` and friends 53 marker lines for 74 selectable functions; `font` 8, `camera_c` 2, `face` 2, `custom_memcard` 6, `cloth` 2, `background` 7, `camera_b` 1 markers behind 35 functions; `winning` 8, `title` 14, `movie` 2, `replay` 5; `game_main_disc` 15; 49 DOL marker symbols and 49 asm symbols: `targimpl`, `reverb`, `chorus`, `trk`, `Reset`, ...; 7 `psq` asm hoists; `AXPB` / `SndState` header keys 9 symbols). None of these patches is built yet.

Still open after the round-5 held patches (1,153 symbols): PAL code that differs or has no PAL counterpart (counted per lot: 32 + 18 in lot 57, 42 + 20 in lot 56, 17 in lot 51, 35 in lot 53; `PADInit` is 134 words against 84), layout-solver functions (68 `values` in lot 56: `ghost` +0xDC on the `.data` base `lbl_1_data_3E358`, `sel_static_disp_c` +16, `sprite`, `memcard` pool +40; 40 in lot 51; the `customize` code 45), PAL language strings that USA lacks (126 symbols of lot 48, 57 of lot 50), pointer tables PAL lays out differently, data objects PAL sizes differently (`split_resize_for` only reads function lines), `.data` runs that end at 4 mod 8 (profile `.data` 34), jump tables at non-32-aligned PAL addresses.
Cross-lot traps for the next merge: `mwcc_pool` silently skips the pool of a fragment whose ninja build line wraps (keep fragment paths short); `units.json` is not `json.dumps` formatted, edit it as text.

### PAL round 6 (r810 lots 58 to 67): 93.4 % -> 94.8 %

Ten agents on disjoint slices of the 1,153 symbols PAL still did not build (682 of them code), work copies of e3bb739d; each lot delivered one patch per class (`lotNN.patch` needs no owner go; marker, asm and version-key patches are separate files). The ten `lotNN.patch` files were merged by script (`merge6.py`, the round-5 script aimed at a new copy: per-entry merge of `regional_fragments.json` on (source, symbols), textual 3-way of `units.json`, diff ops for the `symbols.txt` files) into one copy with 0 conflicts and gated there, then applied to the tree (owner go, 2026-12-15, "oui fusionne et gate les patchs sans go", then "intègre, commit et push").
PAL and USA `16 files OK`, 4,750 USA objects cmp-equal, full `ninja` exit 0, lint 0, 850 devices (no marker line added by this set), `gate.py --devices 850 --no-portcheck` GATE PASS in the merged copy and on the tree.
**16,248 -> 16,502 of 17,401** (3,587 files, 4,384 units). Gains: 12 + 17 + 5 + 55 + 59 + 15 + 20 + 11 + 9 + 51 = 254, equal to the merged copy's manifest.

| lot | slice | gain | how |
|---|---|---|---|
| 58 | `main_rel` memcard / print / rep_memcard / custom_memcard / load | +12 | marker-free whole-TU fragments; `load` `fn_1_45964` sits between the unmarked `opt_propagation off` / `reset` pragmas |
| 59 | `main_rel` rob / sprite / sel_static_disp / sound | +17 | whole-TU fragments and sub-range fragments, no marker copied |
| 60 | `main_rel` `cloth` | +5 | the whole unit now builds for PAL (`matching_for`), so `cloth_pal47_regional.c` is removed |
| 61 | `main_rel` data units | +55 | data fragments; appended blocks in lot 51's `rod83C0_pal51_f5b.c` and `rod9828_pal51_g1.c`; lot 50's `42B70` `pool_for` entry `lbl_1_data_42B48` removed |
| 62 | `customize` | +59 | data fragments (`lbl_3_data_32F0` closed with `size:0x2 data:byte`, no marker), `_prolog` fragment |
| 63 | `option`, `sel`, `story` | +15 | 8 stub-mode whole-TU fragments and 7 `fzgx_gap_pal_*` pad fragments (PAL retail bytes inside USA-derived C, guarded by `FZGX_PAL_PADS`), 3 lines in `sel_b_pal43k_regional.c` |
| 64 | `title`, `winning`, `movie`, `replay` | +20 | `title` `.rodata` window [0xA0, 0xC0) replaces lot 53's `lbl_8_rodata_0_pal53_A4.c` (removed); marker-free whole-TU fragments for `winning` 8, `movie` 5, `replay` 2 on `.fzgxpool` filler / primer objects (unmarked scaffolding as in lot 43) |
| 65 | DOL GX / CARD / OS / VI / Pad | +11 | nine existing `asm: true` units enabled for PAL, `fn_8008596C` and `fn_80086008` as natural C |
| 66 | DOL asm and sound libraries | +9 | marker-free, no asm unit added; PAL names for dtk auto names (`fn_80023108`, `fn_8005FA3C`, `jumptable_8012BE20`, `fn_80065F20` no longer exist) |
| 67 | `profile`, `pilotpoint` | +51 | `pilotpoint` +18 (`tools/wholetu43.py` now handles a `__attribute__((aligned(32)))` `.bss` definition), `profile` code +3, `.data` window `data_pal67_B18.c` +30 (absorbs four built units); three functions sit under the unmarked `opt_propagation` pragmas |

What the merge showed: 7 PAL addresses carry two names (a lot gives the USA name to an address HEAD already names `rgn_...` or auto: `lbl_3_rodata_7A0` / `rgn_lbl_3_rodata_7C0` at 0x7C0, `lbl_1_data_2CB8C`, `2CC68`, `49B38`, `49B58`); each is in a lot patch that gated alone and the link is byte-exact with them.
`auditall.py --check` on the merged copy: NEW. The baseline went from 12,018 to 13,194 keys (1,195 new, 19 gone, diffed from the committed `audit_baseline.json`): 705 high, 233 med, 152 low, 105 info; 1,176 of the new keys are in the new `*_pal*_regional.c` / data fragment files that only PAL compiles (633 known, 280 harmless, 105 info, 158 untriaged) and 19 in shared or USA files (the `customize` data headers and `lbl_3_rodata_*` views, `arq.h`, `load_state.h`, `background.c`, `profile.c`, `load.c`, the `lbl_1_data_2CB8C` overlay: 14 untriaged, 5 harmless). The 19 gone are mostly the GCC errors of `pilotpoint` that lot 67 removed. One key was unstable (`P-decl` of `fn_800081C8`, which named the defining file): `KEY_RULES` has a rule for it. `--migrate-baseline` renamed 0 keys, `--write-baseline` wrote the keys above, and `--check` then answered OK (13,194 keys, 0 new, 0 failed, 0 unstable). Untriaged rows in the baseline: 4,449 before round 6, 4,615 after it (172 of the new keys), 4,456 after the triage below.

Triage of the 172 untriaged round-6 rows (r810, 2026-12-15; four read-only agents, one proof per row, the verdicts written with `auditall.py --write-baseline --override-file`; 159 keys changed, no key added or dropped, `--check` OK): 124 `harmless`, 24 `known`, 2 `seen-before`, 9 `unproven`, 13 left `untriaged` on purpose because they are real defects of a PAL host build (none is reachable today: the port compiles GFZE01 only). The shapes: 57 of the 61 `blobstruct` rows are one false positive (the PAL fragments define `lbl_3_rodata_4C/50/260/7A0/7B0/7B4` as `u8[4]` big-endian bytes where the USA unit has `const f32`, and nothing reads them); 36 `nullres` rows are name links across arrays or NULLs that are guarded or panic first on the host; 9 `overlay` / `ctxview` rows come from `load_pal58k_regional.c:197-209`, which defines the retail-named `.bss` objects outside `#ifdef __MWERKS__` after the host `#define`s (libclang recovers the syntax error as a second declaration; the file already fails the GCC sweep, a known key).
The 13 rows left `untriaged` were fixed afterwards (r810 follow-up; MWCC bytes unchanged: GFZP01 and GFZE01 `16 files OK`, `--check` fixed 20 keys: the 13, 5 `harmless`, 1 `unproven`, 1 `info`; 3 keys came in: two `X-retail` rows that are the USA twins of `sel_static_disp_c.c` and an `info` size row), each in the PAL file only:
- `lbl_1_data_2BD54_pal61b.c`: `lbl_1_data_2CB8C` and `lbl_1_data_2CF08` (PAL's second burner, the USA `lbl_1_data_2CBDC` record) are defined with the USA `Data_lbl_1_data_2CB8C` layout and the typed initialiser of `data/lbl_1_data_2BD40.c` (the flat `u32`/`u8 *` struct was 0x78 bytes on LP64 against 0x98); `lbl_1_data_2CC30` is `Data_lbl_1_data_2CC30` with real strings (PAL's words had the NULL that ends `groups[]` at host +0x8, where an 8-byte slot holds "moti" on LP64; this also retires the questioned `harmless` `B-text-def` key); `lbl_1_data_2C824` is `Data_lbl_1_data_2C824` with "SAND_BIRD" as text; PAL's own object at 0x2CBDC (a 0x20-byte element-and-group pair, the shape of `2C870` / `2C890`, auto-named by dtk) is renamed `rgn_lbl_1_data_2CBDC` (new line in `config/GFZP01/main_rel/symbols.txt`), so the name `lbl_1_data_2CBDC` no longer means two different objects.
- `data_pal67_B18.c`: `lbl_16_data_83430` (24 bytes: "%02d", "1000kg", "%s\n\n") and `rgn_lbl_16_data_874AC` are `char` byte lists (the same bytes as the USA unit `data/lbl_16_data_82F18.c`, which has 16 of the 24), not `u32` words.
- `sel_static_disp_c_pal59s_regional.c`: the PAL-only pad of the view structs `fn_1_14A17C_Obj_1_bss_8E518` (`pad_0[0x28]`), `fn_1_14BC40_Obj` (`pad_0[0x20]`), `fn_1_14C6F8_Obj_1_bss_8E518` and `fn_1_14CA4C_State` (`pad_4x[0x10]`) is under `#ifdef __MWERKS__`; the host views now have the USA offsets, like the USA twins and the `pal56` / `pal59` fragments (identical to USA, checked by a struct diff).
- `sel_static_disp_c_pal_regional.c` had the same PAL-only pad in three view structs (rows the audit already held without a verdict; `fn_1_14A028_Obj518` `pal_gap_4[0x10]`, `fn_1_14BD94_Obj` and `fn_1_14BFD8_Obj` `pad_4[0xC + 0x10]`); it is under `#ifdef __MWERKS__` too (r810 follow-up 2; MWCC bytes unchanged), and the host views of all 31 structs it shares with `sel_static_disp_c.c` are now the USA ones. Six rows that were `untriaged` since before round 6 went with it (4 `f64view`, 1 `O-shift`, 1 `R-shift`), plus 6 `harmless` ones; three `X-retail` rows came in as the USA twins.
- `fn_1_9BBE4` for PAL (r810 follow-up 3, +1 function: PAL 16,502 -> 16,503, 4,385 units): `background.c` is compiled whole for PAL and its USA `fn_1_9BBE4` named the USA burner B `lbl_1_data_2CBDC`, which PAL calls `lbl_1_data_2CF08`; PAL's retail function is the USA one apart from 17 data-pool displacements (all 0x6F4 less: `lbl_1_data_2A7E0` .. the tail of `lbl_1_data_2C824` is 0x195C bytes in PAL against 0x2050 in USA). It is a PAL block of `background_pal_regional.c` (copy of the USA block, `fzgx_pool_init_fzgx_obj_burner_state` a 0x195C-byte layout scaffold instead of the USA retail bytes, burner B = `lbl_1_data_2CF08`), one fragment entry, and its two devices (the `fn_1_9D230` call with an argument, `BURNER_POOL_F64`) moved out of `background.c` into `include/rel/main_rel/burner_devices.h`, so each marker is still written once (850 devices, not 852; the USA bytes are unchanged). Its audit rows are twins of the USA ones: 9 written `harmless` with the USA proof (the two `T-type-differs` rows only differ by the object's name), `rawbase_triage.json` and `stream_triage.json` gained the PAL file's entry, and 14 `nullres` rows are `untriaged` exactly as their USA twins are.
- `lbl_16_data_82F28` (r810 follow-up 4, `data_pal67_B18.c`): the `u32[102]` of `(u32)` pointers is `Data_lbl_16_data_82F28` (the USA record of 102 `u8 *`, which `profile_pal_regional.c:941` reads through) with `(u8 *)` initialisers, and its 88 targets, plain ASCII text kept as `u32` words, are `char` byte lists (the same bytes; 29 of them have a `char` twin in the USA units); this also closes 57 `B-text-def`, 88 `I-narrow` and 88 `T-narrow` rows of that file.
- the 8 `unproven` `nullres` rows (r810 follow-up 4), host-only guards under `#ifdef __MWERKS__`, MWCC bytes unchanged: `fn_1_41418` returns "" instead of NULL for an index past the table or a NULL table (`game_b.c` and `game_b_pal47k_regional.c`; no caller tests the result, all pass it to `str*()` or "%s"), `rob_name` returns "" for a NULL part (`rob.c`, `rob_pal56w`, `rob_pal59w`), `fn_1_977BC` returns on a NULL `arg1` and skips a NULL `model` (the same three files), and the three `winning` sites read the machine code of a NULL entrant record as 0 (`winning.c`, `winning_pal46`, `winning_pal64w`). The USA twins of these rows, `untriaged` until now, go with them.
- `fn_1_155120` (`rep_memcard.c`, r810 follow-up 4): returns on a NULL `unk_10` (`fn_1_154E4C` clears it until `fn_1_154ED0` sets the text), host-only; the PAL fragments have an empty block for it (the USA unit builds it).

Left open for a PAL host build: nothing of the 13 rows or of the follow-ups above (the 7 `unproven` rows that remain are older `numconv` rows, not of this series); side notes:
- side notes, not defects of this commit: `rodata_0_pal52_0.c`, `rodata_0_pal52_1.c` and `rodata_6A0_pal52_1.c` were in no `regional_fragments.json` entry, so no version built them (superseded by the lot-62 files); they are deleted, with their nine audit keys; `name_entry_pal63w_regional.c:320` declares `extern u32 fn_800081C8(...)` without the host branch of `name_entry.c:406-421` (nothing in the file calls it); `rob_pal33_regional.c:2290` declares `rob_track_to_host` non-static where USA `rob.c` defines it `static`; the PAL copy of `rob.c` `fn_1_97F80` lacks `rob_track_to_host` and the trackCount clamp of its USA twin (known, r215).

`pal_split` pilot (M-160, `rel/main_rel/data/regional/lbl_1_data_46EB8_palonly.c`): the first fragment placed at explicit PAL addresses, the PAL-only
.data run 0x46EB8..0x47B80 of main_rel (0xCC8 bytes: the story/shop menu strings in six languages, two 10-entry pointer tables, raw gap objects; 118 names,
97 of them undefined on the PAL host before). `configure.py` takes `pal_split` (split lines as they are) in place of `regional_split`, `version_sweep.py:place`
mirrors it. Measured in a work copy: PAL `16 files OK` (`dtk shasum`), USA `16 files OK`, JP `configure.py` runs, the compiled object equals the retail split
(0xCC8 bytes of .data, 20 relocations, the same names but dtk's gap labels), GCC AArch64 compiles it (116 of 118 objects byte-equal to retail; the two pointer
tables, `lbl_1_data_47A5C` and `lbl_1_data_47B40`, are 104/112 bytes there instead of 60/64: 8-byte pointers), no text object is unterminated on the host.

`pal_split` batch 2 (M-160, `tools/portable/pal2c.py --new`): the 31 other PAL-only `.data` runs that start 0 mod 8 and hold no USA-named object (19 in `customize`, 12 in `main_rel`; `rel/customize/regional/lbl_3_data_<ADDR>_palonly.c`, `rel/main_rel/data/regional/lbl_1_data_<ADDR>_palonly.c`), 32 fragments with the pilot, 233 objects. Work copy: PAL and USA 16/16, gate PASS, every compiled object equals its retail split (bytes, relocations, names), PAL linkcheck HIGH L-undef 593 -> 479 (114 `unknown` rows gone, 0 new, L-dup unchanged), `palstrings --check` 0 new. Fifteen strings are cut by the retail split before their NUL (the terminator is the first byte of the neighbouring object): their host definition is the whole text under `#else` of `__MWERKS__`; the MWCC branch is the retail object. Left out: `4ACF8..4AF08` and `4BEA0..4C6D0` hold PAL objects with USA names (`lbl_1_data_41AF8`, `42118`, ...) that `sel_static_disp.c` and `sel_static_disp_pal56_regional.c` already define for the host, so a fragment there adds five HIGH `L-dup` rows; they need the owner's decision on USA-named PAL objects (lot 61). The 40 runs that start 4 mod 8 are not done.

`pal_split` batch 3 (M-160, `tools/portable/pal2c.py --extend`): the 40 PAL-only `.data` runs that start 4 mod 8 cannot be units of their own (MWCC pads a unit's `.data` start to 8; 35 of the 40 grow by 4 bytes alone), so 39 of them are appended to the data fragment that ends where they start (23 `customize`, 16 `main_rel`; the C goes between `pal2c:begin`/`pal2c:end` markers, `pal2c.py --check` rebuilds the runs from the retail object). Those 39 fragments move from `regional_split` to `pal_split` (explicit PAL addresses): they leave the USA-delta proof, the PAL `dtk shasum` and objdiff are their check. `lbl_1_data_41DE8`, which the fragment before already declares `extern f32`, is defined as `f32` (1.0f) in the run. Left out with the two runs of batch 2: `4B804..4BA10` (it defines `lbl_1_data_41E1C` and `41E24`, which `sel_static_disp.c` and `sel_static_disp_pal56_regional.c` already define for the host: +2 HIGH `L-dup`), so USA-named PAL objects stay an owner decision (3 runs). Only runs whose previous neighbour is a data fragment were done; all 40 had one, two have a USA unit above.

Memcard bss (M-160, the port's report of the PAL memory-card screen): `memcard.c` and `memcard_pal56w_regional.c` each defined the file-level `static` counters of the memory-card TU (`lbl_1_bss_716C0` .. `7ABB8`, 33 objects), so on the host the PAL fragment (`fn_1_AA590`) and the USA fallback (`fn_1_B7C00`) advanced one copy and drew from the other. They are now `MEMCARD_SHARED` (`static` under MWCC, a tentative common definition on the host; `memcard_pal56w_regional.c`'s `MEMCARD_FWD` is `extern` on the host) and the two `= 0` initialisers of `716C0` / `716C4` stay in `memcard.c` only. The MWCC text is unchanged (4,374 units, 0 differing), PAL and USA 16/16, `lbl_1_bss_718B9` no longer undefined in `memcard_pal28_regional.c`, no new linkcheck row. `lbl_1_bss_772C0` has no host object (a view of `718E0`).

`pal_split` rodata (M-160, `tools/portable/pal2c.py --new-ro`): 15 of the 18 PAL-only `.rodata` units of `main_rel` (`rel/main_rel/data/regional/lbl_1_rodata_<ADDR>_palonly.c`, ADDR 400 BD8 F88 3568 4138 4BB8 4DF0 4E38 7800 8F60 8FC0 9048 97A0 D8B8 DCD0, 107 objects) are typed C placed at their PAL addresses. The MWCC branch is the retail bytes (PAL `dtk shasum` 16/16, USA 16/16, 0 MWCC objects differing of 4374); the host reads the retail values: f32 / f64 / u32 words by the dtk class, words that are not a plausible float and are 0x10000 or more (colours, text) stay as bytes in retail order, the ten colour words of the shadow table `lbl_1_rodata_2A98` (the port's `27B0`) are forced to bytes, pointer tables carry the retail relocation targets. dtk classifies by heuristic (it calls integer pairs doubles and text floats), so the words that are neither bytes nor plausible floats are a guess until a consumer says otherwise. `lbl_1_rodata_26F8` and `lbl_1_rodata_4AE0` are MWCC-only in their runs (`sprite_pal56w_regional.c` and `memcard_pal56w_regional.c` already define them for the host). Linkcheck: the 15 `lbl_1_rodata_*` undefined rows of the font and memcard fragments are gone, 0 new `L-dup`, 383 new MEDIUM `L-undef` rows (relocation targets of the pointer tables, PAL data objects without C, latent). Left out: `8EEC`, `951C` and `966C` start 4 mod 8 (no unit can); the other modules' rodata units follow in the next paragraph.

`GXInit` for PAL (M-160, the port's PAL GX boot): `src/dol/gx/GXInit.c` compiles under `-DVERSION_GFZP01` (the USA arms are unchanged, 0 MWCC objects differing). The PAL arm follows the PAL retail asm (`auto_01_80032630_text.s`, read against the USA C by `__GXInitGX` call order and the PAL data): `GXInit` sets the viewport z shadow words (`GX_PAL_ZSCALE` = 2^24 at 0x510, `GX_PAL_ZOFFSET` = 0 at 0x50C, the words `fgSideX` / `fgRange` of the fog code, read by the PAL viewport tail `fn_8003A7C4`), initialises the three texture-region sets (`GXTexRegionAddrTable`, 48 words read from the PAL DOL at 0x8012D66C; set 2 is the 32-bit one), calls `__GXSetIndirectMask(0)` and `__GXSetTmemConfig(2)`; `__GXInitGX` drops the `nextTexRgn` stores and loads the 4x4 IA8 dummy texture (`fzgx_gx_dummy_image`, 32 bytes of 0xFF, retail 0x8012D560) on the eight maps before the first `GXSetTevOrder`; `__GXDefaultTexRegionCallback` is PAL's `fn_80032714` (region by map id, `id % 8`: RGBA8 mip -> set 2, RGBA8 -> set 1, CI -> set 0, other mip -> set 1, else set 0). `GXBump.c` gets PAL's `__GXSetIndirectMask` (retail 0x80038A70) and `GXTransform_pal57_r1.c` a host-only `fn_8003A7C4` (retail 0x8003A7C4, the viewport words with the shadow z scale / offset instead of the literal 2^24 - 1). None of it is built by MWCC for PAL (the retail asm is linked, byte checks unchanged) and no MWCC byte check exists for it: the PAL arms are read against the asm, not compiled to it. The rmode, vertex-format and projection tables have the same bytes in PAL and USA (checked in the DOLs), so the USA data objects stand in. Not done: the other 15 GX functions whose PAL code differs (the vertex descriptor / attribute-format family, `GXInitTexObj`, `__GXSetTmemConfig`, `GXSetProjectionv`'s `projType`), `GXSetProjectionv` and the `GXGetProjectionv` normalisation differ only for values outside 0 and 1.

`pal_split` rodata of the other modules (M-160, `pal2c.py --new-ro`, the same generator): 10 PAL-only `.rodata` units, 175 objects (customize `4E8` `600` `AF0`, option, movie, story, sel, replay, pilotpoint and winning at 0; `rel/<module>/regional/lbl_<id>_rodata_<ADDR>_palonly.c`). PAL `dtk shasum` 16/16, USA 16/16, 0 MWCC objects differing of 4374, devices 850 (gate 374 s); linkcheck: 0 `L-dup`, 0 object gone, 86 new MEDIUM `L-undef` (relocation targets of pointer tables, latent); `palstrings --check` 0 new. `lbl_3_rodata_740` and `744` (`toolkit_pal45_regional.c`), `lbl_10_rodata_158` (`sel_b_pal43k_regional.c`) and `lbl_7_rodata_0` (`story_mode_pal63w_regional.c`) are MWCC-only in their runs: a PAL source already defines them for the host. The first run of this set grew `option.rel` and `sel.rel` by 80 bytes: the retail `.rodata` has odd gaps of 1 to 3 zero bytes (the end of a string before a word-aligned object), and an explicit gap object is aligned to a word by MWCC, which pushed every later object. The generator now leaves such a gap out (zero bytes, shorter than a word, followed by an object whose own alignment produces it); `sel` keeps two gaps that are not plain padding. Left out: customize `8E4` and title `A8C` start 4 mod 8 (no unit can), and title `1000` holds no named object.

`pal_split` rodata runs that start 4 mod 8, and the title PAL-only data (M-160, `pal2c.py --extend-ro`, `--new-ro title`, `--new title`): the five `.rodata` units no unit can start at (main_rel `8EEC` `951C` `966C`, customize `8E4`, title `A8C`) are appended to the `.rodata` fragment that ends where they start (`rod83C0_pal51_f1.c`, `rod83C0_pal51_f5c.c`, `rod83C0_pal51_f6.c`, `rodata_8B8_pal62_0.c`, `lbl_8_rodata_0_pal53_C8.c`; 44 objects), between `pal2c:begin`/`pal2c:end` markers; the five entries move from `regional_split` to `pal_split` (they leave the USA-delta proof, the PAL `dtk shasum` is their check). Three fragment-type conflicts are resolved by the generator: `lbl_1_rodata_92C0` and `9318` are typed by their data-import headers (u32 words and a function pointer, same size) and, with `92B8`, are MWCC only because `sel_static_disp_b_regional.c` and `lbl_1_rodata_83C0.c` already define them for the host (`RO_HOST_DEFINED`); the earlier `extern` of `lbl_3_rodata_8F0` (28 floats in USA, 29 in PAL) and `lbl_8_rodata_A94` (100 bytes in USA, 28 in PAL) become `[]`. Title: the six pointers at `1000` (no symbol) are the pointer table `fzgx_tab_8_1000` (`lbl_8_rodata_1000_palonly.c`), and the three PAL-only `.data` runs `13938` (4 objects, pointer tables into the `A8C` run), `13AE8` (5 name-entry prompts) and `13B80` (one unnamed raw object, ends 4 mod 8) are `lbl_8_data_<ADDR>_palonly.c`; `auto_04_00000000` of title (0..0x11500, 913 `lbl_8_data_` and 14 `rgn_` objects) mostly USA-named objects; USA's `.data` 0..0x7E50 belongs to `title/_prolog.c`, so it is not a PAL-only gap run and stays retail. Work copy: PAL `dtk shasum` 16/16, USA 16/16, 0 MWCC objects differing of 4374, devices 850; linkcheck: 0 new `L-dup`, 0 new row except four `port:ld` rows from a port checkout that moved during the run, 3 rows gone (`lbl_1_rodata_9170`, `lbl_3_rodata_8F0`, `lbl_8_rodata_A94`); `palstrings --check` 0 new; `pal2c.py --check` 0 difference.

Typing fixes of the rodata fragments (M-160, reported by the port from the memory-card screen, `pal2c.py --regen-ro`): (1) a float word below 1e-10 in magnitude is a colour with a zero alpha byte and stays bytes in retail order (71 words: `-1.76447551e-19f` and the like); `c0c0c000` (`lbl_1_rodata_93F0` +0x30, `970C` +0x34) and `b0ffb000` (`5080` +0x44) read as plausible floats (-6.02, -1.9e-9) and are forced to bytes by name in `RO_BYTES`, on the port's measurement: no rule on the value separates them from the real floats of `pilotpoint` (3.81...). (2) A word pair the PAL text reads with `lfd` is an `f64` member (`ro_reads`: straight-line tracking of the registers that hold a rodata symbol, over the asm of the module; a pair some `lfs` reads stays two floats), so `lbl_1_rodata_2788` +8, `5080` +0x50 and the `0x43300000 0x80000000` integer-to-float bias words are doubles. (3) A struct that holds a double is padded to a multiple of 8, which grew `lbl_1_rodata_480` from 0x1C to 0x20 and moved every later object of `main_rel` (13 of 16 PAL RELs failed `dtk shasum`, the other modules relocate against `main_rel` offsets): such a struct is `pack(4)`, and every mixed rodata struct has an MWCC-only `sizeof` check so a layout drift stops the compile. Heuristic limit: a colour word with a zero alpha byte whose bits are a plausible float and that no consumer read is told only by the port's behaviour; look there first if a colour is wrong.

PAL title screen (M-160, `title.c` `fn_8_2660`, `operation_c.c` `fn_8_EFA4` / `fn_8_D630`): the PAL asm twin of `fn_8_2660` (`fn_8_2A1C`, 99.8 % of the USA mnemonics) differs in three places, all under `VERSION_GFZP01`: the thirteen `fn_1_53BD8` window calls use 600 x 350 (`TITLE_WIN_W` / `TITLE_WIN_H`) where USA uses 500 x 300; state 4 clears the field at offset 0xA of the title state; the name copy treats a byte as single when it is below 0x80 or 0xA0 and up (`TITLE_SINGLE_BYTE`), only 0x80..0x9F lead a double-byte character. `fn_8_EFA4` and `fn_8_D630` (PAL `fn_8_F3BC` and `fn_8_DA40`) set `fn_1_495B0(0x80000000)` before the name text, as the PAL asm does. The USA arms are unchanged (0 MWCC objects differing); the PAL arms are read against the asm, not built by MWCC (the retail asm is linked).

Rest of the PAL title in C (M-160, five agents, each read against the asm; none of it is built by MWCC for PAL, none was run on hardware; the USA arms are unchanged and the gate shows 0 MWCC objects differing): `fn_8_1400` is not the language select but the PAL twin of `fn_8_1394`, the intro logo fade, host-only at the end of `title.c` with its slot in the scene table `lbl_8_data_318`; its timeline goes through `fn_80008E30`, the PAL 60 Hz to 50 Hz frame scaler (`OSGetEuRgb60Mode() != 0` or a value of 1 / -1 returns the value, else `50 * value / 60`), now defined for the host in `render_util_pal42_r1.c`. PAL's scene table has a thirteenth record `{"sel50_60", fn_8_2454, fn_8_2494, fn_8_24DC}` (the 50 / 60 Hz choice screen; `fn_8_2450` is the empty `fn_8_2120`), host-only in `title.c` with `rgn_lbl_8_data_318`; it reads the 12-byte main_rel object `lbl_1_bss_7031C` (`unk_0` the TV-format flag `fn_8_ED8` sets, `unk_6` the screen mode) and calls the PAL-only main_rel `fn_1_A721C` / `rgn_fn_1_A728C`, which are not in C yet. `fn_8_ED8` (twin of `fn_8_EC4`) stores 0xA5 or 0x99 by that flag and sets it from `VIGetTvFormat()`; `fn_8_4D8` and `fn_8_1F44` (twin of `fn_8_1C18`) pass a step / 600 through `fn_80008E30`; `fn_8_F3BC` (twin of `fn_8_EFA4`) picks the name prompt from a six-entry per-language table (the five PAL prompts are host-only `static const char[]`) and its font constant is the PAL one; `fn_8_FE24` (twin of `fn_8_F9E4`) and `fn_8_5C14` (twin of `fn_8_5840`) choose their option / code tables by language (host-only `static` copies of the PAL tables, checked on 6 languages and 42,680 key cases against an emulation of the asm). Not changed because the PAL code is the USA code: the old `70A0` unit (twelve functions MWCC-built for PAL), `fn_8_1FB0`, `fn_8_2124`, `fn_8_23AC`, `fn_8_5F58`, `fn_8_4E90`, `fn_8_55EC` (twin of `fn_8_5218`, not of `fn_8_4E90`), `fn_8_DA40`; `fn_8_C038` and the old `C118` unit are not PAL-only either (built from the USA C, `matching_for` both). Known gaps: the title text table `lbl_8_data_62D0` has placeholder German / French / Spanish / Italian rows where PAL's `D564` has real text (104 of 113 rows differ) and needs a PAL data object; `fn_1_A721C`, `rgn_fn_1_A728C`, `lbl_1_bss_7031C` and `OSGetEuRgb60Mode` (a PAL OS function reading the SRAM flag; a platform function) are undefined on the host; `fn_1_B92E8` (PAL's version of USA `fn_1_B8EDC`) is not compared; the `__LINE__` arguments of PAL asserts differ and are not written; the stack-pointer stores of `fn_8_5C14` at +0x290..+0x29C are dropped because the host field is 0x18 bytes.

M-160 round 7 (ten agents, each in its own work copy, patches merged by the lead; everything below is read against the asm or the retail bytes and compared by tools, none of it run on hardware; the USA arms and every MWCC arm are unchanged):

- **The PAL arms of USA translation units were not reaching the PAL host.** `version_manifest.py` lists, for a version, the units that match it and the regional fragments; the rest of that version's code is the retail object, and the port falls back to the USA object. So `title.c`, `operation_c.c`, `_prolog.c`, `GXInit.c` and the other files that carry `#ifdef VERSION_GFZP01` arms (written in the PAL GX and PAL title rounds) were compiled by the port with the USA defines, or not at all. The manifest now has `arm_files` per version (the USA units whose C text carries `VERSION_<ID>` / `VERSION_PAL` arms and that are not built for the version: 19 for GFZP01, 0 for GFZJ01), which the port should compile with the version's defines instead of the USA fallback. `docs/pal_differs.json` (`arm_files_outside_manifest`) lists the 10 of them whose compiled sections really differ under the two defines. `arm_files` is not counted in `coverage` or `totals`.
- **Ownership (request 3 of M-160): the port's rule is exact for every listed symbol.** `tools/portable/pal_ownership.py` and `docs/PAL_OWNERSHIP.md`: the owner of `(module, symbol)` is the compile file of the one selected unit that lists it; 0 pairs are listed twice (17,213 symbols for GFZP01), the key must be the pair (`_prolog` / `_epilog` exist in every module). It is a convention for the 3,603 names defined more than once: 14 have a foreign-version (JP) block in a `*_regional.c` file compiled whole (six of them have no other definition: the USA object is the right one), 313 listed names have differing shadows, 89 rows touch file-local state, and 18 scaffold names differ across definers (the PAL layout file is the right pick, no relocation reads them). Tables: `docs/pal_ownership_GFZP01.json` (with the definition roles), `docs/pal_ownership_GFZJ01.json` (owners only; JP is unverified, no JP mark was touched).
- **What the USA fallback hides (request 4): 889, not 898, USA symbols are listed by no PAL unit** (572 code, 317 data; the 898 was `17,401 - 16,503` at an older HEAD). `tools/portable/pal_differs.py` writes `docs/pal_differs.json`, one row per symbol with a class from retail asm, `symbols.txt` sizes, a host build compare or a cited statement of this document: code 124 identical, 313 differs, 135 unknown; data 317 unknown (bytes not compared). For 273 code symbols the PAL retail code differs and the host C has no PAL arm (102 on the weak fallback, 171 in USA code kept strong inside PAL-compiled files); 40 have a PAL arm. 299 PAL retail functions have neither a unit nor a USA name (49 PAL-only; 8 have host C). `identical` means code only (callees and tables are not compared). The sweep's `sweep.json` is not in the tree: no class was taken from it.
- **`lbl_3_data_*` of `customize`** (B1): the PAL-only `.data` gap runs between `3B40` and `5870` that no fragment covered (25 runs, 88 names) are typed fragments: 12 runs start 0 mod 8 (`lbl_3_data_<ADDR>_palonly.c`, `pal2c.py --new customize START END`), 13 start 4 mod 8 and are appended to the fragment that ends at their start (`--extend`; 13 fragments leave `regional_split` for `pal_split`, so they lose the USA-delta proof and the PAL `dtk shasum` is their check). `pal2c.py --new` takes an optional fifth argument UNIT (the dtk unit that contains the run) to carve a part of a unit: `lbl_3_data_35C0` (`5E90..5EE0`) and `lbl_3_data_3738` (`6000..6048`), USA-named PAL objects that nothing defines. `lbl_3_data_4004`, `401C` and `5290` are the PAL names of pool-renamed USA objects (`1EA4`, `1EB0`, `2EE0`), host-only aliases. `lbl_3_data_1930` is a host-only object (the USA text plus 4 zero bytes; its fragment is generated by `fzgx data-import`, a regeneration drops it). `lbl_3_data_4B74` and `4B84` stay undefined: leftover references of USA-only blocks of `toolkit_b.c`; PAL uses `lbl_3_data_86C4` / `86D8` in text units without C, the fix is a PAL arm of those functions.
- **`lbl_1_*` names of `main_rel`** (B2): every `lbl_1_*` name that was undefined in the PAL set and defined by no USA object is now defined (422 names): the memory-card file-name pool `44B58..44DA0` (`pal2c.py --new main_rel 44B58 44DA0 36920`), the German / French / Spanish / Italian text runs `469E0`, `4695C` and `46A5C` (the last two appended to `lbl_1_data_3E478_pal49.c` and `lbl_1_data_3E4C8_pal49.c`; both entries leave the USA-delta proof), and 334 text names defined host-only by the rodata fragments that point at them (`pal2c.py --host-text`, names in `tools/portable/pal2c_host_text.json`, between `pal2c:host-text` markers that `--regen-ro` / `--check-ro` keep; remove a name from the JSON when a data fragment defines it). `lbl_1_data_4464` / `446C` are aliases of the USA objects `43C4` / `43CC`. The 11 names of the port's request 1 were already closed at HEAD (`lbl_1_bss_960` is the macro `game_mode_state.mode` on the host). PAL linkcheck: HIGH `L-undef` 328 to 276, MEDIUM 1089 to 690, 0 new row, `L-dup` unchanged. 155 rows remain: USA-defined names whose PAL object has other content (the owner decision of lot 61). **Held, not applied (owner decision):** the three runs with USA-named PAL objects `4ACF8..4AF08`, `4B804..4BA10` and `4BEA0..4C6D0` (the agent wrote them as fragments, 15 + 22 + 126 objects, the patch is kept in the scratchpad; they would give those USA-named objects PAL content strongly on the host over the weak USA fallback).
- **PAL-only functions of the DOL and the sound sequencer** (B3): `fn_8002424C` (`AXSetVoiceLpf`, PAL-only) is host C at the end of `AXVPB_r3.c`; the type-4 reverb (`fn_80027918` and five more, whose C is `reverb_hi.c`, a unit that PAL does not select) is copied host-only into `delay_pal36_r2.c` (the proper fix is to compile the PAL arms of `reverb_hi.c`); the six sequencer message handlers, `fn_80064F74`, `fn_8005EC20`, `fn_8005EE5C` and the time step `fn_8006A3A4` (cases of USA `fn_8005FDE0` and inline code of `fn_80067974`) are host-only in `sasnd_voice_pal42_r4.c`, `sasnd_voice_pal42_r2.c` and `sasnd_core_pal42_r4.c`; `cursor_move`, `option_draw_title` and `option_draw_caption` were leftover bodiless prototypes; `fn_1_A5DB0` returns 448 on PAL. `avPal528Mode` and `avEuRgb60Mode` are the USA objects `lbl_8012B0A8` and `lbl_8012B0E4` (`GXRenderModeObj`, 0x3C bytes: viTVmode 4 / 0x14, 640 wide, 528 / 480 lines, viYOrigin 23 / 0), aliased in `avsystem.c`. `OSGetEuRgb60Mode` (0x800105F8) is a platform function: it returns bit 6 of the `ntd` byte (control block + 0x11) under the SRAM lock, 0 or 1; `OSSetEuRgb60Mode` (unnamed, 0x80010668) sets that bit. Seven PAL functions whose code really differs from USA and that the fallback therefore gets wrong are not rewritten: `fn_8000659C` (the disc-error screen), `fn_1_4A0D8`, `fn_1_4B1D4`, `fn_1_47AD4`, `fn_1_BA144`, `fn_1_BC310`, `fn_3_E6F8`.
- **The 50 / 60 Hz screen and the memory-card panel** (B5): `fn_1_A721C`, `rgn_fn_1_A728C`, the text helper `fn_1_A75F0` and the objects `lbl_1_bss_7031C`, `lbl_1_bss_70310`, `lbl_801A9B54` are host-only C in a trailer of `rel/main_rel/prog.c`, checked against a PPC emulation of the retail code (45,468 cases, 0 differences); `fn_1_B92E8` is PAL's `fn_1_B8EDC` (the memory-card "not enough space" panel: text from the PAL table, no `fn_1_495FC`, scale 0.6, columns 100 / 285 / 390, labels through `fn_1_4CF3C`), a PAL arm in `memcard.c` (18,288 cases, 0 differences). Open: PAL `fn_1_A6870` (the EuRgb60 render modes) still runs the USA C on the host; `lbl_801A9B54` has no writer (PAL `fn_80005738` stores it), so the screen opens on 50 Hz; the PAL `_prolog` language setup is not mirrored; only 10 of the 120 rows of the PAL text table are copied for the panel.
- **The PAL title text table and the name-entry data** (B6): PAL's `lbl_8_data_D564` is 120 rows x 6 pointers (not 113); `title.c` has a host-only `title_pal_text[120][6]` (720 cells checked against the retail REL's relocations) selected by `TITLE_TEXT_CELL(row)`. `NAME_ENTRY_TEXT` of `operation_c_pal_regional.c` mapped PAL's offsets with the USA thresholds into `lbl_8_data_A2E0` (an object PAL does not have; 16 `-Warray-bounds` warnings, 0 now): PAL offsets 0x210.. map to `lbl_8_data_A288`, 0x2D0.. to `A2C8`, 0x2E8.. to the 13B80 raw run (`fzgx_gap_8_13B80`: a re-cut of that run that renames it breaks the macro). `title.c`, `operation_c.c` and `_prolog.c` are `arm_files` (first item): their PAL arms reach the port only through it.
- **A rule about a bug class, `pool_for` names:** the PAL names that `pool_for` / `split_resize_for` assign exist only in the MWCC link; C text that still names them has no host object (`lbl_1_data_49AAC`, `4464`, `446C` were such names).
- **Tools** (B8, B9, B10; see `tools/portable/README.md`): `hostbytes.py` (the check that the typing fixes of `c3485e8a` lacked: it compiles every `pal_split` data fragment for the host and compares each object with the retail REL: bytes by member type, pointer targets by (module, section, address), the MWCC layout from the range start, the typing evidence of the PAL text; `--known tools/portable/hostbytes_known.json` accepts the 83 rows it finds on HEAD, all `open`: a pointer to the USA-only name `lbl_1_data_42078` in `rod83C0_pal51_f5c.c` (retail target `lbl_1_data_4203C`), a colour in `lbl_15_rodata_A4`, 77 `lfd` pairs typed as words inside objects that start 4 mod 8, four double halves in the f32 table `lbl_1_rodata_83C0`; `c0c0c000` of `lbl_1_rodata_970C` +0x34 stays undetectable), `lcdiff.py`, `palsym.py` (the PAL name trap), `paltwin.py` (live units only: the old script scored stale `auto_00_*_text` units, 54 of 77 title functions came from 10 stale units), `asmcheck.py` (the retail asm in an interpreter against the host C: `docs/ASMCHECK.md`), the lint rule `B1` (a brace inside only one arm of an `#ifdef` used to crash the lint with "unterminated assembly/function body"), and `bgrun.sh` / `gate.py` locks (one chain per work copy, `--chain-and`, `--kill`).
- **M-161 and M-162** (the online-play requests): `fn_1_7BB80` zeroes the reserved words of its stored light copy on the host (`4e6283bd`). M-162: the table `lbl_1_bss_8B56C` of `archive.c` has 12 key / handle pairs of 8 bytes on the GameCube (0x60 bytes); on LP64 a pair is 16 bytes (0xC0 for 12) and the header's object is 0x68 bytes, so entries 7 to 11 ran past it in two of the three views, and `fn_1_12D404_alloc` stepped 8 bytes, which made its entry i half of entry i/2 (it overwrote the handle of entry 0 with a pointer, and the low half of the next key). The host now keeps the pairs in its own 12 x 16-byte table (`fzgx_archive_handles`, `ARCHIVE_HANDLE_*` macros) used by the three views; the MWCC arm is the same expressions. `lbl_1_bss_8B56C` itself is no longer the table on the host.

Still open after round 6 (898 symbols, 17,401 - 16,503): the same classes as after round 5 (PAL code that differs, layout-solver functions, language strings USA lacks, pointer tables, data objects PAL sizes differently), minus what the marker, asm and version-key patches below would close.

Still held, each needing its own owner decision (not applied): the marker-carrying patches (about 96 functions for 129 marker lines in lots 58 to 67, ratios very uneven: `lot59_markers_rob` +10 for 7 lines, `lot58_markers_memcard` +9 for 7, `lot65_markers_game_main_disc` +12 for 1, `lot63_markers_option_name_entry` +1 for 13), the asm patches (lot 65: `gxproj` +4 with a `psq` hoist, `cbodies` +3, `gxutil` +2; lot 66: seven patches +27, `reverb_hi` / `reverb_std` bundle 7 natural-C functions), the version-key patches of lot 60 (`ghost` / `background` +20, `face` +6; `lot60_markers_face` is the exclusive alternative of `lot60_vk_face`), one new device (`u8 padding[16]` of `lot65_markers_vi`), and lot 61's proposed `pal_split` key in `configure.py` (46 symbols). `fzgx_pal_curve_idx` in `sasnd_voice.c` has a wrong PAL branch (not fixed, a version-key edit).

### What the sweep taught about dtk and the link

- `dtk dol split` refuses a split that starts or ends inside a function it detected, and `symbols.txt` of PAL gives the size of few functions: the plan
  uses a scratch analysis (`dtk dol split` without `--no-update` on a copy of `config/GFZP01`, in OUT/szprobe, never in the tree) for sizes.
  Without it 19 units failed the split one at a time (one dtk run per unit).
- A gap between two splits that is smaller than the section's alignment cannot get an auto split: in `.data` dtk says `Unsplit data in .data from X to
  next split Y` (`lbl_8012B6F8.c`), in `.bss` / `.sbss` it says nothing and the symbols in the gap have no object (undefined at link).
- objdiff compares symbols, bytes and relocation names, not the layout the linker builds: 131 data units match at 100 % and still have another section
  size or alignment than the retail object. A size that differs by trailing padding does not stop the link (66 of 69 verified); an alignment the retail
  start does not satisfy is not link-tested. `verify` without `--no-layout` drops all of them before the first link. The halving of `verify` runs one full
  link per step (about 20 s with the DOL): `--no-layout` over all 134 at once was stopped after more than 70 minutes, so select first (size flagged, then alignment flagged).
- `ninja build/V/ok` prints `16 files OK` only when the check runs; after a relink with identical bytes `ninja` says "no work to do". Use
  `dtk shasum -q -c config/V/build.sha1` for the literal line.
- `dtk rel make` stops at the first relocation target it does not find (one unit per 40 s round); `verify` finds them all at once by reading the
  undefined symbols of the compiled objects (`nm -u`, restricted to the targets of relocations outside `.fzgxpool`) against the global symbols of the retail objects dtk split (`build/V/obj` and `build/V/<module>/obj`) and the names `ldscript.tpl` defines.

### Audit state of the PAL fragments (r810 lot 19)

The 12 PAL fragments are copies of USA code with PAL values, so `auditall` reports the USA findings again under their paths: 112 new baseline rows
(50 at `med` or above), 8 old `interview.c` overlay rows re-filed under the fragment that now defines `PrologBss`. 92 of the 112 have a twin row
for the USA file (same finding, path and numbers apart); the other 20 are left **open, not triaged**: ten `T-type-differs` rows for copies of
`option/_prolog_c.c` (identical `void fn(void)` signatures, the twin audit sees two definitions), the `ctxview` / `P-shadow` rows of `OSBootInfo`
and `Obj_17_bss_D8_*`, `R-stride` `NameEntryHead` in `operation_c_pal_regional.c`, and one real mismatch: `include/rel/title/operation.h` declares
`lbl_8_data_A1E8` as `u8[0xA0]` while `title/regional/name_entry.c` defines it as `NameEntryOption[8]` (160 bytes on PPC, 320 on LP64): a PAL-host
build would see two sizes. None of these files is compiled by the port today (`compile_game.py` builds GFZE01 only); they must be cleaned before a PAL or
three-region build, like the USA rows were.

JP was not swept: `orig/GFZJ01` is absent here (the tool accepts `--version GFZJ01`).

## Plan for one executable

1. Compile the game code once per region (`-DVERSION_<ID>`, the regional fragments, the version's `sdk_addresses.h` from its ldscript).
2. Link each region into one relocatable object and make every symbol it defines local except its entry point
   (`fzgx_game_main_E`, `_P`, `_J`): the three copies then cannot collide, and the calls into the platform layer (OS, GX, AX, DVD)
   stay shared.
3. Make the port's version-keyed tables regional: the `fzgx_reldata_<module>_start/_end` and `fzgx_relbss_<module>_*` symbols of the
   link script, the REL module registration (ids come from the REL headers, the same per region but the images differ), every table
   keyed by a USA retail address (`link_game.json`, the disc layer's FST handling, trace hooks).
4. The launcher reads the disc ID and calls the region's entry (`BUILT_GAME_ID` becomes a lookup); the region's `.data` / `.bss` are
   only touched for the region that runs.

Cost: about 6.1 MB of PowerPC code and data per region (USA 6.09 MB, PAL 6.27 MB of DOL + REL), a few times that once compiled for
AArch64, on an NRO of about 18 MB today.

## Blockers, in order

- **PAL coverage** (above): 56.9 % of the PAL functions are verified C after the sweep, its two passes, the fragments of lot 19 and PAL round 2 (most of the gain of round 2 is data units: lots 21 and 22 alone are 3,790 data symbols of the 5,025; the code share rose less); what limits it now is
  the alignment class, PAL-only text and the owner decisions listed under round 2. This, not the NRO packaging, is what limits a PAL build.
- **JP**: `orig/GFZJ01` is not in this checkout, so JP cannot be rebuilt or verified here; its numbers come from the committed
  `matching_for` marks. The owner's JP image is needed to go further.
- **PAL on the port today**: the console stays on a black screen (the port's README: the USA code asks for files a PAL disc names
  differently). A PAL-compiled game would carry its own names; PAL 50 Hz video modes and the language set are not measured.
- Port-side work: `compile_game.py` / `link_game.py` per version, the link script, `game_run.c`. None of it is decomp work.

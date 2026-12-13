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

## What it says (HEAD of r810 after the PAL sweep, 17,401 functions in USA)

| Version | files | units | functions built from C | share | disc here |
|---|---|---|---|---|---|
| GFZE01 (USA) | 3,881 | 4,389 | 17,401 | 100 % | yes |
| GFZP01 (PAL) | 955 (32 regional fragments) | 1,225 | 4,174 | 24.0 % | yes |
| GFZJ01 (JP) | 405 (33 regional fragments) | 665 | 3,368 | 19.4 % | no |

By module (PAL / JP): `movie_module` 100 % / 100 %, `car_colchg` 100 % / 100 %, `main` (the DOL) 51.3 % / 38.0 %, `main_rel` 11.0 % / 8.4 %,
`customize` 9.6 % / 8.4 %, `interview` 17.0 % / 2.1 %, `title` 5.3 % / 2.2 %, `sel` 2.8 % / 0 %, `option` 1.3 % / 1.3 %, and 0 % for `story`,
`pilotpoint`, `winning`, `replay`, `movie`, `profile` on PAL (JP: `profile` 0.5 %, `sel` 0 %, the others 0 %). Before the sweep PAL was 16.7 % (2,910 functions;
`main` 28.6 %, `main_rel` 7.4 %).

A USA-only unit is *not verified* for the other version, not *different*: PAL and JP build only the units that match their retail bytes
(`matching_for`, default every version) from the USA splits moved to their addresses, and the rest of their code is the retail object.
Where PAL differs from USA the fix is a regional fragment (`*_regional.c`), as for the 160 existing ones.

## The PAL sweep (r810, `tools/portable/version_sweep.py`)

The sweep ran in a work copy (`tools/portable/version_sweep.py`; it refuses the main tree). What it measured on PAL (GFZP01); the 600 units it verified are
enabled in `config/GFZE01/units.json` (`matching_for` gains GFZP01):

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
| `reloc-name` | 49 | 88 | same code, only symbol names differ: PAL's symbol is named otherwise (auto name `lbl_3_data_1A40` where USA says `lbl_3_data_35A8`). A naming job for `config/GFZP01` (`region_config.py`), not a code difference; 19 of the units have only 1:1 name pairs in `renames.json` (28 functions) |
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
| static, before the first link: section size or alignment differs from the retail object (`layout:`) | 3 / 131 | conservative: a size that differs only by trailing padding is flagged too. 131 data units match at 100 % by objdiff and may well link; **not recovered**: a `--no-layout` run (let the hash decide, DOL halving) was stopped after 66 links (still halving the DOL units) |
| static, before the first link: a PAL symbol inside the range is not defined by the compiled object (`symbol ... is not defined`) | 21 / 44 | interior labels dtk names (and other splits reference) that the object does not define. A first-sweep cross-check found 51 of 65 such units also named by link errors |
| nm-predicted (`undefined X (no module defines it)`): one link error showed that a compiled object leaves a symbol undefined, every unit whose object has an undefined symbol that no retail object of PAL and no other unit defines went in the same round | 146 / 0 | 99 of them are private literal pools (`fzgx_pool_*`, `...bss.0`, `*__fzgx_obj_*`: the unit carries a `pool` map to USA retail names, PAL needs `pool_for.GFZP01`, tools/fzgx/poolfix.py), 47 a USA name PAL does not define (a function or object that PAL names otherwise). `undefined_in` and `unresolved` write the same message, the file does not say which found it |
| link-measured: a linker `undefined` that names the unit | 3 / 12 | |
| link-measured: DOL layout drift read from main.elf | 0 / 2 | `dol/data/RunQueue.c` (-0x8F8 bytes: mwld dead-strips the object's other symbols, PAL's symbols.txt has no `force_active` for them) and `TRK_Use_BBA.c` |
| link-measured: hash by halving / dtk's split | 0 / 1, 0 / 1 | `dol/data/lbl_801A6F40.c` makes main.dol differ; `dol/data/lbl_8012B6F8.c` leaves 8 bytes between two data splits (dtk: `Unsplit data in .data`) |

So the PAL work in order of return: (1) `pool_for.GFZP01` for about 99 code units (predicted, not link-tested one by one); (2) name the PAL symbols (`reloc-name` 49 + undefined 68 code units, and the
`noname` data); (3) regional fragments for the near misses below; (4) `force_active` and scope attributes in `config/GFZP01` for the data units.

Regional-fragment candidates (code units that do not match because of `reg` / `insn` / `reloc-addend` rows): 90 units, 124 functions at >= 95 %
(114 of them at >= 99.9 %). Largest groups: `pilotpoint/pilotpoint.c` 10 (insn), `replay/replay_mode.c` 5, `customize/customize/fn_3_ACF4.c` 4,
`main_rel/sel_static_disp/fn_1_13F72C.c` 4, `profile/profile/fn_16_18CC.c` 4, `interview/interview/fn_17_4858.c` 3, `dol/dvd/dvdfs.c` 3,
`main_rel/sound/fn_1_A4BC8.c` 3. The full list is the end of `version_sweep.py tables`.

### What the sweep taught about dtk and the link

- `dtk dol split` refuses a split that starts or ends inside a function it detected, and `symbols.txt` of PAL gives the size of few functions: the plan
  uses a scratch analysis (`dtk dol split` without `--no-update` on a copy of `config/GFZP01`, in OUT/szprobe, never in the tree) for sizes.
  Without it 19 units failed the split one at a time (one dtk run per unit).
- A gap between two splits that is smaller than the section's alignment cannot get an auto split: in `.data` dtk says `Unsplit data in .data from X to
  next split Y` (`lbl_8012B6F8.c`), in `.bss` / `.sbss` it says nothing and the symbols in the gap have no object (undefined at link).
- objdiff compares symbols, bytes and relocation names, not the layout the linker builds: 131 data units match at 100 % and still have another section
  size or alignment than the retail object. They are flagged statically, not link-tested.
- `ninja build/V/ok` prints `16 files OK` only when the check runs; after a relink with identical bytes `ninja` says "no work to do". Use
  `dtk shasum -q -c config/V/build.sha1` for the literal line.
- `dtk rel make` stops at the first relocation target it does not find (one unit per 40 s round); `verify` finds them all at once by reading the
  undefined symbols of the compiled objects (`nm -u`) against the global symbols of the retail objects dtk split (`build/V/obj` and `build/V/<module>/obj`).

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

- **PAL coverage** (above): 24.0 % of the PAL code is verified C after the sweep (39.3 % of the code functions); what limits it now is naming and
  `pool_for.GFZP01` in `config/GFZP01` (table above), then regional fragments. This, not the NRO packaging, is what limits a PAL build.
- **JP**: `orig/GFZJ01` is not in this checkout, so JP cannot be rebuilt or verified here; its numbers come from the committed
  `matching_for` marks. The owner's JP image is needed to go further.
- **PAL on the port today**: the console stays on a black screen (the port's README: the USA code asks for files a PAL disc names
  differently). A PAL-compiled game would carry its own names; PAL 50 Hz video modes and the language set are not measured.
- Port-side work: `compile_game.py` / `link_game.py` per version, the link script, `game_run.c`. None of it is decomp work.

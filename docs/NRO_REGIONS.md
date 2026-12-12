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

## What it says (HEAD of r810, 17,401 functions in USA)

| Version | files | units | functions built from C | share | disc here |
|---|---|---|---|---|---|
| GFZE01 (USA) | 3,881 | 4,389 | 17,401 | 100 % | yes |
| GFZP01 (PAL) | 372 (32 regional fragments) | 625 | 2,910 | 16.7 % | yes |
| GFZJ01 (JP) | 405 (33 regional fragments) | 665 | 3,368 | 19.4 % | no |

By module (PAL / JP): `movie_module` 100 % / 100 %, `car_colchg` 100 % / 100 %, `main` (the DOL) 28.6 % / 38.0 %, `main_rel` 7.4 % / 8.4 %,
`customize` 5.7 % / 8.4 %, `interview` 7.1 % / 2.1 %, `title` 2.0 % / 2.2 %, `option` 1.3 % / 1.3 %, and 0 % for `sel`, `story`,
`pilotpoint`, `winning`, `replay`, `movie` (PAL and JP).

A USA-only unit is *not verified* for the other version, not *different*: PAL and JP build only the units that match their retail bytes
(`matching_for`, default every version) from the USA splits moved to their addresses, and the rest of their code is the retail object.
So "PAL from C" is today 16.7 % of the game. Nobody has measured how much of the remaining 83 % would match if the same source were
compiled with `-DVERSION_GFZP01` against the PAL splits; that sweep (every USA-only unit compiled for the version and compared with the
retail range, in a work copy, marking `matching_for` where it matches) is the first real step towards a PAL build and needs no
new disc. Where PAL differs from USA the fix is a regional fragment (`*_regional.c`), as for the 160 existing ones.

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

- **PAL coverage** (above): 83 % of the PAL code is not verified C. This, not the NRO packaging, is what limits a PAL build.
- **JP**: `orig/GFZJ01` is not in this checkout, so JP cannot be rebuilt or verified here; its numbers come from the committed
  `matching_for` marks. The owner's JP image is needed to go further.
- **PAL on the port today**: the console stays on a black screen (the port's README: the USA code asks for files a PAL disc names
  differently). A PAL-compiled game would carry its own names; PAL 50 Hz video modes and the language set are not measured.
- Port-side work: `compile_game.py` / `link_game.py` per version, the link script, `game_run.c`. None of it is decomp work.

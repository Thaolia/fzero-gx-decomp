# Portable integer types (R5)

Branch `port/portable-types`. This work is part of R5 in `docs/RECOMPILATION_SCOPE.md`: game C
must not depend on a pointer fitting in 32 bits. It does not change retail codegen.

## The types (`include/types.h`)

| Type | Under MWCC | Every other compiler | Use |
|---|---|---|---|
| `s32` / `u32` | `signed long` / `unsigned long` | `int` / `unsigned int` | 32-bit integers |
| `sptr` / `uptr` | `signed long` / `unsigned long` | `__INTPTR_TYPE__` / `__UINTPTR_TYPE__` | integers that hold an address |

Under MWCC, `uptr` and `sptr` are the same types as `u32` and `s32`. A rename from one to the
other therefore cannot change an object file. `u32` stays `long` under MWCC because a plain
`int` changed register allocation in 117 objects (measured 2026-11-28). Private
`typedef long u32;` copies in TU files were removed; a block that compiles without its file
prologue includes `types.h` instead.

## Tools (`tools/portable/`)

All of them run with the system `python3`, which needs the `clang` bindings (python3-clang). Set
`FZGX_LIBCLANG` if libclang is not under `/usr/lib/llvm-{21,22,19}`. Each one parses the sources
as LP64 AArch64, from the decomp root. Each prints what it would do; `--apply` writes the change.
`--only SUBSTRING` limits it to some files. Files are parsed in a pool of processes, one per core;
`--jobs N` sets the pool size, and `--jobs 1` parses in a single process. Under WSL2, work in a
clone on the Linux filesystem (ext4), not on `/mnt/c`. Measured on 8 cores: a full USA `ninja`
takes 1 min 51 s there against 61 min on `/mnt/c`, `mwcc_objs.py compile` 30 s against 21 min,
and a codemod 45 to 50 s (`ptrcast.py`, which tokenizes every cast, takes 8 min).

- **`ptrcast.py`** changes a cast of a pointer, array or function to `u32`/`long`/`s32` into
  `uptr`/`sptr`. It also retypes a `u32`/`s32` local that is cast to a pointer or assigned from
  such a cast, and the inner `(u32)` of `(T *)(u32)x` when `x` is already `uptr`/`sptr` (a no-op
  under MWCC, a truncation on LP64). It never edits macro text or generated headers.
- **`ptrglobals.py`** retypes file-scope integer scalars that hold an address, at every
  declaration in `src/` and in hand-written headers. A declaration in a generated header is left
  as it is. The symbol gets `"type": "uptr"` in its module's `typedefs.json`, and `fzgx headers`
  emits that type on its next run. Arrays are never retyped: a cast of an array says nothing about
  what its elements hold.
- **`ptrbases.py`** retypes `u32`/`s32` parameters and locals that serve as the base of an
  address, as in `(T *)(arg0 + 0x88)`. A parameter is changed in its definition and in every
  prototype of the function. A prototype that already declares a pointer there is left as it
  is, since that is the right type for a port. The function is left alone if another of its
  prototypes is in a generated header, comes from a macro, or spells that parameter as another
  integer or a float.
- **`ptrreturns.py`** retypes functions declared to return `u32`/`s32` when callers cast the
  result to a pointer, or when the function returns `(uptr)p`. The change goes into every
  integer-returning declaration. Prototypes that already return a pointer are left alone, and so
  are `asm` functions, because lint A3 hashes their reviewed signature. clang leaves a leading
  CodeWarrior `asm` out of a declaration's extent, so the tool also reads the return token's
  source line. A wrong pick is fixed at the caller: `CARDGetResultCode` became `sptr` because one
  caller stored its result through a `(void *)` cast into a `void *` field (port request M-001).
- **`ptrfields.py`** retypes `u32`/`s32` struct and union fields that hold an address: the field
  is the base of an integer cast to a pointer, or a pointer is assigned to it. The field is changed
  where it is declared, in `src/` or a hand-written header. When a block repeats a struct definition
  that another block of the same file already has, the repeat gets the same edit. clang drops the
  repeat and binds every reference to the first definition, so the tool finds repeats in the file
  text. Fields in generated headers are not edited: the tool records them in the module's
  `typedefs.json` (`"fields"` for a symbol's own struct, `"target_fields"` for `<T>_Target`, what a
  pointer symbol addresses, `"at_<hex>_fields"` for `<T>_At<hex>`, what its pointer member
  addresses; `structs.field_types` reads all three) and prints the
  `fzgx headers --module M [--tu T.c] --only SYM --write` commands that regenerate each block
  declaring them, in every TU header that repeats the block. `OSModule.h` is left alone: its
  offsets describe the REL file format, which `OSLink` rewrites in place, and a port links
  statically. Running the tool again changes nothing.
- **Lists of declarators.** Rewriting the type token of a `u32 a, b;` list would retype every
  declarator in it. libclang ends the first declarator at `a`, so `a` looks like a declaration on
  its own, and gives the last one, `b`, no type token at all. `_clang.declares_alone` reads the
  file instead. Before this fix, 7 locals on the branch were wrongly retyped this way. The commit
  that adds `ptrbases.py` splits those lines, keeping declaration order and the same line:
  `uptr t0; u32 t3, t5;`. `ptrbases.py` now splits such a list itself when one of its locals is an
  address base, on one line and keeping the order: `u32 a; uptr b; u32 c;`. It leaves alone a list
  that spans lines, follows a qualifier or `for (`, or has an initializer with parentheses or
  brackets. `ptrcast.py` and `ptrfields.py` still leave lists alone.
- **`ptrviews.py`** retypes the u32/s32 view of a memory load whose value is cast to a pointer:
  `(T *)*(u32 *)(p + off)` and `(T *)((u32 *)p)[i]` read through `uptr *` views, and a local
  `u32 *p` (declared alone) whose `p[i]` is cast to a pointer becomes `uptr *p`. The offsets still
  describe the retail layout (R2).
- **`ptrglobals.py --arrays`** does for file-scope u32/s32 arrays, and `u32 *` pointers, what the
  default mode does for scalars, when an element is the base of an integer cast to a pointer or
  receives an address. Both modes take `(T *)(g + off)` as evidence, print why a global is left
  whole with `--verbose`, and print the `fzgx headers --only` commands for generated headers.
- **`i2p_census.py`** sorts every remaining integer-to-pointer cast by where the integer comes
  from: a field, parameter, local, global, return value, array element or constant. Use it to
  choose the next codemod.
- **`mwcc_objs.py`** proves that a change leaves codegen alone:
  `compile OUT` builds every matching GFZE01 C unit with the unit's own MWCC flags, and
  `compare BEFORE AFTER` byte-compares two such trees.

## Verifying a change

You can verify without a USA disc image:

1. Run `python3 configure.py --version GFZE01`, then
   `python3 tools/portable/mwcc_objs.py compile /tmp/before`.
2. Apply the change and regenerate with `configure.py`, then compile into `/tmp/after`.
3. `mwcc_objs.py compare /tmp/before /tmp/after` must report 0 differing objects. The one
   failing unit, `main/dol/data/lbl_80095EC0.c`, already failed before this work.
4. A full PAL build, `configure.py --version GFZP01 && ninja`, must end with `16 files OK`.
5. `uv run tools/fzgx.py lint` must report 0 findings.

These checks do not cover three things: units built only for JP, a USA link against retail,
and regenerating the headers. With the GFZE01 image in `orig/` (`tools/prepare_orig.py`), also run
`configure.py --version GFZE01 && ninja`, which must end with `16 files OK`. The `ptrfields` commit
is the first one checked that way. Units built only for JP still need the GFZJ01 image.

## Status (`port/portable-types`)

| Commit | Change |
|---|---|
| `1d1fc98` | `s32`/`u32` are `int` outside MWCC |
| `a5e669f` | 70 private `long` typedefs removed from 27 TU files |
| `5ee1d17` | 15,478 casts and 515 locals moved to `uptr`/`sptr` (`ptrcast.py`) |
| `457c35b` | 157 globals: 405 declarations moved, plus 15 `typedefs.json` entries (`ptrglobals.py`) |
| `4b52f33` | the tools above, without `ptrbases`/`ptrreturns` |
| `51668cf` | 118 parameters and 99 locals: 367 declarations (`ptrbases.py`), plus the declarator-list fix |
| `0fe5904` | 35 functions' return types: 293 declarations (`ptrreturns.py`) |
| `6912e2e` | 246 struct and union fields (`ptrfields.py`) |
| `0af448d` | `OFFSET_TO_PTR` in `stcoli.c`, by hand: its 42 uses all add pointers |
| `69495fe` | 37 locals declared in lists, split in place (`ptrbases.py`) |
| `145f621` | 72 parameters whose other prototypes already say pointer: 195 declarations |
| `ce1e39e`..`9bfb0a1` | the five codemods rerun after the TU work: 131 casts and locals, 27 globals, 11 parameters, 8 return declarations, 35 fields |
| `2e27e20`, `b68f10f`, `f00eaf4` | 69 fields of generated headers through `typedefs.json` and `headers --only`, 29 headers |
| `0d5b389` | `(T *)(u32)x` with `x` already `uptr`: 78 casts |
| `749bc4d`, `cd44db2`, `5032893` | one prototype per function where a TU's blocks disagreed (`fn_80006354`, `fn_12_F70`, `fn_12_2D58C`, `fn_1_8F198`, `fn_1_55A84`...) |
| `29f94a5`, `7cd31b3`, `c0a46bc` | port requests M-001 (`CARDGetResultCode` is `s32`), M-003 (CARD calls through `card.h`), M-004 (`fzgx_va_start`) |
| `4e2c527`, `02a6d03` | M-005: every game call has a declaration (symbol order only, accepted) |
| `9e48988`, `c6699e6` | `archive.c`, `mpv_dec.c`: pointers and function pointers read with their types; `fn_1_435C` takes `uptr` |
| `2319296`, `5f44294`, `aebfe93` | M-009 (`dolphin/vi.h`), M-007 (thread prototypes in `OSThread.h`), M-006 (`OSArena.h`) |
| `7415447`, `951caed`, `07d8491` | M-010: every GX FIFO write goes through `GX_WRITE_*` (`dolphin/gx_wgpipe.h`) |
| `bda6ce4` | M-008: REL entry points through `FZGX_MODULE_ENTRY` (`rel_module.h`) |
| `4aa0942`, `65197d3` | `ptrviews.py`: 231 memory views, 20 indexed views, 46 local pointer sites |
| `cc36288`, `5515fbc`, `3a563c0` | `ptrglobals.py --arrays` (25 arrays, 4 pointers), `(T *)(g + off)` evidence, the pending generated-header globals regenerated |
| `52b7be4` | `ptrcast.py` drops 147 lifter round trips `(int)(void *)(int)` |
| `15ff10b` | M-012: data units define as `uptr` the globals their headers declare `uptr`; `dataimport` knows `uptr`/`sptr`, `ptrglobals` scans data units |
| `4fd6da0` | M-006, rest: `avdisp_mat.c`, `game_main_disc.c`, `exit.c` call the arena through `OSArena.h` |
| `1244d7d` | M-011: every FIFO store through the literal address goes through `GX_FIFO_LITERAL_*`/`GX_FIFO_PLAIN_*`/`GX_FIFO_PTR_*` (23 files) |
| `d1994ed` | by hand: heap calls pass the handle as an int, SDK address arithmetic through `uptr`/`sptr`, 32-bit register values widened through `uptr`, address views read `uptr` |
| `8f124bb` | seven globals `typedefs.json` already typed `uptr` regenerated in their header blocks (`headers --only`), with their data units |
| `ea29f1e` | four parallel passes over the probe's sites, 45 files: local prototypes follow their definitions, integers carried as pointers become integers, address-holding locals and views read `uptr` |
| `ca9997c`, `9a35cdc` | pointer-holding fields typed in file-local views and generated headers (`lbl_3_data_4648`, `lbl_1_data_414D8`, `lbl_1_bss_38460`, `lbl_3_data_318C`, `lbl_1_data_212A8`, `lbl_1_bss_6D82C`, `lbl_1_bss_3BE4` take their real shape); regional copies follow |
| `99fdaaf` | M-058: `ghost.c`'s `fn_1_F2740` indexed the time table `lbl_1_data_3E5B4` with the unsigned `(a - 1) * 6 + b`; for `a == 0` PowerPC lands 24 bytes before the table, on the last six words of `lbl_1_data_3E53C`, while AArch64 read 16 GiB past it. The index is signed, and outside MWCC `a == 0` reads `lbl_1_data_3E53C[24 + b]` explicitly (the two tables are separate objects on the port); `fn_1_F2338` gets the same `group == 0` read. MWCC unchanged, no device |
| `fca87d1` | LP64 audit X/P lots (9 lots, then their resumption with the `port-fixer` agent, plus the sel state). The audit's X and P findings fall from 233 to 1 (X-retail 115 -> 1, X-copy 100 -> 0, X-lp64 13 -> 0, X-def 5 -> 0) and from 17 to 4 (P-count 4 -> 0, P-ret 3 -> 0, P-struct 1 -> 0, P-trunc 3 -> 2, P-widen 6 -> 2); A-view 240 -> 158, B 1,149 -> 1,098. Objects that relied on retail link adjacency get one owner with the real layout on the M-056 model (hand-owned headers, retail names `#define`d to members outside MWCC, layout checked in the data unit): `TitleOperationState` (title `.bss` 0x2A8), `ArchiveState`/`ArchiveEntry` (archive handle now `uptr`), `MemcardTask`, `PtclPutState`, `BgCasState`, `ProfileState`, `live_camera_state` (main_rel `.bss` 0x1148-0x17C0), `SelState` (the sel module's view of `lbl_1_bss_8B3A0`, whose pointer at 0xA4 shifts everything after it on LP64), `SfdMpvDefaults` (one definition of `lbl_12_bss_96A0`), `MwsfdLibBss`, `PrintEntry` (driver's print table), `AXOutTask`, `CustomizeMachineSlot`, `CarPanel`, `ProfileScene`, `InterviewRodata`, ... When the users are spread over too many files, each access names the object it reaches instead: new `include/fzgx_run.h` (`FZGX_RUN`, `FZGX_RUN_ADDR`, identity under MWCC). Per-function copies are aliases of their owner outside MWCC (writes were lost on the port: ghost's mode dispatcher, `operation_c.c`'s allocated object, enemy_ctrl's `fwrite` of a null pointer, camera's state, the customize callbacks). Also: big-endian text words in title's `.data` read through `TITLE_TEXT_WORD`; `AIInitDMA`/`DSPSendMailToDSP` through `FZGX_MMU_HANDLE`; `ADXT_IsEndcode`, `fn_12_2A508`, `fn_1_130EE8`, `fn_1_FE5C4`, `fn_3_11FB4`, `fn_3_11F60` take `uptr`; strides `sizeof(CustomizeMachineSlot)`/`ARCHIVE_ENTRY_SIZE`/`sizeof(CarPanel)`. `lp64_audit.py` ignores unevaluated operands (`sizeof`, `__typeof__` in a cast type). Devices 749 -> 757 ( `_prolog_b.c` `fn_1_3238`, `background.c` `fn_1_9A958`, `file_io.c` `fn_8007B1CC`, `profile.c` `fn_16_18CC`/`fn_16_1D18`, `spline.c` `fn_1_F70D0`, `effect_car.c` `fn_1_6E62C`, `archive.c` `fn_1_12A290`). Port: GCC failures unchanged (22), split objects 117 -> 63 (the owned ranges leave `split_objects`), abi-check 1,176 -> 1,156 (`arg_count` 2 -> 0). Left: `fn_1_5124` and `fn_1_3F8C` (main_rel prototypes), `lbl_3_bss_7EDD8`'s pointers (an 0x68-byte object viewed at PowerPC offsets in many places), the 0x440-byte customize entry stride, the particle model pointer in `fn_1_9FA18`, `operation.c` `fn_8_BAEC`/`BC04` clears at PowerPC offsets, the sofdec player view stride (0x228) |
| `a0e222a` | M-057: main_rel's arena split `fn_1_668` stored the load work buffers' addresses through `u32 *` views of its table `lbl_1_data_8`, so the port's file loader read into a truncated address. The table's entries (`include/rel/main_rel/data/lbl_1_data_8.h`) and `fn_1_668`'s view are `uptr *`; `lbl_1_bss_958` is `uptr[2]` (users `load.c`, `load_regional.c`, `motasglist_b.c`, `data/lbl_1_data_0.c`), `lbl_1_bss_C` `uptr[72 / sizeof(uptr)]` (72 bytes either way, 4-aligned under MWCC); the table has only these two entries. No device |
| `20970fb` | Project agent `.claude/agents/port-fixer.md` (Sonnet) for DECOMP_REQUESTS / `lp64_audit.py` / abi-check lots: hard rules, checks, port helpers and the fix for each defect class, so a lot's brief only names its findings and files. Its checks move from session scratch space into the tree: `tools/portable/unitcheck.py` (MWCC objects of the given sources against a baseline in `.fzgx/portable/mwcc_base`, made with `mwcc_objs.py compile`; takes its own lock), `tools/portable/regcheck.py` (PAL/JP fragment objects of a TU, HEAD vs working tree, HEAD's `include/` extracted on every run) and `tools/portable/gccone.sh [--warn]` (the port's AArch64 GCC flags) |
| `007868f` | M-056 and the unprototyped declarations (M-055's class). M-056: title's `.bss` 0x0-0x2A8 (11 retail objects, `lbl_8_bss_0` to `lbl_8_bss_238`) is one hand-owned `TitleState` (`include/rel/title/title_state.h`, checked against retail in `data/lbl_8_bss_0.c`): under MWCC `TITLE_STATE` views `lbl_8_bss_0` and the per-object definitions stay; elsewhere it is the single object `title_state` (0x2B8 on LP64) and every retail name of the range is a `#define` to its member, so `_prolog` and `fn_8_AA8` share the task pools; `unk_8` is `void *`, the two task pools `unk_234`/`unk_238` are `uptr`; the primer copies of the range are MWCC-only (port: `lbl_8_bss_234`/`238` and their copies leave `split_objects`). Unprototyped declarations: the 395 `extern T f();` of the tree (3 agents) get the definition's prototype or are removed when unused; K&R definitions and callers passing varying counts are kept. Real ABI defects fixed on the way: `fn_800736C0`/`fn_80035828` colors passed by address where the definition takes a 4-byte struct by value; `lg.c` `fn_8006B628`'s configuration pointer typed `u32`; `fn_12_3148` (SFX work buffer) takes `uptr` as M-055 did; calls that relied on registers still holding an argument now pass it (`fn_8006F828`'s f1, `fn_1_46C70`/`46DC4` (PAL/JP), `fn_1_72318`, `fn_12_24990` x6, `fn_12_3A36C` x4, `fn_12_356E8`, `fn_12_3054`, `fn_12_3428C`, `fn_12_3A3CC`, `fn_12_3A52C`, the ADXT wrappers, `fn_80072A50` -> `GXSetTevSwapModeTable`); `avdisp_mat.c`'s step counter read as `s32` instead of 8 bytes; empty or parameter-ignoring definitions take the argument their callers pass (`fn_1_F190C`, `fn_3_146BC`, effect_car particles). Devices 738 -> 749 (calls where retail loads an argument the definition never reads, or a by-value struct changes frame order: `ghost.c` `fn_1_BC29C`, `emb_memcard.c` `fn_1_BC29C`, `phys.c` `fn_1_DD890`, `sel_static_disp_c.c` `fn_1_55FF0`, `background.c` `fn_1_9D230`, `perfdraw.c` `fn_80035828`, `avdisp_mat.c`/`avdisp_mtx.c` `fn_800736C0`, `profile.c` `fn_1_486C4`, ...). Port: GCC failures unchanged (22), split objects 119 -> 117, abi-check 1,187 -> 1,176 (`pointer` rows 2 -> 0; the 2 `arg_count` rows the new prototypes exposed are fixed here). Left: `fn_10_1D314` and `fn_16_6834` without prototype (existing device / K&R whose unread parameter renumbers `@49`); the `lg` handle (an entry pointer kept in `u32` through `_prolog_b.c` and `ranking.c`); title's `operation.c` state (`lbl_8_bss_2A8`..`2BC`, same class as M-056) |
| `58798b2` | `tools/portable/lp64_audit.py` gains two checks for the M-049/M-050/M-055/M-056 class. X (views past an object): the address of a global (`&g`, arrays, `&g.m`, through casts, `+ C` and locals) is followed to every access (dereference, constant index, member, memset/memcpy of constant size, a struct view passed on) and its PowerPC and AArch64 extents are compared with the C definition and the retail size in `symbols.txt`; X-retail (past the retail object: relies on retail adjacency, lists the objects it lands on), X-def (C definition smaller than retail), X-lp64 (only the AArch64 extent overflows), X-copy (a per-function `<fn>__[fzgx_obj_]<object>` copy defined as its own storage and used). P (call against definition, AAPCS64): every direct call compared with the indexed definition (parameters actually read, variadic, K&R by tokens): P-trunc, P-widen, P-float, P-struct (HFA, <=16 bytes in registers), P-count (missing arguments the definition reads), P-ret (result used from `void`/other class); each call marked `unproto`/`proto`/`knr`/`cast`; informational P-int64, P-struct-reg, P-unread, P-count-info in the JSON. New options `--index REPORT.json`, `--raw`/`--from-raw`. It finds M-050 (`9c81825~2` `_prolog.c`), M-056 (`1108ee2` `title.c`), M-055 (`1108ee2~2` `sound.c`) and M-049 (`7e43d7b~1` `avdisp_mat.c`) in their unfixed revisions. Whole tree (working tree during the unprototyped-declaration pass): X-retail 115, X-def 5, X-lp64 13, X-copy 100, P-trunc 3, P-widen 7, P-struct 1, P-count 14, P-ret 3; hand-checked precision ~94% on X, ~93% on P |
| `fe10d82` | M-055: the sound engine start-up `fn_80068BFC` takes its work buffer (`arg3`) as `uptr`, and so does `fn_80067F68`, which it forwards it to; its sixth parameter, overwritten before any read, is a local, so the definition takes the five arguments its caller passes. `sound.c` calls it through the prototype of the new `include/sasnd/sasnd_api.h` instead of `extern s32 fn_80068BFC();` (`sasnd.h` itself clashes with `sound.c`'s private types): through the unprototyped call the 64-bit pointer reached a `u32` parameter, and the sound effect bank was copied to the buffer's low 32 bits. MWCC output unchanged, no device |
| `cc31fb7` | LP64 audit lots 1-7 (`tools/portable/lp64_audit.py`, 7 agents on disjoint file sets) and M-054. Actionable audit findings 2,088 -> 781 (A 304 -> 76, A-view 676 -> 219, A-stride 12 -> 8, B pointer 422 -> 156, B-widen 606 -> 303, C 35 -> 2, D 33 -> 17); each lot checked every finding and left false positives with a reason. Boot path: the AV model/texture loader (`avload.c` `TexFile` handle, model table and material texture words through `FZGX_MMU_HANDLE`/`ADDR`, the GCMF signature read big-endian), `mix.c` channels indexed by type, the sound bank header (`sasnd_core.c` `fn_80065F34`, `fn_80066C14`) read big-endian, `_prolog_b.c`'s task manager (slot tables at pointer strides), `game.c`/`interview.c` ADXT handles in pointers, `memcard.c` allocations by `sizeof`, the `FontDrawPacket` copies sized by `sizeof(FontDrawPacket)` in ~15 files, `car.c`'s `Car`/`CarBody` arrays by `sizeof`, the THP decoder context typed, `toolkit_b.c`, accessory records, CRI cvFs and MFCI callbacks. New hand-owned headers `include/rel/main_rel/game_task.h` (the game-task hooks) and `include/rel/main_rel/task_pool.h`. M-054: the task-node pool `fn_1_3CF0` builds is sized by `TASK_POOL_SIZE(count)` (`offsetof(nodes) + (33 + count) * sizeof(node)`: 0x173C/0x9BC/0x5CC on PowerPC as retail, 0x2968 for 0x80 nodes on LP64) in title, sel, winning, customize and story; it filled its slot array 4 bytes apart. Devices: 1 (737 -> 738, `cri_cvfs.c` `fn_800551D0`). Port: 22 GCC failures and undefined symbols unchanged, split objects 123 -> 119, abi-check 1,187 with the 2 new `pointer` rows (`fn_80026D70`/`D90` callers) fixed in this commit. Left: module-scale owners (stage buffer `lbl_1_data_2A7E0.unk_3C`, `SelState`, the 0x620-byte car record, the emblem projection record, effect pool, MPV/SFD/`MwsPlayer`/SFX contexts), the course collision data (`stcoli.c`, big-endian with relocated pointers: needs a host converter like M-044), cross-file prototypes the lots listed (`fn_1_4060`, `fn_1_3FDA8`, `fn_1_86244`, `fn_1_810E4`, `fn_1_150464`, ...) |
| `ed17eca` | M-052, reopened: `Fn1A5AA0Section`, the view of the disc REL header in `fn_1_A5AA0` (`sound.c`, `sound_regional.c`), declared the prolog offset `unk34` as a function pointer, 8 bytes on LP64, so `unk48` (fixSize) sat at 0x50 and `16c66c2`'s big-endian read took a zero word (the module was linked with its own image as bss). Outside MWCC `unk34` is a `u32` (the macro `FZGX_MODULE_ENTRY` does not use the field there), and `CHECK_OFFSET_FIXED` pins `unk20` at 0x20 and `unk48` at 0x48 on both ABIs. Verified alone in a separate worktree: 16/16 both regions, lint 0. MWCC output unchanged (PAL/JP fragments too), no device |
| `383b11d` | M-053: `title.c`'s `fn_8_B7C` reads the submode table `lbl_8_data_318` through its real entry (`u8 *` name, three function pointers: 16 bytes on PowerPC, 32 on LP64) instead of a view of 4 bytes of padding, a `uptr` and two `u32`; the two functions it hands to `lbl_1_bss_71688`/`7168C` stay pointer-wide (all their declarations are `uptr` or function pointers). For submode 158 the port called entry 4's name. Verified alone (HEAD + this change in a separate worktree): 16/16 both regions, lint 0. MWCC output unchanged, no device |
| `cddd625` | New audit `tools/portable/lp64_audit.py` (libclang, every source the port compiles, PowerPC and AArch64 layouts side by side; `--compile-game`, `--only`, `--jobs`, `--file COPY=src/PATH` and `--root DIR` to audit an old revision; JSON + markdown). Checks: L layout-variant types and globals; A PowerPC byte offsets/strides into layout-variant objects (resolved to the field and its LP64 place), A-view casts to a conflicting/overflowing view, A-stride; B 64->32 truncations of pointer-derived values (explicit `(u32)(uptr)` too) and B-widen addresses rebuilt from 32-bit values; C memset/memcpy/alloc sizes equal to the PowerPC sizeof of a variant type (including `fn_80008BA8`/`fn_80008BEC` and the game's allocators); D (heuristic) native multi-byte reads from buffers a loader filled. It finds M-040, M-044, M-046 and M-051 in their unfixed revisions; hand-checked precision ~29/30 on A, B:pointer and C. At `64f6768`: A 304, A-view 676 (340 are 0x58-byte `FontDrawPacket` copies), A-stride 12, C 35, B:pointer 422, B-widen 606, D 33 |
| `16c66c2` | M-052: `fn_1_A5AA0` (`sound.c`, the USA build's copy; `sound_regional.c` for PAL/JP) reads the loaded REL header's `fixSize` (0x48) and `bssSize` (0x20) with `FZGX_BE32_LOAD`: the header is big-endian disc data until `OSLink`, and the native reads asked the heap resize for 0x56050000 bytes. Its `link` was already `uptr` and the loaded-module stack pointer slots since `89f1afd`; the `_prolog` address goes through the port's `FZGX_MODULE_ENTRY`. MWCC output unchanged (PAL/JP fragments too), no device |
| `89f1afd` | M-051: `heap.c`'s block resize `fn_80009CD4` and its `find_block` go through `Cell *`/`HeapDesc *` and the file's `DLExtract`/`DLInsert`/`DLAddFront`, `HEADERSIZE`, `ALIGNMENT` (as `OSAllocFromHeap`/`OSFreeToHeap`) instead of PowerPC offsets and `u32` links; the refusal threshold is `size + 2 * HEADERSIZE` (64 on PowerPC, 128 on LP64, so a split never leaves a cell smaller than its 0x30 header). A host model (real `heap.c`, LP64, ASan/UBSan, `OSCheckHeap` after each case) passes shrink, no-room at the exact limit, smallest split, merge with a free neighbour, same size and growth. Same path: the stack of loaded modules `lbl_1_bss_6F5C4` (pushed by `sound.c`'s `fn_1_A5AA0`, checked on unload by `relocation.c`'s `fn_1_A5C98`) holds pointer slots outside MWCC. MWCC output unchanged, no device |
| `bcd0c2a` | M-050: main_rel's game-mode state (`.bss` 0x960..0x96F: mode, submode, previous and next mode/submode, `unk_C`) is one `GameModeState game_mode_state` outside MWCC (new `include/rel/main_rel/game_mode.h`, `CHECK_*_FIXED` in its data unit since `rob.c`/`sel_b.c` define their own `CHECK_*`); the seven retail names are `#define`d to its fields in the ~70 files that use them, `fn_1_ECC`'s five private copies are gone and `fn_1_E9C` writes fields instead of `&lbl_1_bss_960 + 0..0xC` (the port read mode 0 and asked for `fze.advertise.rel`). `tools/portable/scaffold_alias.py` now also aliases copies named without an `fzgx` marker (`<function>__lbl_*`), copies with an initialiser whose AArch64 bytes equal the owner's, and layout primers (`= {1}`) whose relocations the unit's `pool` mapping rebinds to the owner (by name, or by anonymous section with the offset checked in an MWCC object); `const` duplicates with equal bytes are kept; copies with the owner's values under another element width (`u32[]` over a byte array) are refused. 273 more copies aliased in 27 files. MWCC output unchanged, no device. Port: `link_game` split objects 254 -> 123 (current counting), 22 GCC failures and undefined symbols unchanged. Left: 76 pointer-holding owners to type by hand (main_rel `7AE88` has 96 copies), 21 byte-array owners whose copies are typed wider, 6 owners without a C definition, `enemy_ctrl.c`'s doubly defined `7AC50`/`7AC54` |
| `7e43d7b` | M-049: values used from functions defined `void` (port `abi-check` `void_return`: 109 -> 6, the 6 left are uses inside `#ifdef __MWERKS__` branches the scan does not tell apart). Where callers really read the value the definition returns it explicitly: `fn_80071794` is `void *(u32 size)` and passes the size to the allocation hook it called with no argument (`AvloadAllocFn`), `fn_8007785C` keeps pointers and sizes its matrix table `count * sizeof(void *)`, the ADX decoder getters (`fn_80041530`..`fn_800416A8`), `fn_800570DC`, `fn_8008D410`, `camera_forward_status`, `fn_1_12A32C`/`12AAC8`, `fn_1_181CC`/`181F0`, `fn_1_4404`, `fn_1_10780C`, movie_module's `fn_12_2B188`, `35018`, `3503C`, `49AC`, `A7B0`. Where the function is really `void` (GX and other SDK calls, `LSC_CallErr`, `SJCRS_Unlock`, `LCQueueWait`, the ADX lock, mathutil, ~40 game functions) the callers' declarations are fixed and dead assignments of the non-value removed; `bg_san_c.c` called `fn_1_7B054(fn_1_5948(index))` where retail makes two calls. `lbl_801A6DA8` is `uptr` outside MWCC. Devices: 4 (733 -> 737: SJ `unget`/`put` early returns in `sj_mem.c`/`sj_rbf.c`, `adx_sjd.c`'s `s32` view of `fn_8004559C`, which returns `s16`). Port: 22 GCC failures, 80 split objects, undefined symbols unchanged, abi-check 1,180. Left: `Model.buf` (`avdisp_tail.c`) keeps the allocated buffer in a `u32` file-format field; `sud_lib.c`'s `unk_58` carries a pointer in a `u32`; parameter widths kept wider than the definitions where the exact type changes MWCC output |
| `b80cc72` | M-047, end: the 31 `overflow` rows left after `1bf8c8b` (port `abi-check`: 31 -> 0). src/dol: `RunQueue` is one object with the idle thread and context outside MWCC (`include/dol/os_thread_statics.h`), the OS reset/reset-switch, PAD, AI, ARQ, AX, GX and MIX objects are defined with their SDK types, the `OSTime`s dtk split into two words are one object, PAD's SI commands stay byte strings. main_rel: ghost.c's `.bss` (`7B180`..`7EFCF`) is typed in `include/rel/main_rel/ghost_state.h` with ~700 per-function copies `#define`d to it, sel_static_disp's state (`8E518`) in `include/rel/main_rel/sel_static_disp_bss.h`, phys.c's literal pool in `include/rel/main_rel/phys_pool.h` (pointer tables read by field), `38460` is `uptr[7]` everywhere. interview: the whole module `.bss` is typed in `include/rel/interview/interview_state.h` (47 more copies that were separate storage on the port now alias it). movie_module: `lbl_12_bss_7C64` is `SfdLibraryWork` for every user and defined once; `fn_12_342E4` returns `const char *` through a typed `MwsPlayer.lsc`. customize: `toolkit_b.c`'s pool view names its literals outside MWCC. Devices: 4 (729 -> 733 in the tree; the commit message of `b80cc72` says 5: `ghost_state.h`, `sel_static_disp_bss.h`, `interview_state.h` keep the retail byte view under MWCC; `fn_17_4FE0`'s typed body). Port: 22 GCC failures and undefined symbols unchanged, split objects 111 -> 80, abi-check 0 overflow. Left: memcard.c reads ghost's card request `7ECB4` past its pointer with PowerPC offsets; `game.c`'s `fn_1_3FDA8(u32, u32)` takes interview heap buffers; the MPV context's `u32` pointer slots read by asm kernels; toolkit_b's other pool views (pointer-free) |
| `bb961e5` | M-048: CRI interface tables whose three reserved leading words were `u32` while their readers declare pointer-sized slots (`void *reserved[3]`) become `void *` in the data headers (`lbl_80132300` ring-buffer SJ, `lbl_801322D0` memory SJ, `lbl_12_data_D38` movie player interface): on LP64 `get_count` sat one slot off and `adxstm_CreateIn` called `get_chunk` with two arguments (`offsetof(Data_lbl_80132300, at_24)` is now 72). `lbl_12_rodata_E34` is `fn_12_2E374`'s `[9][2]` handler table: its empty row is two function-pointer slots and, outside MWCC, `sfd_tim.c` indexes it by pointer slots instead of 4-byte strides. Verified alone (HEAD + this change in a separate worktree): 16/16 both regions, lint 0. MWCC output unchanged, no device |
| `1bf8c8b` | M-046 and M-047: objects defined smaller than their users declare on LP64 (the port's `abi-check` `overflow` kind: 180 -> 31). ADX/sound middleware: one `ADXTHandle` in the new `include/adx/adxt.h` (11 copies gone) and ADXF types in `include/adx/adxf.h`; the handle/slot tables (`lbl_80178CBC` ADXT, `801798C0` SJD, `8017BF78` SJE, `8018AE1C` SJ memory, `8017E5BC` ADXPD, `8017A29C` basic decoder, `80188A8C` LSC, `8017D708` ADX streams, ADXF state, `80192BD0` RNA resources) are defined with their real types outside MWCC (retail blobs kept under MWCC), and clears/strides use `sizeof`; `adx_stmc.c`, `lsc.c`, `adx_tsvr.c` and `adx_xpnd.c` go through one type per object instead of PowerPC byte views; `sasnd`'s `SndState` accesses use `SND_OFS()` and the track table `lbl_80192D68` is `SndTrack[16]` (it overwrote the heap state on the port). main_rel: pointer slots defined `u32` become `uptr` (movie entry points `A8`..`194`, `3E020`, `6EA78`/`7C`, `DA8`, `86EC0`, ...), data units take their users' types (`84`, `8B614`, `4C810`, `DCC`, `6EA58`/`68`), oversized declarations are corrected, multi-object views get one owner outside MWCC (`DB8`, face's `7ACD8`, five rodata pools); `sound.c`'s `.bss` state is typed in the new `include/rel/main_rel/sound_state.h` (`SoundStreams`, `SoundControl`, `SoundSystem`, ...) with ~145 per-function copies `#define`d to it outside MWCC. Other REL modules: movie_module MPV VLC tables, SFD library work (`include/sofdec/sflib.h`), `SFTST_DebugOutput`, paste banks (`include/rel/customize/paste_banks.h`), sel/profile/interview/title views. src/dol: `AlarmQueue`, `Ecb`, `WaitingQueue`, `gTRKState`, SI steering, heap contexts, AHX, AV slots. The AV callback setters `fn_80074A7C`/`fn_8006FFCC` take function pointers (`include/dol/av_callbacks.h`). Devices: 19 (710 -> 729 in the tree; whole bodies or data definitions where the typed form renumbers `@N`, changes small-data or alignment). Port: 22 GCC failures and undefined symbols unchanged, split objects 118 -> 111, abi-check 1,261 (overflow 31, struct_by_value 7 = `uptr` movie slots declared as function pointers in `movie.c`, same width). Left: the 31 overflow rows (`RunQueue`, OS reset/reset-switch, PAD, AI, ARQ, AX, GX misc, MIX in src/dol; the module-state clusters `lbl_17_bss_0`, `7B180`, `8E518`, `38460`'s game.c view, `7C64`'s `sfd_set.c` view, pools `rodata_6780`, `3_rodata_768`); objput's hook kept in a `u32`; `mwsfdsl.c`'s `fn_12_342E4` returns a file name pointer as `int` |
| `fc7a0bf` | M-045: the two LZSS stream decoders that assemble their 8-byte header high byte first into `u32` words and read it back with `__lwbrx` (`live_camera.c`'s `fn_1_12B88`, `som.c`'s `fn_1_1304C`) store the words big-endian outside MWCC (`FZGX_BE32_STORE`), so `__lwbrx` reads the stream's little-endian `end`/`size` as on the console (a host model of `cardata.lz`'s header gives `size` 0x549A instead of 0x9A540000). The other `__lwbrx` users read memory directly (file buffers, `_prolog.c`'s car data, `bg_win.c`'s `swap32`) and are right on a little-endian host. MWCC output unchanged, no device |
| `50f0155` | M-044: `bitmap.c`'s texture bank loader `fn_1_47AD4` is typed (`BitmapResource *`, `BitmapImages *dst`, `u8 *hdr`, `BitmapImageInfo` entries) instead of a private 0x28-byte view and raw `dst+4`/`dst+0xC` words; it reads the bank's big-endian count with `FZGX_BE32_LOAD` and, outside MWCC only, puts the 16-byte texture headers in host order once (every reader goes through `images->info`: `sprite.c`, `font_b_regional.c`, `fn_1_48730`); `info`/`textures`/`images` keep full pointers. `include/fzgx_endian.h` gains `FZGX_BE16_LOAD`. The three bitmap heaps `lbl_1_data_6CA0` are `BitmapHeaps` (`{s32 handle; uptr base; u32 size}[3]`, `bitmap_resource.h`; `typedefs.json` names the tag, `bitmap.h`/`load.h` regenerated; size checks in its data unit, since `sel_b.c` defines its own `CHECK_SIZE`): the heap base no longer goes through an `s32`, and `bitmap.c`/`load.c` index slots instead of 3-word strides. MWCC output unchanged, no device. Port: 22 GCC failures, 118 split objects and undefined symbols unchanged, abi-check 1,435 |
| `a9e87bf` | M-043, load.c's state: main_rel `.bss` 0x384B8..0x3DFF4 has one definition per object with real types in the new hand-owned `include/rel/main_rel/load_state.h` (MWCC `CHECK_OFFSET`/`CHECK_SIZE`): `lbl_1_bss_384D8` is `LoadTable` (`LoadEntry entries[0x400]` + `LoadCommand commands[0x200]`, 0x5800 on PowerPC, 0x9000 on LP64), `384D0` `LoadArqState`, `3DCDC` `LoadArena`, `3DCE4` `LoadArqSlots`, `3DD28` `LoadStream` (work handle `LoadWork`, ARQ requests and callbacks; replaces the port-side `load_arq_queue`), `3DFF4` `LoadArenaEnd`; `typedefs.json` names the struct tags and `load.h` is regenerated; outside MWCC every per-block copy in `load.c` and `motasglist_b.c` is a `#define` to the owner's typed member, and the private 0x10-byte slot / 0xC-byte command views and PPC byte strides go through `LoadEntry`/`LoadCommand`. Devices: 4 (`load.c` `fn_1_45E98`, `fn_1_465D0`, `fn_1_469BC`, `fn_1_46A8C`: the MWCC body addresses the whole `.bss` block from `lbl_1_bss_384C0`). Left: `lbl_1_bss_958[0]` (`u32`) carries the stream buffer address; `384C8`/`384CC` stay `u32` read through `volatile s32` casts |
| `b0c619d` | M-043, the other split objects: new codemod `tools/portable/scaffold_alias.py` (libclang + devkitA64 size probes; dry run by default, `--apply`, `--exclude-file`, `--exclude-range`, JSON/markdown report) turns a layout-scaffolding copy (`*fzgx_obj_lbl_*`, `*lbl_*__fzgx_offset_*`) into, outside MWCC, `FZGX_OWNER(OWNER)` + a `#define` at its retail offset, when the owner has one C definition, owner and copy are pointer-free with the same size on PowerPC and AArch64, the copy has no initialiser and the name is file-local; the MWCC branch is the original text. Applied to 37 files: 2,115 of 2,991 copies aliased, 783 refused (478 pointer/size, 299 initialiser, 6 other). Port: `link_game` lists 118 split objects (was 489), duplicates and undefined symbols unchanged, abi-check 1,435 (data 874, benign 525, unparsed 36), probe 0 `ptr_int_cast`. Left: 66 owners that hold pointers or `long`s need hand typing like load.c's (main_rel `17C4`, `38458`, `6D620`..`8EF20`, `F68`; customize `140`..`A2454`; title `234`..`550`; movie_module `1B75C`..`7C5C`; interview `4`..`198`; profile `0`, `150`), copies with initialisers, `enemy_ctrl.c`'s doubly defined `7AC50`/`7AC54` |
| `c43b274` | M-042: main_rel's file loader handle (`LoadFile`: `s32 kind; AvFile file; LoadEntry entry;`, 0x5C on PowerPC, 0x88 on LP64) and the prototypes of `fn_1_45730`/`45850`/`458A0`/`45964`/`45B2C`/`45B68` live in the new hand-owned `include/rel/main_rel/loadfile.h`; every caller declares a `LoadFile` instead of a PowerPC-sized blob (`u8 [0x5C]`/`[0x58]`/`[0x60]`/`[0x50]`, `u32 [24]`, private `LoadResult`/`SelArcInfo`/`FileInfo`/`MovieLoadResult`/`File_72C0`/`Sig_*_LoadResult` types) in bitmap, som, bg_common, stcoli, ghost, mdlload, archive, background, main_rel `_prolog`, title operation (and its regional copy), emblem, emb_paste_editor, enemy_ctrl/_c, car, sel, memcard, movie, interview, live_camera; local prototypes of the six functions are gone (enemy_ctrl_b, coli, coli_b, objput, rob, font_d_regional); the handle reaches `som.c`'s `fn_1_1304C`/`fn_1_1350C`/`fn_1_1361C` and `live_camera.c`'s `fn_1_12FD4` (called from `archive.c`, now prototyped) as `LoadFile *` instead of `u32`/`void *`. Every size change measured neutral: no device. Port: 22 GCC failures and undefined symbols unchanged, abi-check 1,437 (data 876, benign 525, unparsed 36; the 5 new data rows are rodata views in untouched `sel_static_disp*.c`), probe 0 `ptr_int_cast`. Left: `archive.c`'s 0x6C-byte archive table (`lbl_1_bss_897AC`, per-block copies) keeps a heap pointer in a `u32` at +0x68 and an `Fn8006A3DCResult` at +0x4C: module-scale data ownership |
| `245e49a` | M-041: the three LZSS decoders (`live_camera.c`'s `fn_1_1289C`, `som.c`'s `fn_1_1304C`, `sample/_prolog.c`'s `fn_18_444`) return `&size`, the address of a dead local their callers read right after; MWCC keeps that, outside MWCC the value goes through a function-local static (GCC had compiled `fn_1_12860`'s read as a NULL load). `replay.c`'s `fn_1_F2CD8` writes the caller's `ReplayEntry *` cursor through a byte-pointer view: outside MWCC that view is `may_alias`, or GCC's type-based aliasing keeps the caller's `entry` at NULL (25 `-Wnull-dereference` sites gone). MWCC output unchanged, no device. Left: `sfh_main.c`'s `fn_12_3310C` `potential` NULL (`last` when `count <= 0`, unreachable while the used index is non-negative); other byte views over typed objects carry the same aliasing risk, which `-fno-strict-aliasing` on the port side removes as a class |
| `9ea40de` | M-040: `memcard.c`'s two card records (`lbl_1_bss_716C8[2]`, `lbl_1_bss_71810`) have one type, `fn_1_AAB98_Entry` (0xA0 on PowerPC, 0xB0 on LP64, work object `fn_1_AAB98_Obj` at +0x24), in the new hand-owned `include/rel/main_rel/memcard_card.h` with MWCC `CHECK_OFFSET`/`CHECK_SIZE`; every handler, `memcard_regional.c` and `fn_1_B3900` index it instead of five views of different LP64 sizes and `+0xA0`/`index*0xa0` byte strides (the port's `fn_1_B7E48` crash read `[1].unk_24` at 0xCC); the request object passed to `fn_1_AA6D8` is one `MemcardRequest` (real pointers at 0x8/0xC/0x14/0x18) in memcard and in every builder (`sel/record.c`, `sel/sel.c`, `option/_prolog.c`, `pilotpoint.c`, `title.c`, `archive.c`, `custom_memcard.c`, `ghost.c`); the directory buffer `lbl_1_bss_77380` and `unk_94` are `McFile[2][128]` (run-time memory built from `CARDGetStatus`, `info` a real pointer; `ghost.h`/`memcard.h` regenerated with guarded fallbacks); `lbl_801A6410` is the `u32` heap handle it is defined as. Devices: 31 in memcard*.c (18 before), whole bodies where the typed form drops compiler temporaries and renumbers `@N`. Port: abi-check 1,433 (data 871, benign 526, unparsed 36), probe 0 `ptr_int_cast`, 22 GCC failures unchanged. Left: `lbl_1_bss_8CA40` (custom_memcard/archive state) still read through several views; private LP64-consistent views `CardTask`/`MemcardCard`/`B03CC_State`; `DriverSub` (request type 6) |
| `6066607` | M-039: `rel/sample/_prolog.c` builds the `line__.bin` name, decrypts it and reads the decoded REL header big-endian on any host through the new `include/fzgx_endian.h` (`FZGX_BE32_LOAD`/`STORE`/`XOR`, `FZGX_BE16_STORE`: plain accesses under MWCC, byte-wise elsewhere); a little-endian model of the name code gives `enemy_line/line__.bin` |
| `09f9e3d` | M-038 and M-037's last sites: SDK objects that game and middleware code re-declared with their PowerPC layout take the SDK type (`DVDFileInfo`/`DVDCommandBlock` in `game_main.c`, `sample/_prolog.c`, `face.c`, `gcci.c`, `memcard.c`, `sound.c`, `avdisp_head.c`, `fn_80070E1C.c`; the av-layer file handle is `AvFile` in the new `include/dol/avfile.h`; `OSThread` for the ADX threads, `OSAlarm` for PERF, `ARQRequest` in `load.c`, `OSContext` in the SI sampling handler, one `GXFifoObj` in `include/dolphin/gx/GXFifo.h`); objects whose retail size differs keep it under MWCC (`AvDispModelFile` = `DVDFileInfo` + 4 bytes, the ADX thread blob); `bg_common.c`'s streaming thread, `load.c`'s ARQ queue and `live_camera.c`/`som.c`'s request reach one real object outside MWCC instead of per-block copies (`bg_common.h`'s `lbl_1_bss_854B8` typed with an `OSThread` and its stack; `structs.py` knows `OSThread`/`ARQRequest`); function pointers stored in `u32` data become `uptr` (`lbl_801A6708`, `lbl_801A6D08`..`D24`, the `fn_80070AC0.c` setters); the TRK comm table is typed (`include/dol/trk_comm.h`); `GXSetDrawSyncCallback`/`GXSetDrawDoneCallback` (`include/dolphin/gx/GXMisc.h`) and `GXInitTexObjLOD` (`include/dolphin/gx/GXTexture.h`) have one prototype; the probe's 50 `ptr_int_cast` sites are gone (`game.c`'s `lbl_1_bss_5100`, `coli.c`'s curve keys through `FZGX_MMU_ADDR`, `load.c`'s callbacks, title/sel/prog/replay/movie/pilotpoint/TRK globals). Port: abi-check 1,435 (data 873, benign 526, unparsed 36), probe 0 `ptr_int_cast`. Left: other per-block copies of `load.c`'s 384C0..3DD28 cluster (module-scale data ownership), `motasglist_b.c`'s initialiser copies, `bg_common_regional.c`'s `u32 lbl_1_data_3F284` |
| `67b9858` | M-036 finished: the port's abi-check reports no dangerous cross-file mismatch (struct by value, pointer, pointer storage, float, argument count, unprototyped: 1,094 at `6416ee5`, 0 now); `include/font_color.h` gives every font colour caller one by-value spelling outside MWCC (`FONT_COLOR_WORD_AT`/`FONT_COLOR_BYTES_AT`), GXSetTevColor and the matrix loads follow, the heap functions `fn_1_45D0`/`4630`/`46B4` have one prototype in every caller, background.c's section view of fn_1_9AA2C's tables reads the real objects outside MWCC. Left as R2 layout work: pointers still stored in 32-bit fields or globals (the ABI is right, the storage is not), the ADX error state split over three data units, and byte-order aliasing of colour words |
| `16c9cc5` | M-036, third pass and the probe's 71 `ptr_int_cast` sites: dangerous mismatches 96 -> 11 and `pointer_storage` 57 -> 2 (pointer globals declared over 4-byte data-unit storage: the data units take the pointer type, MWCC keeps the old storage only where it drops `aligned(N)` on a pointer object); the remaining ADX/AHX/AX/LSC/SJ/runtime definitions; 32-bit fields and globals that hold pointers become pointer-wide (the course-header curve table goes through `FZGX_MMU_ADDR`); the font colour callers pass `FontColor` by value outside MWCC (`FONT_COLOR_ARG`/`_WORD`/`_BYTES`) |
| `bc27791` | M-036, second pass: definitions that were the non-portable side take their real signature and every declaration and call follows (dangerous mismatches 321 -> 96): `GXInitLightPos`/`Dir`/`Color` (`GXLightObj *` first, colour by value), the DVD/file wrappers of `avfile.c`/`avload.c`, `render_util.c`'s colour blend by value, the font colour functions by value, archive and task-manager pointers, callbacks typed, u64 masks as one parameter, unused trailing parameters dropped and parameters retail callers pass added, identity functions return their argument; MWCC keeps the original wherever the portable spelling changes its output |
| `8b84a42` | M-036, first pass: declarations follow their definition across files (GCC LTO type merging, the port's `make abi-check`): dangerous mismatches 1,094 -> 321 (struct by value against a pointer, pointer against integer, float, argument count, unprototyped); address-only declarations in handler tables carry the definition's prototype; the definition was changed where it was the non-portable side and in the same file (color by value in `avdisp_state.c`, ADX/AHX/TRK/AX wrappers); where the correct call changes MWCC's code (struct copies, argument order, `@N` literal numbering) the original stays under `#ifdef __MWERKS__` as a marked device |
| `94a17a9` | M-033: the arena bounds stay pointers (`avsystem.c` and `game_main.c` use `dolphin/os/OSArena.h`, `fn_80070538` keeps the high bound in a `uptr`, `lbl_801A6CF8`/`lbl_801A6CFC` are `uptr`); the MSL system heap (`GCN_Mem_Alloc.c`) passes the arena to `OSInitAlloc`/`OSCreateHeap` as pointers, hands the new heap to `OSSetCurrentHeap` explicitly and returns the allocation; M-034: `game_main.c` reads the boot module's entry through `FZGX_MODULE_ENTRY`; M-035: `mpv_lib.c` copies its default configuration into `lbl_12_bss_528C` field by field outside MWCC, and the table has 25 pointer-width slots |
| `5bf1d64` | M-030: no fixed address is dereferenced outside MWCC any more, except in sources the port replaces (CARD, DVD, VI, MMU, OSLink, OSReboot, MetroTRK): `main`'s exception-vector set-up is MWCC-only, OS low memory goes through `OS_LOWMEM` (the port's `fzgx_platform_os_low_memory`), bus-clock reads through `OS_BUS_CLOCK`, a DSP register through `HW_REG_LITERAL`, GX FIFO pointers read back through `FZGX_GX_CPU_POINTER`, the DSP boot staging area is a host buffer; M-031: `memcard.c` calls `__div2i(s64, s64)`; M-032: `CARDSetAttributesAsync` (`fn_80030754`) takes its SDK prototype and the file number is an `s32` |
| `66b8951` | M-029: `CHECK_OFFSET`/`CHECK_OFFSET_FIXED` use `__builtin_offsetof` outside MWCC, so the checks are integer constant expressions for GCC and clang (a wrong offset fails, `-Werror` builds pass); the SDK, MSL and MetroTRK sources compile with the port's GCC (failures 70 -> 22: only CARD, DVD, VI and `mmu.c`, which the port replaces, and the dtk-extracted asset `lbl_80095EC0.c`): privileged asm goes through `include/platform/os_hooks.h` and `trk_hooks.h`, register blocks and low-memory OS words are linker symbols, compiler-runtime helpers and `PSMTX*` have C, callers of `__cvt_fp2unsigned` pass an `f64`, `spline.c` calls `__shl2i` with its `s64` argument outside MWCC |
| `097e542` | M-024 to M-028: primers MWCC-only, one definition per object, non-MWCC definitions for the strings and tables the pool map renames; C (`#ifndef __MWERKS__`) for the 17 asm units the game calls (THP decoder, display-list skinning, matrix upload, Sofdec YCbCr conversion, GQR save/restore, MPV init); `dolphin/arq.h`, `ar.h`, `ax.h`, `axfx.h`, `mix.h` replace local prototypes (ARQ source/destination `uptr`, callbacks typed, one `AXVPB` with the retail layout checked on every target); the GX library's host-pointer masks go through `FZGX_GX_ADDRESS`, `gxData` is sized from `GXData`, register setup is a hook; GX texture objects and display lists keep pointer types. The port's GCC compile fails on 70 sources (all SDK/MSL the port replaces), and its link analysis lists no duplicate, asm-unit, unowned-data or tooling symbol |
| `e6fcd3c` | M-022: the PAD sampling callback, its global and the SI polling handler keep function-pointer types, `fn_80013428` stores its default callback pointer-wide; `lg.c` compiles; M-023: `LC_BASE` is the port's locked-cache buffer outside MWCC, every locked-cache address in game code spells `LC_BASE`, the matrix stack pointer is `mathutil_stack_top_ptr` (pointer-wide) outside MWCC, `lbl_801A6CF0` and the block allocator are `uptr` |
| `1165c6c` | M-019 to M-021 and the port's GCC compile: 47 of the 122 sources that failed now compile with the port's flags, every game source among them (`car.c`, `game.c`, `mathutil.c`, `archive.c`, `ghost.c`, `camera.c`, `sound.c`, `_prolog_b.c`, `load.c`, `driver.c`, the customize, movie_module and axfx files...); M-019's words are classified as run-time pointer slots (`uptr`) or fixed-layout words (`FZGX_MMU_ADDR`/`FZGX_MMU_HANDLE`); M-020 uses `dolphin/hw_regs.h`; M-021: `mathutil.c` has C for every asm function and the 22 entry labels, the 46 data objects belong to TUs that now compile or get non-MWCC definitions |
| `7fe8570` | M-016 to M-018: interior references spelled for non-MWCC builds (`fzgx_interior.h`), primers and sinks MWCC-only, one definition per initialised object outside MWCC; the port's link analysis reports no interior, tooling or duplicate symbol |
| `c1b08c4` | M-014: car descriptors' word 0 is `u32` (`StcoliDesc`, `DispEntry`, `StatRecord`, layout checked on every target with `CHECK_*_FIXED`), the custom machine's name goes through `FZGX_MMU_HANDLE`; M-015; 59 `ptr_width` sites: each pointer has the width of the data it walks |
| `e0b5ac7` | M-013: `include/mmu.h` declares the VM functions once; cardata names are read through `FZGX_MMU_ADDR` (`_prolog.c`, `coli_b.c`, `sel_static_disp_c.c`) |
| `4939c80`, `eaf4716` | M-002: pure address tables pointer-width, primer-only blobs `uptr`, the three blobs code reads become structs of text bytes and pointers; the last cast sites (`archive.c`, `sel_b.c`, `heap.c`, `sfd_adxt.c`, `sfx_cnv.c`); `FZGX_MMU_ADDR` for the cardata window |
| `e9deced` | integers carried in pointer variables (car indices, a 0/1 result, an offset) round-trip through `sptr`/`uptr` |
| `f2d3b3d` | definitions take what their callers pass (`fn_1_7B084`, `fn_1_21644`, `fn_1_D66BC`, the movie module's `fn_12_*`); data units `lbl_801A66CC`, `lbl_801A6C34`, `lbl_1_bss_DAC` and header `lbl_801A6D38` are `uptr` |

Where the integer that gets cast to a pointer comes from, after these commits (`i2p_census.py`,
2,563 casts, down from 4,538 at `f7b3333`; the port's probe lists 27 LP64 sites, down from
1,417, all in `src/dol/os/OSLink.c`):

| Origin | Sites | What it needs |
|---|---|---|
| constants | 907 | R4: 188 are the locked cache (`mathutilData`) |
| `NULL`, offset checks | 1,610 | nothing, already portable |
| struct fields, hand-written | 27 | the REL file format (`OSModule.h`), read by `OSLink.c` |
| other | 19 | casts the probe does not flag |

`OSLink.c` relocates a REL image in place: the format's 32-bit offset fields become addresses in
the same fields. That cannot hold a 64-bit address, and the port replaces `OSLink`/`OSLinkFixed`
(`src/platform/os/os_module.c` in the port) and enters modules through `FZGX_MODULE_ENTRY`; its
27 sites are not decomp work.

Measured MWCC-sensitive spellings, left as they are: `(uptr *)&x.unk_0` views over a field
(`emb_memcard.c` TEXT, `toolkit_b.c`) and the car index passed as `int` instead of `void *`
through `fn_1_A3654`/`fn_1_A4268`/`fn_1_A4BC8`/`fn_1_A3D5C` both renumber registers.

`lbl_801A6410` is `__OSCurrHeap`, an `int` heap handle (`OSHeapHandle`), and `fn_1_45D0`/`fn_1_4630`/
`fn_1_46B4` take it as `int heap`. Its casts to `void *` come from local prototypes that declare
that parameter `void *`: the fix is the prototype, never widening the global to `uptr` (an 8-byte
read of a 4-byte object on LP64; tried and reverted in `4f3453d`).

Views that now read `uptr` over data still laid out for 32 bits (`u8[]` bss objects, words of
`u32` structs) remove the truncation warning but keep retail's layout: on LP64 such a view only
matches when the data unit itself holds pointers (`lbl_8_data_8224` does). Typing the rest is R2.

**Pending:**

- A pointer must have the width of the data it walks (`ptr_width`): `u32 *` over 32-bit words,
  `uptr *` only over pointer-width storage. Words that hold an address inside a 32-bit layout
  (`lsc_err.c`'s callback slot, `mpv_cdec.c`/`mpv_umc.c` plane bases, `sfd_mps.c`'s work block,
  `lbl_12_bss_7C64` viewed as `uptr[137]` instead of `SfdLibraryWork`, the heap tables of
  `driver.c` and `sel_static_disp.c`, `Obj_1_bss_6EAD0_At0`) still need typed data: R2.
- Views typed `uptr` over storage still laid out for 32 bits (bss objects sized by `symbols.txt`,
  `memset` byte counts, hard-coded strides in `ghost.c`, `screen_effect.c`, `THPDec_mcu.c`,
  `operation.c`) carry addresses at full width but keep retail's offsets: R2.
- MSL's `FILE` copies agree on `size_t buffer_length` but not yet on the other fields.
- `headers --only` writes the header even with `--dry-run`.

## Platform hooks the port implements

Outside `__MWERKS__` these are declarations only; under MWCC each macro keeps retail's code.

| Hook | Header | Replaces |
|---|---|---|
| `fzgx_platform_get_time_base()` | `ppc_ops.h` | `mftbu`/`mftb` |
| `fzgx_platform_get_gqr(n)`, `fzgx_platform_set_gqr(n, v)` | `gqr.h` | GQR special registers |
| `fzgx_platform_gx_write_u8/u16/u32/f32(v)` | `dolphin/gx_wgpipe.h` | stores to the write-gather port: `GX_WRITE_U8/U16/U32/F32/S8/S32`, `GX_WRITE_RAS_REG`, `GX_WRITE_XF_REG_HDR`, `psvec_fifo.h` when its destination is `GXWGFifo`, and the literal-address stores `GX_FIFO_LITERAL_*`, `GX_FIFO_PLAIN_*`, `GX_FIFO_PTR_*` |
| `fzgx_platform_module_entry(image, which)` | `rel_module.h` | a module's `_prolog`/`_epilog`/`_unresolved` read from its image (`FZGX_MODULE_ENTRY`) |
| `fzgx_platform_mmu_address(va)` | `mmu_addr.h` | an address in a window the game maps through the MMU (`fn_800074C4`): the cardata table at `0x23800000` that `fn_1_95C` maps, and the machine and part names stored in it (`FZGX_MMU_ADDR`); any other address comes back unchanged |
| `fzgx_platform_mmu_handle(p)` | `mmu_addr.h` | a host pointer stored in a 32-bit descriptor word that `FZGX_MMU_ADDR` reads back (`FZGX_MMU_HANDLE`, the custom machine's name) |
| `fzgx_platform_locked_cache[0x4000]` | `dolphin/hw_regs.h` | the Gekko locked cache at `0xE0000000` (`LC_BASE`): matrix A and B (`mathutil_lc.h`), the AV system state and the block allocator `fn_80070AC0` carves from it; outside MWCC the matrix stack pointer lives in `mathutil_stack_top_ptr` instead of the cache's 32-bit word at 0x94 |
| `fzgx_platform_gx_address(p)` | `dolphin/gx_platform.h` | a host pointer turned into a GX (physical) address: `FZGX_GX_ADDRESS` (retail's `(uptr)p & 0x3FFFFFFF`) in `GXSetArray`, `GXCopyDisp` (`fn_80035110`), `GXCopyTex` (`fn_8003526C`), and `FZGX_GX_POINTER` (retail's unmasked `(uptr)p`) in `GXCallDisplayList` |
| `fzgx_platform_gx_map_registers()` | `dolphin/gx_platform.h` | `GXInit`'s stores of the uncached CP/PI/PE/MEM register bases (`0xCC00xxxx`) into `__cpReg`, `__piReg`, `__peReg`, `__memReg`: the port points them at its own register storage |
| `fzgx_platform_gx_init_write_gather()` | `dolphin/gx_platform.h` | `GXInit`'s write-gather setup: WPAR set to the FIFO port and the HID2 write-gather enable bit |
| `fzgx_platform_gx_pointer(phys)` | `dolphin/gx_platform.h` | the reverse of `fzgx_platform_gx_address`: the CPU pointer of a GX address read back from the hardware (`FZGX_GX_CPU_POINTER`, `GXGetFifoPtrs`) |
| `fzgx_platform_os_low_memory[0x3100]` | `dolphin/hw_regs.h` | OS low memory 0x80000000-0x800030FF (boot information, BI2 pointer, debug and pad-spec bytes, memory sizes): `OS_LOWMEM(addr)` is the same offset into this block; the port fills it as the IPL would |
| `fzgx_platform_set_interrupts(enable)` | `platform/os_hooks.h` | MSR[EE]: `OSDisableInterrupts`, `OSEnableInterrupts`, `OSRestoreInterrupts`; returns the previous state |
| `fzgx_platform_cache_range(op, addr, n)`, `fzgx_platform_sync()` | `platform/os_hooks.h` | the dcbi/dcbf/dcbst/icbi/dcbz_l line loops (`FZGX_CACHE_*`) of `DC*Range`, `ICInvalidateRange`, the locked-cache enable/disable, `__flush_cache`, MetroTRK's `fn_8008AFF0`; sync/isync (`PPCSync`) |
| `fzgx_platform_lc_dma(lc, mem, blocks, load)` | `platform/os_hooks.h` | locked-cache DMA (`LCLoadBlocks`, `LCStoreBlocks`); HID2 reports the queue length |
| `fzgx_platform_read_spr(n)`, `fzgx_platform_write_spr(n, v)` | `platform/os_hooks.h` | special registers by number: the `PPCMf*`/`PPCMt*` family (HID0/HID2/L2CR/WPAR/MMCR/PMC), DEC, GQR, BAT, DSISR/DAR; unmodelled ones read 0 |
| `fzgx_platform_read_msr()`, `fzgx_platform_write_msr(v)` | `platform/os_hooks.h`, `platform/trk_hooks.h` | the machine state register (`PPCMfmsr`/`PPCMtmsr`, `OSSetCurrentContext`, MetroTRK) |
| `fzgx_platform_read_fpscr()`, `fzgx_platform_write_fpscr(v)` | `platform/os_hooks.h` | FPSCR (`PPCMffpscr`/`PPCMtfpscr`, `PPCSetFpNonIEEEMode`, `__OSFPRInit`) |
| `fzgx_platform_halt()` | `platform/os_hooks.h` | stop for good (`PPCHalt`, the end of `OSReset`/`OSReboot`) |
| `fzgx_platform_save_context`, `load_context`, `save_fpu_context`, `load_fpu_context`, `init_context` | `platform/os_hooks.h` | `OSSaveContext`, `OSLoadContext`, the FPU halves of `OSSwitchFPUContext`/`OSSaveFPUContext`, `OSInitContext`; the port replaces thread switching, so these are reached only if it keeps the decomp's scheduler |
| `fzgx_platform_trk_unreachable(entry)` | `platform/trk_hooks.h` | MetroTRK entry points a host never enters (context load, exception and interrupt handlers, `TRKSwapAndGo`): abort and log |

Outside MWCC the port also defines, as ordinary symbols, what MWCC reaches at fixed addresses:
the hardware register blocks (`__AIRegs`, `__DSPRegs`, `__EXIRegs`, `__MEMRegs`, `__PIRegs`,
`__SIRegs`, `__VIRegs`, `__DIRegs`), the OS low-memory words declared in `dolphin/hw_regs.h`
(`__OSBusClock`, `__OSCoreClock`, `__OSTVMode`, `__OSDeviceCode`, `__OSPadButton`,
`__EXIProbeStartTime`, `__OSWirelessPadFixMode`, `GameChoice`, `OS_REBOOT_BOOL`,
`BOOT_REGION_START`/`END`), the arena and stack bounds, and the start-up tables (`_ctors`,
`_dtors`, `_rom_copy_info`, `_bss_init_info`). Literal register reads use `HW_REG_LITERAL(T, block,
index)`: the folded address under MWCC, the block symbol elsewhere.

Code that writes the FIFO through its literal address rather than `GXWGFifo` (matched functions
whose schedule needs an anonymous address) uses `GX_FIFO_LITERAL_*` (volatile), `GX_FIFO_PLAIN_*`
(retail let MWCC reorder those stores) or, for an address kept in a variable, `GX_FIFO_PORT` and
`GX_FIFO_PTR_*`. Under MWCC each is the original store; never write `GX_FIFO_BASE` or
`0xCC008000` in `src/`.

`fn_1_12D404` (`archive.c`) takes its task table and priority as `uptr` (`fn_1_435C(uptr)`,
`fn_1_3F8C`'s `u32` priority) and hands the table to `fn_1_435C` as `(void *)`: the `void *`
prototype stays, because in the collapsed TU later callers pass pointers, and casting them
renumbers `fn_1_12DAEC`'s registers.

## Matching scaffolding and the link of other compilers

The matching build compiles per-function units and fixes them up at object level: a port links
every source with another compiler instead. Three constructs therefore need a spelling outside
MWCC (port requests M-016 to M-018):

- Interior references `OWNER__fzgx_offset_HEX`: under MWCC an `extern` that pool binding rewrites
  to `OWNER + 0xHEX`; elsewhere `FZGX_OWNER(OWNER)` and a `#define` of the address
  (`include/fzgx_interior.h`). A pool copy of a jump table becomes the C the switch already is; a
  second entry point past a prologue (`mathutil_mtxA_rotate_x/z` + 0xC) is a C function.
- Primers and their sinks (`.fzgxpool`) are compiled for MWCC only.
- An initialised object defined both in a block and in its data unit: the block's definition lays
  out the unit's section under MWCC, so it stays there; other compilers see an `extern` and the data
  unit owns the object (except `adx_bsc.c`'s ADX key table, whose typed source copy is kept and
  whose big-endian byte blob is MWCC-only).

Further rules found while making the remaining sources compile with GCC:

- An interior reference at offset 0 is an asm-label alias outside MWCC
  (`extern T OWNER__fzgx_offset_0[] __asm__("OWNER");`), so the block-scope redeclarations that
  per-function units carry stay valid; nonzero offsets use `FZGX_OWNER` and a macro, and every
  declaration of the name is wrapped.
- A block compiled without its file's prologue (`noprologue`) may redeclare a type, an object or a
  prototype differently. The prologue defines `<FILE>_C_PROLOGUE` and the block's copy sits under
  `#ifndef <FILE>_C_PROLOGUE`: MWCC compiles the block alone and sees the original text.
- A caller-side prototype that steers argument extension (`s16` vs `u32` parameters) stays under
  `#ifdef __MWERKS__` as a marked device when the definition's spelling changes MWCC's code; other
  compilers use the definition.
- CodeWarrior `asm` functions keep their asm under `#ifdef __MWERKS__` and get a C translation in
  `#else` (`mathutil.c`, `car.c`, `background_b.c`, axfx reverbs/chorus, Sofdec IDCT and motion
  compensation kernels...). The C computes the same values; paired-single rounding and fused
  multiply-adds may differ by an ulp.

Check with the port: `make link-game` (or `src/tools/compile_game.py` and `link_game.py` on a
decomp tree).

## Implicit declarations and the symbol table

Declaring a function that a block called implicitly (port request M-005) leaves `.text`, data and
the linked binaries identical, but moves the function's symbol in the object's symbol table: MWCC
creates an implicitly declared function's symbol at code generation, after every declared one,
and no placement of the declaration reproduces that. The owner accepted this difference
(2026-11-30). For such a change `mwcc_objs.py compare` lists the objects as different; check
instead that every non-symbol section is equal and that the relocations match by
(offset, type, symbol name, addend), then that both `ninja` builds end with `16 files OK`.
The M-005 commit was checked that way: 11 objects, symbol order only.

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
  such a cast. It never edits macro text or generated headers.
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
  are `asm` functions, because lint A3 hashes their reviewed signature.
- **`ptrfields.py`** retypes `u32`/`s32` struct and union fields that hold an address: the field
  is the base of an integer cast to a pointer, or a pointer is assigned to it. The field is changed
  where it is declared, in `src/` or a hand-written header. When a block repeats a struct definition
  that another block of the same file already has, the repeat gets the same edit. clang drops the
  repeat and binds every reference to the first definition, so the tool finds repeats in the file
  text. Fields in generated headers are reported and left alone. So is `OSModule.h`: its offsets
  describe the REL file format, which `OSLink` rewrites in place, and a port links statically.
  Running the tool again changes nothing.
- **Lists of declarators.** Rewriting the type token of a `u32 a, b;` list would retype every
  declarator in it. libclang ends the first declarator at `a`, so `a` looks like a declaration on
  its own, and gives the last one, `b`, no type token at all. `_clang.declares_alone` reads the
  file instead. Before this fix, 7 locals on the branch were wrongly retyped this way. The commit
  that adds `ptrbases.py` splits those lines, keeping declaration order and the same line:
  `uptr t0; u32 t3, t5;`. `ptrbases.py` now splits such a list itself when one of its locals is an
  address base, on one line and keeping the order: `u32 a; uptr b; u32 c;`. It leaves alone a list
  that spans lines, follows a qualifier or `for (`, or has an initializer with parentheses or
  brackets. `ptrcast.py` and `ptrfields.py` still leave lists alone.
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

Where the integer that gets cast to a pointer comes from, after these commits (`i2p_census.py`,
4,404 casts, down from 6,474 before `ptrbases.py` and 5,231 before `ptrfields.py`):

| Origin | Sites | What it needs |
|---|---|---|
| `NULL`, offset checks | 1,716 | nothing, already portable |
| constants | 1,678 | R4: about 400 are the GX FIFO (`0xCC010000`), 185 the locked cache (`mathutilData`) |
| memory views | 300 | `*(u32 *)(p + off)` loads a pointer from memory: data ownership (R2) |
| struct fields, generated headers | 227 | typedefs.json `"fields"`, once the headers can be regenerated (below) |
| array elements | 181 | arrays of addresses, typed with their data |
| globals | 101 | arrays, or globals declared with other spellings |
| struct fields, hand-written | 62 | 27 are the REL file format (`OSModule.h`), left on purpose |
| locals | 58 | not spelled `u32`/`s32`, or lists the splitter leaves alone |
| parameters | 51 | prototypes that spell the parameter as another integer or a float |
| calls | 30 | prototypes that disagree: `fn_1_45D0` alone has more than ten spellings (TU truth) |

**Pending:** the 15 globals declared in generated headers keep `extern u32`, and so do the 70
fields counted above. `typedefs.json` already holds the globals' types. The GFZE01 image is no
longer the obstacle: on 2026-11-29, `fzgx headers --write`, run with the image and a synced ledger,
produced headers that no longer declare symbols the code uses (`camera.h`: 123 lines against 297,
without `CameraState`). 311 units then failed to compile. The generator and the committed headers
have diverged since the data-ownership work, and reconciling them is a librarian task. Until then,
clang reports 16 redeclarations with a different type. MWCC is unaffected, because both
declarations name the same type for it.

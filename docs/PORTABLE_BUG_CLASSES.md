# Portable bug classes: what the port found, and which audit catches each

Branch `port/portable-types`. Every defect the Switch port (AArch64 LP64, little-endian, GCC) reported since the
first request, grouped by class, with the audit in `tools/portable/` that catches the class today and a real output
line. `M-xxx` are the requests of the port's `docs/DECOMP_REQUESTS.md`; the commit-by-commit history is the Status
table of `docs/PORTABLE_TYPES.md`. Classes with no audit are listed in "Gaps": read that section before
assuming that a clean audit run means a clean port.

Every audit row has a key `tool|class|file|function|message` (no line numbers); `auditall.py` compares the keys
with `state/portable/audit_baseline.json`, `portcheck.py --audits all` does the same for the files of a change.
The class in the tables below is the second field of that key.

## 1. Catalogue

Under MWCC none of these exist: the sources are retail-sized and big-endian. A fix must leave the MWCC bytes alone
(`unitcheck.py`, `gate.py`).

| # | Class | Requests | Symptom on Ryujinx / console | Audit (script: class keys) |
|---|---|---|---|---|
| 1 | Pointer kept in a 32-bit integer (field, global, parameter, return, cast) | M-001 M-002 M-009 M-012 M-019 M-022 M-025..M-028 M-033 M-034 M-035 M-057 M-078 M-094 M-096 M-099 M-100 | fault at an address like `0x009xxxxx`, loader reading a truncated buffer, order-table nodes carved from unmapped memory | `lp64_audit.py`: B:pointer, B:uptr, B-widen, P-trunc; `trunc_audit.py`: T-narrow, T-roundtrip; `handle_audit.py`: H-narrow; the codemods `ptrcast/ptrglobals/ptrbases/ptrreturns/ptrfields.py` |
| 2 | Image address (static object, function, literal) in a slot narrower than 64 bits: console only | M-116, r265 findings | works on Ryujinx (image at 0x8500000), data abort on the console (image above 4 GiB) | `imgaddr_audit.py`: I-narrow, I-roundtrip, H-loop, H-indexed, T-thread; `trunc_audit.py`; `fnptr_audit.py`: F-arg |
| 3 | 32-bit MMU handle used as a pointer, or pointer stored in a handle slot | M-013 M-014 M-061 M-104 M-107 (#3) M-108 (run 1) M-109 | NULL or garbage model/texture, `cloth.c` reads `0x009xxxxx`, two handles read as one pointer | `handle_audit.py`: H-narrow, H-widen, H-hook; `handle_viewptr.py`: H-viewptr |
| 4 | Unprototyped or wrong prototype, value used from a `void` definition | M-003 M-005..M-007 M-015 M-031 M-032 M-036 M-049 M-055 | argument or result cut or read from the wrong register class | `lp64_audit.py`: P-decl, P-trunc, P-widen, P-float, P-struct, P-count, P-ret; `protomatch_audit.py`: P-int, P-class, R-int, R-void; `gccall.sh` |
| 5 | Retail relies on a register the caller left (arguments the callee reads but nobody passes) | M-129 (stream min/read size), M-136 | `%d` prints garbage, a stream never fills | `lp64_audit.py`: P-count; `fmtargs_audit.py`: MISSING (printf family only) |
| 6 | Objects relying on link adjacency, per-function copies that are storage of their own | M-016..M-018 M-021 M-024 M-043 M-050 M-056 M-063 M-076 M-079 M-083 M-085 | a copy nobody writes stays zero (stage index 0, empty name table); a view runs into the next object | `lp64_audit.py`: X-retail, X-copy, X-def, X-lp64; `scaffold_audit.py`: X-scaffold; `linkcheck.py`: L-dup, L-size, L-undef |
| 7 | Object defined smaller than its users declare, SDK/library type placed in retail-sized storage | M-037 M-038 M-046 M-047 M-048 M-091 M-106 M-126 | writes into the neighbour (`LGFFData` 0x310 bytes past the table), call through a slot past the vtable, AXART removal on a NULL `prev` | `decl_audit.py`: D-size, D-shape; `extsize_audit.py`: E-access, E-ptr, E-widen; `hdr_audit.py`: H-small; `libembed_audit.py`: E-embed, E-slot, E-tail; `linkcheck.py`: L-size |
| 8 | Struct view or raw offset at a PowerPC offset over a record that widens | M-040 M-051 M-053 M-060 M-062 M-064 M-067 M-069 M-071 M-072 M-075 M-080 M-082 M-086 M-088 M-089 M-092 M-093 M-095 M-120 M-122 M-123 M-124 M-130 | reads a count as a pointer, `racer++` slips 0x18 per machine, callback at `0x100000000`, track not drawn | `lp64_audit.py`: A, A-view, I; `view_audit.py`: V-cast, V-param, V-hole; `padview_audit.py`: P-pad, P-stride; `padptr_audit.py`: P-unresolved; `rawoff_audit.py`: R-raw; `ctxview_audit.py`: proved / likely; `namedoff_audit.py`: classes a, b |
| 9 | Several views laid over one shared work block | M-098 M-099 M-101 | collision query faults at 0, order-table head overwritten every frame | `overlay_audit.py`: O-overlap, O-shift; `cbsize_audit.py`: S-over (r600: the block is the value a callback returns, M-101) |
| 10 | Sizes, strides and copy lengths written as the PowerPC `sizeof` | M-042 M-054 M-066 M-068 M-074 M-077 M-097 M-108 (run 2) M-110 M-127 | heap corruption, `memcpy(..., 0xE8)` cuts a pointer, next node's `next` overwritten | `stride_audit.py`: R-alloc, R-stride, R-elem, R-buffer; `lp64_audit.py`: C, C-infer, A-stride; `copy_audit.py`: C-mismatch; `rawgaps_audit.py`: G-win |
| 11 | Pointer array allocated, indexed or walked with 4 bytes per entry | M-065 M-121 M-135 | garbage DMA destination, `free` of a forged pointer leaving `Apply Emblem` | `ptralloc_audit.py`: A-ptrarray; `ptrwalk_audit.py`: A-step, A-view32, A-viewpp, B-memop |
| 12 | Big-endian disc / stream / save data read natively | M-039 M-044 M-045 M-052 M-059 M-070 M-087 M-111 M-123 (GMA centre, radius) M-132 | panics (`ctgr is wrong`), -1.0 terminator never found, bank offset `0xF0000000`, save judged corrupted | `byteorder_audit.py`: D-file, D-model; `stream_audit.py`: S-proved, S-likely; `lp64_audit.py`: D |
| 13 | Byte-initialised tables (disc order) read as words or records | M-117 M-118 M-125 M-128 M-119 | byte-swapped ids (`0xB500` for 0xB5), SELECT MODE shows only GRAND PRIX, all racers load one pilot | `blobword_audit.py`: W-cast, W-extern, W-float (r660: a `u8` table whose groups decode as big-endian floats, whatever the reader: enemy_ctrl.c `lbl_1_rodata_579C` would have been caught as a byte table); `blobstruct_audit.py`: S-cast, S-copy, S-extern; `localinit_audit.py`: L-init; `initview_audit.py`: L-flow; `wordrec_audit.py`: R-cast, R-assign, R-call, R-store |
| 14 | Numbers that stand for bytes (colours, packed halves, doubles) read through another width | M-081 M-084 M-090 | red fade (`0x000000FF` read as RGBA bytes), strings read as `s%s%lpt..zl.` | `pool_order_audit.py`; `byteorder_audit.py`: B-bytes, B-word, B-int-view, B-f64split |
| 15 | Text kept as 32-bit words or read through a `u32` view | M-133 | CUSTOMIZE text reversed in groups of 4 | `textword_audit.py`: W, A, O (objects against the MWCC baseline); `byteorder_audit.py`: B-text-def |
| 16 | printf-family call whose arguments do not match the format; destination = source | M-136 | `darks_cv1918985263.tpl` not found, null model, crash at the race start | `fmtargs_audit.py`: MISSING, TYPE, DST=SRC, EXCESS; `gccsweep.py` (`-Wformat`, `-Wrestrict`) |
| 17 | Unspecified evaluation order (MWCC and GCC pick different ones) | M-102 and a1646b47 | wrong camera, two draws of one generator swapped | `evalorder_audit.py`: E-arg-assign, E-arg-calls, E-unseq |
| 18 | Callee writes past a small stack local | M-103 | stack overwritten by a 3-angle result in an `s16` | `stack_audit.py`: S-write, S-read, S-cast, S-proto |
| 19 | State shared between the audio callback thread and the game thread, unlocked | M-112 M-113 M-114 | NULL `obj` / `hdr` / voice dereferenced on the audio thread | `race_audit.py`: R-unlocked, R-order |
| 20 | Write into a string literal or `const` object | M-115 | permission fault 0.9 s after `main` on the console | `rodata_audit.py`: R-literal, R-const, R-castconst |
| 21 | Address of a local returned or kept | M-041 | the LZSS size read after return | `gccsweep.py`: return-local-addr, `gccall.sh` |
| 22 | Numeric semantics that differ (float to int of NaN, shift count >= 32, division by 0, unsigned conversion) | no M number (0 km/h report) | speed readout stays 0 | `numconv_audit.py`: N-f2i, N-shift, N-div |
| 23 | Does not compile, or compiles with another meaning on GCC (varargs, `offsetof`, macros taking member names, fixed hardware / low-memory addresses, FIFO writes) | M-004 M-008 M-010 M-011 M-020 M-023 M-029 M-030 M-073 | compile errors, immediate fault at a literal address | `gccall.sh` (G-gcc), `linkcheck.py`: L-compile; `uv run tools/fzgx.py lint` (hardcoded addresses); the PowerPC clang probe of `portcheck.py` (ppc step) |
| 24 | PAL / JP copy without the adaptation its USA twin received | r185 and later (no request) | regional build crashes where USA does not | `twin_audit.py`: T-marker-missing, T-type-differs, T-proto-differs, T-alias-missing, T-host-conditional; `regcheck.py` (MWCC bytes of fragments) |
| 25 | A committed file references a symbol no committed file defines | r270 (`fzgx_skl_block_size`) | `ld: undefined reference` at the port's link | `linkcheck.py --staged`: L-staged, L-undef |
| 26 | Layout-dependent pad inside a record that moves later members off their retail offset | M-135 (`FD844_Slot`: `pad_F0[FD844_SLOT_FIELDS - 0xF0]`) | emblem invisible | `namedoff_audit.py`: class a (the name says `unk_4104`, the host offset is 0x4100) |

| 27 | Value-dependent index arithmetic: an unsigned 32-bit `E - K` reaches an index (E < K wraps to about 2^32: the 32-bit PowerPC address wraps back to the bytes just before the table, valid retail data, AArch64 reads 16 GiB away); a signed one reads the object linked before the table, which the port links alone | M-058 (`(a - 1) * 6 + b`, `a == 0`) | fault or garbage on a value the retail data never had to avoid | `idxunder_audit.py`: I-wrap, I-neg (`--rev 99fdaaf~1` reports `fn_1_F2740` proved) |
| 28 | Thread life cycle: a creator that runs at an unbounded rate (an ARQ, DVD, AI, VI, SI, alarm callback) with nothing limiting the live threads, one host thread per `OSCreateThread` | `fn_1_106D30` (ARQ callback of the starting gantry, ENOMEM after about 60 threads) | freeze of the countdown digits, `pthread_create` fails | `threadsites_audit.py`: T-create (proved/likely), T-resume/cancel/join/exit/suspend (table) |
| 29 | A view with retail offsets (literal `u8 pad[K]`, members at 0xC, 0x20...) laid over a record whose members the host pointers moved | M-138 (`RankingModel`, `DispObject`, `Display151054`, `DrawRecord`), M-135 (`FD844_Slot`) | a float written over the high word of a pointer, garbage pointer one pass later, crash 170 s into a race | `viewshift_audit.py` (R-shift, R-pad, R-raw), `namedoff_audit.py` |
| 30 | A big-endian image converted only in part: the swap covers a range the retail reads, but not all of it | M-139 (`FZGX_FMI_SWAP` covered the 14 joints, not the flame descriptors) | engine flames culled or drawn with a null size and colour | `swapcover_audit.py` (r370, when wired), `byteorder_audit.py`, `blobstruct_audit.py` |
| 31 | A register the retail callee reads without the C declaring it | M-136, `archive.c` `fn_1_12A350` | the host reads an indeterminate value where the console reads a leftover | `regread_audit.py` |
| 32 | Bitfield order: MWCC allocates from the MSB, GCC little-endian from the LSB, over storage that is shared | M-141 (`ABACByteFlags`: Y/X changed the view), M-143 (replay flags, input bit views) | the wrong button, a wrong replay state, a wrong air-brake sound | `bitfield_audit.py` |
| 33 | Array member of a too small dimension, not last, indexed past it: GCC cuts the loop (`-faggressive-loop-optimizations`) | M-140 (`Manager.part[1]`: only the first emblem slice drawn) | a loop runs once; no warning | `shortarr_audit.py --asm`, the port builds with `-fno-aggressive-loop-optimizations` |
| 34 | Floating-point fusion: MWCC fuses `a*b + c` into fmadds/fnmsubs for its own set of expressions (2268 operations in the matched C of retail), GCC for another (4558 under `-ffp-contract=fast`, 0 under `off`); also `x / 2.0` against `x * 0.5`, `x *= c` against `x = x * c` (swapped `fmuls` operands under MWCC) and the estimate of `frsqrte` | owner decision 2026-12-05 (exact port); files converted with `include/fzgx_ppcfp*.h` | a one-ulp difference grows in the physics and the collision code until a replay of a console run diverges; no warning | `fpfuse_audit.py` (r520, r540) |
| 35 | A tool that compiles with its own list of flags and so does not see what the port does (`-fno-aggressive-loop-optimizations` missing from `gccone.sh` and `linkcheck.py`, `-fno-strict-aliasing` from `gccone.sh`) | r450 (flags analysis) | a verdict of a tool that is not the port's | `portflags.py --check` (r500); every flag list of a tool comes from `portflags.py` |
| 36 | A record that holds pointers, passed to a callback that names its fields by raw PowerPC offset (the material hook record: `state` at 0xC, 0x18 on the host) | r550 (found while checking the 438 stage keys) | the hook reads and writes the halves of the `material` and `args` pointers instead of the stage counts | `cbview_audit.py` (r600): K-shift, K-pad, K-raw (links resolved / reg / orphan); `AV_HOOK_STATE_OFS` with an `offsetof` check; the views audits (`view`, `viewshift`) when the record is a struct |
| 37 | A `u32 y = a - 1` or `n--` index whose subtrahend is a variable and whose sign test is on the wrong width | r490 (`ghost.c` `fn_1_EB8F4`, M-058 shape) | an index near 2^32 on AArch64, retail reads the last words of the table | `idxunder_audit.py` (r340, r490) |
| 38 | A module global that retail gets fresh at every entry (the REL is read and linked again: bss zero, data pristine) and the port keeps from the previous entry (`OSLink` clears the bss buffer only); a "current/last" object set only in a loop | r560 (`pilotpoint` `pp_fade`/`pp_reward`/`pp_closed`; M-134 `lbl_1_data_3EFA8`) | a second entry into a mode starts mid-animation, skips a once-only step, or uses the last entry's pointer | `staleobj_audit.py` S-first / S-cur; the fix is one platform step (snapshot the module's `.data`/`.bss` at registration, restore at `OSLink`) or a reset in `_prolog` |
| 39 | A frame pool or heap whose capacity is a literal in retail bytes (`_prolog` gives `fn_1_54868` 0x18000 bytes) while its callers allocate nodes whose `sizeof` is larger on the host (ObjPutNode 0x78 -> 0xA0, OrdTblCtxNode 12 -> 24): the pool holds half the nodes and every caller that tests for NULL drops the draw silently | r610 (`ord_tbl.c`, suspect for the scrambled story-mode road; not proven) | pieces of the scene missing or flickering with no message; none of `stride_audit` (the element size handed to the allocator) and `heapbudget_audit` (constant allocations of one function against the host heap) compares a capacity written in another translation unit with the host `sizeof` of its callers | `poolcap_audit.py` (r620): P-cap (the capacity literal of a bump pool against the host `sizeof` of its callers' records: scale = host capacity / retail capacity, ratio = host bytes / retail bytes, a row when a ratio exceeds the scale), P-silent (the callers that skip the work on NULL with no report); `ord_tbl.c` now sizes the host pool at 0x30000 and reports the first refusal and one in 1024 |
| 40 | A native (little-endian) store into memory that the GX decoder reads big-endian: a texture image or TLUT written by the CPU, the vertex data of a GCMF model (`out[i].v = pos`, a helper that writes a Vec through its destination), a display list. The FIFO itself is safe (`GX_WRITE_*`); a buffer the GPU reads later is not | r120 (a1646b47, 7e955c43: 36 `fn_8006E250`/`lbl_8006E1B0` calls and 10 struct copies into model vertices in `accessory.c`, `cloth.c`, `bg_san.c`, `bg_cas_d.c`, found by hand), r620 (`sel_b.c` `fn_10_12E34`: the IA8 noise texture of the selection screen) | the frame is drawn garbled with no fault (vertices at 0x4... floats, swapped intensity and alpha); the port decodes lists, arrays and textures big-endian as on the console | `gxstore_audit.py` (r620): G-store, G-rmw, G-copy, G-call; the fix is `FZGX_BE16_STORE`/`FZGX_BE32_STORE`/`FZGX_BE_F32_STORE`/`FZGX_BE_VEC3_STORE`/`FZGX_BE_WORD3_*` (MWCC: the plain store, unitcheck-identical). byteorder's D-model is the one-function view of the same thing on models; swapcover/byteorder D-file are the READ side |
| 41 | A triage entry that matches no row any more (a typo in a regex alternative: `fn_1_A7(77DC|...)` for `fn_1_A7(7DC|...)`; a function that a TU recut moved to another file): the row it was written for stays untriaged, silently, because the other alternatives or the baseline key keep the run quiet | r650 (`twin_triage.json`, found by reading the untriaged list), r660 (8 stale entries in 5 other files) | no runtime symptom: a real row looks cleared, or a cleared one is reported again after the next recut | `triagecheck.py` (static, every `*_triage.json`: DEAD file/function/alternative, WARN broad/duplicate), `twin_audit.py --check-triage` (against the rows of the run, per alternative); `auditall.py --list-untriaged` / `--triage-untriaged` for the baseline side, `tumatch.py --check-triage` / `triagecheck.py` (r720: an entry of a TU that left the census, 37 in `tumatch_triage.json`, silent for `tumatch` itself), `auditall.py --wiring` (an audit script nobody starts, a triage file missing from an audit's cache fingerprint; r730: it also follows the code of each audit (`_reads.py`: a file read by an imported module or a launched script), `tumatch.py` reports `LEFT-CENSUS`) |
| 42 | A host-branch object that owns a retail symbol under another C name: `T obj __asm__("lbl_x") = ...` (load.c's `load_run`..`load_arena_end`, `lbl_3_bss_241E0_storage`, sel_static_disp.c's format string, `screen_effect_slots`) or `extern T alias __asm__("lbl_x"); T alias = {..}` (camera_b.c `fn_1_90E0__lbl_1_data_36EC_entries`, interview.c `lbl_17_data_63190` / `lbl_17_data_64150`): 14 definitions by a text count, the label is inherited by the later definition. Every audit that joins definitions and declarations by C name sees a definition nobody declares and a declaration nobody defines | r650 (`lp64_audit.py` X-retail false positives), r660 (`decl_audit.py` / `hdr_audit.py` / `extsize_audit.py` never judged those objects: with the label, `hdr` reports interview.h `lbl_17_data_63190` declared `u8[0xA40]` against 5248 host bytes read with host-sized strides, and `lbl_3_bss_241E0` as an `H-shape`/`E-widen` info; `scaffold_audit.py` took `fn__lbl_x __asm__("lbl_x")` for a per-function copy) | no symptom by itself: the size and shape checks of those objects were not run; a header that under-declares the host object is indexed past its declared extent | `decl_audit.def_name(c)` (the label of a definition) in decl/hdr/extsize, `lp64_audit.py` `asm_label`, `scaffold_audit.py`; `linkcheck.py` reads `nm` and is not concerned. Not checked: overlay, view, copy and the other audits that read `c.spelling` (the raw outputs of the tree name none of the 14 objects, which proves nothing for a defect they would have missed) |
| 43 | A callback writes a pointer into a `u32 *`/`int *` (or `*(u32 *)slot`) while the caller reads the same slot as `uptr`/`void *`; the slot travels as an integer argument through a dispatcher (`callbacks[cmd](self, slot, ...)`) | M-131 (`fn_12_2B25C` / `fn_12_2F210`, open: not proved) | upper half of the slot left at zero, NULL frame, black screen | `cbslot_audit.py`: S-direct, S-indirect, S-wide, W-narrow; not seen: an address in a `u32` word, a slot held in a record member, a table read as data |
| 44 | Two sibling views of one object, disjoint at retail offsets, that overlap on the host because pointer slots of one view are 8 bytes: `hit_vel` (a `Vec` at +0x170 of the physics element, written by `fn_1_DFBBC` when `flags & 0x200`) landed on `unk_168`/`unk_16C`, the pointer slots `fn_1_E2DCC` fills for type-2 objects. No cast and no name relates the two views (the object travels as `void *` from `fn_1_E54A8`) | M-144 (r700) | a float read as a pointer (`0x7_44226994`, the low half overwritten by 649.6), data abort after a collision | `sibview_audit.py` (r700; in `auditall` since r710): S-clobber, ranks proved/likely/weak/triaged; the fix keeps the retail offset under MWCC and moves the member on the host (`PHYS_HIT_VEL_OFS`, `PHYS_SLOT_CHECK`) |
| 45 | A struct whose terminator or last member is a 32-bit field followed by LP64 padding, read as a null-terminated table of 8-byte pointers: `LoadArgs {sptr a; uptr b; uptr c; u32 d;}` walked by `fn_1_1384C`; `= {0, 0, 0, 0}` leaves the 4 padding bytes as stack garbage (a struct copy from a zero image did not) | M-147 (r700, a regression of r690's `LoadArgs args = {0,0,0,0}`) | far `0x200000000` / `0x400000000` in `fn_1_1384C`, only when the stack slot is not zero | `slotwalk_audit.py` (r740; in `auditall`): S-slot (proved/likely), a record variable handed to a function that walks its parameter as an array of pointer-wide slots, whose host layout is cut in 8-byte slots (a 4-byte member, a float pair, padding); a `typedef char T_has_no_padding[(sizeof(T) == N * sizeof(uptr)) ? 1 : -1]` next to the record (MWCC and host) closes one record |
| 46 | A GameCube address built by a constant expression (`(u32)0x8070 << 16`, `0x80000000 | n`) and used as a pointer outside `FZGX_MMU_ADDR` and the hardware blocks: `RESET_AREA` of `reset.c` (`fn_1_D3214`, `fn_1_D3474`: `OSSetSaveRegion`, `memset`, `memcpy` of 32 bytes at 0x80700000, which is unmapped on the host, or, through `FZGX_MMU_ADDR`, 7 MiB into the game's heaps) | M-146 (r700) | data abort on the first write of the soft-reset path | `rawaddr_audit.py` (r700, libclang folds the constant expression): P-cast/P-arg/P-init/P-ret (HIGH), I-store/I-arg/I-ret (MED/INFO); lint A1/A2 only see 8-digit literals and `(T *)0x...`; in `auditall` since r710 (11 HIGH, all in `src/dol` objects the port drops: seeded `harmless`/`known` with the clashing symbols) and `fzgx lint` A5 (a pointer cast of a constant expression that folds into the A1 ranges) |
| 47 | A raw `*(T *)(base + 0xNN)` read over a struct that holds pointers, where the base type is lost through `void *` hops (`ActionCar.field49c` -> `void *lbl_1_bss_84[6]` -> a `u8 *` member of `HudSource`): `fn_1_CDC8C` read `CarProgress` at +0xF8/+0xFC, which are +0x100/+0x104 on LP64 (two pointers `unk_90`/`unk_94` come before), so it read `unk_E8[2]`/`[3]` and the story distance counter stayed 0 | M-148 (r710) | a counter or value stuck at 0 or garbage, no fault | `rawbase_audit.py` (r710; in `auditall` since r720: `R-base` med / `R-base-closed` info): raw reads at offset >= 0x20 over member or expression bases; the fix types the members (`CarProgress *`, `Obj3C30 *`) and pins them with `CHECK_OFFSET`; not seen by `rawoff` (identifier chains only), `rawgaps`/`lp64_audit` (need a typed base), `viewshift`/`sibview`/`namedoff`/`stride` (declared views and names; an offset+width fingerprint fits 63 widening records) |
| 48 | A private shadow struct that fixes a member at its retail offset with a byte prefix (`typedef struct { u8 unk_0[0x3A0]; void *unk_3A0; } SoundObject;`) and is used as the return type of a function whose real definition returns the full host struct (`Car *fn_1_86854`): on the host the pointer sits at 0x410, so the view reads 0x3A0 (another member, 0 for a custom machine) and the code dereferences it | M-150 (r740, `fn_1_A2E5C`: `data = ...->unk_3A0` was NULL, `data->unk_6C0` faulted at far 0x6c0; confirmed fixed on the console, port aa99710, 2 races) | data abort at a small offset from a null base, only on the path that reaches the shadow view | `shadowpad_audit.py` (r740), key `P-shadow|file|View.member`. It finds the views by text (a struct of `src/` or of a hand-owned header of `include/` whose `u8 x[N >= 0x20]` is followed by a pointer / `uptr` member or a scalar) and their objects through sibview's interface links (casts between records, parameters and results of every declaration of a function in the tree), without the `--fan` cut on the first hop (`@fn_1_86854:ret` joins one record). Ranks: `proved` (high: a joined record has a member of the same kind and size at the view's retail offset and another host offset), `likely` / `name` / `shift` (med), `generic` / `sameview` / `open` (low, read them); info: `same` (a record with a layout of its own agrees), `nowiden`, `unread`, `unused`, `selected`, `retailonly`, `aliased` (the host arm names the real type again: the M-150 fix), `triaged` (`shadowpad_triage.json`, `why` mandatory). Validated on `git show 3dd44ca4^:src/rel/main_rel/sound.c` (`HIGH proved SoundObject.unk_3A0 [retail 0x3A0 host 0x3A0] | Car.unk_3A0 retail 0x3A0 host 0x410`, regional copy included) and on HEAD (`aliased`). A prefix view followed by a scalar is a row only with a link: `SoundData { u8 unk_0[0x6C0]; s16 unk_6C0; }`, the second view of `fn_1_A2E5C` (`likely`, `StaticDispSet.records[2].index` at host 0x700). Not seen: an object that only reaches the view through a `void *` variable or a table of bare pointers (the `name` / `open` ranks are the hint), a view nested at a non-zero offset, a member that does not directly follow the prefix. The M-150 fix was first partial (the first view only): the second view `SoundData { u8 unk_0[0x6C0]; s16 unk_6C0; }` read a pointer half on the host (`records[2].index` is at 0x700); both views now spell `CarPart unk_0[2]` / `typedef Car SoundObject`, MWCC unchanged |
| 49 | A small integer constant that reaches the index of a table with fewer entries, through assignments, a global array element and a call argument, behind a cast that erases the extent: `fn_1_34E08` sets `count = 50` for a custom machine, stores it in `lbl_1_bss_26B5C[0]`, `fn_1_7F518(s16 car_type, ...)` reads `((uptr *)lbl_1_data_1F4FC)[car_type]` (41 entries); retail reads the next object's word (a code address, a garbage name nobody finds), the port reads the next object in memory (`"fats"`) and `strcpy` reads it as a pointer | M-149 (r740) | data abort in `strcpy` at `far 0x73746160` after the stage select, only for a custom machine | `idxext_audit.py` (r740; in `auditall`): I-ext (proved/likely/guarded), a flow-insensitive value set of small literals over variables, array elements, members, arguments and returns, against the extent of the array object at each `T[e]`; `--rev 08f38303` reports `fn_1_7F518`, HEAD's `fzgx_car_name` guard makes the row `guarded`; the fix is a host guard (`fzgx_car_name`), MWCC unchanged |
| 50 | A host pointer stored into a retail slot that is 4 bytes wide, with narrower members behind it in the same object: `lbl_1_bss_8FD60` is `u32[2]` on retail (a pointer, then a u16 at +4 and a u16 at +6); the host arm of bg_win.c stored the 8-byte pointer at +0 and the two u16 at +4/+6 through `FZGX_OWNER` macros, so the u16 stores overwrote the pointer's upper half | M-152 (r740, `fn_1_15BB34` / `fn_1_15BBC4`, console crash in the garage shop view at far 0x0000fffff93bcf70 in `fn_1_15BE38`) | data abort on the first dereference of the stored pointer, which reads back as `0x0000ffff_<low half>` | `ownerwide_audit.py` (r740, in `auditall`, key `O-wide|file|owner|...`, `ownerwide_triage.json`): a wide slot of an `FZGX_OWNER` macro whose 8 bytes hold the start of another member of the same owner; 2 rows on the pre-fix bg_win.c, 0 on HEAD, no other object with this shape in macro form; the fix keeps the pointer in the 8 bytes and gives the narrow members objects of their own (`bg_win_cursor_pos`, `bg_win_cursor_hold`), MWCC branch unchanged; not run on the console |

M-137 is not a defect (retail strings, a disc without the file). M-129..M-131 (story movie) mixed classes 5, 8
and the port's own Sofdec code; M-134 is class 8 plus the gap "stale object" below.

### Example rows

Real rows of `state/portable/audit_baseline.json` (the triaged leftovers; the key is `tool|class|file|function|message`),
truncated, with the class number of the table above. A class with no row left today says so.

```
1  lp64|B:pointer|src/dol/adx/adx_dcd5.c|fn_8004F26C|implicit conversion loses integer precision: 'sptr' to 'int': cast from pointer `short *`
1  trunc|T-roundtrip|src/dol/adx/mfci.c|fn_8005A060|heap u32 <- v0 mfci_alloc via R:fn_80054870 > M:ADXStream.request_sectors > ... integer conv
2  imgaddr|I-narrow|src/dol/adx/lsc.c|fn_800567AC|table lbl_80092188
2  imgaddr|T-thread|src/dol/adx/adx_mgc.c|fn_8004E59C|OSCreateThread entry function:fn_8004E7D4 arg ptr: stack image:lbl_8017E984__fzgx_offset_CAC size ?
3  handle|H-viewptr|src/dol/mix/mix.c||view MIXChannel declares pointer `voice` at retail +0x0; the record holds a 32-bit handle there
4  lp64|P-*, protomatch|*   no row in the baseline (all fixed or proved harmless)
5  fmtargs|MISSING        no row in the baseline (M-136 fixed); fmtargs|TYPE|src/dol/OS.c|OSInit|Arena : 0x%x - 0x%x\n arg1 is the nearest
6  lp64|X-*, scaffold|*   no row in the baseline (X findings 233 -> 0 at fca87d1); linkcheck|L-size|src/dol/adx/adx_bsc.c|lbl_8017A288|commons of 4/20 bytes
7  decl|D-size|src/dol/ai/ai.c|lbl_801A69AC|declared u8 * (8) defined u8[4] (4) declared, never used in the TU
7  hdr|H-small|include/rel/customize/toolkit.h|lbl_3_bss_18|declared s16 (2) defined u8[8] (8) declared 2 bytes on LP64, defined 8
7  libembed|E-embed|include/rel/main_rel/bg_common.h||Obj_1_bss_854B8.unk_35C ARQRequest
8  lp64|A|src/dol/ahx/ahx_decode.c|fn_800510D8|base `AhxDecoder *`: 0xab8 bytes PowerPC, 0xac8 LP64; 0x4 is `pad_4[0]` on PowerPC, at 0x8 on LP64
8  view|V-param|src/rel/main_rel/burner.c|fn_1_983CC|argument 0 of `fn_1_983CC` is `GObj` (0x620/0x620) viewed as `CarBody` (0x620/0x640)
8  padview|P-stride|src/rel/main_rel/bg_cas_d.c|fn_1_10161C|fn_1_10161C_Obj_1_bss_85250 over Obj_1_bss_85250 field unk_10 pointee ... vs Obj_1_bss_85250_At10
8  rawoff|R-raw|src/rel/movie_module/sfd_ply.c|fn_12_2B6B0|v5 +0x1AB4 -> struct Sig_fn_12_2F210_fn_12_2F210_Arg0.unk_1A90[0].pad_20[4]
9  overlay|O-overlap|src/dol/fn_80070AC0.c|lbl_801A6D00|fn_80070AC0_State@0x0 vs src/rel/main_rel/sprite.c SpriteAvState@0x0, 1 member pair(s) overlap on LP64 only
10 stride|R-elem|src/rel/main_rel/alloc.c|fn_1_56B8|direct 508 step GameCameraEntry (host 0x1fc) stepped by element, retail 0x1fc like Actor (host 0x208)
10 copy|C-mismatch|src/rel/replay/replay_mode.c|menu_panel|fn_1_4F734 N=104 struct PanelTemplate -> struct FontDrawPacket pointer-like leaves differ at relative +0x48, +0x50, +0x60
11 ptrwalk|A-step|src/rel/option/name_entry.c|fn_4_B528|&lbl_801A63D0|ptr|v += 4
11 ptralloc|A-ptrarray|src/rel/main_rel/background.c|fn_1_9AABC|fn_1_45D0 -> fzgx_pool_init_fzgx_burner_state.v.buffer -> buffer literal
12 byteorder|D-file|src/dol/CARDCheck.c|__CARDCheckSum|2-byte u16 read through untyped byte pointer parameter of __CARDCheckSum ... without FZGX_BE*/swap
12 stream|S-likely|src/dol/av/mathutil.c|lbl_8006D7DC|4-byte const f32 read through a buffer from fn_1_F1A24_read src/rel/main_rel/ghost.c ...
13 blobword|W-cast|src/dol/ahx/ahx_synthobj.c|fn_80053BFC|lbl_8012B938 cast f32
13 blobstruct|S-cast|src/dol/adx/sj_mem.c|fn_80057B9C|lbl_800922E0 view SJMemoryUuid
13 localinit|L-init|src/dol/sasnd/sasnd_voice.c|fn_8005C7C0|lbl_800929D8 view unsigned char
14 byteorder|B-bytes|src/rel/customize/_prolog.c|data|initialised 1-byte data read through unsigned char -> short (load)
15 textword|W|src/dol/dvd/dvd.c|lbl_80124058_tbl|DVDChangeDiskAsync(): Yo
16 fmtargs|EXCESS|src/dol/OSError.c|__OSUnhandledException|\nProgram exception : Possible illegal instruction/operation at or around 0x%x (read from SRR0)\n
17 evalorder|E-arg-calls|src/rel/main_rel/sel_static_disp.c|fn_1_133E04|callee writes G:c:@lbl_801A6DE0 also used by the other operand
18 stack|S-write|src/dol/fn_80087E80.c|fn_80087E80|__ieee754_rem_pio2 arg1 local parts avail 16 ext 24 __kernel_rem_pio2
19 race|R-unlocked|src/dol/__ieee754_log.c||lbl_801A6DE0
20 rodata|*               no row in the baseline (M-115 fixed)
21 gccsweep|return-local-addr   no row in the baseline (M-041 fixed)
22 numconv|N-f2i|src/dol/lg/lg.c|fn_8006B99C|unsigned u8 from an opaque float (var:v1): a negative value wraps on PPC, gives 0 on AArch64
23 gccall|G-gcc|src/dol/av/mmu.c||error: expected '(' before '{' token
23 linkcheck|L-compile|src/dol/av/mmu.c||gcc_fail src/dol/av/mmu.c: error: expected '(' before '{' token
24 twin|T-marker-missing|src/rel/main_rel/bg_cas_c_regional.c|fn_1_FD324|Car
25 linkcheck|L-staged, L-undef   no row in the baseline (a property of the commit under test)
26 namedoff|*             no row in the baseline (FD844_Slot fixed in r315); extsize|E-ptr|include/rel/interview/interview.h|lbl_17_data_6437C|declared u8[220] ... a pointer to +328 of 220 declared bytes is formed
```

`stream_audit.py` and `ctxview_audit.py` have their own triage files (`stream_triage.json`, `ctxview_triage.json`);
`imgaddr`, `fmtargs`, `ptrwalk`, `rawgaps`, `initview`, `namedoff`, `twin` and `gccsweep` likewise (`tools/portable/<tool>_triage.json`). A `proved` row not in the triage fails
`portcheck.py --audits all`; a `likely` row not in `tools/portable/portcheck_known.json` is listed.

## 2. Gaps: bugs no audit catches

Found by running the port, by reading retail assembly, or by luck. Do not rely on a clean audit for these.

- **Port-side GX emulation.** Emblem invisible at `Apply Emblem` after the M-135 fix: the 128x128 texture is a Z8
  depth copy (a shadow map of the machine from the projector) compared with a 16x16 I8 ramp in TEV stage 1 (alpha op
  `A8_GT`), then multiplied by the emblem alpha and an 8x4 mask. No decomp defect is provable (every view checked
  with `offsetof`); suspects are the Z8 copy read back as I8, the ramp decode, z-equal on a coplanar redraw and the
  texgen matrices. Same family: TEV/XF shader keys, texture decoders, `__dcbz` alignment on host frame buffers.
- **Threads and timing.** `threadsites_audit.py` (r340, class 28) lists every `OSCreateThread`/`Resume`/`Cancel`/`Join`/`Exit`
  site, tells whether its creator is reachable from a callback registration (direct calls only, no tables or function pointers)
  and whether a tested-and-written variable or a thread-state test bounds the live threads. What stays open: how the port maps
  `OSThread` objects to host threads (it must reuse or join them: the audit cannot see the port), priorities and the timing of
  the real scheduler (a thread that relied on strict priority order), and creators reached only through tables.
- **Memory budget.** Heaps keep retail sizes while the host records are bigger or the port adds host copies (M-105
  race heap, M-124 face heap full, M-127 task free list empty after several races). `stride_audit.py` R-alloc sees the
  literal sizes, not the sum over a whole course or a whole session. r350: `heapbudget_audit.py` sums the constant
  allocations of a function and its callees against the host heap (M-105, M-066); runtime counts and the growth of
  per-menu leaks (task pools of the `_prolog` files never freed by their `_epilog`: 0x2968 bytes on the host against
  0x173C) need a port-side log of the free bytes of heap 1.
  r500: `leakpair_audit.py` lists by module the blocks `_prolog` takes and `_epilog` does not give back, with the retail and host sizes: the task pools of nine
  modules (0x173C retail, 0x2968 host for 0x80 nodes) leak on retail as well until the heap 1 is recreated (`fn_1_451C`), so they are a budget, not a defect;
  only the port's `mem:` log (free bytes of heap 1 per entry) can confirm it. Open: init/exit pairs registered in tables, the `main_rel` modes, the heap
  actually aimed at, loop counts, sizes decided at run time.
- **Stale or uninitialised objects.** M-134: retail reused the texture object of the part drawn last (a stale pointer when none was drawn); the
  host had another object. r560: `staleobj_audit.py` follows a global's life: `S-cur` (an address set only in a loop or a branch, read through
  elsewhere with no test), `S-uaf` (a read after the release, in the function or in a callee called after it; a free with no reset that another
  function tests; a module allocation kept in a main_rel/DOL global), `S-first` (module state that retail gets fresh from the REL relink at each
  entry and the host keeps: `OSLink` of the port clears the bss buffer only, "the module's own variables are already in the executable").
  Witness: M-134 pre-fix text, `S-cur|...|fn_1_FD3A8|lbl_1_data_3EFA8` HIGH. Not covered: a function reached through a table or a function
  pointer (only the functions a module's dispatch tables list are taken as callbacks of its init closure, without telling the init half from the
  update half), a test through a companion flag, an allocation stored through a temporary, a pointer reset through a local, members reached
  through a pointer (`p->field`), the heap reset of `fn_1_451C` as an implicit free-all, the byte-offset and the member spelling of one object
  as two locations, the initial value of a REL `.data` object, and any restore the port may do by other means than `OSLink`. The order
  constraints of an SDK `Init` (`OSInitFont`, `PADSetSpec`, `AXRNA_Init`) are triaged by hand: the audit cannot see the order.
- **Records and storage that cross a callback.** The view audits (`view`, `viewshift`, `ctxview`, `rawoff`, `overlay`, `libembed`,
  `extsize`) start from a cast, a name, a shared table or a typed parameter; a record handed over as `void *` to a function that is
  installed as an integer (`slot = (uptr)F;`, 456 sites) reaches the callee's own view with no link. r550: the material hook record
  (`state` at 0xC retail, 0x18 host) and three hooks (`CasState`, `BgTexObj`, `PhysObj`), found by hand. r600: `cbview_audit.py`
  (class 36) pairs the receivers' views with the records the callers hand over: an indirect call that `fnptr_audit.py`'s value flow
  resolves (`resolved`), a registration `G(.., F, &r, ..)` (`reg`), or, with no link, a function whose address is stored and that
  nothing calls (`orphan`: the members of its parameter's view all sit on leaves of one record that an indirect call passes as
  `void *`, on the retail layout). Validated on `03518620~1` with the seven files of the hooks (the three hooks and a fourth,
  `mdlload.c` `D523C_State`, orphan, HIGH; `orphan` and the resolver are tree-wide only on HEAD, where they found the same fourth
  hook and `replay_mode.c` `ReplayCallbacks`, both still wrong: `fix_hook_views.diff`, `GameTaskHooks`). On HEAD: 1,125 resolved,
  82 reg and 4 orphan links, 13 rows, 2 defects, 3 triaged false positives (a typed placeholder, an opaque handle). `K-raw` has
  no witness and no row. `cbsize_audit.py` (M-101) follows a global object that a getter callback returns, or that is an argument of
  a resolved call or of a registration, to the record its consumers take: a 100-byte buffer sized for the 0x5C-byte retail
  `LoadFile` that is 0x80 bytes on the host (`--rev 6f79bd09~1` with the five files of the loader: `fn_1_565E8`); no row on HEAD
  (the recall on M-101 and nothing more). Not covered: the orphan link needs all the typed members to fit one record (a view with
  one member, or a record of the library directories, is not guessed), a callee the resolver cannot place (a table read from disc,
  a pointer copied by `memcpy`, a slot shared by unrelated registrations: `resolved` then over-approximates), objects reached through
  a pointer variable or a member, sizes decided at run time, a record passed by value.
- **Value-dependent index arithmetic.** `idxunder_audit.py` (r340, class 27) finds `E - K` reaching an index without a lower-bound
  test (M-058 on its pre-fix text). Not covered: a subtrahend that is not a constant (`a - b`), a value forwarded through more than
  one local, `--n`/`n--` as the index, and every row it ranks `triaged` rests on a data contract read by a person (a count that is
  at least 2 by the file format, a caller that passes a constant): a changed data file can break it silently.
  r490: the audit now also covers `a - b` (a subtrahend that is not a constant), `--n` / `n -= k` / `n--` read through a variable and a value forwarded
  through several locals, parameters, members and globals of the same function (`ghost.c` `fn_1_EB8F4` fixed). Still not covered: a value passed through a call
  argument whose callee indexes with the parameter, a callee that returns `a - 1`, and a write killed by a later write.
- **Registers the callee reads without declaring them** (K&R or `asm` entry points, a value left in r3/r4/f1 by an
  earlier call): `lp64_audit.py` P-count and `fmtargs_audit.py` MISSING see only calls whose callee declares the
  parameter or is a printf-family function. The value itself (M-136's `(u8)to` in r6) needs the retail disassembly.
  r350: `regread_audit.py` reads that disassembly (R-undeclared, R-varargs-short, R-passthrough); 313 variadic calls whose
  format comes from a table stay unresolved (`--unresolved`).
- **Byte tables read as words through a pointer the audit cannot follow** (r660). `blobword_audit.py` W-cast and `byteorder_audit.py`
  B-bytes need the cast or the typed view in the expression; a table put in a pointer table (`{lbl_x, ...}`, `(uptr)lbl_x`), passed as
  `const void *`, kept in a plain pointer variable or cast to a record that has `f32` members is read natively with no row (checked on a
  synthetic file: 4 of 8 shapes missed by both). W-float closes the case of big-endian float data from the object side (80% of the
  non-zero 4-byte groups plausible, the table not text); a table of integers (ids, offsets, packed halves) is still only found when the
  reader writes a wide cast. Witness: `enemy_ctrl.c` with `lbl_1_rodata_579C` as a `u8[72]` of the big-endian bytes (its
  `(u8 *)lbl_1_rodata_579C` pointer-table reader) gives one `W-float` med row; the HEAD tool gives none. The tree has no other case:
  the two med rows are the AHX window/transform tables (converted in place by `AHX_TABLE_TO_HOST`), the low ones `lbl_1_data_355A4`
  (`FZGX_BE_F32_LOAD`), two retail literal pools and five `__fzgx_pool_` primers that nothing references.
- **Stale triage.** Each audit applies its own `*_triage.json` and none of them (but libmcheck, and tumatch for the TUs still in its census) says when an entry stops
  matching; `tumatch.py --check-triage` and `triagecheck.py` now also find the entries of a TU hoisted out of the census (37 in r720). `triagecheck.py` checks the files against the sources (file, function, alternatives of a regex that name no identifier);
  `twin_audit.py --check-triage` checks against the rows; the other audits' entries are only checked statically. A recut that moves a
  function (r640/r650 cut spline, bg_cas_d, bg_aur, driver) silently drops the triage of its rows from the audits' own reports (the
  auditall baseline follows through `--auto-rename`, the audit-side triage does not): run `triagecheck.py` after a recut.
- **The port's abi-check rows are triage, not proof (r720).** Its scan reads text: the `#ifdef __MWERKS__` branch of a declaration counts as the host one, a data line that contains `(` (`__declspec(`, `sizeof(`, a comment, `(*x)[4]`) is read as a prototype (`struct_by_value`, `unparsed`), and `void_return` is judged on the return type alone. Read each row against the host preprocessing before editing (r720: 0 of the 2 + 6 + 20 rows reached the host, 5 stale `u32` return declarations of `void` functions and `lbl_801A6648/664C` `unsigned long[]` still aligned). The decomp sees the class with `lp64_audit.py` P-ret (value read from a `void` definition, host branch), `protomatch_audit.py` R-void/P-int/P-class, `decl_audit.py` D-size/D-shape and, since r720, D-def (two typed definitions of one object in two files compared leaf by leaf; `-fcommon` keeps the largest, `linkcheck.py` L-size compares sizes only; a `u8[N]` definition is the data unit's retail-layout placeholder and is skipped), `hdr_audit.py` H-size, `extsize_audit.py`. Validated on the port's pre-fix `b58578e00`: D-size finds 32 of its 34 `pointer_storage` rows, H-size the other 2, `protomatch` 185 of 188 `pointer` rows.
- **Game logic that depends on a host-visible difference nobody can see in the source.** 0 km/h (frozen flag, respawn
  loop, never-grounded body), the sky of Mute City (per-lap visibility bits), story movie frame queue (M-131, one
  open lead: a callback writing a frame address into a 4-byte slot). Only a port run with a trace patch
  (`mktrace.py`) tells.
- **Optimizer exploiting undefined behaviour.** Views past their object are undefined; GCC `-O2` may drop the access
  or the last loop iteration. Only the warnings of `gccsweep.py` (`-Warray-bounds`, `-Wstringop-overflow`) show it;
  silent cases do not exist in any report. r340: the three files that were left open (emb_memcard.c, emb_paste_editor.c,
  bitmap.c) are clean under `gccsweep.py` on all three versions; a view the optimizer can use remains invisible
  when GCC does not warn.
- **Regional builds.** PAL is verified only for MWCC bytes and by `twin_audit.py` heuristics; JP is assumed equal to USA
  (no disc image). A host adaptation made to a USA function silently missing in its `*_regional.c` twin is the one thing
  `twin_audit.py` was written for; runtime behaviour of PAL/JP on the port is untested. r350: the parsing audits also read the
  PAL/JP fragment units (`auditall.py` runs them with `--regional`, rows named after the `*_regional.c`), so the audit baseline
  covers the regional copies; the first sweep found three defects the twin audit could not see (a pointer out-parameter held in
  `u32` slots, a 20-byte buffer for a 24-byte store, a `void` definition whose callers read f1).
- **Fixed hardware addresses and the hand-written platform layer** (M-010, M-011, M-030) are caught by lint and by the
  fault they cause, not by a class audit; `lint` finds only literal addresses it knows.

## 3. Which audit for which change

| Change | Run | Why |
|---|---|---|
| any `src/` or `include/` edit | `portcheck.py --audits-new-only` | MWCC bytes, GCC, PowerPC probe, link on the touched files plus the quick audits (under a minute warm) |
| generated header (`include/rel/<module>/*.h`, `typedefs.json`) | `unitcheck.py` on every includer, `regcheck.py` for PAL/JP TUs, `portcheck.py --audits all`; then `hdr_audit.py`, `extsize_audit.py` | a generated declaration with the wrong size or layout (classes 7, 8) |
| struct, union or view definition (a pad, a member's type, a size) | `view_audit.py`, `padview_audit.py`, `padptr_audit.py`, `rawoff_audit.py`, `overlay_audit.py`, `ctxview_audit.py`, `namedoff_audit.py`, `libembed_audit.py`; `lp64_audit.py` A/A-view | classes 7-9, 26; every other view of the same object must agree |
| allocation size, `memset`/`memcpy` length, array stride | `stride_audit.py`, `copy_audit.py`, `ptralloc_audit.py`, `rawgaps_audit.py`, `lp64_audit.py` C/C-infer | classes 10, 11 |
| loop over a pointer array, `off += 4` | `ptrwalk_audit.py` | class 11 |
| data table (data unit, initialiser words, byte lists) | `blobword_audit.py`, `blobstruct_audit.py`, `localinit_audit.py`, `initview_audit.py`, `wordrec_audit.py`, `pool_order_audit.py`, `byteorder_audit.py`, `textword_audit.py` | classes 13-15: the same bytes are read by another width on a little-endian host |
| anything read from a disc file, a stream, a memory card | `byteorder_audit.py`, `stream_audit.py`, `lp64_audit.py` D | class 12 |
| a store into a texture image, a TLUT, a display list or a model's vertex array (what `GXInitTexObj` / `FZGX_GX_ADDRESS` / `fn_80077B14` hand the GPU), or a call that makes a helper write a Vec into one | `gxstore_audit.py` | class 40 |
| `sprintf` / `printf` / `OSReport` call or format string | `fmtargs_audit.py`, `gccsweep.py` | class 16 (`DST=SRC`, missing argument) |
| integer holding an address, callback, function pointer cast | `trunc_audit.py`, `imgaddr_audit.py`, `fnptr_audit.py`, `handle_audit.py`, `lp64_audit.py` B | classes 1-3 |
| prototype, `extern`, a call that drops or adds an argument | `protomatch_audit.py`, `lp64_audit.py` P, `gccone.sh --warn` | classes 4, 5 |
| per-function scaffolding copy, object split, `FZGX_OWNER` | `scaffold_audit.py`, `lp64_audit.py` X, `decl_audit.py`, `linkcheck.py` | classes 6, 7 |
| audio, threads, interrupt regions | `race_audit.py` | class 19 |
| float to int, shift, division, comparison of converted values | `numconv_audit.py` | class 22 |
| expression with several calls or assignments in one statement | `evalorder_audit.py` | class 17 |
| edit of a USA function that has a PAL/JP copy | `twin_audit.py`, `regcheck.py` | class 24 |
| an index of the form `(x - K) * n + y`, `tbl[count - 1]`, `base + (x - K) * stride` | `idxunder_audit.py` | class 27 |
| `OSCreateThread` or any thread call, a creator reachable from a callback | `threadsites_audit.py` | class 28 |
| a function address stored (`slot = (uptr)F`, a table, a registration call) or a record/buffer handed to a registered function | `cbview_audit.py`, `cbsize_audit.py` | classes 36, 9 (M-101): the receiver's view against the record the caller hands over |
| a pool, arena or frame allocator given a byte literal at its init (`fn_1_54868(buf, 0x18000)`), or any record that holds pointers allocated from one | `poolcap_audit.py` (`heapbudget_audit.py` for OSCreateHeap heaps and task pools) | class 39: the capacity against the host `sizeof` of what the callers allocate; callers that drop the work silently |
| a file added, moved or left out of a commit | `linkcheck.py --staged` | class 25 |
| a `*_triage.json` entry added or a TU recut / hoisted (functions change file) | `triagecheck.py`, `twin_audit.py --check-triage` | class 41: an entry that matches nothing, a typo in an alternative |
| a record of one object seen through two views (a `Vec` member added to a physics element, a pointer slot widened in one view, a view that reaches the object through `void *`) | `sibview_audit.py`, `viewshift_audit.py` | class 44 (M-144): the pairs of sibling views whose members are disjoint on retail and overlap on the host; viewshift only compares a view with its own record |
| an address built by a constant expression and used as a pointer (`(u32)0x8070 << 16`, `0x80000000 | n`, a `memset`/`memcpy` of such an address) | `rawaddr_audit.py`, `fzgx lint` (A5) | class 46 (M-146): `P-cast/P-arg/P-init/P-ret` HIGH when the constant is in a GameCube range and does not go through `FZGX_MMU_ADDR`; a row in a file the port drops (`linkcheck.py --all`: L-dropped) cannot fault |
| a record variable (`LoadArgs args = {0, 0, 0, 0}`) handed to a function whose parameter is walked as an array of pointers (`for (tab = list; tab[0] != 0; tab++)`), a struct with a 4-byte member or padding in a pointer-slot table | `slotwalk_audit.py` | class 45 (M-147): the 8-byte slots of the host layout against the walk; closed per record by a `T_has_no_padding` typedef |
| a small constant stored in a variable or a global array that a function reads as the index of a table (`((uptr *)tbl)[car_type]`, `tbl[count]`), a new table entry count, a value that a host guard clamps | `idxext_audit.py` | class 49 (M-149): the value set of the index against the extent of the array object; flow-insensitive: a `guarded` row has a comparison, an open one is read by a person |
| a definition `T obj __asm__("lbl_x")` or a data unit that owns a retail name under another one | `hdr_audit.py`, `extsize_audit.py`, `decl_audit.py` (label-aware since r660), `lp64_audit.py` X | class 42 |

`portcheck.py --audits all` runs stride, evalorder, localinit, libembed, numconv, byteorder, extsize, padptr, rawoff,
blobstruct, protomatch, rawgaps, ptrwalk, fmtargs, initview, textword, threadsites, idxunder, gccall, stream and ctxview on the change, and
twin when the change touches a `*_regional.c` file. The other audits are whole-tree and run in
`python3 tools/portable/auditall.py` (about 30 minutes niced, per-file caches in `.fzgx/portable/`): lp64, overlay, view,
copy, decl, hdr, handle (with `handle_viewptr.py`), trunc, race, rodata, fnptr, imgaddr, blobword, wordrec, padview,
ptralloc, stack, deadcopy, linkcheck, sibview (r710: proved/likely rows, `sibview_triage.json`) and rawaddr (r710: HIGH/MED rows). `rawbase` is in `auditall` since r720; `slotwalk` (class 45) and `idxext` (class 49) since r740 (about 6 minutes cold on 2 workers each, no data units parsed); `pool_order_audit.py`, `scaffold_audit.py`, `namedoff_audit.py`, `reentry_audit.py` and `gccsweep.py`
are run by hand: `auditall.py --wiring` lists them in `NOT_WIRED` with the reason and fails when a new `*_audit.py` is neither wired nor listed.

## 4. Order of use

1. While editing: `portcheck.py --audits-new-only` after every change (add `--skip` for steps that do not apply).
2. Before handing a lot over: `portcheck.py --audits all`; a new `high`/`med` key either gets fixed or a triage entry with its reason.
3. Whole-tree changes (header regeneration, codemods, a new class of audit): `auditall.py`, then `--write-baseline` only for rows read by a person.
   `auditall.py --list-untriaged [--match RE] [--json OUT]` prints the rows no verdict covers (every severity: the check shows med and
   higher only); read them, then `auditall.py --triage-untriaged "REASON" --verdict harmless|known|... [--match RE] [--dry-run]` writes the
   keys you just read into `state/portable/audit_baseline.json` (nothing else is touched; the reason is the proof). Run `triagecheck.py`
   (and `twin_audit.py --check-triage` when a `*_regional.c` moved) before the commit: a triage entry that matches nothing is a lost verdict.
4. Before the commit: `python3 tools/portable/gate.py` (all MWCC objects against the baseline, lint, `ninja` and `dtk shasum` for GFZE01 and GFZP01, portcheck, device count, and a watch that the tree did not change under it). `gate.py --quick` for a lot in progress; `gate.py --accept` only after a deliberate MWCC change.
5. With files staged: `linkcheck.py --staged` (the gate runs it when the index is not empty).

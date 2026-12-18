/* PAL (GFZP01) code-only regional fragments of rel/main_rel/load.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are kept as a scaffold for the layout (poolfix retargets every reference to the retail object and drops the sections), symbol names are PAL's.
   USA does not build this file. */
#include "types.h"
#include "rel/main_rel/globals.h"
/* The headers declare the loader's state as the structured objects of load_state.h (the views the PAL/JP fragments of
 * load_regional.c use); this unit defines the retail objects themselves, so the header names are set aside while they are read. */
#define lbl_1_bss_384C0 lbl_1_bss_384C0_hdr
#define lbl_1_bss_384C8 lbl_1_bss_384C8_hdr
#define lbl_1_bss_384CC lbl_1_bss_384CC_hdr
#define lbl_1_bss_384D0 lbl_1_bss_384D0_hdr
#define lbl_1_bss_384D8 lbl_1_bss_384D8_hdr
#define lbl_1_bss_3DCDC lbl_1_bss_3DCDC_hdr
#define lbl_1_bss_3DCE4 lbl_1_bss_3DCE4_hdr
#define lbl_1_bss_3DD28 lbl_1_bss_3DD28_hdr
#define lbl_1_bss_3DFF4 lbl_1_bss_3DFF4_hdr
#include "rel/main_rel/load_state.h"
#include "rel/main_rel/bitmap_resource.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "sdk_addresses.h"
#include "dolphin/arq.h"
#include "rel/main_rel/loadfile.h"
#include "fzgx_endian.h"
#include "rel/main_rel/load_devices.h"
#undef lbl_1_bss_384C0
#undef lbl_1_bss_384C8
#undef lbl_1_bss_384CC
#undef lbl_1_bss_384D0
#undef lbl_1_bss_384D8
#undef lbl_1_bss_3DCDC
#undef lbl_1_bss_3DCE4
#undef lbl_1_bss_3DD28
#undef lbl_1_bss_3DFF4
#ifdef __MWERKS__
/* load.c's .bss, in retail order. Zero initialised scalars come first in MWCC's layout, the rest follows first use. */
u32 lbl_1_bss_384C0 = 0;
u32 lbl_1_bss_384C4 = 0;
volatile s32 lbl_1_bss_384C8 = 0; /* fzgx-allow: S2 set by the DVD callbacks, polled by fn_1_451E4 */
volatile s32 lbl_1_bss_384CC = 0; /* fzgx-allow: S2 cleared by the ARQ callback fn_1_451D4 */
volatile s32 lbl_1_bss_384D0 = 0; /* fzgx-allow: S2 cleared by the ARQ callback fn_1_45890 */
u8 lbl_1_bss_384D4 = 0;
u8 lbl_1_bss_384D5 = 0;
LoadEntry lbl_1_bss_384D8[0x400];
LoadCommand lbl_1_bss_3C4D8[0x200];
u32 lbl_1_bss_3DCD8;
u32 lbl_1_bss_3DCDC;
s32 lbl_1_bss_3DCE0;
s32 lbl_1_bss_3DCE4[16];
s32 lbl_1_bss_3DD24;
s32 lbl_1_bss_3DD28;
uptr lbl_1_bss_3DD2C;
u32 lbl_1_bss_3DD30;
LoadWork lbl_1_bss_3DD34;
ARQRequest lbl_1_bss_3DD94;
ARQRequest lbl_1_bss_3DDB4[16];
ARQCallback lbl_1_bss_3DFB4[16];
u32 lbl_1_bss_3DFF4;
u32 lbl_1_bss_3DFFC; /* nothing touches these two: MWCC emitted them in reverse definition order here (measured) */
u32 lbl_1_bss_3DFF8;
#else
/* One object per structure of load_state.h, under the retail names the other files declare (the asm labels); the retail
 * names this file uses are its members. The two flags the loader polls are signed, as the code tests them. */
LoadRun load_run __asm__("lbl_1_bss_384C0");
u32 lbl_1_bss_384C4;
volatile s32 lbl_1_bss_384C8; /* fzgx-allow: S2 set by the DVD callbacks, polled by fn_1_451E4 */
volatile s32 lbl_1_bss_384CC; /* fzgx-allow: S2 cleared by the ARQ callback fn_1_451D4 */
LoadArqState load_arq __asm__("lbl_1_bss_384D0");
LoadTable load_table __asm__("lbl_1_bss_384D8");
u32 lbl_1_bss_3DCD8;
LoadArena load_arena __asm__("lbl_1_bss_3DCDC");
LoadArqSlots load_slots __asm__("lbl_1_bss_3DCE4");
LoadStream load_stream __asm__("lbl_1_bss_3DD28");
LoadArenaEnd load_arena_end __asm__("lbl_1_bss_3DFF4");
#define lbl_1_bss_384C0 (load_run.unk_0)
#define lbl_1_bss_384D0 (load_arq.busy)
#define lbl_1_bss_384D4 (load_arq.post)
#define lbl_1_bss_384D5 (load_arq.done)
#define lbl_1_bss_384D8 (load_table.entries)
#define lbl_1_bss_3C4D8 (load_table.commands)
#define lbl_1_bss_3DCDC (load_arena.start)
#define lbl_1_bss_3DCE0 (load_arena.next_slot)
#define lbl_1_bss_3DCE4 (load_slots.pending)
#define lbl_1_bss_3DD24 (load_slots.open_kind)
#define lbl_1_bss_3DD28 (load_stream.mode)
#define lbl_1_bss_3DD2C (load_stream.buffer)
#define lbl_1_bss_3DD30 (load_stream.buffer_size)
#define lbl_1_bss_3DD34 (load_stream.work)
#define lbl_1_bss_3DD94 (load_stream.request)
#define lbl_1_bss_3DDB4 (load_stream.requests)
#define lbl_1_bss_3DFB4 (load_stream.callbacks)
#define lbl_1_bss_3DFF4 (load_arena_end.end)
#define lbl_1_bss_3DFF8 (load_arena_end.unk_4[0])
#define lbl_1_bss_3DFFC (load_arena_end.unk_4[4])
#endif
typedef struct Fn464BCEntry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn464BCEntry; /* the archive handle fn_8006A3DC fills (Fn8006A3DCResult), as fn_1_464BC reads it */
typedef struct Fn464BCObject {
    void *unk_00;
    Fn464BCEntry *unk_04;
    void *unk_08;
    u32 unk_0C;
    u8 *unk_10;
} Fn464BCObject;
typedef struct Fn8006A3DCResult {
    void *header;
    void *data;
    void *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Fn8006A3DCResult;
extern s32 fn_1_45E84(s32);
extern LoadEntry *fn_1_45BF0(u32 size);
extern void fn_1_45BE0(void);
extern void fn_1_45BA4(s32);
extern void fn_1_451D4(void);
extern int fn_1_46144(LoadEntry *archive, s32 locked, s32 named);
extern void *memset(void *, int, u32);
extern s32 fn_80006C2C(s32 arg0, AvFile *arg1);
extern u32 fn_80006DE8(AvFile *);
extern s32 fn_80006CE4(AvFile *);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 fn_1_45E98(const char *path, LoadEntry **out);
extern s32 fn_8000700C(const char *path);
extern void DCInvalidateRange(void *, u32);
extern void fn_1_45890(void);
extern void fn_1_D3214(void);
extern int fn_1_45AD4(void);
extern s32 fn_80006D1C(AvFile *arg0, void *dest, s32 size, s32 offset);
extern void fn_1_45A58(uptr arg0);
extern void *fn_80006DFC(AvFile *arg);
extern void fn_1_3BDC(u32 arg0);
extern void fn_8000659C(void);
extern u32 lbl_1_bss_384C4;
extern u32 fn_1_46A8C(u32 value);
extern u32 lbl_1_bss_3DCD8;
extern void fn_1_47EE4(s32 index);
extern void fn_1_485C8(u32 arg0);
extern void fn_1_48140(int index);
extern void fn_1_4DDC0(void);
extern void fn_1_4F724(void);
extern char *strcpy(char *dst, const char *src);
extern u32 lbl_801A6410;
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern char *strcat(char *dest, const char *src);
extern void fn_1_48004(s32 index, s32 image);
extern int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
extern int fn_1_45CD8(int);
extern s32 fn_8006A3DC(void *header, Fn8006A3DCResult *result);
extern void fn_80006FE0(char *buf, u32 size);
extern s32 fn_8006A554(void *, void *);
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
extern void fn_1_464BC(Fn464BCObject *object, u32 index, void *name, u32 size);
extern void OSReport(const char *msg, ...);
extern u32 fn_1_467F4(void);
extern void fn_1_469BC(void);
extern uptr lbl_1_bss_958[2];
extern void fn_1_46EB4(u32 value, u32 value2);
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_80074788(u32 arg0);
extern void fn_80074660(u32 arg0);
extern void fn_80073678(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800747D0(u32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072864(u32 arg0);
extern void fn_8007245C(u32 value);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

void fn_1_4502C(void);
void fn_1_451D4(void);
#define sHead (*(s32 *)&lbl_1_bss_384C0)
#define HALF (((lbl_1_bss_3DD30) >> 1) & ~31)
void fn_1_451E4(void);
#undef sHead
#undef HALF
s32 fn_1_45730(const char *path, LoadFile *result);
s32 fn_1_45850(LoadFile *file);
void fn_1_45890(void);
static inline void set_load_flag(void) {
    lbl_1_bss_384D0 = 1;
}
s32 fn_1_458A0(LoadFile *file, void *dest, u32 size, u32 offset);
s32 fn_1_45964(LoadFile *arg0, void *arg1, u32 arg2, u32 arg3, ARQCallback arg4);
void fn_1_45A58(uptr arg0);
int fn_1_45AD4(void);
s32 fn_1_45B2C(LoadFile *file);
u32 fn_1_45B68(LoadFile *file);
void fn_1_45BA4(s32 value);
void fn_1_45BE0(void);
LoadEntry *fn_1_45BF0(u32 size);
int fn_1_45CD8(int index);
int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
s32 fn_1_45E84(s32 value);
#include "types.h"
#include "rel/main_rel/load_state.h"
extern void fn_1_D3214(void);
extern void fn_1_45890(void);
extern void DCInvalidateRange(void *, u32);
#include "dolphin/arq.h"
typedef ARQCallback fn_1_45E98_ARQCallback;
typedef ARQRequest fn_1_45E98_ARQRequest;
typedef struct {
    u32 magic;
    u32 data_offset;
    u32 unk_8;
    u32 table_offset;
} fn_1_45E98_ArcHeader;
typedef struct {
    void *header, *data, *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} fn_1_45E98_ArcHandle;
extern s32 fn_8006A3DC(void *header, struct Fn8006A3DCResult *result);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_80006FE0(char *buf, u32 size);
extern char *strcat(char *dest, const char *src);
extern s32 fn_8006A554(void *, void *);
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
} fn_1_45E98_Entry;
s32 fn_1_45E98(const char *path, struct LoadEntry **out);
typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    u32 offset;
    u32 size;
} fn_1_46144_ArcEntry;
typedef struct {
    u32 unk_0;
    u32 offset;
    u32 size;
} fn_1_46144_ArcHeader;
static inline int fn_1_46144_busy(void) {
    s8 i;
    s32 *pending;
    if ((lbl_1_bss_384D0) != 0) {
        return 1;
    }
    pending = (lbl_1_bss_3DCE4);
    for (i = 0; i < 16; i++) {
        if (pending[i] != 0) {
            return 1;
        }
    }
    return 0;
}
int fn_1_46144(LoadEntry *archive, s32 locked, s32 named);
void fn_1_464BC(Fn464BCObject *object, u32 index, void *arg2, u32 size);
s32 fn_1_465D0(char *path, s32 arg1);
u32 fn_1_466B0(u32 arg0, s32 arg1);
u32 fn_1_467F4(void);
extern BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback);
s32 fn_1_46838(u32 arg0);
void fn_1_469BC(void);
void fn_1_46A60(void);
u32 fn_1_46A8C(u32 value);
s32 fn_1_46B44(void (*callback)(void *), void *arg);
s32 fn_1_46BA0(void *buffer, u32 size);
s32 fn_1_46BFC(void);
u32 fn_1_46C60(void);
s32 fn_1_46C70(const char *path);
s32 fn_1_46DC4(const char *path);
void fn_1_46EA8(u32 value);
void fn_1_46EB4(u32 value, u32 value2);
u32 fn_1_46EC8(void);
u32 fn_1_46ED8(void);
static inline void clear_flagged_slots(void) {
    LoadEntry *slot;
    s32 i;

    slot = (lbl_1_bss_384D8);
    for (i = 0; i < 0x400; i++, slot++) {
        if (slot->flags == 0x80000000) {
            slot->flags = 0;
            lbl_1_bss_3DCD8 = slot->addr;
        }
    }
}
void fn_1_46EE8(void);
void fn_1_4706C(void);
u32 fn_1_47184(void);
u32 fn_1_471A0(void);
u32 fn_1_47268(void);
#include "dolphin/gx_wgpipe.h"
typedef struct Pos { f32 x, y, z; } Pos;
typedef struct Color { u8 r, g, b, a; } Color;
static inline void VERT(f32 x, f32 y, f32 z) {
    GX_WRITE_F32(x);
    GX_WRITE_F32(y);
    GX_WRITE_F32(z);
}
void fn_1_47330(Pos *pos, f32 width, f32 height);
void fn_1_479B0(void);
void fn_1_479F0(s16 index);
void fn_1_47A60(s16 index);

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout_pal33(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order, the TU references them in retail order */
    s = *(u8 *)&lbl_1_bss_384C0;
    s = *(u8 *)&lbl_1_bss_384C4;
    s = *(u8 *)&lbl_1_bss_384C8;
    s = *(u8 *)&lbl_1_bss_384CC;
    s = *(u8 *)&lbl_1_bss_384D0;
    s = *(u8 *)&lbl_1_bss_384D4;
    s = *(u8 *)&lbl_1_bss_384D5;
    s = *(u8 *)&lbl_1_bss_384D8;
    s = *(u8 *)&lbl_1_bss_3C4D8;
    s = *(u8 *)&lbl_1_bss_3DCD8;
    s = *(u8 *)&lbl_1_bss_3DCDC;
    s = *(u8 *)&lbl_1_bss_3DCE0;
    s = *(u8 *)&lbl_1_bss_3DCE4;
    s = *(u8 *)&lbl_1_bss_3DD24;
    s = *(u8 *)&lbl_1_bss_3DD28;
    s = *(u8 *)&lbl_1_bss_3DD2C;
    s = *(u8 *)&lbl_1_bss_3DD30;
    s = *(u8 *)&lbl_1_bss_3DD34;
    s = *(u8 *)&lbl_1_bss_3DD94;
    s = *(u8 *)&lbl_1_bss_3DDB4;
    s = *(u8 *)&lbl_1_bss_3DFB4;
    s = *(u8 *)&lbl_1_bss_3DFF4;
    s = *(u8 *)&lbl_1_bss_3DFF8;
    s = *(u8 *)&lbl_1_bss_3DFFC;
}
#pragma section code_type ".text"

/* fzgx:begin fn_1_4502C */
void fn_1_4502C(void) {
    s32 i;
    LoadEntry *p;

    p = lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, p++) {
        p->flags = 0;
    }
    for (i = 0; i < 0x200; i++) {
        lbl_1_bss_3C4D8[i].type = 0;
    }
    fn_1_46EB4(0x704000, 0xF23FFF);
    lbl_1_bss_3DCD8 = lbl_1_bss_3DCDC;
    lbl_1_bss_384C8 = 0;
    lbl_1_bss_384D0 = 0;
    lbl_1_bss_3DCE0 = 0;
    lbl_1_bss_384CC = 0;
    for (i = 0; i < 16; i++) {
        lbl_1_bss_3DCE4[i] = 0;
    }
    lbl_1_bss_3DD24 = 0;
    lbl_1_bss_3DD28 = 0;
    lbl_1_bss_3DD2C = lbl_1_bss_958[0];
    lbl_1_bss_3DD30 = 0x1E000;
}
/* fzgx:end fn_1_4502C */

/* fzgx:begin fn_1_451D4 */
void fn_1_451D4(void) {
    lbl_1_bss_384CC = 0;
}
/* fzgx:end fn_1_451D4 */

/* fzgx:begin fn_1_451E4 */
#define sHead (*(s32 *)&lbl_1_bss_384C0)
#define HALF (((lbl_1_bss_3DD30) >> 1) & ~31)
void fn_1_451E4(void) {
    LoadCommand *cmd;
    void *file;
    LoadEntry *block;

    if ((*(s32 *)&lbl_1_bss_384C4) == sHead) {
        return;
    }
    cmd = &(lbl_1_bss_3C4D8)[(*(s32 *)&lbl_1_bss_384C4)];
    switch (cmd->type) {
    case 14:
        cmd->type = 0;
        (*(s32 *)&lbl_1_bss_384C4) = fn_1_45E84((*(s32 *)&lbl_1_bss_384C4));
        break;
    case 12:
        if (lbl_1_bss_384C8 > 0) {
            break;
        }
        (lbl_1_bss_3DD2C) = cmd->arg0;
        (lbl_1_bss_3DD30) = cmd->arg1;
        (*(s32 *)&lbl_1_bss_384C4) = fn_1_45E84((*(s32 *)&lbl_1_bss_384C4));
        break;
    case 11:
        if (lbl_1_bss_384C8 > 0) {
            break;
        }
        lbl_1_bss_3DCD8 = cmd->arg0;
        (*(s32 *)&lbl_1_bss_384C4) = fn_1_45E84((*(s32 *)&lbl_1_bss_384C4));
        break;
    case 13:
        if (lbl_1_bss_384C8 > 0) {
            break;
        }
        ((void (*)(void *))cmd->arg0)((void *)cmd->arg1);
        (*(s32 *)&lbl_1_bss_384C4) = fn_1_45E84((*(s32 *)&lbl_1_bss_384C4));
        break;
    /* commands 1-6 open a file; they share the loader below and differ only in kind */
    case 1: (lbl_1_bss_3DD24) = 0; goto start;
    case 2: (lbl_1_bss_3DD24) = 1; goto start; /* Keep the verified branch to start. */
    case 3: (lbl_1_bss_3DD24) = 2; goto start; /* Keep the verified branch to start. */
    case 4: (lbl_1_bss_3DD24) = 3; goto start; /* Keep the verified branch to start. */
    case 5: (lbl_1_bss_3DD24) = 4; goto start; /* Keep the verified branch to start. */
    case 6: (lbl_1_bss_3DD24) = 5;
    start:
        if (lbl_1_bss_384C8 > 0) {
            break;
        }
        memset(&(lbl_1_bss_3DD34), 0, sizeof(LoadWork));
        file = &(lbl_1_bss_3DD34).file;
        if (!fn_80006C2C(cmd->arg0, file)) {
            OSPanic("load.c", 0x138, "cannot open file\n");
        }
        (lbl_1_bss_3DD34).flags |= 1;
        (lbl_1_bss_3DD34).total = fn_80006DE8(file);
        (lbl_1_bss_3DD34).index = 0;
        (lbl_1_bss_3DD34).remaining = ((lbl_1_bss_3DD34).total + 31) & ~31;
        (lbl_1_bss_3DD34).chunk = (lbl_1_bss_3DD34).remaining < HALF ? (lbl_1_bss_3DD34).remaining : HALF;
        block = fn_1_45BF0((lbl_1_bss_3DD34).total);
        (lbl_1_bss_3DD34).block = block;
        if (block == NULL) {
            fn_80006CE4(file);
            (lbl_1_bss_3DD34).flags &= ~1;
            (*(s32 *)&lbl_1_bss_384C4) = fn_1_45E84((*(s32 *)&lbl_1_bss_384C4));
            break;
        }
        block->id = cmd->arg0;
        lbl_1_bss_384C8 = 1;
        if (!fn_80006DAC(file, (void *)(lbl_1_bss_3DD2C), (lbl_1_bss_3DD34).chunk, (lbl_1_bss_3DD34).index * HALF, (void *)fn_1_45BA4, (uptr)fn_1_45BE0 FN_80006DAC_PAD)) {
            OSPanic("load.c", 0x150, "cannot read file\n");
        }
        cmd->type = 7;
        break;
    case 7:
        if (lbl_1_bss_384C8 < 0) {
            cmd->type = 14;
            lbl_1_bss_384C8 = 0;
            break;
        }
        if (lbl_1_bss_384C8 != 0) {
            break;
        }
    case 8:
    transfer:
        file = (void *)((lbl_1_bss_3DD2C) + HALF * ((lbl_1_bss_3DD34).index & 1));
        /* ARAM address of this chunk; ARQPostRequest takes it as an integer */
        block = (LoadEntry *)(uptr)((lbl_1_bss_3DD34).block->addr + (lbl_1_bss_3DD34).index * HALF);
        lbl_1_bss_384CC = 1;
        ARQPostRequest(&(lbl_1_bss_3DD94), 0, 0, 1, (uptr)file, (uptr)block, (lbl_1_bss_3DD34).chunk, (ARQCallback)fn_1_451D4);
        (lbl_1_bss_3DD34).index++;
        (lbl_1_bss_3DD34).remaining -= (lbl_1_bss_3DD34).chunk;
        if ((lbl_1_bss_3DD34).remaining == 0) {
            cmd->type = 10;
            break;
        }
        (lbl_1_bss_3DD34).chunk = (lbl_1_bss_3DD34).remaining < HALF ? (lbl_1_bss_3DD34).remaining : HALF;
        file = (void *)((lbl_1_bss_3DD2C) + HALF * ((lbl_1_bss_3DD34).index & 1));
        lbl_1_bss_384C8 = 1;
        if (!fn_80006DAC(&(lbl_1_bss_3DD34).file, file, (lbl_1_bss_3DD34).chunk,
                         (lbl_1_bss_3DD34).index * HALF, (void *)fn_1_45BA4, (uptr)fn_1_45BE0 FN_80006DAC_PAD)) {
            OSPanic("load.c", 0x195, "cannot read file\n");
        }
        cmd->type = 9;
    case 9:
        if (lbl_1_bss_384CC != 0) {
            break;
        }
        if (lbl_1_bss_384C8 < 0) {
            cmd->type = 14;
            lbl_1_bss_384C8 = 0;
            break;
        }
        if (lbl_1_bss_384C8 != 0) {
            break;
        }
        /* both transfers are done: start the next chunk */
        goto transfer;
    case 10:
        if (lbl_1_bss_384CC != 0) {
            break;
        }
        switch ((lbl_1_bss_3DD24)) {
        case 0:
            (lbl_1_bss_3DD34).block->flags = 0x40000000;
            break;
        case 1:
            (lbl_1_bss_3DD34).block->flags = 0x50000000;
            break;
        case 2:
        case 4:
            if (!fn_1_46144((lbl_1_bss_3DD34).block, 0, (lbl_1_bss_3DD24) == 4)) {
                OSPanic("load.c", 0x1C7, "ARAM archive extend error");
            }
            (lbl_1_bss_3DD34).block->flags = ((lbl_1_bss_3DD24) == 4) ? 0 : 0x4000000;
            break;
        case 3:
        case 5:
            if (!fn_1_46144((lbl_1_bss_3DD34).block, 1, (lbl_1_bss_3DD24) == 5)) {
                OSPanic("load.c", 0x1D1, "ARAM archive extend error");
            }
            (lbl_1_bss_3DD34).block->flags = ((lbl_1_bss_3DD24) == 5) ? 0 : 0x14000000;
            break;
        }
        fn_80006CE4(&(lbl_1_bss_3DD34).file);
        (lbl_1_bss_3DD34).flags &= ~1;
        (lbl_1_bss_3DD24) = 0;
        (*(s32 *)&lbl_1_bss_384C4) = fn_1_45E84((*(s32 *)&lbl_1_bss_384C4));
        break;
    }
}
#undef sHead
#undef HALF
/* fzgx:end fn_1_451E4 */

/* fzgx:begin fn_1_45A58 */
void fn_1_45A58(uptr arg0) {
    ARQCallback f;
    u8 v;
    ((u32 *)&(lbl_1_bss_3DCE4))[(lbl_1_bss_384D5)] = 0;
    f = ((ARQCallback *)&(lbl_1_bss_3DFB4))[(lbl_1_bss_384D5)];
    if (f != 0) {
        f(arg0);
    }
    (lbl_1_bss_384D5)++;
    v = (lbl_1_bss_384D5);
    (lbl_1_bss_384D5) = (v > 15) ? 0 : v;
}
/* fzgx:end fn_1_45A58 */

/* fzgx:begin fn_1_45BF0 */
LoadEntry *fn_1_45BF0(u32 size) {
    s32 wrapped = 0;
    LoadEntry *entry;
    u32 addr;
    
    u32 aligned_size;
    aligned_size = (size + 0x1F) & ~0x1F;

    do {
        if ((lbl_1_bss_3DFF4) - lbl_1_bss_3DCD8 > aligned_size) {
            addr = lbl_1_bss_3DCD8;
            lbl_1_bss_3DCD8 = addr + aligned_size;
        } else {
            if ((lbl_1_bss_3DFF4) - (lbl_1_bss_3DCDC) < aligned_size) {
                return NULL;
            }
            addr = (lbl_1_bss_3DCDC);
            lbl_1_bss_3DCD8 = addr + aligned_size;
            if (wrapped != 0) {
                return NULL;
            }
            wrapped = 1;
        }
    } while (((u32)fn_1_45D78(addr, aligned_size, &lbl_1_bss_3DCD8, 0)) == 0);

    entry = (lbl_1_bss_384D8);
    entry += (lbl_1_bss_3DCE0);
    (lbl_1_bss_3DCE0) = fn_1_45CD8((lbl_1_bss_3DCE0));
    entry->flags = 0x80000000;
    entry->addr = addr;
    entry->size = size;

    return entry;
}
/* fzgx:end fn_1_45BF0 */

/* fzgx:begin fn_1_46144 */
int fn_1_46144(LoadEntry *archive, s32 locked, s32 named) {
    ARQRequest request;
    u8 name[0x40];
    Fn8006A3DCResult result;
    u32 offset;
    fn_1_46144_ArcHeader *header;
    u32 aram;
    u32 size;
    s32 count;
    fn_1_46144_ArcEntry *entry;
    s32 i;
    LoadEntry *slot;
    s32 k;
    s32 next;
    u32 slotAddr;
    u32 slotSize;

    aram = archive->addr;
    while (fn_1_46144_busy()) {
        fn_1_D3214();
        LOAD_WAIT_PUMP();
    }
    (lbl_1_bss_384D0) = 1;
    DCInvalidateRange(((u8 *)lbl_1_bss_3DD2C), 0x20);
    ARQPostRequest(&request, 0, 1, 1, aram, (uptr)((u8 *)lbl_1_bss_3DD2C), 0x20, (ARQCallback)fn_1_45890);
    while (fn_1_46144_busy()) {
        fn_1_D3214();
        LOAD_WAIT_PUMP();
    }
    header = (fn_1_46144_ArcHeader *)((u8 *)lbl_1_bss_3DD2C);
    size = (FZGX_BE32_FIELD(header->size) + 0x1f) & ~0x1f;
    offset = FZGX_BE32_FIELD(header->offset);
    archive->size = size + offset;
    (lbl_1_bss_384D0) = 1;
    DCInvalidateRange(((u8 *)lbl_1_bss_3DD2C) + offset, size);
    ARQPostRequest(&request, 0, 1, 1, aram + offset, (uptr)(((u8 *)lbl_1_bss_3DD2C) + offset), size, (ARQCallback)fn_1_45890);
    while (fn_1_46144_busy()) {
        fn_1_D3214();
        LOAD_WAIT_PUMP();
    }
    if (fn_8006A3DC(header, &result) == 0) {
        OSReport("Not ARAM Archive File !\n");
        return 0;
    }
    entry = (fn_1_46144_ArcEntry *)(((u8 *)lbl_1_bss_3DD2C) + offset);
    count = FZGX_BE32_FIELD(entry->size);
    for (i = 0; i < count; i++, entry++) {
        if (entry->unk_0 == 0) {
            slotAddr = FZGX_BE32_FIELD(entry->offset);
            slotSize = FZGX_BE32_FIELD(entry->size);
            slot = &(lbl_1_bss_384D8)[(lbl_1_bss_3DCE0)];
            slot->flags = (locked ? 0x10000000 : 0) | 0x40000000;
            slot->addr = aram + slotAddr;
            slot->size = (slotSize + 0x1f) & ~0x1f;
            if (named) {
                fn_1_464BC((Fn464BCObject *)&result, i, name, 0x40);
                slot->id = fn_8000700C((const char *)name);
            } else {
                slot->flags |= 0x08000000;
                slot->id = i;
            }
            next = (lbl_1_bss_3DCE0);
            for (k = 0; k < 0x400; k++) {
                next++;
                if ((lbl_1_bss_384D8)[next].flags == 0) {
                    break;
                }
                if (next >= 0x400) {
                    next = 0;
                }
            }
            (lbl_1_bss_3DCE0) = next;
        }
    }
    return 1;
}
/* fzgx:end fn_1_46144 */

/* fzgx:begin fn_1_464BC */
void fn_1_464BC(Fn464BCObject *object, u32 index, void *arg2, u32 size) {
    void *result;
    Fn464BCEntry *base;
    Fn464BCEntry *entry;
    u32 value;
    s32 flag;

    base = object->unk_04;
    entry = &base[index];
    result = ((void *)fn_1_4630(lbl_801A6410, size, "load.c", 0x3f4));
    value = FZGX_BE32_FIELD(entry->unk_00);
    strcpy( (char *)(void *)(arg2), (const char *)(void *)(object->unk_10 + (value & 0x00ffffff)));

    while (entry > base) {
        value = FZGX_BE32_FIELD(entry->unk_00);
        flag = (value & 0xff000000) != 0;
        if (flag != 0) {
            strcpy( (char *)(void *)(result), (const char *)(void *)(object->unk_10 + (value & 0x00ffffff)));
            strcat( (char *)(void *)(result), "/");
            strcat( (char *)(void *)(result), (const char *)(void *)(arg2));
            strcpy( (char *)(void *)(arg2), (const char *)(void *)(result));
            entry = &base[FZGX_BE32_FIELD(entry->unk_04)];
        } else {
            entry--;
        }
    }

    fn_1_46B4(lbl_801A6410, (void *)(result), "load.c", 0x402);
}
/* fzgx:end fn_1_464BC */

/* fzgx:begin fn_1_465D0 */
s32 fn_1_465D0(char *path, s32 arg1) {
    s32 result;
    s32 index;
    LoadCommand *entry;
    s32 next;

    if (lbl_1_bss_3DD28 != 0) {
        switch (arg1) {
        case 3:
        case 1:
        case 5:
            arg1++;
            break;
        }
    }

    result = fn_8000700C(path);
    if (result < 0) {
        return -1;
    }

    if ((s32)lbl_1_bss_384C0 == (s32)lbl_1_bss_384C4) {
        fn_1_3BDC(2);
    }

    index = lbl_1_bss_384C0;
    next = index + 1;
    if (next >= 0x200) {
        next = 0;
    }

    if ((s32)lbl_1_bss_384C4 == next) {
        return -1;
    }

    entry = &lbl_1_bss_3C4D8[index];
    lbl_1_bss_384C0 = next;
    entry->type = arg1;
    entry->arg0 = result;
    return index;
}
/* fzgx:end fn_1_465D0 */

/* fzgx:begin fn_1_466B0 */
u32 fn_1_466B0(u32 arg0, s32 arg1) {
    struct { u32 value; } result;
    s32 start;
    struct { u32 value; } i;
    struct { LoadEntry *value; } tab;
    u32 flags;

    if ((s32)fn_1_467F4() != 0) {
        fn_1_469BC();
    }
    result.value = -1;
    for (i.value = 0, tab.value = lbl_1_bss_384D8;
         i.value < 0x400; i.value++, tab.value++) {
        flags = tab.value->flags;
        if (flags != 0) {
            start = tab.value->addr;
            if (start < arg0 + 1 && start + tab.value->size > arg0) {
                if (arg1 == 0 && (flags & 0x10000000)) {
                    result.value = 0;
                    break;
                }
                flags = 0;
                tab.value->flags = flags;
                if (result.value == (u32)-1) {
                    result.value = flags;
                }
                result.value += tab.value->size;
            }
        }
    }
    {
        u32 out = result.value;
        if (result.value == (u32)-1) {
            out = 0;
        }
        return out;
    }
}
/* fzgx:end fn_1_466B0 */

/* fzgx:begin fn_1_467F4 */
u32 fn_1_467F4(void) {
    u32 value;

    fn_8000659C();
    value = lbl_1_bss_384C4;
    return lbl_1_bss_384C0 != value;
}
/* fzgx:end fn_1_467F4 */

/* fzgx:begin fn_1_46838 */
s32 fn_1_46838(u32 arg0) {
    u32 *fzgx_value;
    LoadCommand *state = (lbl_1_bss_3C4D8);
    u32 i;
    LoadEntry *entry;
    s32 v;

    state += arg0;
    v = state->type;
    switch (v) {
    case 1:
    case 2:
    case 0xB:
    case 0xD:
        state->type = 0xE;
        state->arg0 = -1;
        break;
    case 7:
    case 8:
    case 9:
    case 0xA:
        entry = (lbl_1_bss_384D8);
        if ((lbl_1_bss_3DD34).file.kind == 0) {
            DVDCancelAsync(&(lbl_1_bss_3DD34).file.info.cb, NULL);
        }
        for (i = 0; i < 0x400; i++, entry++) {
            if (entry->flags != 0 && entry->id == (s32)state->arg0) {
                fzgx_value = &entry->flags;
                *fzgx_value = 0;
                lbl_1_bss_3DCD8 = entry->addr;
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}
/* fzgx:end fn_1_46838 */

/* fzgx:begin fn_1_46B44 */
s32 fn_1_46B44(void (*callback)(void *), void *arg) {
    u32 v0;
    s32 v1;
    LoadCommand *v2;
    s32 current;

    
    v0 = (lbl_1_bss_384C0);
    v1 = v0 + 1;
    current = v0;
    if (v1 >= 512) {
        v1 = 0;
    }
    if ((s32)lbl_1_bss_384C4 == v1) {
        return -1;
    }
    v2 = (lbl_1_bss_3C4D8);
    {
        u32 type = 13;
        (lbl_1_bss_384C0) = v1;
        v2 += v0;
        v2->type = type;
    }
    v2->arg0 = (uptr)callback;
    v2->arg1 = (uptr)arg;
    return current;
}
/* fzgx:end fn_1_46B44 */

/* fzgx:begin fn_1_46BA0 */
s32 fn_1_46BA0(void *buffer, u32 size) {
    u32 index;
    s32 next;
    LoadCommand *entry;
    s32 current;

    index = (lbl_1_bss_384C0);
    next = index + 1;
    current = index;
    if (next >= 512) {
        next = 0;
    }
    if ((s32)lbl_1_bss_384C4 == next) {
        return -1;
    }
    entry = (LoadCommand *)&(*(u8 *)lbl_1_bss_3C4D8) + index;
    (lbl_1_bss_384C0) = next;
    entry->type = 12;
    entry->arg0 = (uptr)buffer;
    entry->arg1 = size;
    return current;
}
/* fzgx:end fn_1_46BA0 */

/* fzgx:begin fn_1_46BFC */
s32 fn_1_46BFC(void) {
    LoadCommand *entry;
    uptr value;
    s32 current;
    s32 next;

    
    value = lbl_1_bss_958[0];
    current = (lbl_1_bss_384C0);
    next = current + 1;
    if (next >= 0x200) {
        next = 0;
    }
    if ((s32)lbl_1_bss_384C4 == next) {
        return -1;
    }
    entry = (lbl_1_bss_3C4D8);
    entry += current;
    (lbl_1_bss_384C0) = next;
    entry->type = 0xc;
    entry->arg0 = value;
    entry->arg1 = 0x20000 - 0x2000;
    return current;
}
/* fzgx:end fn_1_46BFC */

/* fzgx:begin fn_1_46C60 */
u32 fn_1_46C60(void) {
    return lbl_1_bss_3DCD8;
}
/* fzgx:end fn_1_46C60 */

/* fzgx:begin fn_1_46EE8 */
void fn_1_46EE8(void) {
    LoadEntry *slot;
    s32 i;

    fn_8000659C();
    if ((*(s32 *)&lbl_1_bss_384C0) != (*(s32 *)&lbl_1_bss_384C4)) {
        clear_flagged_slots();
        (*(s32 *)&lbl_1_bss_384C4) = (*(s32 *)&lbl_1_bss_384C0);
    }
    slot = (lbl_1_bss_384D8);
    for (i = 0; i < 0x400; i++, slot++) {
        if (!(slot->flags & 0x10000000)) {
            slot->flags = 0;
            if (i < (lbl_1_bss_3DCE0)) {
                (lbl_1_bss_3DCE0) = i;
            }
        }
    }
}
/* fzgx:end fn_1_46EE8 */

/* fzgx:begin fn_1_4706C */
void fn_1_4706C(void) {
    struct { u32 value; } i;
    LoadEntry *entry;
    s32 j;

    fn_8000659C();
    if ((*(s32 *)&lbl_1_bss_384C0) != (*(s32 *)&lbl_1_bss_384C4)) {
        entry = (lbl_1_bss_384D8);
        for (i.value = 0; i.value < 0x400; i.value++, entry++) {
            if (entry->flags == 0x80000000) {
                entry->flags = 0;
                lbl_1_bss_3DCD8 = entry->addr;
            }
        }
        (*(s32 *)&lbl_1_bss_384C4) = (*(s32 *)&lbl_1_bss_384C0);
    }
    entry = (lbl_1_bss_384D8);
    for (j = 0; j < 0x400; j++, entry++) {
        entry->flags = 0;
    }
    (lbl_1_bss_3DCE0) = 0;
}
/* fzgx:end fn_1_4706C */

/* fzgx:begin fn_1_47184 */
u32 fn_1_47184(void) {
    return lbl_1_bss_3DFF4 - lbl_1_bss_3DCDC;
}
/* fzgx:end fn_1_47184 */

/* fzgx:begin fn_1_471A0 */
u32 fn_1_471A0(void) {
    LoadEntry *p;
    u32 i;
    u32 total;

    total = 0;
    p = lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, p++) {
        if ((p->flags & 0x64000000) != 0) {
            total += p->size;
        }
    }
    return total;
}
/* fzgx:end fn_1_471A0 */

/* fzgx:begin fn_1_47268 */
u32 fn_1_47268(void) {
    LoadEntry *p;
    u32 i;
    u32 total;

    total = 0;
    p = lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, p++) {
        if ((p->flags & 0x10000000) != 0) {
            total += p->size;
        }
    }
    return total;
}
/* fzgx:end fn_1_47268 */

/* fzgx:begin fn_1_47330 */
#include "dolphin/gx_wgpipe.h"
void fn_1_47330(Pos *pos, f32 width, f32 height) {
    LoadEntry *entry;
    s32 i;
    s32 draw;

    fn_80074918(0, 7, 0);
    fn_80074788(1);
    fn_80074660(0);
    fn_80073678(1);
    fn_80073C6C(0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    fn_80072AB0(0, 0, 0);
    fn_800734A8(0, 255, 255, 4);
    fn_80072C24(0, 15, 15, 15, 2);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 7, 7, 1);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_80072864(2);
    fn_8007245C(512);
    {
        Color color = { 0x00, 0x00, 0x00, 0xFF };
        fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
    }
    fn_8003462C(128, 7, 4);
    VERT(pos->x, pos->y, pos->z);
    VERT(pos->x + width, pos->y, pos->z);
    VERT(pos->x + width, pos->y + height, pos->z);
    VERT(pos->x, pos->y + height, pos->z);
    width -= 1.0f;
    height -= 1.0f;
    pos->x += 1.0f;
    pos->y += 1.0f;
    {
        Color color = { 0x7F, 0x7F, 0x7F, 0xFF };
        fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
    }
    fn_8003462C(128, 7, 4);
    VERT(pos->x, pos->y, pos->z - 0.001f);
    VERT(pos->x + width, pos->y, pos->z - 0.001f);
    VERT(pos->x + width, pos->y + height, pos->z - 0.001f);
    VERT(pos->x, pos->y + height, pos->z - 0.001f);
    {
        Color color = { 0x00, 0x00, 0xFF, 0xFF };
        fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
    }
    fn_8003462C(128, 7, 4);
    VERT(pos->x + (lbl_1_bss_3DCDC) * width / 16777216.0f, pos->y, pos->z - 0.002f);
    VERT(pos->x + (lbl_1_bss_3DFF4) * width / 16777216.0f, pos->y, pos->z - 0.002f);
    VERT(pos->x + (lbl_1_bss_3DFF4) * width / 16777216.0f, pos->y + height, pos->z - 0.002f);
    VERT(pos->x + (lbl_1_bss_3DCDC) * width / 16777216.0f, pos->y + height, pos->z - 0.002f);

    entry = (lbl_1_bss_384D8);
    for (i = 0; i < 0x400; i++, entry++) {
        draw = 0;
        if (entry->flags == 0x40000000) {
            Color color = { 0xFF, 0x00, 0x00, 0xFF };
            fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
            draw = 1;
        } else if (entry->flags == 0x50000000) {
            Color color = { 0xFF, 0x7F, 0xFF, 0xFF };
            fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
            draw = 1;
        } else if (entry->flags == 0x20000000) {
            Color color = { 0x7F, 0x00, 0x00, 0xFF };
            fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
            draw = 1;
        } else if (entry->flags == 0x30000000) {
            Color color = { 0x7F, 0x3F, 0x7F, 0xFF };
            fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
            draw = 1;
        } else if (entry->flags == 0x80000000) {
            Color color = { 0xFF, 0xFF, 0x00, 0xFF };
            fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
            draw = 1;
        } else if (entry->flags == 0x04000000) {
            Color color = { 0x7F, 0x7F, 0x7F, 0xFF };
            fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
            draw = 1;
        } else if (entry->flags == 0x14000000) {
            Color color = { 0xFF, 0xFF, 0xFF, 0xFF };
            fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
            draw = 1;
        } else if (entry->flags == 0x48000000) {
            Color color = { 0x4F, 0xFF, 0x4F, 0xFF };
            fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
            draw = 1;
        } else if (entry->flags == 0x58000000) {
            Color color = { 0xAF, 0xFF, 0x4F, 0xFF };
            fn_800371F8(1, FONT_COLOR_BYTES_AT(&color));
            draw = 1;
        }
        if (draw) {
            fn_8003462C(128, 7, 4);
            VERT(pos->x + entry->addr * width / 16777216.0f, pos->y, pos->z - 0.002f);
            VERT(pos->x + width * (entry->addr + entry->size) / 16777216.0f, pos->y, pos->z - 0.002f);
            VERT(pos->x + width * (entry->addr + entry->size) / 16777216.0f, pos->y + height, pos->z - 0.002f);
            VERT(pos->x + entry->addr * width / 16777216.0f, pos->y + height, pos->z - 0.002f);
        }
    }
}
/* fzgx:end fn_1_47330 */

/* fzgx:begin fn_1_479B0 */
void fn_1_479B0(void) {
    fn_1_47EE4(0);
    fn_1_485C8(0);
    lbl_1_data_6CA0.slot[0].handle = -1;
    lbl_1_data_6CA0.slot[1].handle = -1;
    lbl_1_data_6CA0.slot[2].handle = -1;
}
/* fzgx:end fn_1_479B0 */

/* fzgx:begin fn_1_479F0 */
void fn_1_479F0(s16 index) {
    s32 *entry;
    s32 i;

    entry = (s32 *)&lbl_1_data_67F0.unk_0 + index * 20;
    for (i = 0; i < 10; i++, entry += 2) {
        if ((s32)FZGX_BE32_FIELD(entry[0]) != -1) {
            fn_1_48004((s32)FZGX_BE32_FIELD(entry[0]), (s32)FZGX_BE32_FIELD(entry[1]));
        } else {
            return;
        }
    }
}
/* fzgx:end fn_1_479F0 */

/* fzgx:begin fn_1_47A60 */
void fn_1_47A60(s16 index) {
    s32 *entry;
    s32 i;

    entry = (s32 *)&lbl_1_data_67F0.unk_0 + index * 20;
    for (i = 0; i < 10; i++) {
        if ((s32)FZGX_BE32_FIELD(entry[i * 2]) != -1) {
            fn_1_48140((s32)FZGX_BE32_FIELD(entry[i * 2]));
        } else {
            fn_1_4DDC0();
            fn_1_4F724();
            break;
        }
    }
}
/* fzgx:end fn_1_47A60 */

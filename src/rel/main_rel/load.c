#include "types.h"
#include "fzgx_interior.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/load_state.h"
#include "rel/main_rel/bitmap_resource.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "sdk_addresses.h"
#include "dolphin/arq.h"
#include "rel/main_rel/loadfile.h"

typedef struct Fn464BCEntry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn464BCEntry;

/* the archive handle fn_8006A3DC fills (Fn8006A3DCResult), as fn_1_464BC reads it */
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

typedef struct Sig_fn_8006A3DC_Fn8006A3DCHeader {
    u32 magic;
    u32 data_offset;
    u32 unk_8;
    u32 table_offset;
} Sig_fn_8006A3DC_Fn8006A3DCHeader;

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
/* WARNING: compiler-diff device, not original code: retail callers also load r9 = 0, one argument
   past the callee's parameters. */
#ifdef __MWERKS__
extern s32 fn_80006DAC(void *, void *, s32, s32, void *, uptr, s32);
#define FN_80006DAC_PAD , 0
#else
extern s32 fn_80006DAC(void *, void *, s32, s32, void *, uptr);
#define FN_80006DAC_PAD
#endif
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 fn_1_45E98(const char *path, LoadEntry **out);
extern s32 fn_8000700C(const char *path);
extern void DCInvalidateRange(void *, u32);
extern void fn_1_45890(void);
extern void fn_1_D3214(void);
/* Port: a read still pending here may be a DVD read whose callback the platform delivers from
   DVDGetDriveStatus (retail's interrupt did it); the wait loops must give it that chance. */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code */
#define LOAD_WAIT_PUMP()
#else
extern s32 DVDGetDriveStatus(void);
#define LOAD_WAIT_PUMP() DVDGetDriveStatus()
#endif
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
extern u8 lbl_1_bss_3E024[52];
extern char lbl_1_data_1A3AC[5];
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
#ifdef __MWERKS__
extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
#else
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_104 ((u8 *)(fn_1_451E4__fzgx_owner + 0x104))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_110 ((u8 *)(fn_1_451E4__fzgx_owner + 0x110))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_11C ((u8 *)(fn_1_451E4__fzgx_owner + 0x11C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_128 ((u8 *)(fn_1_451E4__fzgx_owner + 0x128))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_26C ((u8 *)(fn_1_451E4__fzgx_owner + 0x26C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_298 ((u8 *)(fn_1_451E4__fzgx_owner + 0x298))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_39C ((u8 *)(fn_1_451E4__fzgx_owner + 0x39C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_3D8 ((u8 *)(fn_1_451E4__fzgx_owner + 0x3D8))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_534 ((u8 *)(fn_1_451E4__fzgx_owner + 0x534))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_64 ((u8 *)(fn_1_451E4__fzgx_owner + 0x64))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_78 ((u8 *)(fn_1_451E4__fzgx_owner + 0x78))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_A0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xA0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_C0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xC0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_EC ((u8 *)(fn_1_451E4__fzgx_owner + 0xEC))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_F8 ((u8 *)(fn_1_451E4__fzgx_owner + 0xF8))
#endif
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
extern void fn_1_464BC(Fn464BCObject *object, u32 index, void *name, u32 size);
extern void OSReport(const char *msg, ...);
extern u32 fn_1_467F4(void);
extern void fn_1_469BC(void);
extern uptr lbl_1_bss_958[2];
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
#include "font_color.h"
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: GXSetTevColor (fn_800371F8) takes its colour by
   value (MWCC passes a pointer to a copy); this unit passes the address of its own copy */
extern u32 fn_800371F8(u32, void *);
#else
extern void fn_800371F8(s32, FontColorRGBA);
#endif
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

/* fzgx:begin fn_1_451E4 */
#ifdef __MWERKS__
/* load.c .bss; MWCC lays these out in reverse order, so the last one is at the base */
static ARQRequest fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_6C;        /* 0x58D4 */
static LoadWork fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C;         /* 0x5874 */
static u32 fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_8;           /* 0x5870 */
static uptr fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_4;               /* 0x586C */
static u32 fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_0;              /* 0x5868 */
static s32 fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40;              /* 0x5864 */
static u8 fn_1_451E4__fzgx_pool_sPad581C[0x48];      /* 0x581C */
static u32 fn_1_451E4__lbl_1_bss_3DCD8__fzgx_offset_0;              /* 0x5818 */
static LoadCommand fn_1_451E4__lbl_1_bss_384D8__fzgx_offset_4000[512]; /* 0x4018 */
static u8 fn_1_451E4__fzgx_pool_sPad10[0x4008];      /* 0x0010 */
static volatile s32 fn_1_451E4__lbl_1_bss_384CC__fzgx_offset_0;  /* 0x000C: cleared by the ARQ callback */
static volatile s32 fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0; /* 0x0008: set by the DVD callbacks */
static s32 fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0;              /* 0x0004 */
static s32 fn_1_451E4__fzgx_obj_lbl_1_bss_384C0; /* 0x0000: queue head */
#define sHead fn_1_451E4__fzgx_obj_lbl_1_bss_384C0

#pragma section code_type ".fzgxpool"
u32 fzgx_bss_order_451E4(void) {
    return (uptr)&fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C + (uptr)&fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_6C + (uptr)&fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_8 + (uptr)&fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_4 + (uptr)&fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_0 + (uptr)&fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 +
           (uptr)fn_1_451E4__fzgx_pool_sPad581C + (uptr)&fn_1_451E4__lbl_1_bss_3DCD8__fzgx_offset_0 + (uptr)fn_1_451E4__lbl_1_bss_384D8__fzgx_offset_4000 + (uptr)fn_1_451E4__fzgx_pool_sPad10 + (uptr)&fn_1_451E4__lbl_1_bss_384CC__fzgx_offset_0 +
           (uptr)&fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 + (uptr)&fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0 + (uptr)&sHead;
}
#pragma section code_type ".text"
#else
#define fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_6C (lbl_1_bss_3DD28.request)
#define fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C (lbl_1_bss_3DD28.work)
#define fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_8 (lbl_1_bss_3DD28.buffer_size)
#define fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_4 (lbl_1_bss_3DD28.buffer)
#define fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 (lbl_1_bss_3DCE4.open_kind)
#define fn_1_451E4__lbl_1_bss_3DCD8__fzgx_offset_0 lbl_1_bss_3DCD8
#define fn_1_451E4__lbl_1_bss_384D8__fzgx_offset_4000 (lbl_1_bss_384D8.commands)
#define fn_1_451E4__lbl_1_bss_384CC__fzgx_offset_0 (*(volatile s32 *)&lbl_1_bss_384CC) /* fzgx-allow: S2 cleared by the ARQ callback */
#define fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 (*(volatile s32 *)&lbl_1_bss_384C8) /* fzgx-allow: S2 set by the DVD callbacks */
#define fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0 (*(s32 *)&lbl_1_bss_384C4)
#define sHead (*(s32 *)&lbl_1_bss_384C0)
#endif

#define HALF ((fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_8 >> 1) & ~31)

/* Port (M-107 #1): the transfer states (7-9, 10) dereference LoadWork.block, which only a start
   (1-6) sets. Retail never reaches them without one; the port's run did, with block NULL (retail
   would read address 8 there, which is mapped, so a latent path cannot be excluded). The guard
   cancels the command instead of faulting and reports the last transitions, to name the path. */
#ifdef __MWERKS__
#define LOAD_TRACE(code, cmd)
#define LOAD_NO_BLOCK_GUARD(cmd)
#else
static u32 sLoadTrace[32][5];
static u32 sLoadTraceCount;

static void load_trace(u32 code, const LoadCommand *cmd) {
    u32 *e = sLoadTrace[sLoadTraceCount++ & 31];

    e[0] = code;
    e[1] = (u32)(cmd - lbl_1_bss_384D8.commands);
    e[2] = cmd->type;
    e[3] = (u32)lbl_1_bss_384C8;
    e[4] = (u32)(uptr)lbl_1_bss_3DD28.work.block;
}

static void load_no_block(const LoadCommand *cmd) {
    u32 i;

    OSReport("load.c: command %d type %d has no block (run %d head %d flags %x index %d remaining %d dvd %d arq %d mode %d)\n",
             (int)(cmd - lbl_1_bss_384D8.commands), (int)cmd->type, (int)lbl_1_bss_384C4, (int)lbl_1_bss_384C0,
             (int)lbl_1_bss_3DD28.work.flags, (int)lbl_1_bss_3DD28.work.index, (int)lbl_1_bss_3DD28.work.remaining,
             (int)lbl_1_bss_384C8, (int)lbl_1_bss_384CC, (int)lbl_1_bss_3DD28.mode);
    for (i = 0; i < 32 && i < sLoadTraceCount; i++) {
        const u32 *e = sLoadTrace[(sLoadTraceCount - 1 - i) & 31];

        OSReport("  -%d: event %d slot %d type %d dvd %d block %x\n", (int)i, (int)e[0], (int)e[1], (int)e[2], (int)e[3], (int)e[4]);
    }
}

#define LOAD_TRACE(code, cmd) load_trace(code, cmd);
#define LOAD_NO_BLOCK_GUARD(cmd)                                           \
    if (fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.block == NULL) {        \
        load_no_block(cmd);                                                \
        (cmd)->type = 14;                                                  \
        break;                                                             \
    }
#endif

void fn_1_451E4(void) {
    LoadCommand *cmd;
    void *file;
    LoadEntry *block;

    if (fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0 == sHead) {
        return;
    }
    cmd = &fn_1_451E4__lbl_1_bss_384D8__fzgx_offset_4000[fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0];
    switch (cmd->type) {
    case 14:
        LOAD_TRACE(5, cmd)
        cmd->type = 0;
        fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0 = fn_1_45E84(fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0);
        break;
    case 12:
        if (fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 > 0) {
            break;
        }
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_4 = cmd->arg0;
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_8 = cmd->arg1;
        fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0 = fn_1_45E84(fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0);
        break;
    case 11:
        if (fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 > 0) {
            break;
        }
        fn_1_451E4__lbl_1_bss_3DCD8__fzgx_offset_0 = cmd->arg0;
        fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0 = fn_1_45E84(fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0);
        break;
    case 13:
        if (fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 > 0) {
            break;
        }
        ((void (*)(void *))cmd->arg0)((void *)cmd->arg1);
        fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0 = fn_1_45E84(fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0);
        break;
    /* commands 1-6 open a file; they share the loader below and differ only in kind */
    case 1: fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 = 0; goto start;
    case 2: fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 = 1; goto start; /* Keep the verified branch to start. */
    case 3: fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 = 2; goto start; /* Keep the verified branch to start. */
    case 4: fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 = 3; goto start; /* Keep the verified branch to start. */
    case 5: fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 = 4; goto start; /* Keep the verified branch to start. */
    case 6: fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 = 5;
    start:
        if (fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 > 0) {
            break;
        }
        memset(&fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C, 0, sizeof(LoadWork));
        file = &fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.file;
        if (!fn_80006C2C(cmd->arg0, file)) {
            OSPanic("load.c", 0x138, "cannot open file\n");
        }
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.flags |= 1;
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.total = fn_80006DE8(file);
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.index = 0;
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.remaining = (fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.total + 31) & ~31;
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.chunk = fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.remaining < HALF ? fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.remaining : HALF;
        block = fn_1_45BF0(fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.total);
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.block = block;
        if (block == NULL) {
            fn_80006CE4(file);
            fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.flags &= ~1;
            LOAD_TRACE(1, cmd)
            fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0 = fn_1_45E84(fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0);
            break;
        }
        block->id = cmd->arg0;
        fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 = 1;
        if (!fn_80006DAC(file, (void *)fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_4, fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.chunk, fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.index * HALF, (void *)fn_1_45BA4, (uptr)fn_1_45BE0 FN_80006DAC_PAD)) {
            OSPanic("load.c", 0x150, "cannot read file\n");
        }
        cmd->type = 7;
        LOAD_TRACE(2, cmd)
        break;
    case 7:
        if (fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 < 0) {
            cmd->type = 14;
            fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 = 0;
            break;
        }
        if (fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 != 0) {
            break;
        }
    case 8:
    transfer:
        LOAD_NO_BLOCK_GUARD(cmd)
        file = (void *)(fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_4 + HALF * (fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.index & 1));
        /* ARAM address of this chunk; ARQPostRequest takes it as an integer */
        block = (LoadEntry *)(uptr)(fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.block->addr + fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.index * HALF);
        fn_1_451E4__lbl_1_bss_384CC__fzgx_offset_0 = 1;
        ARQPostRequest(&fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_6C, 0, 0, 1, (uptr)file, (uptr)block, fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.chunk, (ARQCallback)fn_1_451D4);
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.index++;
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.remaining -= fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.chunk;
        if (fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.remaining == 0) {
            cmd->type = 10;
            break;
        }
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.chunk = fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.remaining < HALF ? fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.remaining : HALF;
        file = (void *)(fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_4 + HALF * (fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.index & 1));
        fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 = 1;
        if (!fn_80006DAC(&fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.file, file, fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.chunk,
                         fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.index * HALF, (void *)fn_1_45BA4, (uptr)fn_1_45BE0 FN_80006DAC_PAD)) {
            OSPanic("load.c", 0x195, "cannot read file\n");
        }
        cmd->type = 9;
    case 9:
        if (fn_1_451E4__lbl_1_bss_384CC__fzgx_offset_0 != 0) {
            break;
        }
        if (fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 < 0) {
            cmd->type = 14;
            fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 = 0;
            break;
        }
        if (fn_1_451E4__lbl_1_bss_384C8__fzgx_offset_0 != 0) {
            break;
        }
        /* both transfers are done: start the next chunk */
        goto transfer;
    case 10:
        if (fn_1_451E4__lbl_1_bss_384CC__fzgx_offset_0 != 0) {
            break;
        }
        LOAD_NO_BLOCK_GUARD(cmd)
        LOAD_TRACE(4, cmd)
        switch (fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40) {
        case 0:
            fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.block->flags = 0x40000000;
            break;
        case 1:
            fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.block->flags = 0x50000000;
            break;
        case 2:
        case 4:
            if (!fn_1_46144(fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.block, 0, fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 == 4)) {
                OSPanic("load.c", 0x1C7, "ARAM archive extend error");
            }
            fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.block->flags = (fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 == 4) ? 0 : 0x4000000;
            break;
        case 3:
        case 5:
            if (!fn_1_46144(fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.block, 1, fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 == 5)) {
                OSPanic("load.c", 0x1D1, "ARAM archive extend error");
            }
            fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.block->flags = (fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 == 5) ? 0 : 0x14000000;
            break;
        }
        fn_80006CE4(&fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.file);
        fn_1_451E4__lbl_1_bss_3DD28__fzgx_offset_C.flags &= ~1;
        fn_1_451E4__lbl_1_bss_3DCE4__fzgx_offset_40 = 0;
        fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0 = fn_1_45E84(fn_1_451E4__lbl_1_bss_384C4__fzgx_offset_0);
        break;
    }
}
#undef sHead
#undef HALF
/* fzgx:end fn_1_451E4 */

/* fzgx:begin fn_1_45730 */
s32 fn_1_45730(const char *path, LoadFile *result) {
    LoadEntry *entry;
    s32 status;
    int i;

    status = fn_1_45E98(path, &entry);
    if (status >= 0) {
        result->kind = 1;
        result->entry = *entry;
        return 1;
    }

    if (status < 0) {
        status = fn_8000700C(path);
    }
    if (status < 0) {
        return 0;
    }

    entry = lbl_1_bss_384D8.entries;
    for (i = 0; i < 0x400; i++) {
        if ((entry->flags & 0x40000000) != 0 &&
            (entry->flags & 0x08000000) == 0 &&
            entry->id == status) {
            result->kind = 1;
            result->entry = *entry;
            return 1;
        }
        entry++;
    }

    result->kind = 0;
    return fn_80006C2C(status, &result->file);
}
/* fzgx:end fn_1_45730 */

/* fzgx:begin fn_1_45850 */
s32 fn_1_45850(LoadFile *file) {
    switch (file->kind) {
    case 1:
        return 1;
    case 0:
    default:
        return fn_80006CE4(&file->file);
    }
}
/* fzgx:end fn_1_45850 */

/* fzgx:begin fn_1_45890 */
// Clear the load-state flag before starting a new load.
void fn_1_45890(void) {
    lbl_1_bss_384D0.busy = 0;
}
/* fzgx:end fn_1_45890 */

/* fzgx:begin fn_1_458A0 */
static inline void set_load_flag(void) {
    lbl_1_bss_384D0.busy = 1;
}

#pragma opt_propagation off
s32 fn_1_458A0(LoadFile *file, void *dest, u32 size, u32 offset) {
    ARQRequest req;
    struct { u32 value; } len;
    struct { u32 value; } lab_t1;
    len.value = size;
    switch (file->kind) {
    case 1:
        set_load_flag();
        lab_t1.value = len.value;
        DCInvalidateRange(dest, lab_t1.value);
        ARQPostRequest(&req, 0, 1, 1, file->entry.addr + offset, (uptr)dest, len.value, (ARQCallback)fn_1_45890);
        while (fn_1_45AD4() != 0) {
            fn_1_D3214();
            LOAD_WAIT_PUMP();
        }
        return len.value;
    default:
        return fn_80006D1C(&file->file, dest, size, offset);
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_458A0 */

/* fzgx:begin fn_1_45964 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u8 fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_384C0;
u8 fn_1_45964__fn_1_45964_lbl_1_bss_384C0__fzgx_offset_1;
u16 fn_1_45964__fn_1_45964_lbl_1_bss_384C0__fzgx_offset_2;
u32 fn_1_45964__fn_1_45964_lbl_1_bss_384C4;
u32 fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_384C8;
u32 fn_1_45964__fn_1_45964_lbl_1_bss_384CC;
u32 fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_384D0;
u8 fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_4;
u8 fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_5;
u16 fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_6;
u32 fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_384D8[5632];
u32 fn_1_45964__fn_1_45964_lbl_1_bss_3DCD8;
u32 fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_3DCDC[2];
u32 fn_1_45964__fn_1_45964_lbl_1_bss_3DCE4[16];
u32 fn_1_45964__fn_1_45964_lbl_1_bss_3DCE4__fzgx_offset_40;
u32 fn_1_45964__fn_1_45964_lbl_1_bss_3DD28[35];
ARQRequest fn_1_45964__fn_1_45964_lbl_1_bss_3DD28__fzgx_offset_8C[16];
u32 fn_1_45964__fn_1_45964_lbl_1_bss_3DD28__fzgx_offset_28C[16];

#pragma section code_type ".fzgxpool"
static void fn_1_45964_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_384C0;
    s = fn_1_45964__fn_1_45964_lbl_1_bss_384C0__fzgx_offset_1;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_384C0__fzgx_offset_2;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_384C4;
    s = *(u8 *)&fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_384C8;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_384CC;
    s = *(u8 *)&fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_384D0;
    s = fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_4;
    s = fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_5;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_6;
    s = *(u8 *)&fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_384D8;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_3DCD8;
    s = *(u8 *)&fn_1_45964__fn_1_45964_fzgx_obj_lbl_1_bss_3DCDC;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_3DCE4;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_3DCE4__fzgx_offset_40;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_3DD28;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_3DD28__fzgx_offset_8C;
    s = *(u8 *)&fn_1_45964__fn_1_45964_lbl_1_bss_3DD28__fzgx_offset_28C;
}
#pragma section code_type ".text"
#else
#define fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_4 (lbl_1_bss_384D0.post)
#define fn_1_45964__fn_1_45964_lbl_1_bss_3DCE4 (lbl_1_bss_3DCE4.pending)
#define fn_1_45964__fn_1_45964_lbl_1_bss_3DD28__fzgx_offset_8C (lbl_1_bss_3DD28.requests)
#endif

#pragma opt_propagation off
s32 fn_1_45964(LoadFile *arg0, void *arg1, u32 arg2, u32 arg3, ARQCallback arg4) {
    u32 i;
    u32 indexBytes;
    u8 n;
    u32 size;
    u32 offset;
    ARQRequest *req;

    i = fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_4;
    n = (i + 1);
    fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_4 = i + 1;
    indexBytes = i << 2;
    req = &fn_1_45964__fn_1_45964_lbl_1_bss_3DD28__fzgx_offset_8C[i];
    *(u32 *)((u8 *)fn_1_45964__fn_1_45964_lbl_1_bss_3DCE4 + indexBytes) = 1;
#ifdef __MWERKS__
    *(u32 *)((u8 *)fn_1_45964__fn_1_45964_lbl_1_bss_3DD28__fzgx_offset_28C + indexBytes) = (uptr)arg4;
#else
    lbl_1_bss_3DD28.callbacks[i] = arg4;
#endif
    offset = arg3;
    fn_1_45964__fn_1_45964_lbl_1_bss_384D0__fzgx_offset_4 = (n > 15) ? 0 : n;
    switch (arg0->kind) {
    case 1:
        size = arg2;
        DCInvalidateRange(arg1, size);
        ARQPostRequest(req, 0, 1, 1, arg0->entry.addr + offset, (uptr)arg1, size, fn_1_45A58);
        return 1;
    default:
        return fn_80006DAC(&arg0->file, arg1, arg2, offset, (void *)fn_1_45A58, (uptr)fn_1_45A58 FN_80006DAC_PAD);
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_45964 */

/* fzgx:begin fn_1_45A58 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_384C0;
u32 fn_1_45A58__fn_1_45A58_lbl_1_bss_384C4;
u32 fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_384C8;
u32 fn_1_45A58__fn_1_45A58_lbl_1_bss_384CC;
u32 fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_384D0;
u8 fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_4;
u8 fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_5;
u16 fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_6;
u32 fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_384D8[5632];
u32 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCD8;
u32 fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_3DCDC[2];
u8 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4;
u8 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4__fzgx_offset_1;
u16 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4__fzgx_offset_2;
u32 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4__fzgx_offset_4[16];
u32 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28[163];
u8 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_28C;
u8 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_28D;
u16 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_28E;
u32 fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_290[15];

#pragma section code_type ".fzgxpool"
static void fn_1_45A58_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_384C0;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_384C4;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_384C8;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_384CC;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_384D0;
    s = fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_4;
    s = fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_5;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_6;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_384D8;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCD8;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_fzgx_obj_lbl_1_bss_3DCDC;
    s = fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4;
    s = fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4__fzgx_offset_1;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4__fzgx_offset_2;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4__fzgx_offset_4;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28;
    s = fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_28C;
    s = fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_28D;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_28E;
    s = *(u8 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_290;
}
#pragma section code_type ".text"
#else
#define fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_5 (lbl_1_bss_384D0.done)
#define fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4 (lbl_1_bss_3DCE4.pending)
#define fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_28C (lbl_1_bss_3DD28.callbacks)
#endif

/* arg0 is passed straight through to the slot's callback (r3 is untouched before bctrl). */
void fn_1_45A58(uptr arg0) {
    ARQCallback f;
    u8 v;
    ((u32 *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_3DCE4)[fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_5] = 0;
    f = ((ARQCallback *)&fn_1_45A58__fn_1_45A58_lbl_1_bss_3DD28__fzgx_offset_28C)[fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_5];
    if (f != 0) {
        f(arg0);
    }
    fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_5++;
    v = fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_5;
    fn_1_45A58__fn_1_45A58_lbl_1_bss_384D0__fzgx_offset_5 = (v > 15) ? 0 : v;
}
/* fzgx:end fn_1_45A58 */

/* fzgx:begin fn_1_45AD4 */
// Reports whether loading is already active or any load slot is occupied.
int fn_1_45AD4(void) {
    s8 i;

    if (lbl_1_bss_384D0.busy != 0) {
        return 1;
    }

    for (i = 0; i < 16; i++) {
        if (lbl_1_bss_3DCE4.pending[i] != 0) {
            return 1;
        }
    }

    return 0;
}
/* fzgx:end fn_1_45AD4 */

/* fzgx:begin fn_1_45B2C */
s32 fn_1_45B2C(LoadFile *file) {
    s32 result;
    switch (file->kind) {
    case 1:
        result = file->entry.size;
        break;
    default:
        result = fn_80006DE8(&file->file);
        break;
    }
    return result;
}
/* fzgx:end fn_1_45B2C */

/* fzgx:begin fn_1_45B68 */
u32 fn_1_45B68(LoadFile *file) {
    switch (file->kind) {
    case 1:
        return file->entry.addr;
    default:
        return (u32)(uptr)fn_80006DFC(&file->file);
    }
}
/* fzgx:end fn_1_45B68 */

/* fzgx:begin fn_1_45BA4 */
void fn_1_45BA4(s32 value) {
    fn_1_D3214();
    lbl_1_bss_384C8 = value & (value >> 31);
}
/* fzgx:end fn_1_45BA4 */

/* fzgx:begin fn_1_45BE0 */
void fn_1_45BE0(void) {
    lbl_1_bss_384C8 = 0;
}
/* fzgx:end fn_1_45BE0 */

/* fzgx:begin fn_1_45BF0 */
#ifdef __MWERKS__
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fn_1_45BF0_fzgx_obj_lbl_1_bss_384C0;
u32 fn_1_45BF0_lbl_1_bss_384C4;
u32 fn_1_45BF0_fzgx_obj_lbl_1_bss_384C8;
u32 fn_1_45BF0_lbl_1_bss_384CC;
u32 fn_1_45BF0_fzgx_obj_lbl_1_bss_384D0[2];
LoadEntry fn_1_45BF0_fzgx_obj_lbl_1_bss_384D8[1408];
u32 fn_1_45BF0_lbl_1_bss_3DCD8;
u32 fn_1_45BF0_fzgx_obj_lbl_1_bss_3DCDC;
u32 fn_1_45BF0__fn_1_45BF0_lbl_1_bss_3DCDC__fzgx_offset_4;
u32 fn_1_45BF0_lbl_1_bss_3DCE4[17];
u32 fn_1_45BF0_lbl_1_bss_3DD28[179];
u32 fn_1_45BF0_fzgx_obj_lbl_1_bss_3DFF4;
u32 fn_1_45BF0__fn_1_45BF0_lbl_1_bss_3DFF4__fzgx_offset_4[2];

#pragma section code_type ".fzgxpool"
static void fn_1_45BF0_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_45BF0_fzgx_obj_lbl_1_bss_384C0;
    s = *(u8 *)&fn_1_45BF0_lbl_1_bss_384C4;
    s = *(u8 *)&fn_1_45BF0_fzgx_obj_lbl_1_bss_384C8;
    s = *(u8 *)&fn_1_45BF0_lbl_1_bss_384CC;
    s = *(u8 *)&fn_1_45BF0_fzgx_obj_lbl_1_bss_384D0;
    s = *(u8 *)&fn_1_45BF0_fzgx_obj_lbl_1_bss_384D8;
    s = *(u8 *)&fn_1_45BF0_lbl_1_bss_3DCD8;
    s = *(u8 *)&fn_1_45BF0_fzgx_obj_lbl_1_bss_3DCDC;
    s = *(u8 *)&fn_1_45BF0__fn_1_45BF0_lbl_1_bss_3DCDC__fzgx_offset_4;
    s = *(u8 *)&fn_1_45BF0_lbl_1_bss_3DCE4;
    s = *(u8 *)&fn_1_45BF0_lbl_1_bss_3DD28;
    s = *(u8 *)&fn_1_45BF0_fzgx_obj_lbl_1_bss_3DFF4;
    s = *(u8 *)&fn_1_45BF0__fn_1_45BF0_lbl_1_bss_3DFF4__fzgx_offset_4;
}
#pragma section code_type ".text"
#else
#define fn_1_45BF0_fzgx_obj_lbl_1_bss_3DFF4 (lbl_1_bss_3DFF4.end)
#define fn_1_45BF0_lbl_1_bss_3DCD8 lbl_1_bss_3DCD8
#define fn_1_45BF0_fzgx_obj_lbl_1_bss_3DCDC (lbl_1_bss_3DCDC.start)
#define fn_1_45BF0__fn_1_45BF0_lbl_1_bss_3DCDC__fzgx_offset_4 (lbl_1_bss_3DCDC.next_slot)
#define fn_1_45BF0_fzgx_obj_lbl_1_bss_384D8 (lbl_1_bss_384D8.entries)
#endif

LoadEntry *fn_1_45BF0(u32 size) {
    s32 wrapped = 0;
    LoadEntry *entry;
    u32 addr;
    
    u32 aligned_size;
    aligned_size = (size + 0x1F) & ~0x1F;

    do {
        if (fn_1_45BF0_fzgx_obj_lbl_1_bss_3DFF4 - fn_1_45BF0_lbl_1_bss_3DCD8 > aligned_size) {
            addr = fn_1_45BF0_lbl_1_bss_3DCD8;
            fn_1_45BF0_lbl_1_bss_3DCD8 = addr + aligned_size;
        } else {
            if (fn_1_45BF0_fzgx_obj_lbl_1_bss_3DFF4 - fn_1_45BF0_fzgx_obj_lbl_1_bss_3DCDC < aligned_size) {
                return NULL;
            }
            addr = fn_1_45BF0_fzgx_obj_lbl_1_bss_3DCDC;
            fn_1_45BF0_lbl_1_bss_3DCD8 = addr + aligned_size;
            if (wrapped != 0) {
                return NULL;
            }
            wrapped = 1;
        }
    } while (((u32)fn_1_45D78(addr, aligned_size, &fn_1_45BF0_lbl_1_bss_3DCD8, 0)) == 0);

    entry = fn_1_45BF0_fzgx_obj_lbl_1_bss_384D8;
    entry += fn_1_45BF0__fn_1_45BF0_lbl_1_bss_3DCDC__fzgx_offset_4;
    fn_1_45BF0__fn_1_45BF0_lbl_1_bss_3DCDC__fzgx_offset_4 = fn_1_45CD8(fn_1_45BF0__fn_1_45BF0_lbl_1_bss_3DCDC__fzgx_offset_4);
    entry->flags = 0x80000000;
    entry->addr = addr;
    entry->size = size;

    return entry;
}
/* fzgx:end fn_1_45BF0 */

/* fzgx:begin fn_1_45CD8 */
int fn_1_45CD8(int index) {
    s32 j;

    for (j = 0; j < 0x400; j++) {
        index++;
        if (lbl_1_bss_384D8.entries[index].flags == 0) {
            return index;
        }
        if (index >= 0x400) {
            index = 0;
        }
    }

    return index;
}
/* fzgx:end fn_1_45CD8 */

/* fzgx:begin fn_1_45D78 */
int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode) {
    u32 limit;
    LoadEntry *entry;
    u32 i;
    u32 total;
    u32 end;

    limit = start + size;
    entry = lbl_1_bss_384D8.entries;
    total = -1;
    for (i = 0; i < 0x400; i++, entry++) {
        if (entry->flags != 0) {
            if (entry->addr < limit) {
                end = entry->addr + entry->size;
                if (end > start) {
                    if (mode == 0 && (entry->flags & 0x10000000) != 0) {
                        if (out_end != 0) {
                            *out_end = end;
                        }
                        return 0;
                    }
                    entry->flags = 0;
                    if (total == (u32)-1) {
                        total = 0;
                    }
                    total += entry->size;
                }
            }
        }
    }
    return total;
}
/* fzgx:end fn_1_45D78 */

/* fzgx:begin fn_1_45E84 */
s32 fn_1_45E84(s32 value) {
    value += 1;
    if (value >= 0x200) {
        value = 0;
    }
    return value;
}
/* fzgx:end fn_1_45E84 */

/* fzgx:begin fn_1_45E98 noprologue */
#include "types.h"

/* Non-owning view of load.c BSS, through its buffer pointer at +0x586c.
 * Individual retail objects retain their definitions and ownership.
 * Compiled with the rest of the file, load.h's declaration is the one in scope. */
#ifndef REL_MAIN_REL_LOAD_H
extern u8 lbl_1_bss_384C0[0x5870];
#endif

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
typedef struct {
    char filename[0x88];
    char message[0x14];
    char path[0x10];
} fn_1_45E98_Data;
#ifdef __MWERKS__
static inline int is_busy(u8 *base) {
    s8 n;
    if (*(s32 *)(base + 0x10) != 0) return 1;
    for (n = 0; n < 16; n++) {
        if (((s32 *)(base + 0x5824))[n] != 0) return 1;
    }
    return 0;
}
#endif

#ifdef __MWERKS__
extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
#else
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_104 ((u8 *)(fn_1_451E4__fzgx_owner + 0x104))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_110 ((u8 *)(fn_1_451E4__fzgx_owner + 0x110))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_11C ((u8 *)(fn_1_451E4__fzgx_owner + 0x11C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_128 ((u8 *)(fn_1_451E4__fzgx_owner + 0x128))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_26C ((u8 *)(fn_1_451E4__fzgx_owner + 0x26C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_298 ((u8 *)(fn_1_451E4__fzgx_owner + 0x298))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_39C ((u8 *)(fn_1_451E4__fzgx_owner + 0x39C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_3D8 ((u8 *)(fn_1_451E4__fzgx_owner + 0x3D8))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_534 ((u8 *)(fn_1_451E4__fzgx_owner + 0x534))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_64 ((u8 *)(fn_1_451E4__fzgx_owner + 0x64))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_78 ((u8 *)(fn_1_451E4__fzgx_owner + 0x78))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_A0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xA0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_C0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xC0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_EC ((u8 *)(fn_1_451E4__fzgx_owner + 0xEC))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_F8 ((u8 *)(fn_1_451E4__fzgx_owner + 0xF8))
#endif
static struct {char view[0x4C]; void *jt[15];} fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_filename = {{0x6C, 0x6F, 0x61, 0x64, 0x2E, 0x63, 0x00, 0x00, 0x63, 0x61, 0x6E, 0x6E, 0x6F, 0x74, 0x20, 0x6F, 0x70, 0x65, 0x6E, 0x20, 0x66, 0x69, 0x6C, 0x65, 0x0A, 0x00, 0x00, 0x00, 0x63, 0x61, 0x6E, 0x6E, 0x6F, 0x74, 0x20, 0x72, 0x65, 0x61, 0x64, 0x20, 0x66, 0x69, 0x6C, 0x65, 0x0A, 0x00, 0x00, 0x00, 0x41, 0x52, 0x41, 0x4D, 0x20, 0x61, 0x72, 0x63, 0x68, 0x69, 0x76, 0x65, 0x20, 0x65, 0x78, 0x74, 0x65, 0x6E, 0x64, 0x20, 0x65, 0x72, 0x72, 0x6F, 0x72, 0x00, 0x00, 0x00}, {(void *)fn_1_451E4__fzgx_offset_534, (void *)fn_1_451E4__fzgx_offset_EC, (void *)fn_1_451E4__fzgx_offset_F8, (void *)fn_1_451E4__fzgx_offset_104, (void *)fn_1_451E4__fzgx_offset_110, (void *)fn_1_451E4__fzgx_offset_11C, (void *)fn_1_451E4__fzgx_offset_128, (void *)fn_1_451E4__fzgx_offset_26C, (void *)fn_1_451E4__fzgx_offset_298, (void *)fn_1_451E4__fzgx_offset_39C, (void *)fn_1_451E4__fzgx_offset_3D8, (void *)fn_1_451E4__fzgx_offset_A0, (void *)fn_1_451E4__fzgx_offset_78, (void *)fn_1_451E4__fzgx_offset_C0, (void *)fn_1_451E4__fzgx_offset_64}}; /* fzgx-allow: A1 measured pool bytes and bindings */
static char fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_message[0x14] = {0x6E, 0x6F, 0x74, 0x20, 0x61, 0x72, 0x63, 0x68, 0x69, 0x76, 0x65, 0x20, 0x66, 0x69, 0x6C, 0x65, 0x00, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static s8 fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_path[0x10] = {0x2F, 0x00, 0x00, 0x00, 0x4E, 0x6F, 0x74, 0x20, 0x41, 0x52, 0x41, 0x4D, 0x20, 0x41, 0x72, 0x63}; /* fzgx-allow: A1 measured pool bytes and bindings */

/* WARNING: compiler-diff device, not original code: the MWCC body reads load.c's .bss as one block
   off lbl_1_bss_384C0 (retail addresses it off one base register); the objects are separate
   elsewhere, so the other compilers name them. */
#ifdef __MWERKS__
s32 fn_1_45E98(const char *path, struct LoadEntry **out) {
    u8 *base;
    s32 n;
    s32 i;
    s32 result;
    fn_1_45E98_ArcHeader *hdr;
    fn_1_45E98_ARQRequest arq;
    char buf[256];
    fn_1_45E98_Entry *tab;
    u32 key;
    fn_1_45E98_Entry *e;
    s32 tmp_call3;

    base = (u8 *)&lbl_1_bss_384C0;

    e = (fn_1_45E98_Entry *)(base + 0x18);
    result = -1;
    for (i = 0; i < 0x400 && result == -1; i++, e++) {
        if ((e->unk_0 & 0x04000000) != 0) {
            while (is_busy(base)) fn_1_D3214();
            *(u32 *)(base + 0x10) = 1;
            DCInvalidateRange((*(void **)(base + 0x586c)), e->unk_C);
            ARQPostRequest((struct ARQRequest *)&arq, 0, 1, 1, e->unk_8, *(uptr *)(base + 0x586c), e->unk_C, (fn_1_45E98_ARQCallback)fn_1_45890);
            while (is_busy(base)) fn_1_D3214();
            hdr = *(fn_1_45E98_ArcHeader **)(base + 0x586c);
{
    fn_1_45E98_ArcHandle res;
            tmp_call3 = fn_8006A3DC(hdr, (struct Fn8006A3DCResult *)&res);
            if (!tmp_call3) {
                OSPanic(fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_filename.view, 0x370, fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_message);
            }
            fn_80006FE0(buf, 0xff);
            strcat(buf, (const char *)fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_path);
            strcat(buf, path);
            result = fn_8006A554(&res, buf);
}
            if (result > 0) {
                key = e->unk_8 + *(u32 *)(*(u8 **)(base + 0x586c) + hdr->data_offset + result * 12 + 4);
                tab = (fn_1_45E98_Entry *)(base + 0x18);
                for (n = 0; n < 0x400; n++, tab++) {
                    if ((tab->unk_0 & 0x48000000) == 0x48000000 && tab->unk_8 == key) {
                        *out = (struct LoadEntry *)tab;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
#else
s32 fn_1_45E98(const char *path, struct LoadEntry **out) {
    s32 n;
    s32 i;
    s32 result;
    fn_1_45E98_ArcHeader *hdr;
    ARQRequest arq;
    char buf[256];
    LoadEntry *tab;
    u32 key;
    LoadEntry *e;
    fn_1_45E98_ArcHandle res;

    e = lbl_1_bss_384D8.entries;
    result = -1;
    for (i = 0; i < 0x400 && result == -1; i++, e++) {
        if ((e->flags & 0x04000000) != 0) {
            while (fn_1_45AD4()) { fn_1_D3214(); LOAD_WAIT_PUMP(); }
            lbl_1_bss_384D0.busy = 1;
            DCInvalidateRange((void *)lbl_1_bss_3DD28.buffer, e->size);
            ARQPostRequest(&arq, 0, 1, 1, e->addr, lbl_1_bss_3DD28.buffer, e->size, (ARQCallback)fn_1_45890);
            while (fn_1_45AD4()) { fn_1_D3214(); LOAD_WAIT_PUMP(); }
            hdr = (fn_1_45E98_ArcHeader *)lbl_1_bss_3DD28.buffer;
            if (!fn_8006A3DC(hdr, (struct Fn8006A3DCResult *)&res)) {
                OSPanic(fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_filename.view, 0x370, fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_message);
            }
            fn_80006FE0(buf, 0xff);
            strcat(buf, (const char *)fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_path);
            strcat(buf, path);
            result = fn_8006A554(&res, buf);
            if (result > 0) {
                key = e->addr + *(u32 *)((u8 *)lbl_1_bss_3DD28.buffer + hdr->data_offset + result * 12 + 4);
                tab = lbl_1_bss_384D8.entries;
                for (n = 0; n < 0x400; n++, tab++) {
                    if ((tab->flags & 0x48000000) == 0x48000000 && tab->addr == key) {
                        *out = tab;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
#endif
#ifndef __MWERKS__
/* the strings of the static pool view above, under the retail name other blocks use */
char fn_1_45E98__lbl_1_data_6730[0x4C] __asm__("lbl_1_data_6730") =
    "load.c\0\0cannot open file\n\0\0\0cannot read file\n\0\0\0ARAM archive extend error\0\0";
#endif
/* fzgx:end fn_1_45E98 */

/* fzgx:begin fn_1_46144 */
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

#ifdef __MWERKS__
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384C0;
u8 fn_1_46144_fzgx_pool_lbl_1_bss_384C0_gap_384C4[12];
s32 fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D0;                /* +0x10 busy */
u32 fn_1_46144__fn_1_46144_lbl_1_bss_384D0__fzgx_offset_4;
LoadEntry fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D8[0x400];    /* +0x18 slot table */
u8 fn_1_46144_fzgx_pool_fzgx_obj_lbl_1_bss_384D8_fill_4000[0x5820 - 0x4018];
s32 fn_1_46144__fn_1_46144_lbl_1_bss_3DCDC__fzgx_offset_4;                /* +0x5820 next free slot */
s32 fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_3DCE4[16];            /* +0x5824 pending requests */
u32 fn_1_46144_fzgx_pool_fzgx_obj_lbl_1_bss_3DD24[2];
u8 *fn_1_46144__fn_1_46144_lbl_1_bss_3DD28__fzgx_offset_4;                /* +0x586c work buffer */

#pragma section code_type ".fzgxpool"
static void fn_1_46144_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384C0;
    s = *(u8 *)&fn_1_46144_fzgx_pool_lbl_1_bss_384C0_gap_384C4;
    s = *(u8 *)&fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D0;
    s = *(u8 *)&fn_1_46144__fn_1_46144_lbl_1_bss_384D0__fzgx_offset_4;
    s = *(u8 *)&fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D8;
    s = *(u8 *)&fn_1_46144_fzgx_pool_fzgx_obj_lbl_1_bss_384D8_fill_4000;
    s = *(u8 *)&fn_1_46144__fn_1_46144_lbl_1_bss_3DCDC__fzgx_offset_4;
    s = *(u8 *)&fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_3DCE4;
    s = *(u8 *)&fn_1_46144_fzgx_pool_fzgx_obj_lbl_1_bss_3DD24;
    s = *(u8 *)&fn_1_46144__fn_1_46144_lbl_1_bss_3DD28__fzgx_offset_4;
}
#pragma section code_type ".text"
#else
#define fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D0 (lbl_1_bss_384D0.busy)
#define fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D8 (lbl_1_bss_384D8.entries)
#define fn_1_46144__fn_1_46144_lbl_1_bss_3DCDC__fzgx_offset_4 (lbl_1_bss_3DCDC.next_slot)
#define fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_3DCE4 (lbl_1_bss_3DCE4.pending)
#define fn_1_46144__fn_1_46144_lbl_1_bss_3DD28__fzgx_offset_4 ((u8 *)lbl_1_bss_3DD28.buffer)
#endif

static inline int fn_1_46144_busy(void) {
    s8 i;
    s32 *pending;
    if (fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D0 != 0) {
        return 1;
    }
    pending = fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_3DCE4;
    for (i = 0; i < 16; i++) {
        if (pending[i] != 0) {
            return 1;
        }
    }
    return 0;
}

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
    fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D0 = 1;
    DCInvalidateRange(fn_1_46144__fn_1_46144_lbl_1_bss_3DD28__fzgx_offset_4, 0x20);
    ARQPostRequest(&request, 0, 1, 1, aram, (uptr)fn_1_46144__fn_1_46144_lbl_1_bss_3DD28__fzgx_offset_4, 0x20, (ARQCallback)fn_1_45890);
    while (fn_1_46144_busy()) {
        fn_1_D3214();
        LOAD_WAIT_PUMP();
    }
    header = (fn_1_46144_ArcHeader *)fn_1_46144__fn_1_46144_lbl_1_bss_3DD28__fzgx_offset_4;
    size = (header->size + 0x1f) & ~0x1f;
    offset = header->offset;
    archive->size = size + offset;
    fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D0 = 1;
    DCInvalidateRange(fn_1_46144__fn_1_46144_lbl_1_bss_3DD28__fzgx_offset_4 + offset, size);
    ARQPostRequest(&request, 0, 1, 1, aram + offset, (uptr)(fn_1_46144__fn_1_46144_lbl_1_bss_3DD28__fzgx_offset_4 + offset), size, (ARQCallback)fn_1_45890);
    while (fn_1_46144_busy()) {
        fn_1_D3214();
        LOAD_WAIT_PUMP();
    }
    if (fn_8006A3DC(header, &result) == 0) {
        OSReport((const char *)lbl_1_data_67D0);
        return 0;
    }
    entry = (fn_1_46144_ArcEntry *)(fn_1_46144__fn_1_46144_lbl_1_bss_3DD28__fzgx_offset_4 + offset);
    count = entry->size;
    for (i = 0; i < count; i++, entry++) {
        if (entry->unk_0 == 0) {
            slotAddr = entry->offset;
            slotSize = entry->size;
            slot = &fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D8[fn_1_46144__fn_1_46144_lbl_1_bss_3DCDC__fzgx_offset_4];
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
            next = fn_1_46144__fn_1_46144_lbl_1_bss_3DCDC__fzgx_offset_4;
            for (k = 0; k < 0x400; k++) {
                next++;
                if (fn_1_46144__fn_1_46144_fzgx_obj_lbl_1_bss_384D8[next].flags == 0) {
                    break;
                }
                if (next >= 0x400) {
                    next = 0;
                }
            }
            fn_1_46144__fn_1_46144_lbl_1_bss_3DCDC__fzgx_offset_4 = next;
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
    result = ((void *)fn_1_4630(lbl_801A6410, size, (const char *)((*(u8 (*)[76])&lbl_1_data_6730)), 0x3f4));
    value = entry->unk_00;
    strcpy( (char *)(void *)(arg2), (const char *)(void *)(object->unk_10 + (value & 0x00ffffff)));

    while (entry > base) {
        value = entry->unk_00;
        flag = (value & 0xff000000) != 0;
        if (flag != 0) {
            strcpy( (char *)(void *)(result), (const char *)(void *)(object->unk_10 + (value & 0x00ffffff)));
            strcat( (char *)(void *)(result), (const char *)(void *)(&lbl_1_data_67CC));
            strcat( (char *)(void *)(result), (const char *)(void *)(arg2));
            strcpy( (char *)(void *)(arg2), (const char *)(void *)(result));
            entry = &base[entry->unk_04];
        } else {
            entry--;
        }
    }

    fn_1_46B4(lbl_801A6410, (void *)(result), (const char *)(u8 *)((*(u8 (*)[76])&lbl_1_data_6730)), 0x402);
}
/* fzgx:end fn_1_464BC */

/* fzgx:begin fn_1_465D0 */
// Queues a completed load operation in the circular load queue.
/* WARNING: compiler-diff device, not original code: the MWCC body reads load.c's .bss as one block
   off lbl_1_bss_384C0 (retail addresses it off one base register); the objects are separate
   elsewhere, so the other compilers name them. */
#ifdef __MWERKS__
s32 fn_1_465D0(char *path, s32 arg1) {
    s32 *base = (s32 *)&lbl_1_bss_384C0;
    s32 result;
    s32 index;
    s32 *entry;
    s32 next;

    if (base[0x161A] != 0) {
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

    if (base[0] == base[1]) {
        fn_1_3BDC(2);
    }

    index = base[0];
    next = index + 1;
    if (next >= 0x200) {
        next = 0;
    }

    if (base[1] == next) {
        return -1;
    }

    entry = base + 0x1006;
    entry += index * 3;
    base[0] = next;
    entry[0] = arg1;
    entry[1] = result;
    return index;
}
#else
s32 fn_1_465D0(char *path, s32 arg1) {
    s32 result;
    s32 index;
    LoadCommand *entry;
    s32 next;

    if (lbl_1_bss_3DD28.mode != 0) {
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

    if (lbl_1_bss_384C0 == lbl_1_bss_384C4) {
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

    entry = &lbl_1_bss_384D8.commands[index];
    lbl_1_bss_384C0 = next;
    entry->type = arg1;
    entry->arg0 = result;
    return index;
}
#endif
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
    for (i.value = 0, tab.value = lbl_1_bss_384D8.entries;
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
extern BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback);

#ifdef __MWERKS__
/* the head of LoadWork the function reads: its file's kind and DVD command block */
typedef struct {
    u32 flags;
    struct {
        u32 kind;
        struct {
            DVDCommandBlock cb;
        } info;
    } file;
} fn_1_46838_queue;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fn_1_46838_fzgx_obj_lbl_1_bss_384C0;
u32 fn_1_46838_fzgx_obj_lbl_1_bss_384C4;
u32 fn_1_46838_fzgx_obj_lbl_1_bss_384C8;
u32 fn_1_46838_fzgx_obj_lbl_1_bss_384CC;
u32 fn_1_46838_fzgx_obj_lbl_1_bss_384D0[2];
LoadEntry fn_1_46838_fzgx_obj_lbl_1_bss_384D8[0x400];
LoadCommand fn_1_464BC__fn_1_46838_lbl_1_bss_384D8__fzgx_offset_4000[0x200];
u32 fn_1_46838_fzgx_obj_lbl_1_bss_3DCD8;
u32 fn_1_46838_fzgx_obj_lbl_1_bss_3DCDC[2];
u32 fn_1_46838_fzgx_obj_lbl_1_bss_3DCE4[17];
u32 fn_1_46838_fzgx_obj_lbl_1_bss_3DD28[3];
fn_1_46838_queue fn_1_464BC__fn_1_46838_lbl_1_bss_3DD28__fzgx_offset_C;
u32 fn_1_464BC__fn_1_46838_lbl_1_bss_3DD28__fzgx_offset_44[162];

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_46838_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_46838_fzgx_obj_lbl_1_bss_384C0;
    s = fn_1_46838_fzgx_obj_lbl_1_bss_384C4;
    s = fn_1_46838_fzgx_obj_lbl_1_bss_384C8;
    s = fn_1_46838_fzgx_obj_lbl_1_bss_384CC;
    s = fn_1_46838_fzgx_obj_lbl_1_bss_384D0[0];
    s = fn_1_46838_fzgx_obj_lbl_1_bss_384D8[0].flags;
    s = fn_1_464BC__fn_1_46838_lbl_1_bss_384D8__fzgx_offset_4000[0].type;
    s = fn_1_46838_fzgx_obj_lbl_1_bss_3DCD8;
    s = fn_1_46838_fzgx_obj_lbl_1_bss_3DCDC[0];
    s = fn_1_46838_fzgx_obj_lbl_1_bss_3DCE4[0];
    s = fn_1_46838_fzgx_obj_lbl_1_bss_3DD28[0];
    s = fn_1_464BC__fn_1_46838_lbl_1_bss_3DD28__fzgx_offset_C.file.kind;
    s = fn_1_464BC__fn_1_46838_lbl_1_bss_3DD28__fzgx_offset_44[0];
}
#pragma section code_type ".text"
#else
#define fn_1_464BC__fn_1_46838_lbl_1_bss_384D8__fzgx_offset_4000 (lbl_1_bss_384D8.commands)
#define fn_1_46838_fzgx_obj_lbl_1_bss_384D8 (lbl_1_bss_384D8.entries)
#define fn_1_464BC__fn_1_46838_lbl_1_bss_3DD28__fzgx_offset_C (lbl_1_bss_3DD28.work)
#define fn_1_46838_fzgx_obj_lbl_1_bss_3DCD8 lbl_1_bss_3DCD8
#endif

s32 fn_1_46838(u32 arg0) {
    u32 *fzgx_value;
    LoadCommand *state = fn_1_464BC__fn_1_46838_lbl_1_bss_384D8__fzgx_offset_4000;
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
        entry = fn_1_46838_fzgx_obj_lbl_1_bss_384D8;
        if (fn_1_464BC__fn_1_46838_lbl_1_bss_3DD28__fzgx_offset_C.file.kind == 0) {
            DVDCancelAsync(&fn_1_464BC__fn_1_46838_lbl_1_bss_3DD28__fzgx_offset_C.file.info.cb, NULL);
        }
        for (i = 0; i < 0x400; i++, entry++) {
            if (entry->flags != 0 && entry->id == (s32)state->arg0) {
                fzgx_value = &entry->flags;
                *fzgx_value = 0;
                fn_1_46838_fzgx_obj_lbl_1_bss_3DCD8 = entry->addr;
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}
/* fzgx:end fn_1_46838 */

/* fzgx:begin fn_1_469BC noprologue */
#include "types.h"

#ifndef REL_MAIN_REL_LOAD_H
extern u32 lbl_1_bss_384C0[];
#endif

// Clears invalid entries in the load table and mirrors its first value.
/* WARNING: compiler-diff device, not original code: the MWCC body reads load.c's .bss as one block
   off lbl_1_bss_384C0 (retail addresses it off one base register); the objects are separate
   elsewhere, so the other compilers name them. */
#ifdef __MWERKS__
void fn_1_469BC(void) {
    u32 *base;
    u32 *entry;
    int i;

    base = (u32 *)&lbl_1_bss_384C0;
    entry = base + 6;
    for (i = 0; i < 0x400;) {
        if (entry[0] == ((u32)1 << 31)) {
            entry[0] = 0;
            base[0x1606] = entry[2];
        }
        i++;
        entry += 4;
    }
    base[1] = base[0];
}
#else
void fn_1_469BC(void) {
    LoadEntry *entry;
    int i;

    entry = lbl_1_bss_384D8.entries;
    for (i = 0; i < 0x400;) {
        if (entry->flags == ((u32)1 << 31)) {
            entry->flags = 0;
            lbl_1_bss_3DCD8 = entry->addr;
        }
        i++;
        entry++;
    }
    lbl_1_bss_384C4 = lbl_1_bss_384C0;
}
#endif
/* fzgx:end fn_1_469BC */

/* fzgx:begin fn_1_46A60 */
void fn_1_46A60(void) {
    fn_1_46A8C(lbl_1_bss_3DCDC.start);
}
/* fzgx:end fn_1_46A60 */

/* fzgx:begin fn_1_46A8C */
/* WARNING: compiler-diff device, not original code: the MWCC body reads load.c's .bss as one block
   off lbl_1_bss_384C0 (retail addresses it off one base register); the objects are separate
   elsewhere, so the other compilers name them. */
#ifdef __MWERKS__
typedef struct {
    u32 type;
    u32 value;
    u32 unk_8;
} Entry;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 unk_8[0x4010];
    Entry entries[0x200];
} State;


u32 fn_1_46A8C(u32 value) {
    State *base;
    s32 next;
    s32 current;
    u32 initial;
    u32 arg;
    Entry *entry;

    base = (State *)&lbl_1_bss_384C0;
    arg = value;
    initial = base->unk_0;
    next = initial + 1;
    current = initial;
    if (next >= 0x200) {
        next = 0;
    }

    if ((s32)base->unk_4 == next) {
        return -1;
    }

    if (arg < fn_1_46EC8() || arg > fn_1_46ED8()) {
        arg = fn_1_46EC8();
    }

    entry = base->entries;
    entry += base->unk_0;
    base->unk_0 = next;
    entry->type = 0xb;
    entry->value = arg;

    return current;
}
#else
u32 fn_1_46A8C(u32 value) {
    s32 next;
    s32 current;
    u32 initial;
    u32 arg;
    LoadCommand *entry;

    arg = value;
    initial = lbl_1_bss_384C0;
    next = initial + 1;
    current = initial;
    if (next >= 0x200) {
        next = 0;
    }

    if ((s32)lbl_1_bss_384C4 == next) {
        return -1;
    }

    if (arg < fn_1_46EC8() || arg > fn_1_46ED8()) {
        arg = fn_1_46EC8();
    }

    entry = &lbl_1_bss_384D8.commands[lbl_1_bss_384C0];
    lbl_1_bss_384C0 = next;
    entry->type = 0xb;
    entry->arg0 = arg;

    return current;
}
#endif
/* fzgx:end fn_1_46A8C */

/* fzgx:begin fn_1_46B44 */
#ifdef __MWERKS__
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fn_1_46B44_fzgx_obj_lbl_1_bss_384C0;
u32 fn_1_46B44_lbl_1_bss_384C4;
u32 fn_1_46B44_fzgx_obj_lbl_1_bss_384C8;
u32 fn_1_46B44_lbl_1_bss_384CC;
u32 fn_1_46B44_fzgx_obj_lbl_1_bss_384D0[2];
u32 fn_1_46A60__fn_1_46B44_lbl_1_bss_384D8__fzgx_offset_0[4096];
LoadCommand fn_1_46B44_lbl_1_bss_384D8__fzgx_offset_4000[0x200];

#pragma section code_type ".fzgxpool"
static void fn_1_46B44_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_46B44_fzgx_obj_lbl_1_bss_384C0;
    s = *(u8 *)&fn_1_46B44_lbl_1_bss_384C4;
    s = *(u8 *)&fn_1_46B44_fzgx_obj_lbl_1_bss_384C8;
    s = *(u8 *)&fn_1_46B44_lbl_1_bss_384CC;
    s = *(u8 *)&fn_1_46B44_fzgx_obj_lbl_1_bss_384D0;
    s = *(u8 *)&fn_1_46A60__fn_1_46B44_lbl_1_bss_384D8__fzgx_offset_0;
    s = *(u8 *)&fn_1_46B44_lbl_1_bss_384D8__fzgx_offset_4000;
}
#pragma section code_type ".text"
#else
#define fn_1_46B44_fzgx_obj_lbl_1_bss_384C0 lbl_1_bss_384C0
#define fn_1_46B44_lbl_1_bss_384C4 lbl_1_bss_384C4
#define fn_1_46B44_lbl_1_bss_384D8__fzgx_offset_4000 (lbl_1_bss_384D8.commands)
#endif

s32 fn_1_46B44(void (*callback)(void *), void *arg) {
    u32 v0;
    s32 v1;
    LoadCommand *v2;
    s32 current;

    
    v0 = fn_1_46B44_fzgx_obj_lbl_1_bss_384C0;
    v1 = v0 + 1;
    current = v0;
    if (v1 >= 512) {
        v1 = 0;
    }
    if ((s32)fn_1_46B44_lbl_1_bss_384C4 == v1) {
        return -1;
    }
    v2 = fn_1_46B44_lbl_1_bss_384D8__fzgx_offset_4000;
    {
        u32 type = 13;
        fn_1_46B44_fzgx_obj_lbl_1_bss_384C0 = v1;
        v2 += v0;
        v2->type = type;
    }
    v2->arg0 = (uptr)callback;
    v2->arg1 = (uptr)arg;
    return current;
}
/* fzgx:end fn_1_46B44 */

/* fzgx:begin fn_1_46BA0 */
#ifdef __MWERKS__
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fn_1_46BA0__fn_1_46BA0_fzgx_obj_lbl_1_bss_384C0;
u32 fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384C4;
u32 fn_1_46BA0__fn_1_46BA0_fzgx_obj_lbl_1_bss_384C8;
u32 fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384CC;
u32 fn_1_46BA0__fn_1_46BA0_fzgx_obj_lbl_1_bss_384D0[2];
u32 fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_0[4096];
u8 fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4000;
u8 fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4001;
u16 fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4002;
u32 fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4004[1535];

#pragma section code_type ".fzgxpool"
static void fn_1_46BA0_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_46BA0__fn_1_46BA0_fzgx_obj_lbl_1_bss_384C0;
    s = *(u8 *)&fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384C4;
    s = *(u8 *)&fn_1_46BA0__fn_1_46BA0_fzgx_obj_lbl_1_bss_384C8;
    s = *(u8 *)&fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384CC;
    s = *(u8 *)&fn_1_46BA0__fn_1_46BA0_fzgx_obj_lbl_1_bss_384D0;
    s = *(u8 *)&fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_0;
    s = fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4000;
    s = fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4001;
    s = *(u8 *)&fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4002;
    s = *(u8 *)&fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4004;
}
#pragma section code_type ".text"
#else
#define fn_1_46BA0__fn_1_46BA0_fzgx_obj_lbl_1_bss_384C0 lbl_1_bss_384C0
#define fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384C4 lbl_1_bss_384C4
#define fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4000 (*(u8 *)lbl_1_bss_384D8.commands)
#endif

s32 fn_1_46BA0(void *buffer, u32 size) {
    u32 index;
    s32 next;
    LoadCommand *entry;
    s32 current;

    index = fn_1_46BA0__fn_1_46BA0_fzgx_obj_lbl_1_bss_384C0;
    next = index + 1;
    current = index;
    if (next >= 512) {
        next = 0;
    }
    if ((s32)fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384C4 == next) {
        return -1;
    }
    entry = (LoadCommand *)&fn_1_46BA0__fn_1_46BA0_lbl_1_bss_384D8__fzgx_offset_4000 + index;
    fn_1_46BA0__fn_1_46BA0_fzgx_obj_lbl_1_bss_384C0 = next;
    entry->type = 12;
    entry->arg0 = (uptr)buffer;
    entry->arg1 = size;
    return current;
}
/* fzgx:end fn_1_46BA0 */

/* fzgx:begin fn_1_46BFC */
#ifdef __MWERKS__
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fn_1_46BFC_fzgx_obj_lbl_1_bss_384C0;
u32 fn_1_46BFC_lbl_1_bss_384C4;
u32 fn_1_46BFC_fzgx_obj_lbl_1_bss_384C8;
u32 fn_1_46BFC_lbl_1_bss_384CC;
u32 fn_1_46BFC_fzgx_obj_lbl_1_bss_384D0[2];
u32 fn_1_46BFC__fn_1_46BFC_lbl_1_bss_384D8__fzgx_offset_0[4096];
LoadCommand fn_1_46BFC__fn_1_46BFC_lbl_1_bss_384D8__fzgx_offset_4000[0x200];

#pragma section code_type ".fzgxpool"
static void fn_1_46BFC_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_46BFC_fzgx_obj_lbl_1_bss_384C0;
    s = *(u8 *)&fn_1_46BFC_lbl_1_bss_384C4;
    s = *(u8 *)&fn_1_46BFC_fzgx_obj_lbl_1_bss_384C8;
    s = *(u8 *)&fn_1_46BFC_lbl_1_bss_384CC;
    s = *(u8 *)&fn_1_46BFC_fzgx_obj_lbl_1_bss_384D0;
    s = *(u8 *)&fn_1_46BFC__fn_1_46BFC_lbl_1_bss_384D8__fzgx_offset_0;
    s = *(u8 *)&fn_1_46BFC__fn_1_46BFC_lbl_1_bss_384D8__fzgx_offset_4000;
}
#pragma section code_type ".text"
#else
#define fn_1_46BFC_fzgx_obj_lbl_1_bss_384C0 lbl_1_bss_384C0
#define fn_1_46BFC_lbl_1_bss_384C4 lbl_1_bss_384C4
#define fn_1_46BFC__fn_1_46BFC_lbl_1_bss_384D8__fzgx_offset_4000 (lbl_1_bss_384D8.commands)
#endif

s32 fn_1_46BFC(void) {
    LoadCommand *entry;
    uptr value;
    s32 current;
    s32 next;

    
    value = lbl_1_bss_958[0];
    current = fn_1_46BFC_fzgx_obj_lbl_1_bss_384C0;
    next = current + 1;
    if (next >= 0x200) {
        next = 0;
    }
    if ((s32)fn_1_46BFC_lbl_1_bss_384C4 == next) {
        return -1;
    }
    entry = fn_1_46BFC__fn_1_46BFC_lbl_1_bss_384D8__fzgx_offset_4000;
    entry += current;
    fn_1_46BFC_fzgx_obj_lbl_1_bss_384C0 = next;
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

/* fzgx:begin fn_1_46C70 */
s32 fn_1_46C70(const char *path) {
    s32 value;
    s32 i;
    LoadEntry *entry;

    value = fn_8000700C(path);
    if (value == -1) {
        return -1;
    }

    entry = lbl_1_bss_384D8.entries;
    for (i = 0; i < 0x400; ) {
        if (entry->flags != 0 && entry->id == value) {
            return entry->addr;
        }
        i++;
        entry++;
    }
    return -1;
}
/* fzgx:end fn_1_46C70 */

/* fzgx:begin fn_1_46DC4 */
s32 fn_1_46DC4(const char *path) {
    LoadEntry *entry;
    s32 count;
    s32 i;
    s32 value;

    count = 0;
    value = fn_8000700C(path);
    entry = lbl_1_bss_384D8.entries;
    for (i = 0; i < 1024; i++, entry++) {
        if ((entry->flags & 0x10000000) != 0 &&
            entry->id == value) {
            entry->flags &= ~0x10000000;
            count++;
        }
    }
    return count;
}
/* fzgx:end fn_1_46DC4 */

/* fzgx:begin fn_1_46EA8 */
void fn_1_46EA8(u32 value) {
    lbl_1_bss_3DD28.mode = value;
}
/* fzgx:end fn_1_46EA8 */

/* fzgx:begin fn_1_46EB4 */
void fn_1_46EB4(u32 value, u32 value2) {
    lbl_1_bss_3DCDC.start = value;
    lbl_1_bss_3DFF4.end = value2;
}
/* fzgx:end fn_1_46EB4 */

/* fzgx:begin fn_1_46EC8 */
// Returns the current load-state value.
u32 fn_1_46EC8(void) {
    return lbl_1_bss_3DCDC.start;
}
/* fzgx:end fn_1_46EC8 */

/* fzgx:begin fn_1_46ED8 */
u32 fn_1_46ED8(void) {
    return lbl_1_bss_3DFF4.end;
}
/* fzgx:end fn_1_46ED8 */

/* fzgx:begin fn_1_46EE8 */
#ifdef __MWERKS__
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
s32 fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384C0;
s32 fn_1_46EE8__fn_1_46EE8_lbl_1_bss_384C4;
u8 fn_1_46EE8_fzgx_pool_gap_384C8[0x10];
LoadEntry fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384D8[0x400];
u8 fn_1_46EE8_fzgx_pool_gap_3C4D8[0x1800];
u32 fn_1_46EE8__fn_1_46EE8_lbl_1_bss_3DCD8;
u32 fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_3DCDC;
s32 fn_1_46EE8__fn_1_46EE8_lbl_1_bss_3DCDC__fzgx_offset_4;

#pragma section code_type ".fzgxpool"
static void fn_1_46EE8_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384C0;
    s = *(u8 *)&fn_1_46EE8__fn_1_46EE8_lbl_1_bss_384C4;
    s = *(u8 *)&fn_1_46EE8_fzgx_pool_gap_384C8;
    s = *(u8 *)&fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384D8;
    s = *(u8 *)&fn_1_46EE8_fzgx_pool_gap_3C4D8;
    s = *(u8 *)&fn_1_46EE8__fn_1_46EE8_lbl_1_bss_3DCD8;
    s = *(u8 *)&fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_3DCDC;
    s = *(u8 *)&fn_1_46EE8__fn_1_46EE8_lbl_1_bss_3DCDC__fzgx_offset_4;
}
#pragma section code_type ".text"
#else
#define fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384C0 (*(s32 *)&lbl_1_bss_384C0)
#define fn_1_46EE8__fn_1_46EE8_lbl_1_bss_384C4 (*(s32 *)&lbl_1_bss_384C4)
#define fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384D8 (lbl_1_bss_384D8.entries)
#define fn_1_46EE8__fn_1_46EE8_lbl_1_bss_3DCD8 lbl_1_bss_3DCD8
#define fn_1_46EE8__fn_1_46EE8_lbl_1_bss_3DCDC__fzgx_offset_4 (lbl_1_bss_3DCDC.next_slot)
#endif

/* a helper: inlined, it gives retail's register for the stored zero in this loop */
static inline void clear_flagged_slots(void) {
    LoadEntry *slot;
    s32 i;

    slot = fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, slot++) {
        if (slot->flags == 0x80000000) {
            slot->flags = 0;
            fn_1_46EE8__fn_1_46EE8_lbl_1_bss_3DCD8 = slot->addr;
        }
    }
}

/* Called from fn_1_36330. While the load queue has entries not done (0x384C0 queued, 0x384C4 done), clears the
 * slots flagged 0x80000000, keeping the last one's word +8 in 0x3DCD8, then marks the queue done; then clears
 * every slot without 0x10000000 (set for locked slots in fn_1_46144) and lowers the next free slot (0x3DCDC+4). */
void fn_1_46EE8(void) {
    LoadEntry *slot;
    s32 i;

    fn_8000659C();
    if (fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384C0 != fn_1_46EE8__fn_1_46EE8_lbl_1_bss_384C4) {
        clear_flagged_slots();
        fn_1_46EE8__fn_1_46EE8_lbl_1_bss_384C4 = fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384C0;
    }
    slot = fn_1_46EE8__fn_1_46EE8_fzgx_obj_lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, slot++) {
        if (!(slot->flags & 0x10000000)) {
            slot->flags = 0;
            if (i < fn_1_46EE8__fn_1_46EE8_lbl_1_bss_3DCDC__fzgx_offset_4) {
                fn_1_46EE8__fn_1_46EE8_lbl_1_bss_3DCDC__fzgx_offset_4 = i;
            }
        }
    }
}
/* fzgx:end fn_1_46EE8 */

/* fzgx:begin fn_1_4706C */
#ifdef __MWERKS__
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
s32 fn_1_4706C_fzgx_obj_lbl_1_bss_384C0;
s32 fn_1_4706C_fzgx_obj_lbl_1_bss_384C4;
u32 fn_1_4706C_fzgx_obj_lbl_1_bss_384C8;
u32 fn_1_4706C_fzgx_obj_lbl_1_bss_384CC;
u32 fn_1_4706C_fzgx_obj_lbl_1_bss_384D0[2];
LoadEntry fn_1_4706C_fzgx_obj_lbl_1_bss_384D8[0x400];
u32 fn_1_4706C__fn_1_4706C_lbl_1_bss_384D8__fzgx_offset_4000[1536];
u32 fn_1_4706C_fzgx_obj_lbl_1_bss_3DCD8;
u32 fn_1_4706C_fzgx_obj_lbl_1_bss_3DCDC;
u32 fn_1_4706C__fn_1_4706C_lbl_1_bss_3DCDC__fzgx_offset_4;
u32 fn_1_4706C_fzgx_obj_lbl_1_bss_3DCE4[17];
u32 fn_1_4706C_fzgx_obj_lbl_1_bss_3DD28[3];
u32 fn_1_4706C__fn_1_4706C_lbl_1_bss_3DD28__fzgx_offset_C[176];

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_4706C_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_4706C_fzgx_obj_lbl_1_bss_384C0;
    s = fn_1_4706C_fzgx_obj_lbl_1_bss_384C4;
    s = fn_1_4706C_fzgx_obj_lbl_1_bss_384C8;
    s = fn_1_4706C_fzgx_obj_lbl_1_bss_384CC;
    s = (*((0) + fn_1_4706C_fzgx_obj_lbl_1_bss_384D0));
    s = fn_1_4706C_fzgx_obj_lbl_1_bss_384D8[0].flags;
    s = fn_1_4706C__fn_1_4706C_lbl_1_bss_384D8__fzgx_offset_4000[0];
    s = fn_1_4706C_fzgx_obj_lbl_1_bss_3DCD8;
    s = fn_1_4706C_fzgx_obj_lbl_1_bss_3DCDC;
    s = fn_1_4706C__fn_1_4706C_lbl_1_bss_3DCDC__fzgx_offset_4;
    s = fn_1_4706C_fzgx_obj_lbl_1_bss_3DCE4[0];
    s = fn_1_4706C_fzgx_obj_lbl_1_bss_3DD28[0];
    s = fn_1_4706C__fn_1_4706C_lbl_1_bss_3DD28__fzgx_offset_C[0];
}
#pragma section code_type ".text"
#else
#define fn_1_4706C_fzgx_obj_lbl_1_bss_384C0 (*(s32 *)&lbl_1_bss_384C0)
#define fn_1_4706C_fzgx_obj_lbl_1_bss_384C4 (*(s32 *)&lbl_1_bss_384C4)
#define fn_1_4706C_fzgx_obj_lbl_1_bss_384D8 (lbl_1_bss_384D8.entries)
#define fn_1_4706C_fzgx_obj_lbl_1_bss_3DCD8 lbl_1_bss_3DCD8
#define fn_1_4706C__fn_1_4706C_lbl_1_bss_3DCDC__fzgx_offset_4 (lbl_1_bss_3DCDC.next_slot)
#endif


void fn_1_4706C(void) {
    struct { u32 value; } i;
    LoadEntry *entry;
    s32 j;

    fn_8000659C();
    if (fn_1_4706C_fzgx_obj_lbl_1_bss_384C0 != fn_1_4706C_fzgx_obj_lbl_1_bss_384C4) {
        entry = fn_1_4706C_fzgx_obj_lbl_1_bss_384D8;
        for (i.value = 0; i.value < 0x400; i.value++, entry++) {
            if (entry->flags == 0x80000000) {
                entry->flags = 0;
                fn_1_4706C_fzgx_obj_lbl_1_bss_3DCD8 = entry->addr;
            }
        }
        fn_1_4706C_fzgx_obj_lbl_1_bss_384C4 = fn_1_4706C_fzgx_obj_lbl_1_bss_384C0;
    }
    entry = fn_1_4706C_fzgx_obj_lbl_1_bss_384D8;
    for (j = 0; j < 0x400; j++, entry++) {
        entry->flags = 0;
    }
    fn_1_4706C__fn_1_4706C_lbl_1_bss_3DCDC__fzgx_offset_4 = 0;
}
/* fzgx:end fn_1_4706C */

/* fzgx:begin fn_1_47184 */
u32 fn_1_47184(void) {
    return lbl_1_bss_3DFF4.end - lbl_1_bss_3DCDC.start;
}
/* fzgx:end fn_1_47184 */

/* fzgx:begin fn_1_471A0 */
u32 fn_1_471A0(void) {
    LoadEntry *p;
    u32 i;
    u32 total;

    total = 0;
    p = lbl_1_bss_384D8.entries;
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
    p = lbl_1_bss_384D8.entries;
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


typedef struct Pos { f32 x, y, z; } Pos;
typedef struct Color { u8 r, g, b, a; } Color;

#ifdef __MWERKS__
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between */
u32 fn_1_47330_fzgx_obj_lbl_1_bss_384C0;
u8 fn_1_47330_fzgx_pool_gap_384C4[0x14];
LoadEntry fn_1_47330_fzgx_obj_lbl_1_bss_384D8[0x580];
u32 fn_1_47330_fzgx_pool_gap_3DCD8;
u32 fn_1_47330_fzgx_obj_lbl_1_bss_3DCDC;
u8 fn_1_47330_fzgx_pool_gap_3DCE0[0x314];
u32 fn_1_47330_fzgx_obj_lbl_1_bss_3DFF4;

#pragma section code_type ".fzgxpool"
static void fn_1_47330_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_47330_fzgx_obj_lbl_1_bss_384C0;
    s = *(u8 *)&fn_1_47330_fzgx_pool_gap_384C4;
    s = *(u8 *)&fn_1_47330_fzgx_obj_lbl_1_bss_384D8;
    s = *(u8 *)&fn_1_47330_fzgx_pool_gap_3DCD8;
    s = *(u8 *)&fn_1_47330_fzgx_obj_lbl_1_bss_3DCDC;
    s = *(u8 *)&fn_1_47330_fzgx_pool_gap_3DCE0;
    s = *(u8 *)&fn_1_47330_fzgx_obj_lbl_1_bss_3DFF4;
}
#pragma section code_type ".text"
#else
#define fn_1_47330_fzgx_obj_lbl_1_bss_384D8 (lbl_1_bss_384D8.entries)
#define fn_1_47330_fzgx_obj_lbl_1_bss_3DCDC (lbl_1_bss_3DCDC.start)
#define fn_1_47330_fzgx_obj_lbl_1_bss_3DFF4 (lbl_1_bss_3DFF4.end)
#endif

static inline void VERT(f32 x, f32 y, f32 z) {
    GX_WRITE_F32(x);
    GX_WRITE_F32(y);
    GX_WRITE_F32(z);
}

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
    VERT(pos->x + fn_1_47330_fzgx_obj_lbl_1_bss_3DCDC * width / 16777216.0f, pos->y, pos->z - 0.002f);
    VERT(pos->x + fn_1_47330_fzgx_obj_lbl_1_bss_3DFF4 * width / 16777216.0f, pos->y, pos->z - 0.002f);
    VERT(pos->x + fn_1_47330_fzgx_obj_lbl_1_bss_3DFF4 * width / 16777216.0f, pos->y + height, pos->z - 0.002f);
    VERT(pos->x + fn_1_47330_fzgx_obj_lbl_1_bss_3DCDC * width / 16777216.0f, pos->y + height, pos->z - 0.002f);

    entry = fn_1_47330_fzgx_obj_lbl_1_bss_384D8;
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
// Reset the loading state and clear the associated resource markers.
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
        if (entry[0] != -1) {
            fn_1_48004(entry[0], entry[1]);
        } else {
            return;
        }
    }
}
/* fzgx:end fn_1_479F0 */

/* fzgx:begin fn_1_47A60 */
// Process the ten load entries associated with the selected index.
void fn_1_47A60(s16 index) {
    s32 *entry;
    s32 i;

    entry = (s32 *)&lbl_1_data_67F0.unk_0 + index * 20;
    for (i = 0; i < 10; i++) {
        if (entry[i * 2] != -1) {
            fn_1_48140(entry[i * 2]);
        } else {
            fn_1_4DDC0();
            fn_1_4F724();
            break;
        }
    }
}
/* fzgx:end fn_1_47A60 */

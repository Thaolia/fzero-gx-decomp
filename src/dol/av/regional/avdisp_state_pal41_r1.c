/* PAL (GFZP01) sub-range fragment of dol/av/avdisp_state.c: the USA source without the functions PAL compiles differently or that another fragment covers (fn_800725DC, fn_80072614, fn_8007264C, fn_800726C0, fn_80072778, fn_80072808, fn_80072864, fn_800728A8, fn_800729B0, fn_80072A50, fn_80072AB0, fn_80072B28, fn_80072B7C, fn_80072BD0, fn_80072C24, fn_80072CC4, fn_80072D64, fn_80072E20, fn_80072EDC, fn_800734A8, fn_800735C8, fn_80073620, fn_80073678, fn_800736C0, fn_80073778, fn_800737E4, fn_80073898, fn_800738E0, fn_800739E0, fn_80073A58, fn_80073B50, fn_80073C6C, fn_80073D60, fn_80074188, fn_8007423C, fn_80074300, fn_800743C4, fn_80074438, fn_800744F8, fn_800745A4, fn_80074660, fn_800746A8, fn_80074718, fn_80074788). USA does not build this file. */
#include "types.h"
#include "fzgx_endian.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx_wgpipe.h"
#include "dol/av_vertex_format.h"
typedef struct { u8 r, g, b, a; } AvDispCacheColor;
struct AvDispCache {
    u8 pad_0[0x670];
    s32 unk_670[16];
    s32 unk_6B0[16];
    u8 pad_6F0[0x4];
    s32 unk_6F4[4];
    AvDispCacheColor unk_704[4];
    u8 pad_714[0x40C];
    AvDispCacheColor unk_B20;
    u32 unk_B24;
};
extern u8 lbl_8019E250[];
extern u8 lbl_8019E308[];
extern struct AvDispCache *lbl_801A6D38;
extern void *memset(void *, int, size_t);
extern void GXSetTevSwapModeTable(u32 table, u32 red, u32 green, u32 blue, u32 alpha);
extern void GXSetTevIndirect(s32, s32, s32, s32, s32, s32, s32, u8, u8, s32);
extern void fn_800794F0(void *, void *, int);
extern int memcmp(void *, void *, int);
extern void fn_80072A50(u32, u32, u32, u32, u32);

/* === dol/fn_800725DC.c === */

#ifdef __MWERKS__
#define AVDISP_COLOR_PARAM u32 *arg0
#define AVDISP_COLOR_WORD (*arg0)
#else
#define AVDISP_COLOR_PARAM AvDispCacheColor color
#define AVDISP_COLOR_WORD FZGX_BE32_LOAD(&color)
#endif

struct fn_800725DC_lbl_8019E250 {
    u8 pad_0[0x30];
    u32 unk_30;
};


#pragma opt_dead_assignments off
void fn_800725DC(AVDISP_COLOR_PARAM);
#pragma opt_dead_assignments reset

/* === dol/fn_80072614.c === */

struct fn_80072614_lbl_8019E250 {
    u8 pad_0[0x34];
    u32 unk_34;
};


#pragma opt_dead_assignments off
void fn_80072614(AVDISP_COLOR_PARAM);
#pragma opt_dead_assignments reset


/* === dol/fn_8007264C.c === */

extern void GXSetVtxAttrFmt(u32, s32, s32, s32, u8);

void fn_8007264C(u32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);

/* === dol/fn_800726C0.c === */


/* --- dol/fn_800726C0.c --- */
void fn_800726C0(u32 arg0, AvVertexAttrFormat *arg1);

/* --- dol/fn_80072778.c --- */

s32 fn_80072778(void);

/* --- dol/fn_80072808.c --- */
void fn_80072808(void);

/* === dol/fn_80072864.c === */

struct fn_80072864_lbl_801A6D38_T {
    u8 pad_0[0x18];
    u32 unk_18;
};

extern void fn_80034890(u32);

void fn_80072864(u32 arg0);

/* === dol/fn_800728A8.c === */


/* --- dol/fn_800728A8.c --- */
extern void fn_80037B14(s32, s32, s32, s32);

void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* --- dol/fn_800729B0.c --- */

void fn_800729B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* === dol/fn_80072A50.c === */


/* --- dol/fn_80072A50.c --- */

void fn_80072A50(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

/* --- dol/fn_80072AB0.c --- */
extern void GXSetTevSwapMode(s32, s32, s32);

void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);

/* --- dol/fn_80072B28.c --- */
extern void fn_80037B68(u32);

void fn_80072B28(u32 arg0);

/* --- dol/fn_80072B7C.c --- */
extern void fn_80037B94(u32);

void fn_80072B7C(u32 arg0);

/* --- dol/fn_80072BD0.c --- */
extern void GXSetZCompLoc(u32);

void fn_80072BD0(u32 arg0);

/* --- dol/fn_80072C24.c --- */
extern void fn_800370A0(s32, s32, s32, s32, s32);

void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* --- dol/fn_80072CC4.c --- */
extern void fn_800370E4(s32, s32, s32, s32, s32);

void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* --- dol/fn_80072D64.c --- */
extern void fn_80037128(s32, s32, s32, s32, u8, s32);

void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);

/* --- dol/fn_80072E20.c --- */
extern void fn_80037190(s32, s32, s32, s32, u8, s32);

void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);

/* --- dol/fn_80072EDC.c --- */

static inline void set_table_a(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 *entry;
    entry = (u32 *)(((u8 *)lbl_801A6D38) + (arg0 << 4) + 0xf0);
    if ((s32)entry[0] == arg1 &&
        (s32)entry[1] == arg2 &&
        (s32)entry[2] == arg3 &&
        (s32)entry[3] == arg4) {
        return;
    }
    fn_800370A0(arg0, arg1, arg2, arg3, arg4);
    entry[0] = arg1;
    entry[1] = arg2;
    entry[2] = arg3;
    entry[3] = arg4;
}

static inline void set_table_b(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 *entry;
    entry = (u32 *)(((u8 *)lbl_801A6D38) + (arg0 << 4) + 0x1f0);
    if ((s32)entry[0] == arg1 &&
        (s32)entry[1] == arg2 &&
        (s32)entry[2] == arg3 &&
        (s32)entry[3] == arg4) {
        return;
    }
    fn_800370E4(arg0, arg1, arg2, arg3, arg4);
    entry[0] = arg1;
    entry[1] = arg2;
    entry[2] = arg3;
    entry[3] = arg4;
}

static inline void set_table_c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    u8 *entry;
    entry = (u8 *)((u8 *)lbl_801A6D38) + arg0 * 0x14 + 0x2f0;
    if (*(s32 *)(entry + 0x10) == arg5 &&
        *(s32 *)(entry + 0x8) == arg3 &&
        *(u8 *)(entry + 0xc) == arg4 &&
        *(s32 *)(entry + 0x0) == arg1 &&
        *(s32 *)(entry + 0x4) == arg2) {
        return;
    }
    fn_80037128(arg0, arg1, arg2, arg3, arg4, arg5);
    *(s32 *)(entry + 0x0) = arg1;
    *(s32 *)(entry + 0x4) = arg2;
    *(s32 *)(entry + 0x8) = arg3;
    *(u8 *)(entry + 0xc) = arg4;
    *(s32 *)(entry + 0x10) = arg5;
}

static inline void set_table_d(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    u8 *entry;
    entry = (u8 *)((u8 *)lbl_801A6D38) + arg0 * 0x14 + 0x430;
    if (*(s32 *)(entry + 0x10) == arg5 &&
        *(s32 *)(entry + 0x8) == arg3 &&
        *(u8 *)(entry + 0xc) == arg4 &&
        *(s32 *)(entry + 0x0) == arg1 &&
        *(s32 *)(entry + 0x4) == arg2) {
        return;
    }
    fn_80037190(arg0, arg1, arg2, arg3, arg4, arg5);
    *(s32 *)(entry + 0x0) = arg1;
    *(s32 *)(entry + 0x4) = arg2;
    *(s32 *)(entry + 0x8) = arg3;
    *(u8 *)(entry + 0xc) = arg4;
    *(s32 *)(entry + 0x10) = arg5;
}

void fn_80072EDC(s32 arg0, s32 arg1);

/* --- dol/fn_800734A8.c --- */
extern void GXSetTevOrder(s32, s32, s32, s32);

void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* === dol/fn_800735C8.c === */

extern void GXSetTevKColorSel(s32, s32);

void fn_800735C8(s32 index, s32 value);

/* === dol/fn_80073620.c === */

extern void GXSetTevKAlphaSel(s32, s32);

void fn_80073620(s32 index, s32 value);

/* === dol/fn_80073678.c === */

struct fn_80073678_lbl_801A6D38_T {
    u8 pad_0[0x6F0];
    u8 unk_6F0;
};

extern void GXSetNumTevStages(u32);

void fn_80073678(u32 arg0);

/* === dol/fn_800736C0.c === */

extern void fn_800372E0(s32, AvDispCacheColor);

/* Set TEV constant color INDEX through the per-slot cache, skipping redundant GX calls. */
void fn_800736C0(s32 index, AvDispCacheColor color);

/* === dol/fn_80073778.c === */


/* --- dol/fn_80073778.c --- */
typedef struct {
    u8 pad_00[0x20];
    u16 width;
    u16 height;
} TexEntry;

extern u16 GXGetTexObjWidth(void *obj);
extern u16 GXGetTexObjHeight(void *obj);
extern void GXLoadTexObj(void *obj, s32 index);

void fn_80073778(void *obj, s32 index);

/* --- dol/fn_800737E4.c --- */
struct fn_800737E4_Arg0 {
    f32 unk_0;
    u8 pad_4[0x4];
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x4];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 pad_20[0x8];
    f32 unk_28;
    f32 unk_2C;
};

struct fn_800737E4_Local {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
};

extern void fn_80072270(void *);

void fn_800737E4(struct fn_800737E4_Arg0 *arg0, s32 arg1);

/* === dol/fn_80073898.c === */

struct fn_80073898_lbl_801A6D38_T {
    u8 pad_0[0x840];
    u8 unk_840;
};

extern void GXSetNumIndStages(u32);

void fn_80073898(u32 arg0);

/* === dol/fn_800738E0.c === */


/* --- dol/fn_800738E0.c --- */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    u16 unk_08;
    u16 unk_0A;
} Entry_u13;

typedef struct {
    u8 pad_00[0x20];
    u16 unk_20;
    u16 unk_22;
} Sub;

extern void GXSetIndTexOrder(s32, s32, s32);

void fn_800738E0(s32 arg0, s32 arg1, s32 arg2);

/* --- dol/fn_800739E0.c --- */
typedef struct {
    s32 unk_00;
    s32 unk_04;
} Entry_u1;

extern void GXSetIndTexCoordScale(s32, s32, s32);

void fn_800739E0(s32 index, s32 arg1, s32 arg2);

/* --- dol/fn_80073A58.c --- */
typedef struct Entry_u2 {
    u8 unk_00[0x18];
    s8 unk_18;
    u8 unk_19[0x03];
} Entry_u2;

extern void fn_80036AC4(int index, void *arg, s8 value);

void fn_80073A58(int index, void *arg, s8 value);

/* --- dol/fn_80073B50.c --- */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u8 _pad_1A[2];
    s32 unk_1C;
} Entry_u3;


void fn_80073B50(u32 index, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, s32 arg9);

/* --- dol/fn_80073C6C.c --- */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u8 _pad_1A[2];
    s32 unk_1C;
} Entry_u4;


void fn_80073C6C(s32 index);

/* === dol/fn_80073D60.c === */

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u8 _pad_1A[2];
    s32 unk_1C;
} Entry_u14;


void fn_80073D60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


/* === dol/fn_80073E8C.c === */

typedef struct Entry_u15 {
    u8 unk_00[0x18];
    s8 unk_18;
    u8 unk_19[3];
} Entry_u15;

typedef struct TevEntry {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u8 pad_1A[2];
    s32 unk_1C;
} TevEntry;

typedef struct Matrix {
    f32 a, b, c, d, e, f;
} Matrix;

extern const f32 lbl_801A7474;
extern const f32 lbl_801A7470;

/* WARNING: compiler-diff device, not original code: without opt_common_subs off fn_80073E8C no longer matches (MWCC renumbers its literals; the function differs) */
#pragma opt_common_subs off
void fn_80073E8C(s32 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    Entry_u15 *entry;
    u32 v1;
    Matrix matrix;
    TevEntry *tev;
    u32 v0;
    s32 wrap2;

    v0 = arg2 & 0xFFFF;
    switch (v0) {
    case 256: v1 = 1; break;
    case 128: v1 = 2; break;
    case 64: v1 = 3; break;
    case 32: v1 = 4; break;
    case 16: v1 = 5; break;
    default: v1 = 0; break;
    }
    switch ((arg3 & 0xFFFF)) {
    case 256: wrap2 = 1; break;
    case 128: wrap2 = 2; break;
    case 64: wrap2 = 3; break;
    case 32: wrap2 = 4; break;
    case 16: wrap2 = 5; break;
    default: wrap2 = 0; break;
    }
    matrix.a = (arg4 & 0xFFFF) * lbl_801A7470;
    matrix.b = lbl_801A7474;
    matrix.c = lbl_801A7474;
    matrix.d = lbl_801A7474;
    matrix.e = (arg5 & 0xFFFF) * lbl_801A7470;
    matrix.f = lbl_801A7474;
    if (arg7 != 0) {
        if (arg7 <= 3) {
            entry = (Entry_u15 *)(((u8 *)lbl_801A6D38) + (arg7 - 1) * 0x1C + 0x894);
        } else if (arg7 <= 7) {
            entry = (Entry_u15 *)(((u8 *)lbl_801A6D38) + (arg7 - 5) * 0x1C + 0x894);
        } else if (arg7 <= 11) {
            entry = (Entry_u15 *)(((u8 *)lbl_801A6D38) + (arg7 - 9) * 0x1C + 0x894);
        }
        if (entry->unk_18 != 10 || memcmp(entry, &matrix, 0x18) != 0) {
            fn_80036AC4(arg7, &matrix, 10);
            fn_800794F0(entry, &matrix, 0x18);
            entry->unk_18 = 10;
        }
    }
    tev = (TevEntry *)(((u8 *)lbl_801A6D38) + (arg0 << 5) + 0x8E8);
    if (tev->unk_00 != arg1 ||
        tev->unk_04 != arg6 ||
        tev->unk_08 != arg8 ||
        tev->unk_0C != arg7 ||
        tev->unk_10 != (s32)v1 ||
        tev->unk_14 != wrap2 ||
        tev->unk_18 != 0 ||
        tev->unk_19 != 1 ||
        tev->unk_1C != arg9) {
        GXSetTevIndirect(arg0, arg1, arg6, arg8, arg7, v1, wrap2, 0, 1, arg9);
        tev->unk_00 = arg1;
        tev->unk_04 = arg6;
        tev->unk_08 = arg8;
        tev->unk_0C = arg7;
        tev->unk_10 = v1;
        tev->unk_14 = wrap2;
        tev->unk_18 = 0;
        tev->unk_19 = 1;
        tev->unk_1C = arg9;
    }
}
#pragma opt_common_subs reset


/* === dol/fn_80074188.c === */

struct fn_80074188_lbl_801A6D38_T {
    u8 pad_0[0xAE8];
    u32 unk_AE8;
    u32 unk_AEC;
    u32 unk_AF0;
    u32 unk_AF4;
};

extern void GXSetScissor(u32, u32, u32, u32);

u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);

/* === dol/fn_8007423C.c === */

struct fn_8007423C_lbl_801A6D38_T {
    u8 pad_0[0xAFC];
    u16 unk_AFC;
    u16 unk_AFE;
    u16 unk_B00;
    u16 unk_B02;
};

extern void GXSetDispCopySrc(u32, u32, u32, u32);

void fn_8007423C(u32 arg0, u32 arg1, u32 arg2, u32 arg3);

/* === dol/fn_80074300.c === */

typedef struct {
    u8 pad[0xb08];
    u16 unk_b08;
    u16 unk_b0a;
    u16 unk_b0c;
    u16 unk_b0e;
} Fn80074300State;

extern void GXSetTexCopySrc(u16, u16, u16, u16);

void fn_80074300(u16 arg0, u16 arg1, u16 arg2, u16 arg3);

/* === dol/fn_800743C4.c === */

typedef struct {
    u8 pad[0xB04];
    u16 unk_B04;
    u16 unk_B06;
} State_u19;

extern void fn_80034B7C(u32, u32);

void fn_800743C4(s32 a, u32 b);

/* === dol/fn_80074438.c === */

struct fn_80074438_lbl_801A6D38_T {
    u8 pad_0[0xB10];
    u16 unk_B10;
    u16 unk_B12;
    u32 unk_B14;
    u8 unk_B18;
};

extern void fn_80034BB8(u32, u32, u32, u32);

void fn_80074438(u32 arg0, u32 arg1, u32 arg2, u32 arg3);

/* === dol/fn_800744F8.c === */
typedef struct Sig_GXSetCopyClear__GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Sig_GXSetCopyClear_GXColor;
extern void GXSetCopyClear(Sig_GXSetCopyClear_GXColor, u32);
void fn_800744F8(AvDispCacheColor arg0, u32 arg1);

/* === dol/fn_800745A4.c === */

struct fn_800745A4_lbl_801A6D38_T {
    s32 unk_00;
    s32 unk_04;
    u32 unk_08;
    u8 unk_0C;
    u8 pad_0D[3];
    u32 unk_10;
};

extern void GXSetTexCoordGen2(u32, u32, u32, u32, u32, u32);

void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);

/* === dol/fn_80074660.c === */

struct fn_80074660_lbl_801A6D38_T {
    u8 pad_0[0xC28];
    u8 unk_C28;
};

extern void GXSetNumTexGens(u32);

void fn_80074660(u32 arg0);

/* === dol/fn_800746A8.c === */

typedef struct GlobalState_u24 {
    u8 unk_00[9];
    u8 unk_09;
    u8 unk_0A[2];
    s32 unk_0C;
} GlobalState_u24;

extern void GXSetLineWidth(u8, s32);

void fn_800746A8(u8 value, s32 arg);

/* === dol/fn_80074718.c === */

typedef struct GlobalState_u25 {
    u8 unk_00[0x10];
    u8 unk_10;
    u8 unk_11[3];
    s32 unk_14;
} GlobalState_u25;

extern void GXSetPointSize(u8, s32);

void fn_80074718(u8 value, s32 arg);

/* === dol/fn_80074788.c === */

struct fn_80074788_lbl_801A6D38_T {
    u8 pad_0[0xC2E];
    u8 unk_C2E;
};

extern void fn_8003591C(u32);

void fn_80074788(u32 arg0);

#ifndef __MWERKS__
/* Portable C for the assembly units u_gxutil_upload_some_mtx and fn_80072558
   (src/dol/<name>.s), which MWCC builds from the .s files. */

/* Load a 3x4 matrix as position matrix `idx` (XF 12 * idx) and its 3x3 part as normal
   matrix `idx` (XF 0x400 + 9 * idx). */
void u_gxutil_upload_some_mtx(uptr mtx, u32 idx) {
    const f32 *m = (const f32 *)mtx;
    s32 i;

    GX_WRITE_U8(0x10);
    GX_WRITE_U32(idx * 12 + 0xB0000);
    for (i = 0; i < 12; i++) {
        GX_WRITE_F32(m[i]);
    }
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(idx * 9 + 0x80400);
    for (i = 0; i < 3; i++) {
        GX_WRITE_F32(m[i * 4 + 0]);
        GX_WRITE_F32(m[i * 4 + 1]);
        GX_WRITE_F32(m[i * 4 + 2]);
    }
}

/* u_gxutil_upload_some_mtx for matrix 0 with the matrix at the start of the locked cache. */
void fn_80072558(void) {
    u_gxutil_upload_some_mtx(LC_BASE, 0);
}
#endif

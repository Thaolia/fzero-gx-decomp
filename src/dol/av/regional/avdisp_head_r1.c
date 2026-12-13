/* PAL (GFZP01) sub-range fragment of dol/av/avdisp_head.c: the USA source without the functions PAL compiles differently or that need a device (fn_80072014, fn_800720B0, fn_80072168, fn_800721FC, fn_80072270, fn_80072344, fn_80072378, fn_800723B8, fn_800723D8, fn_800723F8, fn_80072404, fn_8007245C, fn_800724C8). USA does not build this file. */
#include "types.h"
#include "dolphin/gx.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "fzgx_endian.h"

typedef struct AvDispColor {
    u8 r, g, b, a;
} AvDispColor;

typedef struct AvDispEntry8 {
    s8 v[6];
    u8 pad[2];
} AvDispEntry8;

typedef struct AvDispState {
    u8 flags[4];
    f32 unk_4;
    f32 unk_8;
    u32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    AvDispColor unk_20;
    u32 unk_24;
    u32 colorReg;
    u32 unk_2C;
    AvDispColor unk_30;
    AvDispColor unk_34;
} AvDispState;

typedef struct AvDispGXData {
    u16 vNumNot;
    u16 bpSentNot;
} AvDispGXData;

typedef struct AvDispTexObject {
    u32 flags;
    u16 index;
    u16 pad06;
    u32 value;
} AvDispTexObject;

typedef struct AvDispTexEntry {
    u32 pad00;
    uptr data;
} AvDispTexEntry;

typedef struct AvDispProj {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_c;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
} AvDispProj;

AvDispState lbl_8019E250;
AvDispEntry8 lbl_8019E250__fzgx_offset_38[16];
u8 lbl_8019E308[0xD00];

extern AvDispGXData *gx;
extern u32 lbl_801A6410;
extern AvDispModelFile lbl_8019E210;
extern AvDispColor lbl_801A7920;
extern AvDispColor lbl_801A7448;
extern AvDispEntry8 *lbl_801A6D2C;
extern const f32 lbl_801A744C;
extern const f32 lbl_801A7450;
extern const f32 lbl_801A7454;
extern const f32 lbl_801A7458;
extern const f32 lbl_801A745C;
extern const f32 lbl_801A7460;
extern f32 lbl_8019F008[];
extern u32 lbl_8019F024[];
extern u32 lbl_801A6D28;
u32 lbl_8015AC68[21] __attribute__((aligned(8))) = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 12, 12, 4, 4, 8, 8, 8, 8, 8, 8, 8, 8
};
u32 lbl_8015ACBC[21] __attribute__((aligned(4))) = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 6, 6, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
};

extern void fn_800718BC(AvDispTexObject *, void *, AvDispTexEntry *);
extern void *fn_80008E34(int, u32);
extern void fn_80008E5C(int, void *);
extern s32 DVDOpen(const char *, DVDFileInfo *);
extern s32 DVDReadPrio(DVDFileInfo *, void *, s32, s32, s32);
extern s32 DVDClose(DVDFileInfo *);
extern void fn_800793D4(void *, u32, u32);
extern void fn_800725DC(AvDispColor);
extern void fn_80072614(AvDispColor);
extern void fn_800377F8(s32, f32, f32, f32, f32, AvDispColor);
extern void C_MTXPerspective(void *, f32, f32, f32, f32);
extern void GXSetProjectionv(f32 *);
extern void *memcpy(void *, const void *, unsigned long);
extern void fn_8003887C(void *list, u32 size);
extern u32 fn_80038944(void);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(u32 index, u32 value);

void fn_80071ED4(f32 arg0, f32 arg1, s32 arg2);
void fn_800720B0(s32 arg0);
void fn_800721FC(f32 arg0, f32 arg1, f32 arg2, f32 arg3);

void fn_80071C04(AvDispTexObject *obj, AvDispTexEntry *entry) {
    if (FZGX_BE32_LOAD(&obj->flags) & 0x00200000) {
        obj->value = 0;
    } else if (entry == 0) {
        obj->value = 0;
    } else {
        fn_800718BC(obj, (u8 *)entry->data + FZGX_BE16_LOAD(&obj->index) * 16, entry);
    }
}

void *fn_80071C64(u32 arg0) {
    return fn_80008E34(lbl_801A6410, arg0);
}

void fn_80071C8C(void *arg0) {
    fn_80008E5C(lbl_801A6410, arg0);
}

void *fn_80071CB4(void) {
    return &lbl_8019E210.info;
}

s32 fn_80071CC0(const char *name, DVDFileInfo *info) {
    return DVDOpen(name, info);
}

u32 fn_80071CE0(DVDFileInfo *arg0) {
    return arg0->length;
}

s32 fn_80071CE8(DVDFileInfo *info, void *addr, s32 length, s32 offset) {
    return DVDReadPrio(info, addr, length, offset, 2);
}

s32 fn_80071D0C(DVDFileInfo *info) {
    return DVDClose(info);
}

void fn_80071D2C(void) {
}

void fn_80071D30(void) {
    AvDispColor c1;
    AvDispColor c0;
    AvDispEntry8 *e;
    s32 i;

    c1 = lbl_801A7920;
    c0 = lbl_801A7448;
    lbl_8019E250.unk_2C = 0;
    lbl_8019E250.flags[0] = 0;
    lbl_8019E250.flags[1] = 0;
    lbl_8019E250.flags[2] = 0;
    lbl_8019E250.flags[3] = 0;
    e = lbl_8019E250__fzgx_offset_38;
    lbl_801A6D2C = e;
    for (i = 2; i != 0; i--, e += 8) {
        e[0].v[0] = -1;
        e[0].v[1] = -1;
        e[0].v[2] = -1;
        e[0].v[3] = -1;
        e[0].v[4] = -1;
        e[0].v[5] = -1;
        e[1].v[0] = -1;
        e[1].v[1] = -1;
        e[1].v[2] = -1;
        e[1].v[3] = -1;
        e[1].v[4] = -1;
        e[1].v[5] = -1;
        e[2].v[0] = -1;
        e[2].v[1] = -1;
        e[2].v[2] = -1;
        e[2].v[3] = -1;
        e[2].v[4] = -1;
        e[2].v[5] = -1;
        e[3].v[0] = -1;
        e[3].v[1] = -1;
        e[3].v[2] = -1;
        e[3].v[3] = -1;
        e[3].v[4] = -1;
        e[3].v[5] = -1;
        e[4].v[0] = -1;
        e[4].v[1] = -1;
        e[4].v[2] = -1;
        e[4].v[3] = -1;
        e[4].v[4] = -1;
        e[4].v[5] = -1;
        e[5].v[0] = -1;
        e[5].v[1] = -1;
        e[5].v[2] = -1;
        e[5].v[3] = -1;
        e[5].v[4] = -1;
        e[5].v[5] = -1;
        e[6].v[0] = -1;
        e[6].v[1] = -1;
        e[6].v[2] = -1;
        e[6].v[3] = -1;
        e[6].v[4] = -1;
        e[6].v[5] = -1;
        e[7].v[0] = -1;
        e[7].v[1] = -1;
        e[7].v[2] = -1;
        e[7].v[3] = -1;
        e[7].v[4] = -1;
        e[7].v[5] = -1;
    }
    fn_800793D4(lbl_8019E308, 0xFF, 0xD00);
    lbl_8019E250.unk_20 = c1;
    lbl_8019E250.unk_30 = c1;
    lbl_8019E250.unk_34 = c1;
    fn_800721FC(lbl_801A744C, lbl_801A7450, lbl_801A7454, lbl_801A7458);
    fn_80071ED4(lbl_801A745C, lbl_801A745C, 4);
    fn_800720B0(0);
    fn_800725DC(c0);
    fn_80072614(c0);
}

void fn_80071ED4(f32 arg0, f32 arg1, s32 arg2) {
    f32 v0;
    f32 v1;
    f32 t;
    u32 x;
    u32 w;

    v0 = lbl_8019E250.unk_4;
    v1 = lbl_8019E250.unk_8;
    if (arg1 == lbl_8019E250.unk_14 && arg0 == lbl_8019E250.unk_10 && v1 == lbl_8019E250.unk_18 && v0 == lbl_8019E250.unk_1C && arg2 == (s32)lbl_8019E250.unk_C) {
        return;
    }
    if (arg2 == 0) {
        fn_800720B0(0);
        return;
    }
    lbl_8019E250.unk_C = arg2;
    lbl_8019E250.unk_10 = arg0;
    lbl_8019E250.unk_14 = arg1;
    lbl_8019E250.unk_18 = v1;
    lbl_8019E250.unk_1C = v0;
    lbl_8019E250.unk_2C = lbl_8019E250.unk_2C | 1;
    fn_800377F8(arg2, arg0, arg1, v0, v1, lbl_8019E250.unk_20);
    if (arg0 == arg1) {
        t = lbl_801A745C;
    } else {
        t = arg0 / (arg1 - arg0);
    }
    x = *(u32 *)&t;
    w = (lbl_8019E250.unk_24 & 0xFFFFF800) | ((x >> 12) & 0x7FF);
    lbl_8019E250.unk_24 = w;
    w = (w & 0xFFF807FF) | (((x >> 23) & 0xFF) << 11);
    lbl_8019E250.unk_24 = w;
    w = (w & 0xFFF7FFFF) | ((x >> 31) << 19);
    lbl_8019E250.unk_24 = w;
    w = w & 0xFFEFFFFF;
    lbl_8019E250.unk_24 = w;
    lbl_8019E250.unk_24 = (lbl_8019E250.unk_24 & 0xFFFFFF) | 0xF1000000;
}

#define SET_REG_FIELD(reg, size, shift, val) ((reg) = ((u32)(val) << (shift)) | ((reg) & ~(((1 << (size)) - 1) << (shift))))

#pragma opt_lifetimes off
#pragma opt_propagation off
static inline void WriteBPReg(u32 value) {
    u8 command = 0x61; /* GX_LOAD_BP_REG */
    gx->bpSentNot = 0;
    GX_WRITE_U8(command);
    GX_WRITE_U32(value);
}

void fn_80072014(AvDispColor color);
#pragma opt_propagation reset
#pragma opt_lifetimes reset

#pragma opt_common_subs off
#pragma opt_propagation off

void fn_800720B0(s32 arg0);
#pragma opt_common_subs reset

void fn_80072168(s32 arg0);
#pragma opt_propagation reset

void fn_800721FC(f32 arg0, f32 arg1, f32 arg2, f32 arg3);

void fn_80072270(AvDispProj *arg0);

void fn_80072344(void);

void fn_80072378(void);

void fn_800723B8(void *list, u32 size);

u32 fn_800723D8(void);

void fn_800723F8(void);

u32 fn_80072404(u32 mask, s32 select);

void fn_8007245C(u32 value);

void fn_800724C8(void);

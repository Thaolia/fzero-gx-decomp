/* PAL (GFZP01) sub-range fragment of dol/av/avdisp_head.c: the USA source without the functions PAL compiles differently or that need a device (fn_80071C04, fn_80071C64, fn_80071C8C, fn_80071CB4, fn_80071CC0, fn_80071CE0, fn_80071CE8, fn_80071D0C, fn_80071D2C, fn_80071D30, fn_80071ED4, fn_80072014, fn_800720B0, fn_80072168). USA does not build this file. */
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

void fn_80071C04(AvDispTexObject *obj, AvDispTexEntry *entry);

void *fn_80071C64(u32 arg0);

void fn_80071C8C(void *arg0);

void *fn_80071CB4(void);

s32 fn_80071CC0(const char *name, DVDFileInfo *info);

u32 fn_80071CE0(DVDFileInfo *arg0);

s32 fn_80071CE8(DVDFileInfo *info, void *addr, s32 length, s32 offset);

s32 fn_80071D0C(DVDFileInfo *info);

void fn_80071D2C(void);

void fn_80071D30(void);

void fn_80071ED4(f32 arg0, f32 arg1, s32 arg2);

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

void fn_800721FC(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 v0;
    f32 m[4][4];

    lbl_8019E250.unk_4 = arg2;
    lbl_8019E250.unk_8 = arg3;
    C_MTXPerspective(m, arg0, arg1, arg2, arg3);
    v0 = m[0][0];
    lbl_8019F008[0] = lbl_801A745C;
    lbl_8019F008[1] = v0;
    lbl_8019F008[2] = m[0][2];
    lbl_8019F008[3] = m[1][1];
    lbl_8019F008[4] = m[1][2];
    lbl_8019F008[5] = m[2][2];
    lbl_8019F008[6] = m[2][3];
    GXSetProjectionv(lbl_8019F008);
}

void fn_80072270(AvDispProj *arg0) {
    f32 zero = lbl_801A745C;
    if (zero == arg0->unk_0) {
        lbl_8019E250.unk_4 = __fabs(arg0->unk_18 / (arg0->unk_14 - lbl_801A7460));
    } else {
        lbl_8019E250.unk_4 = __fabs((lbl_801A7460 + arg0->unk_18) / arg0->unk_14);
    }

    lbl_8019E250.unk_8 = arg0->unk_18 / arg0->unk_14;
    lbl_8019F008[0] = arg0->unk_0;
    lbl_8019F008[1] = arg0->unk_4;
    lbl_8019F008[2] = arg0->unk_8;
    lbl_8019F008[3] = arg0->unk_c;
    lbl_8019F008[4] = arg0->unk_10;
    lbl_8019F008[5] = arg0->unk_14;
    lbl_8019F008[6] = arg0->unk_18;
    GXSetProjectionv(lbl_8019F008);
}

void fn_80072344(void) {
    memcpy(lbl_8019F024, lbl_8019F008, 28);
}

void fn_80072378(void) {
    memcpy(lbl_8019F008, lbl_8019F024, 28);
    GXSetProjectionv(lbl_8019F008);
}

void fn_800723B8(void *list, u32 size) {
    fn_8003887C(list, size);
}

u32 fn_800723D8(void) {
    return fn_80038944();
}

void fn_800723F8(void) {
    lbl_801A6D28 = 0;
}

u32 fn_80072404(u32 mask, s32 select) {
    u32 *a = lbl_8015ACBC;
    u32 *b = lbl_8015AC68;
    u32 total = 0;
    int i;

    for (i = 0; i < 17; i++) {
        if (mask & 1) {
            if (select != 0) {
                total += *a;
            } else {
                total += *b;
            }
        }
        mask >>= 1;
        a = a + 1;
        b++;
    }
    return total;
}

void fn_8007245C(u32 value) {
    u32 index;

    if (value != lbl_801A6D28) {
        GXClearVtxDesc();
        lbl_801A6D28 = value;
        index = 0;
        while (index < 0x1a) {
            if (value & 1) {
                GXSetVtxDesc(index, 1);
            }
            index++;
            value >>= 1;
        }
    }
}

void fn_800724C8(void) {
}

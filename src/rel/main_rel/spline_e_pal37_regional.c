/* PAL (GFZP01) code-only regional fragments of rel/main_rel/spline_e.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "mmu_addr.h"
#include "fzgx_layout.h"
#include "layout_check.h"
extern void fn_1_F5D94(void *);
struct fn_1_F65A0_Arg0;
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"
#include "rel/main_rel/game_task.h"
#include "rel/main_rel/game_mode.h"
#include "fzgx_ppcfp.h"
/* begin game/main_rel/car_test_types.h (fork-deltawave784/windows-and-types@f88123fa) */
#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H
// Types (and the externs that name them) of car_test.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;
extern void lbl_8006E1B0(Fn183D28Vec3 *, Fn183D28Vec3 *);
#endif  // GAME_MAIN_REL_CAR_TEST_TYPES_H
/* end game/main_rel/car_test_types.h */
extern void mathutil_quat_mult(f32 *, f32 *, f32 *);
extern void fn_1_F56F8(f32 *out, f32 *in);
extern const f32 lbl_1_rodata_6D78;
extern void fn_1_F57A8(f32 *out, f32 *in);
extern const f32 lbl_1_rodata_6D70;
extern f64 fn_80088538(f64);
extern f64 fn_800883E8(f64);
extern f32 lbl_8006D0B4(f32);
extern f64 fn_80087E80(f64);
extern void fn_8006E8DC(void *);
extern void fn_1_9A508(void);
typedef struct F65Vec { f32 x, y, z; } F65Vec;
typedef struct F65Node {
    F65Vec pos;     /* 0x00 */
    F65Vec unk_C;   /* 0x0C */
    F65Vec prev;    /* 0x18 */
    f32 alpha;      /* 0x24 */
    f32 size;       /* 0x28 */
    f32 unk_2C;
    s32 unk_30;
} F65Node; /* 0x34 */
/* lbl_1_data_2A7E0.unk_3C while the spline effect runs: the sprite's two texture pointers, the
   viewer distance, the visible fraction, an enable flag and 36 particles. */
struct fn_1_F65A0_Arg0 {
    void *unk_0;
    void *unk_4;
    f32 unk_8;
    f32 unk_C;
    s32 unk_10;
    F65Node nodes[36];
};
typedef struct fn_1_F65A0_Arg0 SplineEffect;
CHECK_SIZE(F65Node, 0x34);
CHECK_OFFSET(SplineEffect, nodes, 0x14);
CHECK_SIZE(SplineEffect, 0x764);
extern void fn_1_F5B88(struct fn_1_F65A0_Arg0 *arg0);
extern void fn_1_9AD88(void);
extern void fn_1_F65A0(struct fn_1_F65A0_Arg0 *effect);
extern void fn_1_F7578(void);
extern void fn_8001D32C(u32 *);
extern void fn_80008BEC(void *dst, s32 value, u32 size);
struct LightDesc_F75D8;
extern void fn_1_F75D8(struct LightDesc_F75D8 **lights, s32 useOverride, s32 mode, s32 arg3);
extern void fn_1_F8918(u8 *, u8 *);
extern s32 memcmp(u8 *, Obj_1_bss_7F0C0 *, u32);
extern void fn_1_F85A0(Obj_1_bss_7F0C0 *, u8 *);
extern u16 lbl_1_data_414[36];
extern int fn_1_8D5F0(s16 value);
extern void fn_1_F7CAC(s16);
extern s32 fn_1_F7BE4(s16);
extern void fn_1_F7F48(s16 value);
extern int fn_1_14D6D8(s16 value);
extern void fn_1_F83F0(s16 value);
extern void fn_1_F8214(s16 value);
extern void fn_1_F8A04(void);
extern void fn_1_F8A90(void);
extern void fn_1_F8A7C(void);
extern void fn_1_F8AFC(u32 value);
extern void fn_1_F8B64(void);
extern void fn_1_F8BA8(void);
extern void fn_1_F8B7C(void);
extern void fn_1_F8BD4(void);
extern void fn_1_F8C28(s32 value);
extern void fn_1_F8CCC(s32 value);
extern void fn_1_F8CA0(s32 value);
extern struct Table lbl_1_rodata_6FF0;
extern char *strcpy(char *dst, const char *src);
extern void fn_1_F9D04(u8 index);
extern void fn_1_F9D90(void);
extern void fn_1_F9E38(void);
extern void fn_1_F9EE4(s32 value);
extern u32 fn_1_FA69C(s32 index);
extern s32 fn_1_58C4(void);
extern void fn_1_9AD54(void);
extern void fn_1_F8918(u8 *, u8 *);
extern u16 lbl_1_data_414[36];
extern void PADControlMotor(int index, int value);
extern u32 lbl_801A66A0;
#include "fzgx_endian.h"
/* The .data of this TU in retail order: 0xA0 bytes of format strings no code of main_rel reads, the names, the title tables. */
/* .data 0x3e910 size 0xa0 */
extern u8 lbl_1_data_3E910[0xA0]; /* .data 0x3e9b0 size 0x6 */
extern char lbl_1_data_3E9B0[6]; /* .data 0x3e9b8 size 0x4 */
#pragma explicit_zero_data on
extern u8 lbl_1_data_3E9B8[4];
#pragma explicit_zero_data reset
/* .data 0x3e9bc size 0xc */
extern char lbl_1_data_3E9BC[12]; /* .data 0x3e9c8 size 0x7 */
extern char lbl_1_data_3E9C8[7]; /* .data 0x3e9d0 size 0x8 */
extern char lbl_1_data_3E9D0[8]; /* .data 0x3e9d8 size 0x6 */
extern char lbl_1_data_3E9D8[6]; /* .data 0x3e9e0 size 0xc */
extern char lbl_1_data_3E9E0[12]; /* .data 0x3e9ec size 0x6 */
extern char lbl_1_data_3E9EC[6]; /* .data 0x3e9f4 size 0xc */
extern char lbl_1_data_3E9F4[12]; /* .data 0x3ea00 size 0x21 */
extern char lbl_1_data_3EA00[33]; /* .data 0x3ea24 size 0x30 */
extern char lbl_1_data_3EA24[48]; /* .data 0x3ea54 size 0x20 */
extern char lbl_1_data_3EA54[32]; /* .data 0x3ea74 size 0x24 */
extern char lbl_1_data_3EA74[36]; /* .data 0x3ea98 size 0x26 */
extern char lbl_1_data_3EA98[38]; /* .data 0x3eac0 size 0x1c */
extern char lbl_1_data_3EAC0[28]; /* .data 0x3eadc size 0x23 */
extern char lbl_1_data_3EADC[35]; /* .data 0x3eb00 size 0x20 */
extern char lbl_1_data_3EB00[32]; /* .data 0x3eb20 size 0x28 */
extern char lbl_1_data_3EB20[40]; /* .data 0x3eb48 size 0x18 */
extern char lbl_1_data_3EB48[24]; /* .data 0x3eb60 size 0x15 */
extern char lbl_1_data_3EB60[21]; /* .data 0x3eb78 size 0x18 */
extern char lbl_1_data_3EB78[24]; /* .data 0x3eb90 size 0x1e */
extern char lbl_1_data_3EB90[30]; /* .data 0x3ebb0 size 0x1c */
extern char lbl_1_data_3EBB0[28]; /* .data 0x3ebcc size 0x20 */
extern char lbl_1_data_3EBCC[32]; /* .data 0x3ebec size 0x18 */
extern char lbl_1_data_3EBEC[24]; /* .data 0x3ec04 size 0x27 */
extern char lbl_1_data_3EC04[39]; /* .data 0x3ec2c size 0x20 */
extern char lbl_1_data_3EC2C[32]; /* .data 0x3ec4c size 0x25 */
extern char lbl_1_data_3EC4C[37]; /* .data 0x3ec74 size 0x1c */
extern char lbl_1_data_3EC74[28]; /* .data 0x3ec90 size 0xd */
extern char lbl_1_data_3EC90[13]; /* .data 0x3eca0 size 0xc */
extern char lbl_1_data_3ECA0[12]; /* .data 0x3ecac size 0xf */
extern char lbl_1_data_3ECAC[15]; /* .data 0x3ecbc size 0x14 */
extern char lbl_1_data_3ECBC[20]; /* .data 0x3ecd0 size 0xd */
extern char lbl_1_data_3ECD0[13]; /* .data 0x3ece0 size 0x10 */
extern char lbl_1_data_3ECE0[16]; /* .data 0x3ecf0 size 0xc */
extern u8 lbl_1_data_3ECF0[12]; /* .data 0x3edc0 size 0x28 */
extern char *lbl_1_data_3EDC0[10]; /* .data 0x3eea4 size 0x28 */
extern char *lbl_1_data_3EEA4[10];

extern u32 fn_1_F2740(u32, u32);
extern char *strncpy(char *, const char *, size_t);
extern s32 lbl_801A66B4;
typedef struct SplineTimeEntry {
    u32 time0;
    u32 time1;
    char name[16];
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
} SplineTimeEntry;
typedef struct SplineTimeTable {
    SplineTimeEntry entries[10];
    SplineTimeEntry best;
    s16 unk160;
    u8 unk162;
    u8 unk163;
    u8 unk164;
    u8 unk165;
    u8 unk166;
    u8 unk167;
    u8 unk168;
} SplineTimeTable; /* retail's spline.c .data block, addressed off one section base */
void fn_1_FA1D8(u32 arg0, u32 arg1, SplineTimeTable *table);
void fn_1_FA450(u8 value);
u8 fn_1_FA4C0(void);
struct SplineWork {
    u8 pad_0[0xa];
    s16 unk_a[41];
};
void fn_1_FA4D4(void);
extern uptr lbl_1_bss_84420;
void fn_1_FA5A8(s16 index, u8 bit);
extern uptr lbl_1_bss_84420;
uptr fn_1_FA5E0(u32 arg0, u32 arg1);
void fn_1_FA61C(void);
int fn_1_FA638(void);
void fn_1_FA650(void);
extern uptr lbl_1_bss_84420;
void fn_1_FA67C(s32 index);
u32 fn_1_FA69C(s32 index);

/* fzgx:begin fn_1_FA450 */
void fn_1_FA450(u8 value) {
    Obj3C30 local;

    if (lbl_1_bss_960 == 2) {
        fn_1_3EF14(&local);
        if ((local.unk_0 & 0x800) == 0) {
            *(u8 *)(lbl_1_bss_84420 + 8) = value;
        }
    } else {
        *(u8 *)(lbl_1_bss_84420 + 8) = value;
    }
}
/* fzgx:end fn_1_FA450 */

/* fzgx:begin fn_1_FA4C0 */
u8 fn_1_FA4C0(void) {
    return *(u8 *)(lbl_1_bss_84420 + 0x8);
}
/* fzgx:end fn_1_FA4C0 */

/* fzgx:begin fn_1_FA4D4 */
void fn_1_FA4D4(void) {
    s16 i;
    struct SplineWork *work;

    for (i = 0; i < 41; i++) {
        work = (struct SplineWork *)lbl_1_bss_84420;
        work->unk_a[i] = 0;
    }
}
/* fzgx:end fn_1_FA4D4 */

/* fzgx:begin fn_1_FA5A8 */
void fn_1_FA5A8(s16 index, u8 bit) {
    uptr base;
    u16 value;

    if (index >= 0x29) {
        return;
    }

    base = lbl_1_bss_84420;
    base += index << 1;
    value = *(u16 *)(base + 0xa);
    *(u16 *)((u8 *)base + 0xa) = value | (1 << bit);
}
/* fzgx:end fn_1_FA5A8 */

/* fzgx:begin fn_1_FA5E0 */
uptr fn_1_FA5E0(u32 arg0, u32 arg1) {
    s16 v0;
    uptr v1;
    uptr v2;
    v0 = arg0;
    v1 = arg0;
    if (v0 >= 41) {
    v1 = 0;
    return v1;
    }
    v1 = 1;
    v2 = (v1 << (arg1 & 0xFF));
    v1 = (lbl_1_bss_84420 + (v0 << 1));
    v1 = *(u16 *)(v1 + 10);
    v1 = (v1 & v2);
    return v1;
}
/* fzgx:end fn_1_FA5E0 */

/* fzgx:begin fn_1_FA638 */
int fn_1_FA638(void) {
    return ((u8*)lbl_1_bss_84420)[0x85] & 1;
}
/* fzgx:end fn_1_FA638 */

/* fzgx:begin fn_1_FA650 */
void fn_1_FA650(void) {
    u8* state = (u8*)lbl_1_bss_84420;

    if (state[0x85] & 1) {
        state[0x85] &= 0xfe;
    } else {
        state[0x85] |= 1;
    }
}
/* fzgx:end fn_1_FA650 */

/* fzgx:begin fn_1_FA67C */
void fn_1_FA67C(s32 index) {
    u8 *base;

    if (index >= 0x29) {
        return;
    }
    base = (u8 *)lbl_1_bss_84420;
    base[index + 0x5c] = 1;
}
/* fzgx:end fn_1_FA67C */

/* fzgx:begin fn_1_FA69C */
u32 fn_1_FA69C(s32 index) {
    u8 *base;

    if (index >= 0x29) {
        return 0;
    }
    base = (u8 *)lbl_1_bss_84420;
    return base[index + 0x5c];
}
/* fzgx:end fn_1_FA69C */

/* fzgx:begin fn_1_FA61C */
// PAL sets the low flag bit in the spline state (USA clears it).
void fn_1_FA61C(void) {
    ((u8 *)lbl_1_bss_84420)[0x85] |= 1;
}
/* fzgx:end fn_1_FA61C */

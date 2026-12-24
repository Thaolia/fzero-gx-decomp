#include "types.h"
#include "version.h"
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
u8 lbl_1_data_3E910[0xA0] = {
    0x5BU, 0x43U, 0x61U, 0x72U, 0x20U, 0x20U, 0x20U, 0x5DU, 0x25U, 0x73U, 0x0AU, 0x00U, 0x4EU, 0x75U, 0x6DU, 0x20U, 0x25U, 0x64U, 0x0AU, 0x00U, 0x5BU, 0x43U, 0x5FU, 0x53U, 0x68U, 0x6FU, 0x70U, 0x5DU, 0x25U, 0x73U, 0x0AU, 0x00U, 0x5BU, 0x50U, 0x61U, 0x72U, 0x74U, 0x73U, 0x20U, 0x5DU, 0x25U, 0x73U, 0x0AU, 0x00U, 0x5BU, 0x50U, 0x5FU, 0x53U, 0x68U, 0x6FU, 0x70U, 0x5DU, 0x25U, 0x73U, 0x0AU, 0x00U, 0x5BU, 0x43U, 0x6FU, 0x75U, 0x72U, 0x73U, 0x65U, 0x20U, 0x20U, 0x20U, 0x20U, 0x5DU, 0x25U, 0x64U, 0x0AU, 0x00U, 0x5BU, 0x43U, 0x6FU, 0x75U, 0x72U, 0x73U, 0x65U, 0x53U, 0x68U, 0x6FU, 0x70U, 0x5DU, 0x25U, 0x64U, 0x0AU, 0x00U, 0x5BU, 0x4DU, 0x75U, 0x73U, 0x69U, 0x63U, 0x20U, 0x20U, 0x20U, 0x20U, 0x20U, 0x5DU, 0x25U, 0x64U, 0x0AU, 0x00U, 0x5BU, 0x4DU, 0x75U, 0x73U, 0x69U, 0x63U, 0x20U, 0x53U, 0x68U, 0x6FU, 0x70U, 0x5DU, 0x25U, 0x64U, 0x0AU, 0x00U, 0x5BU, 0x47U, 0x68U, 0x6FU, 0x73U, 0x74U, 0x53U, 0x68U, 0x6FU, 0x70U, 0x25U, 0x32U, 0x64U, 0x5DU, 0x25U, 0x64U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x5BU, 0x47U, 0x68U, 0x6FU, 0x73U, 0x74U, 0x20U, 0x20U, 0x20U, 0x20U, 0x25U, 0x32U, 0x64U, 0x5DU, 0x25U, 0x64U, 0x0AU, 0x00U, 0x00U, 0x00U
};
/* .data 0x3e9b0 size 0x6 */
char lbl_1_data_3E9B0[6] = "Story";
/* .data 0x3e9b8 size 0x4 */
#pragma explicit_zero_data on
u8 lbl_1_data_3E9B8[4] = {
    0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset
/* .data 0x3e9bc size 0xc */
char lbl_1_data_3E9BC[12] = "\203X\203g\201[\203\212\201[\000";
/* .data 0x3e9c8 size 0x7 */
char lbl_1_data_3E9C8[7] = "Course";
/* .data 0x3e9d0 size 0x8 */
char lbl_1_data_3E9D0[8] = "\203R\201[\203X\000";
/* .data 0x3e9d8 size 0x6 */
char lbl_1_data_3E9D8[6] = "Ghost";
/* .data 0x3e9e0 size 0xc */
char lbl_1_data_3E9E0[12] = "\203S\201[\203X\203g\000\000\000";
/* .data 0x3e9ec size 0x6 */
char lbl_1_data_3E9EC[6] = "Sound";
/* .data 0x3e9f4 size 0xc */
char lbl_1_data_3E9F4[12] = "\203T\203E\203\223\203h\000\000\000";
/* .data 0x3ea00 size 0x21 */
char lbl_1_data_3EA00[33] = "Prologue Black Shadow's Disgrace";
/* .data 0x3ea24 size 0x30 */
char lbl_1_data_3EA24[48] = "\203U\203X\203g\201[\203\212\201[\203I\203u\203L\203\203\203v\203e\203\223\203t\203@\203\213\203"
    "R\203\223 \203v\203\215\203\215\201[\203O";
/* .data 0x3ea54 size 0x20 */
char lbl_1_data_3EA54[32] = "Chapter 1 Captain Falcon Trains";
/* .data 0x3ea74 size 0x24 */
char lbl_1_data_3EA74[36] = "\221\3461\230b \203L\203\203\203v\203e\203\223\203t\203@\203\213\203R\203\223\202\314\223\301"
    "\214P\000\000\000";
/* .data 0x3ea98 size 0x26 */
char lbl_1_data_3EA98[38] = "Chapter 2 Goroh: The Vengeful Samurai";
/* .data 0x3eac0 size 0x1c */
char lbl_1_data_3EAC0[28] = "\221\3462\230b \225\234\217Q\202\314\203T\203\200\203\211\203C\203S\203\215\201[\000";
/* .data 0x3eadc size 0x23 */
char lbl_1_data_3EADC[35] = "Chapter 3 High Stakes in Mute City";
/* .data 0x3eb00 size 0x20 */
char lbl_1_data_3EB00[32] = "\221\3463\230b \203~\203\205\201[\203g\203V\203e\203B\202\305\221\345\217\237\225\211!\000\000";
/* .data 0x3eb20 size 0x28 */
char lbl_1_data_3EB20[40] = "Chapter 4 Challenge of the Bloody Chain";
/* .data 0x3eb48 size 0x18 */
char lbl_1_data_3EB48[24] = "\221\3464\230b \211F\222\210\226\\\221\226\221\260\202\314\222\247\220\355\000";
/* .data 0x3eb60 size 0x15 */
char lbl_1_data_3EB60[21] = "Chapter 5 Save Jody!";
/* .data 0x3eb78 size 0x18 */
char lbl_1_data_3EB78[24] = "\221\3465\230b \203W\203\207\203f\203B\202\360\213~\202\246!\000\000";
/* .data 0x3eb90 size 0x1e */
char lbl_1_data_3EB90[30] = "Chapter 6 Black Shadow's Trap";
/* .data 0x3ebb0 size 0x1c */
char lbl_1_data_3EBB0[28] = "\221\3466\230b \203u\203\211\203b\203N\203V\203\203\203h\201[\202\314\343\251\000";
/* .data 0x3ebcc size 0x20 */
char lbl_1_data_3EBCC[32] = "Chapter 7 The F-ZERO Grand Prix";
/* .data 0x3ebec size 0x18 */
char lbl_1_data_3EBEC[24] = "\221\3467\230b F-ZERO\203O\203\211\203\223\203v\203\212\000";
/* .data 0x3ec04 size 0x27 */
char lbl_1_data_3EC04[39] = "Chapter 8 Secrets of the Champion Belt";
/* .data 0x3ec2c size 0x20 */
char lbl_1_data_3EC2C[32] = "\221\3468\230b \203`\203\203\203\223\203s\203I\203\223\203x\203\213\203g\202\314\224\351\226\247"
    "\000";
/* .data 0x3ec4c size 0x25 */
char lbl_1_data_3EC4C[37] = "Chapter 9 Finale: Enter the Creators";
/* .data 0x3ec74 size 0x1c */
char lbl_1_data_3EC74[28] = "\221\3469\230b \221n\221\242\216\345\202\306\202\314\215\305\217I\214\210\220\355\000\000\000";
/* .data 0x3ec90 size 0xd */
char lbl_1_data_3EC90[13] = "AX Course %s";
/* .data 0x3eca0 size 0xc */
char lbl_1_data_3ECA0[12] = "AX\203R\201[\203X %s";
/* .data 0x3ecac size 0xf */
char lbl_1_data_3ECAC[15] = "Staff Ghost %s";
/* .data 0x3ecbc size 0x14 */
char lbl_1_data_3ECBC[20] = "\203X\203^\203b\203t\203S\201[\203X\203g %s";
/* .data 0x3ecd0 size 0xd */
char lbl_1_data_3ECD0[13] = "Sounds of %s";
/* .data 0x3ece0 size 0x10 */
char lbl_1_data_3ECE0[16] = "%s\202\314\203T\203E\203\223\203h";
/* .data 0x3ecf0 size 0xc */
u8 lbl_1_data_3ECF0[12] = {6, 4, 5, 2, 1, 0x19, 0x14, 0x13, 0x16, 0x15, 0, 0};
/* .data 0x3edc0 size 0x28 */
char *lbl_1_data_3EDC0[10] = {
    "\202b.\203t\203@\203\213\203R\203\223\201@",
    "\203T\203\200\203\211\203C\201@\203S\203\215\201[",
    "\203s\203R\201@\201@\201@\201@\201@\201@",
    "\203X\203`\203\205\203\217\201[\203g\201@\201@",
    "\203W\203\207\203f\203B\201@\201@\201@\201@",
    "\203W\203\207\203\223\201@\203^\203i\203J\201@",
    "\203~\203Z\203X\201@\203A\203\215\201[\201@",
    "\203X\201[\203p\201[\201@\203A\203\215\201[",
    "\203j\201[\203\213\203Z\203\223\201@\201@\201@",
    "\203S\203}\201[\201\225\203V\203I\201[\201@"
};
/* .data 0x3eea4 size 0x28 */
char *lbl_1_data_3EEA4[10] = {
    "\202b.\202e\202`\202k\202b\202n\202m",
    "\202f\202n\202q\202n\202g\201@\201@\201@",
    "\202o\202h\202b\202n\201@\201@\201@\201@",
    "\202r\202s\202d\202v\202`\202q\202s\201@",
    "\202i\202n\202c\202x\201@\201@\201@\201@",
    "\202s\202`\202m\202`\202j\202`\201@\201@",
    "\202l.\202`\202q\202q\202n\202v\201@",
    "\202r.\202`\202q\202q\202n\202v\201@",
    "\202m\202d\202d\202k\202r\202d\202m\201@",
    "\202f\201\225\202r\201@\201@\201@\201@\201@"
};


/* fzgx:begin fn_1_FA1D8 */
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
} SplineTimeTable;

/* retail's spline.c .data block, addressed off one section base */
/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 312 disassembly lines (spline/fn_1_FA1D8.c) */
#pragma opt_common_subs off
void fn_1_FA1D8(u32 arg0, u32 arg1, SplineTimeTable *table) {
    s32 i;
    s32 k;
    u32 packed;
    u32 min0;
    u32 sec0;
    u32 min1;
    u32 sec1;

    packed = fn_1_F2740(arg0, arg1);
    min0 = (packed >> 20) & 0xFF;
    sec0 = (packed >> 12) & 0xFF;
    min1 = min0;
    sec1 = sec0;
    min0 *= 4;
    sec0 *= 4;
    min1 *= 1.5;
    sec1 *= 1.5;
    for (k = 0; k < 5; k++) {
        if (sec0 >= 60) {
            sec0 -= 60;
            min0++;
        }
    }
    for (k = 0; k < 3; k++) {
        if (sec1 >= 60) {
            sec1 -= 60;
            min1++;
        }
    }

    table->unk160 = 0;
    table->unk162 = 6;
    table->unk165 = 50;
    table->unk164 = 6;
    table->unk166 = 0xFF;
    table->unk167 = 0xFF;
    table->unk168 = 0xFF;
    table->unk163 = 1;
    table->best.time0 = 0x93B3E7;
    table->best.unk18 = 0;
    table->best.time1 = 0;
    table->best.unk1A = 6;
    table->best.unk1C = 50;
    table->best.unk1B = 6;
    table->best.unk1D = 0xFF;
    table->best.unk1E = 0xFF;
    table->best.unk1F = 0xFF;

    for (i = 0; i < 10; i++) {
        table->entries[i].time0 = (min0 << 20) | (sec0 << 12);
        table->entries[i].time1 = (min1 << 20) | (sec1 << 12);
        table->entries[i].unk1A = lbl_1_data_3ECF0[i];
        table->entries[i].unk18 = 0;
        table->entries[i].unk1C = 50;
        table->entries[i].unk1B = lbl_1_data_3ECF0[i];
        table->entries[i].unk1D = 0xFF;
        table->entries[i].unk1E = 0xFF;
        table->entries[i].unk1F = 0xFF;
#if VERSION == VERSION_JPN
        strncpy(table->entries[i].name, lbl_1_data_3EDC0[i], 16);
#else
        if (lbl_801A66B4 == 5) {
            strncpy(table->entries[i].name, lbl_1_data_3EDC0[i], 16);
        } else {
            strncpy(table->entries[i].name, lbl_1_data_3EEA4[i], 16);
        }
#endif
        sec0++;
        if (sec0 >= 60) {
            min0++;
            sec0 -= 60;
        }
        sec1++;
        if (sec1 >= 60) {
            min1++;
            sec1 -= 60;
        }
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_FA1D8 */

/* fzgx:begin fn_1_FA450 */
// Store the value when initialization permits the update.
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
// Return the byte at offset 0x8 from the spline object referenced by the global.
u8 fn_1_FA4C0(void) {
    return *(u8 *)(lbl_1_bss_84420 + 0x8);
}
/* fzgx:end fn_1_FA4C0 */

/* fzgx:begin fn_1_FA4D4 */
/* View of the object lbl_1_bss_84420 points to (the header types the pointer as u32). */
struct SplineWork {
    u8 pad_0[0xa];
    s16 unk_a[41];
};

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
extern uptr lbl_1_bss_84420;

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
extern uptr lbl_1_bss_84420;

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

/* fzgx:begin fn_1_FA61C */
// Clears the low flag bit in the spline state.
void fn_1_FA61C(void) {
    ((u8 *)lbl_1_bss_84420)[0x85] &= 0xfe;
}
/* fzgx:end fn_1_FA61C */

/* fzgx:begin fn_1_FA638 */
// Returns whether the spline state flag is enabled.
int fn_1_FA638(void) {
    return ((u8*)lbl_1_bss_84420)[0x85] & 1;
}
/* fzgx:end fn_1_FA638 */

/* fzgx:begin fn_1_FA650 */
// Toggle the enabled bit in the spline state.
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
extern uptr lbl_1_bss_84420;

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
// Return the spline entry value for an in-range index.
u32 fn_1_FA69C(s32 index) {
    u8 *base;

    if (index >= 0x29) {
        return 0;
    }
    base = (u8 *)lbl_1_bss_84420;
    return base[index + 0x5c];
}
/* fzgx:end fn_1_FA69C */

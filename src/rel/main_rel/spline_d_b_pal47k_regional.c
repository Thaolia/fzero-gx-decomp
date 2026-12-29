#include "types.h"
#include "mmu_addr.h"
#include "fzgx_layout.h"
#include "layout_check.h"
extern void fn_1_F5D94(void *);
struct fn_1_F65A0_Arg0;
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"
#include "rel/main_rel/game_task.h"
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

typedef struct {
	u32 pre[0x3D];
	u32 fF4;
	u32 fF8[0x22];
} Elem;
typedef struct lbl_1_bss_7F0C0_t {
    Elem elems[0x30];
    u8 pad_4800[0xb60];
} lbl_1_bss_7F0C0_t;
/* The objects of this TU, in retail order (MWCC lays uninitialised ones out in the order of their first use). */
typedef struct lbl_1_bss_7F0A0_t {
    u32 v00;
    u32 v04;
    u8 pad_8[0x18];
} lbl_1_bss_7F0A0_t;
lbl_1_bss_7F0A0_t lbl_1_bss_7F0A0;
Obj_1_bss_7F0C0 lbl_1_bss_7F0C0;
uptr lbl_1_bss_84420;

/* PAL (GFZP01) regional fragments of rel/main_rel/spline_d_b.c: the whole USA translation unit, compiled as USA compiles it (the data it defines fixes the section-base
   addressing), with every function outside the fragment's window (FZGX_LO..FZGX_HI, block indices) placed in .fzgxpool, which the link ignores.
   The device-marked blocks are copied with their markers. USA does not build this file. */
#ifndef FZGX_LO
#define FZGX_LO 1
#define FZGX_HI 0
#endif
#define FZGX_IN(i) ((i) >= FZGX_LO && (i) <= FZGX_HI)
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
__declspec(section ".fzgxpool")
static void spline_clear_7F0A0(void) {
    *(unsigned long long *)&lbl_1_bss_7F0A0.v00 = 0;
}
#if !FZGX_IN(0)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7870(void *value) {
    void *values[2];

    values[0] = value;
    values[1] = NULL;
    fn_1_F75D8((struct LightDesc_F75D8 **)values, 0, 1, 0);
}
#if !FZGX_IN(1)
__declspec(section ".fzgxpool")
#endif
void fn_1_F78AC(void *arg0) {
    fn_1_F75D8(arg0, 1, 0, 0);
}
#if !FZGX_IN(2)
__declspec(section ".fzgxpool")
#endif
void fn_1_F78D8(void *arg0) {
    fn_1_F75D8(arg0, 1, 0, 1);
}
#if !FZGX_IN(3)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F7904(void) {
    u8 buffer[0x5360];

    fn_1_F8918(&lbl_1_bss_718E0.pad_1A2[0x1e], buffer);
    return memcmp(buffer, &lbl_1_bss_7F0C0, 0x5360) != 0;
}
#if !FZGX_IN(4)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F7954(void) {
    u8 buffer[0x5360];
    u8 *workspace;

    workspace = (u8 *)&lbl_1_bss_718E0 + 0x1c0;
    fn_1_F8918(workspace, buffer);
    if (memcmp(buffer, &lbl_1_bss_7F0C0, 0x5360) == 0) {
        return 0;
    }
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    {
        extern s32 lbl_801A66B4;

        /* PAL (retail fn_1_F7954): the save records the current language (byte 0x86), which fn_1_F79C8 restores */
        ((u8 *)lbl_1_bss_84420)[0x86] = lbl_801A66B4;
    }
#endif
    fn_1_F85A0(&lbl_1_bss_7F0C0, workspace);
    return 1;
}
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern s32 lbl_801A66B4;
extern void fn_1_A08(s32 language);
#endif
#if !FZGX_IN(5)
__declspec(section ".fzgxpool")
#endif
void fn_1_F79C8(void) {
    fn_1_F8918(&lbl_1_bss_718E0.pad_1A2[0x1e], (u8 *)&lbl_1_bss_7F0C0);
    lbl_1_bss_84420 = (uptr)((u8 *)&lbl_1_bss_7F0C0 + 0x4b5c);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    {
        /* PAL restores the language the save holds (byte 0x86 of the save block) through fn_1_A08; retail passes the byte unchecked, so a save with a
           value above 4 indexes the language tables past their end. The host takes only 0..4 and treats anything else as no language to restore. */
        u8 saved = ((u8 *)lbl_1_bss_84420)[0x86];

        if (saved <= 4 && (s32)saved != lbl_801A66B4) {
            fn_1_A08(saved);
        }
    }
#endif
    lbl_1_data_414[0] = 0xffff;
}
extern void fn_1_F7B2C(void);
extern void fn_1_F7E88(void);
extern void fn_1_F8048(void);
extern void fn_1_F82E0(void);
extern void fn_1_F8A18(void);
extern void fn_1_F89C0(void);
extern void fn_1_F8B24(void);
extern void fn_1_F9C6C(void);
extern void fn_1_F9E4C(void);
extern void fn_1_F9D24(void);
extern void fn_1_F9DA4(void);
extern void fn_1_F9CD0(u8 index, u8 shift);
struct SplineTimeTable;
extern void fn_1_FA1D8(u32 arg0, u32 arg1, struct SplineTimeTable *table);
extern void fn_1_FA4D4(void);
extern void fn_1_FA61C(void);
extern u32 fn_800793D4(u8 *, u32, u32);
#if !FZGX_IN(6)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7A20(void) {
	
	s32 i;

	spline_clear_7F0A0();
	fn_800793D4((u8 *)&((lbl_1_bss_7F0C0_t *)&lbl_1_bss_7F0C0)->elems[0], 0, 0x5360);
	lbl_1_bss_84420 = (uptr)((u8 *)&((lbl_1_bss_7F0C0_t *)&lbl_1_bss_7F0C0)->elems[0] + 0x4B5C);
	fn_1_F7B2C();
	fn_1_F7E88();
	fn_1_F8048();
	fn_1_F82E0();
	fn_1_F8A18();
	fn_1_F89C0();
	fn_1_F8B24();
	fn_1_F9C6C();
	fn_1_F9E4C();
	fn_1_F9D24();
	fn_1_F9DA4();
	fn_1_F9CD0(0, 0);
	((lbl_1_bss_7F0C0_t *)&lbl_1_bss_7F0C0)->elems[0].fF4 = 0;
	*(u32 *)((u8 *)&((lbl_1_bss_7F0C0_t *)&lbl_1_bss_7F0C0)->elems[0] + 0x48F8) = 0;
	for (i = 0; i < 0x30; i++) {
		fn_1_FA1D8(i / 6, i % 6, (struct SplineTimeTable *)&((lbl_1_bss_7F0C0_t *)&lbl_1_bss_7F0C0)->elems[i].fF8);
	}
	((u8 *)lbl_1_bss_84420)[0] = 0x7C;
	((u8 *)lbl_1_bss_84420)[8] = 1;
	fn_1_FA4D4();
	fn_1_FA61C();
}
#if !FZGX_IN(7)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7B2C(void) {
    s16 i;

    for (i = 0; i < 0x29; i++) {
        if (fn_1_8D5F0(i) & (1u << 31)) {
            fn_1_F7CAC(i);
        }
    }
}
#if !FZGX_IN(8)
__declspec(section ".fzgxpool")
#endif
s16 fn_1_F7B80(void) {
    s16 i;
    s16 count;

    count = 0;
    for (i = 0; i < 0x29; i++) {
        if (fn_1_F7BE4(i) != 0) {
            count++;
        }
    }
    return count;
}
#if !FZGX_IN(9)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F7BE4(s16 arg0) {
    u64 t0;
    u64 flags;
    s32 v1;
    t0 = 1ULL << arg0;
    flags = lbl_1_bss_7F0C0.unk_0;
    if ((flags & t0) != 0) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    return v1;
}
#ifdef __MWERKS__
extern u64 __shl2i(u32, u32, s32);
#elif !defined(SPLINE_SHL2I)
#define SPLINE_SHL2I
extern u64 spline_shl2i(s64, s32) __asm__("__shl2i");
#define __shl2i(hi, lo, n) spline_shl2i((s64)(((u64)(hi) << 32) | (u32)(lo)), (n))
#endif
#if !FZGX_IN(10)
__declspec(section ".fzgxpool")
#endif
s16 fn_1_F7C48(s16 arg) {
    u64 mask = (u64)1 << arg;
    u64 bits = lbl_1_bss_7F0C0.unk_48;
    s16 ret;

    if (bits & mask) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#ifdef __MWERKS__
extern u64 __shl2i(u32, u32, s32);
#elif !defined(SPLINE_SHL2I)
#define SPLINE_SHL2I
extern u64 spline_shl2i(s64, s32) __asm__("__shl2i");
#define __shl2i(hi, lo, n) spline_shl2i((s64)(((u64)(hi) << 32) | (u32)(lo)), (n))
#endif
#if !FZGX_IN(11)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7CAC(s16 value) {
    u64 mask = (u64)1 << value;

    lbl_1_bss_7F0C0.unk_0 |= mask;
    lbl_1_bss_7F0C0.unk_48 &= ~mask;
}
#if !FZGX_IN(12)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7D18(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (!(fn_1_8D5F0(i) & 0x10000000)) {
            fn_1_F7F48(i);
        }
    }
}
#if !FZGX_IN(13)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7D6C(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (fn_1_8D5F0(i) & 0x10000000) {
            fn_1_F7F48(i);
        }
    }
}
enum {
    SIGN_BIT = (u32)1 << 31
};
#if !FZGX_IN(14)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7DC0(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (!(fn_1_14D6D8(i) & SIGN_BIT) &&
            !(fn_1_14D6D8(i) & 0x10000000)) {
            fn_1_F83F0(i);
        }
    }
}
#if !FZGX_IN(15)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7E24(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (fn_1_14D6D8(i) & ((u32)1 << 31)) {
            if (!(fn_1_14D6D8(i) & 0x10000000)) {
                fn_1_F83F0(i);
            }
        }
    }
}
#if !FZGX_IN(16)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7E88(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (fn_1_8D5F0(i) & 0x20000000) {
            fn_1_F7F48(i);
        }
    }
}
#if !FZGX_IN(17)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F7EDC(s16 value) {
    u64 result;
    u64 mask;

    result = (u64)1 << value;
    mask = lbl_1_bss_7F0C0.unk_0 | lbl_1_bss_7F0C0.unk_18;
    return (mask & result) != 0;
}
__declspec(section ".fzgxpool")
static inline s32 spline_flag_set(u64 mask, u64 bit) {
    s32 result = 0;
    if (mask & bit) {
        result = 1;
    }
    return result;
}
#if !FZGX_IN(18)
__declspec(section ".fzgxpool")
#endif
void fn_1_F7F48(s16 value) {
    Obj_1_bss_7F0C0 *p;
    u64 mask;
    u64 bit;

    bit = (u64)1 << value;
    p = (Obj_1_bss_7F0C0 *)&lbl_1_bss_7F0C0;
    mask = p->unk_0 | p->unk_18;
    if (0 == spline_flag_set(mask, bit)) {
        if ((fn_1_8D5F0(value) & 0x20000000) == 0) {
            lbl_1_bss_7F0C0.unk_48 |= bit;
        }
    }
    p->unk_18 |= bit;
}
#if !FZGX_IN(19)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8030(void) {
    lbl_1_bss_7F0C0.unk_48 = 0;
}
#if !FZGX_IN(20)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8048(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (fn_1_14D6D8(i) & 0x40000000) {
            fn_1_F8214(i);
        }
    }
}
#if !FZGX_IN(21)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F809C(s32 value) {
    s16 index;
    u64 mask;
    s32 result;

    index = value;
    if (index > 63) {
        index = value - 64;
        mask = (u64)1 << index;
        if (lbl_1_bss_7F0C0.unk_10 & mask) {
            return 1;
        }
        result = 0;
    } else {
        mask = (u64)1 << index;
        if (lbl_1_bss_7F0C0.unk_8 & mask) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}
#if !FZGX_IN(22)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F8158(s32 value) {
    u64 mask;
    if ((s16)value > 63) {
        mask = __shl2i(0, 1, (s16)(value - 64));
        return (lbl_1_bss_7F0C0.unk_58 & mask) ? 1 : 0;
    }
    mask = __shl2i(0, 1, (s16)value);
    return (lbl_1_bss_7F0C0.unk_50 & mask) ? 1 : 0;
}
#if !FZGX_IN(23)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8214(s16 value) {
    u64 mask;
    if (value > 63) {
        mask = 1ULL << (s16)(value - 64);
        lbl_1_bss_7F0C0.unk_10 |= mask;
        lbl_1_bss_7F0C0.unk_58 &= ~mask;
    } else {
        mask = 1ULL << value;
        lbl_1_bss_7F0C0.unk_8 |= mask;
        lbl_1_bss_7F0C0.unk_50 &= ~mask;
    }
}
#if !FZGX_IN(24)
__declspec(section ".fzgxpool")
#endif
void fn_1_F82E0(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (fn_1_14D6D8(i) & 0x20000000) {
            fn_1_F83F0(i);
        }
    }
}
#if !FZGX_IN(25)
__declspec(section ".fzgxpool")
#endif
int fn_1_F8334(s16 value) {
    u64 mask;

    if (value > 0x3f) {
        mask = 1ULL << (s16)(value - 0x40);
        return (lbl_1_bss_7F0C0.unk_28 & mask) != 0 ? 1 : 0;
    }

    mask = 1ULL << value;
    return (lbl_1_bss_7F0C0.unk_20 & mask) != 0 ? 1 : 0;
}
extern int fn_1_14D6D8(s16);
__declspec(section ".fzgxpool")
static int test_bits(u64 bits) {
    if (bits != 0) {
        return 1;
    }
    return 0;
}
#if !FZGX_IN(26)
__declspec(section ".fzgxpool")
#endif
void fn_1_F83F0(s16 arg0) {
    int v5 = 0;
    int v0;
    u64 mask;

    if (arg0 > 63) {
        mask = 1ULL << (s16)(arg0 - 64);
        v0 = test_bits(lbl_1_bss_7F0C0.unk_28 & mask);
    } else {
        mask = 1ULL << arg0;
        v0 = test_bits(lbl_1_bss_7F0C0.unk_20 & mask);
    }
    if (v0 == 0) {
        if ((fn_1_14D6D8(arg0) & 0x20000000) == 0) {
            v5 = 1;
        }
    }
    if (arg0 > 63) {
        mask = 1ULL << (s16)(arg0 - 64);
        lbl_1_bss_7F0C0.unk_28 |= mask;
        if (v5 == 1) {
            lbl_1_bss_7F0C0.unk_58 |= mask;
        }
    } else {
        mask = 1ULL << arg0;
        lbl_1_bss_7F0C0.unk_20 |= mask;
        if (v5 == 1) {
            lbl_1_bss_7F0C0.unk_50 |= mask;
        }
    }
}
#if !FZGX_IN(27)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8580(void) {
    lbl_1_bss_7F0C0.unk_58 = 0;
    lbl_1_bss_7F0C0.unk_50 = 0;
}
extern u32 OSGetTick(void);
extern u32 lbl_801A63C0;
__declspec(section ".fzgxpool")
static s32 next_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
    return (lbl_801A63C0 >> 16) & 0x7fff;
}
__declspec(section ".fzgxpool")
static s32 rand_index(void) {
    return next_rand() % 32;
}
#if !FZGX_IN(28)
__declspec(section ".fzgxpool")
#endif
void fn_1_F85A0(Obj_1_bss_7F0C0 *save, u8 *dst) {
    u8 order[32];
    u8 *src;
    u8 *hdr;
    u8 *out;
    u32 tick;
    u32 key;
    u32 i;
    u32 tmp;  /* u32, not u8: a u8 swaps tmp's and a's registers */
    u8 a;
    u8 b;

    tick = OSGetTick();
    key = (tick >> 14) + (tick << 18);
    lbl_801A63C0 = key ^ 0xcae87fb5;
    for (i = 0; i < 32; i++) {
        order[i] = i;
    }
    for (i = 0; i < 100; i++) {
        a = rand_index();
        b = rand_index();
        tmp = order[a];
        order[a] = order[b];
        order[b] = tmp;
    }
    /* tick is reused for the shuffled key: a fresh local takes a saved register that retail gives key */
    tick = 0;
    for (i = 0; i < 32; i++) {
        tick += ((key & (1 << order[i])) >> order[i]) << i;
    }
    src = (u8 *)save;
    hdr = src + 0x60;
    *(u32 *)hdr = tick;
    lbl_801A63C0 = tick ^ 0xcae87fb5;
    out = dst;
    for (i = 0; i < 0x5360; i++) {
        if (src < hdr || hdr + 4 <= src) {
            *out = *src ^ (next_rand() % 255 + 1);
        } else {
            *out = *src;
        }
        src++;
        out++;
    }
}
extern u32 lbl_801A63C0;
#if !FZGX_IN(29)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8918(u8 *src, u8 *dst) {
    u8 *hdr = src + 0x60;
    u32 seed = *(u32 *)hdr ^ 0xcae87fb5;
    s32 value;
    u32 i;

    lbl_801A63C0 = seed;
    for (i = 0; i < 0x5360; i++) {
        if (src < hdr || hdr + 4 <= src) {
            seed = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
            lbl_801A63C0 = seed;
            value = (seed >> 16) & 0x7fff;
            *dst = *src ^ (value % 255 + 1);
        } else {
            *dst = *src;
        }
        src++;
        dst++;
    }
}
#if !FZGX_IN(30)
__declspec(section ".fzgxpool")
#endif
void fn_1_F89C0(void) {
    fn_1_F8A04();
    fn_1_F8A90();
}
#if !FZGX_IN(31)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F89E4(u8 value) {
    /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
    return __rlwnm(((u32 *)&lbl_1_bss_7F0C0)[4672], (value + 1) & 0x1f, 31, 31);
}
#if !FZGX_IN(32)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8A04(void) {
    ((u32 *)&lbl_1_bss_7F0C0)[4672] = 0;
}
#if !FZGX_IN(33)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8A18(void) {
    fn_1_F8A7C();
}
#if !FZGX_IN(34)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_F8A38(u32 value) {
    /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
    return __rlwnm(((u32 *)&lbl_1_bss_7F0C0)[4673], ((value & 0xff) + 1) & 0x1f, 31, 31);
}
#if !FZGX_IN(35)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8A58(u32 value) {
    ((u32 *)&lbl_1_bss_7F0C0)[4673] |= 0x80000000u >> (value & 0xff);
}
#if !FZGX_IN(36)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8A7C(void) {
    ((u32 *)&lbl_1_bss_7F0C0)[4673] = 0;
}
#if !FZGX_IN(37)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8A90(void) {
    u32 i;

    for (i = 0; (i & 0xff) < 6; i++) {
        fn_1_F8AFC(i);
    }
}
#if !FZGX_IN(38)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8AD4(u32 value) {
    u32* state_word = (u32*)((u8*)&lbl_1_bss_7F0C0 + 0x4900);

    *state_word |= 0x80000000u >> ((value & 0xff) + 0x10);
}
struct fn_1_F8AFC_lbl_1_bss_7F0C0 {
    u8 pad_0[0x4900];
    u32 unk_4900;
};
#if !FZGX_IN(39)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8AFC(u32 arg0) {
    u32 v0;
    v0 = ((struct fn_1_F8AFC_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0)->unk_4900;
    ((struct fn_1_F8AFC_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0)->unk_4900 = (v0 & ~((u32)0x80000000 >> ((arg0 & 0xFF) + 16)));
}
#if !FZGX_IN(40)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8B24(void) {
    fn_1_F8B64();
    fn_1_F8BA8();
    fn_1_F8B7C();
    fn_1_F8BD4();
}
#if !FZGX_IN(41)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8B50(void) {
    *(u32 *)((u8 *)&lbl_1_bss_7F0C0 + 0x4910) = 1;
}
#if !FZGX_IN(42)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8B64(void) {
    ((u32 *)&lbl_1_bss_7F0C0)[4676] = 0;
    ((u32 *)&lbl_1_bss_7F0C0)[4677] = 0;
}
#if !FZGX_IN(43)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8B7C(void) {
    fn_1_F8C28(0x80000000u);
    fn_1_F8C28(0x40000000u);
}
#if !FZGX_IN(44)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8BA8(void) {
    fn_1_F8CCC(0x80000000u);
    fn_1_F8CCC(0x40000000u);
}
#if !FZGX_IN(45)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8BD4(void) {
    fn_1_F8CA0(0);
    fn_1_F8CA0(1);
}
#if !FZGX_IN(46)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8C00(s32 value) {
    value *= 2;
    (&lbl_1_bss_7F0C0.unk_104)[4676 - 65] |= (((u32)1 << 31) >> (31 - value));
}
#if !FZGX_IN(47)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8C28(s32 value) {
    value *= 2;
    (&lbl_1_bss_7F0C0.unk_104)[4676 - 65] &= ~(((u32)1 << 31) >> (31 - value));
}
struct fn_1_F8C50_lbl_1_bss_7F0C0 {
    u8 pad_0[0x4910];
    u32 unk_4910;
};
#if !FZGX_IN(48)
__declspec(section ".fzgxpool")
#endif
u8 fn_1_F8C50(s32 arg0) {
    u32 shift = 32 - (arg0 * 2);
    u32 value = ((struct fn_1_F8C50_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0)->unk_4910;
    shift &= 31;
    /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
    return __rlwnm(value, shift, 31, 31);
}
#if !FZGX_IN(49)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8C74(s32 value) {
    value *= 2;
    *((u32*)((u8*)&lbl_1_bss_7F0C0 + 0x4910)) |= (((u32)1 << 31) >> (31 - (value + 1)));
}
#if !FZGX_IN(50)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8CA0(s32 value) {
    value *= 2;
    ((u32 *)&lbl_1_bss_7F0C0)[4676] &= ~(((u32)1 << 31) >> (31 - (value + 1)));
}
#if !FZGX_IN(51)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8CCC(s32 value) {
    ((u32 *)&lbl_1_bss_7F0C0)[4677] &= ~(((u32)1 << 31) >> (31 - value));
}
struct Spline_Bss_4914 {
    u8 pad[0x4914];
    u32 val;
};
#if !FZGX_IN(52)
__declspec(section ".fzgxpool")
#endif
u8 fn_1_F8CF0(s32 shift) {
    u32 val = ((struct Spline_Bss_4914 *)&lbl_1_bss_7F0C0)->val;
    /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
    return __rlwnm(val, (32 - shift) & 0x1F, 31, 31);
}
#if !FZGX_IN(53)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_F8D10(void) {
    u32 value = 99999;

    if (((u32 *)&lbl_1_bss_7F0C0)[4670] > value) {
        ((u32 *)&lbl_1_bss_7F0C0)[4670] = value;
    }
    return ((u32 *)&lbl_1_bss_7F0C0)[4670];
}
#if !FZGX_IN(54)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8D38(u32 value) {
    if (value > 0x1869F) {
        value = 0x1869F;
    }
    ((u32 *)&lbl_1_bss_7F0C0)[4670] = value;
}
typedef struct { s16 unk_0, unk_2, unk_4, unk_6, unk_8; } fn_1_F9028_Element;
typedef struct { fn_1_F9028_Element elements[44]; } fn_1_F9028_Table;
extern const fn_1_F9028_Table lbl_1_rodata_6E38;
extern void fn_80008BA8(void *, const void *, u32);
#if !FZGX_IN(55)
__declspec(section ".fzgxpool")
#endif
void fn_1_F8D5C(s16 index, fn_1_F9028_Element *dst) {
    fn_1_F9028_Table loc_8;

    loc_8 = lbl_1_rodata_6E38;
    fn_80008BA8(dst, &loc_8.elements[index], 10);
}
struct Table {
    const char *values[4][6];
};
#if !FZGX_IN(56)
__declspec(section ".fzgxpool")
#endif
char *fn_1_F8DC4(s16 index0, s16 index1, void *arg0) {
    struct Table table;

    table = lbl_1_rodata_6FF0;
    return strcpy(arg0, table.values[index0][index1]);
}
#include "rel/main_rel/burner.h"
#include "rel/main_rel/game_mode.h"
typedef struct {
    const char *entries[44][6];
} StringTable;
extern const StringTable lbl_1_rodata_7050;
extern int sprintf(char *buffer, const char *format, ...);
#if !FZGX_IN(57)
__declspec(section ".fzgxpool")
#endif
char *fn_1_F8E30(s16 index, s16 category, char *buffer) {
    StringTable table_a = lbl_1_rodata_7050;
    fn_1_F9028_Table table_b = lbl_1_rodata_6E38;
    s16 result[5];
    int idx = index;

    fn_80008BA8(result, &table_b.elements[idx], 10);

    switch (result[1]) {
    case 3:
        switch (category) {
        case 5:
            sprintf(buffer, table_a.entries[idx][category],
                    ((const char **)lbl_1_data_2AB54)[result[3]]);
            break;
        default:
            sprintf(buffer, table_a.entries[idx][category],
                    ((const char **)lbl_1_data_2AA24)[result[3]]);
            break;
        }
        break;
    case 1:
        sprintf(buffer, table_a.entries[idx][category],
                ((const char *(*)[6])lbl_1_data_2BD54)[result[3]][category]);
        break;
    case 2:
        sprintf(buffer, table_a.entries[idx][category],
                ((const char *(*)[6])lbl_1_data_2BD54)[result[4]][category]);
        break;
    default:
        strcpy(buffer, table_a.entries[idx][category]);
        break;
    }
    return buffer;
}
extern s32 fn_1_F9CA0(u8 arg0, u8 arg1);
extern s32 fn_1_F21B8(s16);
__declspec(section ".fzgxpool")
static s16 fn_1_F9028_find_element_by_unk2(s16 unk_2, s16 nth) {
    fn_1_F9028_Element elem;
    s16 i;
    s16 count;

    i = 0;
    count = 0;
    for (; i < 44; i++) {
        fn_1_F8D5C(i, &elem);
        if (elem.unk_2 == unk_2) {
            if (count == nth) {
                return i;
            }
            count++;
        }
    }
    return -1;
}
__declspec(section ".fzgxpool")
static s16 fn_1_F9028_get_element_index_in_unk2_group(s16 index) {
    fn_1_F9028_Element elem;
    s16 i;

    fn_1_F8D5C(index, &elem);
    for (i = 0; ; i++) {
        if (fn_1_F9028_find_element_by_unk2(elem.unk_2, i) == index) {
            return i;
        }
    }
}
__declspec(section ".fzgxpool")
static s32 check_case2(s16 arg) {
    return fn_1_F21B8(arg) != 0;
}
#if !FZGX_IN(58)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F9028(s16 arg0) {
    s32 ret = 0;
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        ret = fn_1_F9CA0(0, group_idx);
        break;
    case 1:
        /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
        ret = __rlwnm(((u32 *)&lbl_1_bss_7F0C0)[4672], ((u8)group_idx + 1) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = check_case2(elem.unk_8);
        break;
    case 3:
        /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
        ret = (u8)__rlwnm(((u32 *)&lbl_1_bss_7F0C0)[4677], (32 - group_idx) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
extern s32 fn_1_F9D44(u8 index);
extern s32 ghost_test_record_flag0(s16 value);
#if !FZGX_IN(59)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F9244(s16 arg0) {
    s32 ret = 0;
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        ret = fn_1_F9D44(group_idx) ? 1 : 0;
        break;
    case 1:
        /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
        ret = __rlwnm(((u32 *)&lbl_1_bss_7F0C0)[4673], ((u8)group_idx + 1) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = ghost_test_record_flag0(elem.unk_8) ? 1 : 0;
        break;
    case 3:
        /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
        ret = (u8)__rlwnm(((u32 *)&lbl_1_bss_7F0C0)[4676], (32 - group_idx * 2) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
extern void fn_1_F9CD0(u8 index, u8 shift);
extern void ghost_set_record_flag2(s16 value);
#if !FZGX_IN(60)
__declspec(section ".fzgxpool")
#endif
void fn_1_F946C(s16 arg0) {
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        fn_1_F9CD0(0, group_idx);
        break;
    case 1:
        ((u32 *)&lbl_1_bss_7F0C0)[4672] |= 0x80000000 >> (u8)group_idx;
        break;
    case 2:
        ghost_set_record_flag2(elem.unk_8);
        break;
    case 3:
        ((u32 *)&lbl_1_bss_7F0C0)[4677] |= 0x80000000 >> (31 - group_idx);
        break;
    }
}
extern s32 fn_1_F9DC4(u8 index);
extern s32 fn_1_F210C(s16 value);
#if !FZGX_IN(61)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F965C(s16 arg0) {
    s32 ret = 0;
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        ret = fn_1_F9DC4(group_idx) ? 1 : 0;
        break;
    case 1:
        /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
        ret = (u8)__rlwnm(((u32 *)&lbl_1_bss_7F0C0)[4672], ((u8)group_idx + 0x11) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = !fn_1_F210C(elem.unk_8);
        break;
    case 3:
        /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
        ret = (u8)__rlwnm(((u32 *)&lbl_1_bss_7F0C0)[4676], (32 - (group_idx * 2 + 1)) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
extern void fn_1_F9E10(u8 index);
extern void ghost_set_record_flag1(s16 value);
#if !FZGX_IN(62)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9888(s16 arg0) {
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        fn_1_F9E10(group_idx);
        break;
    case 1:
        {
            u32 mask = 0x80000000 >> ((u8)group_idx + 16);
            ((u32 *)&lbl_1_bss_7F0C0)[4672] &= ~mask;
        }
        break;
    case 2:
        ghost_set_record_flag1(elem.unk_8);
        break;
    case 3:
        {
            u32 mask = 0x80000000 >> (31 - (group_idx * 2 + 1));
            ((u32 *)&lbl_1_bss_7F0C0)[4676] &= ~mask;
        }
        break;
    }
}
#if !FZGX_IN(63)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9A80(void) {
    s16 i;

    fn_1_F9E38();
    for (i = 0; i < 2; i++) {
        ((u32 *)&lbl_1_bss_7F0C0)[4676] &= ~(0x80000000 >> (31 - (i * 2 + 1)));
    }
    for (i = 0; i < 6; i++) {
        ((u32 *)&lbl_1_bss_7F0C0)[4672] &= ~(0x80000000 >> (i + 16));
    }
    /* retail stores the word a seventh time with no new bit cleared */
    ((u32 *)&lbl_1_bss_7F0C0)[4672] &= ~0xFC00;

    for (i = 0; i < 44; i++) {
        fn_1_F9028_Element elem;
        s16 group_idx;

        fn_1_F8D5C(i, &elem);
        group_idx = fn_1_F9028_get_element_index_in_unk2_group(i);
        switch (elem.unk_2) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            if (ghost_test_record_flag0(elem.unk_8)) {
                ghost_set_record_flag1(elem.unk_8);
            }
            break;
        case 3:
            break;
        }
    }
}
#if !FZGX_IN(64)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9C6C(void) {
    fn_1_F9D04(0);
    fn_1_F9D04(1);
    fn_1_F9D04(2);
}
#if !FZGX_IN(65)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F9CA0(u8 arg0, u8 arg1) {
    return (&lbl_1_bss_7F0C0.unk_64)[arg0 * 0x18] & ((0x10000 + -32768) >> arg1);
}
#if !FZGX_IN(66)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9CD0(u8 index, u8 shift) {
    u16 *flags = &lbl_1_bss_7F0C0.unk_64;
    flags[index * 0x18] |= 0x8000 >> shift;
}
#if !FZGX_IN(67)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9D04(u8 index) {
    (&lbl_1_bss_7F0C0.unk_64)[index * 0x18] = 0;
}
#if !FZGX_IN(68)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9D24(void) {
    fn_1_F9D90();
}
#if !FZGX_IN(69)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F9D44(u8 index) {
    return lbl_1_bss_7F0C0.unk_68 & (0x8000 >> index);
}
#if !FZGX_IN(70)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9D68(u32 arg) {
    lbl_1_bss_7F0C0.unk_68 |= 0x8000 >> (arg & 0xff);
}
#if !FZGX_IN(71)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9D90(void) {
    lbl_1_bss_7F0C0.unk_68 = 0;
}
#if !FZGX_IN(72)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9DA4(void) {
    fn_1_F9E38();
}
#if !FZGX_IN(73)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F9DC4(u8 index) {
    return lbl_1_bss_7F0C0.unk_6A & (0x8000 >> index);
}
#if !FZGX_IN(74)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9DE8(u32 param) {
    lbl_1_bss_7F0C0.unk_6A |= 0x8000 >> (param & 0xFF);
}
#if !FZGX_IN(75)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9E10(u8 index) {
    lbl_1_bss_7F0C0.unk_6A &= ~(0x8000 >> index);
}
#if !FZGX_IN(76)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9E38(void) {
    lbl_1_bss_7F0C0.unk_6A = 0;
}
#if !FZGX_IN(77)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9E4C(void) {
    fn_1_F9EE4(0);
    fn_1_F9EE4(1);
    fn_1_F9EE4(2);
}
#if !FZGX_IN(78)
__declspec(section ".fzgxpool")
#endif
s32 fn_1_F9E80(u8 arg0, u8 arg1) {
    return (&lbl_1_bss_7F0C0.unk_66)[arg0 * 0x18] & ((0x10000 + -32768) >> arg1);
}
#if !FZGX_IN(79)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_F9EB0(u8 arg0, u8 arg1) {
    u32 v0;
    v0 = (0x10000 + -32768);
    (&lbl_1_bss_7F0C0.unk_66)[arg0 * 0x18] = (&lbl_1_bss_7F0C0.unk_66)[arg0 * 0x18] | ((s32)v0 >> arg1);
    return v0;
}
#if !FZGX_IN(80)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9EE4(s32 arg0) {
    *(u16 *)((u8 *)&lbl_1_bss_7F0C0 + ((arg0 & 0xFF) * 0x30) + 0x66) = 0;
    fn_80008BEC((u8 *)&lbl_1_bss_7F0C0 + ((arg0 & 0xFF) * 0x30) + 0x6C, 0, 0x28);
}
#if !FZGX_IN(81)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9F2C(u8 a, u8 b, u8 c, u8 d) {
    s32 index;

    if (a >= 0x29) {
        return;
    }
    if (b >= 4) {
        return;
    }
    if (c >= 5) {
        return;
    }
    if (d >= 5) {
        return;
    }

    index = b * 20 + a * 100 + c * 4 + d;
    lbl_1_bss_7F0C0.pad_25A[0x4956 - 0x25A + index / 8] |= 1 << (index % 8);
}
#if !FZGX_IN(82)
__declspec(section ".fzgxpool")
#endif
void fn_1_F9FB4(void) {
    uptr ptr = lbl_1_bss_84420;

    if ((*(u8 *)(ptr + 0x1) & 1) == 0) {
        *(u8 *)(ptr + 0x1) |= 2;
    }

    ptr = lbl_1_bss_84420;
    *(u8 *)(ptr + 0x1) |= 1;
}
#if !FZGX_IN(83)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_F9FEC(void) {
    uptr ptr = lbl_1_bss_84420;
    return (*(u8 *)(ptr + 0x1)) & 1;
}
#if !FZGX_IN(84)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_FA004(void) {
    uptr ptr = lbl_1_bss_84420;
    return (*(u8 *)(ptr + 0x1)) & 2;
}
struct fn_1_FA01C_lbl_1_bss_84420 {
    uptr unk_0;
};
#if !FZGX_IN(85)
__declspec(section ".fzgxpool")
#endif
uptr fn_1_FA01C(void) {
    uptr v0;
    v0 = ((struct fn_1_FA01C_lbl_1_bss_84420 *)&lbl_1_bss_84420)->unk_0;
    *(u8 *)((u8 *)v0 + 1) = (*(u8 *)((u8 *)v0 + 1) & 0xFFFFFFFD);
    return v0;
}
#if !FZGX_IN(86)
__declspec(section ".fzgxpool")
#endif
void fn_1_FA038(void) {
    uptr ptr = lbl_1_bss_84420;

    if ((*(u8 *)(ptr + 2) & 1) == 0) {
        *(u8 *)(ptr + 2) |= 2;
    }

    ptr = lbl_1_bss_84420;
    *(u8 *)(ptr + 2) |= 1;
}
#if !FZGX_IN(87)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_FA070(void) {
    uptr ptr = lbl_1_bss_84420;
    // Test the object's low flag bit.
    return (*(u8 *)(ptr + 2)) & 1;
}
#if !FZGX_IN(88)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_FA088(void) {
    uptr ptr = lbl_1_bss_84420;
    return (*(u8 *)(ptr + 2)) & 2;
}
struct fn_1_FA0A0_lbl_1_bss_84420 {
    uptr unk_0;
};
#if !FZGX_IN(89)
__declspec(section ".fzgxpool")
#endif
uptr fn_1_FA0A0(void) {
    uptr v0;
    v0 = ((struct fn_1_FA0A0_lbl_1_bss_84420 *)&lbl_1_bss_84420)->unk_0;
    *(u8 *)((u8 *)v0 + 2) = (*(u8 *)((u8 *)v0 + 2) & 0xFFFFFFFD);
    return v0;
}
typedef struct {
    u8 pad_0[0x4900];
    u32 flags;
} SplineGlobalState;
#if !FZGX_IN(90)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_FA0BC(s32 mode) {
    if (mode == 1) {
        u32 flags = ((SplineGlobalState *)&lbl_1_bss_7F0C0)->flags;
        s16 i;

        for (i = 1; i < 6; i++) {
            /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
            if (__rlwnm(flags, ((((u8)i) + 1) & 0x1f), 31, 31) == 0) {
                return 0;
            }
        }
        return 1;
    } else {
        u32 flags = ((SplineGlobalState *)&lbl_1_bss_7F0C0)->flags;
        s16 i;

        for (i = 0; i < 6; i++) {
            /* variable-count rlwnm bit test: the `__rlwnm` intrinsic, taken as original code (owner, 2026-12-08); no C spelling emits rlwnm (24 measured) */
            if (__rlwnm(flags, ((((u8)i) + 1) & 0x1f), 31, 31) != 0) {
                return 1;
            }
        }
        return 0;
    }
}
#if !FZGX_IN(91)
__declspec(section ".fzgxpool")
#endif
void fn_1_FA154(u32 byte_index, u32 bit_index) {
    u32 index;
    uptr ptr;
    u32 bit;
    uptr addr;
    index = byte_index & 0xff;
    ptr = lbl_1_bss_84420;
    bit = bit_index & 0xff;
    addr = ptr;
    addr = addr + index;
    *(u8 *)(3 + addr) |= 1 << bit;
}
#if !FZGX_IN(92)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_FA180(u8 arg0, u8 arg1) {
    u8 *ptr = (u8 *)lbl_1_bss_84420;
    u32 bit = 1 << arg1;
    u32 val = (ptr + arg0)[3];
    return val & bit;
}
#if !FZGX_IN(93)
__declspec(section ".fzgxpool")
#endif
u32 fn_1_FA1A8(u32 arg0) {
    u32 t0;
    t0 = fn_1_FA69C((s16)arg0);
    return (((-t0) | t0) >> 31);
}

/* fzgx:begin fn_1_F7870 */
/* fzgx:end fn_1_F7870 */

/* fzgx:begin fn_1_F78AC */
/* fzgx:end fn_1_F78AC */

/* fzgx:begin fn_1_F78D8 */
/* fzgx:end fn_1_F78D8 */

/* fzgx:begin fn_1_F7904 */
/* fzgx:end fn_1_F7904 */

/* fzgx:begin fn_1_F7954 */
/* fzgx:end fn_1_F7954 */

/* fzgx:begin fn_1_F79C8 */
/* fzgx:end fn_1_F79C8 */

/* fzgx:begin fn_1_F7A20 */
/* fzgx:end fn_1_F7A20 */

/* fzgx:begin fn_1_F7B2C */
/* fzgx:end fn_1_F7B2C */

/* fzgx:begin fn_1_F7B80 */
/* fzgx:end fn_1_F7B80 */

/* fzgx:begin fn_1_F7BE4 */
/* fzgx:end fn_1_F7BE4 */

/* fzgx:begin fn_1_F7C48 */
/* fzgx:end fn_1_F7C48 */

/* fzgx:begin fn_1_F7CAC */
/* fzgx:end fn_1_F7CAC */

/* fzgx:begin fn_1_F7D18 */
/* fzgx:end fn_1_F7D18 */

/* fzgx:begin fn_1_F7D6C */
/* fzgx:end fn_1_F7D6C */

/* fzgx:begin fn_1_F7DC0 */
/* fzgx:end fn_1_F7DC0 */

/* fzgx:begin fn_1_F7E24 */
/* fzgx:end fn_1_F7E24 */

/* fzgx:begin fn_1_F7E88 */
/* fzgx:end fn_1_F7E88 */

/* fzgx:begin fn_1_F7EDC */
/* fzgx:end fn_1_F7EDC */

/* fzgx:begin fn_1_F7F48 */
/* fzgx:end fn_1_F7F48 */

/* fzgx:begin fn_1_F8030 */
/* fzgx:end fn_1_F8030 */

/* fzgx:begin fn_1_F8048 */
/* fzgx:end fn_1_F8048 */

/* fzgx:begin fn_1_F809C */
/* fzgx:end fn_1_F809C */

/* fzgx:begin fn_1_F8158 */
/* fzgx:end fn_1_F8158 */

/* fzgx:begin fn_1_F8214 */
/* fzgx:end fn_1_F8214 */

/* fzgx:begin fn_1_F82E0 */
/* fzgx:end fn_1_F82E0 */

/* fzgx:begin fn_1_F8334 */
/* fzgx:end fn_1_F8334 */

/* fzgx:begin fn_1_F83F0 */
/* fzgx:end fn_1_F83F0 */

/* fzgx:begin fn_1_F8580 */
/* fzgx:end fn_1_F8580 */

/* fzgx:begin fn_1_F85A0 */
/* fzgx:end fn_1_F85A0 */

/* fzgx:begin fn_1_F8918 */
/* fzgx:end fn_1_F8918 */

/* fzgx:begin fn_1_F89C0 */
/* fzgx:end fn_1_F89C0 */

/* fzgx:begin fn_1_F89E4 */
/* fzgx:end fn_1_F89E4 */

/* fzgx:begin fn_1_F8A04 */
/* fzgx:end fn_1_F8A04 */

/* fzgx:begin fn_1_F8A18 */
/* fzgx:end fn_1_F8A18 */

/* fzgx:begin fn_1_F8A38 */
/* fzgx:end fn_1_F8A38 */

/* fzgx:begin fn_1_F8A58 */
/* fzgx:end fn_1_F8A58 */

/* fzgx:begin fn_1_F8A7C */
/* fzgx:end fn_1_F8A7C */

/* fzgx:begin fn_1_F8A90 */
/* fzgx:end fn_1_F8A90 */

/* fzgx:begin fn_1_F8AD4 */
/* fzgx:end fn_1_F8AD4 */

/* fzgx:begin fn_1_F8AFC */
/* fzgx:end fn_1_F8AFC */

/* fzgx:begin fn_1_F8B24 */
/* fzgx:end fn_1_F8B24 */

/* fzgx:begin fn_1_F8B50 */
/* fzgx:end fn_1_F8B50 */

/* fzgx:begin fn_1_F8B64 */
/* fzgx:end fn_1_F8B64 */

/* fzgx:begin fn_1_F8B7C */
/* fzgx:end fn_1_F8B7C */

/* fzgx:begin fn_1_F8BA8 */
/* fzgx:end fn_1_F8BA8 */

/* fzgx:begin fn_1_F8BD4 */
/* fzgx:end fn_1_F8BD4 */

/* fzgx:begin fn_1_F8C00 */
/* fzgx:end fn_1_F8C00 */

/* fzgx:begin fn_1_F8C28 */
/* fzgx:end fn_1_F8C28 */

/* fzgx:begin fn_1_F8C50 */
/* fzgx:end fn_1_F8C50 */

/* fzgx:begin fn_1_F8C74 */
/* fzgx:end fn_1_F8C74 */

/* fzgx:begin fn_1_F8CA0 */
/* fzgx:end fn_1_F8CA0 */

/* fzgx:begin fn_1_F8CCC */
/* fzgx:end fn_1_F8CCC */

/* fzgx:begin fn_1_F8CF0 */
/* fzgx:end fn_1_F8CF0 */

/* fzgx:begin fn_1_F8D10 */
/* fzgx:end fn_1_F8D10 */

/* fzgx:begin fn_1_F8D38 */
/* fzgx:end fn_1_F8D38 */

/* fzgx:begin fn_1_F8D5C */
/* fzgx:end fn_1_F8D5C */

/* fzgx:begin fn_1_F8DC4 */
/* fzgx:end fn_1_F8DC4 */

/* fzgx:begin fn_1_F8E30 */
/* fzgx:end fn_1_F8E30 */

/* fzgx:begin fn_1_F9028 */
/* fzgx:end fn_1_F9028 */

/* fzgx:begin fn_1_F9244 */
/* fzgx:end fn_1_F9244 */

/* fzgx:begin fn_1_F946C */
/* fzgx:end fn_1_F946C */

/* fzgx:begin fn_1_F965C */
/* fzgx:end fn_1_F965C */

/* fzgx:begin fn_1_F9888 */
/* fzgx:end fn_1_F9888 */

/* fzgx:begin fn_1_F9A80 */
/* fzgx:end fn_1_F9A80 */

/* fzgx:begin fn_1_F9C6C */
/* fzgx:end fn_1_F9C6C */

/* fzgx:begin fn_1_F9CA0 */
/* fzgx:end fn_1_F9CA0 */

/* fzgx:begin fn_1_F9CD0 */
/* fzgx:end fn_1_F9CD0 */

/* fzgx:begin fn_1_F9D04 */
/* fzgx:end fn_1_F9D04 */

/* fzgx:begin fn_1_F9D24 */
/* fzgx:end fn_1_F9D24 */

/* fzgx:begin fn_1_F9D44 */
/* fzgx:end fn_1_F9D44 */

/* fzgx:begin fn_1_F9D68 */
/* fzgx:end fn_1_F9D68 */

/* fzgx:begin fn_1_F9D90 */
/* fzgx:end fn_1_F9D90 */

/* fzgx:begin fn_1_F9DA4 */
/* fzgx:end fn_1_F9DA4 */

/* fzgx:begin fn_1_F9DC4 */
/* fzgx:end fn_1_F9DC4 */

/* fzgx:begin fn_1_F9DE8 */
/* fzgx:end fn_1_F9DE8 */

/* fzgx:begin fn_1_F9E10 */
/* fzgx:end fn_1_F9E10 */

/* fzgx:begin fn_1_F9E38 */
/* fzgx:end fn_1_F9E38 */

/* fzgx:begin fn_1_F9E4C */
/* fzgx:end fn_1_F9E4C */

/* fzgx:begin fn_1_F9E80 */
/* fzgx:end fn_1_F9E80 */

/* fzgx:begin fn_1_F9EB0 */
/* fzgx:end fn_1_F9EB0 */

/* fzgx:begin fn_1_F9EE4 */
/* fzgx:end fn_1_F9EE4 */

/* fzgx:begin fn_1_F9F2C */
/* fzgx:end fn_1_F9F2C */

/* fzgx:begin fn_1_F9FB4 */
/* fzgx:end fn_1_F9FB4 */

/* fzgx:begin fn_1_F9FEC */
/* fzgx:end fn_1_F9FEC */

/* fzgx:begin fn_1_FA004 */
/* fzgx:end fn_1_FA004 */

/* fzgx:begin fn_1_FA01C */
/* fzgx:end fn_1_FA01C */

/* fzgx:begin fn_1_FA038 */
/* fzgx:end fn_1_FA038 */

/* fzgx:begin fn_1_FA070 */
/* fzgx:end fn_1_FA070 */

/* fzgx:begin fn_1_FA088 */
/* fzgx:end fn_1_FA088 */

/* fzgx:begin fn_1_FA0A0 */
/* fzgx:end fn_1_FA0A0 */

/* fzgx:begin fn_1_FA0BC */
/* fzgx:end fn_1_FA0BC */

/* fzgx:begin fn_1_FA154 */
/* fzgx:end fn_1_FA154 */

/* fzgx:begin fn_1_FA180 */
/* fzgx:end fn_1_FA180 */

/* fzgx:begin fn_1_FA1A8 */
/* fzgx:end fn_1_FA1A8 */

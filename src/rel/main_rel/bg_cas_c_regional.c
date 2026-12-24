/* Previously matched Japan/PAL units of bg_cas_c.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "rel/main_rel/bg_cas.h"





Obj_1_bss_84428 lbl_1_bss_84428;

Obj_1_data_3EED0 lbl_1_data_3EED0 = {
    0x00U,
    0x01U,
    0x03U,
    0x02U,
    {0x3FU, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x05U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x06U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x04U, 0x06U, 0x07U, 0x05U, 0xBFU, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x03U, 0x07U, 0x06U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBFU, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x05U, 0x07U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBFU, 0x80U, 0x00U, 0x00U}
};

f32 lbl_1_data_3EF30[24] = {
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, -1.0f,
    1.0f, -1.0f, 1.0f,
    1.0f, -1.0f, -1.0f,
    -1.0f, 1.0f, 1.0f,
    -1.0f, 1.0f, -1.0f,
    -1.0f, -1.0f, 1.0f,
    -1.0f, -1.0f, -1.0f
};

/* fzgx:begin fn_1_FC4E0 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/customize/customize_slot.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

void fn_1_FC4E0(void *arg0, int arg1) {
    if (arg0 != 0) {
        fn_80008BEC(arg0, 0, (arg1 & 0xff) * sizeof(CustomizeMachineSlot));
    }
}
#endif
/* fzgx:end fn_1_FC4E0 */

/* fzgx:begin fn_1_FC51C noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
#ifdef __MWERKS__
extern u8 lbl_1_bss_851E0[36];
#else
#include "rel/main_rel/bg_cas_state.h"
#endif
extern void fn_1_7F230(void *, s32, f32);

extern void fn_1_FC60C(void);
extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u32, u32, u32, u32, u32, u32);
#include "dolphin/gx/GXTexture.h"

#pragma opt_common_subs off
void fn_1_FC51C(void) {
    fn_1_FC60C();

    lbl_1_bss_851E0[0] = 0xff;
    lbl_1_bss_851E0[1] = 0xff;
    lbl_1_bss_851E0[2] = 0;
    lbl_1_bss_851E0[3] = 0;
    lbl_1_bss_851E0[4] = 0;
    lbl_1_bss_851E0[5] = 0;
    lbl_1_bss_851E0[6] = 0;
    lbl_1_bss_851E0[7] = 0;

    fn_80008BA8(lbl_1_bss_851E0 + 8, lbl_1_bss_851E0, 8);
    fn_80008BA8(lbl_1_bss_851E0 + 0x10, lbl_1_bss_851E0, 8);
    fn_80008BA8(lbl_1_bss_851E0 + 0x18, lbl_1_bss_851E0, 8);
    DCFlushRange(lbl_1_bss_851E0, 0x20);

    GXInitTexObj((*(u8 (*)[32])&lbl_1_bss_85204), lbl_1_bss_851E0, 8, 4, 1, 0, 0, 0);
    GXInitTexObjLOD((GXTexObj *)lbl_1_bss_85204, GX_LINEAR, GX_LINEAR,
                *(const f32 *)&lbl_1_rodata_760C,
                *(const f32 *)&lbl_1_rodata_760C,
                *(const f32 *)&lbl_1_rodata_760C,
                0, 0, GX_ANISO_1);
}
#pragma opt_common_subs reset
#endif
/* fzgx:end fn_1_FC51C */

/* fzgx:begin fn_1_FC60C noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
#ifdef __MWERKS__
extern u8 lbl_1_bss_851E0[36];
#else
#include "rel/main_rel/bg_cas_state.h"
#endif
extern void fn_1_7F230(void *, s32, f32);

#ifdef __MWERKS__
extern u8 lbl_1_bss_850E0[256];
#endif


extern u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
#include "dolphin/gx/GXTexture.h"
extern void DCFlushRange(void *, u32);

void fn_1_FC60C(void) {
    u8 *tex;
    u8 *buf;
    u32 size;
    u32 i;

    size = GXGetTexBufferSize(0x10, 0x10, 1, 0, 0);
    tex = lbl_1_bss_85224;
    buf = lbl_1_bss_850E0;

    for (i = 0; i < 0x100; i++) {
        int idx = ((i & 0x80) >> 2) + ((i >> 4) & 7) + ((i & 0xC) << 4) + ((i & 3) << 3);
        if (i >= 0xA) {
            buf[idx] = (u8)i - 0xA;
        } else {
            buf[idx] = 0;
        }
    }

    GXInitTexObj(tex, buf, 0x10, 0x10, 1, 0, 1, 0);
    GXInitTexObjLOD((GXTexObj *)tex, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    DCFlushRange(buf, size);
}
#endif
/* fzgx:end fn_1_FC60C */

/* fzgx:begin fn_1_FCF50 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

int fn_1_FCF50(void) {
    fn_1_FCA10();
    return 1;
}
#endif
/* fzgx:end fn_1_FCF50 */

/* fzgx:begin fn_1_FCF74 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

void fn_1_FCF74(void) {
    fn_80008BEC(&lbl_1_data_3EFB0, 0, 4);
}
#endif
/* fzgx:end fn_1_FCF74 */

/* fzgx:begin fn_1_FD1D4 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);

typedef struct {
    void *value;
} fn_1_FD1D4_Fn1FD27CArg0;

typedef struct {
    u8 pad[0x40f0];
    void *value;
} fn_1_FD1D4_Fn1FD27CArg1;

void fn_1_FD1D4(fn_1_FD1D4_Fn1FD27CArg0 *arg0, fn_1_FD1D4_Fn1FD27CArg1 *arg1) {
    fn_1_FD1D4_Fn1FD27CArg1 *persistent;
    void *value;
    void *result;
    s16 mode;
    u8 local[0x30];

    persistent = arg1;
    value = arg0->value;
    lbl_8006DB74(local);
    if (persistent->value != 0 && (*(u32 *)((u8 *)persistent->value + 4) & ~0x7fffffffU) != 0) {
        result = fn_1_563B8(fn_1_FCF50);
        mode = *(s16 *)persistent->value;
        if (mode == 0) {
            fn_1_7EB8C(value, lbl_1_rodata_761C);
        } else {
            fn_1_7F230(value, mode, lbl_1_rodata_761C);
        }
        lbl_8006DBAC(local);
        fn_1_563B8(result);
    }
}
#endif
/* fzgx:end fn_1_FD1D4 */

/* fzgx:begin fn_1_FD27C noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

typedef struct {
    void *value;
} fn_1_FD27C_Fn1FD27CArg0;

typedef struct {
    u8 pad[0x40f0];
    void *value;
} fn_1_FD27C_Fn1FD27CArg1;

void fn_1_FD27C(fn_1_FD27C_Fn1FD27CArg0 *arg0, fn_1_FD27C_Fn1FD27CArg1 *arg1) {
    fn_1_FD27C_Fn1FD27CArg1 *persistent;
    void *value;
    void *result;
    s16 mode;
    u8 local[0x30];

    persistent = arg1;
    value = arg0->value;
    lbl_8006DB74(local);
    if (persistent->value != 0 && (*(u32 *)((u8 *)persistent->value + 4) & ~0x7fffffffU) != 0) {
        result = fn_1_563B8(fn_1_FCF50);
        mode = *(s16 *)persistent->value;
        if (mode == 0) {
            fn_1_7EB8C(value, lbl_1_rodata_761C);
        } else {
            fn_1_7F20C(value, mode, lbl_1_rodata_761C);
        }
        lbl_8006DBAC(local);
        fn_1_563B8(result);
    }
}
#endif
/* fzgx:end fn_1_FD27C */

/* fzgx:begin fn_1_FD324 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
#include "game/main_rel/car_types.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

int fn_1_FD324(void *arg0) {
	Car *p;

	if (arg0 == 0) {
		return 0;
	}
	p = *(Car **)arg0;
	if (p == 0) {
		return 0;
	}
	if ((__rlwnm(p->unk_390, 6, 31, 31) != 0 && p->unk_3A0 == 0)) {
		return 0;
	}
	if (p->unk_3A4 == 0) {
		return 0;
	}
	return 1;
}
#endif
/* fzgx:end fn_1_FD324 */

/* fzgx:begin fn_1_FD388 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void *arg0, f32 arg1);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

void fn_1_FD388(void *arg0, f32 arg1) {
    fn_1_FD3A8(arg0, arg1);
}
#endif
/* fzgx:end fn_1_FD388 */

/* fzgx:begin fn_1_FD844 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/customize/customize_slot.h"
#include "layout_check.h"
#include "fzgx_layout.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
#include "rel/main_rel/bg_cas_state.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
#include "game/main_rel/car_types.h"

/* begin game/main_rel/bg_cas_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_BG_CAS_TYPES_H
#define GAME_MAIN_REL_BG_CAS_TYPES_H

// Types (and the externs that name them) of bg_cas.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


typedef struct {
    f32 x, y, z;
} fn_1_FF6B8_CasVec;

typedef struct {
    s32 life;        /* 0x00 */
    fn_1_FF6B8_CasVec pos;      /* 0x04 */
    fn_1_FF6B8_CasVec prev;     /* 0x10 */
    fn_1_FF6B8_CasVec vel;      /* 0x1C */
    s16 rot;         /* 0x28 */
    s16 rotVel;      /* 0x2A */
    f32 scale;       /* 0x2C */
    f32 size;        /* 0x30 */
} CasParticle;

typedef struct {
    u8 pad_0[0x4];
    s32 active;      /* 0x04 */
    fn_1_FF6B8_CasVec pos;      /* 0x08 */
    u8 pad_14[0xC];
    fn_1_FF6B8_CasVec vel;      /* 0x20 */
    u8 pad_2C[0xC];
    f32 size;        /* 0x38 */
    CasParticle particles[20]; /* 0x3C */
} CasEmitter;

extern void fn_1_FF6B8(CasEmitter *em);

#endif  // GAME_MAIN_REL_BG_CAS_TYPES_H

/* end game/main_rel/bg_cas_types.h */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} FD844_Vec;

extern u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_FC4E0(void *arg0, int arg1);
extern void fn_1_FC51C(void);
extern void GXInitTexObj(void *, void *, u32, u32, u32, u32, u32, u32);
#include "dolphin/gx/GXTexture.h"
extern void fn_80072558(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FC760(void *, void *);
extern void fn_8006F1F0(FD844_Vec *, FD844_Vec *, FD844_Vec *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void *fn_1_563B8(void *);
extern void fn_1_566EC(int arg0, int arg1);
extern void fn_1_7EB8C(void *, f32);
extern void *fn_1_14DD68(void *);
extern void *fn_1_14DDF4(void *);
extern void lbl_8006E0A4(void *);
extern int fn_1_FCF50(void);
extern void fn_1_FCA10(void);
extern f32 lbl_1_rodata_761C;
extern const f64 lbl_1_rodata_760C;
extern void fn_80008BA8(void *arg0, void *arg1, u32 arg2);
#ifdef __MWERKS__
extern u8 lbl_1_bss_851E0[36];
#endif
#ifdef __MWERKS__
extern u8 lbl_1_bss_850E0[256];
#endif
extern void fn_1_FC60C(void);
extern void DCFlushRange(void *, u32);

/* the machine referenced by the context */
typedef Car FD844_Obj;
enum FD844_Layout {
    FD844_PTR = sizeof(void *),
    FD844_PART = sizeof(CarPart),
    FD844_PART_LODS = (sptr)&((CarPart *)0)->unk_344
};

/* texture descriptor at +0x20 of every 0x2060-byte source entry */
typedef struct {
    s16 unk_0;
    u8 pad_2[2];
    u32 flags;              /* 0x4 */
    s16 rot_x;              /* 0x8 */
    s16 rot_y;              /* 0xA */
    u8 pad_C[0x1C];
    FD844_Vec eye;          /* 0x28 */
    FD844_Vec target;       /* 0x34 */
    f32 unk_40;
    f32 unk_44;
    u8 pad_48[0x18];
    u8 image[0x1FE0];       /* 0x60 */
} FD844_Tex;

typedef struct {
    u8 pad_0[0x20];
    FD844_Tex tex;          /* 0x20 */
} FD844_Src;                /* 0x2060 bytes */

/* The slot's trailing fields spill into the first 0x20 bytes of the next slot, which hold nothing
   else (its Texture starts at +0x20). The two scales and the texture descriptor stay where retail has
   them (+0x4104, +0x4108, +0x4110: the colour pass reads them there); with 8-byte pointers the 0x4120
   limit leaves no room for obj, which nothing reads (retail only stores it at 0x410C), so the host
   does not keep it. */
typedef struct {
    u8 pad_0[0x40];
    u8 texobj[0x20];        /* 0x40 */
    u8 pad_60[0x60];
    u8 mtx[0x30];           /* 0xC0 */
    u8 pad_F0[0x4104 - 0xF0];
    f32 unk_4104;
    f32 unk_4108;
#if FZGX_RETAIL_LAYOUT
    FD844_Obj *obj;         /* 0x410C */
#else
    u8 pad_410C[4];
#endif
    FD844_Tex *tex;         /* 0x4110 */
    void *sel;              /* 0x4114 */
} FD844_Slot;
CHECK_OFFSET_FIXED(FD844_Slot, unk_4104, 0x4104);
CHECK_OFFSET_FIXED(FD844_Slot, unk_4108, 0x4108);
CHECK_OFFSET_FIXED(FD844_Slot, tex, 0x4110);
#if FZGX_RETAIL_LAYOUT
#define FD844_STORE_OBJ(slot, o) ((slot)->obj = (o))
#else
#define FD844_STORE_OBJ(slot, o) ((void)(o))
#endif

typedef struct {
    FD844_Obj *obj;         /* 0x0 */
    u8 count;               /* 0x4 */
    u8 pad_5[LAYOUT_OFFSETOF(CustomizeMachineSlot, unk_10428) - (sizeof(FD844_Obj *) + 1)];
    void *unk_10428;
} FD844_Ctx;

/* slot i of the context: 0x4100 bytes apart, the trailing fields overlap the next slot */
#define FD844_SLOT(ctx, i) ((FD844_Slot *)((u8 *)(ctx) + (i) * 0x4100))


/* Literal pool of the retail TU (lbl_1_rodata_7600): MWCC pools literals in
 * first-use order across the TU, so the earlier functions' literals come first. */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 2.0f;
    s = 8.0f;
}
static const u32 fzgx_pool_table2[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 0.0f;
}
static const u32 fzgx_pool_table4[11] = {0x00000000, 0x3F000000, 0x41800000, 0x3F800000, 0x43000000,
                                         0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000, 0xBF800000,
                                         0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

int fn_1_FD844(FD844_Src *src, FD844_Ctx *ctx) {
    u8 i;
    uptr table;
    u8 j;
    FD844_Obj *obj;
    u32 off;
    u8 *texobj;
    FD844_Vec target;
    FD844_Vec eye;

    obj = ctx->obj;
    if (src == NULL) {
        return 0;
    }
    if (ctx == NULL) {
        return 0;
    }
    if (obj == NULL) {
        return 0;
    }
    if (obj->unk_390 & 0x4000000) {
        for (j = 0; j < 3; j++) {
            table = (uptr)obj->unk_3A0;
            if (table == 0) {
                return 0;
            }
            off = obj->lod * FD844_PTR;
            off += j * FD844_PART;
            if (*(uptr *)(table + off + FD844_PART_LODS) == 0) {
                return 0;
            }
        }
    } else {
        if (obj->lods[obj->lod].info == 0) {
            return 0;
        }
    }

    for (i = 0; i < ctx->count; i++) {
        if (!(src[i].tex.flags & 0x80000000)) {
            *(FD844_Tex **)((uptr)ctx + i * 0x4100 + (uptr)&((FD844_Slot *)0)->tex) = 0;
        } else {
            FD844_Vec up;
            FD844_STORE_OBJ(FD844_SLOT(ctx, i), ctx->obj);
            {
                FD844_Vec up_init = {0.0f, 1.0f, 0.0f};
                up = up_init;
            }
            eye = src[i].tex.eye;
            target = src[i].tex.target;
            lbl_1_bss_850D4 = 2.0f;
            lbl_1_bss_850D8 = 8.0f;
            FD844_SLOT(ctx, i)->tex = &src[i].tex;
            FD844_SLOT(ctx, i)->sel = (void *)((uptr)src + (src[i].tex.unk_0 << 3) + 0x81A4);
            FD844_SLOT(ctx, i)->unk_4104 = FD844_SLOT(ctx, i)->tex->unk_40;
            FD844_SLOT(ctx, i)->unk_4108 = FD844_SLOT(ctx, i)->tex->unk_44;
            fn_8006F1F0(&eye, &up, &target);
            mathutil_mtxA_rotate_x(FD844_SLOT(ctx, i)->tex->rot_x);
            mathutil_mtxA_rotate_y(FD844_SLOT(ctx, i)->tex->rot_y);
            lbl_8006DB74(FD844_SLOT(ctx, i)->mtx);
            texobj = FD844_SLOT(ctx, i)->texobj;
            GXInitTexObj(texobj, FD844_SLOT(ctx, i)->tex->image, 0x40, 0x40, 5, 0, 0, 0);
            GXInitTexObjLOD((GXTexObj *)texobj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
        }
    }

    for (i = 0; i < ctx->count; i++) {
        FD844_Tex *tex;
        if (ctx->unk_10428 == 0) {
            break;
        }
        tex = FD844_SLOT(ctx, i)->tex;
        if (tex != NULL && (tex->flags & 0x80000000)) {
            if (0.0f == tex->unk_40 || 0.0f == tex->unk_44) {
                tex->flags &= 0x7FFFFFFF;
            } else {
                fn_1_FC760(ctx, &FD844_SLOT(ctx, i)->pad_0[0x20]);
            }
        }
    }
    return 1;
}
#endif
/* fzgx:end fn_1_FD844 */

/* fzgx:begin fn_1_FDB40 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
#include "game/main_rel/car_types.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);


s32 fn_1_FDB40(void **arg0) {
    u8 *p;
    u8 *q;
    if (arg0 == 0) {
        return 0;
    }
    p = *arg0;
    if (p == 0) {
        return 0;
    }
    if (((Car *)p)->index >= 4) {
        return 0;
    }
    if (((Car *)p)->unk_3A4 == 0) {
        return 0;
    }
    if (((Car *)p)->lod == 5) {
        return 0;
    }
    if (__rlwnm(*(u32 *)(p + (uptr)&((Car *)0)->unk_390), 6, 31, 31) && ((Car *)p)->unk_3A0 == 0) {
        return 0;
    }
    if ((*(u32 *)(p + (uptr)&((Car *)0)->unk_390) & 0x200000) != 0) {
        return 0;
    }
    q = (u8 *)((Car *)p)->body;
    if (q != 0 && (((CarBody *)q)->unk_58C & 0x10) != 0) {
        return 0;
    }
    return 1;
}
#endif
/* fzgx:end fn_1_FDB40 */

/* fzgx:begin fn_1_FDC00 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
#include "game/main_rel/car_types.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

typedef struct Sig_fn_1_14E09C_Fn14E09CValue { void *value; } Sig_fn_1_14E09C_Fn14E09CValue;
typedef struct Sig_fn_1_14E09C_Fn14E09CRef { u8 pad8[8]; Sig_fn_1_14E09C_Fn14E09CValue *value; } Sig_fn_1_14E09C_Fn14E09CRef;
typedef struct Sig_fn_1_14E09C_Fn14E09CObj { u8 pad344[0x344]; Sig_fn_1_14E09C_Fn14E09CRef *ref; } Sig_fn_1_14E09C_Fn14E09CObj;
struct fn_1_FDC00_Arg1 { u8 pad_0[0x40F0]; s16 *unk_40F0; };
struct fn_1_FDC00_lbl_1_rodata_7650 { u32 unk_0; u32 unk_4; u32 unk_8; };
extern u32 lbl_1_rodata_7650[3];
extern f32 lbl_1_rodata_761C;
extern void fn_1_14DE80(void *, void *, void *, s8, f32);
extern void fn_1_14E054(Sig_fn_1_14E09C_Fn14E09CObj *, void *, s8, f32);
extern void fn_1_14E198(void *, void *, s8, f32);
extern void fn_1_55210(void *);
extern void fn_1_87238(Car *, s8, f32);
void fn_1_FDC00(void *arg0, struct fn_1_FDC00_Arg1 *arg1, f32 arg2) {
    u8 *v0;
    s8 v3;
    s16 v4;
    struct fn_1_FDC00_lbl_1_rodata_7650 loc_10;
    void *loc_C;
    void *loc_8;
    if (arg0 != 0) {
        v0 = *(u8 **)arg0;
        v3 = (s8)((Car *)v0)->lod;
        if ((((Car *)v0)->unk_390 & 0x4000000) != 0) {
            loc_C = 0;
            loc_8 = 0;
            loc_10 = *(struct fn_1_FDC00_lbl_1_rodata_7650 *)lbl_1_rodata_7650;
            v4 = *arg1->unk_40F0;
            v0 = (u8 *)((Car *)v0)->unk_3A0;
            switch (v4) {
            case 0:
                fn_1_14DE80(v0, &loc_C, &loc_8, v3, lbl_1_rodata_761C);
                break;
            case 1:
                fn_1_14E054((Sig_fn_1_14E09C_Fn14E09CObj *)v0, &loc_10, v3, lbl_1_rodata_761C);
                break;
            case 2:
                fn_1_14E198(v0, &loc_10, v3, lbl_1_rodata_761C);
                break;
            }
        } else {
            v4 = *arg1->unk_40F0;
            if (v4 == 0) {
                fn_1_87238((Car *)v0, v3, lbl_1_rodata_761C);
            } else if (((Car *)v0)->kind == 4) {
                v0 += v3 * sizeof(CarLod);
v0 = *(u8 **)(v0 + (uptr)&((Car *)0)->lods[0].models);
                fn_1_55210(((void **)v0)[v4]);
            } else if (((Car *)v0)->kind == 40) {
                if (v3 == 0) {
                    v0 += v3 * sizeof(CarLod);
v0 = *(u8 **)(v0 + (uptr)&((Car *)0)->lods[0].models);
                    v0 += v4 * sizeof(void *);
                    fn_1_55210(*(void **)(v0 + 2 * sizeof(void *)));
                } else {
                    v0 += v3 * sizeof(CarLod);
v0 = *(u8 **)(v0 + (uptr)&((Car *)0)->lods[0].models);
                    fn_1_55210(((void **)v0)[v4]);
                }
            }
        }
    }
}
#endif
/* fzgx:end fn_1_FDC00 */

/* fzgx:begin fn_1_FDEC8 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
#include "game/main_rel/car_types.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

extern f32 lbl_1_rodata_7614[2];
extern f32 lbl_1_rodata_761C;
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern void fn_1_566EC(s32, s32);
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void fn_1_7F1E8(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_80072558(void);

typedef Car fn_1_FDEC8_Racer;

typedef struct {
    u8 pad_0[0x40F0];
    s16 *unk_40F0;
} fn_1_FDEC8_Scene;

void fn_1_FDEC8(fn_1_FDEC8_Racer **arg0, fn_1_FDEC8_Scene *scene) {
    s16 index;
    u8 mtx[0x30];
    s32 mode;
    fn_1_FDEC8_Racer *racer;
    void *saved;
    s16 state;
    f32 value;

    lbl_8006DB74(mtx);
    racer = *arg0;
    state = racer->lod;
    if (state == 3) {
        racer->lod = 2;
    }
    if (scene->unk_40F0 != NULL) {
        index = *scene->unk_40F0;
        if (racer->body == NULL) {
            value = lbl_1_rodata_7614[0];
        } else {
            value = lbl_1_rodata_761C;
        }
        saved = fn_1_563B8(fn_1_FCF50);
        mode = index;
        fn_1_566EC(1, 0xFF);
        if (index == 0) {
            fn_1_7EB8C(racer, value);
        } else if (racer->unk_390 & 0x04000000) {
            fn_1_7F20C(racer, mode, value);
        } else {
            fn_1_7F1E8(racer, mode, value);
        }
        fn_1_566EC(0, 0);
        fn_1_563B8(saved);
        racer->lod = state;
    }
    lbl_8006DBAC(mtx);
    fn_80072558();
}
#endif
/* fzgx:end fn_1_FDEC8 */

/* fzgx:begin fn_1_FE014 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
typedef signed short s16;
#include "types.h"
#include "game/main_rel/car_types.h"


typedef unsigned char u8;




typedef float f32;


typedef struct {
u8 pad_0[0x4];
u8 unk_4;
u8 unk_5;
} Obj_1_bss_850C0;
#ifdef __MWERKS__
extern Obj_1_bss_850C0 lbl_1_bss_850C0;
#else
#include "rel/main_rel/bg_cas_state.h"
#endif


extern void fn_80072558(void);


extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);


extern void *fn_1_563B8(void *);
extern void fn_1_566EC(int arg0, int arg1);
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *arg0, u32 arg1, f32 arg2);
extern void fn_1_7F230(void *arg0, u32 arg1, f32 arg2);
extern void fn_1_7F1E8(void *arg0, u32 arg1, f32 arg2);
extern void *fn_1_14DD68(void *);
extern void *fn_1_14DDF4(void *);
extern void lbl_8006E0A4(void *);
extern int fn_1_FCF50(void);


typedef struct {
u8 unk_0;
u8 pad_1[7];
} CasSelEntry;
typedef Car CasObject;
typedef struct {
CasObject *value;
} CasObjectRef;
typedef struct {
u8 pad_0[0x40F0];
s16 *view;
} CasContext;
typedef struct {
u8 pad_0[0x4];
u8 unk_4;
u8 unk_5;
u8 pad_6[2];
CasSelEntry *unk_8;
u8 *unk_C;
} CasBase;
#include "fzgx_layout.h"
#if !FZGX_RETAIL_LAYOUT
/* this view of lbl_1_bss_850C0 reads the state at its host offsets */
_Static_assert(__builtin_offsetof(CasBase, unk_4) == __builtin_offsetof(BgCasState, unk_4), "CasBase.unk_4");
_Static_assert(__builtin_offsetof(CasBase, unk_5) == __builtin_offsetof(BgCasState, unk_5), "CasBase.unk_5");
_Static_assert(__builtin_offsetof(CasBase, unk_8) == __builtin_offsetof(BgCasState, unk_8), "CasBase.unk_8");
_Static_assert(__builtin_offsetof(CasBase, unk_C) == __builtin_offsetof(BgCasState, unk_C), "CasBase.unk_C");
#endif
static inline void cas_draw_inner(CasObjectRef *ref, CasContext *ctx) {
u8 inner[0x30];
CasObject *obj;
void *prev;
s16 mode;
s16 saved;
f32 alpha;
lbl_8006DB74(inner);
obj = ref->value; saved = obj->lod; if (saved == 3) { obj->lod = 2; } if (ctx->view != ((void *)0)) { mode = *ctx->view; alpha = (obj->body == 0) ? 0.5f : 1.0f; prev = fn_1_563B8(fn_1_FCF50); fn_1_566EC(1, 0xff); if (mode == 0) { fn_1_7EB8C(obj, alpha); } else if (obj->unk_390 & 0x4000000) { fn_1_7F20C(obj, mode, alpha); } else { fn_1_7F1E8(obj, mode, alpha); } fn_1_566EC(0, 0); fn_1_563B8(prev); obj->lod = saved; } ;
lbl_8006DBAC(inner);
}
static inline void cas_draw_nested(CasObjectRef *ref, CasContext *ctx) {
u8 outer[0x30];
lbl_8006DB74(outer);
fn_80072558();
cas_draw_inner(ref, ctx);
fn_80072558();
lbl_8006DBAC(outer);
}
static inline void cas_draw_multi(CasObjectRef *ref, CasContext *ctx) {
CasObject *obj;
void *prev;
s16 mode;
s16 saved;
f32 alpha;
obj = ref->value; saved = obj->lod; if (saved == 3) { obj->lod = 2; } if (ctx->view != ((void *)0)) { mode = *ctx->view; alpha = (obj->body == 0) ? 0.5f : 1.0f; prev = fn_1_563B8(fn_1_FCF50); fn_1_566EC(1, 0xff); if (mode == 0) { fn_1_7EB8C(obj, alpha); } else if (obj->unk_390 & 0x4000000) { fn_1_7F230(obj, mode, alpha); } else { fn_1_7F1E8(obj, mode, alpha); } fn_1_566EC(0, 0); fn_1_563B8(prev); obj->lod = saved; } ;
}
static inline void cas_draw_single(CasObjectRef *ref, CasContext *ctx, CasBase *base) {
u8 buf[0x30];
void *res;
s16 kind;
res = ((void *)0) ;
lbl_8006DB74(buf);
kind = *ctx->view;
if (kind != 0) {
if (kind == 1) {
res = fn_1_14DD68(base->unk_C + base->unk_8->unk_0 * (3 * sizeof(CarPart)));
} else if (kind == 2) {
res = fn_1_14DDF4(base->unk_C + base->unk_8->unk_0 * (3 * sizeof(CarPart)));
}
lbl_8006E0A4(res);
}
fn_80072558();
cas_draw_multi(ref, ctx);
lbl_8006DBAC(buf);
}
void fn_1_FE014(CasObjectRef *ref, CasContext *ctx) {
CasBase *base = (CasBase *)&lbl_1_bss_850C0;
CasObject *obj;
CarPart *tbl;
CasSelEntry *sel;
s16 idx;
s32 b;
s32 a;
obj = ref->value;
if (obj == ((void *)0) || obj->unk_3A4 == 0 || (tbl = obj->unk_3A0) == ((void *)0) || base->unk_C == ((void *)0) ||
(sel = base->unk_8) == ((void *)0) ) {
return;
}
a = tbl[0].unk_0;
b = sel[0].unk_0;
if (a == b && tbl[1].unk_0 == sel[1].unk_0 && tbl[2].unk_0 == sel[2].unk_0 && base->unk_4 == 0) {
if (base->unk_5 == *ctx->view) {
cas_draw_nested(ref, ctx);
}
} else if (base->unk_4 != 0) {
idx = *ctx->view;
if (tbl[idx].unk_0 == sel[idx].unk_0) {
cas_draw_single(ref, ctx, base);
}
} else {
idx = *ctx->view;
if (base->unk_5 == idx && tbl[idx].unk_0 == sel[idx].unk_0) {
if (a != b) {
cas_draw_single(ref, ctx, base);
} else {
cas_draw_nested(ref, ctx);
}
}
}
}
#endif
/* fzgx:end fn_1_FE014 */

/* fzgx:begin fn_1_FE5C4 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_cas.h"
extern void fn_80008BEC(void *arg0, int arg1, int arg2);
extern void fn_1_FCA10(void);
extern int fn_1_FCF50(void);
extern void *fn_1_563B8(void *);
extern f32 lbl_1_rodata_761C;
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F20C(void *, s32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_FD3A8(void);
extern const f64 lbl_1_rodata_760C;
extern void lbl_8006E0A4(void *);
extern void fn_80008BA8(void *, void *, u32);
extern u8 lbl_1_bss_851E0[36];
extern void fn_1_7F230(void *, s32, f32);

#include "rel/main_rel/bg_cas.h"
#include "rel/main_rel/bg_cas_state.h"

void fn_1_FE5C4(u8 arg0, uptr arg1, uptr arg2, u8 arg3) {
    lbl_1_bss_850C0.unk_4 = arg3;
    lbl_1_bss_850C0.unk_5 = arg0;
    BG_CAS_STATE.unk_8 = (void *)arg2;
    BG_CAS_STATE.unk_C = (u8 *)arg1;
}
#endif
/* fzgx:end fn_1_FE5C4 */

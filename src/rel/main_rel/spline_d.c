#include "types.h"
#include "mmu_addr.h"
#include "fzgx_interior.h"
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

/* fzgx:begin fn_1_F75D8 */
#include "rel/main_rel/light.h"
#include "psvec.h"

/* begin game/main_rel/light_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_LIGHT_TYPES_H
#define GAME_MAIN_REL_LIGHT_TYPES_H

// Types (and the externs that name them) of light.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
} Triple_80074D28;

extern void fn_80074D28(Triple_80074D28 *);

#endif  // GAME_MAIN_REL_LIGHT_TYPES_H

/* end game/main_rel/light_types.h */

typedef struct {
    u8 r, g, b, a;
} LightColor_F75D8;

typedef struct {
    f32 x, y, z;
} LightVec_F75D8;

typedef struct {
    u32 dummy[16];
} LightObj_F75D8;

typedef struct LightDesc_F75D8 {
    LightVec_F75D8 pos;       /* 0x00 */
    LightVec_F75D8 dir;       /* 0x0C */
    LightColor_F75D8 ambient; /* 0x18 */
    LightColor_F75D8 color;   /* 0x1C */
    s8 distFn;                /* 0x20 */
    u8 pad_21[3];
    f32 refDist;              /* 0x24 */
    f32 refBright;            /* 0x28 */
    s8 spotFn;                /* 0x2C */
    u8 pad_2D[3];
    f32 cutoff;               /* 0x30 */
} LightDesc_F75D8;

/* Per-player light overrides: a TU-local block of five 4-entry tables at lbl_1_bss_7F050. */
#ifdef __MWERKS__
static s32 fn_1_F75D8__fzgx_obj_lbl_1_bss_7F050[4];
static LightColor_F75D8 fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_10[4];
static s32 fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_20[4];
static LightColor_F75D8 fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_30[4];
static s32 fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_40[4];
#else
FZGX_OWNER(lbl_1_bss_7F050);
#define fn_1_F75D8__fzgx_obj_lbl_1_bss_7F050 (*(s32 (*)[4])(lbl_1_bss_7F050__fzgx_owner + 0x0))
#define fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_10 (*(LightColor_F75D8 (*)[4])(lbl_1_bss_7F050__fzgx_owner + 0x10))
#define fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_20 (*(s32 (*)[4])(lbl_1_bss_7F050__fzgx_owner + 0x20))
#define fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_30 (*(LightColor_F75D8 (*)[4])(lbl_1_bss_7F050__fzgx_owner + 0x30))
#define fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_40 (*(s32 (*)[4])(lbl_1_bss_7F050__fzgx_owner + 0x40))
#endif

extern s32 fn_1_5910(void);
extern void fn_1_7BB80(LightObj_F75D8 *, s32);
extern void fn_1_7BCCC(Triple_80074D28 *);
extern void fn_1_7BD6C(s32);
extern void lbl_8006DAEC(void);
extern void lbl_8006D758(void);
extern void lbl_8006DCA4(void);
extern f32 lbl_8006D668(void *);
extern void lbl_8006D5F0(LightVec_F75D8 *, LightVec_F75D8 *, f32);
extern void lbl_8006E1C0(LightVec_F75D8 *, LightVec_F75D8 *);
/* WARNING: compiler-diff device, not original code: MWCC passes a GXColor by value as a pointer to
   a copy; spelling the by-value call renumbers the unit's @N literals. */
#ifdef __MWERKS__
extern void fn_800356AC(LightObj_F75D8 *, LightColor_F75D8 *);
#else
extern void fn_800356AC(LightObj_F75D8 *, LightColor_F75D8);
#endif
extern void fn_80035680(LightObj_F75D8 *, f32, f32, f32);
extern void fn_80035690(LightObj_F75D8 *, f32, f32, f32);
extern void fn_80035420(LightObj_F75D8 *, f32, s32);
extern void GXInitLightDistAttn(LightObj_F75D8 *, f32, f32, s32);
extern void fn_80074CF4(f32, f32, f32);
extern void lbl_8006DB30(void);

void fn_1_F75D8(LightDesc_F75D8 **lights, s32 useOverride, s32 mode, s32 arg3) {
    s32 i;
    LightDesc_F75D8 **p;
    LightDesc_F75D8 *light;
    s32 idx;
    s32 lightId = 1;
#ifdef __MWERKS__
    LightColor_F75D8 ambient;
#else
    LightColor_F75D8 ambient = {0, 0, 0, 0}; /* retail uses the stack as it was when the first light is NULL */
#endif
    LightVec_F75D8 pos;
    LightVec_F75D8 dir;
    LightObj_F75D8 obj;

    lbl_8006DAEC();
    if (useOverride) {
        idx = fn_1_5910();
    } else {
        idx = 0;
    }
    if (mode) {
        lbl_8006D758();
    } else {
        lbl_8006DCA4();
    }

    p = lights;
    for (i = 0; i < 32; i++) {
        light = *p;
        if (light == NULL) {
            break;
        }
        if (i == 0) {
            if (useOverride && fn_1_F75D8__fzgx_obj_lbl_1_bss_7F050[idx] != 0) {
                ambient = fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_10[idx];
            } else {
                ambient = light->ambient;
            }
        }
        dir = light->dir;
        lbl_8006D668(&dir);
        if (light->distFn == 0 && light->spotFn == 0) {
            lbl_8006D5F0(&dir, &pos, -100000.0f);
            lbl_8006E1B0((Fn183D28Vec3 *)&pos, (Fn183D28Vec3 *)&pos);
        } else {
            lbl_8006E1B0((Fn183D28Vec3 *)light, (Fn183D28Vec3 *)&pos);
        }
        lbl_8006E1C0(&dir, &dir);
        if (useOverride && fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_20[idx] != 0) {
            LightColor_F75D8 color = fn_1_F75D8__lbl_1_bss_7F050__fzgx_offset_30[idx];
#ifdef __MWERKS__
            fn_800356AC(&obj, &color);
#else
            fn_800356AC(&obj, color);
#endif
        } else {
            LightColor_F75D8 color = light->color;
#ifdef __MWERKS__
            fn_800356AC(&obj, &color);
#else
            fn_800356AC(&obj, color);
#endif
        }
        fn_80035680(&obj, pos.x, pos.y, pos.z);
        fn_80035690(&obj, dir.x, dir.y, dir.z);
        fn_80035420(&obj, light->cutoff, light->spotFn);
        GXInitLightDistAttn(&obj, light->refDist, light->refBright, light->distFn);
        fn_1_7BB80(&obj, lightId++);
        if (i == 0) {
            psvec_scale(&dir, -1.0f, &dir);
            fn_1_7BCCC((Triple_80074D28 *)&dir);
        }
        p++;
    }

    fn_1_7BD6C(1);
    fn_80074CF4(ambient.r / 255.0f, ambient.g / 255.0f, ambient.b / 255.0f);
    lbl_8006DB30();
}
/* fzgx:end fn_1_F75D8 */

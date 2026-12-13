/* PAL (GFZP01) regional fragments of rel/main_rel/live_camera.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
#include "types.h"
#include "fzgx_f64_words.h"
#include "dolphin/os/OSThread.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/game_slot.h"
#include "rel/main_rel/live_camera.h"
#include "font.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
#include "game/vec3.h"
#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"
#include "fzgx_run.h"
#include "fzgx_numconv.h"
#include "rel/main_rel/data/lbl_1_data_4568.h"
#include "rel/main_rel/live_camera_state.h"
#include "rel/main_rel/livecam_swap.h"
#include "layout_check.h"
#include "fzgx_ppcfp.h"
#include "fzgx_ppcfp_f64.h"

/* Retail addresses lbl_1_data_44F4 (the three file counts and the current track, +0x13C..+0x14E) off
 * lbl_1_data_43B8. Elsewhere the views start at lbl_1_data_44F4 and the offsets drop the 0x13C. */
#ifdef __MWERKS__
#define LIVECAM_DATA_BASE lbl_1_data_43B8
#define LIVECAM_44F4_OFS(offset) (offset)
#else
#define LIVECAM_DATA_BASE lbl_1_data_44F4
#define LIVECAM_44F4_OFS(offset) ((offset) - 0x13C)
#endif
/* The file-name strings that fn_1_F6A8 and fn_1_12620 address as lbl_1_data_43B8 + offset are in
 * lbl_1_data_4568 (+0x28 is lbl_1_data_43B8 + 0x1D8). */
#define LIVECAM_STR(access, offset) FZGX_RUN_ADDR(access, lbl_1_data_4568.at_28 + ((offset) - 0x1D8))




#ifndef FZGX_TYPEDEF_fn_1_11544_LiveCamVec
#define FZGX_TYPEDEF_fn_1_11544_LiveCamVec
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_11544_LiveCamVec;
#endif

#ifndef FZGX_TYPEDEF_Obj_1_data_43B8
#define FZGX_TYPEDEF_Obj_1_data_43B8
typedef struct {
#ifdef __MWERKS__
    u8 pad_0[0x13C];
#endif
    u32 unk_13C;
    u32 unk_140;
    u32 unk_144;
    s16 unk_148;
    s16 unk_14A;
    s16 unk_14C;
} Obj_1_data_43B8;
#endif

#ifndef FZGX_TYPEDEF_V3
#define FZGX_TYPEDEF_V3
typedef struct { f32 x, y, z; } V3;
#endif

#ifndef FZGX_TYPEDEF_LcPool
#define FZGX_TYPEDEF_LcPool
typedef struct {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0x34];
    f32 unk_4C;
} LcPool;
#endif

typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;
    u8 pad_C[0x8];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 pad_20[0x60];
    f32 unk_80;
    f32 unk_84;
    f32 unk_88;
    f32 unk_8C;
    f32 unk_90;
    f32 unk_94;
    f32 unk_98;
} fn_1_F3D0_Rodata;

#ifndef FZGX_STRUCT_fn_1_107B8_lbl_1_rodata_4E0
#define FZGX_STRUCT_fn_1_107B8_lbl_1_rodata_4E0
struct fn_1_107B8_lbl_1_rodata_4E0 {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0xA0];
    f32 unk_B8;
    f32 unk_BC;
};
#endif

typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0x4];
    u32 unk_C;
    u8 pad_10[0x4];
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    Vec3 unk_1C;
    u8 pad_28[0x24];
    Vec3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x8];
    s16 unk_66;
    u8 pad_68[0x8];
    Vec3 unk_70;
} fn_1_107B8_Sig_fn_1_101D0_Fn_1_101D0_State;

#ifndef FZGX_TYPEDEF_LcVec
#define FZGX_TYPEDEF_LcVec
typedef struct {
    f32 x, y, z;
} LcVec;
#endif

typedef struct {
    f32 x, y, z;
} Lc1212CVec;

typedef struct {
    f32 x, y, z;
} fn_1_11C08_Vec;

typedef struct {
    u8 pad_0[0x6];
    u16 unk_6;
    u8 pad_8[0x8];
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} Fn_1_101D0_State;

typedef struct {
    u8 pad_0[0x6];
    s16 unk_6;
    u8 pad_8[0x8];
    u16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} fn_1_FCB0_Sig_fn_1_101D0_Fn_1_101D0_State;

typedef struct LiveCameraVec {
    f32 values[3];
} LiveCameraVec;

typedef struct fn_1_FB50_LiveCamera {
    u8 pad_00[0x1c];
    LiveCameraVec position;
    u8 pad_28[0x84];
    s32 mode;
    s32 timer;
    LiveCameraVec saved;
    LiveCameraVec offset;
    LiveCameraVec velocity;
} fn_1_FB50_LiveCamera;

#ifndef FZGX_TYPEDEF_LcMtx
#define FZGX_TYPEDEF_LcMtx
typedef struct {
    f32 m[3][4];
} LcMtx;
#endif

typedef struct {
    u8 type;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1C[0x30];
    V3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x12];
    f32 unk_70;
    f32 unk_74;
    f32 unk_78;
    u8 unk_7C[0x40];
} fn_1_1138C_Cam;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[2];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    f32 unk_1C;
    u8 pad_20[0x14];
    Vec3 unk_34;
    u8 pad_40[0xC];
    Vec3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x12];
    f32 unk_70;
    u8 pad_74[8];
    f32 unk_7C;
} fn_1_11ABC_LiveCamera;

typedef struct {
    f32 x, y, z;
} Cam11E98Vec;

typedef struct {
    u8 state;          /* 0x00 */
    u8 pad_1[3];
    s16 unk_4;         /* 0x04 */
    s16 unk_6;         /* 0x06 */
    u8 pad_8[0xA];
    s16 unk_12;        /* 0x12 */
    s16 unk_14;        /* 0x14 */
    u8 pad_16[2];
    u32 unk_18;        /* 0x18 */
    Cam11E98Vec pos;   /* 0x1C */
    u8 pad_28[0x24];
    Cam11E98Vec unk_4C; /* 0x4C */
    u8 pad_58[0x24];
    u8 unk_7C[4];      /* 0x7C */
} Cam11E98;

typedef struct {
    u8 pad_0[4];
    s16 unk_4;
    u8 pad_6[0x16];
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u8 pad_28[0x24];
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x6];
    s16 unk_64;
} Camera_1_10268;

typedef struct LiveCam {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1c[0x30];
    Vec3f unk_4c;
    u8 pad_58[0x18];
    Vec3f unk_70;
} LiveCam;

#ifndef FZGX_TYPEDEF_LcState
#define FZGX_TYPEDEF_LcState
typedef struct {
    u8 mode;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    LcVec unk_1C;
    u8 pad_28[0x24];
    LcVec unk_4C;
    u8 pad_58[4];
    s16 unk_5C;
    u8 pad_5E[0x12];
    f32 unk_70;
    f32 unk_74;
    u8 pad_78[4];
    LcMtx unk_7C;
} LcState;
#endif

typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    fn_1_11C08_Vec unk_1C;
    u8 pad_28[0xC];
    fn_1_11C08_Vec unk_34;
    u8 pad_40[0xC];
    fn_1_11C08_Vec unk_4C;
    u8 pad_58[0x18];
    fn_1_11C08_Vec unk_70;
} fn_1_11C08_Camera;

typedef struct {
    u8 state;            /* 0x00 */
    u8 pad_1[3];
    s16 unk_4;           /* 0x04 */
    s16 unk_6;           /* 0x06 */
    u8 pad_8[0xA];
    s16 unk_12;          /* 0x12 */
    s16 unk_14;          /* 0x14 */
    u8 pad_16[2];
    u32 unk_18;          /* 0x18 */
    Lc1212CVec pos;      /* 0x1C */
    u8 pad_28[0x24];
    Lc1212CVec unk_4C;   /* 0x4C */
    f32 fov;             /* 0x58 */
    s16 unk_5C;          /* 0x5C */
    u8 pad_5E[0x12];
    Lc1212CVec target;   /* 0x70 */
    u8 mtx[0x30];        /* 0x7C */
} Lc1212C;

typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0x4];
    u32 unk_C;
    u8 pad_10[0x4];
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    Vec3 unk_1C;
    u8 pad_28[0x24];
    Vec3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x8];
    u16 unk_66;
} fn_1_10AF0_LiveCamState;

typedef struct {
    f32 x, y, z;
} fn_1_103B0_LiveCamVec;

#ifndef FZGX_TYPEDEF_Cam
#define FZGX_TYPEDEF_Cam
typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1C[0x18];
    V3 unk_34;
    u8 pad_40[0x18];
    f32 unk_58;
    u8 pad_5C[0xC];
    s16 unk_68;
    u8 pad_6A[4];
    s16 unk_6E;
    V3 unk_70;
    u8 unk_7C[0x40];
} Cam;
#endif

typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    s16 unk_4;
    u8 pad_6[0xE];
    s16 unk_14;
    u8 pad_16[0x6];
    fn_1_103B0_LiveCamVec pos;
    u8 pad_28[0x24];
    fn_1_103B0_LiveCamVec target;
    f32 fov;
    s16 roll;
    u8 pad_5E[0x6];
    u16 unk_64;
} LiveCamState;
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u32 fn_80008E30(u32);
#ifdef __MWERKS__
extern u8 lbl_1_bss_17B4[12];
#endif
extern char *strcpy(char *dst, const char *src);
extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, LoadFile *image);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern void fn_1_6DD0(u8 index);
extern u32 * fn_1_1289C(u32 *);
extern int fn_1_4C10(void);
extern s32 fn_1_40BB4(void);
extern u32 fn_1_F2F34(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern const struct fn_1_107B8_lbl_1_rodata_4E0 lbl_1_rodata_4E0;
#ifdef __MWERKS__
extern f32 lbl_1_bss_1160[403];
#endif
extern s8 fn_1_5370(s8 arg0, s32 arg1);
extern const f32 lbl_1_rodata_4F4[19];
extern u32 lbl_801A63C0;
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_862A8(int, V3 *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern s32 lbl_8006D24C(f32, f32);
extern int sprintf(char *s, const char *format, ...);
extern void *fn_1_86254(int index);
extern s8 fn_1_86624(void);
extern void fn_1_8A0C(s16 index);
extern void fn_1_56B8(void);
extern u32 fn_1_864E8(int index);
extern void camera_set_selected_value(u8 value);
extern void camera_set_result(s16 value);
extern void *memset(void *, int, u32);
extern s8 fn_1_A5DC4(void);
extern s32 fn_1_F7BE4(s16 arg0);
extern u8 fn_1_F8CF0(s32 shift);
extern char *lbl_1_data_212A8[45];
extern void fn_1_A1588(void *h, u8 track);
extern void fn_1_A1964(u8 arg);
extern void fn_1_A1CE8(u32 arg0);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_49410(void);
extern void fn_1_4954C(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_495A0(f32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_495B0(u32 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern f32 fn_1_4B068(const char *text);
#include "font_color.h"
#include "fzgx_interior.h"
extern u16 fn_1_48690(u32 unused);
extern u16 fn_1_486C4(u32 value);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern const FontDrawPacket lbl_1_rodata_26F8;
extern s16 fn_1_7B054(void);
extern void fn_1_10138(void *cam);
extern void fn_1_8840(void);
extern void fn_1_E688(f32 alpha);
extern void fn_1_494DC(s16 index);
extern void fn_1_A8F40(u8 arg0);
extern f32 fn_1_8652C(int index);
extern void fn_1_520A0(void);
extern void fn_1_52070(u32 value);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_520CC(void);
extern void fn_1_1138C(fn_1_1138C_Cam *c);
extern void fn_1_11748(Cam *c);
extern void fn_1_11ABC(fn_1_11ABC_LiveCamera *camera);
extern void fn_1_11E98(Cam11E98 *cam);
extern void fn_1_107B8(fn_1_107B8_Sig_fn_1_101D0_Fn_1_101D0_State *cam);
extern void fn_1_10268(Camera_1_10268 *arg);
extern void fn_1_DA34(void);
extern void fn_1_11544(LiveCam *cam);
extern void fn_1_1189C(LcState *state);
extern void fn_1_11C08(fn_1_11C08_Camera *cam);
extern void fn_1_1212C(Lc1212C *cam);
extern void fn_1_10AF0(fn_1_10AF0_LiveCamState *cam);
extern void fn_1_103B0(LiveCamState *cam);
extern u8 fn_1_3F1F8(void);
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_80006E10(const char *path);
extern s32 fn_1_465D0(const char *path, s32 arg1);
extern u32 lbl_801A6410;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_862D4(int index, Vec3 *out);
extern s32 fn_1_15578(void *, fn_1_11544_LiveCamVec *, void *, void *, u32, void *, s32, sptr, sptr, void *);
extern void fn_8006E2B0(void *, Vec3 *);
extern const f64 lbl_1_rodata_580;
extern const f64 lbl_1_rodata_588;
extern u32 lbl_1_bss_F5C;
extern s32 camera_get_state(void);
extern void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern s32 fn_1_20A5C(Vec3 *pos, f32 *out_t);
extern f32 lbl_1_bss_17F0;
extern f32 lbl_1_bss_17F4;
extern void fn_1_8645C(int index, void *arg);
extern void lbl_8006DBAC(void *);
extern void lbl_8006DB74(void *);
extern void fn_8006FA24(f32, void *, void *, void *);
extern void lbl_8006E1F0(f32 *, f32, f32, f32);
extern u8 fn_1_1350C(LoadFile *file, u8 *arg1);
extern u8 fn_1_A5848(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_17C0;
#endif
extern void fn_1_101D0(Fn_1_101D0_State *self);
extern void fn_1_FCB0();
extern void fn_1_A5858(u8 value);
extern uptr fn_1_8627C(s32 index);
extern u32 fn_1_584AC(void);
extern void fn_1_FB50(fn_1_FB50_LiveCamera *camera);
extern void lbl_8006DD14(void *, void *);
extern void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2);
extern void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2);
extern void fn_8006F4E0(s16 *arg0);
extern void fn_1_549F4(void *, void *, f32, f32, f32, f32);
extern void fn_1_54DCC(u8 *data);
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006D5F0(Vec3 *, Vec3 *, f32);
extern void live_camera_set_shake(s32 value, const f32 *delta);
extern const f32 lbl_1_rodata_608[13];
extern const f32 lbl_1_rodata_604;
extern Cam11E98Vec lbl_1_rodata_63C;
extern void fn_8006ED0C(Vec3 *arg0, Vec3 *arg1, s16 *arg2);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void lbl_8006D7DC(Lc1212CVec *);

/* fzgx:begin fn_1_FA84 */
struct fn_1_FA84_lbl_1_bss_1148 {
#ifdef __MWERKS__
    u8 pad_0[0x67C];
#endif
    uptr unk_67C;
    uptr unk_680;
    uptr unk_684;
};
#ifdef __MWERKS__
#define LIVECAM_BUFFERS lbl_1_bss_1148
#else
#define LIVECAM_BUFFERS lbl_1_bss_17C4
#endif
struct fn_1_FA84_lbl_1_data_43B8 {
#ifdef __MWERKS__
    u8 pad_0[0x13C];
#endif
    u32 unk_13C;
    u32 unk_140;
    u32 unk_144;
};


void fn_1_FA84(void) {
    struct fn_1_FA84_lbl_1_data_43B8 *p_lbl_1_data_43B8;
    struct fn_1_FA84_lbl_1_bss_1148 *p_lbl_1_bss_1148;
    u32 v0;
    uptr v1;
    uptr v2;
    u32 v3;
    u32 v4;
    uptr v5;
    uptr v6;
    s32 v7;
    u32 v8;
    p_lbl_1_data_43B8 = (struct fn_1_FA84_lbl_1_data_43B8 *)&LIVECAM_DATA_BASE;
    p_lbl_1_bss_1148 = (struct fn_1_FA84_lbl_1_bss_1148 *)&LIVECAM_BUFFERS;
    v1 = 0;
    v3 = 0;
    if ((s32)p_lbl_1_data_43B8->unk_13C > 0) {
    p_lbl_1_data_43B8->unk_13C = -1;
    v0 = *(u32 *)&lbl_801A6410;
    v1 = (uptr)FZGX_RUN_ADDR((u8 *)p_lbl_1_data_43B8 + 104, lbl_1_data_4420);
    v2 = p_lbl_1_bss_1148->unk_67C;
    v3 = 1541;
    fn_1_46B4(v0, (void *)v2, (const char *)v1, v3);
    }
    v4 = v0;
    v5 = v1;
    v6 = v2;
    v7 = v3;
    if ((s32)p_lbl_1_data_43B8->unk_140 > 0) {
    p_lbl_1_data_43B8->unk_140 = -1;
    v4 = *(u32 *)&lbl_801A6410;
    v5 = (uptr)FZGX_RUN_ADDR((u8 *)p_lbl_1_data_43B8 + 104, lbl_1_data_4420);
    v6 = p_lbl_1_bss_1148->unk_680;
    v7 = 1542;
    fn_1_46B4(v4, (void *)v6, (const char *)v5, v7);
    }
    v8 = v4;
    if ((s32)p_lbl_1_data_43B8->unk_144 > 0) {
    p_lbl_1_data_43B8->unk_144 = -1;
    v8 = *(u32 *)&lbl_801A6410;
    fn_1_46B4(v8, (void *)p_lbl_1_bss_1148->unk_684, FZGX_RUN_ADDR((const char *)((u8 *)p_lbl_1_data_43B8 + 104), lbl_1_data_4420), 1543);
    }
}
#undef LIVECAM_BUFFERS
/* fzgx:end fn_1_FA84 */

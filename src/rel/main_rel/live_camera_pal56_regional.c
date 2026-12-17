/* PAL (GFZP01) code-only regional fragments of rel/main_rel/live_camera.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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

void fn_1_DA34(void);
typedef struct {
    u8 pad_0[6];
    s16 unk_6;
    s16 unk_8;
} DA6CArg;
void fn_1_DA6C(DA6CArg *arg0);
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[4];
    s16 unk_6;
    u8 pad_8[4];
    u32 unk_C;
    u8 pad_10[0x54];
    u16 unk_64;
} Fn1DE14State;
void fn_1_DE14(Fn1DE14State *state);
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn1DF74Vec; /* local view of lbl_1_rodata_4E0 */
typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
} Fn1DF74Rodata; /* the retail TU's .data before the strings this function prints, so the strings land at their retail offsets */
#ifdef __MWERKS__
u8 fn_1_DF74_fzgx_obj_lbl_1_data_43B8[0xC] = {1};
#else
FZGX_OWNER(lbl_1_data_43B8);
#define fn_1_DF74_fzgx_obj_lbl_1_data_43B8 (*(u8 (*)[12])(lbl_1_data_43B8__fzgx_owner + 0x0))
#endif
u8 fn_1_DF74_fzgx_pool_gap_43C4[0x1CC] = {1};
struct {
    u8 note[2];
    char text[6];
} fn_1_DF74_fzgx_pool_data_4590 = {{0x81, 0xF4}, "%s"};
struct {
    u8 note[2];
    char text[14];
} fn_1_DF74_fzgx_pool_data_4598 = {{0x81, 0xF4}, "Brain Cleaner"};
struct {
    u8 note[2];
    char text[30];
} fn_1_DF74_fzgx_pool_data_45A8 = {{0x81, 0xF4}, "Cover of Mute City's theme"};
struct {
    u8 note[2];
    char text[26];
} fn_1_DF74_fzgx_pool_data_45C8 = {{0x81, 0xF4}, "Cover of Big Blue's theme"};
#ifdef __MWERKS__
u8 fn_1_DF74_fzgx_obj_lbl_1_bss_1148[8];
f32 fn_1_DA34__fn_1_DF74_lbl_1_bss_1148__fzgx_offset_8;
f32 fn_1_DA34__fn_1_DF74_lbl_1_bss_1148__fzgx_offset_C;
f32 fn_1_DA34__fn_1_DF74_lbl_1_bss_1148__fzgx_offset_10;
#else
#define fn_1_DF74_fzgx_obj_lbl_1_bss_1148 (*(u8 (*)[8])(lbl_1_bss_1148__fzgx_owner + 0x0))
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1148__fzgx_offset_8 (*(f32 *)(lbl_1_bss_1148__fzgx_owner + 0x8))
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1148__fzgx_offset_C (*(f32 *)(lbl_1_bss_1148__fzgx_owner + 0xC))
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1148__fzgx_offset_10 (*(f32 *)(lbl_1_bss_1148__fzgx_owner + 0x10))
#endif
u8 fn_1_DF74_fzgx_pool_gap_115C[4];
#ifdef __MWERKS__
Fn1DF74Vec fn_1_DF74_fzgx_obj_lbl_1_bss_1160;
f32 fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_C;
f32 fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_10;
s16 fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_14;
s16 fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_16;
char fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_18[44][0x22];
s16 fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_5F0;
#else
#define fn_1_DF74_fzgx_obj_lbl_1_bss_1160 (*(Fn1DF74Vec *)(lbl_1_bss_1160__fzgx_owner + 0x0))
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_C (*(f32 *)(lbl_1_bss_1160__fzgx_owner + 0xC))
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_10 (*(f32 *)(lbl_1_bss_1160__fzgx_owner + 0x10))
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_14 (*(s16 *)(lbl_1_bss_1160__fzgx_owner + 0x14))
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_16 (*(s16 *)(lbl_1_bss_1160__fzgx_owner + 0x16))
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_18 (*(char (*)[44][34])(lbl_1_bss_1160__fzgx_owner + 0x18))
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_5F0 (*(s16 *)(lbl_1_bss_1160__fzgx_owner + 0x5F0))
#endif
s16 fn_1_DF74_fzgx_pool_gap_1752;
#ifdef __MWERKS__
s16 fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_5F4[44];
#else
#define fn_1_DA34__fn_1_DF74_lbl_1_bss_1160__fzgx_offset_5F4 (*(s16 (*)[44])(lbl_1_bss_1160__fzgx_owner + 0x5F4))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_DF74_fzgx_bss_prime(void);
#pragma section code_type ".text"
void fn_1_DF74(void);
#include "rel/main_rel/rob.h"
#include "rel/main_rel/game_mode.h"
struct fn_1_E174_lbl_1_bss_1148 {
    u8 pad_0[0x8];
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0xF];
    f32 unk_24;
    u8 pad_28[0x4];
    s16 unk_2C;
    s16 unk_2E;
    u8 pad_30[0x5D8];
    s16 unk_608;
    u8 pad_60A[0x5A];
    u8 unk_664;
};
struct fn_1_E174_lbl_1_data_43B8 {
    u8 pad_0[LIVECAM_44F4_OFS(0x148)];
    s16 unk_148;
    s16 unk_14A;
    s16 unk_14C;
};
struct fn_1_E174_lbl_1_bss_9F8 {
    u8 pad_0[0x12];
    u16 unk_12;
};
#ifndef FZGX_STRUCT_fn_1_E174_lbl_1_rodata_4E0
#define FZGX_STRUCT_fn_1_E174_lbl_1_rodata_4E0
struct fn_1_E174_lbl_1_rodata_4E0 {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0x4];
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
};
#endif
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
extern const struct fn_1_107B8_lbl_1_rodata_4E0 lbl_1_rodata_4E0;
extern u8 lbl_1_bss_6F243;
extern u32 fn_1_F2F34(void);
extern s32 fn_1_40BB4(void);
extern void fn_1_A1588(void *h, u8 track);
extern void fn_1_A1964(u8 arg);
extern void fn_1_A1CE8(u32 arg0);
extern void fn_1_A2D84(u32 arg0);
void fn_1_E174(void);
typedef struct {
    u8 r, g, b, a;
} Fn1E688Color; /* the retail TU's .data before the strings this function prints, so the strings land at their retail offsets */
#ifdef __MWERKS__
u8 fn_1_E688__fn_1_E688_fzgx_obj_lbl_1_data_43B8[0xC] = {1};
#else
FZGX_OWNER(lbl_1_data_43B8);
#define fn_1_E688__fn_1_E688_fzgx_obj_lbl_1_data_43B8 (*(u8 (*)[12])(lbl_1_data_43B8__fzgx_owner + 0x0))
#endif
u8 fn_1_E688_fzgx_pool_gap_43C4[0x220] = {1};
#ifdef __MWERKS__
u8 fn_1_E688__fn_1_E688_fzgx_obj_lbl_1_bss_1148[0xC];
f32 fn_1_E688__fn_1_E688_lbl_1_bss_1148__fzgx_offset_C;
f32 fn_1_E688__fn_1_E688_lbl_1_bss_1148__fzgx_offset_10;
#else
#define fn_1_E688__fn_1_E688_fzgx_obj_lbl_1_bss_1148 (*(u8 (*)[12])(lbl_1_bss_1148__fzgx_owner + 0x0))
#define fn_1_E688__fn_1_E688_lbl_1_bss_1148__fzgx_offset_C (*(f32 *)(lbl_1_bss_1148__fzgx_owner + 0xC))
#define fn_1_E688__fn_1_E688_lbl_1_bss_1148__fzgx_offset_10 (*(f32 *)(lbl_1_bss_1148__fzgx_owner + 0x10))
#endif
u8 fn_1_E688_fzgx_pool_gap_115C[4];
#ifdef __MWERKS__
u8 fn_1_E688__fn_1_E688_fzgx_obj_lbl_1_bss_1160[0xC];
f32 fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_C;
f32 fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_10;
#else
#define fn_1_E688__fn_1_E688_fzgx_obj_lbl_1_bss_1160 (*(u8 (*)[12])(lbl_1_bss_1160__fzgx_owner + 0x0))
#define fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_C (*(f32 *)(lbl_1_bss_1160__fzgx_owner + 0xC))
#define fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_10 (*(f32 *)(lbl_1_bss_1160__fzgx_owner + 0x10))
#endif
s16 fn_1_E688_fzgx_pool_gap_1174;
#ifdef __MWERKS__
s16 fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_16;
char fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_18[44][0x22];
s16 fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_5F0;
#else
#define fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_16 (*(s16 *)(lbl_1_bss_1160__fzgx_owner + 0x16))
#define fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_18 (*(char (*)[44][34])(lbl_1_bss_1160__fzgx_owner + 0x18))
#define fn_1_E688__fn_1_E688_lbl_1_bss_1160__fzgx_offset_5F0 (*(s16 *)(lbl_1_bss_1160__fzgx_owner + 0x5F0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_E688_fzgx_pool_prime(void);
__declspec(section ".fzgxpool") void fn_1_E688_fzgx_bss_prime(void);
#pragma section code_type ".text"
#include "rel/main_rel/rob.h"
struct fn_1_EBE4_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};
struct fn_1_EBE4_lbl_1_bss_1148 {
    u8 unk_0;
    u8 pad_1[0xB];
    f32 unk_C;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0x64F];
    u8 unk_664;
    u8 pad_665[0x1];
    u16 unk_666;
    u32 unk_668;
    u8 unk_66C;
    u8 pad_66D[0x3];
    u32 unk_670;
    u32 unk_674;
    u8 unk_678;
};
struct fn_1_EBE4_lbl_1_data_43B8 {
    u8 pad_0[LIVECAM_44F4_OFS(0x148)];
    s16 unk_148;
    u16 unk_14A;
    u16 unk_14C;
};
typedef struct {
    u32 w0;
    u32 w1;
} EBE4Pair;
extern const f32 lbl_1_rodata_4F4[19];
extern u8 lbl_1_bss_6F243;
extern s16 fn_1_7B054(void);
extern u32 fn_1_F2F34(void);
extern void fn_1_A1588(void *h, u8 track);
extern void fn_1_A1CE8(u32 arg0);
extern void fn_1_10138(void *cam);
extern void fn_1_8840(void);
void fn_1_EBE4(struct fn_1_EBE4_Arg0 *arg0, s32 arg1, u32 arg2, f32 arg3);
typedef struct {
    u8 pad[2];
    s16 state;
} Fn1EE04Context;
typedef void (*Fn1EE04Handler)(Fn1EE04Context *, void *);
void fn_1_EE04(Fn1EE04Context *context);
#ifndef GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
#define GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
#ifndef GAME_MAIN_REL_ADXT_STOP_TYPES_H
#define GAME_MAIN_REL_ADXT_STOP_TYPES_H
#endif  // GAME_MAIN_REL_ADXT_STOP_TYPES_H
typedef struct {
    u8 unk_0;
    u8 pad_1;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u16 unk_8;
    u8 pad_A[0x2];
    u32 unk_C;
    u16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State;
#endif  // GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
struct fn_1_EE44_Arg0 {
    u8 unk_0;
    u8 pad_1;
    s16 unk_2, unk_4, unk_6, unk_8;
    u8 pad_A[2];
    u32 unk_C;
    u8 pad_10[2];
    s16 unk_12, unk_14;
    u8 pad_16[6];
    Vec3 unk_1C;
    Vec3 unk_28;
    u8 pad_34[0x18];
    f32 unk_4C[3];
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[2];
    f32 unk_60;
    u16 unk_64;
    u8 pad_66[4];
    u16 unk_6A;
    u8 pad_6C[4];
    f32 unk_70[3];
    u8 pad_7C[0x80];
    u8 unk_FC[0x30];
    u8 unk_12C[0x30];
    u8 unk_15C[4];
};
#include "game/main_rel/car_types.h"
typedef CarProgress fn_1_EE44_Object;
typedef void (*Fn1EE44Handler)(struct fn_1_EE44_Arg0 *, void *); /* retail: the handler tables are lbl_1_data_4440 (+0x88 of lbl_1_data_43B8) and its entry 7 (+0xA4) */
#define LIVECAM_HANDLERS_88 FZGX_RUN_ADDR((Fn1EE44Handler *)((u8 *)p_lbl_1_data_43B8 + 0x88), (Fn1EE44Handler *)&lbl_1_data_4440)
#define LIVECAM_HANDLERS_A4 FZGX_RUN_ADDR((Fn1EE44Handler *)((u8 *)p_lbl_1_data_43B8 + 0xA4), (Fn1EE44Handler *)&lbl_1_data_4440 + 7)
inline void update_mode(struct fn_1_EE44_Arg0 *arg0, u8 *pool);
void fn_1_EE44(struct fn_1_EE44_Arg0 *arg0, f32 arg1);
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[0x4];
    s16 unk_6;
    u8 pad_8[0xA];
    s16 unk_12;
} fn_1_F3D0_Arg;
#ifdef __MWERKS__
char fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_data_43B8[12] = "OVERTAKE";
char fn_1_F3D0__fzgx_obj_lbl_1_data_43C4[5] = "JUMP";
char fn_1_F3D0__fzgx_obj_lbl_1_data_43CC[9] = "ENEMYHIT";
char fn_1_F3D0__fzgx_obj_lbl_1_data_43D8[8] = "WALLHIT";
char fn_1_F3D0__fzgx_obj_lbl_1_data_43E0[11] = "SIDEBYSIDE";
char fn_1_F3D0__fzgx_obj_lbl_1_data_43EC[6] = "START";
char fn_1_F3D0__fzgx_obj_lbl_1_data_43F4[5] = "GOAL";
char fn_1_F3D0__fzgx_obj_lbl_1_data_43FC[4] = "LAP";
#else
FZGX_OWNER(lbl_1_data_43B8);
#define fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_data_43B8 (*(char (*)[12])(lbl_1_data_43B8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_43C4);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_43C4 (*(char (*)[5])(lbl_1_data_43C4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_43CC);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_43CC (*(char (*)[9])(lbl_1_data_43CC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_43D8);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_43D8 (*(char (*)[8])(lbl_1_data_43D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_43E0);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_43E0 (*(char (*)[11])(lbl_1_data_43E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_43EC);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_43EC (*(char (*)[6])(lbl_1_data_43EC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_43F4);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_43F4 (*(char (*)[5])(lbl_1_data_43F4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_43FC);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_43FC (*(char (*)[4])(lbl_1_data_43FC__fzgx_owner + 0x0))
#endif
const char *fn_1_F3D0__fzgx_pool_fzgx_obj_lbl_1_data_4400[8] = {
    fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_data_43B8, fn_1_F3D0__fzgx_obj_lbl_1_data_43C4, fn_1_F3D0__fzgx_obj_lbl_1_data_43CC,
    fn_1_F3D0__fzgx_obj_lbl_1_data_43D8, fn_1_F3D0__fzgx_obj_lbl_1_data_43E0, fn_1_F3D0__fzgx_obj_lbl_1_data_43EC,
    fn_1_F3D0__fzgx_obj_lbl_1_data_43F4, fn_1_F3D0__fzgx_obj_lbl_1_data_43FC,
};
char fn_1_F3D0__fzgx_pool_fzgx_obj_lbl_1_data_4420[16] = "live_camera.c";
char fn_1_F3D0__fzgx_pool_fzgx_obj_lbl_1_data_4430[16] = "livecam error\n";
#ifdef __MWERKS__
extern void (*fn_1_F3D0__fzgx_obj_lbl_1_data_4440[14])(void);
u32 fn_1_F3D0__lbl_1_data_4440__fzgx_offset_38[3] = { 0x00110000, 0x000C1100, 0x000C1100 };
u32 fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_data_4484[28] = {
    0x00010000, 0x1, 0x3, 0x5, 0x7, 0x8, 0x9, 0xA, 0xB, 0xD, 0xE, 0xF, 0x10, 0x11,
    0x15, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x1,
};
#endif
#ifdef __MWERKS__
u32 fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_data_44F4[3] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };
#else
FZGX_OWNER(lbl_1_data_44F4);
#define fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_data_44F4 (*(u32 (*)[3])(lbl_1_data_44F4__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u16 fn_1_F3D0__lbl_1_data_44F4__fzgx_offset_C[4] = { 0x2A, 0x2A, 0x3C, 0 };
#endif
#ifdef __MWERKS__
char fn_1_F3D0__fzgx_obj_lbl_1_data_4508[12] = "AUTO CAMERA";
char fn_1_F3D0__fzgx_obj_lbl_1_data_4514[14] = "COURSE CAMERA";
char fn_1_F3D0__fzgx_obj_lbl_1_data_4524[11] = "CAR CAMERA";
char fn_1_F3D0__fzgx_obj_lbl_1_data_4530[14] = "SELECT CAMERA";
char fn_1_F3D0__fzgx_obj_lbl_1_data_4540[17] = "LIVECAM MODE MAX";
char fn_1_F3D0__fzgx_obj_lbl_1_data_4554[18] = "OLD RANDOM CAMERA";
#else
FZGX_OWNER(lbl_1_data_4508);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_4508 (*(char (*)[12])(lbl_1_data_4508__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_4514);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_4514 (*(char (*)[14])(lbl_1_data_4514__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_4524);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_4524 (*(char (*)[11])(lbl_1_data_4524__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_4530);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_4530 (*(char (*)[14])(lbl_1_data_4530__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_4540);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_4540 (*(char (*)[17])(lbl_1_data_4540__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_4554);
#define fn_1_F3D0__fzgx_obj_lbl_1_data_4554 (*(char (*)[18])(lbl_1_data_4554__fzgx_owner + 0x0))
#endif
char fn_1_F3D0__fzgx_obj_lbl_1_data_4568[12] = "TABLE MODE";
const char *fn_1_F3D0__lbl_1_data_4568__fzgx_offset_C[7] = {
    fn_1_F3D0__fzgx_obj_lbl_1_data_4508, fn_1_F3D0__fzgx_obj_lbl_1_data_4514, fn_1_F3D0__fzgx_obj_lbl_1_data_4524,
    fn_1_F3D0__fzgx_obj_lbl_1_data_4530, fn_1_F3D0__fzgx_obj_lbl_1_data_4540, fn_1_F3D0__fzgx_obj_lbl_1_data_4554,
    fn_1_F3D0__fzgx_obj_lbl_1_data_4568,
};
#ifdef __MWERKS__
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_28[8] = "\x81\xF4%s";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_30[16] = "\x81\xF4" "Brain Cleaner";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_40[32] = "\x81\xF4" "Cover of Mute City's theme";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_60[28] = "\x81\xF4" "Cover of Big Blue's theme";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_7C[4] = "%s";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_80[4] = "]";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_84[4] = "[";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_88[8] = "\t\n\v\f\r";
#endif
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_90[16] = "GAME CAMERA\n";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_A0[24] = "LIVE WITH GAME CAMERA\n";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_B8[16] = "SELECT CAMERA\n";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_C8[4] = "%s\n";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_CC[4] = "%4d";
#ifdef __MWERKS__
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_D0[4] = "cam";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_D4[28] = "livecam_stage_demo_%d.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_F0[28] = "livecam_stage_demo_1.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_10C[24] = "livecam_stage_50_4p.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_124[24] = "livecam_stage_50_3p.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_13C[24] = "livecam_stage_50_2p.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_154[32] = "livecam_stage_demo_50_end.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_174[24] = "livecam_stage_%d.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_18C[20] = "livecam_stage_1.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_1A0[4] = "..";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_1A4[16] = "livecam_%d.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_1B4[16] = "livecam_1.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_1C4[20] = "livecam_ball_%d.bin";
char fn_1_F3D0__lbl_1_data_4568__fzgx_offset_1D8[20] = "livecam_ball_1.bin";
#endif
#ifdef __MWERKS__
u32 fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_bss_1148[2];
f32 fn_1_F3D0__lbl_1_bss_1148__fzgx_offset_8;
u32 fn_1_F3D0__lbl_1_bss_1148__fzgx_offset_C[2];
u8 fn_1_F3D0__fzgx_obj_lbl_1_bss_115C;
#else
#define fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_bss_1148 (*(u32 (*)[2])(lbl_1_bss_1148__fzgx_owner + 0x0))
#define fn_1_F3D0__lbl_1_bss_1148__fzgx_offset_8 (*(f32 *)(lbl_1_bss_1148__fzgx_owner + 0x8))
#define fn_1_F3D0__lbl_1_bss_1148__fzgx_offset_C (*(u32 (*)[2])(lbl_1_bss_1148__fzgx_owner + 0xC))
#define fn_1_F3D0__fzgx_obj_lbl_1_bss_115C (*(u8 *)(lbl_1_bss_115C__fzgx_owner + 0x0))
#endif
u8 fn_1_F3D0__fzgx_pool_gap_bss_115D;
u16 fn_1_F3D0__fzgx_pool_lbl_1_bss_1148_gap_115D_fill_115E;
#ifdef __MWERKS__
f32 fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_bss_1160[3];
u32 fn_1_F3D0__lbl_1_bss_1160__fzgx_offset_C[400];
u8 fn_1_F3D0__fzgx_obj_lbl_1_bss_17AC;
#else
#define fn_1_F3D0__fn_1_F3D0_fzgx_obj_lbl_1_bss_1160 (*(f32 (*)[3])(lbl_1_bss_1160__fzgx_owner + 0x0))
#define fn_1_F3D0__lbl_1_bss_1160__fzgx_offset_C (*(u32 (*)[400])(lbl_1_bss_1160__fzgx_owner + 0xC))
#define fn_1_F3D0__fzgx_obj_lbl_1_bss_17AC (*(u8 *)(lbl_1_bss_17AC__fzgx_owner + 0x0))
#endif
u8 fn_1_F3D0__fzgx_pool_gap_bss_17AD;
u16 fn_1_F3D0__fzgx_pool_lbl_1_bss_1148_gap_17AD_fill_17AE;
#pragma section code_type ".fzgxpool"
void fn_1_F3D0_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_1_F3D0(fn_1_F3D0_Arg *arg);
typedef struct {
#ifdef __MWERKS__
    u8 pad_0[0x67C];
#endif
    uptr unk_67C;
    uptr unk_680;
    uptr unk_684;
} fn_1_F6A8_Bss1148;
#ifdef __MWERKS__
#define LIVECAM_BUFFERS lbl_1_bss_1148
#else
#define LIVECAM_BUFFERS lbl_1_bss_17C4
#endif
#define ALIGN32(n) (((n) + 0x1F) & ~0x1F)
void fn_1_F6A8(void);
#undef ALIGN32
#undef LIVECAM_BUFFERS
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
void fn_1_FA84(void);
#undef LIVECAM_BUFFERS
void fn_1_FB50(fn_1_FB50_LiveCamera *camera);
void fn_1_FCB0();
void fn_1_10138(void *cam);
u32 fn_1_101C0(void);
void fn_1_101D0(Fn_1_101D0_State *self);
typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
} Bss_1_17D0;
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    f32 unk_1C;
    s16 unk_20;
} Copy_1_10268;
void fn_1_10268(Camera_1_10268 *arg);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_103B0_fzgx_pool_prime1(void);
static const u32 fn_1_103B0_fzgx_pool_table2[4] = {0x0032FFFF, 0x000000FF, 0x000000FF, 0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_103B0_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_103B0_fzgx_pool_prime3(void);
static const u32 fn_1_103B0_fzgx_pool_table4[1] = {0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_103B0_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_103B0_fzgx_pool_prime5(void);
static const u32 fn_1_103B0_fzgx_pool_table6[1] = {0x9999999A}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_103B0_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_103B0_fzgx_pool_prime7(void);
#pragma section code_type ".text"
typedef struct {
    u32 unk_0;
    fn_1_103B0_LiveCamVec pos;
    fn_1_103B0_LiveCamVec target;
    f32 fov;
    s16 roll;
    s16 pad_22;
} LiveCamFrame; /* lbl_1_bss_17C4.unk_0 element, 0x54 bytes */
typedef struct {
    u32 duration;
    f32 rate;
    LiveCamFrame from;
    LiveCamFrame to;
    s16 mode;
    s16 pad_52;
} LiveCamKey;
CHECK_SIZE_FIXED(LiveCamKey, 0x54); /* file records, swapped by FZGX_LIVECAM_SWAP_KEYS */
void fn_1_103B0(LiveCamState *cam);
typedef struct {
    u32 unk_0;
    Vec3 unk_4;
    Vec3 unk_10;
    s16 unk_1C;
    u8 pad_1E[0x2];
    f32 unk_20;
    u8 unk_24;
    u8 pad_25[0x3];
} fn_1_107B8_Record;
CHECK_SIZE_FIXED(fn_1_107B8_Record, 0x28); /* file records, swapped by FZGX_LIVECAM_SWAP_RECORDS */
typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
} fn_1_107B8_Obj17D0;
#ifdef __MWERKS__
u8 fn_1_107B8__fzgx_obj_lbl_1_bss_1148[0x14];
#else
#define fn_1_107B8__fzgx_obj_lbl_1_bss_1148 (*(u8 (*)[20])(lbl_1_bss_1148__fzgx_owner + 0x0))
#endif
u8 fn_1_107B8__fzgx_pool_gap_115C[0x658];
#ifdef __MWERKS__
u8 fn_1_107B8__fzgx_obj_lbl_1_bss_17B4;
#else
#define fn_1_107B8__fzgx_obj_lbl_1_bss_17B4 (*(u8 *)(lbl_1_bss_17B4__fzgx_owner + 0x0))
#endif
u8 fn_1_107B8__fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b1;
u8 fn_1_107B8__fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b2;
u8 fn_1_107B8__fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b3;
#ifdef __MWERKS__
s32 fn_1_107B8__lbl_1_bss_17B4__fzgx_offset_4;
s32 fn_1_107B8__lbl_1_bss_17B4__fzgx_offset_8;
#else
#define fn_1_107B8__lbl_1_bss_17B4__fzgx_offset_4 (*(s32 *)(lbl_1_bss_17B4__fzgx_owner + 0x4))
#define fn_1_107B8__lbl_1_bss_17B4__fzgx_offset_8 (*(s32 *)(lbl_1_bss_17B4__fzgx_owner + 0x8))
#endif
u8 fn_1_107B8__fzgx_pool_gap_17C0[4];
#ifdef __MWERKS__
u32 fn_1_107B8__fzgx_obj_lbl_1_bss_17C4;
fn_1_107B8_Record *fn_1_107B8__lbl_1_bss_17C4__fzgx_offset_4; /* livecam_N.bin records */
Vec3 *fn_1_107B8__lbl_1_bss_17C4__fzgx_offset_8; /* livecam_ball_N.bin points */
#else
#define fn_1_107B8__fzgx_obj_lbl_1_bss_17C4 (*(uptr *)&lbl_1_bss_17C4.unk_0)
#define fn_1_107B8__lbl_1_bss_17C4__fzgx_offset_4 (*(fn_1_107B8_Record **)&lbl_1_bss_17C4.unk_4)
#define fn_1_107B8__lbl_1_bss_17C4__fzgx_offset_8 (*(Vec3 **)&lbl_1_bss_17C4.unk_8)
#endif
#ifdef __MWERKS__
fn_1_107B8_Obj17D0 fn_1_107B8__fzgx_obj_lbl_1_bss_17D0;
f32 fn_1_107B8__lbl_1_bss_17D0__fzgx_offset_18;
f32 fn_1_107B8__lbl_1_bss_17D0__fzgx_offset_1C;
#else
FZGX_OWNER(lbl_1_bss_17D0);
#define fn_1_107B8__fzgx_obj_lbl_1_bss_17D0 (*(fn_1_107B8_Obj17D0 *)(lbl_1_bss_17D0__fzgx_owner + 0x0))
#define fn_1_107B8__lbl_1_bss_17D0__fzgx_offset_18 (*(f32 *)(lbl_1_bss_17D0__fzgx_owner + 0x18))
#define fn_1_107B8__lbl_1_bss_17D0__fzgx_offset_1C (*(f32 *)(lbl_1_bss_17D0__fzgx_owner + 0x1C))
#endif
#ifdef __MWERKS__
char fn_1_107B8__fzgx_obj_lbl_1_data_43B8[12] = "OVERTAKE";
#else
FZGX_OWNER(lbl_1_data_43B8);
#define fn_1_107B8__fzgx_obj_lbl_1_data_43B8 (*(char (*)[12])(lbl_1_data_43B8__fzgx_owner + 0x0))
#endif
u8 fn_1_107B8__fzgx_pool_gap_43C4[0xC0] = {1};
#ifdef __MWERKS__
u32 fn_1_107B8__fzgx_obj_lbl_1_data_4484[27] = {0x00010000};
#else
FZGX_OWNER(lbl_1_data_4484);
#define fn_1_107B8__fzgx_obj_lbl_1_data_4484 (*(u32 (*)[27])(lbl_1_data_4484__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_107B8__lbl_1_data_4484__fzgx_offset_6C = 1;
#else
#define fn_1_107B8__lbl_1_data_4484__fzgx_offset_6C (*(u32 *)(lbl_1_data_4484__fzgx_owner + 0x6C))
#endif
#ifdef __MWERKS__
s32 fn_1_107B8__fzgx_obj_lbl_1_data_44F4 = -1;
s32 fn_1_107B8__lbl_1_data_44F4__fzgx_offset_4 = -1; /* livecam_N.bin record count */
s32 fn_1_107B8__lbl_1_data_44F4__fzgx_offset_8 = -1; /* livecam_ball_N.bin point count */
#else
FZGX_OWNER(lbl_1_data_44F4);
#define fn_1_107B8__fzgx_obj_lbl_1_data_44F4 (*(s32 *)(lbl_1_data_44F4__fzgx_owner + 0x0))
#define fn_1_107B8__lbl_1_data_44F4__fzgx_offset_4 (*(s32 *)(lbl_1_data_44F4__fzgx_owner + 0x4))
#define fn_1_107B8__lbl_1_data_44F4__fzgx_offset_8 (*(s32 *)(lbl_1_data_44F4__fzgx_owner + 0x8))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_bss_prime(void);
#pragma section code_type ".text"
void fn_1_107B8(fn_1_107B8_Sig_fn_1_101D0_Fn_1_101D0_State *cam);
typedef struct {
    u32 unk_0;
    Vec3 unk_4;
    Vec3 unk_10;
    s16 unk_1C;
    u8 pad_1E[0x2];
    f32 unk_20;
    u8 unk_24;
    u8 pad_25[0x3];
} LiveCamRecord;
CHECK_SIZE_FIXED(LiveCamRecord, 0x28); /* file records, swapped by FZGX_LIVECAM_SWAP_RECORDS */
typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
} LiveCamSway;
typedef struct {
    s16 unk_0;
    u8 pad_2[0x6A];
} LiveCamTiming;
#ifdef __MWERKS__
u8 fn_1_10AF0_fzgx_obj_lbl_1_bss_1148[0x14];
#else
#define fn_1_10AF0_fzgx_obj_lbl_1_bss_1148 (*(u8 (*)[20])(lbl_1_bss_1148__fzgx_owner + 0x0))
#endif
u8 fn_1_10AF0_fzgx_pool_gap_115C[0x658];
#ifdef __MWERKS__
u8 fn_1_10AF0_fzgx_obj_lbl_1_bss_17B4;
#else
#define fn_1_10AF0_fzgx_obj_lbl_1_bss_17B4 (*(u8 *)(lbl_1_bss_17B4__fzgx_owner + 0x0))
#endif
u8 fn_1_10AF0_fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b1;
u8 fn_1_10AF0_fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b2;
u8 fn_1_10AF0_fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b3;
#ifdef __MWERKS__
s32 fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17B4__fzgx_offset_4;
s32 fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17B4__fzgx_offset_8;
#else
#define fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17B4__fzgx_offset_4 (*(s32 *)(lbl_1_bss_17B4__fzgx_owner + 0x4))
#define fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17B4__fzgx_offset_8 (*(s32 *)(lbl_1_bss_17B4__fzgx_owner + 0x8))
#endif
u8 fn_1_10AF0_fzgx_pool_gap_17C0[4];
#ifdef __MWERKS__
u32 fn_1_10AF0_fzgx_obj_lbl_1_bss_17C4;
LiveCamRecord *fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17C4__fzgx_offset_4;
Vec3 *fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17C4__fzgx_offset_8;
#else
#define fn_1_10AF0_fzgx_obj_lbl_1_bss_17C4 (*(uptr *)&lbl_1_bss_17C4.unk_0)
#define fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17C4__fzgx_offset_4 (*(LiveCamRecord **)&lbl_1_bss_17C4.unk_4)
#define fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17C4__fzgx_offset_8 (*(Vec3 **)&lbl_1_bss_17C4.unk_8)
#endif
#ifdef __MWERKS__
LiveCamSway fn_1_10AF0_fzgx_obj_lbl_1_bss_17D0;
f32 fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17D0__fzgx_offset_18;
f32 fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17D0__fzgx_offset_1C;
#else
FZGX_OWNER(lbl_1_bss_17D0);
#define fn_1_10AF0_fzgx_obj_lbl_1_bss_17D0 (*(LiveCamSway *)(lbl_1_bss_17D0__fzgx_owner + 0x0))
#define fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17D0__fzgx_offset_18 (*(f32 *)(lbl_1_bss_17D0__fzgx_owner + 0x18))
#define fn_1_10AF0__fn_1_10AF0_lbl_1_bss_17D0__fzgx_offset_1C (*(f32 *)(lbl_1_bss_17D0__fzgx_owner + 0x1C))
#endif
#ifdef __MWERKS__
char fn_1_10AF0_fzgx_obj_lbl_1_data_43B8[12] = "OVERTAKE";
#else
FZGX_OWNER(lbl_1_data_43B8);
#define fn_1_10AF0_fzgx_obj_lbl_1_data_43B8 (*(char (*)[12])(lbl_1_data_43B8__fzgx_owner + 0x0))
#endif
u8 fn_1_10AF0_fzgx_pool_gap_43C4[0xC0] = {1};
#ifdef __MWERKS__
LiveCamTiming fn_1_10AF0_fzgx_obj_lbl_1_data_4484 = {1};
#else
FZGX_OWNER(lbl_1_data_4484);
#define fn_1_10AF0_fzgx_obj_lbl_1_data_4484 (*(LiveCamTiming *)(lbl_1_data_4484__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_10AF0__fn_1_10AF0_lbl_1_data_4484__fzgx_offset_6C = 1;
#else
#define fn_1_10AF0__fn_1_10AF0_lbl_1_data_4484__fzgx_offset_6C (*(u32 *)(lbl_1_data_4484__fzgx_owner + 0x6C))
#endif
#ifdef __MWERKS__
s32 fn_1_10AF0_fzgx_obj_lbl_1_data_44F4 = -1;
s32 fn_1_10AF0__fn_1_10AF0_lbl_1_data_44F4__fzgx_offset_4 = -1;
s32 fn_1_10AF0__fn_1_10AF0_lbl_1_data_44F4__fzgx_offset_8 = -1;
#else
FZGX_OWNER(lbl_1_data_44F4);
#define fn_1_10AF0_fzgx_obj_lbl_1_data_44F4 (*(s32 *)(lbl_1_data_44F4__fzgx_owner + 0x0))
#define fn_1_10AF0__fn_1_10AF0_lbl_1_data_44F4__fzgx_offset_4 (*(s32 *)(lbl_1_data_44F4__fzgx_owner + 0x4))
#define fn_1_10AF0__fn_1_10AF0_lbl_1_data_44F4__fzgx_offset_8 (*(s32 *)(lbl_1_data_44F4__fzgx_owner + 0x8))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_pool_prime1(void);
static const u32 fn_1_10AF0_fzgx_pool_table2[5] = {0x43960000, 0x43A00000, 0x436A0000, 0x43660000, 0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_pool_prime3(void);
static const u32 fn_1_10AF0_fzgx_pool_table4[1] = {0x40000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_pool_prime5(void);
static const u32 fn_1_10AF0_fzgx_pool_table6[15] = {0x3CA3D70A, 0x0032FFFF, 0x000000FF, 0x000000FF, 0x00000000, 0x3FC99999, 0x9999999A, 0x3F19999A, 0x42780000, 0x41800000, 0x3E4CCCCD, 0x40400000, 0x446B0000, 0x44228000, 0x42100000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_pool_prime7(void);
static const u32 fn_1_10AF0_fzgx_pool_table8[22] = {0x43300000, 0x00000000, 0x46121800, 0x44E10000, 0x406A4000, 0x00000000, 0x42000000, 0x43F20000, 0x43D40000, 0x44130000, 0x43DD8000, 0x43F00000, 0x43D70000, 0x00000000, 0x3FE80000, 0x00000000, 0x3FE99999, 0x9999999A, 0x3FF00000, 0x00000000, 0x38D1B717, 0x43480000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_base(void);
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_bss_prime(void);
#pragma section code_type ".text"
#define RAND_FLOAT() ((s32)((lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB) >> 16 & 0x7FFF) / 32767.0f)
#define CLAMP(val, min, max) ((val) < (min) ? (min) : (val) > (max) ? (max) : (val))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
static const Vec3 live_camera_zero = {0.0f, 0.0f, 0.0f};
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_10AF0_fzgx_pool_prime9(void);
#pragma section code_type ".text"
void fn_1_10AF0(fn_1_10AF0_LiveCamState *cam);
inline void fn_1_1138C_read_pointer(fn_1_1138C_Cam *c, Obj_1_data_4754 *base, s32 index);
void fn_1_1138C(fn_1_1138C_Cam *c);
void fn_1_11544(LiveCam *cam);
#undef RAND_FLOAT
#undef CLAMP
#undef MIN
#ifndef FZGX_TYPEDEF_V3
#define FZGX_TYPEDEF_V3
typedef struct { f32 x, y, z; } V3;
#endif
#pragma section code_type ".fzgxpool"
static const u32 fn_1_11748__fzgx_pool_table1[5] = {0x3F800000, 0x43960000, 0x43A00000, 0x436A0000, 0x43660000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime2(void);
static const u32 fn_1_11748__fzgx_pool_table3[68] = {0x3F000000, 0x40000000, 0x3C23D70A, 0x3CA3D70A, 0x0032FFFF, 0x000000FF, 0x000000FF, 0x00000000, 0x3FC99999, 0x9999999A, 0x3F19999A, 0x42780000, 0x41800000, 0x3E4CCCCD, 0x40400000, 0x446B0000, 0x44228000, 0x42100000, 0x43300000, 0x80000000, 0x43300000, 0x00000000, 0x46121800, 0x44E10000, 0x406A4000, 0x00000000, 0x42000000, 0x43F20000, 0x43D40000, 0x44130000, 0x43DD8000, 0x43F00000, 0x43D70000, 0x00000000, 0x3FE80000, 0x00000000, 0x3FE99999, 0x9999999A, 0x3FF00000, 0x00000000, 0x38D1B717, 0x43480000, 0x00000000, 0x00000000, 0x00000000, 0x40E00000, 0x46FFFE00, 0x00000000, 0x00000000, 0x00000000, 0x3FE00000, 0x00000000, 0x3FEC0000, 0x00000000, 0xBE000000, 0x41F00000, 0x3F947AE1, 0x47AE147B, 0x40504000, 0x00000000, 0x3FA99999, 0x9999999A, 0x40240000, 0x00000000, 0x40100000, 0x00000000, 0x40800000, 0x3D4CCCCD}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime4(void);
static const u32 fn_1_11748__fzgx_pool_table5[9] = {0x00000000, 0x40310000, 0x00000000, 0xBFF00000, 0x00000000, 0x3ECCCCCD, 0x00000000, 0x3FD99999, 0x9999999A}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fzgx_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
#ifndef FZGX_TYPEDEF_LcVec
#define FZGX_TYPEDEF_LcVec
typedef struct {
    f32 x, y, z;
} LcVec;
#endif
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
extern f32 lbl_1_bss_17F0;
extern f32 lbl_1_bss_17F4;
extern u32 lbl_801A63C0;
extern void fn_1_862A8(int, V3 *);
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_862D4(int index, Vec3 *out);
extern void fn_1_8645C(int index, void *arg);
extern void lbl_8006DBAC(void *);
extern void lbl_8006E1B0(void *, void *);
void fn_1_11748(Cam *c);
typedef struct {
    u8 pad_0[0xA];
    u16 unk_A;
} fn_1_1189C_LcInput;
void fn_1_1189C(LcState *state);
void fn_1_11ABC(fn_1_11ABC_LiveCamera *camera);
inline void fn_1_11C08_follow(fn_1_11C08_Vec *dst, f32 *src, f32 rate, f32 f);
void fn_1_11C08(fn_1_11C08_Camera *cam);
#ifndef REL_MAIN_REL_LIVE_CAMERA_H
#define REL_MAIN_REL_LIVE_CAMERA_H
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H
#endif  // REL_MAIN_REL_GLOBALS_H
#endif  // REL_MAIN_REL_LIVE_CAMERA_H
typedef void (*Cam11E98Handler)(Cam11E98 *, void *);
inline f32 fn_1_11E98_dist2(Cam11E98Vec *a, Cam11E98Vec *b);
void fn_1_11E98(Cam11E98 *cam);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_1212C_fzgx_pool_prime1(void);
static const u32 fn_1_1212C_fzgx_pool_table2[4] = {0x0032FFFF, 0x000000FF, 0x000000FF, 0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_1212C_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_1212C_fzgx_pool_prime3(void);
static const u32 fn_1_1212C_fzgx_pool_table4[1] = {0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_1212C_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_1212C_fzgx_pool_prime5(void);
static const u32 fn_1_1212C_fzgx_pool_table6[7] = {0x38D1B717, 0x43480000, 0x00000000, 0x00000000, 0x00000000, 0x40E00000, 0x46FFFE00}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_1212C_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_1212C_fzgx_pool_prime7(void);
static const u32 fn_1_1212C_fzgx_pool_table8[16] = {0x3FEC0000, 0x00000000, 0xBE000000, 0x41F00000, 0x3F947AE1, 0x47AE147B, 0x40504000, 0x00000000, 0x3FA99999, 0x9999999A, 0x40240000, 0x00000000, 0x40100000, 0x00000000, 0x40800000, 0x3D4CCCCD}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_1212C_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_1_1212C_fzgx_pool_prime9(void);
static const u32 fn_1_1212C__fzgx_pool_table10[15] = {0x00000000, 0x40310000, 0x00000000, 0xBFF00000, 0x00000000, 0x3ECCCCCD, 0x00000000, 0x3FD99999, 0x9999999A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3FC00000, 0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime11(void);
#pragma section code_type ".text"
inline f32 Lc1212C_Dist2(Lc1212CVec *a, Lc1212CVec *b); /* Move dst a frame-scaled step toward src. */
inline void Lc1212C_Follow(Lc1212CVec *dst, Lc1212CVec *src, f32 rate); /* The point to track, falling back to the camera's own look-at point. */
inline Lc1212CVec Lc1212C_Pick(Lc1212C *cam, Lc1212CVec *p);
void fn_1_1212C(Lc1212C *cam);
void fn_1_12620(s32 arg0);
u8 fn_1_12850(void);
u32 fn_1_12860(void *src, void *dst);
typedef struct LiveCameraLzssArgs {
    u8 *src;
    u8 *dst;
    void (*callback)(u32 size);
} LiveCameraLzssArgs;
u32 *fn_1_1289C(u32 *raw_args);
#ifndef __MWERKS__
#include "fzgx_endian.h"
#endif
u32 fn_1_12B88(char *path, u8 *out, u8 *ctx);
u32 fn_1_12F78(const char *name, void *dst);
u32 fn_1_12FD4(LoadFile *file, u8 *dst);
u32 fn_1_13018(void);

extern void fzgx_pool_sink(const void *, f32);
extern void fzgx_pool_sink_d(const void *, f64);
/* fzgx:begin fn_1_12850 */
u8 fn_1_12850(void) {
    return lbl_1_bss_17B4[0];
}
/* fzgx:end fn_1_12850 */

/* fzgx:begin fn_1_12860 */
u32 fn_1_12860(void *src, void *dst) {
    Obj_1_bss_1800 *state = &lbl_1_bss_1800;
#ifndef __MWERKS__
    u32 *out;
#endif

    state->unk_0 = src;
    state->unk_4 = dst;
    state->unk_8 = 0;
#ifdef __MWERKS__
    return fn_1_1289C((u32 *)state)[0];
#else
    out = fn_1_1289C((u32 *)state);
    return out != NULL ? out[0] : 0;  /* NULL: empty or degenerate LZ header; retail reads low memory */
#endif
}
/* fzgx:end fn_1_12860 */

/* fzgx:begin fn_1_1289C */
u32 *fn_1_1289C(u32 *raw_args) {
    u8 c;
    s32 k;
    u32 size;
    s32 r;
    void (*callback)(u32 size);
    u8 *p;
    u8 *dst;
    u8 *out;
    s32 j;
    u8 text_buf[4096 + 18 - 1];
    s32 i;
    u32 flags;
    u32 end;
    u8 *src;
    LiveCameraLzssArgs *args = (LiveCameraLzssArgs *)raw_args;

    src = args->src;
    callback = args->callback;
    out = args->dst;
    end = __lwbrx(src, 0) + 8;
    size = __lwbrx(src, 4);
    if (end == 0 || size == 0) {
        return NULL;
    }
    p = src + 8;
    dst = out;
    for (i = 0; i < 4096 - 18; i++) {
        text_buf[i] = 0;
    }
    r = 4096 - 18;
    flags = 0;
    for (;;) {
        if (((flags >>= 1) & 0x100) == 0) {
            if (p - src >= end) {
                break;
            }
            flags = *p++ | 0xFF00;
        }
        if (flags & 1) {
            if (p - src >= end) {
                break;
            }
            c = *p++;
            *dst++ = c;
            text_buf[r++] = c;
            r &= 4096 - 1;
        } else {
            if (p - src >= end) {
                break;
            }
            i = p[0];
            if (p + 1 - src >= end) {
                break;
            }
            j = p[1];
            p += 2;
            i |= (j & 0xF0) << 4;
            j = (j & 0x0F) + 2;
            for (k = 0; k <= j; k++) {
                c = text_buf[(i + k) & (4096 - 1)];
                *dst++ = c;
                text_buf[r++] = c;
                r &= 4096 - 1;
            }
        }
    }
    if (callback != NULL) {
        callback(size);
    }
#ifdef __MWERKS__
    return &size;
#else
    /* Retail returns the address of the dead local `size` and the caller reads it right after; a
     * host compiler treats that address as invalid, so outside MWCC the value outlives the call. */
    {
        static u32 fn_1_1289C_size;
        fn_1_1289C_size = size;
        return &fn_1_1289C_size;
    }
#endif
}
/* fzgx:end fn_1_1289C */

/* fzgx:begin fn_1_12B88 */
#ifndef __MWERKS__
#include "fzgx_endian.h"
#endif
u32 fn_1_12B88(char *path, u8 *out, u8 *ctx) {
    LoadFile file;
    u32 hdr[2];
    u8 window[0x1000 + 18 - 1];
    u32 offset;
    u32 r;
    u32 pos;
    u8 *dst;
    u32 flags;
    u32 end;
    u32 size;
    int len;
    int k;
    s32 i;
    int n = 0x1000 - 18;
    u8 c;

    lbl_1_bss_3B28 = 0;
    lbl_1_bss_3B2C = 0;
    if (fn_1_45730(path, &file) == 0) {
        return 0;
    }
    // The 8-byte header is two little-endian words: assembled high byte first, read back with __lwbrx.
    hdr[0] = fn_1_1350C(&file, ctx) << 24;
    hdr[0] |= fn_1_1350C(&file, ctx) << 16;
    hdr[0] |= fn_1_1350C(&file, ctx) << 8;
    hdr[0] |= fn_1_1350C(&file, ctx);
    hdr[1] = fn_1_1350C(&file, ctx) << 24;
    hdr[1] |= fn_1_1350C(&file, ctx) << 16;
    hdr[1] |= fn_1_1350C(&file, ctx) << 8;
    hdr[1] |= fn_1_1350C(&file, ctx);
#ifndef __MWERKS__
    /* hdr[] was assembled high byte first, which the console stores in stream order; store it the
     * same way here so __lwbrx reads the stream's little-endian words. */
    FZGX_BE32_STORE(&hdr[0], hdr[0]);
    FZGX_BE32_STORE(&hdr[1], hdr[1]);
#endif
    end = __lwbrx(hdr, 0) + 8;
    size = __lwbrx(hdr, 4);
    if (end == 0 || size == 0) {
        return 0;
    }
    dst = out;
    pos = 8;
    for (i = 0; i < n; i++) {
        window[i] = 0;
    }
    r = n;
    flags = 0;
    for (;;) {
        flags >>= 1;
        if (!(flags & 0x100)) {
            if (pos >= end) {
                break;
            }
            flags = fn_1_1350C(&file, ctx) | 0xFF00;
            pos++;
        }
        if (flags & 1) {
            if (pos >= end) {
                break;
            }
            c = fn_1_1350C(&file, ctx);
            *dst++ = c;
            pos++;
            window[r++] = c;
            r &= 0xFFF;
        } else {
            if (pos >= end) {
                break;
            }
            offset = fn_1_1350C(&file, ctx);
            if (pos + 1 >= end) {
                break;
            }
            c = fn_1_1350C(&file, ctx);
            offset |= (c & 0xF0) << 4;
            len = (c & 0x0F) + 2;
            pos += 2;
            for (k = 0; k <= len; k++) {
                c = window[(offset + k) & 0xFFF];
                *dst++ = c;
                window[r++] = c;
                r &= 0xFFF;
            }
        }
    }
    fn_1_45850(&file);
    return size;
}
/* fzgx:end fn_1_12B88 */

/* fzgx:begin fn_1_12F78 */
u32 fn_1_12F78(const char *name, void *dst) {
    strcpy((char *)&lbl_1_bss_3B30, name);
    lbl_1_bss_3B30.unk_80 = dst;
    lbl_1_bss_3B30.unk_84 = 0;
    return *fn_1_1304C(&lbl_1_bss_3B30, NULL);
}
/* fzgx:end fn_1_12F78 */

/* fzgx:begin fn_1_13018 */
u32 fn_1_13018(void) {
    fn_8000659C();
    return OSIsThreadTerminated((OSThread *)lbl_1_bss_1810) == 0;
}
/* fzgx:end fn_1_13018 */

/* fzgx:begin fn_1_DA34 */
void fn_1_DA34(void) {
    OSPanic((const char *)lbl_1_data_4420, 0x34, (const char *)lbl_1_data_4430);
}
/* fzgx:end fn_1_DA34 */

/* fzgx:begin fn_1_DA6C */
void fn_1_DA6C(DA6CArg *arg0) {
    s16 temp_r31;
    s32 var_r30;
    s32 var_r3;
    u32 flags;
    s32 n;

    if (lbl_1_bss_115C == 0) {
        return;
    }
    if (fn_1_4C10() != 0) {
        return;
    }
    if (fn_1_40BB4() != 0) {
        return;
    }
    if ((s32)fn_1_F2F34() == 0) {
        return;
    }
    if (fn_1_F4594() >= fn_1_F45A4() - 0x1e) {
        return;
    }
#ifndef __MWERKS__
    if (fn_1_86254(0) == NULL) {
        return;
    }
#endif

    var_r30 = 1;
    if ((lbl_1_bss_9F8[0].unk_A >> 6) & 1) {
        var_r30 = 1;
        (*(s8 *)((u8 *)(fn_1_86254(arg0->unk_6)) + 1141)) = -1;
        arg0->unk_6++;
        n = fn_1_86624();
        if (arg0->unk_6 > n - 1) {
            var_r3 = 0;
        } else if (arg0->unk_6 < 0) {
            var_r3 = fn_1_86624() - 1;
        } else {
            var_r3 = arg0->unk_6;
        }
        (*((u8 *)(fn_1_86254(var_r3)) + 1141)) = 0;
        fn_1_6DD0(0);
        fn_1_8A0C(0);
        fn_1_56B8();
    }
    if (arg0->unk_6 >= fn_1_86624()) {
        arg0->unk_6 = 0;
    }
    if (arg0->unk_6 < 0) {
        arg0->unk_6 = fn_1_86624() - 1;
    }
    arg0->unk_8 = arg0->unk_6;

    if ((lbl_1_bss_9F8[0].unk_A >> 7) & 1) {
        var_r30 = -1;
        (*(s8 *)((u8 *)(fn_1_86254(arg0->unk_6)) + 1141)) = -1;
        arg0->unk_6--;
        n = fn_1_86624();
        if (arg0->unk_6 > n - 1) {
            var_r3 = 0;
        } else if (arg0->unk_6 < 0) {
            var_r3 = fn_1_86624() - 1;
        } else {
            var_r3 = arg0->unk_6;
        }
        (*((u8 *)(fn_1_86254(var_r3)) + 1141)) = 0;
        fn_1_6DD0(0);
        fn_1_8A0C(0);
        fn_1_56B8();
    }
    if (arg0->unk_6 >= fn_1_86624()) {
        arg0->unk_6 = 0;
    }
    if (arg0->unk_6 < 0) {
        arg0->unk_6 = fn_1_86624() - 1;
    }
    arg0->unk_8 = arg0->unk_6;

    flags = fn_1_864E8(arg0->unk_6);
    if ((flags & 0x800) && !(flags & 1)) {
        temp_r31 = arg0->unk_6;
        do {
            (*(s8 *)((u8 *)(fn_1_86254(arg0->unk_6)) + 1141)) = -1;
            arg0->unk_6 += var_r30;
            if (arg0->unk_6 > fn_1_86624() - 1) {
                var_r3 = 0;
            } else if (arg0->unk_6 < 0) {
                var_r3 = fn_1_86624() - 1;
            } else {
                var_r3 = arg0->unk_6;
            }
            (*((u8 *)(fn_1_86254(var_r3)) + 1141)) = 0;
            if (arg0->unk_6 >= fn_1_86624()) {
                arg0->unk_6 = 0;
            }
            if (arg0->unk_6 < 0) {
                arg0->unk_6 = fn_1_86624() - 1;
            }
        } while ((fn_1_864E8(arg0->unk_6) & 0x800) && temp_r31 != arg0->unk_6);

        if (arg0->unk_6 >= fn_1_86624()) {
            arg0->unk_6 = 0;
        }
        if (arg0->unk_6 < 0) {
            arg0->unk_6 = fn_1_86624() - 1;
        }
        arg0->unk_8 = arg0->unk_6;
        if (temp_r31 == arg0->unk_6) {
            camera_set_selected_value(1);
            camera_set_result(arg0->unk_6);
            fn_1_5370(0, 0);
            camera_set_result(arg0->unk_6);
            camera_set_selected_value(0);
            return;
        }
        fn_1_56B8();
    }

    if (arg0->unk_6 >= fn_1_86624()) {
        arg0->unk_6 = 0;
    }
    if (arg0->unk_6 < 0) {
        arg0->unk_6 = fn_1_86624() - 1;
    }
    arg0->unk_8 = arg0->unk_6;
    camera_set_result(arg0->unk_6);
}
/* fzgx:end fn_1_DA6C */

/* fzgx:begin fn_1_DE14 */
void fn_1_DE14(Fn1DE14State *state) {
    u8 enabled;

    if (lbl_1_bss_115C == 0) {
        return;
    }
    if (fn_1_4C10() != 0) {
        return;
    }
    if (fn_1_40BB4() != 0) {
        return;
    }
    if ((s32)fn_1_F2F34() == 0) {
        return;
    }
    if (fn_1_F4594() >= fn_1_F45A4() - 0x1e) {
        return;
    }

    enabled = 0;
    if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) {
        enabled = 1;
    }
    if (enabled == 0) {
        return;
    }

    ((f32 *)&lbl_1_bss_1160)[0] = ((f32 *)&lbl_1_rodata_4E0)[0];
    if (state->unk_1 == 0) {
        state->unk_0++;
    } else {
        state->unk_1++;
    }
    if (state->unk_0 >= 4) {
        state->unk_0 = 0;
        state->unk_1 = 1;
    }

    switch (state->unk_1) {
    case 1:
        fn_1_5370(0, state->unk_6);
        break;
    case 2:
        fn_1_5370(1, state->unk_6);
        state->unk_1 = 0;
    default:
        fn_1_5370(1, state->unk_6);
    case 0:
        break;
    }

    state->unk_64 = 0;
    state->unk_C &= ~0x00200000;
    fn_1_6DD0(0);
}
/* fzgx:end fn_1_DE14 */

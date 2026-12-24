#include "types.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/globals.h"
#include "gcmf_be.h"
#include "font_packet_tail.h"
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/coli_work.h"
#include "mmu_addr.h"
#include "game/pad.h"
#include "rel/main_rel/phys.h"
#include "psvec.h"
#include "fzgx_ppcfp_expr.h"
#include "rel/main_rel/bg_for.h"
#include "rel/main_rel/phys_elem.h"
#include "rel/main_rel/spline.h"
#include "mathutil_lc.h"
#include "font_color.h"
#include "fzgx_interior.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/data_str_at.h"
#include "fzgx_layout.h"
#include "fzgx_endian.h"
#include "rel/main_rel/car_test.h"
#include "game/vec3.h"
#include "rel/main_rel/cloth_entry.h"
#include "rel/main_rel/scene_state.h"
#include "rel/main_rel/data/lbl_1_data_3DCC8.h"
#include "dol/av_callbacks.h"

#ifndef __MWERKS__
/* ghost_state.h: ghost.c's .bss block is one object, lbl_1_bss_7B180 */
#include "rel/main_rel/ghost_state.h"
#endif






typedef float f32;

typedef signed short s16;


typedef unsigned char u8;

typedef unsigned long long u64;

typedef unsigned short u16;


typedef struct Sig_fn_1_8D168_Fn1_8D168State {
    u8 pad[0x60];
    uptr field_60;
} Sig_fn_1_8D168_Fn1_8D168State;

typedef unsigned long size_t;

typedef struct Sig_fn_1_E86FC_StringValueEntry {
    u32 value;
    u32 string; /* 32-bit handle of the name, see FZGX_MMU_ADDR */
} Sig_fn_1_E86FC_StringValueEntry;

typedef struct Sig_fn_1_E86FC_StringValueTable {
    s32 count;
    u32 unused;
    Sig_fn_1_E86FC_StringValueEntry* entries;
} Sig_fn_1_E86FC_StringValueTable;

struct fn_1_E252C_lbl_1_bss_384B4 {
    uptr unk_0;
};

struct fn_1_E252C_lbl_801A63C0 {
    u32 unk_0;
};

typedef struct StringValueEntry {
    u32 value;
    u32 string; /* 32-bit handle of the name, see FZGX_MMU_ADDR */
} StringValueEntry;

typedef struct StringValueTable {
    s32 count;
    u32 unused;
    StringValueEntry* entries;
} StringValueTable;

typedef struct {
u8 pad_0[0xA];
s16 kind;
u8 pad_C[0x2];
s16 index;
s16 slots[4];
u8 pad_18[0x120];
u64 flags;
} fn_1_E1E9C_PhysObj;

typedef Vec3 E3C38Vec;

typedef E3C38Vec E5CC4Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_E2DCC_Vec3;

typedef struct {
    u8 pad_0[0xA];
    s16 kind;
    u8 pad_C[0x2];
    s16 index;
    s16 slots[4];
    u8 pad_18[0x120];
    u64 flags;
} Sig_fn_1_E1E9C_fn_1_E1E9C_PhysObj;

typedef struct LocalStruct {
    u32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x14];
    f32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u8 pad_3C[0x1C];
    FONT_PACKET_HOST_TAIL
} LocalStruct;

typedef struct {
    u8 pad_0[0x4];
    f32 unk_4;
    u8 pad_8[0x14];
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    E3C38Vec unk_2C;
    E3C38Vec unk_38;
    E3C38Vec unk_44;
    f32 unk_50;
    E3C38Vec unk_54;
    E3C38Vec unk_60;
    E3C38Vec unk_6C;
    E3C38Vec unk_78;
    f32 unk_84;
    u8 pad_88[0xC];
    E3C38Vec unk_94;
    E3C38Vec unk_A0;
    u8 unk_AC[0x10];
    u32 unk_BC;
    u32 unk_C0;
    u8 unk_C4[0x30];
    u8 unk_F4[0xC];
    u8 unk_100[0x1C];
    E3C38Vec unk_11C;
    E3C38Vec unk_128;
    u8 pad_134[0x4];
    u64 unk_138;
    PHYS_HIT_CAR_FIELDS(void)
    u32 unk_148;
    u32 unk_14C;
    u32 unk_150;
    u8 pad_154[0x4];
    u32 unk_158;
    u8 pad_15C[0x24];
    PHYS_HIT_CAR_SLOT(void)
    u8 pad_188[0x20];
} E3C38Obj;
CHECK_SIZE_FIXED(E3C38Obj, 0x1A8);
PHYS_HIT_CHECK(E3C38Obj, hit_car);
/* the offsets of a view over the 0x1A8-byte element are retail's on every target (no pointer before +0x160) */
CHECK_OFFSET_FIXED(E3C38Obj, unk_2C, 0x2C);
CHECK_OFFSET_FIXED(E3C38Obj, unk_54, 0x54);
CHECK_OFFSET_FIXED(E3C38Obj, unk_11C, 0x11C);
CHECK_OFFSET_FIXED(E3C38Obj, unk_128, 0x128);
CHECK_OFFSET_FIXED(E3C38Obj, unk_138, 0x138);
CHECK_OFFSET_FIXED(E3C38Obj, kind_mask, 0x140);
CHECK_OFFSET_FIXED(E3C38Obj, unk_148, 0x148);
CHECK_OFFSET_FIXED(E3C38Obj, unk_14C, 0x14C);
CHECK_OFFSET_FIXED(E3C38Obj, unk_150, 0x150);
CHECK_OFFSET_FIXED(E3C38Obj, unk_158, 0x158);
CHECK_OFFSET_FIXED(E3C38Obj, pad_15C, 0x15C);

typedef struct {
    u8 pad_0[0x8];
    s16 unk_8;
    s16 unk_A;
    s16 unk_C;
    u8 pad_E[0xA];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    E5CC4Vec unk_2C;
    E5CC4Vec unk_38;
    E5CC4Vec unk_44;
    f32 unk_50;
    E5CC4Vec unk_54;
    E5CC4Vec unk_60;
    E5CC4Vec unk_6C;
    E5CC4Vec unk_78;
    f32 unk_84;
    E5CC4Vec unk_88;
    u8 pad_94[0x30];
    u8 unk_C4[0x30];
    E5CC4Vec unk_F4;
    u8 pad_100[0x28];
    E5CC4Vec unk_128;
    u8 pad_134[0x4];
    u64 unk_138;
    PHYS_HIT_CAR_FIELDS(void)
    u32 unk_148;
    u32 unk_14C;
    u32 unk_150;
    u8 pad_154[0x4];
    u32 unk_158;
    u8 pad_15C[0x24];
    PHYS_HIT_CAR_SLOT(void)
    u8 pad_188[0x18];
    f32 unk_1A0;
    f32 unk_1A4;
} E5CC4Obj;
CHECK_SIZE_FIXED(E5CC4Obj, 0x1A8);
PHYS_HIT_CHECK(E5CC4Obj, hit_car);
CHECK_OFFSET_FIXED(E5CC4Obj, unk_138, 0x138);
CHECK_OFFSET_FIXED(E5CC4Obj, unk_148, 0x148);
CHECK_OFFSET_FIXED(E5CC4Obj, unk_158, 0x158);
CHECK_OFFSET_FIXED(E5CC4Obj, unk_1A0, 0x1A0);

typedef struct {
    u8 pad_0[0x7C];
    E3C38Vec unk_7C;
    u8 pad_88[0x3EC];
    s8 unk_474;
} E3C38Car;
/* A view over CarBody (fn_1_86254's record), whose first pointer is at +0x484: the offsets read here (also the raw
   +0x7C..+0x84 position read of fn_1_DE9C4) are retail's on every target. */
CHECK_OFFSET_FIXED(CarBody, pos, 0x7C);
CHECK_OFFSET_FIXED(CarBody, unk_474, 0x474);
typedef char E3C38Car_unk_7C_is_CarBody[(LAYOUT_OFFSETOF(E3C38Car, unk_7C) == LAYOUT_OFFSETOF(CarBody, pos)) ? 1 : -1];
typedef char E3C38Car_unk_474_is_CarBody[(LAYOUT_OFFSETOF(E3C38Car, unk_474) == LAYOUT_OFFSETOF(CarBody, unk_474)) ? 1 : -1];

typedef struct E8938Vec { f32 x, y, z; } E8938Vec;

typedef struct E8938State { u8 pad0[0x90]; s32 *current; } E8938State;

typedef struct Sig_fn_1_24F10_Fn_1_24F10 {
int flags;
unsigned char pad04[0x2c];
f32 field30;
unsigned char pad34[0x150];
f32 field184;
unsigned char pad188[0x34];
E8938Vec field1bc;
unsigned char pad1c8[0x4c];
u16 field214;
unsigned char pad216[0x0e];
f32 field224;
unsigned char pad228[0x24d];
u8 field475;
unsigned char pad476[0xe];
CarBodyLinks links;
unsigned char pad4a0[0xc];
f32 field4ac;
unsigned char pad4b0[0xe3];
u8 field593;
unsigned char pad594[0x46];
u16 field5da;
} Sig_fn_1_24F10_Fn_1_24F10;

typedef struct {
    u8 unk0[0x100];
    s32 value;
} E573CObj;

typedef struct {
    f32 value0;
    f32 value1;
    f32 value2;
} Sig_fn_8006F828_Fn8006F828Data;

typedef void (*Cb)(void *, ...);

typedef struct { f32 x; f32 y; f32 z; } E5AE0Vec;

typedef E3C38Vec E7F88Vec;

typedef struct { u8 r; u8 g; u8 b; u8 a; } E7F88Color;

typedef struct {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0xC];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
} PhysDebugObj;

typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;
    f32 unk_C;
} Camera;

typedef struct {
    u8 pad[0x138];
    u64 flags;
} Obj;
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: unprototyped to match the K&R device definition below */
extern void fn_1_E5930();
#else
extern void fn_1_E5930(void *base, u64 mask);
#endif
#ifndef __MWERKS__
#include "rel/main_rel/phys_pool.h"
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C94C[67];
#else
#define lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u8 lbl_1_bss_7ECB4[72];
#else
#define lbl_1_bss_7ECB4 (*(u8 (*)[72])&GHOST_BSS.unk_3B34)
#endif
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail leaves f1 unset at these calls; the definition's f32
 * parameter is overwritten before any read */
#define PHYS_DD890_CALL(obj) { extern void fn_1_DD890(); fn_1_DD890(obj); }
#else
extern void fn_1_DD890(DDObj *arg0, f32 arg1);
#define PHYS_DD890_CALL(obj) fn_1_DD890((DDObj *)(void *)(obj), 0.0f)
#endif
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: the definition's s16 sizes change the argument setup */
extern s32 fn_1_4E92C(const void *src, u32 format, u16 width, u16 height, void *pixels);
#else
extern s32 fn_1_4E92C(const void *src, u32 format, s16 width, s16 height, void *pixels);
#endif
#ifdef __MWERKS__
extern u8 lbl_1_rodata_69D0[188];
#else
#include "rel/main_rel/data/lbl_1_rodata_69D0.h"
#endif

#ifndef __MWERKS__
FZGX_OWNER(lbl_1_data_3DDB4);
FZGX_OWNER(lbl_1_data_3DCB8);
FZGX_OWNER(lbl_1_data_3E1A8);
#endif
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *value);
#endif
#ifdef __MWERKS__
extern u8 fn_1_E1A00__fzgx_offset_174[];
extern u8 fn_1_E1A00__fzgx_offset_184[];
extern u8 fn_1_E1A00__fzgx_offset_194[];
extern u8 fn_1_E1A00__fzgx_offset_1A4[];
extern u8 fn_1_E1A00__fzgx_offset_1B4[];
extern u8 fn_1_E1A00__fzgx_offset_1C4[];
extern u8 fn_1_E1A00__fzgx_offset_1D4[];
extern u8 fn_1_E1A00__fzgx_offset_1E4[];
extern u8 fn_1_E1A00__fzgx_offset_50[];
extern u8 fn_1_E1A00__fzgx_offset_60[];
extern u8 fn_1_E1A00__fzgx_offset_70[];
extern u8 fn_1_E1A00__fzgx_offset_80[];
extern u8 fn_1_E1A00__fzgx_offset_90[];
extern u8 fn_1_E1A00__fzgx_offset_A0[];
extern u8 fn_1_E1A00__fzgx_offset_B0[];
extern u8 fn_1_E1A00__fzgx_offset_C0[];
extern u8 lbl_1_data_3DC98__fzgx_offset_0[];
extern u8 lbl_1_data_3DCA0__fzgx_offset_0[];
extern u8 lbl_1_data_3DCA8__fzgx_offset_0[];
extern u8 lbl_1_data_3DCB0__fzgx_offset_0[];
extern u8 lbl_1_data_3DCB8__fzgx_offset_0[];
extern u8 lbl_1_data_3DCC0__fzgx_offset_0[];
#endif
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail loads the f32 before the integer arguments */
extern f32 fn_1_9E14C(f32 t, s32 count, void *keys);
#define FN_1_9E14C(count, keys, t) fn_1_9E14C(t, count, keys)
#else
extern f32 fn_1_9E14C(s32 count, void *keys, f32 t);
#define FN_1_9E14C(count, keys, t) fn_1_9E14C(count, keys, t)
#endif
#ifdef __MWERKS__
extern u32 lbl_1_rodata_6A98[50];
#endif

typedef Vec3 Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} E1408Vec;

typedef struct E1408Object {
    u8 pad0[0x18];
    f32 field18;
    f32 field1C;
    u8 pad20[0x24];
    E1408Vec field44;
    f32 field50;
    E1408Vec pos;
    E1408Vec vel;
    u8 pad6C[0x18];
    f32 field84;
    u8 pad88[0x6c];
    f32 fieldF4;
    u8 padF8[0x40];
    union {
        u64 flags;
        struct {
            u32 hi;
            u32 lo;
        } w;
    } f138;
    PHYS_KIND_HIT_FIELDS(void, mask140, other)
    PHYS_HIT_TAIL(void, other, 0x180 - 0x148)
} E1408Object;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BgForVec;

typedef struct {
    BgForVec pos; /* 0x00 */
    BgForVec prevPos; /* 0x0C */
    BgForVec target; /* 0x18 */
    BgForVec up; /* 0x24 */
    f32 fovy; /* 0x30 */
    f32 aspect; /* 0x34 */
    f32 near; /* 0x38 */
    f32 far; /* 0x3C */
    f32 projMtx[3][4]; /* 0x40 */
    f32 viewMtx[3][4]; /* 0x70 */
} BgForCamera;

typedef struct {
    u32 unk0;
    f32 value;
} E5734Obj;

typedef struct {
    f32 x, y, z, w;
} DE4B0Quat;

typedef struct {
    u8 pad_0[0x90];
    s32 *lap;
} DFBBCLapInfo;

typedef struct {
    u32 flags;
    s16 index;
    u8 pad_6[0x2];
    f32 mass;
    u8 pad_C[0x70];
    Vec pos;
    Vec prev_pos;
    Vec vel;
    u8 pad_A0[0xAC];
    u8 mtx[0x30];
    f32 speed;
    u8 pad_180[0x3C];
    Vec up;
#if FZGX_RETAIL_LAYOUT
    u8 pad_1C8[0x2D4];
#else
    u8 pad_1C8[0x2F0]; /* CarBody's pointer slots at host width: unk_49C is at 0x4B8 */
#endif
    DFBBCLapInfo *lap_info;
} DFBBCCar;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} HitPoint;

typedef struct {
    u8 pad0[0x8];
    s16 field8;
    s16 fieldA;
    u8 padC[0x48];
    f32 field54;
    f32 field58;
    f32 field5C;
    u8 pad60[0xD8];
    u64 field138;
    u8 pad140[0x14];
    u32 field154;
    u32 field158;
    u32 field15C;
} Fn1E1A00Object;

struct fn_1_DE9C4_Arg0 {
    u8 pad_0[10];
    s16 unk_A;
    u8 pad_C[0x48];
    f32 unk_54;
    f32 unk_58;
    f32 unk_5C;
    u8 pad_60[0x18];
    f32 unk_78;
    f32 unk_7C;
    f32 unk_80;
    u8 pad_84[0x70];
    f32 unk_F4;
    u8 pad_F8[0x40];
    u64 unk_138;
    u8 pad_140[0x1C];
    s32 unk_15C;
    ColiAnim *unk_160;
    void *unk_164; /* a pointer, as in fn_1_E2DCC's view: the three slots move together on the host */
    f32 *unk_168;
    const Vec3 *unk_16C;
};

typedef Vec3 DE4B0Vec;

typedef struct {
    u8 pad_0[0xC];
    s16 mode;
    u8 pad_E[0x54 - 0xE];
    DE4B0Vec pos;
    u8 pad_60[0x6C - 0x60];
    DE4B0Vec rot;
    u8 pad_78[0x88 - 0x78];
    DE4B0Vec vel;
    u8 pad_94[0xC4 - 0x94];
    u8 mtx[0x30];
    u8 pad_F4[0x138 - 0xF4];
    u64 flags;
} DE4B0Obj;

typedef struct {
    u8 pad0[0x8];
    s16 field8;
    s16 fieldA;
    u8 padC[0x12c];
    u64 field138;
    u8 pad140[0x68];
} Fn1E1934Object;

typedef struct {
    u8 pad_0[0xA];
    s16 kind;
    u8 pad_C[0x10];
    f32 mass;
    u8 pad_20[0x24];
    Vec vel;
    f32 vel_scale;
    Vec pos;
    Vec prev_pos;
    u8 pad_6C[0x8];
    f32 spin;
    u8 pad_78[0xC];
    f32 unk_84;
    u8 pad_88[0x38];
    u32 hit_frame;
    u8 pad_C4[0x30];
    f32 unk_F4;
    u8 pad_F8[0x8];
    s32 lap;
    u8 pad_104[0x34];
    u64 flags;
    PHYS_HIT_CAR_FIELDS(DFBBCCar)
    u32 hit_mask;
    u8 pad_14C[0x24];
    PHYS_HIT_VEL_RETAIL(Vec, hit_vel)
    PHYS_HIT_TAIL(DFBBCCar, hit_car, 0x180 - 0x17C)
    PHYS_HIT_VEL_HOST(Vec, hit_vel)
} DFBBCObj;

typedef struct {
    u8 pad_0[0xC];
    s16 mode;
    u8 pad_E[0xA];
    f32 unk_18;
    u8 pad_1C[0x4];
    f32 unk_20;
    u8 pad_24[0x20];
    Vec pos;
    f32 unk_50;
    Vec unk_54;
    Vec unk_60;
    Vec vel;
    u8 pad_78[0xC];
    f32 unk_84;
    Vec unk_88;
    u8 pad_94[0x28];
    u32 unk_BC;
    u32 unk_C0;
    Vec unk_C4;
    u8 pad_D0[0x24];
    f32 unk_F4;
    f32 unk_F8;
    u8 pad_FC[0x4];
    s32 unk_100;
    s32 unk_104;
    s32 unk_108;
    s32 unk_10C;
    Vec unk_110;
    Vec unk_11C;
    Vec unk_128;
    u8 pad_134[0x4];
    u64 flags;
    u8 pad_140[0x60];
    f32 unk_1A0;
    f32 unk_1A4;
} fn_1_E07B8_Obj;
extern void fn_1_56298(f32 r, f32 g, f32 b, f32 a);
extern void lbl_8006DFE8(void *mtx);
extern void lbl_8006DBAC(void *);
extern void lbl_8006DB74(void *);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern void fn_80072558(void);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_556B8(void *value);
extern void lbl_8006E15C(f32 x, f32 y, f32 z);
extern void lbl_8006E14C(f32 scale);
extern void lbl_8006D784(void *);
extern f32 lbl_8006D0B4(f32 value);
extern void fn_8006EE70(const Vec3 *input, s16 *output);
extern void lbl_8006D7DC(const void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern void lbl_8006DD14(void *, void *);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern void lbl_8006DCDC(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006D758(void);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_E57F4(void *base, f32 value);
extern void fn_1_57714(u8 zMode);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006DCA4(void);
extern void fn_1_57810(u32, void *, void *);
extern void fn_1_DDF80(Vec *a, Vec *b, Vec *along, Vec *side, f32 along_scale, f32 side_scale);
extern void fn_1_DCFA4(uptr arg0);
extern void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2);
extern BgForCamera lbl_1_bss_7ADE8;
extern f32 fn_1_E5734(E5734Obj *self);
extern u32 lbl_801A66A0;
extern void fn_1_9BBE4(void *arg0, uptr arg1, u32 arg2, Fn183D28Vec3 *arg3);
extern s32 fn_1_54F5C(void *arg0, f32 arg1, f32 arg2);
extern void fn_1_553C4(void *value, s32 index);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_E50F0(void *base, void *arg);
extern void fn_1_E5164(void *arg0, void *arg1);
typedef struct {
    u8 unk_00[0x50];
    f32 unk_50;
    u8 unk_54[0x10];
} Sig_fn_1_E52F8_Arg;
extern void fn_1_E52F8(Sig_fn_1_E52F8_Arg *arg0, void (*fmt)(const char *, ...));
extern void fn_80008BEC(void *dest, int value, u32 size);
extern f32 lbl_8006D534(E3C38Vec *a, E3C38Vec *b);
extern void lbl_8006D5F0(E3C38Vec *a, E3C38Vec *out, f32 scale);
extern f32 lbl_8006D668(void *);
extern void fn_1_E5840(void *base, const void *value);
extern u32 lbl_801A63C0;
extern void lbl_8006E1C0(const void *src, void *dst);
extern void fn_8006E978(f32 *arg0, Vec3 *arg1, Vec3 *arg2);
extern void mathutil_mtxA_from_quat(void *);
extern void fzgx_pool_sink(const void *, f32);
extern f32 fn_1_9E194(u32, void *, f32);
extern void fn_1_A5594(u32 arg0, Fn183D28Vec3 *pos);
extern void *fn_1_86254(s32 index);
extern void lbl_8006E0B4(f32 x, f32 y, f32 z);
extern void fn_8006E2B0(const void *src, void *dst);
extern void fn_8006E250(Vec *, Vec *);
extern s32 fn_1_DEDC4(Vec3 *a, Vec3 *b, void *mtx, Vec3 *point, Vec3 *normal, Vec3 *hit, Vec3 *out, f32 radius);
extern f32 lbl_8006D0E8(f32);
extern void lbl_8006DC34(void *);
extern void lbl_8006DFC4(void *);
extern s16 fn_1_DF2A4(E5CC4Vec *pos, E5CC4Vec *prev, void *mtx, E5CC4Vec *point, E5CC4Vec *normal, E5CC4Vec *hit, E5CC4Vec *out, f32 radius, f32 height);
extern void fn_1_DF6AC(Vec *a, Vec *b, Vec *c, Vec *out_b, Vec *out_c, f32 scale_b, f32 scale_c, f32 k0, f32 k1, f32 k2, f32 unused);
extern void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_A3BD8(s32 index, u32 value);
extern void fn_1_24F10(DFBBCCar *, f32);
extern s32 fn_1_E1408(E1408Object *a, E1408Object *b);
extern u8 * fn_1_14F04(void);
extern s32 fn_1_20A5C(Vec3 *pos, f32 *out_t);
extern s32 fn_1_15578(Vec *, Vec *, f32 *, HitPoint *, u32, s32 *, s32, sptr, sptr, void *);
extern void fn_1_E57FC(void *object, void *source);
extern void fn_1_E5884(void *base, void *value);
extern void fn_1_E58CC(void *base, const void *value);
extern void fn_1_E5970(void *base, f32 value);
extern void fn_1_E5978(void *base, f32 value);
extern void fn_1_E5980(void *base, f32 value);
extern void fn_1_E5988(void *base, void *value);
extern void fn_1_E5A0C(void *base, void *value);
extern void fn_1_E5A50(void *base, void *value);
extern void fn_1_E5A94(void *base, void *value);
extern void fn_1_E5AD8(void *base, f32 value);
extern s16 fn_1_E5430(s16 index);
extern void * fn_1_E54A8(s16 type, s16 index);
extern void fn_1_E1A00(Fn1E1A00Object *obj, u8 *str);
extern void fn_1_E2DCC(void);
extern void fn_1_E252C(s16 arg0, s16 arg1, Sig_fn_1_E1E9C_fn_1_E1E9C_PhysObj * arg2);
extern void fn_1_E2AE8(void);
extern s16 fn_1_7B054(void);
extern Obj_1_bss_84428 *fn_1_FB0A8(void);
extern void fn_1_E1C10(void);
extern void fn_1_E87A4(f64 value0, f64 value1);
extern const f32 lbl_1_rodata_6994;
extern f32 lbl_1_rodata_6998[13];
extern u8 lbl_1_bss_9C[12];
extern u32 lbl_801A6410;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern void fn_1_8D1C8(void *object, void *callback, void *arg);
extern f32 fn_1_A71AC(void);
extern void fn_8006F828(void *arg0, Vec3 *arg1, f32 arg2);
extern void fn_1_E4A38(uptr arg0, s16 arg1, s16 arg2, Cb arg3);
extern f32 lbl_1_rodata_67A8;
extern const E3C38Vec lbl_1_rodata_6A8C;
extern u8 *strstr(u8 *str, const u8 *needle);
extern size_t strlen(const char *str);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072EDC(s32 arg0, s32 arg1);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80073778(void *obj, s32 index);
extern void fn_80015C1C(f32 *out, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
extern void lbl_8006DFFC(void *l, void *r, void *dst);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 fn_1_A6FE8(void);
extern s32 fn_1_E8938(u32 arg0, u32 arg1);
extern void fn_1_9C724(void);
extern void fn_1_9CC40(void);
extern const LocalStruct lbl_1_rodata_26F8;
extern s8 fn_1_A5DC4(void);
extern void fn_1_DE9C4(struct fn_1_DE9C4_Arg0 *arg0);
extern void fn_1_DE4B0(DE4B0Obj *obj, DE4B0Vec *dir);
extern void fn_1_E1934(Fn1E1934Object *obj, Fn1E1934Object *base, s16 limit);
extern s8 fn_1_86624(void);
extern s32 fn_1_DFBBC(DFBBCCar *car, DFBBCObj *obj);
extern s32 fn_1_E07B8(fn_1_E07B8_Obj *obj);
extern void lbl_8006E13C(void *);
extern void fn_1_E3C38(E3C38Obj *objs, s16 count);
extern void fn_1_4AE0C(const char* format, ...);
extern void fn_1_496FC(f32 value1, f32 value2);
extern f32 lbl_1_rodata_69CC;
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_A8EF8(s16 arg0, s16 arg1);
extern f32 __fabsf(f32);
extern u16 lbl_1_bss_7B14C[26];
extern void fn_1_E733C(u8 *obj, s16 count);
extern void fn_1_E5CC4(E5CC4Obj *objs, s16 count);
extern f32 lbl_1_bss_BF0[32];
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern u32 lbl_1_bss_85288[2];
extern char *strcpy(char *dst, const char *src);
extern s32 fn_8006FC5C(void *, void *, u32);
extern uptr fn_1_7B064(void);
extern struct fn_1_E252C_lbl_1_bss_384B4 lbl_1_bss_384B4;
extern u32 fn_1_E86FC(StringValueTable* table, const char* string);
extern void fn_1_E1E9C(fn_1_E1E9C_PhysObj *obj);
extern void fn_1_17920(s32 index, f32 t, void *arg1);
extern char *strcat(char *dest, const char *src);
extern f32 lbl_1_rodata_6808;
extern s16 fn_1_E5724(void *base);
extern s16 fn_1_E572C(void *base);
extern s16 fn_1_E573C(E573CObj *self);
extern u32 fn_1_E57C4(void *base);
extern u8 *fn_1_E5748(u8 *self);
extern u8 *fn_1_E5750(u8 *self);
extern f32 fn_1_E5758(u8 *self);
extern u8 *fn_1_E5760(u8 *self);
extern u8 *fn_1_E5768(u8 *self);
extern f32 fn_1_E57A4(void *base);
extern f32 fn_1_E57AC(void *base);
extern f32 fn_1_E57B4(void *base);
extern f32 fn_1_E57BC(void *base);
extern void * fn_1_E57CC(void *base);
extern void * fn_1_E57D4(void *base);
extern void * fn_1_E57DC(void *base);
extern f32 fn_1_E57E4(void *base);
extern f32 fn_1_E57EC(void *base);
extern f32 lbl_1_rodata_67B4[19];
extern void fn_1_5773C(E5AE0Vec *a, E5AE0Vec *b, u8 *c);
extern void fn_1_E5AE0(s16 a, s16 b, f32 w, f32 h);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern void fn_1_E7524(PhysDebugObj *obj);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern int sprintf(char *s, const char *format, ...);
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_1_681C(u32 index, u32 *output);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072864(u32 arg0);
extern void fn_80037E30(u8 numEdges);
extern u8 lbl_1_data_3DF68__fzgx_offset_0[];
extern u8 lbl_1_data_3DF70__fzgx_offset_0[];
extern u8 lbl_1_data_3DF78__fzgx_offset_0[];
extern u8 lbl_1_data_3DF80__fzgx_offset_0[];
extern u8 lbl_1_data_3DF8C__fzgx_offset_0[];
extern u8 lbl_1_data_3DF98__fzgx_offset_0[];
extern u8 lbl_1_data_3DFA4__fzgx_offset_0[];
extern u8 lbl_1_data_3DFB0__fzgx_offset_0[];
extern u8 lbl_1_data_3DFB8__fzgx_offset_0[];
extern u8 lbl_1_data_3DFC0__fzgx_offset_0[];
extern u8 lbl_1_data_3DFC8__fzgx_offset_0[];
extern u8 lbl_1_data_3DFD8__fzgx_offset_0[];
extern u8 lbl_1_data_3DFE4__fzgx_offset_0[];
extern u8 lbl_1_data_3DFF0__fzgx_offset_0[];
extern u8 lbl_1_data_3DFF8__fzgx_offset_0[];
extern u8 lbl_1_data_3E004__fzgx_offset_0[];
extern u8 lbl_1_data_3E00C__fzgx_offset_0[];
extern u8 lbl_1_data_3E01C__fzgx_offset_0[];
extern u8 lbl_1_data_3E02C__fzgx_offset_0[];
extern u8 lbl_1_data_3E034__fzgx_offset_0[];
extern u8 lbl_1_data_3E03C__fzgx_offset_0[];
extern u8 lbl_1_data_3E048__fzgx_offset_0[];
extern u8 lbl_1_data_3E058__fzgx_offset_0[];
extern u8 lbl_1_data_3E064__fzgx_offset_0[];
extern u8 lbl_1_data_3E070__fzgx_offset_0[];
extern u8 lbl_1_data_3E07C__fzgx_offset_0[];
extern u8 lbl_1_data_3E088__fzgx_offset_0[];
extern u8 lbl_1_data_3E094__fzgx_offset_0[];
extern u8 lbl_1_data_3E09C__fzgx_offset_0[];
extern u8 lbl_1_data_3E0A4__fzgx_offset_0[];
extern u8 lbl_1_data_3E0B0__fzgx_offset_0[];
extern u8 lbl_1_data_3E0B8__fzgx_offset_0[];
extern u8 lbl_1_data_3E0C0__fzgx_offset_0[];
extern u8 lbl_1_data_3E0CC__fzgx_offset_0[];
extern u8 lbl_1_data_3E0D8__fzgx_offset_0[];
extern u8 lbl_1_data_3E0E4__fzgx_offset_0[];
extern u8 lbl_1_data_3E0E8__fzgx_offset_0[];
extern u8 lbl_1_data_3E0F4__fzgx_offset_0[];
extern u8 lbl_1_data_3E100__fzgx_offset_0[];
extern u8 lbl_1_data_3E10C__fzgx_offset_0[];
extern u8 lbl_1_data_3E114__fzgx_offset_0[];
extern u8 lbl_1_data_3E120__fzgx_offset_0[];
extern u8 lbl_1_data_3E128__fzgx_offset_0[];
extern u8 lbl_1_data_3E130__fzgx_offset_0[];
extern u8 lbl_1_data_3E138__fzgx_offset_0[];
extern u8 lbl_1_data_3E140__fzgx_offset_0[];
extern u8 lbl_1_data_3E148__fzgx_offset_0[];
extern u8 lbl_1_data_3E198__fzgx_offset_0[];
extern u8 lbl_1_data_3E19C__fzgx_offset_0[];
extern u8 lbl_1_data_3E1A0__fzgx_offset_0[];
extern u8 lbl_1_data_3E1A4__fzgx_offset_0[];
extern u8 lbl_1_data_3E1A8__fzgx_offset_0[];
extern void *game_camera_get(void);

/* fzgx:begin fn_1_DCE60 */
#include "mathutil_vec_dot_prod.h"

/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */

/* A camera (0xA0 bytes). */

#ifdef __MWERKS__
extern const f32 lbl_1_rodata_6780[];
#else
/* the literal pool the views below run through is one object (phys_pool.h) */
extern const f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
/* the TU declares the pool once, const: the phys units keep their own spelling (see FZGX_POOL_6780_DECLARED) */
#define FZGX_POOL_6780_DECLARED

#ifdef __MWERKS__

#endif


void fn_1_DCE60(BgForCamera *camera, f32 aspect) {
    camera->pos = (BgForVec){0.0f, 0.0f, 10.0f};
    camera->target = (BgForVec){0.0f, 0.0f, 0.0f};
    camera->up = (BgForVec){0.0f, 1.0f, 0.0f};
    camera->fovy = 55.0f;
    camera->aspect = aspect;
    camera->near = 0.1f;
    camera->far = 90000.0f;
}
/* fzgx:end fn_1_DCE60 */

/* fzgx:begin fn_1_DCED0 */
void fn_1_DCED0(BgForCamera *camera) {
    lbl_8006DAEC();
    camera->prevPos = camera->pos;
    lbl_8006DD14(camera->viewMtx, camera->projMtx);
    fn_1_A7024(camera->fovy, camera->aspect, camera->near, camera->far);
    fn_8006F1F0( (Vec3 *)(BgForVec *)(&camera->pos), (Vec3 *)(BgForVec *)(&camera->up), (Vec3 *)(BgForVec *)(&camera->target));
    lbl_8006DB74(camera->viewMtx);
    lbl_8006DCDC();
    lbl_8006DB30();
}
/* fzgx:end fn_1_DCED0 */

/* fzgx:begin fn_1_DCF54 */
void fn_1_DCF54(BgForVec *pos, BgForVec *target, BgForVec *up) {
    lbl_1_bss_7ADE8.pos = *pos;
    lbl_1_bss_7ADE8.target = *target;
    lbl_1_bss_7ADE8.up = *up;
}
/* fzgx:end fn_1_DCF54 */

/* fzgx:begin fn_1_DCFA4 */
/* begin game/main_rel/bg_for_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_BG_FOR_TYPES_H
#define GAME_MAIN_REL_BG_FOR_TYPES_H

// Types (and the externs that name them) of bg_for.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).




#endif  // GAME_MAIN_REL_BG_FOR_TYPES_H

/* end game/main_rel/bg_for_types.h */



typedef Vec3 DCFA4Vec;
typedef struct DCFA4Mtx { f32 m[3][4]; } DCFA4Mtx;
static inline void matrix_translation(DCFA4Mtx *m) {
    f32 x, y, z;
    uptr locked_cache_base = LC_BASE;
    /* WARNING: compiler-diff device, not original code: volatile locked-cache translation read; plain loads change 24 disassembly lines (no get-translate kernel) */
    x = *(volatile f32 *)(locked_cache_base + 0xC); /* volatile: locked-cache current matrix */
    /* WARNING: compiler-diff device, not original code: volatile locked-cache translation read; plain loads change 24 disassembly lines (no get-translate kernel) */
    y = *(volatile f32 *)(locked_cache_base + 0x1C); /* volatile: locked-cache current matrix */
    /* WARNING: compiler-diff device, not original code: volatile locked-cache translation read; plain loads change 24 disassembly lines (no get-translate kernel) */
    z = *(volatile f32 *)(locked_cache_base + 0x2C); /* volatile: locked-cache current matrix */
    m->m[0][3] = x;
    m->m[1][3] = y;
    m->m[2][3] = z;
}
static inline void draw_color(u8 *p, u32 first) {
    f32 a, b;
    if (first) {
        a = *(f32 *)(p+0x28);
        b = *(f32 *)(p+0x20);
        fn_1_56298(a,b,b,a);
    } else {
        a = *(f32 *)(p+0x20);
        b = *(f32 *)(p+0x28);
        fn_1_56298(a,b,a,b);
    }
}

static inline void draw_vec(DCFA4Vec *v, s16 *angles, u8 *pool) {
    f32 x;
    f32 y;
    f32 len;
    f32 z;
    f32 scale;
    f32 max;
    f32 min;
    x = v->x;
    y = v->y;
    len = x*x;
    z = v->z;
    len = __fmadds(y, y, len);
    len = __fmadds(z, z, len);
    len = lbl_8006D0B4(len);
    if (!(__fabs(len) < *(f64 *)(pool + 0x18))) {
        fn_8006EE70(v, angles);
        mathutil_mtxA_rotate_z(angles[2]);
        mathutil_mtxA_rotate_y(angles[1]);
        mathutil_mtxA_rotate_x(angles[0]);
        max = *(f32 *)(pool+0x24);
        min = *(f32 *)(pool+0x20);
        scale = max * len;
        scale = scale < min ? min : scale > max ? max : scale;
        lbl_8006E15C(*(f32 *)(pool+0x28), *(f32 *)(pool+0x28), scale);
        fn_80072558();
        fn_1_556B8((void *)FZGX_MMU_ADDR(*(u32 *)(lbl_1_bss_38454->unk_8 + 0x38)));
    }
}

void fn_1_DCFA4(uptr arg0) {
    u8 *p_lbl_1_rodata_6780;
    u64 flags;
    uptr v0;
    DCFA4Mtx m1;
    DCFA4Mtx m2;
    DCFA4Vec screen2;
    DCFA4Vec screen1;
    DCFA4Vec loc_74;
    DCFA4Vec delta1;
    DCFA4Vec delta2;
    DCFA4Vec out2;
    DCFA4Vec out1;
    DCFA4Vec out4;
    DCFA4Vec out3;
    s16 angles1[3];
    s16 angles2[3];
    s16 angles3[3];
    s16 angles4[3];
    u32 color;
    p_lbl_1_rodata_6780 = (u8 *)&lbl_1_rodata_6780;

    if (((PhysElem *)arg0)->hit_car != 0) {
        flags = *(u64 *)(arg0 + 312);
        if ((flags & 0x20000000ULL) != 0) {
            fn_80008BA8(&loc_74, (void *)((uptr)((PhysElem *)arg0)->hit_car + 84), 12);
        } else if ((flags & 0x80000000ULL) != 0) {
            fn_80008BA8(&loc_74, (void *)((uptr)((PhysElem *)arg0)->hit_car + 124), 12);
        } else {
            return;
        }
        fn_1_57714(20);
        lbl_8006D758();
        lbl_8006E1B0((void *)(arg0+0x54), &screen1);
        lbl_8006E1B0(&loc_74, &screen2);
        lbl_8006DCA4();
        fn_80072558();
        color = FZGX_BE32_WORD(*(u32 *)(p_lbl_1_rodata_6780+0x2c));  /* the pool's f32 bits are the RGBA bytes; the callee reads them as bytes */
#ifndef __MWERKS__
        /* host only: the two ends of the line are screen1 and screen2, adjacent in retail's frame (r1+0x80, r1+0x8C) and in no order here */
        {
            DCFA4Vec line[2];
            line[0] = screen1;
            line[1] = screen2;
            fn_1_57810(2, line, &color);
        }
#else
        fn_1_57810(2, &screen1, &color);
#endif
        psvec_sub(&loc_74, (void *)(arg0+0x54), &delta1);
        lbl_8006D784(&m1);
        lbl_8006DBAC((void *)(arg0+0xc4));
        matrix_translation(&m1);
        lbl_8006DFE8(&m1);
        fn_1_DDF80( (Vec *)((Vec3 *)(arg0+0x44)), (Vec *)(Vec3 *)(&delta1), (Vec *)(Vec3 *)(&out1), (Vec *)(Vec3 *)(&out2),
                   *(f32 *)(arg0+0x50), *(f32 *)(arg0+0x50));
        lbl_8006DAEC();
        draw_color(p_lbl_1_rodata_6780, 1);
        draw_vec(&out1, angles1, p_lbl_1_rodata_6780);
        lbl_8006DB30();
        draw_color(p_lbl_1_rodata_6780, 0);
        draw_vec(&out2, angles2, p_lbl_1_rodata_6780);
        fn_1_56298(*(f32 *)(p_lbl_1_rodata_6780+0x20), *(f32 *)(p_lbl_1_rodata_6780+0x20), *(f32 *)(p_lbl_1_rodata_6780+0x20), *(f32 *)(p_lbl_1_rodata_6780+0x20));
        if ((*(u64 *)(arg0+312) & 0x80000000ULL) != 0) {
            v0 = (uptr)((PhysElem *)arg0)->hit_car;
            psvec_sub(&loc_74, (void *)(arg0+0x54), &delta2);
            lbl_8006D784(&m2);
            lbl_8006DBAC((void *)(v0+0x14c));
            matrix_translation(&m2);
            lbl_8006DFE8(&m2);
            fn_1_DDF80( (Vec *)((Vec3 *)(v0+0x94)), (Vec *)(Vec3 *)(&delta2), (Vec *)(Vec3 *)(&out3), (Vec *)(Vec3 *)(&out4), *(f32 *)(v0+0x17c), *(f32 *)(v0+0x17c));
            lbl_8006DAEC();
            draw_color(p_lbl_1_rodata_6780, 1);
            draw_vec(&out3, angles3, p_lbl_1_rodata_6780);
            lbl_8006DB30();
            draw_color(p_lbl_1_rodata_6780, 0);
            draw_vec(&out4, angles4, p_lbl_1_rodata_6780);
            fn_1_56298(*(f32 *)(p_lbl_1_rodata_6780+0x20), *(f32 *)(p_lbl_1_rodata_6780+0x20), *(f32 *)(p_lbl_1_rodata_6780+0x20), *(f32 *)(p_lbl_1_rodata_6780+0x20));
        }
    }
}
/* fzgx:end fn_1_DCFA4 */

/* fzgx:begin fn_1_DD4DC */
typedef struct {
    u8 pad0[0x20];
    u32 p20;
    u8 pad24[4];
    u32 p28;
    u8 pad2C[0xC];
    u32 p38;
} DDModels;

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 24 disassembly lines (bg_for/fn_1_DCBF4.c) */
#pragma opt_propagation off
void fn_1_DD4DC(DDObj *obj) {
    const f32 *pool = lbl_1_rodata_6780;
    DDMtx matrix;
    s16 angle1[3];
    s16 angle2[3];
    s16 angle3[3];
    f32 magnitude;
    f32 scaled;
    f32 limit;
    fn_1_E57F4(obj, pool[8]);
    if (obj->unk8 > 100) return;
    lbl_8006D784(&matrix);
    lbl_8006DBAC(&obj->mC4);
    {
        f32 z, y, x;
        x = mathutilData->mtxA[0][3];
        y = mathutilData->mtxA[1][3];
        z = mathutilData->mtxA[2][3];
        matrix.m[0][3] = x;
        matrix.m[1][3] = y;
        matrix.m[2][3] = z;
    }
    lbl_8006DFE8(&matrix);
    magnitude = obj->f50;
    if (!(__fabs(magnitude) < *(f64 *)((u8 *)pool + 0x18))) {
        fn_8006EE70(&obj->v44, angle1);
        mathutil_mtxA_rotate_z(angle1[2]);
        mathutil_mtxA_rotate_y(angle1[1]);
        mathutil_mtxA_rotate_x(angle1[0]);
        scaled = pool[9] * magnitude;
        limit = scaled < pool[8] ? pool[8] : scaled > pool[9] ? pool[9] : scaled;
        lbl_8006E15C(pool[10], pool[10], limit);
        fn_80072558();
        fn_1_556B8((void *)FZGX_MMU_ADDR(((DDModels *)lbl_1_bss_38454->unk_8)->p38));
    }
    fn_1_56298(pool[10], pool[10], pool[8], pool[10]);
    lbl_8006DFE8(&matrix);
    {
        f32 sum;
        f32 y;
        f32 x;
        x = obj->v2C.x;
        y = obj->v2C.y;
        sum = x * x;
        sum = __fmadds(y, y, sum);
        sum = __fmadds(obj->v2C.z, obj->v2C.z, sum);
        magnitude = lbl_8006D0B4(sum);
    }
    if (!(__fabs(magnitude) < *(f64 *)((u8 *)pool + 0x18))) {
        fn_8006EE70(&obj->v2C, angle2);
        mathutil_mtxA_rotate_z(angle2[2]);
        mathutil_mtxA_rotate_y(angle2[1]);
        mathutil_mtxA_rotate_x(angle2[0]);
        scaled = pool[9] * magnitude;
        limit = scaled < pool[8] ? pool[8] : scaled > pool[9] ? pool[9] : scaled;
        lbl_8006E15C(pool[10], pool[10], limit);
        fn_80072558();
        fn_1_556B8((void *)FZGX_MMU_ADDR(((DDModels *)lbl_1_bss_38454->unk_8)->p38));
    }
    fn_1_56298(pool[8], pool[8], pool[8], pool[8]);
    fn_1_DCFA4((uptr)obj);
    lbl_8006D784(&matrix);
    lbl_8006DBAC(&obj->mC4);
    {
        f32 z, y, x;
        x = mathutilData->mtxA[0][3];
        y = mathutilData->mtxA[1][3];
        z = mathutilData->mtxA[2][3];
        matrix.m[0][3] = x;
        matrix.m[1][3] = y;
        matrix.m[2][3] = z;
    }
    lbl_8006DFE8(&matrix);
    fn_1_56298(pool[8], pool[10], pool[8], pool[8]);
    {
        f32 sum;
        f32 y;
        f32 x;
        x = obj->v6C.x;
        y = obj->v6C.y;
        sum = x * x;
        sum = __fmadds(y, y, sum);
        sum = __fmadds(obj->v6C.z, obj->v6C.z, sum);
        magnitude = lbl_8006D0B4(sum);
    }
    if (!(__fabs(magnitude) < *(f64 *)((u8 *)pool + 0x18))) {
        fn_8006EE70(&obj->v6C, angle3);
        mathutil_mtxA_rotate_z(angle3[2]);
        mathutil_mtxA_rotate_y(angle3[1]);
        mathutil_mtxA_rotate_x(angle3[0]);
        scaled = pool[9] * magnitude;
        limit = scaled < pool[8] ? pool[8] : scaled > pool[9] ? pool[9] : scaled;
        lbl_8006E15C(pool[10], pool[10], limit);
        fn_80072558();
        fn_1_556B8((void *)FZGX_MMU_ADDR(((DDModels *)lbl_1_bss_38454->unk_8)->p38));
    }
    fn_1_56298(pool[8], pool[8], pool[8], pool[8]);
    lbl_8006DFE8(&obj->mC4);
    lbl_8006E0A4(&obj->v88);
    lbl_8006E14C(pool[12]);
    fn_80072558();
    fn_1_55FF0(pool[13]);
    fn_1_56298(pool[10], pool[8], pool[8], pool[8]);
    fn_1_556B8((void *)FZGX_MMU_ADDR(((DDModels *)lbl_1_bss_38454->unk_8)->p20));
    fn_1_56298(pool[8], pool[8], pool[8], pool[8]);
    lbl_8006D784(&matrix);
    lbl_8006D7DC(&obj->m110);
    lbl_8006DB74(&matrix);
    lbl_8006DFE8(&matrix);
    mathutil_mtxA_rotate_x(0xC000);
    lbl_8006E14C(pool[14]);
    fn_80072558();
    fn_1_556B8((void *)FZGX_MMU_ADDR(((DDModels *)lbl_1_bss_38454->unk_8)->p28));
}
#pragma opt_propagation reset
/* fzgx:end fn_1_DD4DC */

/* fzgx:begin fn_1_DD890 */
#include "mathutil_vec_dot_prod.h"
#define FLAGS (*(u64 *)((u8 *)arg0 + 0x138))
#define F(off) (*(f32 *)((u8 *)arg0 + (off)))
#define S(off) (*(s16 *)((u8 *)arg0 + (off)))
#define MAX(a,b) ((a) > (b) ? (a) : (b))

#pragma section code_type ".fzgxpool"
/* Prime the translation unit's shared native literal pool in retail order. */
static void fzgx_DD890_pool_primer(volatile f32 *f, volatile f64 *d) {
    *f = -1.0f;
    *f = 0.99999988079071044921875f;
    *f = 1.00000011920928955078125f;
    *f = -1.00000011920928955078125f;
    *f = -0.99999988079071044921875f;
    *d = 1.1920928955078125e-07;
    *f = 0.0f;
    *f = 5.0f;
    *f = 1.0f;
    *f = 2.3418408851396162e-38f;
    *f = 0.1f;
    *f = 0.5f;
    *f = 10.0f;
    *f = 182.04444885253906f;
    *d = 4503599627370496.0;
}

#pragma section code_type ".text"

static inline f32 fn_1_DD890_clamp(f32 value, f32 lower, f32 upper) {
    if (value < lower) return lower;
    if (value > upper) return upper;
    return value;
}

void fn_1_DD890(DDObj *arg0, f32 arg1) {
    uptr v0;
    f32 v1;
    f32 v7;
    f32 v11;
    f32 v14;
    uptr v17;
    s16 i;
    uptr v18;
    s32 v19;
    f32 v20;
    f32 t6;
    union { f64 value; u32 words[2]; } conversion;
    DDMtx mtx;
    DDMtx tempMtx;
    s16 angles[3];
    f32 z;
    f32 sum;
    f32 y;
    f32 x;
    f32 length;
    v0 = (uptr)arg0;
    v1 = arg1;
    if (arg0 != 0) {
    if ((FLAGS & 1ULL) == 0) {
    if ((FLAGS & 128ULL) != 0) {
        fn_1_DD4DC((DDObj *)v0);
    }
    if ((FLAGS & 16384ULL) != 0) {
        if ((FLAGS & 0x40000000ULL) != 0) {
            v1 = 0.0f;
            v7 = 1.0f;
            fn_1_56298(v1, v1, v7, v7);
        }
        if ((FLAGS & 0x8000000ULL) != 0) {
            v1 = 1.0f;
            fn_1_56298(v1, v1, 0.0f, v1);
        }
        if ((FLAGS & 0x8000ULL) != 0) {
            v1 = 0.0f;
            v11 = 1.0f;
            fn_1_56298(v1, v11, v1, v11);
        }
        if ((FLAGS & 0x100000000ULL) != 0) {
            v14 = 1.0f;
            v1 = 0.0f;
            fn_1_56298(v1, v14, v14, v14);
        }
    }
    lbl_8006DFE8(&arg0->mC4);
    if ((FLAGS & 0x2000000ULL) != 0
#ifndef __MWERKS__
        && COLI_HDR->sub54 != NULL /* host only: a model slot is only found in sub54 (E1E9C), retail reads low memory without it */
#endif
        ) {
        v17 = (uptr)COLI_HDR->sub54;
        v18 = (uptr)&COLI_HDR->sub54[S(14)];
        *(u32 *)v18 &= 0x7FFFFFFF;
        t6 = fn_1_E5734((E5734Obj *)arg0);
        *(f32 *)((ColiSub54 *)v18)->pad_2C = 1.0f - t6;
        lbl_8006DBAC((Vec3 *)&arg0->mC4);
        if (S(10) == 5 || S(10) == 1) {
            v19 = (lbl_801A66A0 * 6) % 360;
            v20 = 182.04444885253906f;
            mathutil_mtxA_rotate_y((v20 * (u32)v19));
        }
        lbl_8006DB74(&mtx);
        fn_1_9BBE4((void *)COLI_HDR->sub54, S(14), S(14), (Fn183D28Vec3 *)&mtx);
        *(u32 *)v18 |= 0x80000000;
        for (i = 0; i < 4; i++) {
            if (*(s16 *)((u8 *)arg0 + i * 2 + 0x10) != -1) {
                v18 = (uptr)&COLI_HDR->sub54[*(s16 *)((u8 *)arg0 + i * 2 + 0x10)];
                *(u32 *)v18 &= 0x7FFFFFFF;
                t6 = fn_1_E5734((E5734Obj *)arg0);
                *(f32 *)((ColiSub54 *)v18)->pad_2C = 1.0f - t6;
                lbl_8006DBAC((Vec3 *)&arg0->mC4);
                lbl_8006DB74(&mtx);
                fn_1_9BBE4((void *)COLI_HDR->sub54, *(s16 *)((u8 *)arg0 + i * 2 + 0x10), *(s16 *)((u8 *)arg0 + i * 2 + 0x10), (Fn183D28Vec3 *)&mtx);
                *(u32 *)v18 |= 0x80000000;
            }
        }
    } else {
        FLAGS |= 0x400000000ULL;
        if (fn_1_54F5C(GCMF_CENTER(FZGX_MMU_ADDR(*(u32 *)arg0)), GCMF_RADIUS(FZGX_MMU_ADDR(*(u32 *)arg0)),MAX(MAX(F(0xF4), F(0xF8)), F(0xFC))) != 0) {
            if (fn_1_E5734((E5734Obj *)arg0) != 0.0f) {
                FLAGS &= ~0x400000000ULL;
                fn_80072558();
                fn_1_55FF0(F(4));
                if (*(u32 *)arg0 == 0) {
                    return;
                }
                if ((FLAGS & 0x1000000ULL) != 0) {
                    fn_1_553C4((void *)FZGX_MMU_ADDR(*(u32 *)arg0), 1);
                } else {
                    fn_1_556B8((void *)FZGX_MMU_ADDR(*(u32 *)arg0));
                }
            }
        }
    }
    if ((FLAGS & 0x100000ULL) != 0) {
        lbl_8006DFE8((u8 *)arg0 + 196);
        switch (S(12)) {
        case 1:
            v1 = F(0x1a0);
            lbl_8006E15C(v1, F(0x1a4), v1);
            fn_80072558();
            fn_1_55FF0(0.5f);
            fn_1_556B8((void *)FZGX_MMU_ADDR(*(u32 *)(lbl_1_bss_38454->unk_8 + 0x18)));
            break;
        case 0:
        default:
            lbl_8006E14C(F(0x84));
            fn_80072558();
            fn_1_55FF0(0.5f);
            fn_1_556B8((void *)FZGX_MMU_ADDR(*(u32 *)(lbl_1_bss_38454->unk_8 + 0x20)));
            break;
        }
    }
    if ((FLAGS & 0x400000ULL) != 0) {
        lbl_8006D784(&tempMtx);
        lbl_8006DBAC((Vec3 *)((u8 *)arg0 + 196));
        /* Locked cache current matrix: the volatile first load preserves translation-column load order. */
        x = mathutilData->mtxA[0][3]; /* locked cache */
        y = mathutilData->mtxA[1][3]; /* locked cache */
        z = mathutilData->mtxA[2][3]; /* locked cache */
        tempMtx.m[0][3] = x;
        tempMtx.m[1][3] = y;
        tempMtx.m[2][3] = z;
        lbl_8006DFE8(&tempMtx);
        v14 = 1.0f;
        fn_1_56298(0.0f, v14, v14, v14);
        x = arg0->m110.m[1][2];
        y = arg0->m110.m[1][3];
        z = arg0->m110.m[2][0];
        sum = x * x;
        FZGX_MADD_EQ(sum, y, y);
        FZGX_MADD_EQ(sum, z, z);
        length = lbl_8006D0B4(sum);
        if (!(__fabs(length) < 1.1920928955078125e-07)) {
            fn_8006EE70((const Vec3 *)&arg0->m110.m[1][2], angles);
            mathutil_mtxA_rotate_z(angles[2]);
            mathutil_mtxA_rotate_y(angles[1]);
            mathutil_mtxA_rotate_x(angles[0]);
            v1 = 5.0f * length;
            v14 = fn_1_DD890_clamp(v1, 0.0f, 5.0f);
            v1 = 1.0f;
            lbl_8006E15C(v1, v1, v14);
            fn_80072558();
            fn_1_556B8((void *)FZGX_MMU_ADDR(*(u32 *)(lbl_1_bss_38454->unk_8 + 0x38)));
        }
        v1 = 0.0f;
        fn_1_56298(v1, v1, v1, v1);
    }
    if ((FLAGS & 4ULL) != 0 || (FLAGS & 0x20000ULL) != 0) {
        fn_1_E50F0(arg0, (void *)fn_1_A8DD4);
    }
    if ((FLAGS & 0x1000ULL) != 0) {
        fn_1_E5164(arg0, (void *)fn_1_A8DD4);
    }
    if ((FLAGS & 0x200000ULL) != 0) {
        fn_1_E52F8((Sig_fn_1_E52F8_Arg *)(void *)(arg0), fn_1_A8DD4);
    }
    v1 = 0.0f;
    fn_1_56298(v1, v1, v1, v1);
    }
    }
}
#undef FLAGS
#undef F
#undef S
#undef MAX
/* fzgx:end fn_1_DD890 */

/* fzgx:begin fn_1_DDF80 */
#include "mathutil_vec_dot_prod.h"
/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */


#ifdef __MWERKS__
extern const f32 lbl_1_rodata_6780[];
#else
/* the literal pool the views below run through is one object (phys_pool.h) */
extern const f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
#ifdef __MWERKS__
#endif

/* bg_for.c's literal pool: -1.0f at 0x0, 0.0f at 0x20, 1.0f at 0x28 */
typedef struct {
    f32 neg_one;
    u8 pad_4[0x1C];
    f32 zero;
    u8 pad_24[0x4];
    f32 one;
} Pool;


/* opt_common_subs off as in fn_1_DE180, which repeats this code; opt_propagation off keeps the pool pointer
 * in one register from the start, as retail does */
/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 10 disassembly lines (bg_for/fn_1_DDF80.c) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 28 disassembly lines (bg_for/fn_1_DDF80.c) */
#pragma opt_propagation off

static inline void fn_1_DDF80_cross(Vec *a, Vec *b, Vec *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 fn_1_DDF80_dot(Vec *a, Vec *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

/* a helper of its own gives the -1.0 and the final scale retail's register order */
static inline void fn_1_DDF80_flip(const Pool *pool, Vec *v) {
    psvec_scale(v, pool->neg_one, v);
}

void fn_1_DDF80(Vec *a, Vec *b, Vec *along, Vec *side, f32 along_scale, f32 side_scale) {
    const Pool *pool = (const Pool *)lbl_1_rodata_6780;
    Vec pos;
    f32 c;
    f32 s;

    c = lbl_8006D534( (E3C38Vec *)(Vec *)(a), (E3C38Vec *)(Vec *)(b));
    s = lbl_8006D0B4(pool->one - FZGX_FMULS_CAST(c, c));
    fn_80008BA8(along, b, sizeof(Vec));
    lbl_8006D5F0( (E3C38Vec *)(Vec *)(along), (E3C38Vec *)(Vec *)(along), along_scale * c);
    fn_80008BA8(&pos, a, sizeof(Vec));
    fn_1_DDF80_cross(&pos, b, side);
    fn_1_DDF80_cross(side, b, side);
    if (fn_1_DDF80_dot(side, side) > pool->zero) {
        lbl_8006D668( (void *)(Vec *)(side));
    }
    if (!(fn_1_DDF80_dot(&pos, side) > pool->zero)) {
        fn_1_DDF80_flip(pool, side);
    }
    psvec_scale(side, side_scale * s, side);
}

#pragma opt_propagation reset
#pragma opt_common_subs reset
/* fzgx:end fn_1_DDF80 */

/* fzgx:begin fn_1_DE180 */
typedef struct fn_1_DE180_Obj {
    u8 pad_0[0x18];
    f32 unk_18;
    u8 pad_1C[0x4];
    f32 unk_20;
    u8 pad_24[0x20];
    Vec3 pos;
    f32 unk_50;
    u8 pad_54[0x18];
    Vec3 vel;
    u8 pad_78[0xC0];
    u64 flags;
} fn_1_DE180_Obj;

typedef Pool fn_1_DE180_Pool;


/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 270 disassembly lines (bg_for/fn_1_DDF80.c) */
#pragma opt_common_subs off

static inline void fn_1_DE180_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 by;
    f32 bz = b->z;
    f32 ax = a->x;
    f32 x;
    f32 z;
    f32 y;
    by = b->y;
    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 fn_1_DE180_dot(Vec3 *a, Vec3 *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

static inline void fn_1_DE180_perp(const fn_1_DE180_Pool *pool, Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *n = out;
    fn_1_DE180_cross(a, b, out);
    fn_1_DE180_cross(out, b, out);
    if (fn_1_DE180_dot(out, out) > pool->zero) {
        lbl_8006D668( (void *)((Vec *)(Vec3 *)(n)));
    }
}

static inline BOOL fn_1_DE180_clamp(const fn_1_DE180_Pool *pool, Vec3 *v, f32 r) {
    Vec3 *p;
    if (r < pool->zero) {
        return FALSE;
    }
    p = v;
    if (fn_1_DE180_dot(v, v) <= r * r) {
        fn_80008BEC(p, 0, sizeof(Vec3));
        return TRUE;
    }
    return FALSE;
}

void fn_1_DE180(fn_1_DE180_Obj *obj, Vec3 *dir, f32 radius) {
    f32 damping;
    f32 side_scale;
    /* WARNING: compiler-diff device, not original code: f32 constant carrier; passing pool->neg_one directly changes 18 disassembly lines */
    f32 fzgx_live;
    f32 scale;
    const fn_1_DE180_Pool *pool;
    Vec3 push;
    Vec3 side;
    Vec3 pos;
    f32 s;
    f32 k;
    f32 dist;

    pool = (const fn_1_DE180_Pool *)lbl_1_rodata_6780;
    if ((obj->flags & 0x8000) != 0) {
        return;
    }
    dist = lbl_8006D534( (E3C38Vec *)((Vec *)(Vec3 *)(&obj->pos)), (E3C38Vec *)((Vec *)(Vec3 *)(dir)));
    if (dist > pool->zero) {
        return;
    }
    s = lbl_8006D0B4(pool->one - FZGX_FMULS_CAST(dist, dist));
    k = obj->unk_50;
    scale = k * -obj->unk_18;
    fn_80008BA8(&push, dir, sizeof(Vec3));
    lbl_8006D5F0( (E3C38Vec *)((Vec *)(Vec3 *)(&push)), (E3C38Vec *)((Vec *)(Vec3 *)(&push)), scale * dist);
    fn_80008BA8(&pos, &obj->pos, sizeof(Vec3));

    fn_1_DE180_perp(pool, &pos, dir, &side);
    if (!(fn_1_DE180_dot(&pos, &side) > pool->zero)) {
        fzgx_live = pool->neg_one;
        psvec_scale(&side, fzgx_live, &side);
    }
    side_scale = k * s;
    psvec_scale(&side, side_scale, &side);
    if (fn_1_DE180_clamp(pool, &push, radius) == TRUE) {
        obj->flags |= 0x8000;
        if ((obj->flags & 0x8000000) == 0) {
            obj->flags |= 0x100000000ULL;
        }
    }
    psvec_add(&push, &side, &obj->pos);
    damping = pool->one - obj->unk_20;
    psvec_scale(&obj->vel, damping, &obj->vel);
}

#pragma opt_common_subs reset
/* fzgx:end fn_1_DE180 */

/* fzgx:begin fn_1_DE4B0 */



/*
 * The literal pool lbl_1_rodata_6780 is shared by the whole retail TU; the
 * tables and primers below lay it out so this function's literals land on
 * retail's offsets.
 */

#ifdef __MWERKS__
#pragma section RX ".fzgxpool"

__declspec(section ".fzgxpool") void fzgx_pool_primer0(void) {
    fzgx_pool_sink(0, -1.0f);
}
static const u32 pool_6784[7] = {
    0x3F7FFFFE, 0x3F800001, 0xBF800001, 0xBF7FFFFE,
    0x00000000, 0x3E800000, 0x00000000,
};
__declspec(section ".fzgxpool") void fzgx_pool_primer1(void) {
    fzgx_pool_sink(pool_6784, 0.0f);
    fzgx_pool_sink(pool_6784, 5.0f);
    fzgx_pool_sink(pool_6784, 1.0f);
}
static const u32 pool_67AC[1] = { 0x00FF00FF };
__declspec(section ".fzgxpool") void fzgx_pool_primer2(void) {
    fzgx_pool_sink(pool_67AC, 0.1f);
    fzgx_pool_sink(pool_67AC, 0.5f);
    fzgx_pool_sink(pool_67AC, 10.0f);
    fzgx_pool_sink(pool_67AC, 182.04445f);
    fzgx_pool_sink(pool_67AC, 176.0f);
}
static const f32 pool_67C4[2] = { 0.0f, -0.0027222224f };
__declspec(section ".fzgxpool") void fzgx_pool_primer3(void) {
    fzgx_pool_sink(pool_67C4, 0.0f);
}

#pragma section RX ".text"
#endif

/* the vector helpers of fn_1_DDF80 / fn_1_DE180 in this TU, under the same
 * propagation setting; fn_1_DDF80_cross writes its result through an f32 pointer so a
 * local result stays in memory */
/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 108 disassembly lines (bg_for/fn_1_DE4B0.c) */
#pragma opt_propagation off

static inline void DE4B0_cross(DE4B0Vec *a, DE4B0Vec *b, DE4B0Vec *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;
    f32 *dst = (f32 *)out;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

static inline f32 DE4B0_dot(DE4B0Vec *a, DE4B0Vec *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

/* a helper of its own gives the -1.0 and the final scale retail's register order (as in fn_1_DDF80) */
static inline void DE4B0_flip(DE4B0Vec *v) {
    psvec_scale(v, -1.0f, v);
}

static inline s16 DE4B0_sign(f32 v) {
    if (v < -1.1920929e-07f) {
        return -1;
    } else if (v > 1.1920929e-07f) {
        return 1;
    }
    return 0;
}

void fn_1_DE4B0(DE4B0Obj *obj, DE4B0Vec *dir) {
    DE4B0Vec out;
    DE4B0Vec up = { 0.0f, 1.0f, 0.0f };

    if ((obj->flags & 0x100000000ULL) == 0) {
        return;
    }
    switch (obj->mode) {
    case 1:
        if ((obj->flags & 0x400000000ULL) != 0) {
            DE4B0Vec axisA = { 0.0f, 1.0f, 0.0f };
            DE4B0Vec axisB = { 1.0f, 0.0f, 0.0f };
            DE4B0Vec rot;
            DE4B0Quat quat;
            BgForMatrixAngles angles;
            u32 seed;

            lbl_8006DBAC(obj->mtx);
            seed = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
            lbl_801A63C0 = seed;
            if ((s32)((seed >> 16) & 0x7FFF) % 2 != 0) {
                lbl_8006E1C0(&axisA, &axisA);
                lbl_8006D668( (void *)((Vec *)(Vec3 *)(&axisA)));
                fn_80008BA8(&out, &axisA, sizeof(DE4B0Vec));
            } else {
                lbl_8006E1C0(&axisB, &axisB);
                lbl_8006D668( (void *)((Vec *)(Vec3 *)(&axisB)));
                fn_80008BA8(&out, &axisB, sizeof(DE4B0Vec));
            }
            fn_8006E978( (f32 *)(DE4B0Quat *)(&quat), (Vec3 *)(DE4B0Vec *)(&out), (Vec3 *)(DE4B0Vec *)(dir));
            mathutil_mtxA_from_quat( (void *)(DE4B0Quat *)(&quat));
            fn_8006F6A8(&angles);
            rot.x = 9.58738e-05f * angles.angle_y;
            rot.y = 9.58738e-05f * angles.angle_x;
            rot.z = 9.58738e-05f * angles.angle_z;
            fn_1_E5840(obj, &rot);
        } else {
            DE4B0Vec side[1];
            DE4B0Vec top[1];
            DE4B0Vec base[1];
            DE4B0Vec velDir[1];
            DE4B0Vec normal[1];
            DE4B0Vec rot;
            DE4B0Quat quat;
            BgForMatrixAngles angles;
            s32 same;
            f32 d;

            same = 0;
            top[0].y = 1.5f * obj->vel.y;
            top[0].x = top[0].z = 0.0f;
            if (obj->vel.x == 0.0f && obj->vel.y == 0.0f && obj->vel.z == 0.0f) {
                return;
            }
            lbl_8006DBAC(obj->mtx);
            lbl_8006E1B0(top, top);
            lbl_8006E1B0(&obj->vel, base);
            lbl_8006E1C0(&obj->vel, velDir);
            lbl_8006E1C0(&up, &up);
            lbl_8006D668( (void *)((Vec *)(Vec3 *)(&up)));
            DE4B0_cross(velDir, dir, side);
            DE4B0_cross(side, dir, normal);
            d = -DE4B0_dot(normal, base);
            if (DE4B0_sign((d + DE4B0_dot(normal, top)) * (d + DE4B0_dot(normal, &obj->pos))) > 0) {
                same = 1;
            }
            if (same == 1) {
                fn_80008BA8(&out, &up, sizeof(DE4B0Vec));
            } else {
                DE4B0_cross(side, &up, &out);
                lbl_8006D668( (void *)((Vec *)(Vec3 *)(&out)));
            }
            if (DE4B0_dot(dir, &out) < 0.0f) {
                DE4B0_flip(&out);
            }
            fn_8006E978( (f32 *)(DE4B0Quat *)(&quat), (Vec3 *)(DE4B0Vec *)(&out), (Vec3 *)(DE4B0Vec *)(dir));
            mathutil_mtxA_from_quat( (void *)(DE4B0Quat *)(&quat));
            fn_8006F6A8(&angles);
            rot.x = 9.58738e-05f * angles.angle_y;
            rot.y = 9.58738e-05f * angles.angle_x;
            rot.z = 9.58738e-05f * angles.angle_z;
            psvec_scale(&rot, 0.1f, &obj->rot);
        }
        break;
    }
}

#pragma opt_propagation reset
/* fzgx:end fn_1_DE4B0 */

/* fzgx:begin fn_1_DE9C4 */
#include "mathutil_vec_dot_prod.h"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_DE9C4__fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -1.0f;
    s = 0.9999998807907104f;
    s = 1.0000001192092896f;
    s = -1.0000001192092896f;
    s = -0.9999998807907104f;
}
static const u32 fn_1_DE9C4__fzgx_pool_table2[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DE9C4__fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_DE9C4__fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DE9C4__fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.1920928955078125e-07;
    s = 0.0f;
    s = 5.0f;
    s = 1.0f;
}
static const u32 fn_1_DE9C4__fzgx_pool_table4[1] = {0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DE9C4__fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_DE9C4__fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DE9C4__fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 0.5f;
    s = 10.0f;
    s = 182.04444885253906f;
    d = 4503599627370496.0;
    s = -0.0027222223579883575f;
}
static const u32 fn_1_DE9C4__fzgx_pool_table6[9] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DE9C4__fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_DE9C4__fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DE9C4__fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.58738019107841e-05f;
    s = 1.5f;
    s = -1.1920928955078125e-07f;
    s = 1.1920928955078125e-07f;
    d = 4503601774854144.0;
    s = 60.0f;
    s = 1000000.0f;
    s = 250000.0f;
    s = 20.0f;
}
#pragma section code_type ".text"

typedef struct fn_1_DE9C4_Arg0 DE9C4Arg0;
CHECK_OFFSET_FIXED(DE9C4Arg0, unk_54, 0x54);
CHECK_OFFSET_FIXED(DE9C4Arg0, unk_78, 0x78);
CHECK_OFFSET_FIXED(DE9C4Arg0, unk_138, 0x138);
CHECK_OFFSET_FIXED(DE9C4Arg0, unk_15C, 0x15C);
PHYS_SLOT_CHECK(DE9C4Arg0, unk_160, 0);
PHYS_SLOT_CHECK(DE9C4Arg0, unk_164, 1);
PHYS_SLOT_CHECK(DE9C4Arg0, unk_168, 2);
PHYS_SLOT_CHECK(DE9C4Arg0, unk_16C, 3);
void fn_1_DE9C4(struct fn_1_DE9C4_Arg0 *arg0) {
    ColiAnim *v2 = arg0->unk_160;
    f32 v12;
    f32 v16;
    f32 v17;
    f32 v19;
    f32 v4 = arg0->unk_15C / 60.0f;
    f32 dx;
    f32 dz;
    f32 next;
    void *t19;
    BgForMatrixAngles loc_8;
    if (arg0->unk_15C < 0) v4 = 0.0f;
    lbl_8006DAEC();
    lbl_8006D7DC(arg0->unk_16C);
    mathutil_mtxA_rotate_z((182.04444885253906f * arg0->unk_168[2]));
    mathutil_mtxA_rotate_y((182.04444885253906f * arg0->unk_168[1]));
    mathutil_mtxA_rotate_x((182.04444885253906f * arg0->unk_168[0]));
    lbl_8006E0B4(FN_1_9E14C(v2->tracks[3].count, (void *)v2->tracks[3].keys, v4), FN_1_9E14C(v2->tracks[4].count, (void *)v2->tracks[4].keys, v4), FN_1_9E14C(v2->tracks[5].count, (void *)v2->tracks[5].keys, v4));
    mathutil_mtxA_rotate_z((182.04444885253906f * FN_1_9E14C(v2->tracks[2].count, (void *)v2->tracks[2].keys, v4)));
    mathutil_mtxA_rotate_y((182.04444885253906f * FN_1_9E14C(v2->tracks[1].count, (void *)v2->tracks[1].keys, v4)));
    mathutil_mtxA_rotate_x((182.04444885253906f * FN_1_9E14C(v2->tracks[0].count, (void *)v2->tracks[0].keys, v4)));
    psvec_set(&arg0->unk_54, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    fn_8006F6A8(&loc_8);
    arg0->unk_78 = 9.58738019107841e-05f * loc_8.angle_y;
    arg0->unk_7C = 9.58738019107841e-05f * loc_8.angle_x;
    arg0->unk_80 = 9.58738019107841e-05f * loc_8.angle_z;
    lbl_8006DB30();
    if ((arg0->unk_138 & 8192) == 0) arg0->unk_15C++;
    if (lbl_1_bss_960 == 9 && arg0->unk_A == 2) {
        next = arg0->unk_15C / 60.0f;
        v16 = fn_1_9E194(v2->tracks[4].count, (void *)v2->tracks[4].keys, v4);
        v17 = fn_1_9E194(v2->tracks[4].count, (void *)v2->tracks[4].keys, next);
        if (v16 < v17) {
            t19 = fn_1_86254(0);
            dx = *(f32 *)((u8 *)t19 + 124);
            dx -= arg0->unk_54;
{
    f32 v18;
            v18 = *(f32 *)((u8 *)t19 + 128) - arg0->unk_58;
            dz = *(f32 *)((u8 *)t19 + 132) - arg0->unk_5C;
            dx = dx * dx;
            dx = FZGX_ADD_MUL(dx, v18, v18);
            dx = FZGX_ADD_MUL(dx, dz, dz);
            v19 = dx;
}
            if (v19 < 1000000.0f) {
                v12 = v17-v16;
                if (v12 > 5.0f && v19 < 250000.0f) {
                    if (arg0->unk_F4 > 20.0f) fn_1_A5594(0xA90A0300, (Fn183D28Vec3 *)&arg0->unk_54);
                    else fn_1_A5594(0xA90A0100, (Fn183D28Vec3 *)&arg0->unk_54);
                } else {
                    if (v12 > 5.0f && arg0->unk_F4 > 20.0f) fn_1_A5594(0xA90A0200, (Fn183D28Vec3 *)&arg0->unk_54);
                    else fn_1_A5594(0xA90A0000, (Fn183D28Vec3 *)&arg0->unk_54);
                }
            }
        }
    }
}
/* fzgx:end fn_1_DE9C4 */

/* fzgx:begin fn_1_DEDC4 */
#include "mathutil_vec_dot_prod.h"
/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */

#ifdef __MWERKS__

#else
/* the literal pool the views below run through is one object (phys_pool.h) */

#endif
#ifdef __MWERKS__

#endif

/* bg_for.c's literal pool up to the first half of the 0x98 table, so this function's literals and its
 * {0, 1, 0} initializer land at retail's offsets (0xA4-0xBC) */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_DEDC4_fzgx_pool_prime1(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = -1.0f;
    s = 0.9999998807907104f;
    s = 1.0000001192092896f;
    s = -1.0000001192092896f;
    s = -0.9999998807907104f;
}
static const u32 fn_1_DEDC4_fzgx_pool_table2[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DEDC4_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_DEDC4_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DEDC4_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.1920928955078125e-07;
    s = 0.0f;
    s = 5.0f;
    s = 1.0f;
}
static const u32 fn_1_DEDC4_fzgx_pool_table4[1] = {0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DEDC4_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_DEDC4_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DEDC4_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 0.5f;
    s = 10.0f;
    s = 182.04444885253906f;
    d = 4503599627370496.0;
    s = -0.0027222223579883575f;
}
static const u32 fn_1_DEDC4_fzgx_pool_table6[9] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DEDC4_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_DEDC4_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DEDC4_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.58738019107841e-05f;
    s = 1.5f;
    s = -1.1920928955078125e-07f;
    s = 1.1920928955078125e-07f;
    d = 4503601774854144.0;
    s = 60.0f;
    s = 1000000.0f;
    s = 250000.0f;
    s = 20.0f;
}
static const u32 fn_1_DEDC4_fzgx_pool_table8[3] = {0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DEDC4_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_DEDC4_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"



/* as in fn_1_DFBBC and fn_1_DF2A4: retail reloads every field at each use and keeps the
 * side test's component loads as named values */
/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 364 disassembly lines (bg_for/fn_1_DEDC4.c) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 44 disassembly lines (bg_for/fn_1_DEDC4.c) */
#pragma opt_dead_assignments off

/* signed distance of p from the plane through point */
static inline f32 plane_dist(Vec3 *p, Vec3 *point, Vec3 *normal) {
    Vec3 d;
    psvec_sub(p, point, &d);
    return mathutil_vec_dot_prod(&d, normal);
}

/* 1 if c is +1, -1 if it is -1 (within one ulp), else 0 */
static inline s16 unit_sign(f32 c) {
    if (0.9999998807907104f <= c && 1.0000001192092896f >= c) {
        return 1;
    }
    if (-1.0000001192092896f <= c && -0.9999998807907104f >= c) {
        return -1;
    }
    return 0;
}

static inline f32 xz_sq(Vec3 *v) {
    f32 r;
    r = v->x * v->x;
    FZGX_MADD_EQ(r, v->z, v->z);
    return r;
}

static inline void fn_1_DEDC4_flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

s32 fn_1_DEDC4(Vec3 *a, Vec3 *b, void *mtx, Vec3 *point, Vec3 *normal, Vec3 *hit, Vec3 *out, f32 radius) {
    Vec3 up = {0.0f, 1.0f, 0.0f};
    Vec3 nrm;
    Vec3 npt;
    Vec3 pos;
    f32 ofs;
    f32 side;
    f32 dist;
    f32 d;
    f32 reach;
    s16 sign;

    fn_80008BEC(out, 0, 12);
    {
        f32 nx;
        f32 ny;
        f32 nz;
        f32 ax;
        f32 ay;
        f32 az;
        f32 bx;
        f32 by;
        f32 bz;
        f32 dot_point;
        f32 dot_a;
        f32 dot_b;
        nx = normal->x;
        ax = a->x;
        bx = b->x;
        ny = normal->y;
        ay = a->y;
        by = b->y;
        nz = normal->z;
        az = a->z;
        bz = b->z;
        dot_point = nx * point->x;
        FZGX_MADD_EQ(dot_point, ny, point->y);
        FZGX_MADD_EQ(dot_point, nz, point->z);
        dot_a = nx * ax;
        FZGX_MADD_EQ(dot_a, ny, ay);
        FZGX_MADD_EQ(dot_a, nz, az);
        dot_b = nx * bx;
        FZGX_MADD_EQ(dot_b, ny, by);
        FZGX_MADD_EQ(dot_b, nz, bz);
        ofs = -dot_point;
        side = (ofs + dot_a) * (ofs + dot_b);
    }
    if (side < -0.01f) {
        sign = -1;
    } else if (side > 0.01f) {
        sign = 1;
    } else {
        sign = 0;
    }
    dist = plane_dist(b, point, normal);
    lbl_8006DBAC(mtx);
    fn_8006E2B0( (const void *)(Vec3 *)(normal), (void *)(Vec3 *)(&nrm));
    if (unit_sign(lbl_8006D534( (E3C38Vec *)((Vec *)(Vec3 *)(&nrm)), (E3C38Vec *)((Vec *)(Vec3 *)(&up))))) {
        /* floor or ceiling */
        if (sign > 0) {
            return 0;
        }
        lbl_8006D5F0( (E3C38Vec *)((Vec *)(Vec3 *)(normal)), (E3C38Vec *)((Vec *)(Vec3 *)(hit)), -1.01f * dist);
        return 1;
    }
    fn_8006E250( (Vec *)(Vec3 *)(point), (Vec *)(Vec3 *)(&npt));
    if (sign >= 0) {
        if (dist > radius) {
            return 0;
        }
        d = -mathutil_vec_dot_prod(&nrm, &npt);
        reach = __fabs(d) * lbl_8006D0E8(xz_sq(&nrm));
        if (reach > radius) {
            return 0;
        }
        nrm.y = 0.0f;
        lbl_8006D668( (void *)((Vec *)(Vec3 *)(&nrm)));
        psvec_scale(&nrm, radius, out);
        if (d * (FZGX_FMULS_CAST(nrm.x, out->x) + FZGX_FMULS_CAST(nrm.z, out->z) - d) > 0.0f) {
            fn_1_DEDC4_flip(out);
        }
        lbl_8006E1C0( (void *)(Vec3 *)(out), (void *)(Vec3 *)(&pos));
        psvec_scale(normal, 0.0001f * plane_dist(&pos, point, normal), hit);
    } else {
        f32 cross_d;
        cross_d = -mathutil_vec_dot_prod(&nrm, &npt);
        reach = __fabs(cross_d) * lbl_8006D0E8(xz_sq(&nrm));
        nrm.y = 0.0f;
        lbl_8006D668( (void *)((Vec *)(Vec3 *)(&nrm)));
        psvec_scale(&nrm, radius, out);
        if (reach <= radius) {
            if (cross_d * (FZGX_FMULS_CAST(nrm.x, out->x) + FZGX_FMULS_CAST(nrm.z, out->z) - cross_d) <= 0.0f) {
                fn_1_DEDC4_flip(out);
            }
        } else {
            fn_1_DEDC4_flip(out);
        }
        lbl_8006E1C0( (void *)(Vec3 *)(out), (void *)(Vec3 *)(&pos));
        psvec_scale(normal, 0.0001f * plane_dist(&pos, point, normal), hit);
    }
    return 3;
}

#pragma opt_dead_assignments reset
#pragma opt_common_subs reset
/* fzgx:end fn_1_DEDC4 */

/* fzgx:begin fn_1_DF2A4 */
#include "mathutil_vec_dot_prod.h"
/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */

#ifdef __MWERKS__
extern const f32 lbl_1_rodata_6780[];
#else
/* the literal pool the views below run through is one object (phys_pool.h) */
extern const f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
#ifdef __MWERKS__

#endif


/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 174 disassembly lines (bg_for/fn_1_DF2A4.c) */
#pragma opt_propagation off

typedef Vec3 DF2A4Vec;
typedef struct DF2A4Mtx { f32 m[3][4]; } DF2A4Mtx;

static inline void vec_dot(DF2A4Vec *a, DF2A4Vec *b, f32 *dot) {
    f32 result;
    f32 ax;
    f32 bx;
    f32 by;
    f32 ay;
    ax = a->x;
    bx = b->x;
    by = b->y;
    ay = a->y;
    bx = ax * bx;
    FZGX_MADD_EQ(bx, ay, by);
    FZGX_MADD_EQ(bx, a->z, b->z);
    *dot = bx;
}

static inline void vec_dot_plane(DF2A4Vec *a, DF2A4Vec *b, f32 *dot) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    bx = b->x;
    ax = a->x;
    by = b->y;
    ay = a->y;
    bz = b->z;
    az = a->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    *dot = result;
}

static inline void plane_distance(DF2A4Vec *a, DF2A4Vec *b, DF2A4Vec *normal, f32 *dot) {
    DF2A4Vec d;
    psvec_sub(a, b, &d);
    vec_dot(&d, normal, dot);
}

static inline void plane_distance_second(DF2A4Vec *a, DF2A4Vec *b, DF2A4Vec *normal, DF2A4Vec *hit, const f32 *scale) {
    f32 dist;
    DF2A4Vec d;
    psvec_sub(a, b, &d);
    vec_dot_plane(&d, normal, &dist);
    lbl_8006D5F0( (E3C38Vec *)(Vec *)(normal), (E3C38Vec *)(Vec *)(hit), *scale * dist);
}


static inline void fn_1_DF2A4_bound(f32 radius, f32 height, f32 *bound) {
    f32 result = radius * radius;
    FZGX_MADD_EQ(result, height, height);
    *bound = result;
}
#define fn_1_DF2A4_operand(left, right) ((f32)((f32)(*(&(left))) * (f32)(right)))
static inline void fn_1_DF2A4_translation(DF2A4Vec *out) {
    f32 x = mathutilData->mtxA[0][3];
    f32 y = mathutilData->mtxA[1][3];
    f32 z = mathutilData->mtxA[2][3];
    psvec_set(out, z, y, x);
}
s16 fn_1_DF2A4(DF2A4Vec *pos, DF2A4Vec * __restrict prev, void *mtx, DF2A4Vec *point, DF2A4Vec *normal, DF2A4Vec *hit, DF2A4Vec *out, f32 radius, f32 height) { const u8 *pool = (const u8 *)lbl_1_rodata_6780;
    DF2A4Mtx mtxB;
    DF2A4Mtx mtxA;
    DF2A4Vec up;
    DF2A4Vec nrm;
    DF2A4Vec p68;
    DF2A4Vec p5c;
    DF2A4Vec off;
    DF2A4Vec lpos;
    DF2A4Vec lprev;
    DF2A4Vec rot;
    DF2A4Vec pt;
    f32 finalY, finalX;
    f32 dist;
    f32 boundSquared;
    f32 cosv;
    f32 firstY, firstX;
    f32 secondY, secondX;
    f32 dd;
    f32 side;
    s16 sign;
    s16 result;

    up = *(DF2A4Vec *)(pool + 0xC0);
    lbl_8006DBAC(mtx);
    {
    f32 dist;
    fn_1_DF2A4_bound(radius, height, &dist);
    plane_distance(prev, point, normal, &boundSquared);
    boundSquared *= boundSquared;
    if (boundSquared > dist) {
        fn_80008BEC(out, 0, 12);
        return 0;
    }
    }
    fn_8006E2B0( (const void *)(Vec3 *)(normal), (void *)(Vec3 *)(&nrm));
    cosv = lbl_8006D534( (E3C38Vec *)(Vec *)(&up), (E3C38Vec *)(Vec *)(&nrm));
    if (__fabs(cosv) < *(f64 *)(pool + 0x18)) {
        fn_80008BEC(out, 0, 12);
        lbl_8006D5F0( (E3C38Vec *)(Vec *)(normal), (E3C38Vec *)(Vec *)(&off), -radius);
        psvec_add(pos, &off, &p5c);
        psvec_add(prev, &off, &p68);
        {
        f32 px, py, pz;
        f32 nx, ny, nz;
        f32 sx, sy;
        f32 tx, ty;
        f32 dotPoint, dotPos, dotPrev;
        nx = normal->x;
        sx = p5c.x;
        tx = p68.x;
        ny = normal->y;
        sy = p5c.y;
        ty = p68.y;
        nz = normal->z;
        dotPoint = nx * point->x;
        FZGX_MADD_EQ(dotPoint, ny, point->y);
        FZGX_MADD_EQ(dotPoint, nz, point->z);
        dotPos = nx * sx;
        FZGX_MADD_EQ(dotPos, ny, sy);
        FZGX_MADD_EQ(dotPos, nz, p5c.z);
        dotPrev = nx * tx;
        FZGX_MADD_EQ(dotPrev, ny, ty);
        FZGX_MADD_EQ(dotPrev, nz, p68.z);
        dd = -dotPoint;
        side = (dd + dotPos) * (dd + dotPrev);
        }
        if (side < *(f32 *)(pool + 0x78)) {
            sign = -1;
        } else if (side > *(f32 *)(pool + 0x7C)) {
            sign = 1;
        } else {
            sign = 0;
        }
        if (sign > 0) {
            return 0;
        }
        plane_distance_second(&p68, point, normal, hit, (f32 *)(pool + 0xB8));
        fn_8006E250(&p68, out);
        return 2;
    }
    height = *(f32 *)(pool + 0x34) * height;
    fn_8006E250(point, &pt);
    fn_80008BEC(&rot, 0, 12);
    rot.y = height;
    if (cosv > *(f32 *)(pool + 0x20)) {
        mathutil_mtxA_rotate_x(-0x8000);
    }
    lbl_8006E0A4(&rot);
    lbl_8006DB74(&mtxB);
    psvec_set(&lpos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    lbl_8006DC34(&mtxA);
    lbl_8006D7DC(pos);
    lbl_8006DFC4(&mtxA);
    lbl_8006E0A4(&rot);
    psvec_set(&lprev, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    result = fn_1_DEDC4(&lprev, &lpos, &mtxB, point, normal, hit, out, radius);
    if (result != 0) {
        lbl_8006D758();
        if (cosv > *(f32 *)(pool + 0x20)) {
            mathutil_mtxA_rotate_x(-0x8000);
        }
        out->y = height;
        lbl_8006E0A4(out);
        fn_1_DF2A4_translation(out);
    }
    return result;
}
#undef fn_1_DF2A4_operand
#pragma opt_propagation reset
/* fzgx:end fn_1_DF2A4 */

/* fzgx:begin fn_1_DF6AC */
#include "mathutil_vec_dot_prod.h"
/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */

#ifdef __MWERKS__
extern const f32 lbl_1_rodata_6780[];
#else
/* the literal pool the views below run through is one object (phys_pool.h) */
extern const f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
#ifdef __MWERKS__

#endif

/* as in fn_1_DDF80 and fn_1_DE180, whose code this repeats: retail reloads each field at every use */
/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 100 disassembly lines (bg_for/fn_1_DF6AC.c) */
#pragma opt_common_subs off
/* keeps the sqrt results as named values, which retail holds in f20/f21 below the parameters */
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 114 disassembly lines (bg_for/fn_1_DF6AC.c) */
#pragma opt_dead_assignments off

static inline void fn_1_DF6AC_cross(Vec *a, Vec *b, Vec *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 fn_1_DF6AC_dot(Vec *a, Vec *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

/* as fn_1_DE180's fn_1_DF6AC_perp: retail sets up the normalise argument before the test */
static inline void fn_1_DF6AC_perp(const f32 *pool, Vec *a, Vec *b, Vec *out) {
    Vec *n = out;

    fn_1_DF6AC_cross(a, b, out);
    fn_1_DF6AC_cross(out, b, out);
    if (fn_1_DF6AC_dot(out, out) > pool[8]) {
        lbl_8006D668( (void *)(Vec *)(n));
    }
}

/* a helper of its own gives the -1.0 retail's register order (fn_1_DDF80) */
static inline void fn_1_DF6AC_flip(const f32 *pool, Vec *v) {
    psvec_scale(v, pool[0], v);
}

/* fn_1_DDF80's body; retail inlines it twice, which needs a larger inline size limit */
/* WARNING: compiler-diff device, not original code: inline_max_size(4096); removal changes 365 disassembly lines (bg_for/fn_1_DF6AC.c) */
#pragma inline_max_size(4096)
static inline void fn_1_DF6AC_split(const f32 *pool, Vec *a, Vec *b, Vec *along, Vec *side, f32 along_scale, f32 side_scale) {
    Vec pos;
    f32 c;
    f32 s;

    c = lbl_8006D534( (E3C38Vec *)(Vec *)(a), (E3C38Vec *)(Vec *)(b));
    s = lbl_8006D0B4(pool[10] - FZGX_FMULS_CAST(c, c));
    fn_80008BA8(along, b, sizeof(Vec));
    lbl_8006D5F0( (E3C38Vec *)(Vec *)(along), (E3C38Vec *)(Vec *)(along), along_scale * c);
    fn_80008BA8(&pos, a, sizeof(Vec));
    fn_1_DF6AC_perp(pool, &pos, b, side);
    if (!(fn_1_DF6AC_dot(&pos, side) > pool[8])) {
        fn_1_DF6AC_flip(pool, side);
    }
    psvec_scale(side, side_scale * s, side);
}

void fn_1_DF6AC(Vec *a, Vec *b, Vec *c, Vec *out_b, Vec *out_c, f32 scale_b, f32 scale_c, f32 k0, f32 k1, f32 k2, f32 unused) { const f32 *const pool = lbl_1_rodata_6780;
    Vec along_b;
    Vec along_c;
    Vec side_b;
    Vec side_c;
    Vec dir;
    f32 len_b;
    f32 len_c;
    f32 u; /* declared before t: retail keeps u in f27 above t in f26 */
    f32 t;
    f32 weight;
    Vec *src;

    fn_1_DF6AC_split(pool, b, a, &along_b, &side_b, scale_b, scale_b);
    fn_1_DF6AC_split(pool, c, a, &along_c, &side_c, scale_c, scale_c);
    len_b = lbl_8006D0B4(fn_1_DF6AC_dot(&along_b, &along_b));
    len_c = lbl_8006D0B4(fn_1_DF6AC_dot(&along_c, &along_c));
    /* the (f32) casts keep each product a separate fmuls, as retail has no fmadds here */
    weight = pool[10] + k2;
    t = (FZGX_FMULS_CAST(len_b, (weight * k0)) + FZGX_FMULS_CAST(len_c, (k1 - FZGX_FMULS_CAST(k0, k2)))) / (k0 + k1);
    u = t + FZGX_FMULS_CAST(-k2, (len_b - len_c));
    src = &along_b;
    if (fn_1_DF6AC_dot(src, src) != pool[8]) {
        fn_80008BA8(&dir, src, sizeof(Vec));
    } else {
        src = &along_c;
        if (fn_1_DF6AC_dot(src, src) != pool[8]) {
            fn_80008BA8(&dir, src, sizeof(Vec));
        } else {
            fn_80008BEC(out_b, 0, sizeof(Vec));
            fn_80008BEC(out_c, 0, sizeof(Vec));
            return;
        }
    }
    lbl_8006D668( (void *)(Vec *)(&dir));
    psvec_scale(&dir, u, &along_b);
    psvec_scale(&dir, t, &along_c);
    psvec_add(&along_b, &side_b, out_b);
    psvec_add(&along_c, &side_c, out_c);
}

#pragma inline_max_size reset
#pragma opt_dead_assignments reset
#pragma opt_common_subs reset
/* fzgx:end fn_1_DF6AC */

/* fzgx:begin fn_1_DFBBC */
#include "mathutil_vec_dot_prod.h"
/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */


CHECK_OFFSET_FIXED(E1408Object, mask140, 0x140);
PHYS_HIT_CHECK(E1408Object, other);


#ifdef __MWERKS__

#else
/* the literal pool the views below run through is one object (phys_pool.h) */

#endif

#ifdef __MWERKS__

#endif

/* bg_for.c's literal pool up to 1.0f at 0x28, so -1.0f, 0.0f and 1.0f land at retail's offsets */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_prime1(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = -1.0f;
    s = 0.9999998807907104f;
    s = 1.0000001192092896f;
    s = -1.0000001192092896f;
    s = -0.9999998807907104f;
}
static const u32 fn_1_DFBBC__fzgx_pool_table2[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_DFBBC__fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.1920928955078125e-07;
    s = 0.0f;
    s = 5.0f;
    s = 1.0f;
}
static const u32 fn_1_DFBBC__fzgx_pool_table4[1] = {0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_DFBBC__fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 0.5f;
    s = 10.0f;
    s = 182.04444885253906f;
    d = 4503599627370496.0;
    s = -0.0027222223579883575f;
}
static const u32 fn_1_DFBBC__fzgx_pool_table6[9] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_DFBBC__fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.58738019107841e-05f;
    s = 1.5f;
    s = -1.1920928955078125e-07f;
    s = 1.1920928955078125e-07f;
    d = 4503601774854144.0;
    s = 60.0f;
    s = 1000000.0f;
    s = 250000.0f;
    s = 20.0f;
}
static const u32 fn_1_DFBBC__fzgx_pool_table8[6] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_DFBBC__fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.009999999776482582f;
    s = 0.009999999776482582f;
    s = -1.0099999904632568f;
    s = 9.999999747378752e-05f;
}
static const u32 fn_1_DFBBC__fzgx_pool_table10[3] = {0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_DFBBC__fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.9900000095367432f;
    s = 2.0f;
    s = -0.0f;
    d = 216.0;
    d = 3.1415927410125732;
    d = 4.0;
    d = 60.0;
    s = 1.0099999904632568f;
    s = 0.05000000074505806f;
    s = 1.0010000467300415f;
    s = 0.8999999761581421f;
    s = 3.0f;
}
static const u32 fn_1_DFBBC__fzgx_pool_table12[1] = {0x3FE00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_DFBBC__fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_1_DFBBC__fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

/* local view of one physics object */
CHECK_OFFSET_FIXED(DFBBCObj, hit_mask, 0x148);
PHYS_HIT_VEL_CHECK(DFBBCObj, hit_vel);
PHYS_HIT_CHECK(DFBBCObj, hit_car);

/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 64 disassembly lines (bg_for/fn_1_DFBBC.c) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 70 disassembly lines (bg_for/fn_1_DFBBC.c) */
#pragma opt_dead_assignments off

static inline void cross(Vec *a, Vec *b, Vec *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 dot(Vec *a, Vec *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

static inline void perp(Vec *a, Vec *b, Vec *out) {
    Vec *n = out;

    cross(a, b, out);
    cross(out, b, out);
    if (dot(out, out) > 0.0f) {
        lbl_8006D668( (void *)(Vec *)(n));
    }
}

static inline void flip(Vec *v) {
    psvec_scale(v, -1.0f, v);
}

/* WARNING: compiler-diff device, not original code: inline_max_size(4096); removal changes 380 disassembly lines (bg_for/fn_1_DFBBC.c) */
#pragma inline_max_size(4096)
static inline void split(Vec *a, Vec *b, Vec *along, Vec *side, f32 along_scale, f32 side_scale) {
    Vec pos;
    f32 c;
    f32 s;

    c = lbl_8006D534( (E3C38Vec *)(Vec *)(a), (E3C38Vec *)(Vec *)(b));
    s = lbl_8006D0B4(1.0f - FZGX_FMULS_CAST(c, c));
    fn_80008BA8(along, b, sizeof(Vec));
    lbl_8006D5F0( (E3C38Vec *)(Vec *)(along), (E3C38Vec *)(Vec *)(along), along_scale * c);
    fn_80008BA8(&pos, a, sizeof(Vec));
    perp(&pos, b, side);
    if (!(dot(&pos, side) > 0.0f)) {
        flip(side);
    }
    psvec_scale(side, side_scale * s, side);
}

static inline f32 sqmag(Vec *v) {
    f32 r;
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    r = x * x;
    FZGX_MADD_EQ(r, y, y);
    FZGX_MADD_EQ(r, z, z);
    return r;
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

static inline BOOL sweep(Vec *start, Vec *move, f32 radius, f32 *t) {
    f32 a;
    f32 b;
    f32 c;
    f32 disc;

    a = sqmag(move);
    if (a < 1.1920928955078125e-07f) {
        return FALSE;
    }
    c = sqmag(start) - FZGX_FMULS_CAST(radius, radius);
    b = dot(start, move);
    disc = FZGX_FMULS_CAST(b, b) - FZGX_FMULS_CAST(a, c);
    if (disc < 0.0f) {
        return FALSE;
    }
    if (c <= 0.0f) {
        *t = 0.0f;
        return TRUE;
    }
    if (c + (b + (a + b)) > 0.0f) {
        if (b >= 0.0f) {
            return FALSE;
        }
        if (-b >= a) {
            return FALSE;
        }
    }
    *t = -(b + lbl_8006D0B4(disc)) / a;
    return TRUE;
}

/* to = from + dir * dist */
static inline void place(Vec *dir, Vec *from, Vec *to, f32 dist) {
    Vec ofs;
    lbl_8006D5F0( (E3C38Vec *)(Vec *)(dir), (E3C38Vec *)(Vec *)(&ofs), dist);
    psvec_add(from, &ofs, to);
}

/* moves a by dir * dist and b the opposite way */
static inline void separate(Vec *dir, Vec *a, Vec *b, f32 dist, f32 *back) {
    Vec ofs;
    lbl_8006D5F0( (E3C38Vec *)(Vec *)(dir), (E3C38Vec *)(Vec *)(&ofs), dist);
    psvec_add(a, &ofs, a);
    *back = -1.0f;
    psvec_scale(&ofs, *back, &ofs);
    psvec_add(b, &ofs, b);
}

/* Whether `me` may push `other` out of the way (the rule of bg_for.c's E1408_pushes). */
static inline void DFBBC_pushes(u64 me, u64 other, u32 *fixed) {
    if (((me & 0x80000) && !(other & 0x80000)) || (!(me & 0x40000) && (other & 0x40000))) {
        *fixed = 1;
    }
}

static inline void push_apart(DFBBCCar *car, DFBBCObj *obj, Vec *d, Vec *obj_hit, Vec *car_hit, f32 radius) {
    f32 neg;
    u32 car_side;

    if ((obj->flags & 0x40000) != 0) {
        car_side = ((u32)obj->flags & 0x80000ULL) == 0 || ((u32)obj->flags & 0x40000ULL) != 0;
        if (car_side == 1) {
            place(d, &obj->pos, &car->pos, 1.5f * radius);
        } else {
            separate(d, &obj->pos, &car->pos, -(0.01f * radius), &neg);
        }
        fn_80008BA8(d, d, sizeof(Vec));
    } else if ((obj->flags & 0x80000) != 0) {
        car_side = ((u32)obj->flags & 0x80000ULL) != 0 || ((u32)obj->flags & 0x40000ULL) == 0;
        if (car_side == 1) {
            place(d, &car->pos, &obj->pos, -(1.5f * radius));
        } else {
            separate(d, &obj->pos, &car->pos, -(0.01f * radius), &neg);
        }
        psvec_sub(&car->pos, &obj->pos, d);
    } else {
        fn_80008BA8(&obj->pos, obj_hit, sizeof(Vec));
        fn_80008BA8(&car->pos, car_hit, sizeof(Vec));
        {
            u64 lo3;
            u32 obj_fixed;
            u32 car_fixed;

            obj_fixed = 0;
            car_fixed = 0;
            lo3 = (u32)obj->flags;
            DFBBC_pushes(lo3, 0, &obj_fixed);
            DFBBC_pushes(0, lo3, &car_fixed);
            if (car_fixed == 1) {
                place(d, &obj->pos, &car->pos, 1.5f * radius);
            } else if (obj_fixed == 1) {
                place(d, &car->pos, &obj->pos, -(1.5f * radius));
            } else {
                separate(d, &obj->pos, &car->pos, -(0.01f * radius), &neg);
            }
        }
    }
}

static inline void push_out(DFBBCCar *car, DFBBCObj *obj, Vec *d, Vec *obj_hit, Vec *car_hit, f32 radius) {
    if ((obj->flags & 0x400) == 0) {
        push_apart(car, obj, d, obj_hit, car_hit, radius);
    }
}

s32 fn_1_DFBBC(DFBBCCar *car, DFBBCObj *obj) {
    Vec out;
    Vec d;
    Vec car_hit;
    Vec obj_hit;
    Vec push;
    Vec along;
    Vec side;
    Vec rel_vel;
    Vec local;
    Vec move;
    Vec start;
    f32 t;
    f32 side_len;
    f32 len;
    f32 radius;
    f32 mass;
    f32 spin;
    s32 boost;
    u64 flags;
    u64 lo;

    mass = car->mass;
    flags = obj->flags;
    if ((flags & 0x10) != 0) {
        return 0;
    }
    if ((flags & 0x4000000) == 0) {
        s32 lap = obj->lap;
        if (*car->lap_info->lap > lap + 1 || *car->lap_info->lap < lap - 1) {
            return 0;
        }
    }
    boost = 0;
    if ((car->flags & 8) && (flags & 0x400) != 0) {
        boost = 1;
    }
    radius = FZGX_FMULS_CAST(0.99f * obj->unk_84, obj->unk_F4) + FZGX_FMULS_CAST(2.0f, (boost ? 2.0f : 1.0f));

    psvec_sub(&obj->prev_pos, &car->prev_pos, &start);
    psvec_sub(&obj->pos, &car->pos, &move);
    psvec_sub(&move, &start, &move);
    if (!sweep(&start, &move, radius, &t)) {
        return 0;
    }
    t = CLAMP(t, -0.0f, 1.0f);
    lbl_8006D5A4(&obj->prev_pos, &obj->pos, &obj_hit, t);
    lbl_8006D5A4(&car->prev_pos, &car->pos, &car_hit, t);
    psvec_sub(&car_hit, &obj_hit, &d);
    split(&d, &car->up, &along, &side, radius, radius);
    len = lbl_8006D0B4(dot(&along, &along));
    side_len = lbl_8006D0B4(dot(&side, &side));
    psvec_scale(&side, (len + side_len) / side_len, &push);

    push_out(car, obj, &d, &obj_hit, &car_hit, radius);

    obj->flags |= 0x80000000;
    obj->hit_car = car;
    obj->hit_mask |= 1 << car->index;
    if ((obj->flags & 0x400) != 0) {
        if ((car->flags & 0x200) == 0) {
            obj->flags |= 0x800000003ULL;
        }
        return 1;
    }
    if ((obj->flags & 0x10000000000ULL) != 0) {
        obj->hit_frame = lbl_801A66A0;
    } else {
        obj->flags &= ~0x100000000ULL;
    }
    switch (obj->kind) {
    case 0:
        fn_1_A2D84(0xA9093200);
        break;
    case 3:
        if (car->flags & 0x200) {
            fn_1_A3BD8(1, 0xA9090400);
        } else {
            fn_1_A3BD8(0, 0xA9090400);
        }
        break;
    case 2:
        if (car->flags & 0x200) {
            fn_1_A3BD8(1, 0xA9093100);
        } else {
            fn_1_A3BD8(0, 0xA9093100);
        }
        break;
    }
    if ((obj->flags & 0x800000) != 0) {
        return 0;
    }
    if ((obj->flags & 0x4000000000ULL) != 0) {
        fn_1_DF6AC(&push, &obj->vel, &car->vel, &obj->vel, &out, obj->vel_scale, car->speed / 216.0, obj->mass,
                   mass, 1.0f, 0.0f);
    } else {
        fn_1_DF6AC(&d, &obj->vel, &car->vel, &obj->vel, &out, obj->vel_scale, car->speed / 216.0, obj->mass,
                   mass, 1.0f, 0.0f);
    }
    if ((obj->flags & 0x200) != 0) {
        if ((obj->flags & 0x8000000000ULL) != 0) {
            psvec_scale(&car->vel, 1.0f / mass, &rel_vel);
            psvec_sub(&rel_vel, &out, &rel_vel);
            fn_1_24F10(car, 5.0f * lbl_8006D0B4(sqmag(&rel_vel)));
        }
        psvec_scale(&out, mass, &car->vel);
        obj->flags |= 0x40000000000ULL;
        fn_80008BA8(&obj->hit_vel, &car->vel, sizeof(Vec));
    } else {
        spin = 3.1415927410125732 * (4.0 * (car->speed / 216.0)) / 60.0;
        lbl_8006DBAC(car->mtx);
        fn_8006E250(&obj->pos, &local);
        {
            f32 x = local.x;
            spin *= CLAMP(x, -1.0f, 1.0f);
        }
        obj->spin = spin;
    }
    return 1;
}

#pragma opt_common_subs reset
#pragma opt_dead_assignments reset
#pragma inline_max_size reset
#undef CLAMP
/* fzgx:end fn_1_DFBBC */

/* fzgx:begin fn_1_E07B8 */
#include "mathutil_vec_dot_prod.h"
/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */



#ifdef __MWERKS__
extern const f32 lbl_1_rodata_6780[];
#else
/* the literal pool the views below run through is one object (phys_pool.h) */
extern const f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
#ifdef __MWERKS__

#endif





/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 30 disassembly lines (bg_for/fn_1_E07B8.c) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 122 disassembly lines (bg_for/fn_1_E07B8.c) */
#pragma opt_propagation off

static inline void fn_1_E07B8_cross(Vec *a, Vec *b, Vec *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 fn_1_E07B8_dot(Vec *a, Vec *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

static inline void fn_1_E07B8_perp(const f32 *pool, Vec *a, Vec *b, Vec *out) {
    Vec *n = out;
    fn_1_E07B8_cross(a, b, out);
    fn_1_E07B8_cross(out, b, out);
    if (fn_1_E07B8_dot(out, out) > pool[8]) {
        lbl_8006D668( (void *)(Vec *)(n));
    }
}

static inline BOOL clamp(const f32 *pool, Vec *v, f32 r) {
    Vec *p;
    if (r < pool[8]) {
        return FALSE;
    }
    p = v;
    if (fn_1_E07B8_dot(v, v) <= r * r) {
        fn_80008BEC(p, 0, sizeof(Vec));
        return TRUE;
    }
    return FALSE;
}

/* a helper of its own for the -1.0 fn_1_E07B8_flip, as in fn_1_DDF80 / fn_1_DF6AC */
static inline void fn_1_E07B8_flip(const f32 *pool, Vec *v) {
    psvec_scale(v, pool[0], v);
}

static inline void fn_1_E07B8_split(const f32 *pool, Vec *a, Vec *b, Vec *along, Vec *side, f32 along_scale, f32 side_scale, f32 c, f32 s) {
    Vec pos;

    fn_80008BA8(along, b, sizeof(Vec));
    lbl_8006D5F0( (E3C38Vec *)(Vec *)(along), (E3C38Vec *)(Vec *)(along), along_scale * c);
    fn_80008BA8(&pos, a, sizeof(Vec));
    fn_1_E07B8_perp(pool, &pos, b, side);
    if (!(fn_1_E07B8_dot(&pos, side) > pool[8])) {
        fn_1_E07B8_flip(pool, side);
    }
    psvec_scale(side, side_scale * s, side);
}

/* fn_1_DE180's body, which retail inlines here three times; fn_1_E07B8_split is fn_1_DDF80's body (as in fn_1_DF6AC)
 * taking the precomputed fn_1_E07B8_dot and sqrt */
/* WARNING: compiler-diff device, not original code: inline_max_size(4096); removal changes 363 disassembly lines (bg_for/fn_1_E07B8.c) */
#pragma inline_max_size(4096)
static inline void slide(const f32 *pool, fn_1_E07B8_Obj *obj, Vec *dir, f32 radius) {
    Vec push;
    Vec side;
    f32 s;
    f32 k;
    f32 dist;

    if ((obj->flags & 0x8000) != 0) {
        return;
    }
    dist = lbl_8006D534( (E3C38Vec *)(Vec *)(&obj->pos), (E3C38Vec *)(Vec *)(dir));
    if (dist > pool[8]) {
        return;
    }
    s = lbl_8006D0B4(pool[10] - FZGX_FMULS_CAST(dist, dist));
    k = obj->unk_50;
    fn_1_E07B8_split(pool, &obj->pos, dir, &push, &side, k * -obj->unk_18, k, dist, s);
    if (clamp(pool, &push, radius) == TRUE) {
        obj->flags |= 0x8000;
        if ((obj->flags & 0x8000000) == 0) {
            obj->flags |= 0x100000000ULL;
        }
    }
    psvec_add(&push, &side, &obj->pos);
    psvec_scale(&obj->vel, pool[10] - obj->unk_20, &obj->vel);
}

s32 fn_1_E07B8(fn_1_E07B8_Obj *obj) {
    const f32 *const pool = lbl_1_rodata_6780;
    Vec cur;
    Vec prev;
    Vec ofs;
    HitPoint hit;
    Vec push;
    f32 info;
    f32 t;
    f32 sc;
    f32 scale;
    ColiArea *p;
    s32 ret;
    s16 r;
    u32 now;
    u32 dt;

    ret = 0;
    if ((obj->flags & 0x20) != 0) {
        return 0;
    }
    scale = pool[62] * obj->unk_84;
    sc = scale * obj->unk_F8;
    fn_80008BA8(&cur, &obj->unk_54, sizeof(Vec));
    fn_80008BA8(&prev, &obj->unk_60, sizeof(Vec));
    fn_80008BA8(&ofs, &obj->unk_128, sizeof(Vec));
    psvec_scale(&ofs, -sc, &ofs);
    psvec_add(&cur, &ofs, &cur);
    psvec_add(&prev, &ofs, &prev);
    p = COLI_AREA(fn_1_14F04());
    obj->unk_100 = fn_1_20A5C( (Vec3 *)(Vec *)(&cur), &info);
    obj->unk_104 = obj->unk_108 = obj->unk_10C = obj->unk_100;
    switch (obj->mode) {
    case 1:
        if (obj->unk_100 >= 0 &&
            fn_1_15578(&cur, &prev, &t, &hit, 1, &obj->unk_100,
                       COLI_HDR->models[obj->unk_100].count, 0, 0, NULL) != 0) {
            fn_80008BA8(&obj->unk_11C, &hit, sizeof(Vec));
            lbl_8006D668( (void *)(Vec *)(&obj->unk_11C));
            if ((obj->flags & 0x10000) != 0) {
                fn_80008BA8(&obj->unk_128, &obj->unk_11C, sizeof(Vec));
            }
            lbl_8006D5A4( (Vec3 *)(Vec *)(&prev), (Vec3 *)(Vec *)(&cur), (Vec3 *)(Vec *)(&obj->unk_110), t);
        }
        r = fn_1_DF2A4( (E5CC4Vec *)(Vec *)(&obj->unk_60), (E5CC4Vec *)(Vec *)(&obj->unk_54), &obj->unk_C4, (E5CC4Vec *)(Vec *)(&obj->unk_110), (E5CC4Vec *)(Vec *)(&obj->unk_11C), (E5CC4Vec *)(Vec *)(&push), (E5CC4Vec *)(Vec *)(&obj->unk_88),
                       obj->unk_1A0 * obj->unk_F4, obj->unk_1A4 * obj->unk_F8);
        if (r != 0) {
            ret = 1;
            obj->flags |= 0x40000000;
            if (r != 3) {
                obj->flags |= 0x8000000;
            }
            psvec_add(&obj->unk_54, &push, &obj->unk_54);
            slide(pool, obj, &obj->unk_11C, pool[63] * obj->unk_18);
        }
        break;
    case 0:
    default:
        if (obj->unk_100 >= 0 &&
            fn_1_15578(&cur, &prev, &t, &hit, 5, &obj->unk_100,
                       COLI_HDR->models[obj->unk_100].count, 0, 0, NULL) != 0) {
            if ((p->hits[3].flags & 4) != 0) {
                slide(pool, obj, (Vec *)&hit, pool[63] * obj->unk_18);
            }
            ret = 1;
            obj->flags |= 0x40000000;
            fn_80008BA8(&obj->unk_11C, &hit, sizeof(Vec));
            if ((obj->flags & 0x10000) != 0) {
                fn_80008BA8(&obj->unk_128, &obj->unk_11C, sizeof(Vec));
            }
            psvec_scale(&ofs, pool[64], &ofs);
            psvec_sub(&cur, &ofs, &cur);
            fn_80008BA8(&obj->unk_54, &cur, sizeof(Vec));
            slide(pool, obj, &obj->unk_11C, pool[63] * obj->unk_18);
        }
        break;
    }
    if ((obj->flags |= 0x10000000000ULL) != 0 && obj->unk_C0 != -1 && ret != 0) {
        now = lbl_801A66A0;
        dt = now - obj->unk_C0;
        if (dt < 360) {
            if (dt < 120) {
                obj->unk_C0 = now - (obj->unk_BC - 30);
            } else {
                obj->unk_C0 = now - (obj->unk_BC - 120);
            }
        }
    }
    /* Retail tests ret here (an unused cmpwi r30,0 before the return): the
     * original source had a final test of ret whose two paths compile to the
     * same code. */
    if (ret) {
        return ret;
    }
    return ret;
}

#pragma inline_max_size reset
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* fzgx:end fn_1_E07B8 */

/* fzgx:begin fn_1_E1408 */
typedef struct {
    f32 unk_0;
    u8 pad4[0x1c];
    f32 unk_20;
    u8 pad24[0x10];
    f32 unk_34;
    u8 pad38[0x3c];
    f32 unk_74;
    u8 pad78[0x4];
    f32 unk_7C;
    u8 pad80[0x34];
    f32 unk_B4;
    u8 padB8[0x14];
    f32 unk_CC;
} E1408Pool;


/* Earliest time t at which two moving spheres of combined radius r touch. */
/* WARNING: compiler-diff device, not original code: opt_lifetimes off; removal changes 38 disassembly lines (bg_for/fn_1_E1408.c) */
#pragma opt_lifetimes off
static inline s32 E1408_sweep(const E1408Pool *pool, E1408Vec *dp, E1408Vec *dv, f32 r, f32 *t) {
    f32 B;
    f32 A;
    f32 C;
    f32 length;
    f32 u;
    f32 zero;
    f32 disc;
    f32 y = dp->y;
    f32 x = dp->x;
    f32 z = dp->z;

    A = x * x;
    FZGX_MADD_EQ(A, y, y);
    FZGX_MADD_EQ(A, z, z);
    if (A < pool->unk_7C) {
        return 0;
    }

    {
        f32 v = dv->y;
        f32 w = dv->z;
        /* WARNING: compiler-diff device, not original code: volatile first load; a plain dv->x changes 12 disassembly lines */
        u = *(volatile f32 *)&dv->x;  /* fzgx-allow: S2 volatile view keeps the verified load order */
        length = u * u;
        FZGX_MADD_EQ(length, v, v);
        FZGX_MADD_EQ(length, w, w);
        B = u * x;
        FZGX_MADD_EQ(B, v, y);
        FZGX_MADD_EQ(B, w, z);
        C = length - FZGX_FMULS_CAST(r, r);
    }
    zero = pool->unk_20;
    disc = FZGX_FMULS_CAST(B, B) - FZGX_FMULS_CAST(A, C);
    if (disc < zero) {
        return 0;
    }
    if (C <= zero) {
        *t = zero;
        return 1;
    }
    if (C + (B + (A + B)) > zero) {
        if (B >= zero) {
            return 0;
        }
        if (-B >= A) {
            return 0;
        }
    }
    *t = -(B + lbl_8006D0B4(disc)) / A;
    return 1;
}

/* Whether `me` may push `other` out of the way. */

static inline u64 E1408_flags(u32 pb, u32 pa, u32 fb, u64 fa) {
    fa = (u32)fa;
    if (((fa & 0x80000) != 0 && ((u64)fb & 0x80000) == 0) || ((fa & 0x40000) == 0 && ((u64)fb & 0x40000) != 0)) {
        pa = 1;
    }
    if ((((u64)fb & 0x80000) != 0 && (fa & 0x80000) == 0) || (((u64)fb & 0x40000) == 0 && (fa & 0x40000) != 0)) {
        pb = 1;
    }
    return pb | ((u64)pa << 32);
}

static inline f32 fn_1_E1408_read_pointer(E1408Object * owner) { return owner->fieldF4; }
static inline void E1408_separate(E1408Vec *a, E1408Vec *b, E1408Vec *delta, f32 scale) {
    psvec_add(a, delta, a);
    psvec_scale(delta, scale, delta);
    psvec_add(b, delta, b);
}
s32 fn_1_E1408(E1408Object *a, E1408Object *b) {
    E1408Vec n;
    E1408Vec dp;
    E1408Vec dv;
    E1408Vec t20;
    E1408Vec t14;
    E1408Vec t8;
    const E1408Pool *pool;
    u32 pushA;
    u32 pushB;
    f32 r;
    f32 t;
    u64 fa;
    u64 fb;

    pool = (const E1408Pool *)lbl_1_rodata_6780;
    if ((a->f138.flags & 0x40) != 0 || (b->f138.flags & 0x40) != 0) {
        return 0;
    }
    if ((a->mask140 & b->mask140) == 0) {
        return 0;
    }

    psvec_sub(&a->vel, &b->vel, &dv);
    psvec_sub(&a->pos, &b->pos, &dp);
    psvec_sub(&dp, &dv, &dp);
    r = FZGX_FMULS_CAST(pool->unk_CC * a->field84, fn_1_E1408_read_pointer(a)) + FZGX_FMULS_CAST(pool->unk_CC * b->field84, fn_1_E1408_read_pointer(b));
    if (E1408_sweep(pool, &dp, &dv, r, &t) == 0) {
        return 0;
    }

    lbl_8006D5A4( (Vec3 *)(void *)(&a->vel), (Vec3 *)(void *)(&a->pos), (Vec3 *)(void *)(&a->pos), t);
    lbl_8006D5A4( (Vec3 *)(void *)(&b->vel), (Vec3 *)(void *)(&b->pos), (Vec3 *)(void *)(&b->pos), t);
    psvec_sub(&b->pos, &a->pos, &n);

    fa = E1408_flags(0, 0, (u32)b->f138.flags, (u64)(u32)a->f138.flags);
    pushA = (u32)(fa >> 32);
    pushB = (u32)fa;

    if (pushB == 1) {
        lbl_8006D5F0( (E3C38Vec *)((Vec *)(&n)), (E3C38Vec *)((Vec *)(&t20)), pool->unk_74 * r);
        psvec_add(&a->pos, &t20, &b->pos);
    } else if (pushA == 1) {
        lbl_8006D5F0( (E3C38Vec *)((Vec *)(&n)), (E3C38Vec *)((Vec *)(&t14)), -(pool->unk_74 * r));
        psvec_add(&b->pos, &t14, &a->pos);
    } else {
        lbl_8006D5F0( (E3C38Vec *)((Vec *)(&n)), (E3C38Vec *)((Vec *)(&t8)), -(pool->unk_B4 * r));
        E1408_separate(&a->pos, &b->pos, &t8, pool->unk_0);
    }

    if ((a->f138.flags & 0x800000) != 0 || (b->f138.flags & 0x800000) != 0) {
        return 0;
    }
    fn_1_DF6AC( (Vec *)(void *)(&n), (Vec *)(void *)(&a->field44), (Vec *)(void *)(&b->field44), (Vec *)(void *)(&a->field44), (Vec *)(void *)(&b->field44), a->field50, b->field50, a->field1C,
               b->field1C, pool->unk_34 * (a->field18 + b->field18), pool->unk_20);
    a->f138.flags |= 0x20000000;
    b->f138.flags |= 0x20000000;
    a->other = b;
    b->other = a;
    return 1;
}
/* fzgx:end fn_1_E1408 */

/* fzgx:begin fn_1_E1934 */
struct E1408Object;


void fn_1_E1934(Fn1E1934Object *obj, Fn1E1934Object *base, s16 limit) {
    s16 index;

    if ((obj->field138 & 0x40) != 0) {
        return;
    }

    if (obj->fieldA != base->fieldA) {
        index = 0;
    } else {
        index = obj->field8 + 1;
    }

    while (index < limit) {
        fn_1_E1408( (E1408Object *)((struct E1408Object *)obj), (E1408Object *)((struct E1408Object *)&base[index]));
        index++;
    }
}
/* fzgx:end fn_1_E1934 */

/* fzgx:begin fn_1_E1A00 */
#include "mathutil_vec_dot_prod.h"
/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */

#ifdef __MWERKS__
extern const f32 lbl_1_rodata_6780[];
#else
/* the literal pool the views below run through is one object (phys_pool.h) */
extern const f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif

#ifdef __MWERKS__

#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -1.0f;
    s = 0.9999998807907104f;
    s = 1.0000001192092896f;
    s = -1.0000001192092896f;
    s = -0.9999998807907104f;
    s = 0.0f;
    d = 1.1920928955078125e-07;
}
static const u32 fn_1_E1A00__fzgx_pool_table2[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_E1A00__fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.0f;
    s = 1.0f;
}
static const u32 fn_1_E1A00__fzgx_pool_table4[1] = {0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_E1A00__fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 0.5f;
    s = 10.0f;
    s = 182.04444885253906f;
    d = 4503599627370496.0;
    s = -0.0027222223579883575f;
}
static const u32 fn_1_E1A00__fzgx_pool_table6[9] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_E1A00__fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.58738019107841e-05f;
    s = 1.5f;
    s = -1.1920928955078125e-07f;
    s = 1.1920928955078125e-07f;
    d = 4503601774854144.0;
    s = 60.0f;
    s = 1000000.0f;
    s = 250000.0f;
    s = 20.0f;
}
static const u32 fn_1_E1A00__fzgx_pool_table8[6] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_E1A00__fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.009999999776482582f;
    s = 0.009999999776482582f;
    s = -1.0099999904632568f;
    s = 9.999999747378752e-05f;
}
static const u32 fn_1_E1A00__fzgx_pool_table10[3] = {0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_E1A00__fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.9900000095367432f;
    s = 2.0f;
    s = -0.0f;
    d = 216.0;
    d = 3.1415927410125732;
    d = 4.0;
    d = 60.0;
    s = 1.0099999904632568f;
    s = 0.05000000074505806f;
    s = 1.0010000467300415f;
    s = 0.8999999761581421f;
    s = 3.0f;
}
static const u32 fn_1_E1A00__fzgx_pool_table12[1] = {0x3FE00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E1A00__fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_1_E1A00__fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"


void fn_1_E1A00(Fn1E1A00Object *obj, u8 *str) {
    const f32 * pool;
    pool = lbl_1_rodata_6780;

    while (*str != 0) {
        switch (*str) {
        case 0x65:
            fn_1_E5970(obj, (0.899999976f));
            break;
        case 0x6D:
            fn_1_E5978(obj, (1.0f));
            break;
        case 0x75:
            fn_1_E5980(obj, (0.5f));
            break;
        case 0x6B:
            fn_1_E5AD8(obj, (1.0f));
            break;
        case 0x46:
            fn_1_E5A0C(obj, 0);
            break;
        case 0x61:
            fn_1_E5A50(obj, 0);
            break;
        case 0x76:
            fn_1_E57FC(obj, 0);
            break;
        case 0x70:
            fn_1_E5988(obj, 0);
            if ((obj->field138 & 0x800) == 0 && (obj->field138 & 3) == 0) {
                f32 ten = (10.0f);

                obj->field58 = ten;
                obj->field5C = ten * obj->field8;
                obj->field54 = (3.0f) * obj->fieldA;
                fn_80008BA8(&obj->pad60[0], &obj->field54, 12);
            }
            break;
        case 0x77:
            fn_1_E5A94(obj, 0);
            break;
        case 0x72:
            fn_1_E5840(obj, 0);
            break;
        case 0x6E:
            fn_1_E58CC(obj, 0);
            break;
        case 0x66:
            obj->field138 = 0;
            break;
        case 0x73:
            fn_1_E5884(obj, 0);
            break;
        case 0x74:
            fn_1_E57F4(obj, (1.0f));
            break;
        case 0x54:
            obj->field154 = 0;
            obj->field158 = 0;
            obj->field15C = 0;
            break;
        }
        str++;
    }
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_E1A00 */

/* fzgx:begin fn_1_E1C10 */
#ifndef FZGX_POOL_6780_DECLARED
#ifdef __MWERKS__
extern f32 lbl_1_rodata_6780[236];
#else
extern f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
#endif
typedef struct {
    u8 pad_0[0x8];
    s16 unk_8;
    s16 unk_A;
    u8 pad_C[0x19C];
} Elem1A8;

typedef struct {
    uptr unk_0;
    s16 unk_4;
    u8 pad_6[0x2];
    uptr unk_8;
    s16 unk_C;
    u8 pad_E[0x2];
    uptr unk_10;
    s16 unk_14;
    u8 pad_16[0x2];
    uptr unk_18;
    s16 unk_1C;
    u8 pad_1E[0x2];
    uptr unk_20;
    s16 unk_24;
    u8 pad_26[0x2];
    uptr unk_28;
    s16 unk_2C;
    u8 pad_2E[0x2];
} State7AE88;


void fn_1_E1C10(void) {
    s16 fzgx_value_;
    s16 kind;
    struct { s16 value; } i;
    s16 count;
    struct { Elem1A8 * value; } cursor;
    Elem1A8 *ptr;
    State7AE88 *base;
    s16 *fzgx_value;

    base = &(*((State7AE88 *)&lbl_1_bss_7AE88));

    count = base->unk_4;
    ptr = (Elem1A8 *)base->unk_0;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * sizeof(PhysElem)),
                                   (const char *)((((u8 *)&lbl_1_data_3DDB4))), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 0;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    base->unk_0 = (uptr)ptr;

    count = base->unk_C;
    ptr = (Elem1A8 *)base->unk_8;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * sizeof(PhysElem)),
                                   (const char *)((((u8 *)&lbl_1_data_3DDB4))), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 1;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            fzgx_value_ = i.value;
            cursor.value->unk_8 = fzgx_value_;
            i.value++;
            cursor.value++;
        }
    }
    base->unk_8 = (uptr)ptr;

    count = base->unk_14;
    ptr = (Elem1A8 *)base->unk_10;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * sizeof(PhysElem)),
                                   (const char *)((((u8 *)&lbl_1_data_3DDB4))), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 2;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    base->unk_10 = (uptr)ptr;

    count = base->unk_1C;
    ptr = (Elem1A8 *)base->unk_18;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * sizeof(PhysElem)),
                                   (const char *)((((u8 *)&lbl_1_data_3DDB4))), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 3;
        while (i.value < count) {
            fzgx_value = &(cursor.value->unk_A);
            *fzgx_value = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    base->unk_18 = (uptr)ptr;

    count = base->unk_24;
    ptr = (Elem1A8 *)base->unk_20;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * sizeof(PhysElem)),
                                   (const char *)((((u8 *)&lbl_1_data_3DDB4))), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 4;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    base->unk_20 = (uptr)ptr;

    count = base->unk_2C;
    ptr = (Elem1A8 *)base->unk_28;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * sizeof(PhysElem)),
                                   (const char *)((((u8 *)&lbl_1_data_3DDB4))), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 5;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    base->unk_28 = (uptr)ptr;
}
/* fzgx:end fn_1_E1C10 */

/* fzgx:begin fn_1_E1E9C */
/* lbl_1_data_2A7E0.unk_3C is a different object per scene; only its first word, and in one scene
   the word at 0xFD64, is read here. */
typedef struct {
u32 unk_0;
} fn_1_E1E9C_StageObject;








typedef struct {
u32 flags;
void *name;
} PhysEntryInfo;
typedef struct {
u32 flags;
u8 pad_4[0x4];
PhysEntryInfo *info;
} fn_1_E1E9C_PhysEntry;
void fn_1_E1E9C(fn_1_E1E9C_PhysObj *obj) {
char buf[0x20];
const char * strtab;
s16 result;
fn_1_E1E9C_StageObject *state;
s32 i;
fn_1_E1E9C_PhysEntry *entry;
s16 j;
state = (fn_1_E1E9C_StageObject *)lbl_1_data_2A7E0.unk_3C;
strtab = (const char *)&lbl_1_data_3DC98;
if ((obj->flags & 0x2000000ULL) != 0) {
switch ((((u8 *)&lbl_1_data_2B0D4))[fn_1_7B054()]) {
case 1:
switch (obj->kind) {
case 1:
result = state->unk_0;
break;
default:
result = -1;
break;
}
break;
case 13:
switch (obj->kind) {
case 4:
result = state->unk_0;
break;
default:
result = -1;
break;
}
break;
case 6:
switch (obj->kind) {
case 5:
result = (s16)((SceneLightState *)state)->unk_FD64;
break;
default:
result = -1;
break;
}
break;
default:
result = -1;
break;
}
if (result == -1) {
switch (obj->kind) {
case 1:
result = lbl_1_bss_85288[0];
break;
case 5:
result = lbl_1_bss_85288[1];
break;
default:
result = -1;
break;
}
}
if (result == -1) {
obj->slots[0] = -1;
obj->slots[1] = -1;
obj->slots[2] = -1;
obj->slots[3] = -1;
switch (obj->kind) {
case 5:
strcpy(buf, (const char *)FZGX_DATA_STR(strtab, 0x124, lbl_1_data_3DDB4, 0x8));
for (i = 0; i < (s32)COLI_HDR->sub54Count; i++) { if (fn_8006FC5C(((fn_1_E1E9C_PhysEntry *)COLI_HDR->sub54[i].unk_8)->info->name, buf, (u32)strlen(buf))) { result = i; break; } } ;
strcpy(buf, (const char *)FZGX_DATA_STR(strtab, 0x134, lbl_1_data_3DDB4, 0x18));
for (i = 0; i < (s32)COLI_HDR->sub54Count; i++) { if (fn_8006FC5C(((fn_1_E1E9C_PhysEntry *)COLI_HDR->sub54[i].unk_8)->info->name, buf, (u32)strlen(buf))) { obj->slots[0] = i; break; } } ;
strcpy(buf, (const char *)FZGX_DATA_STR(strtab, 0x14C, lbl_1_data_3DDB4, 0x30));
for (i = 0; i < (s32)COLI_HDR->sub54Count; i++) { if (fn_8006FC5C(((fn_1_E1E9C_PhysEntry *)COLI_HDR->sub54[i].unk_8)->info->name, buf, (u32)strlen(buf))) { obj->slots[1] = i; break; } } ;
strcpy(buf, (const char *)FZGX_DATA_STR(strtab, 0x164, lbl_1_data_3DDB4, 0x48));
for (i = 0; i < (s32)COLI_HDR->sub54Count; i++) { if (fn_8006FC5C(((fn_1_E1E9C_PhysEntry *)COLI_HDR->sub54[i].unk_8)->info->name, buf, (u32)strlen(buf))) { obj->slots[2] = i; break; } } ;
break;
case 1:
strcpy(buf, (const char *)FZGX_DATA_STR(strtab, 0x17C, lbl_1_data_3DDB4, 0x60));
for (i = 0; i < (s32)COLI_HDR->sub54Count; i++) { if (fn_8006FC5C(((fn_1_E1E9C_PhysEntry *)COLI_HDR->sub54[i].unk_8)->info->name, buf, (u32)strlen(buf))) { result = i; break; } } ;
strcpy(buf, (const char *)FZGX_DATA_STR(strtab, 0x180, lbl_1_data_3DDB4, 0x64));
for (i = 0; i < (s32)COLI_HDR->sub54Count; i++) { if (fn_8006FC5C(((fn_1_E1E9C_PhysEntry *)COLI_HDR->sub54[i].unk_8)->info->name, buf, (u32)strlen(buf))) { obj->slots[0] = i; break; } } ;
strcpy(buf, (const char *)FZGX_DATA_STR(strtab, 0x18C, lbl_1_data_3DDB4, 0x70));
for (i = 0; i < (s32)COLI_HDR->sub54Count; i++) { if (fn_8006FC5C(((fn_1_E1E9C_PhysEntry *)COLI_HDR->sub54[i].unk_8)->info->name, buf, (u32)strlen(buf))) { obj->slots[1] = i; break; } } ;
strcpy(buf, (const char *)FZGX_DATA_STR(strtab, 0x198, lbl_1_data_3DDB4, 0x7c));
for (i = 0; i < (s32)COLI_HDR->sub54Count; i++) { if (fn_8006FC5C(((fn_1_E1E9C_PhysEntry *)COLI_HDR->sub54[i].unk_8)->info->name, buf, (u32)strlen(buf))) { obj->slots[2] = i; break; } } ;
break;
case 4:
strcpy(buf, (const char *)FZGX_DATA_STR(strtab, 0x20, lbl_1_data_3DCB8, 0x0));
for (i = 0; i < (s32)COLI_HDR->sub54Count; i++) { if (fn_8006FC5C(((fn_1_E1E9C_PhysEntry *)COLI_HDR->sub54[i].unk_8)->info->name, buf, (u32)strlen(buf))) { result = i; break; } } ;
break;
}
}
#ifndef __MWERKS__
if (COLI_HDR->sub54 == NULL || (u32)result >= (u32)COLI_HDR->sub54Count) { /* host only: no placed objects or a stale slot index (-1 clears the flag below too); retail reads low memory */
obj->flags &= ~0x2000000ULL;
return;
}
#endif
if (result == -1) {
obj->flags &= ~0x2000000ULL;
} else {
obj->index = result;
entry = (fn_1_E1E9C_PhysEntry *)&COLI_HDR->sub54[obj->index];
switch (obj->kind) {
case 4:
entry->info->flags |= 0x20;
break;
}
entry->flags |= 0x80000000;
for (j = 0; j < 4; j++) {
if (obj->slots[j] != -1) {
COLI_HDR->sub54[obj->slots[j]].flags |= 0x80000000;
}
}
}
}
}
/* fzgx:end fn_1_E1E9C */

/* fzgx:begin fn_1_E252C */
#pragma force_active on
static const u32 fn_1_E1C10__fzgx_pool_table_0[10] = {0xbf800000, 0x3f7ffffe, 0x3f800001, 0xbf800001, 0xbf7ffffe, 0x0, 0x3e800000, 0x0, 0x0, 0x40a00000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_primer_0(s32 value) {
    volatile f32 f; /* Intentional volatile: retain shared retail pool literals. */
    f64 d;
    f = 1.0000000000000000f;
}
#pragma section code_type ".text"
static const u32 fn_1_E1C10__fzgx_pool_table_2C[1] = {0xff00ff};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_primer_1(s32 value) {
    volatile f32 f; /* Intentional volatile: retain shared retail pool literals. */
    volatile f64 d; /* Intentional volatile: retain shared retail pool literals. */
    f = 0.10000000149011612f;
    f = 0.50000000000000000f;
    f = 10.000000000000000f;
    f = 182.04444885253906f;
    d = 4503599627370496.0;
    f = -0.0027222223579883575f;
}
#pragma section code_type ".text"
static const u32 fn_1_E1C10__fzgx_pool_table_4C[9] = {0x0, 0x3f800000, 0x0, 0x0, 0x3f800000, 0x0, 0x3f800000, 0x0, 0x0};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_primer_2(s32 value) {
    volatile f32 f; /* Intentional volatile: retain shared retail pool literals. */
    f64 d;
    f = 0.000095873801910784096f;
    f = 1.5000000000000000f;
    f = -1.1920928955078125e-7f;
    f = 1.1920928955078125e-7f;
    f = value;
}
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
static void fzgx_pool_primer_3(s32 value) {
    volatile f32 f; /* Intentional volatile: retain shared retail pool literals. */
    f64 d;
    f = 60.000000000000000f;
    f = 1000000.0000000000f;
    f = 250000.00000000000f;
    f = 20.000000000000000f;
}
#pragma section code_type ".text"
static const u32 fn_1_E1C10__fzgx_pool_table_98[6] = {0x0, 0x3f800000, 0x0, 0x0, 0x3f800000, 0x0};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_primer_4(s32 value) {
    volatile f32 f; /* Intentional volatile: retain shared retail pool literals. */
    f64 d;
    f = -0.0099999997764825821f;
    f = 0.0099999997764825821f;
    f = -1.0099999904632568f;
    f = 0.000099999997473787516f;
}
#pragma section code_type ".text"
static const u32 fn_1_E1C10__fzgx_pool_table_C0[3] = {0x0, 0x3f800000, 0x0};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_primer_5(s32 value) {
    volatile f32 f; /* Intentional volatile: retain shared retail pool literals. */
    volatile f64 d; /* Intentional volatile: retain shared retail pool literals. */
    f = 0.99000000953674316f;
    f = 2.0000000000000000f;
    f = -0.0f;
    d = 216.00000000000000;
    d = 3.1415927410125732;
    d = 4.0000000000000000;
    d = 60.000000000000000;
    f = 1.0099999904632568f;
    f = 0.050000000745058060f;
    f = 1.0010000467300415f;
    f = 0.89999997615814209f;
    f = 3.0000000000000000f;
}
#pragma section code_type ".text"
#pragma force_active off

struct fn_1_E252C_lbl_1_rodata_6780 {
    u8 pad_0[0x28];
    f32 unk_28;
    u8 pad_2C[0x4];
    f32 unk_30;
    f32 unk_34;
    f32 unk_38;
    u8 pad_3C[0x44];
    f64 unk_80;
    u8 pad_88[0x48];
    f32 unk_D0;
    u8 pad_D4[0x30];
    f32 unk_104;
    u8 pad_108[0x4];
    u32 unk_10C;
    u32 unk_110;
    u32 unk_114;
    u32 unk_118;
    u32 unk_11C;
    u32 unk_120;
    f32 unk_124;
    f32 unk_128;
    f32 unk_12C;
    f32 unk_130;
    f32 unk_134;
    f32 unk_138;
    f32 unk_13C;
};


void fn_1_E252C(s16 arg0, s16 arg1, Sig_fn_1_E1E9C_fn_1_E1E9C_PhysObj * arg2) {
    const struct fn_1_E252C_lbl_1_rodata_6780 *p_lbl_1_rodata_6780;
    s16 v0;
    f32 unk_1;
    f32 v21;
    f32 v22;
    f32 v23;
    f32 v24;
    f32 v25;
    f32 v29;
    f32 v30;
    f32 v31;
    f32 v32;
    f32 v33;
    u32 v36;
    u32 v38;
    s32 v40;
    f32 v42;
    f32 v48;
    f32 v49;
    f32 v50;
    f32 v51;
    struct { u32 a[6]; } loc_8 = {{0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000}};
    /* frame */
    Sig_fn_1_E86FC_StringValueTable * t0;
    u32 t1;
    u32 t2;
    Sig_fn_1_E86FC_StringValueTable * t3;
    u32 t4;
    u32 t5;
    /* 2 instruction(s) not lifted: see the ??? markers */
    p_lbl_1_rodata_6780 = (struct fn_1_E252C_lbl_1_rodata_6780 *)&lbl_1_rodata_6780;
    v0 = arg0;
    unk_1 = ((f32 *)loc_8.a)[arg2->kind];
    *(f32 *)((u8 *)arg2 + 132) = unk_1;
    *(u32 *)((u8 *)arg2 + 320) = (1 << ((Sig_fn_1_E1E9C_fn_1_E1E9C_PhysObj *)(arg2))->kind);
    switch (v0) {
    case 0: {
    *(u16 *)((u8 *)arg2 + 12) = 0;
    *(f32 *)((u8 *)arg2 + 416) = *(f32 *)((u8 *)arg2 + 132);
    *(f32 *)((u8 *)arg2 + 420) = 2.0f * *(f32 *)((u8 *)arg2 + 132);
    *(f32 *)((u8 *)arg2 + 24) = 0.5f;
    *(f32 *)((u8 *)arg2 + 28) = 1.0f;
    *(f32 *)((u8 *)arg2 + 32) = 0.9f;
    *(f32 *)((u8 *)arg2 + 36) = 0.8f;
    *(f32 *)((u8 *)arg2 + 40) = 0.0016666667f;
    *(u32 *)((u8 *)arg2 + 0) = 0;
    arg2->flags |= 0x10000;
    arg2->flags |= 0x80000;
    arg2->flags |= 64;
    arg2->flags |= 0x20000000000ULL;
    arg2->flags |= 0x10000000000ULL;
    *(u32 *)((u8 *)arg2 + 188) = 600;
    *(u32 *)((u8 *)arg2 + 192) = -1;
    break; }
    case 1: {
    *(u16 *)((u8 *)arg2 + 12) = 0;
    *(f32 *)((u8 *)arg2 + 24) = 0.3f;
    *(f32 *)((u8 *)arg2 + 28) = 1.0f;
    *(f32 *)((u8 *)arg2 + 32) = 0.5f;
    *(f32 *)((u8 *)arg2 + 36) = 0.5f;
    *(f32 *)((u8 *)arg2 + 40) = 0.016666668f;
    *(u32 *)((u8 *)arg2 + 0) = 0;
    arg2->flags |= 1024;
    arg2->flags |= 8;
    arg2->flags |= 64;
    arg2->flags |= 32;
    arg2->flags |= 16777216;
    arg2->flags |= 33554432;
    arg2->flags |= 256;
    break; }
    case 2: {
    v21 = 0.1f;
    *(u16 *)((u8 *)arg2 + 12) = 0;
    v22 = 10000000.0f;
    *(f32 *)((u8 *)arg2 + 24) = v21;
    v23 = 0.9f;
    *(f32 *)((u8 *)arg2 + 28) = v22;
    v24 = 0.8f;
    *(f32 *)((u8 *)arg2 + 32) = v23;
    v25 = 0.0016666667f;
    *(f32 *)((u8 *)arg2 + 36) = v24;
    *(f32 *)((u8 *)arg2 + 40) = v25;
    t0 = (Sig_fn_1_E86FC_StringValueTable *)(((Sig_fn_1_E86FC_StringValueTable *)fn_1_7B064()));
    t1 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)t0), (const char *)&lbl_1_data_3DE3C);
    *(u32 *)((u8 *)arg2 + 0) = t1;
    if (t1 == 0) {
    t2 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)lbl_1_bss_384B4.unk_0), (const char *)&lbl_1_data_3DE3C);
    *(u32 *)((u8 *)arg2 + 0) = t2;
    if (t2 == 0) {
    *(u32 *)((u8 *)arg2 + 0) = 0;
    }
    }
    psvec_scale(((u8 *)arg2 + 244), 1.0f, ((u8 *)arg2 + 244));
    arg2->flags |= 0x10000;
    arg2->flags |= 512;
    arg2->flags |= 0x40000;
    arg2->flags |= 8;
    arg2->flags |= 64;
    arg2->flags |= 32;
    arg2->flags |= 8192;
    arg2->flags |= 16ULL << 32;
    arg2->flags |= 64ULL << 32;
    arg2->flags |= 128ULL << 32;
    arg2->flags |= 2048ULL << 32;
    arg2->flags |= 32ULL << 32;
    break; }
    case 3: {
    v29 = 0.1f;
    *(u16 *)((u8 *)arg2 + 12) = 0;
    v30 = 5000000.0f;
    *(f32 *)((u8 *)arg2 + 24) = v29;
    v31 = 0.9f;
    *(f32 *)((u8 *)arg2 + 28) = v30;
    v32 = 0.8f;
    *(f32 *)((u8 *)arg2 + 32) = v31;
    v33 = 0.0016666667f;
    *(f32 *)((u8 *)arg2 + 36) = v32;
    *(f32 *)((u8 *)arg2 + 40) = v33;
    t3 = (Sig_fn_1_E86FC_StringValueTable *)(((Sig_fn_1_E86FC_StringValueTable *)fn_1_7B064()));
    t4 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)t3), (const char *)&lbl_1_data_3DE3C);
    *(u32 *)((u8 *)arg2 + 0) = t4;
    if (t4 == 0) {
    t5 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)lbl_1_bss_384B4.unk_0), (const char *)&lbl_1_data_3DE3C);
    *(u32 *)((u8 *)arg2 + 0) = t5;
    if (t5 == 0) {
    *(u32 *)((u8 *)arg2 + 0) = 0;
    }
    }
    psvec_scale(((u8 *)arg2 + 244), 1.0f, ((u8 *)arg2 + 244));
    arg2->flags |= 65536;
    arg2->flags |= 512;
    arg2->flags |= 262144;
    arg2->flags |= 8;
    arg2->flags |= 64;
    arg2->flags |= 32;
    arg2->flags |= 8192;
    arg2->flags |= 16ULL << 32;
    arg2->flags |= 2048ULL << 32;
    break; }
    case 4: {
    *(u16 *)((u8 *)arg2 + 12) = 0;

    v36 = (*((struct fn_1_E252C_lbl_801A63C0 *)&lbl_801A63C0)).unk_0 * 0x676A4B6B + 13259;
    v38 = (v36 >> 16) & 0x7FFF;
    (*((struct fn_1_E252C_lbl_801A63C0 *)&lbl_801A63C0)).unk_0 = v36;
    v40 = (s32)v38 % 6;
    v42 = v40;
    *(f32 *)((u8 *)arg2 + 24) = 0.5f + v42 / 10.0f;
    *(f32 *)((u8 *)arg2 + 28) = 100.0f;
    *(f32 *)((u8 *)arg2 + 32) = 0.9f;
    *(f32 *)((u8 *)arg2 + 36) = 0.8f;
    *(f32 *)((u8 *)arg2 + 40) = 0.0016666667f;
    *(u32 *)((u8 *)arg2 + 0) = 0;
    arg2->flags |= 524288;
    arg2->flags |= 64;
    arg2->flags |= 32;
    arg2->flags |= 33554432;
    arg2->flags |= 67108864;
    arg2->flags |= 2ULL << 32;
    break; }
    case 5: {
    v48 = 0.3f;
    *(u16 *)((u8 *)arg2 + 12) = 0;
    v49 = 1.0f;
    *(f32 *)((u8 *)arg2 + 24) = v48;
    v50 = 0.5f;
    *(f32 *)((u8 *)arg2 + 28) = v49;
    v51 = 0.016666668f;
    *(f32 *)((u8 *)arg2 + 32) = v50;
    *(f32 *)((u8 *)arg2 + 36) = v50;
    *(f32 *)((u8 *)arg2 + 40) = v51;
    *(u32 *)((u8 *)arg2 + 0) = 0;
    arg2->flags |= 1024;
    arg2->flags |= 8;
    arg2->flags |= 64;
    arg2->flags |= 32;
    arg2->flags |= 33554432;
    arg2->flags |= 256;
    }
    }
    fn_1_E1E9C( (fn_1_E1E9C_PhysObj *)((Sig_fn_1_E1E9C_fn_1_E1E9C_PhysObj *)arg2));
}
/* fzgx:end fn_1_E252C */

/* fzgx:begin fn_1_E2AE8 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_E2AE8_Vec3;

typedef struct {
    u8 pad_00[0x54];
    fn_1_E2AE8_Vec3 v_54;
    fn_1_E2AE8_Vec3 v_60;
    u8 pad_6c[0x18];
    f32 f_84;
    u8 pad_88[0x18];
    fn_1_E2AE8_Vec3 v_a0;
    u32 u_ac;
    u32 u_b0;
    u32 u_b4;
    u32 u_b8;
    u8 pad_bc[0x44];
    s32 s_100;
    s32 s_104;
    s32 s_108;
    s32 s_10c;
    u8 pad_110[0xC];
    fn_1_E2AE8_Vec3 v_11c;
    fn_1_E2AE8_Vec3 v_128;
    u8 pad_134[4];
    u64 flags;
    u32 u_140;
    u8 pad_144[0x64];
} fn_1_E2AE8_Obj;

typedef struct {
    s16 a[80];
} Arr80;

typedef struct {
    f32 f0;
    u8 pad_04[0x30];
    f32 f34;
    u8 pad_38[0x108];
    fn_1_E2AE8_Vec3 pv;
    Arr80 pa;
} PoolType;


static inline f32 fn_1_E2AE8_read_pointer(PoolType * owner) { return owner->f0; }
#pragma opt_dead_assignments off
static inline void fn_1_E2AE8_call_fn_1_17920(u32 a0, uptr a1, f32 a2) { fn_1_17920(a0, a2, (void *)(uptr)(a1)); }
void fn_1_E2AE8(void) {
    PoolType *pool;
    s16 n;
    fn_1_E2AE8_Obj *obj;
    Arr80 arr;
    s16 j;
    u8 *str;
    fn_1_E2AE8_Obj *list;
    s16 i;
    fn_1_E2AE8_Vec3 lv;
    s16 *p;
    s16 k;
    fn_1_E2AE8_Vec3 vtmp;
    f32 ftmp;
    s32 a;
    s32 b;
    s32 c;

    pool = (PoolType *)&lbl_1_rodata_6780;
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        list = (fn_1_E2AE8_Obj *)fn_1_E54A8(i, 0);
        str = (u8 *)&COLI_AREA(fn_1_14F04())->probes[0].m;
        obj = list;
        for (j = 0; j < n; ) {
            a = ((u32)fn_1_20A5C( (Vec3 *)(void *)(&obj->v_54.x), (f32 *)(void *)(&ftmp)));
            obj->s_100 = a;
            obj->u_ac = a;
            b = obj->u_ac;
            obj->u_b8 = b;
            obj->u_b4 = b;
            obj->u_b0 = b;
            c = obj->s_100;
            obj->s_10c = c;
            obj->s_108 = c;
            obj->s_104 = c;
            if ((obj->flags & 0x10000ULL) != 0) {
                fn_1_E2AE8_call_fn_1_17920(obj->s_100, 0, ftmp);
                fn_80008BA8(&obj->v_128.x, str, 12);
                lbl_8006D668(&obj->v_128.x);
                fn_80008BA8(&obj->v_a0.x, &obj->v_128.x, 12);
            }
            j++;
            obj = (fn_1_E2AE8_Obj *)((u8 *)obj + sizeof(PhysElem));
        }
        if (i == 0 && fn_1_7B054() == 6) {
            lv = pool->pv;
            arr = pool->pa;
            obj = list;
            p = arr.a;
            for (k = 0; k < n; k++) {
                obj->s_100 = *p;
                c = obj->s_100;
                obj->s_10c = c;
                obj->s_108 = c;
                obj->s_104 = c;
                if (obj->s_100 > 0x50 && obj->s_100 < 0xc8) {
                    psvec_scale(&lv.x, fn_1_E2AE8_read_pointer(pool), &obj->v_128.x);
                    obj->u_140 = 1;
                } else {
                    fn_80008BA8(&obj->v_128.x, &lv.x, 12);
                    obj->u_140 = 2;
                }
                obj = (fn_1_E2AE8_Obj *)((u8 *)obj + sizeof(PhysElem));
                p++;
            }
        }
        obj = list;
        for (j = 0; j < n; j++) {
            if ((obj->flags & 8ULL) == 0) {
                psvec_scale(&obj->v_128.x, pool->f34 * obj->f_84, &vtmp.x);
                psvec_add(&obj->v_54.x, &vtmp.x, &obj->v_54.x);
                psvec_add(&obj->v_60.x, &vtmp.x, &obj->v_60.x);
            }
            fn_80008BA8(&obj->v_11c.x, &obj->v_128.x, 12);
            obj = (fn_1_E2AE8_Obj *)((u8 *)obj + sizeof(PhysElem));
        }
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_E2AE8 */

/* fzgx:begin fn_1_E2DCC */
#pragma section code_type ".fzgxpool"
static const u32 fn_1_E2DCC_fzgx_pool_table1[6] = {0xBF800000, 0x3F7FFFFE, 0x3F800001, 0xBF800001, 0xBF7FFFFE, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_1_E2DCC_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.1920928955078125e-07;
    s = 0.0f;
    s = 5.0f;
    s = 1.0f;
}
static const u32 fn_1_E2DCC_fzgx_pool_table4[1] = {0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_E2DCC_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 0.5f;
    s = 10.0f;
    s = 182.04444885253906f;
    d = 4503599627370496.0;
    s = -0.0027222223579883575f;
}
static const u32 fn_1_E2DCC_fzgx_pool_table6[9] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_E2DCC_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.58738019107841e-05f;
    s = 1.5f;
    s = -1.1920928955078125e-07f;
    s = 1.1920928955078125e-07f;
    d = 4503601774854144.0;
    s = 60.0f;
    s = 1000000.0f;
    s = 250000.0f;
    s = 20.0f;
}
static const u32 fn_1_E2DCC_fzgx_pool_table8[6] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_E2DCC_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.009999999776482582f;
    s = 0.009999999776482582f;
    s = -1.0099999904632568f;
    s = 9.999999747378752e-05f;
}
static const u32 fn_1_E2DCC_fzgx_pool_table10[3] = {0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_E2DCC_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.9900000095367432f;
    s = 2.0f;
    s = -0.0f;
    d = 216.0;
    d = 3.1415927410125732;
    d = 4.0;
    d = 60.0;
    s = 1.0099999904632568f;
    s = 0.05000000074505806f;
    s = 1.0010000467300415f;
    s = 0.8999999761581421f;
    s = 3.0f;
}
static const u32 fn_1_E2DCC_fzgx_pool_table12[6] = {0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_1_E2DCC_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.800000011920929f;
    s = 0.0016666667070239782f;
    s = 0.30000001192092896f;
    s = 0.01666666753590107f;
    s = 10000000.0f;
    s = 5000000.0f;
    s = 100.0f;
}
static const u32 fn_1_E2DCC_fzgx_pool_table14[43] = {0x00000000, 0x3F800000, 0x00000000, 0x01060002, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x00FE0001, 0x005800A6, 0x005800A6, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005A00A8, 0x005C00A8, 0x01000002, 0x005F00A8, 0x005C00A8, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x01020002, 0x00020103, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_1_E2DCC_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E2DCC_fzgx_pool_prime15(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 0.01745329238474369f;
}
#pragma section code_type ".text"


/* a 0x24-byte record of the course header's list at +0xA8 */
typedef struct {
    fn_1_E2DCC_Vec3 unk_0;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    u8 pad_12[0x2];
    fn_1_E2DCC_Vec3 unk_14;
    u32 unk_20;
} Record24;
CHECK_SIZE_FIXED(Record24, 0x24);
CHECK_OFFSET_FIXED(Record24, unk_14, 0x14);
CHECK_OFFSET_FIXED(Record24, unk_20, 0x20);
typedef char Record24_size_is_ColiEmitter[(sizeof(Record24) == sizeof(ColiEmitter)) ? 1 : -1];

/* a 0x38-byte record of the course header's list at +0xB8 */
typedef struct {
    u8 pad_0[0x2];
    u8 unk_2;
    u8 unk_3;
    fn_1_E2DCC_Vec3 unk_4;
    ColiAnim *unk_10;
    fn_1_E2DCC_Vec3 unk_14;
    fn_1_E2DCC_Vec3 unk_20;
    fn_1_E2DCC_Vec3 unk_2C;
} Record38;
/* The array fn_1_E2DCC walks is the host copy stcoli.c builds (ColiRec38, `story++` and fn_1_E3324's
   `trigger += sizeof(ColiRec38)` take the same stride): retail's 0x38 bytes, where the animation pointer
   takes 8 bytes on the host and moves unk_14.. by 4 (0x40 bytes). Never read a record from the course
   file through this type. */
CHECK_SIZE(Record38, 0x38);
CHECK_OFFSET(Record38, unk_10, 0x10);
CHECK_OFFSET(Record38, unk_14, 0x14);
CHECK_OFFSET(Record38, unk_20, 0x20);
CHECK_OFFSET(Record38, unk_2C, 0x2C);
typedef char Record38_size_is_ColiRec38[(sizeof(Record38) == sizeof(ColiRec38)) ? 1 : -1];
typedef char Record38_unk_3_is_ColiRec38[(LAYOUT_OFFSETOF(Record38, unk_3) == LAYOUT_OFFSETOF(ColiRec38, unk_3)) ? 1 : -1];
typedef char Record38_unk_4_is_ColiRec38[(LAYOUT_OFFSETOF(Record38, unk_4) == LAYOUT_OFFSETOF(ColiRec38, unk_4)) ? 1 : -1];
typedef char Record38_unk_10_is_ColiRec38[(LAYOUT_OFFSETOF(Record38, unk_10) == LAYOUT_OFFSETOF(ColiRec38, anim)) ? 1 : -1];
typedef char Record38_unk_14_is_ColiRec38[(LAYOUT_OFFSETOF(Record38, unk_14) == LAYOUT_OFFSETOF(ColiRec38, unk_14)) ? 1 : -1];
typedef char Record38_unk_20_is_ColiRec38[(LAYOUT_OFFSETOF(Record38, unk_20) == LAYOUT_OFFSETOF(ColiRec38, unk_20)) ? 1 : -1];
typedef char Record38_unk_2C_is_ColiRec38[(LAYOUT_OFFSETOF(Record38, unk_2C) == LAYOUT_OFFSETOF(ColiRec38, unk_2C)) ? 1 : -1];

typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x44];
    fn_1_E2DCC_Vec3 unk_54;
    fn_1_E2DCC_Vec3 unk_60;
    u8 pad_6C[0xC];
    f32 unk_78;
    f32 unk_7C;
    f32 unk_80;
    u8 pad_84[0x10];
    fn_1_E2DCC_Vec3 unk_94;
    u8 pad_A0[0x54];
    fn_1_E2DCC_Vec3 unk_F4;
    u8 pad_100[0x38];
    u64 unk_138;
    u8 pad_140[0x1C];
    s32 unk_15C;
    ColiAnim *unk_160;
    fn_1_E2DCC_Vec3 *unk_164;
    fn_1_E2DCC_Vec3 *unk_168;
    fn_1_E2DCC_Vec3 *unk_16C;
} fn_1_E2DCC_PhysObj;
CHECK_OFFSET_FIXED(fn_1_E2DCC_PhysObj, unk_E, 0xE);
CHECK_OFFSET_FIXED(fn_1_E2DCC_PhysObj, unk_54, 0x54);
CHECK_OFFSET_FIXED(fn_1_E2DCC_PhysObj, unk_78, 0x78);
CHECK_OFFSET_FIXED(fn_1_E2DCC_PhysObj, unk_94, 0x94);
CHECK_OFFSET_FIXED(fn_1_E2DCC_PhysObj, unk_F4, 0xF4);
CHECK_OFFSET_FIXED(fn_1_E2DCC_PhysObj, unk_138, 0x138);
CHECK_OFFSET_FIXED(fn_1_E2DCC_PhysObj, unk_15C, 0x15C);
PHYS_SLOT_CHECK(fn_1_E2DCC_PhysObj, unk_160, 0);
PHYS_SLOT_CHECK(fn_1_E2DCC_PhysObj, unk_164, 1);
PHYS_SLOT_CHECK(fn_1_E2DCC_PhysObj, unk_168, 2);
PHYS_SLOT_CHECK(fn_1_E2DCC_PhysObj, unk_16C, 3);

/* retail evaluates the float argument first; the definition passes it through unnamed */

/* opt_propagation off keeps cp and mtx as locals: retail colours &counts, group and 0xE0000000 below the pool base */
#pragma opt_propagation off
void fn_1_E2DCC(void) {
    f32 *mtx;
    s16 *cp;
    u8 group;
    s16 j;
    s16 angles[3];
    s16 k;
    s16 i;
    s16 type;
    Record24 *rec;
    Record38 *story;
    fn_1_E2DCC_PhysObj *obj;
    ColiAnim *curves;
    s16 n;
    s16 counts[6];

    n = COLI_HDR->unk_A4;
    fn_80008BEC(counts, (int)(0), sizeof(counts));
    rec = (Record24 *)COLI_HDR->unk_A8;
    for (i = 0; i < n; i++, rec++) {
        if (rec->unk_20 & 0x40000000) {
            type = 1;
        } else if (rec->unk_20 & 0x80000000) {
            type = 5;
        } else {
            continue;
        }
        cp = counts;
        obj = ((fn_1_E2DCC_PhysObj *)fn_1_E54A8(type, cp[type]));
        fn_80008BA8(&obj->unk_54, &rec->unk_0, 12);
        fn_80008BA8(&obj->unk_60, &rec->unk_0, 12);
        fn_80008BA8(&obj->unk_F4, &rec->unk_14, 12);
        fn_80008BA8(&obj->unk_94, &rec->unk_0, 12);
        obj->unk_78 = 9.58738019107841e-05f * rec->unk_C;
        obj->unk_7C = 9.58738019107841e-05f * rec->unk_E;
        obj->unk_80 = 9.58738019107841e-05f * rec->unk_10;
        obj->unk_138 |= 0x800;
        cp[type]++;
    }

    if ((s32)COLI_HDR->rec38Count > 0) {
        story = (Record38 *)COLI_HDR->rec38;
        if (fn_1_7B054() == 37) {
            group = (lbl_1_bss_960 == 9) ? lbl_1_bss_9C[1] : 0;
            for (j = 0; j < (s32)COLI_HDR->rec38Count; j++, story++) {
                if ((story->unk_3 & 0xFU) == group) {
                    obj = ((fn_1_E2DCC_PhysObj *)fn_1_E54A8(1, counts[1]));
                    fn_80008BA8(&obj->unk_54, &story->unk_2C, 12);
                    fn_80008BA8(&obj->unk_60, &story->unk_2C, 12);
                    fn_80008BA8(&obj->unk_F4, &story->unk_14, 12);
                    obj->unk_78 = 0.01745329238474369f * story->unk_20.x;
                    obj->unk_7C = 0.01745329238474369f * story->unk_20.y;
                    obj->unk_80 = 0.01745329238474369f * story->unk_20.z;
                    obj->unk_138 |= 0x800;
                    counts[1]++;
                }
            }
        } else {
            lbl_8006DAEC();
            for (k = 0; k < (s32)COLI_HDR->rec38Count; k++, story++) {
                obj = ((fn_1_E2DCC_PhysObj *)fn_1_E54A8(2, k));
                curves = story->unk_10;
                obj->unk_E = story->unk_3;
                obj->unk_15C = -story->unk_2 * 20;
                obj->unk_160 = curves;
                obj->unk_164 = &story->unk_14;
                obj->unk_168 = &story->unk_20;
                obj->unk_16C = &story->unk_2C;
                lbl_8006D7DC( (void *)(fn_1_E2DCC_Vec3 *)(&story->unk_2C));
                mathutil_mtxA_rotate_z(182.04444885253906f * story->unk_20.z);
                mathutil_mtxA_rotate_y(182.04444885253906f * story->unk_20.y);
                mathutil_mtxA_rotate_x(182.04444885253906f * story->unk_20.x);
                lbl_8006E0B4(FN_1_9E14C(curves->tracks[3].count, (void *)curves->tracks[3].keys, 0.0f), FN_1_9E14C(curves->tracks[4].count, (void *)curves->tracks[4].keys, 0.0f),
                             FN_1_9E14C(curves->tracks[5].count, (void *)curves->tracks[5].keys, 0.0f));
                mathutil_mtxA_rotate_z(182.04444885253906f * FN_1_9E14C(curves->tracks[2].count, (void *)curves->tracks[2].keys, 0.0f));
                mathutil_mtxA_rotate_y(182.04444885253906f * FN_1_9E14C(curves->tracks[1].count, (void *)curves->tracks[1].keys, 0.0f));
                mathutil_mtxA_rotate_x(182.04444885253906f * FN_1_9E14C(curves->tracks[0].count, (void *)curves->tracks[0].keys, 0.0f));
                obj->unk_F4.x = story->unk_14.x * story->unk_4.x;
                obj->unk_F4.y = story->unk_14.y * story->unk_4.y;
                obj->unk_F4.z = story->unk_14.z * story->unk_4.z;
                /* Locked cache: the current matrix at 0xE0000000 is not a data symbol. */
                mtx = &mathutilData->mtxA[0][0];
                psvec_set(&obj->unk_54, mtx[11], mtx[7], mtx[3]);
                obj->unk_60 = obj->unk_54;
                fn_8006F6A8( (BgForMatrixAngles *)(s16 *)(angles));
                obj->unk_78 = 9.58738019107841e-05f * angles[0];
                obj->unk_7C = 9.58738019107841e-05f * angles[1];
                obj->unk_80 = 9.58738019107841e-05f * angles[2];
            }
            lbl_8006DB30();
        }
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_E2DCC */

/* fzgx:begin fn_1_E3324 */
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one section base */
#ifdef __MWERKS__
u8 *fn_1_E3324__fzgx_obj_lbl_1_bss_7AE88;
s16 fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_4;
s16 fn_1_E3324__fzgx_pool_gap_7AE8E;
u8 *fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_8;
s16 fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_C;
s16 fn_1_E3324__fzgx_pool_gap_7AE96;
u8 *fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_10;
s16 fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_14;
s16 fn_1_E3324__fzgx_pool_gap_7AE9E;
u8 *fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_18;
s16 fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_1C;
s16 fn_1_E3324__fzgx_pool_gap_7AEA6;
u8 *fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_20;
s16 fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_24;
s16 fn_1_E3324__fzgx_pool_gap_7AEAE;
u8 *fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_28;
s16 fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_2C;
s16 fn_1_E3324__fzgx_pool_gap_7AEB6;
u32 fn_1_E3324__fzgx_obj_lbl_1_bss_7AEB8;
#else
#define fn_1_E3324__fzgx_obj_lbl_1_bss_7AE88 (*(u8 **)&lbl_1_bss_7AE88.unk_0)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_4 (lbl_1_bss_7AE88.unk_4)
#define fn_1_E3324__fzgx_pool_gap_7AE8E (*(s16 *)&lbl_1_bss_7AE88.pad_6)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_8 (*(u8 **)&lbl_1_bss_7AE88.unk_8)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_C (lbl_1_bss_7AE88.unk_C)
#define fn_1_E3324__fzgx_pool_gap_7AE96 (*(s16 *)&lbl_1_bss_7AE88.pad_E)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_10 (*(u8 **)&lbl_1_bss_7AE88.unk_10)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_14 (lbl_1_bss_7AE88.unk_14)
#define fn_1_E3324__fzgx_pool_gap_7AE9E (*(s16 *)&lbl_1_bss_7AE88.pad_16)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_18 (*(u8 **)&lbl_1_bss_7AE88.unk_18)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_1C (lbl_1_bss_7AE88.unk_1C)
#define fn_1_E3324__fzgx_pool_gap_7AEA6 (*(s16 *)&lbl_1_bss_7AE88.pad_1E)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_20 (*(u8 **)&lbl_1_bss_7AE88.unk_20)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_24 (lbl_1_bss_7AE88.unk_24)
#define fn_1_E3324__fzgx_pool_gap_7AEAE (*(s16 *)&lbl_1_bss_7AE88.pad_26)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_28 (*(u8 **)&lbl_1_bss_7AE88.unk_28)
#define fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_2C (lbl_1_bss_7AE88.unk_2C)
#define fn_1_E3324__fzgx_pool_gap_7AEB6 (*(s16 *)&lbl_1_bss_7AE88.pad_2E)
#define fn_1_E3324__fzgx_obj_lbl_1_bss_7AEB8 (lbl_1_bss_7AEB8.unk_0)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_E3324_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_E3324__fzgx_obj_lbl_1_bss_7AE88;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_4;
    s = *(u8 *)&fn_1_E3324__fzgx_pool_gap_7AE8E;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_8;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_C;
    s = *(u8 *)&fn_1_E3324__fzgx_pool_gap_7AE96;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_10;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_14;
    s = *(u8 *)&fn_1_E3324__fzgx_pool_gap_7AE9E;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_18;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_1C;
    s = *(u8 *)&fn_1_E3324__fzgx_pool_gap_7AEA6;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_20;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_24;
    s = *(u8 *)&fn_1_E3324__fzgx_pool_gap_7AEAE;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_28;
    s = *(u8 *)&fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_2C;
    s = *(u8 *)&fn_1_E3324__fzgx_pool_gap_7AEB6;
    s = *(u8 *)&fn_1_E3324__fzgx_obj_lbl_1_bss_7AEB8;
}
#pragma section code_type ".text"

static inline void fn_1_E3324_loop2(void) {
    s16 j;
    s16 n;
    void *p;
    s16 i;
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        p = fn_1_E54A8(i, 0);
        for (j = 0; j < n; j++, p = ((u8 *)p + sizeof(PhysElem))) {
            fn_1_E252C(i, j, p);
        }
    }
}

/* course header +0xA4/+0xA8: the miscellaneous trigger list (0x24 each); counts the entries whose +0x20 top bit is set */
static inline void fn_1_E3324_count_flagged_misc_triggers(void) {
    s16 i;
    u8 *trigger;
    s16 n;

    n = COLI_HDR->unk_A4;
    fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_2C = i = 0;
    trigger = (u8 *)COLI_HDR->unk_A8;
    for (; i < n; i++, trigger += 0x24) {
        if (*(u32 *)(trigger + 0x20) & 0x80000000) {
            fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_2C++;
        }
    }
}

/* course header +0xB4/+0xB8: the story object triggers (0x38 each); counts those whose byte +3 low nibble is the
   story selector (.bss 0x9C+1 in story mode, else 0) */
static inline s32 fn_1_E3324_count_story_triggers(void) {
    u8 *trigger;
    struct { s32 value; } total;
    u8 sel;
    s32 count;
    struct { s16 value; } i;

    trigger = (u8 *)COLI_HDR->rec38;
    sel = lbl_1_bss_960 == 9 ? lbl_1_bss_9C[1] : 0;
    count = 0;
    total.value = COLI_HDR->rec38Count;
    for (i.value = 0; i.value < total.value; i.value++, trigger += sizeof(ColiRec38)) {
        if ((u32)(trigger[3] & 0xF) == sel) {
            count++;
        }
    }
    return count;
}

void fn_1_E3324(void) {
    s16 n;
    struct { u8 *value; } name;
    void *p;
    s16 i;
    s16 j;

    switch (lbl_1_data_2B0D4.pad_0[(s16)fn_1_7B054()]) {
    case 13:
        fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_24 = fn_1_FB0A8()->unk_A;
        break;
    }
    fn_1_E3324_count_flagged_misc_triggers();
    if ((s16)fn_1_7B054() == 37) {
        fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_C = fn_1_E3324_count_story_triggers();
        fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_14 = 0;
    } else {
        fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_C = 0;
        fn_1_E3324__lbl_1_bss_7AE88__fzgx_offset_14 = COLI_HDR->rec38Count;
    }
    fn_1_E1C10();
    name.value = lbl_1_data_3DDA8;
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        p = fn_1_E54A8(i, 0);
        for (j = 0; j < n; j++, p = ((u8 *)p + sizeof(PhysElem))) {
            fn_1_E1A00(p, name.value);
        }
    }
    fn_1_E2DCC();
    fn_1_E3324_loop2();
    fn_1_E2AE8();
    switch (lbl_1_data_2B0D4.pad_0[(s16)fn_1_7B054()]) {
    case 13:
        for (j = 0; j < fn_1_E5430(4); j++) {
            fn_1_E5930(fn_1_E54A8(4, j), (s64)3);
        }
        break;
    }
    if (fn_1_E5430(2) != 0) {
        fn_1_E87A4(lbl_1_rodata_6994, lbl_1_rodata_6998[0]);
        fn_1_E3324__fzgx_obj_lbl_1_bss_7AEB8 |= 0x80000000;
    } else {
        fn_1_E3324__fzgx_obj_lbl_1_bss_7AEB8 &= ~0x80000000;
    }
}
/* fzgx:end fn_1_E3324 */

/* fzgx:begin fn_1_E35F0 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_E35F0__lbl_1_bss_7AE88;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_4;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_6;
uptr fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_8;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_C;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_E;
uptr fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_10;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_14;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_16;
uptr fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_18;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_1C;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_1E;
uptr fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_20;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_24;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_26;
uptr fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_28;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_2C;
u16 fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_2E;
u32 fn_1_E35F0__lbl_1_bss_7AEB8;
u32 fn_1_E35F0__lbl_1_bss_7AEB8__fzgx_offset_4[164];
#else
#define fn_1_E35F0__lbl_1_bss_7AE88 (lbl_1_bss_7AE88.unk_0)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_4 (*(u16 *)&lbl_1_bss_7AE88.unk_4)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_6 (*(u16 *)&lbl_1_bss_7AE88.pad_6)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_8 (lbl_1_bss_7AE88.unk_8)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_C (*(u16 *)&lbl_1_bss_7AE88.unk_C)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_E (*(u16 *)&lbl_1_bss_7AE88.pad_E)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_10 (*(uptr *)&lbl_1_bss_7AE88.unk_10)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_14 (*(u16 *)&lbl_1_bss_7AE88.unk_14)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_16 (*(u16 *)&lbl_1_bss_7AE88.pad_16)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_18 (lbl_1_bss_7AE88.unk_18)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_1C (*(u16 *)&lbl_1_bss_7AE88.unk_1C)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_1E (*(u16 *)&lbl_1_bss_7AE88.pad_1E)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_20 (lbl_1_bss_7AE88.unk_20)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_24 (*(u16 *)&lbl_1_bss_7AE88.unk_24)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_26 (*(u16 *)&lbl_1_bss_7AE88.pad_26)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_28 (lbl_1_bss_7AE88.unk_28)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_2C (*(u16 *)&lbl_1_bss_7AE88.unk_2C)
#define fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_2E (*(u16 *)&lbl_1_bss_7AE88.pad_2E)
#define fn_1_E35F0__lbl_1_bss_7AEB8 (lbl_1_bss_7AEB8.unk_0)
#define fn_1_E35F0__lbl_1_bss_7AEB8__fzgx_offset_4 (*(u32 (*)[164])lbl_1_bss_7AEB8.pad_4)
#endif
#ifdef __MWERKS__
u32 fn_1_E35F0__lbl_1_bss_7B14C[13];
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E35F0__lbl_1_bss_7B14C (*(u32 (*)[13])(lbl_1_bss_7B14C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_E35F0__lbl_1_bss_7B180[2];
#else
#define fn_1_E35F0__lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
#ifdef __MWERKS__
u32 fn_1_E35F0__lbl_1_bss_7B188[2];
#else
#define fn_1_E35F0__lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_E35F0__lbl_1_bss_7B190[2];
#else
#define fn_1_E35F0__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_E35F0_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_4;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_6;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_8;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_C;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_E;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_10;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_14;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_16;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_18;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_1C;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_1E;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_20;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_24;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_26;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_28;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_2C;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_2E;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AEB8;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7AEB8__fzgx_offset_4;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7B14C;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_E35F0__lbl_1_bss_7B190;
}
#pragma section code_type ".text"

void fn_1_E35F0(void) {
    uptr v0;
    uptr v1;
    uptr v2;
    uptr v3;
    uptr v4;
    uptr v5;
    
    if ((fn_1_E35F0__lbl_1_bss_7AEB8 & ~0x7FFFFFFF) != 0) {
    fn_1_8D168((Sig_fn_1_8D168_Fn1_8D168State *)(&fn_1_E35F0__lbl_1_bss_7AEB8 + 132));
    fn_1_E35F0__lbl_1_bss_7AEB8 = (fn_1_E35F0__lbl_1_bss_7AEB8 & 0x7FFFFFFF);
    }
    v0 = fn_1_E35F0__lbl_1_bss_7AE88;
    if (v0 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v0, (const char *)lbl_1_data_3DDB4, 2647);
    fn_1_E35F0__lbl_1_bss_7AE88 = 0;
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_4 = 0;
    }
    v1 = fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_8;
    if (v1 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v1, (const char *)lbl_1_data_3DDB4, 2648);
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_8 = 0;
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_C = 0;
    }
    v2 = fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_10;
    if (v2 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v2, (const char *)lbl_1_data_3DDB4, 2649);
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_10 = 0;
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_14 = 0;
    }
    v3 = fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_18;
    if (v3 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v3, (const char *)lbl_1_data_3DDB4, 2650);
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_18 = 0;
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_1C = 0;
    }
    v4 = fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_20;
    if (v4 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v4, (const char *)lbl_1_data_3DDB4, 2651);
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_20 = 0;
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_24 = 0;
    }
    v5 = fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_28;
    if (v5 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v5, (const char *)lbl_1_data_3DDB4, 2652);
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_28 = 0;
    fn_1_E35F0__lbl_1_bss_7AE88__fzgx_offset_2C = 0;
    }
}
/* fzgx:end fn_1_E35F0 */

/* fzgx:begin fn_1_E3778 */
static inline void fn_1_E3778_loop2(void) {
    s16 j;
    s16 n;
    void *p;
    s16 i;
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        p = fn_1_E54A8(i, 0);
        for (j = 0; j < n; j++, p = ((u8 *)p + sizeof(PhysElem))) {
            fn_1_E252C(i, j, p);
        }
    }
}

void fn_1_E3778(void) {
    s16 n;
    struct { u8 *value; } name;
    void *p;
    s16 i;
    s16 j;

    name.value = lbl_1_data_3DDA8;
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        p = fn_1_E54A8(i, 0);
        for (j = 0; j < n; j++, p = ((u8 *)p + sizeof(PhysElem))) {
            fn_1_E1A00(p, name.value);
        }
    }
    fn_1_E2DCC();
    fn_1_E3778_loop2();
    fn_1_E2AE8();
    switch (lbl_1_data_2B0D4.pad_0[(s16)fn_1_7B054()]) {
    case 13:
        for (j = 0; j < fn_1_E5430(4); j++) {
            fn_1_E5930(fn_1_E54A8(4, j), (s64)3);
        }
        break;
    }
}
/* fzgx:end fn_1_E3778 */

/* fzgx:begin fn_1_E38D4 */
typedef struct {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x2];
    s16 unk_E;
    u8 pad_10[0x128];
    u64 flags_138;
    u8 pad_140[0x68];
} PhysEntry;

void fn_1_E38D4(void) {
    PhysEntry *entry;
    s16 group;
    s16 count;
    s16 i;

    fn_1_9C724();
    for (group = 0; group < 6; group++) {
        count = fn_1_E5430(group);
        entry = (PhysEntry *)fn_1_E54A8(group, 0);
        if (entry != 0 && entry->unk_A == 4 &&
#ifndef __MWERKS__
            COLI_HDR->sub54 != NULL && (u32)entry->unk_E < (u32)COLI_HDR->sub54Count && /* host only: no placed objects, retail reads low memory */
#endif
            (entry->flags_138 & 0x80000000000ULL) == 0) {
            fn_80077E0C(COLI_HDR->sub54[entry->unk_E].unk_8->frames->object);
            fn_80076134();
        }
        for (i = 0; i < count; i++, entry++) {
            if ((entry->flags_138 & 0x80000000000ULL) == 0) {
                PHYS_DD890_CALL(entry);
            }
        }
    }
    fn_1_9CC40();
}
/* fzgx:end fn_1_E38D4 */

/* fzgx:begin fn_1_E39F0 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -1.0f;
    s = 0.9999998807907104f;
    s = 1.0000001192092896f;
    s = -1.0000001192092896f;
    s = -0.9999998807907104f;
    s = 0.0f;
    d = 1.1920928955078125e-07;
}
static const u32 fn_1_E39F0_fzgx_pool_table2[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.0f;
    s = 1.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table4[1] = {0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 0.5f;
    s = 10.0f;
    s = 182.04444885253906f;
    d = 4503599627370496.0;
    s = -0.0027222223579883575f;
}
static const u32 fn_1_E39F0_fzgx_pool_table6[9] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.58738019107841e-05f;
    s = 1.5f;
    s = -1.1920928955078125e-07f;
    s = 1.1920928955078125e-07f;
    d = 4503601774854144.0;
    s = 60.0f;
    s = 1000000.0f;
    s = 250000.0f;
    s = 20.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table8[6] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.009999999776482582f;
    s = 0.009999999776482582f;
    s = -1.0099999904632568f;
    s = 9.999999747378752e-05f;
}
static const u32 fn_1_E39F0_fzgx_pool_table10[3] = {0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.9900000095367432f;
    s = 2.0f;
    s = -0.0f;
    d = 216.0;
    d = 3.1415927410125732;
    d = 4.0;
    d = 60.0;
    s = 1.0099999904632568f;
    s = 0.05000000074505806f;
    s = 1.0010000467300415f;
    s = 0.8999999761581421f;
    s = 3.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table12[6] = {0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.800000011920929f;
    s = 0.0016666667070239782f;
    s = 0.30000001192092896f;
    s = 0.01666666753590107f;
    s = 10000000.0f;
    s = 5000000.0f;
    s = 100.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table14[43] = {0x00000000, 0x3F800000, 0x00000000, 0x01060002, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x00FE0001, 0x005800A6, 0x005800A6, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005A00A8, 0x005C00A8, 0x01000002, 0x005F00A8, 0x005C00A8, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x01020002, 0x00020103, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.01745329238474369f;
    s = -3.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table16[8] = {0x40400000, 0xC0400000, 0x40400000, 0x41200000, 0x3F000000, 0x3F000000, 0x3F000000, 0x3F000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 224.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table18[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 240.0f;
    s = 255.0f;
    s = 640.0f;
    s = 480.0f;
    s = 1.2705882787704468f;
}
static const u32 fn_1_E39F0_fzgx_pool_table20[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"


typedef struct Obj_1A8 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[2];
    s16 unk_E;
    u8 pad_10[0x128];
    u64 unk_138;
    u8 pad_140[0x1A8 - 0x140];
} Obj_1A8;


void fn_1_E39F0(void) {

    if (lbl_1_bss_7AEB8.unk_0 & (1U << 31)) {
        LocalStruct sp8 = lbl_1_rodata_26F8;
        sp8.unk_4 = (320.0f);
        sp8.unk_8 = (240.0f);
        sp8.unk_C = (255.0f);
        sp8.unk_10 *= ((640.0f) / lbl_1_bss_7AEB8.unk_240);
        sp8.unk_14 *= ((480.0f) / lbl_1_bss_7AEB8.unk_242);
        if (fn_1_A5DC4()) {
            sp8.unk_10 *= (1.27058828f);
            sp8.unk_14 *= (1.27058828f);
        }
        sp8.unk_38 = fn_1_E39F0_fzgx_pool_table18[0];
        sp8.unk_2C = (0.5f);
        sp8.unk_30 = 10;
        fn_1_4E92C(&sp8, lbl_1_bss_7AEB8.unk_244,
                   lbl_1_bss_7AEB8.unk_240, lbl_1_bss_7AEB8.unk_242,
                   (void *)lbl_1_bss_7AEB8.unk_270);
    }

    fn_1_9C724();
    {
        s16 i;
        for (i = 0; i < 6; i++) {
            s16 count = fn_1_E5430(i);
            Obj_1A8 *obj = fn_1_E54A8(i, 0);
            if (obj != NULL && obj->unk_A == 4 &&
#ifndef __MWERKS__
                COLI_HDR->sub54 != NULL && (u32)obj->unk_E < (u32)COLI_HDR->sub54Count && /* host only: no placed objects, retail reads low memory */
#endif
                (obj->unk_138 & (0x800ULL << 32))) {
                fn_80077E0C(COLI_HDR->sub54[obj->unk_E].unk_8->frames->object);
                fn_80076134();
            }
            obj = fn_1_E54A8(i, 0);
            {
                s16 j;
                for (j = 0; j < count; j++, obj++) {
                    if (obj->unk_138 & (0x800ULL << 32)) {
                        PHYS_DD890_CALL(obj);
                    }
                }
            }
        }
    }
    fn_1_9CC40();
}
/* fzgx:end fn_1_E39F0 */

/* fzgx:begin fn_1_E3C38 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -1.0f;
}
static const u32 fn_1_E3C38_fzgx_pool_table1[5] = {0x3F7FFFFE, 0x3F800001, 0xBF800001, 0xBF7FFFFE, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_1_E3C38_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.1920928955078125e-07;
    s = 0.0f;
}
static const u32 fn_1_E3C38_fzgx_pool_table2[1] = {0x40A00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_E3C38_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
}
static const u32 fn_1_E3C38_fzgx_pool_table3[2] = {0x00FF00FF, 0x3DCCCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_1_E3C38_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.5f;
}
static const u32 fn_1_E3C38_fzgx_pool_table4[4] = {0x41200000, 0x43360B61, 0x43300000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_E3C38_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.0027222223579883575f;
}
static const u32 fn_1_E3C38_fzgx_pool_table5[44] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x38C90FDB, 0x3FC00000, 0xB4000000, 0x34000000, 0x43300000, 0x80000000, 0x42700000, 0x49742400, 0x48742400, 0x41A00000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0xBC23D70A, 0x3C23D70A, 0xBF8147AE, 0x38D1B717, 0x00000000, 0x3F800000, 0x00000000, 0x3F7D70A4, 0x40000000, 0x80000000, 0x406B0000, 0x00000000, 0x400921FB, 0x60000000, 0x40100000, 0x00000000, 0x404E0000, 0x00000000, 0x3F8147AE};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_1_E3C38_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.05000000074505806f;
}
static const u32 fn_1_E3C38_fzgx_pool_table6[77] = {0x3F8020C5, 0x3F666666, 0x40400000, 0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000, 0x3F4CCCCD, 0x3ADA740E, 0x3E99999A, 0x3C888889, 0x4B189680, 0x4A989680, 0x42C80000, 0x00000000, 0x3F800000, 0x00000000, 0x01060002, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x00FE0001, 0x005800A6, 0x005800A6, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005A00A8, 0x005C00A8, 0x01000002, 0x005F00A8, 0x005C00A8, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x01020002, 0x00020103, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x3C8EFA35, 0xC0400000, 0x40400000, 0xC0400000, 0x40400000, 0x41200000, 0x3F000000, 0x3F000000, 0x3F000000, 0x3F000000, 0x43A00000, 0x43600000, 0x00000000, 0x43700000, 0x437F0000, 0x44200000, 0x43F00000, 0x3FA2A2A3};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E3C38_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_E3C38_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

static inline f32 fn_1_E3C38_len2(E3C38Vec *v) {
    f32 x = v->x;
    f32 sq = FZGX_FMULS(x, x);
    f32 y = v->y;
    f32 z = v->z;

    sq = FZGX_FMADDS(y, y, sq);
    sq = FZGX_FMADDS(z, z, sq);
    return sq;
}

/* as fn_1_DE180_dot (bg_for.c); the views keep the loads as real locals, as retail's allocation needs */
static inline f32 fn_1_E3C38_dot(E3C38Vec *a, E3C38Vec *b) {
    f32 result;
    f32 ax;
    f32 bx;
    f32 ay;
    f32 by;
    f32 az;
    f32 bz;

    ax = *(volatile f32 *)&a->x;  /* fzgx-allow: S2 volatile view keeps the verified load order */
    bx = *(volatile f32 *)&b->x;  /* fzgx-allow: S2 volatile view keeps the verified load order */
    ay = *(volatile f32 *)&a->y;  /* fzgx-allow: S2 volatile view keeps the verified load order */
    by = *(volatile f32 *)&b->y;  /* fzgx-allow: S2 volatile view keeps the verified load order */
    az = a->z;
    bz = b->z;
    result = FZGX_FMULS(ax, bx);
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

/* out = a x b, all inputs read before the stores; read order as fn_1_DE180_cross (bg_for.c), b->y last */
static inline void fn_1_E3C38_cross(E3C38Vec *a, E3C38Vec *b, E3C38Vec *out) {
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 by;
    f32 bz = b->z;
    f32 ax = a->x;
    f32 x;
    f32 y;
    f32 z;

    by = b->y;
    y = FZGX_FMULS(az, bx);
    FZGX_MSUB_EQ(y, ax, bz);
    z = FZGX_FMULS(ax, by);
    FZGX_MSUB_EQ(z, ay, bx);
    x = FZGX_FMULS(ay, bz);
    FZGX_MSUB_EQ(x, az, by);
    out->x = x;
    out->y = y;
    out->z = z;
}

/* acc += v * s, through tmp */
static inline void fn_1_E3C38_scale_add(E3C38Vec *acc, E3C38Vec *v, f32 s, E3C38Vec *tmp) {
    psvec_scale(v, s, tmp);
    psvec_add(acc, tmp, acc);
}

static inline f32 fn_1_E3C38_min1(f32 x) {
    if (x < 1.0f) {
        return x;
    }
    return 1.0f;
}

static inline f32 fn_1_E3C38_max0(f32 x) {
    if (x > 0.0f) {
        return x;
    }
    return 0.0f;
}

/* fn_1_DFBBC for each machine against this object; in its own inline, retail's counter zero doubles as the
 * 64-bit mask zero (li r29,0) */
static inline void fn_1_E3C38_hit_cars(E3C38Obj *obj) {
    E3C38Car *car;
    s16 j;
    s16 n;

    n = fn_1_86624();
    if ((obj->unk_138 & 0x10) != 0) {
        return;
    }
    for (j = 0; j < n; j++) {
        car = fn_1_86254(j);
        if ((obj->unk_138 & 0x200000000ULL) == 0 || car->unk_474 != -1) {
            fn_1_DFBBC((DFBBCCar *)(void *)(car), (DFBBCObj *)(void *)(obj));
        }
    }
}

/* out = (a x b) x b, normalised; the same steps as fn_1_DE180_perp (bg_for.c) */
static inline void fn_1_E3C38_perp(E3C38Vec *a, E3C38Vec *b, E3C38Vec *out) {
    E3C38Vec *n = out;

    fn_1_E3C38_cross(a, b, out);
    fn_1_E3C38_cross(out, b, out);
    if (fn_1_E3C38_len2(out) > 0.0f) {
        lbl_8006D668(n);
    }
}

static inline void fn_1_E3C38_flip(E3C38Vec *v) {
    psvec_scale(v, -1.0f, v);
}

static inline void fn_1_E3C38_bounce(E3C38Obj *obj, E3C38Vec *v, E3C38Vec *c, f32 len, f32 side) {
    fn_80008BA8(v, &obj->unk_2C, 12);
    fn_1_E3C38_perp(v, &obj->unk_11C, c);
    if (!(fn_1_E3C38_dot(v, c) > 0.0f)) {
        fn_1_E3C38_flip(c);
    }
    psvec_scale(c, len * side, c);
    fn_80008BA8(&obj->unk_2C, c, 12);
}

/* the second pass's per-object step; inlined below a raised size limit, as retail inlines it (its scale
 * factors expand after the respawn scale, which gives retail's saved-FPR order) */
#pragma inline_max_size(2000)
static inline void fn_1_E3C38_move(E3C38Obj *obj) {
    f32 len;
    f32 dot;
    f32 push;
    f32 side;
    f32 k;
    E3C38Vec v;
    E3C38Vec tmp;
    E3C38Vec c;
    E3C38Vec f;
    E3C38Vec s;
    E3C38Vec g;

    if ((obj->unk_138 & 0x1000000000ULL) != 0) {
        fn_1_DE9C4((struct fn_1_DE9C4_Arg0 *)(void *)(obj));
    } else if (obj->unk_54.y < -10000.0f) {
        obj->unk_138 |= 3;
    } else {
        if ((obj->unk_138 & 8) == 0) {
            fn_1_E3C38_scale_add(&obj->unk_2C, &obj->unk_128, -0.0027222223579883575f * obj->unk_1C, &g);
        }
        if (0.0f != obj->unk_28 && (obj->unk_138 & 0x100) == 0) {
            fn_1_E3C38_scale_add(&obj->unk_2C, &obj->unk_44, -obj->unk_28, &f);
            fn_1_E3C38_scale_add(&obj->unk_6C, &obj->unk_6C, -fn_1_E3C38_min1(obj->unk_28 / obj->unk_1C), &s);
        }
        fn_1_DE4B0((DE4B0Obj *)(void *)(obj), &obj->unk_11C);
        if ((obj->unk_138 & 0x8000) != 0) {
            len = lbl_8006D0B4(fn_1_E3C38_len2(&obj->unk_2C));
            if ((obj->unk_138 & 0x10000000) == 0 || 0.0f != len) {
                dot = lbl_8006D534(&obj->unk_2C, &obj->unk_11C);
                if (!(dot > 0.0f)) {
                    /* fzgx-allow: S2 volatile view keeps the verified load order */
                    k = -(((obj->unk_138 & 0x10000000) != 0) ? *(volatile f32 *)&obj->unk_20 : obj->unk_24);
                    push = dot * (k * len);
                    side = lbl_8006D0B4(1.0f - FZGX_FMULS_CAST(dot, dot));
                    fn_1_E3C38_bounce(obj, &v, &c, len, side);
                    if ((obj->unk_138 & 0x10000000) != 0) {
                        lbl_8006D5F0(&obj->unk_2C, &tmp, -push);
                    } else {
                        lbl_8006D5F0(&obj->unk_44, &tmp, -push);
                    }
                    psvec_add(&tmp, &obj->unk_2C, &obj->unk_2C);
                }
            }
        }
        if ((obj->unk_138 & 0x2000) == 0) {
            fn_1_E3C38_scale_add(&obj->unk_44, &obj->unk_2C, 1.0f / obj->unk_1C, &obj->unk_38);
        }
    }
}

void fn_1_E3C38(E3C38Obj *objs, s16 count) {
    E3C38Obj *cur;
    E3C38Obj *p;
    E3C38Obj *obj;
    E3C38Car *car;
    s16 i2;
    s16 i;
    s16 j;
    s32 found;
    E3C38Vec d;
    E3C38Vec h;
    E3C38Vec up;

    if (count <= 0) {
        return;
    }

    for (cur = objs, i = 0; i < count; cur++, i++) {
        cur->unk_148 = 0;
        if ((cur->unk_138 & 2) == 0) {
            if ((cur->unk_138 & 0x40000000) != 0) {
                cur->unk_14C = lbl_801A66A0;
            }
            if (lbl_801A66A0 - cur->unk_14C > 4) {
                cur->unk_138 &= ~0x8000ULL;
                cur->unk_138 &= ~0x8000000ULL;
            }
            if ((cur->unk_138 & 0x8000) != 0) {
                cur->unk_150 = lbl_801A66A0;
            }
            if (lbl_801A66A0 - cur->unk_150 > 4) {
                cur->unk_138 &= ~0x100000000ULL;
            }
            if ((cur->unk_138 & 0x100000000ULL) == 0) {
                cur->unk_158 = 0;
            }
            cur->unk_138 &= ~0xE0000000ULL;
            cur->hit_car = 0;
            fn_80008BEC(&cur->unk_2C, 0, 12);
        }
        if ((cur->unk_138 & 2) == 0) {
            cur->unk_138 &= ~0x80ULL;
            cur->unk_138 &= ~0x400000ULL;
            cur->unk_138 &= ~0x100000ULL;
        }
    }

    for (cur = objs, j = 0; j < count; cur++, j++) {
        if ((cur->unk_138 & 2) != 0) {
            continue;
        }
        fn_1_E3C38_move(cur);
    }

    for (cur = objs, i = 0; i < count; cur++, i++) {
        if ((cur->unk_138 & 2) == 0) {
            fn_1_E1934((Fn1E1934Object *)(void *)(cur), (Fn1E1934Object *)(void *)(objs), count);
        }
    }

    for (p = objs, i2 = 0; i2 < count; p++, i2++) {
        if ((p->unk_138 & 2) != 0) {
            continue;
        }
        fn_1_E3C38_hit_cars(p);
    }

    for (cur = objs, i2 = 0; i2 < count; cur++, i2++) {
        if ((cur->unk_138 & 2) == 0) {
            fn_1_E07B8((fn_1_E07B8_Obj *)(void *)(cur));
        }
    }

    for (obj = objs, i2 = 0; i2 < count; obj++, i2++) {
        if ((obj->unk_138 & 2) != 0) {
            continue;
        }
        if ((obj->unk_138 & 0x2000) == 0) {
            fn_80008BA8(&obj->unk_60, &obj->unk_54, 12);
            obj->unk_50 = lbl_8006D0B4(fn_1_E3C38_len2(&obj->unk_44));
            if (__fabs(obj->unk_50) < 1.1920928955078125e-07) {
                obj->unk_138 |= 0x10000000;
                fn_1_E57FC(obj, 0);
            } else {
                obj->unk_138 &= ~0x10000000ULL;
                psvec_add(&obj->unk_54, &obj->unk_44, &obj->unk_54);
            }
            psvec_add(&obj->unk_78, &obj->unk_6C, &obj->unk_78);
        }
        if ((obj->unk_138 & 0x10000000000ULL) != 0) {
            if (obj->unk_C0 != -1) {
                if (lbl_801A66A0 - obj->unk_C0 > obj->unk_BC) {
                    obj->unk_4 = fn_1_E3C38_max0(obj->unk_4 - 0.05000000074505806f);
                }
                if (obj->unk_4 <= 0.0f) {
                    obj->unk_138 |= 0x10;
                    found = 1;
                    for (j = 0; j < fn_1_86624(); j++) {
                        car = fn_1_86254(j);
                        psvec_sub(&car->unk_7C, &obj->unk_94, &d);
                        if (fn_1_E3C38_len2(&d) < 22500.0f) {
                            found = 0;
                            break;
                        }
                    }
                    if ((obj->unk_138 & 0x20000000000ULL) != 0) {
                        if (found == 1) {
                            obj->unk_C0 = -1;
                            obj->unk_BC = 600;
                            if ((obj->unk_138 & 0x800) != 0) {
                                fn_1_E5988(obj, &obj->unk_94);
                                fn_1_E58CC(obj, &obj->unk_A0);
                            } else {
                                fn_1_E5988(obj, 0);
                                up = (E3C38Vec){0.0f, 1.0f, 0.0f};
                                fn_1_E58CC(obj, &up);
                            }
                            fn_80008BA8(obj->unk_100, obj->unk_AC, 16);
                            fn_1_E1A00((Fn1E1A00Object *)(void *)(obj), (u8 *)(void *)(lbl_1_data_3DE40));
                            if ((obj->unk_138 & 8) == 0) {
                                psvec_scale(&obj->unk_128, 0.5f * obj->unk_84, &h);
                                psvec_add(&obj->unk_54, &h, &obj->unk_54);
                                psvec_add(&obj->unk_60, &h, &obj->unk_60);
                            }
                        }
                    } else {
                        obj->unk_138 |= 3;
                    }
                }
            } else {
                obj->unk_4 = fn_1_E3C38_min1(0.05000000074505806f + obj->unk_4);
                if (obj->unk_4 >= 1.0f && (obj->unk_138 & 0x10) != 0) {
                    obj->unk_138 &= ~0x10ULL;
                }
            }
        }
        lbl_8006D7DC(&obj->unk_54);
        mathutil_mtxA_rotate_z((10430.3779296875f * obj->unk_78.z));
        mathutil_mtxA_rotate_y((10430.3779296875f * obj->unk_78.y));
        mathutil_mtxA_rotate_x((10430.3779296875f * obj->unk_78.x));
        lbl_8006E13C(obj->unk_F4);
        lbl_8006DB74(obj->unk_C4);
    }
}
#pragma inline_max_size reset
/* fzgx:end fn_1_E3C38 */

/* fzgx:begin fn_1_E49D4 */
void fn_1_E49D4(void) {
    s16 i;

    for (i = 0; i < 6; i++) {
        fn_1_E3C38(fn_1_E54A8(i, 0), fn_1_E5430(i));
    }
}
/* fzgx:end fn_1_E49D4 */

/* fzgx:begin fn_1_E4A38 */
typedef struct {
    u8 unk0[0x100];
    s32 value;
} Sig_fn_1_E573C_E573CObj;

struct D {
    u8 pad0[0x30];
    u32 unk_30[1];
    u8 pad1[0x1b0 - 0x34];
    u8 s1b0[8];
    u8 s1b8[8];
    u8 s1c0[4];
    u8 s1c4[0xc];
    u8 s1d0[0x10];
    u8 s1e0[0x10];
    u8 s1f0[0x10];
    u8 s200[0x10];
    u8 s210[0x10];
    u8 s220[8];
    u8 s228[8];
    u8 s230[8];
    u8 s238[8];
    u8 s240[8];
    u8 s248[0x10];
    u8 s258[8];
    u8 s260[8];
    u8 s268[8];
    u8 s270[0x10];
    u8 s280[8];
    u8 s288[0xc];
    u8 s294[8];
    u8 s29c[8];
    u8 s2a4[8];
    u8 s2ac[8];
    u8 s2b4[0xc];
    u8 s2c0[8];
    u8 s2c8[4];
    u8 s2cc[4];
};


/* lbl_1_data_3DC98's members sit in the separate objects lbl_1_data_3DE40 (strings) and lbl_1_data_3DCC8 (table). */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define PHYS_D_STR(p, field) ((p)->field)
#define PHYS_D_PTR30(p) ((p)->unk_30)
#else
FZGX_OWNER(lbl_1_data_3DE40);
FZGX_OWNER(lbl_1_data_3DCC8);
#define PHYS_D_STR(p, field) ((void)(p), lbl_1_data_3DE40__fzgx_owner + (__builtin_offsetof(struct D, field) - 0x1b0 + 8))
#define PHYS_D_PTR30(p) ((void)(p), (u32 *)lbl_1_data_3DCC8__fzgx_owner)
#endif

#pragma opt_propagation off
static inline u32 fn_1_E4A38_array_read_(u32 *array, s32 index) { return array[index]; }
static inline u32 * fn_1_E4A38_read_pointer(struct D * owner) { return PHYS_D_PTR30(owner); }
void fn_1_E4A38(uptr arg0, s16 arg1, s16 arg2, Cb arg3) {
    struct D *p_lbl_1_data_3DC98;
    u32 v0;
    u32 v1;
    u32 v2;
    s32 v3;
    s16 v4;
    u32 t24;
    f32 *fv;
    char loc_8[0x20];

    p_lbl_1_data_3DC98 = (struct D *)&(*((struct D *)&lbl_1_data_3DC98));
    if ((uptr)arg3 == (uptr)fn_1_4AE0C) {
        fn_1_496FC(arg1, arg2);
        fn_1_4955C(lbl_1_rodata_69CC, lbl_1_rodata_69CC);
    } else {
        if ((uptr)arg3 == (uptr)fn_1_A8DD4) {
            fn_1_A8EF8(arg1, arg2);
        }
    }
    v0 = *(u32 *)(arg0 + 316);
    if ((*(u64 *)((u8 *)arg0 + 312) & 0x20000) != 0) {
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s1b0), fn_1_E5724((void *)arg0));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s1b0), fn_1_E573C( (E573CObj *)((Sig_fn_1_E573C_E573CObj *)arg0)));
    } else {
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s1b8), fn_1_E5724((void *)arg0));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s1c4), fn_1_E4A38_array_read_(fn_1_E4A38_read_pointer(p_lbl_1_data_3DC98), fn_1_E572C((void *)arg0)));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s1d0), fn_1_E57A4((void *)arg0));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s1e0), fn_1_E57AC((void *)arg0));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s1f0), fn_1_E57B4((void *)arg0));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s200), fn_1_E57BC((void *)arg0));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s210), lbl_1_rodata_6808 * fn_1_E57EC((void *)arg0));
        fv = fn_1_E57CC((void *)arg0);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s220));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[0]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[1]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s230), fv[2]);
        fv = fn_1_E57D4((void *)arg0);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s238));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[0]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[1]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s230), fv[2]);
        fv = ((void *)fn_1_E5750( (u8 *)((void *)arg0)));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s240));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[0]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[1]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s230), fv[2]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s248), fn_1_E5758( (u8 *)((void *)arg0)));
        fv = ((void *)fn_1_E5748( (u8 *)((void *)arg0)));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s258));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[0]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[1]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s230), fv[2]);
        fv = fn_1_E57DC((void *)arg0);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s260));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[0]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[1]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s230), fv[2]);
        fv = ((void *)fn_1_E5760( (u8 *)((void *)arg0)));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s268));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[0]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), ((1)[fv]));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s230), ((2)[fv]));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s270), fn_1_E57E4((void *)arg0));
        fv = ((void *)fn_1_E5768( (u8 *)((void *)arg0)));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s280));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[0]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), fv[1]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s230), fv[2]);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s288), *(u32 *)(arg0 + 0x100));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s294));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), *(f32 *)(arg0 + 0x128));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s228), *(f32 *)(arg0 + 0x12c));
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s230), *(f32 *)(arg0 + 0x130));
        loc_8[0] = 0;
        v1 = *(u32 *)(arg0 + 316);
        if ((*(u64 *)((u8 *)arg0 + 312) & 0x80000000) != 0) {
            strcpy(loc_8, (const char *)PHYS_D_STR(p_lbl_1_data_3DC98, s29c));
        }
        v2 = *(u32 *)(arg0 + 316);
        if ((*(u64 *)(arg0 + 312) & 0x40000000) != 0) {
            strcat(loc_8, (const char *)PHYS_D_STR(p_lbl_1_data_3DC98, s2a4));
        }
        v0 = *(u32 *)(arg0 + 316);
        if ((*(u64 *)(arg0 + 312) & 0x20000000) != 0) {
            strcat(loc_8, (const char *)(PHYS_D_STR(p_lbl_1_data_3DC98, s2ac)));
        }
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s2b4), loc_8);
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s2c0));
        v3 = 0;
        while ((s16)v3 < 32) {
            t24 = fn_1_E57C4((void *)arg0);
            v4 = v3;
            if (((1 << v4) & t24) != 0) {
                arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s2c8), v4);
            }
            v3++;
        }
        arg3(PHYS_D_STR(p_lbl_1_data_3DC98, s2cc));
    }
}

#pragma opt_propagation reset
/* fzgx:end fn_1_E4A38 */

/* fzgx:begin fn_1_E50F0 */
void fn_1_E50F0(void *base, void *arg) {
    struct {
        f32 values[2];
        u32 pad[2];
    } locals;

    lbl_8006DCA4();
    fn_8006F828((char *)base + 0x54, (Vec3 *)locals.values, fn_1_A71AC());
    fn_1_E4A38((uptr)base, locals.values[0], locals.values[1], (Cb)arg);
}
/* fzgx:end fn_1_E50F0 */

/* fzgx:begin fn_1_E5164 */
typedef struct {
    f32 v0;
    f32 v1;
    f32 v2;
} Out;

typedef struct {
    u8 *v[47];
} Tab;

void fn_1_E5164(void *arg0, void *arg1) {
    Out out;
    struct { s16 value; } i;
    Tab tab;
    s16 v1;
    s16 v0;

    lbl_8006DCA4();
    fn_8006F828((u8 *)arg0 + 0x54, (Vec3 *)&out.v0, fn_1_A71AC());
    v1 = out.v1;
    v0 = out.v0;
    tab = *(Tab *)&lbl_1_rodata_69D0;

    if (arg1 == fn_1_4AE0C) {
        fn_1_496FC(v0, v1);
        fn_1_4955C(lbl_1_rodata_69CC, lbl_1_rodata_69CC);
    } else if (arg1 == fn_1_A8DD4) {
        fn_1_A8EF8(v0, v1);
    }

    for (i.value = 0; i.value < 0x40; i.value++) {
        if (((Obj *)arg0)->flags & (1 << i.value)) {
            ((void (*)(void *, u8 *, ...))arg1)(&lbl_1_data_3E150, tab.v[i.value]);
        }
    }
}
/* fzgx:end fn_1_E5164 */

/* fzgx:begin fn_1_E52F8 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -1.0f;
    s = 0.9999998807907104f;
    s = 1.0000001192092896f;
    s = -1.0000001192092896f;
    s = -0.9999998807907104f;
    s = 0.0f;
    d = 1.1920928955078125e-07;
}
static const u32 fn_1_E52F8_fzgx_pool_table2[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.0f;
    s = 1.0f;
}
static const u32 fn_1_E52F8_fzgx_pool_table4[1] = {0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 0.5f;
    s = 10.0f;
    s = 182.04444885253906f;
    d = 4503599627370496.0;
    s = -0.0027222223579883575f;
}
static const u32 fn_1_E52F8_fzgx_pool_table6[9] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.58738019107841e-05f;
    s = 1.5f;
    s = -1.1920928955078125e-07f;
    s = 1.1920928955078125e-07f;
    d = 4503601774854144.0;
    s = 60.0f;
    s = 1000000.0f;
    s = 250000.0f;
    s = 20.0f;
}
static const u32 fn_1_E52F8_fzgx_pool_table8[6] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.009999999776482582f;
    s = 0.009999999776482582f;
    s = -1.0099999904632568f;
    s = 9.999999747378752e-05f;
}
static const u32 fn_1_E52F8_fzgx_pool_table10[3] = {0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.9900000095367432f;
    s = 2.0f;
    s = -0.0f;
    d = 216.0;
    d = 3.1415927410125732;
    d = 4.0;
    d = 60.0;
    s = 1.0099999904632568f;
    s = 0.05000000074505806f;
    s = 1.0010000467300415f;
    s = 0.8999999761581421f;
    s = 3.0f;
}
static const u32 fn_1_E52F8_fzgx_pool_table12[6] = {0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.800000011920929f;
    s = 0.0016666667070239782f;
    s = 0.30000001192092896f;
    s = 0.01666666753590107f;
    s = 10000000.0f;
    s = 5000000.0f;
    s = 100.0f;
}
static const u32 fn_1_E52F8_fzgx_pool_table14[43] = {0x00000000, 0x3F800000, 0x00000000, 0x01060002, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x00FE0001, 0x005800A6, 0x005800A6, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005A00A8, 0x005C00A8, 0x01000002, 0x005F00A8, 0x005C00A8, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x01020002, 0x00020103, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.01745329238474369f;
    s = -3.0f;
}
static const u32 fn_1_E52F8_fzgx_pool_table16[8] = {0x40400000, 0xC0400000, 0x40400000, 0x41200000, 0x3F000000, 0x3F000000, 0x3F000000, 0x3F000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 224.0f;
}
static const u32 fn_1_E52F8_fzgx_pool_table18[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 240.0f;
    s = 255.0f;
    s = 640.0f;
    s = 480.0f;
    s = 1.2705882787704468f;
}
static const u32 fn_1_E52F8_fzgx_pool_table20[3] = {0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_1_E52F8_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E52F8_fzgx_pool_prime21(void) {
    volatile f32 s; volatile f32 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -10000.0f;
    s = 22500.0f;
    s = 10430.3779296875f;
    s = 0.4000000059604645f;
}
#pragma section code_type ".text"


void fn_1_E52F8(Sig_fn_1_E52F8_Arg *arg0, void (*fmt)(const char *, ...))
{
    Sig_fn_8006F828_Fn8006F828Data v;
    s16 b;
    s16 a;

    lbl_8006DCA4();
    fn_8006F828(arg0->unk_54, (Vec3 *)&v, fn_1_A71AC());
    b = v.value1;
    a = v.value0;
    if (fmt == fn_1_4AE0C) {
        fn_1_496FC(a, b);
        fn_1_4955C(0.4f, 0.4f);
    } else if (fmt == fn_1_A8DD4) {
        fn_1_A8EF8(a, b);
    }
    if (__fabsf(arg0->unk_50) < 1.1920928955078125e-07) {
        return;
    }
    fmt((const char *)lbl_1_data_3E154, 216.0 * arg0->unk_50);
    fmt((const char *)lbl_1_data_3E160, arg0->unk_50);
}
/* fzgx:end fn_1_E52F8 */

/* fzgx:begin fn_1_E5430 */
s16 fn_1_E5430(s16 index) {
    Obj_1_bss_7AE88 *obj = &lbl_1_bss_7AE88;

    switch (index) {
    case 0:
        return obj->unk_4;
    case 1:
        return obj->unk_C;
    case 2:
        return obj->unk_14;
    case 3:
        return obj->unk_1C;
    case 4:
        return obj->unk_24;
    case 5:
        return obj->unk_2C;
    default:
        return -1;
    }
}
/* fzgx:end fn_1_E5430 */

/* fzgx:begin fn_1_E54A8 */
#ifndef __MWERKS__
/* A group type outside 0..5 (story event scripts name the group): retail dereferences NULL there and reads or writes low memory */
static PhysElem fzgx_phys_scratch;
#endif

void * fn_1_E54A8(s16 type, s16 index) {
    Obj_1_bss_7AE88 *base = &lbl_1_bss_7AE88;

    switch (type) {
    case 0:
        return (void *)(base->unk_0 + index * sizeof(PhysElem));
    case 1:
        return (void *)(base->unk_8 + index * sizeof(PhysElem));
    case 2:
        return ((char *)base->unk_10 + index * sizeof(PhysElem));
    case 3:
        return (void *)(base->unk_18 + index * sizeof(PhysElem));
    case 4:
        return (void *)(base->unk_20 + index * sizeof(PhysElem));
    case 5:
        return (void *)(base->unk_28 + index * sizeof(PhysElem));
    default:
#ifdef __MWERKS__
        return (void *)0;
#else
        return &fzgx_phys_scratch;
#endif
    }
}
/* fzgx:end fn_1_E54A8 */

/* fzgx:begin fn_1_E5568 */
typedef struct { u8 pad[0x138]; u64 flags; u8 tail[0x68]; } E5568Entry;
static inline s16 E5568Count(s16 id, Obj_1_bss_7AE88 *p) {
 switch(id) {
 case 0: return p->unk_4;
 case 1: return p->unk_C;
 case 2: return p->unk_14;
 case 3: return p->unk_1C;
 case 4: return p->unk_24;
 case 5: return p->unk_2C;
 default: return -1;
 }
}
static inline E5568Entry *E5568Base(s16 id, Obj_1_bss_7AE88 *p) {
 switch(id) {
 case 0: return (E5568Entry *)p->unk_0;
 case 1: return (E5568Entry *)p->unk_8;
 case 2: return (E5568Entry *)p->unk_10;
 case 3: return (E5568Entry *)p->unk_18;
 case 4: return (E5568Entry *)p->unk_20;
 case 5: return (E5568Entry *)p->unk_28;
 default: return 0;
 }
}
static inline s16 E5568FlagCount(s16 id, Obj_1_bss_7AE88 *p, u64 mask, u64 zero) {
 s32 i;
 s16 count = 0;
 s16 n = E5568Count(id, p);
 E5568Entry *base = E5568Base(id, p);
 for(i = 0; (s16)i < n; i++, base++) {
  if((base->flags & mask) != zero) count++;
 }
 return count;
}
s16 fn_1_E5568(s16 id) {
 Obj_1_bss_7AE88 *p = &lbl_1_bss_7AE88;
 s16 total = E5568Count(id, p);
 s16 count = E5568FlagCount(id, p, 0x800000000ULL, 0);
 return count == -1 ? count : (s16)(total - count);
}
/* fzgx:end fn_1_E5568 */

/* fzgx:begin fn_1_E5724 */
s16 fn_1_E5724(void *base) {
    return *(s16 *)((char *)base + 0x8);
}
/* fzgx:end fn_1_E5724 */

/* fzgx:begin fn_1_E572C */
s16 fn_1_E572C(void *base) {
    return *(s16 *)((char *)base + 0xA);
}
/* fzgx:end fn_1_E572C */

/* fzgx:begin fn_1_E5734 */

// Returns the float at offset 4 of the object.
f32 fn_1_E5734(E5734Obj *self) {
    return self->value;
}
/* fzgx:end fn_1_E5734 */

/* fzgx:begin fn_1_E573C */
s16 fn_1_E573C(E573CObj *self) {
    return self->value;
}
/* fzgx:end fn_1_E573C */

/* fzgx:begin fn_1_E5748 */
// Returns a pointer to the member at offset 0x54.
u8 *fn_1_E5748(u8 *self) {
    return self + 0x54;
}
/* fzgx:end fn_1_E5748 */

/* fzgx:begin fn_1_E5750 */
// Returns a pointer to the member at offset 0x44.
u8 *fn_1_E5750(u8 *self) {
    return self + 0x44;
}
/* fzgx:end fn_1_E5750 */

/* fzgx:begin fn_1_E5758 */
f32 fn_1_E5758(u8 *self) {
    return *(f32 *)(self + 0x50);
}
/* fzgx:end fn_1_E5758 */

/* fzgx:begin fn_1_E5760 */
u8 *fn_1_E5760(u8 *self) {
    return self + 0x78;
}
/* fzgx:end fn_1_E5760 */

/* fzgx:begin fn_1_E5768 */
u8 *fn_1_E5768(u8 *self) {
    return self + 0xF4;
}
/* fzgx:end fn_1_E5768 */

/* fzgx:begin fn_1_E5770 */
struct fn_1_E5770_Arg0 {
    u8 pad_0[0x138];
    u64 unk_138;
};

s32 fn_1_E5770(struct fn_1_E5770_Arg0 *arg0, u64 mask) {
    return (arg0->unk_138 & mask) ? 1 : 0;
}
/* fzgx:end fn_1_E5770 */

/* fzgx:begin fn_1_E57A4 */
f32 fn_1_E57A4(void *base) {
    return *(f32 *)((char *)base + 0x18);
}
/* fzgx:end fn_1_E57A4 */

/* fzgx:begin fn_1_E57AC */
f32 fn_1_E57AC(void *base) {
    return *(f32 *)((char *)base + 0x1c);
}
/* fzgx:end fn_1_E57AC */

/* fzgx:begin fn_1_E57B4 */
f32 fn_1_E57B4(void *base) {
    return *(f32 *)((char *)base + 0x20);
}
/* fzgx:end fn_1_E57B4 */

/* fzgx:begin fn_1_E57BC */
f32 fn_1_E57BC(void *base) {
    return *(f32 *)((char *)base + 0x24);
}
/* fzgx:end fn_1_E57BC */

/* fzgx:begin fn_1_E57C4 */
u32 fn_1_E57C4(void *base) {
    return *(u32 *)((char *)base + 0x148);
}
/* fzgx:end fn_1_E57C4 */

/* fzgx:begin fn_1_E57CC */
void * fn_1_E57CC(void *base) {
    return (char *)base + 0x2c;
}
/* fzgx:end fn_1_E57CC */

/* fzgx:begin fn_1_E57D4 */
void * fn_1_E57D4(void *base) {
    return (char *)base + 0x38;
}
/* fzgx:end fn_1_E57D4 */

/* fzgx:begin fn_1_E57DC */
void * fn_1_E57DC(void *base) {
    return (char *)base + 0x6c;
}
/* fzgx:end fn_1_E57DC */

/* fzgx:begin fn_1_E57E4 */
f32 fn_1_E57E4(void *base) {
    return *(f32 *)((char *)base + 0x84);
}
/* fzgx:end fn_1_E57E4 */

/* fzgx:begin fn_1_E57EC */
f32 fn_1_E57EC(void *base) {
    return *(f32 *)((char *)base + 0x28);
}
/* fzgx:end fn_1_E57EC */

/* fzgx:begin fn_1_E57F4 */
void fn_1_E57F4(void *base, f32 value) {
    *(f32 *)((char *)base + 0x4) = value;
}
/* fzgx:end fn_1_E57F4 */

/* fzgx:begin fn_1_E57FC */
// Initializes the object's 12-byte value, clearing it or copying from the source.
void fn_1_E57FC(void *object, void *source) {
    if (source == 0) {
        fn_80008BEC((u8 *)object + 0x44, (int)(0), 0xc);
    } else {
        fn_80008BA8((u8 *)object + 0x44, source, 0xc);
    }
}
/* fzgx:end fn_1_E57FC */

/* fzgx:begin fn_1_E5840 */
// Clears or copies the object's 12-byte value at offset 0x78.
void fn_1_E5840(void *base, const void *value) {
    if (value == 0) {
        fn_80008BEC((char *)base + 0x78, (int)(0), 0xc);
    } else {
        fn_80008BA8((char *)base + 0x78, (void *)value, 0xc);
    }
}
/* fzgx:end fn_1_E5840 */

/* fzgx:begin fn_1_E5884 */
// Resets the object's three-component value or copies a replacement into it.
void fn_1_E5884(void *base, void *value) {
    if (value == 0) {
        f32 reset_value = lbl_1_rodata_67A8;

        *(f32 *)((char *)base + 0xfc) = reset_value;
        *(f32 *)((char *)base + 0xf8) = reset_value;
        *(f32 *)((char *)base + 0xf4) = reset_value;
    } else {
        fn_80008BA8((char *)base + 0xf4, value, 0xc);
    }
}
/* fzgx:end fn_1_E5884 */

/* fzgx:begin fn_1_E58CC */
// Copies the supplied three-word value, or the shared default when no value is provided.
void fn_1_E58CC(void *base, const void *value) {
    if (value == 0) {
        E3C38Vec default_value = lbl_1_rodata_6A8C;

        fn_80008BA8((char *)base + 0x128, &default_value, 0xc);
    } else {
        fn_80008BA8((char *)base + 0x128, (void *)value, 0xc);
    }
}
/* fzgx:end fn_1_E58CC */

/* fzgx:begin fn_1_E5930 */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: the u64 spelling drops two @N labels and renumbers the pooled literal (@318) */
void fn_1_E5930(base, unused, mask138, mask13c)
void *base;
u32 unused;
u32 mask138;
u32 mask13c;
{
    u32 value13c = *(u32 *)((char *)base + 0x13c);
    u32 value138 = *(u32 *)((char *)base + 0x138);
    *(u32 *)((char *)base + 0x13c) = value13c | mask13c;
    *(u32 *)((char *)base + 0x138) = value138 | mask138;
}
#else
void fn_1_E5930(void *base, u64 mask) {
    ((struct fn_1_E5770_Arg0 *)base)->unk_138 |= mask;
}
#endif
/* fzgx:end fn_1_E5930 */

/* fzgx:begin fn_1_E594C */
void fn_1_E594C(void *base, u64 mask) {
    ((struct fn_1_E5770_Arg0 *)base)->unk_138 &= ~mask;
}
/* fzgx:end fn_1_E594C */

/* fzgx:begin fn_1_E5970 */
void fn_1_E5970(void *base, f32 value) {
    *(f32 *)((char *)base + 0x18) = value;
}
/* fzgx:end fn_1_E5970 */

/* fzgx:begin fn_1_E5978 */
void fn_1_E5978(void *base, f32 value) {
    *(f32 *)((char *)base + 0x1c) = value;
}
/* fzgx:end fn_1_E5978 */

/* fzgx:begin fn_1_E5980 */
// fn_1_E5980: Store float value at offset 0x20 in base pointer
void fn_1_E5980(void *base, f32 value) {
    *(f32 *)((char *)base + 0x20) = value;
}
/* fzgx:end fn_1_E5980 */

/* fzgx:begin fn_1_E5988 */
void fn_1_E5988(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x54), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x54), value, 0xC);
    }

    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x60), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x60), value, 0xC);
    }
}
/* fzgx:end fn_1_E5988 */

/* fzgx:begin fn_1_E5A0C */
void fn_1_E5A0C(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x2C), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x2C), value, 0xC);
    }
}
/* fzgx:end fn_1_E5A0C */

/* fzgx:begin fn_1_E5A50 */
void fn_1_E5A50(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x38), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x38), value, 0xC);
    }
}
/* fzgx:end fn_1_E5A50 */

/* fzgx:begin fn_1_E5A94 */
void fn_1_E5A94(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x6C), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x6C), value, 0xC);
    }
}
/* fzgx:end fn_1_E5A94 */

/* fzgx:begin fn_1_E5AD8 */
void fn_1_E5AD8(void *base, f32 value) {
    *(f32 *)((char *)base + 0x28) = value;
}
/* fzgx:end fn_1_E5AD8 */

/* fzgx:begin fn_1_E5AE0 */
#pragma opt_common_subs off
void fn_1_E5AE0(s16 a, s16 b, f32 w, f32 h) {
    u32 flag = *(const u32 *)&lbl_1_rodata_6A98;
    E5AE0Vec o1;
    E5AE0Vec o2;
    s16 i;
    f32 xpos;
    f32 zpos;
    f32 stepx;
    f32 stepz;
    f32 cur;

    fn_1_57714(6);
    stepx = w / a;
    stepz = h / b;
    xpos = lbl_1_rodata_67B4[0] * -w;
    zpos = lbl_1_rodata_67B4[0] * -h;
    cur = xpos;
    for (i = 0; i < a + 1; i++) {
        fn_80008BEC(&o1, (int)(0), 0xC);
        fn_80008BEC(&o2, (int)(0), 0xC);
        o2.x = cur;
        o1.x = cur;
        o1.z = zpos;
        o2.z = -zpos;
        fn_1_5773C(&o1, &o2, (u8 *)&flag);
        cur += stepx;
    }
    for (i = 0; i < b + 1; i++) {
        fn_80008BEC(&o1, (int)(0), 0xC);
        fn_80008BEC(&o2, (int)(0), 0xC);
        o2.z = zpos;
        o1.z = zpos;
        o1.x = xpos;
        o2.x = -xpos;
        fn_1_5773C(&o1, &o2, (u8 *)&flag);
        zpos += stepz;
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_E5AE0 */

/* fzgx:begin fn_1_E5CC4 */
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one section
 * base; the fzgx_pool_gap_ objects span the retail data in between, which this function does not touch */
#ifdef __MWERKS__
u8 *fn_1_E5CC4__fzgx_obj_lbl_1_bss_7AE88;
s16 fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_4;
s16 fn_1_E5CC4__fzgx_pool_gap_7AE8E;
u8 *fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_8;
s16 fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_C;
s16 fn_1_E5CC4__fzgx_pool_gap_7AE96;
u8 *fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_10;
s16 fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_14;
s16 fn_1_E5CC4__fzgx_pool_gap_7AE9E;
u8 *fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_18;
s16 fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_1C;
s16 fn_1_E5CC4__fzgx_pool_gap_7AEA6;
u8 *fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_20;
s16 fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_24;
s16 fn_1_E5CC4__fzgx_pool_gap_7AEAE;
u8 *fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_28;
s16 fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_2C;
s16 fn_1_E5CC4__fzgx_pool_gap_7AEB6;
u8 fn_1_E5CC4__fzgx_pool_gap_7AEB8[0x294];
#else
#define fn_1_E5CC4__fzgx_obj_lbl_1_bss_7AE88 (*(u8 **)&lbl_1_bss_7AE88.unk_0)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_4 (lbl_1_bss_7AE88.unk_4)
#define fn_1_E5CC4__fzgx_pool_gap_7AE8E (*(s16 *)&lbl_1_bss_7AE88.pad_6)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_8 (*(u8 **)&lbl_1_bss_7AE88.unk_8)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_C (lbl_1_bss_7AE88.unk_C)
#define fn_1_E5CC4__fzgx_pool_gap_7AE96 (*(s16 *)&lbl_1_bss_7AE88.pad_E)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_10 (*(u8 **)&lbl_1_bss_7AE88.unk_10)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_14 (lbl_1_bss_7AE88.unk_14)
#define fn_1_E5CC4__fzgx_pool_gap_7AE9E (*(s16 *)&lbl_1_bss_7AE88.pad_16)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_18 (*(u8 **)&lbl_1_bss_7AE88.unk_18)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_1C (lbl_1_bss_7AE88.unk_1C)
#define fn_1_E5CC4__fzgx_pool_gap_7AEA6 (*(s16 *)&lbl_1_bss_7AE88.pad_1E)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_20 (*(u8 **)&lbl_1_bss_7AE88.unk_20)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_24 (lbl_1_bss_7AE88.unk_24)
#define fn_1_E5CC4__fzgx_pool_gap_7AEAE (*(s16 *)&lbl_1_bss_7AE88.pad_26)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_28 (*(u8 **)&lbl_1_bss_7AE88.unk_28)
#define fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_2C (lbl_1_bss_7AE88.unk_2C)
#define fn_1_E5CC4__fzgx_pool_gap_7AEB6 (*(s16 *)&lbl_1_bss_7AE88.pad_2E)
#define fn_1_E5CC4__fzgx_pool_gap_7AEB8 (*(u8 (*)[0x294])&lbl_1_bss_7AEB8)
#endif
#ifdef __MWERKS__
s16 fn_1_E5CC4__fzgx_obj_lbl_1_bss_7B14C;
s16 fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2;
E5CC4Vec fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4;
E5CC4Vec fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_10;
f32 fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_1C;
E5CC4Vec fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_20;
s16 fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2C;
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E5CC4__fzgx_obj_lbl_1_bss_7B14C (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x0))
#define fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2 (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x2))
#define fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4 (*(E5CC4Vec *)(lbl_1_bss_7B14C__fzgx_owner + 0x4))
#define fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_10 (*(E5CC4Vec *)(lbl_1_bss_7B14C__fzgx_owner + 0x10))
#define fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_1C (*(f32 *)(lbl_1_bss_7B14C__fzgx_owner + 0x1C))
#define fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_20 (*(E5CC4Vec *)(lbl_1_bss_7B14C__fzgx_owner + 0x20))
#define fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2C (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x2C))
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -1.0f;
}
static const u32 fn_1_E5CC4_fzgx_pool_table2[5] = {0x3F7FFFFE, 0x3F800001, 0xBF800001, 0xBF7FFFFE, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.1920928955078125e-07;
    s = 0.0f;
    s = 5.0f;
    s = 1.0f;
}
static const u32 fn_1_E5CC4_fzgx_pool_table4[2] = {0x00FF00FF, 0x3DCCCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.5f;
}
static const u32 fn_1_E5CC4_fzgx_pool_table6[1] = {0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
}
static const u32 fn_1_E5CC4_fzgx_pool_table8[2] = {0x43300000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.0027222223579883575f;
}
static const u32 fn_1_E5CC4_fzgx_pool_table10[13] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x38C90FDB, 0x3FC00000, 0xB4000000, 0x34000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_1_E5CC4_fzgx_pool_table12[29] = {0x42700000, 0x49742400, 0x48742400, 0x41A00000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0xBC23D70A, 0x3C23D70A, 0xBF8147AE, 0x38D1B717, 0x00000000, 0x3F800000, 0x00000000, 0x3F7D70A4, 0x40000000, 0x80000000, 0x406B0000, 0x00000000, 0x400921FB, 0x60000000, 0x40100000, 0x00000000, 0x404E0000, 0x00000000, 0x3F8147AE};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.05000000074505806f;
}
static const u32 fn_1_E5CC4_fzgx_pool_table14[2] = {0x3F8020C5, 0x3F666666};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.0f;
}
static const u32 fn_1_E5CC4_fzgx_pool_table16[56] = {0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000, 0x3F4CCCCD, 0x3ADA740E, 0x3E99999A, 0x3C888889, 0x4B189680, 0x4A989680, 0x42C80000, 0x00000000, 0x3F800000, 0x00000000, 0x01060002, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x00FE0001, 0x005800A6, 0x005800A6, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005A00A8, 0x005C00A8, 0x01000002, 0x005F00A8, 0x005C00A8, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x01020002, 0x00020103, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.01745329238474369f;
}
static const u32 fn_1_E5CC4_fzgx_pool_table18[22] = {0xC0400000, 0x40400000, 0xC0400000, 0x40400000, 0x41200000, 0x3F000000, 0x3F000000, 0x3F000000, 0x3F000000, 0x43A00000, 0x43600000, 0x00000000, 0x43700000, 0x437F0000, 0x44200000, 0x43F00000, 0x3FA2A2A3, 0x00000000, 0x3F800000, 0x00000000, 0xC61C4000, 0x46AFC800};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 10430.3779296875f;
}
static const u32 fn_1_E5CC4_fzgx_pool_table20[48] = {0x3ECCCCCD, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
/* the default-up image fn_1_E58CC copies, then fn_1_E5AE0's table head */
#ifdef __MWERKS__
const E5CC4Vec fn_1_E5CC4__lbl_1_rodata_6A8C = {0.0f, 1.0f, 0.0f};
#else
#define fn_1_E5CC4__lbl_1_rodata_6A8C lbl_1_rodata_6A8C
#endif
#pragma section code_type ".fzgxpool"
static const u32 fn_1_E5CC4_fzgx_pool_table90[4] = {0xFFFFFFFF, 0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_pool_keep90(void) { const u32 *volatile cp; cp = fn_1_E5CC4_fzgx_pool_table90; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_E5CC4_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_E5CC4__fzgx_obj_lbl_1_bss_7AE88;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_4;
    s = *(u8 *)&fn_1_E5CC4__fzgx_pool_gap_7AE8E;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_8;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_C;
    s = *(u8 *)&fn_1_E5CC4__fzgx_pool_gap_7AE96;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_10;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_14;
    s = *(u8 *)&fn_1_E5CC4__fzgx_pool_gap_7AE9E;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_18;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_1C;
    s = *(u8 *)&fn_1_E5CC4__fzgx_pool_gap_7AEA6;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_20;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_24;
    s = *(u8 *)&fn_1_E5CC4__fzgx_pool_gap_7AEAE;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_28;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7AE88__fzgx_offset_2C;
    s = *(u8 *)&fn_1_E5CC4__fzgx_pool_gap_7AEB6;
    s = *(u8 *)&fn_1_E5CC4__fzgx_pool_gap_7AEB8;
    s = *(u8 *)&fn_1_E5CC4__fzgx_obj_lbl_1_bss_7B14C;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_10;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_1C;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_20;
    s = *(u8 *)&fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2C;
}
#pragma section code_type ".text"
#pragma opt_propagation off

/* fn_1_E57FC, fn_1_E5988 and fn_1_E58CC, which retail inlines here */
static inline void E5CC4_set_vel(E5CC4Obj *obj, E5CC4Vec *value) {
    if (value == 0) {
        fn_80008BEC(&obj->unk_44, 0, 0xC);
    } else {
        fn_80008BA8(&obj->unk_44, value, 0xC);
    }
}

static inline void E5CC4_set_pos(E5CC4Obj *obj, E5CC4Vec *value) {
    if (value == 0) {
        fn_80008BEC(&obj->unk_54, 0, 0xC);
    } else {
        fn_80008BA8(&obj->unk_54, value, 0xC);
    }
    if (value == 0) {
        fn_80008BEC(&obj->unk_60, 0, 0xC);
    } else {
        fn_80008BA8(&obj->unk_60, value, 0xC);
    }
}

static inline void E5CC4_set_up(E5CC4Obj *obj, E5CC4Vec *value) {
    if (value == 0) {
        E5CC4Vec up = fn_1_E5CC4__lbl_1_rodata_6A8C;
        fn_80008BA8(&obj->unk_128, &up, 0xC);
    } else {
        fn_80008BA8(&obj->unk_128, value, 0xC);
    }
}

static inline s32 E5CC4_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

static inline void E5CC4_place(E5CC4Obj *e, f32 scale, s32 n) {
    e->unk_54.x = (f32)FZGX_FMULS(scale, (e->unk_8 % n)) - FZGX_FMULS(0.5f * scale, n);
    e->unk_54.y = scale * (e->unk_8 / (n * n));
    e->unk_54.z = (f32)FZGX_FMULS(scale, ((e->unk_8 % (n * n)) / n)) - FZGX_FMULS(0.5f * scale, n);
    fn_80008BA8(&e->unk_60, &e->unk_54, 0xC);
}

static inline f32 E5CC4_len2(E5CC4Vec *v) {
    f32 x = v->x;
    f32 sq = x * x;
    f32 y = v->y;
    f32 z = v->z;

    sq = FZGX_FMADDS(y, y, sq);
    sq = FZGX_FMADDS(z, z, sq);
    return sq;
}

static inline f32 E5CC4_dot(E5CC4Vec *a, E5CC4Vec *b) {
    f32 result;
    f32 ax;
    f32 bx;
    f32 ay;
    f32 by;
    f32 az;
    f32 bz;

    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

/* out = a x b, all inputs read before the stores */
static inline void E5CC4_cross(E5CC4Vec *a, E5CC4Vec *b, E5CC4Vec *out) {
    E5CC4Vec *v = b;
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = v->x;
    f32 by;
    f32 bz = v->z;
    f32 ax = a->x;
    f32 x;
    f32 y;
    f32 z;

    by = v->y;
    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 E5CC4_min1(f32 x) {
    if (x < 1.0f) {
        return x;
    }
    return 1.0f;
}

/* out = (a x b) x b, normalised */
static inline void E5CC4_perp(E5CC4Vec *a, E5CC4Vec *b, E5CC4Vec *out) {
    E5CC4Vec *n = out;

    E5CC4_cross(a, b, out);
    E5CC4_cross(out, b, out);
    if (E5CC4_len2(out) > 0.0f) {
        lbl_8006D668(n);
    }
}

/* c = the part of src along the surface, pointing the way src goes, scaled to len */
static inline void E5CC4_flip(E5CC4Vec *v) {
    psvec_scale(v, -1.0f, v);
}

static inline void E5CC4_deflect(E5CC4Vec *src, E5CC4Vec *up, E5CC4Vec *c, f32 len, f32 side) {
    E5CC4Vec v;

    fn_80008BA8(&v, src, 12);
    E5CC4_perp(&v, up, c);
    if (!(E5CC4_dot(&v, c) > 0.0f)) {
        E5CC4_flip(c);
    }
    psvec_scale(c, len * side, c);
}

static inline s32 E5CC4_stop(E5CC4Vec *v, f32 lim) {
    E5CC4Vec *p;

    if (lim < 0.0f) {
        return 0;
    }
    p = v;
    if (E5CC4_len2(v) <= lim * lim) {
        fn_80008BEC(p, 0, 12);
        return 1;
    }
    return 0;
}

/* signed distance of p above the plane through o with normal n */
static inline void E5CC4_plane_dist(E5CC4Vec *p, E5CC4Vec *o, E5CC4Vec *n, f32 *dist) {
    E5CC4Vec d;

    psvec_sub(p, o, &d);
    *dist = E5CC4_dot(&d, n);
}

/* height of the object above the floor plane */
static inline void E5CC4_floor_dist(E5CC4Obj *e, E5CC4Vec *n, f32 *dist) {
    E5CC4_plane_dist(&e->unk_54, (E5CC4Vec *)&lbl_1_data_3E184, n, dist);
}

#pragma inline_max_size(2000)
static inline void E5CC4_land(E5CC4Obj *e, E5CC4Vec *up, E5CC4Vec *push) {
    f32 lim;
    f32 dot;
    f32 side;
    f32 k;
    f32 len;
    E5CC4Vec n;
    E5CC4Vec c;

    psvec_add(&e->unk_54, push, &e->unk_54);
    lim = 0.05f * e->unk_18;
    if ((e->unk_138 & 0x8000) == 0) {
        dot = lbl_8006D534(&e->unk_44, up);
        if (!(dot > 0.0f)) {
            side = lbl_8006D0B4(1.0f - (f32)FZGX_FMULS(dot, dot));
            len = e->unk_50;
            k = len * -e->unk_18;
            fn_80008BA8(&n, up, 12);
            lbl_8006D5F0(&n, &n, k * dot);
            E5CC4_deflect(&e->unk_44, up, &c, len, side);
            if (E5CC4_stop(&n, lim) == 1) {
                e->unk_138 |= 0x8000;
                if ((e->unk_138 & 0x8000000) == 0) {
                    e->unk_138 |= 0x100000000ULL;
                }
            }
            psvec_add(&n, &c, &e->unk_44);
            psvec_scale(&e->unk_6C, 1.0f - e->unk_20, &e->unk_6C);
        }
    }
}

#pragma inline_max_size(2000)
static inline void E5CC4_move(E5CC4Obj *e) {
    f32 len;
    f32 dot;
    f32 push;
    f32 side;
    f32 k;
    E5CC4Vec tmp;
    E5CC4Vec c;
    E5CC4Vec f;
    E5CC4Vec s;
    E5CC4Vec g;

    if ((e->unk_138 & 8) == 0) {
        psvec_scale(&e->unk_128, -0.0027222223579883575f * e->unk_1C, &g);
        psvec_add(&e->unk_2C, &g, &e->unk_2C);
    }
    if (0.0f != e->unk_28 && (e->unk_138 & 0x100) == 0) {
        psvec_scale(&e->unk_44, -e->unk_28, &f);
        psvec_add(&e->unk_2C, &f, &e->unk_2C);
        psvec_scale(&e->unk_6C, -E5CC4_min1(e->unk_28 / e->unk_1C), &s);
        psvec_add(&e->unk_6C, &s, &e->unk_6C);
    }
    fn_1_DE4B0( (DE4B0Obj *)(void *)(e), (DE4B0Vec *)(E3C38Vec *)(&fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4));
    if ((e->unk_138 & 0x8000) != 0) {
        len = lbl_8006D0B4(E5CC4_len2(&e->unk_2C));
        if ((e->unk_138 & 0x10000000) == 0 || 0.0f != len) {
            dot = lbl_8006D534(&e->unk_2C, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4);
            if (!(dot > 0.0f)) {
                k = -(((e->unk_138 & 0x10000000) != 0) ? e->unk_20 : e->unk_24);
                push = dot * (k * len);
                side = lbl_8006D0B4(1.0f - (f32)FZGX_FMULS(dot, dot));
                E5CC4_deflect(&e->unk_2C, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4, &c, len, side);
                fn_80008BA8(&e->unk_2C, &c, 12);
                if ((e->unk_138 & 0x10000000) != 0) {
                    lbl_8006D5F0(&e->unk_2C, &tmp, -push);
                } else {
                    lbl_8006D5F0(&e->unk_44, &tmp, -push);
                }
                psvec_add(&tmp, &e->unk_2C, &e->unk_2C);
            }
        }
    }
    if ((e->unk_138 & 0x2000) == 0) {
        psvec_scale(&e->unk_2C, 1.0f / e->unk_1C, &e->unk_38);
        psvec_add(&e->unk_44, &e->unk_38, &e->unk_44);
    }
}

void fn_1_E5CC4(E5CC4Obj *objs, s16 count) {
    E5CC4Obj *p;
    E5CC4Obj *mover;
    E5CC4Obj *collider;
    E5CC4Obj *lander;
    E5CC4Obj *q;
    E5CC4Obj *e;
    s16 j;
    s16 i;
    E5CC4Vec hit2;
    E5CC4Vec hit;
    f32 mtx[3][4];
    s16 res;
    f32 dist;
    f32 r;
    E5CC4Vec *n;
    s32 touch;

    if (count <= 0) {
        return;
    }

    for (p = objs, i = 0; i < count; p++, i++) {
        p->unk_148 = 0;
        if ((p->unk_138 & 2) == 0) {
            if ((p->unk_138 & 0x40000000) != 0) {
                p->unk_14C = lbl_801A66A0;
            }
            if (lbl_801A66A0 - p->unk_14C > 4) {
                p->unk_138 &= ~0x8000ULL;
                p->unk_138 &= ~0x8000000ULL;
            }
            if ((p->unk_138 & 0x8000) != 0) {
                p->unk_150 = lbl_801A66A0;
            }
            if (lbl_801A66A0 - p->unk_150 > 4) {
                p->unk_138 &= ~0x100000000ULL;
            }
            if ((p->unk_138 & 0x100000000ULL) == 0) {
                p->unk_158 = 0;
            }
            p->unk_138 &= ~0xE0000000ULL;
            p->hit_car = 0;
            fn_80008BEC(&p->unk_2C, 0, 12);
        }
        if ((p->unk_138 & 2) == 0) {
            p->unk_138 &= ~0x80ULL;
            p->unk_138 &= ~0x400000ULL;
            p->unk_138 &= ~0x100000ULL;
        }
    }

    for (e = objs, j = 0; j < count; e++, j++) {
        if ((e->unk_138 & 2) == 0) {
            if ((lbl_1_bss_9F8[0].unk_2 >> 8) & 1) {
                fn_1_E1A00( (Fn1E1A00Object *)(void *)(e), (u8 *)(void *)(&lbl_1_data_3E190));
                E5CC4_place(e, 3.0f * (e->unk_84 * e->unk_F4.x), 5);
                e->unk_44.z = (E5CC4_rand() % 10) / 50.0f;
                e->unk_44.y = (E5CC4_rand() % 10) / 50.0f;
                e->unk_44.x = (E5CC4_rand() % 10) / 50.0f;
                e->unk_138 &= ~8ULL;
                e->unk_6C.x = 0.01745329238474369f * (E5CC4_rand() % 20 + 1);
                e->unk_6C.y = 0.01745329238474369f * (E5CC4_rand() % 20 + 1);
                e->unk_6C.z = 0.01745329238474369f * (E5CC4_rand() % 20 + 1);
            } else if ((lbl_1_bss_9F8[1].unk_0 >> 11) & 1) {
                fn_1_E1A00( (Fn1E1A00Object *)(void *)(e), (u8 *)(void *)(&lbl_1_data_3E190));
                e->unk_138 |= 8;
                E5CC4_place(e, 3.0f * (e->unk_84 * e->unk_F4.x), 5);
                if (fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2 != 0) {
                    fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2 = 0;
                }
            }
        }
    }

    for (mover = objs, i = 0; i < count; mover++, i++) {
        if ((mover->unk_138 & 2) != 0) {
            continue;
        }
        E5CC4_move(mover);
    }

    if (fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2 == 0) {
        E5CC4_set_vel(objs, 0);
        E5CC4_set_pos(objs, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_10);
    } else if (fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2 == 1) {
        lbl_8006D5F0(&fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_10, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_20,
                     -fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_1C);
        E5CC4_set_vel(objs, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_20);
        fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2 = 2;
    }

    for (collider = objs, i = 0; i < count; collider++, i++) {
        if ((collider->unk_138 & 2) == 0) {
            fn_1_E1934( (Fn1E1934Object *)(void *)(collider), (Fn1E1934Object *)(void *)(objs), count);
        }
    }

    for (lander = objs, i = 0; i < count; lander++, i++) {
        if ((lander->unk_138 & 2) != 0) {
            continue;
        }
        if ((lander->unk_138 & 0x10000) != 0) {
            E5CC4_set_up(lander, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4);
        }
        if (lander->unk_C != 1) {
            lbl_8006D7DC((E5CC4Vec *)&lbl_1_data_3E184);
            mathutil_mtxA_rotate_z(182.04444885253906f * fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_2C);
            lbl_8006DB74(mtx);
            n = &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4;
            r = lander->unk_84 * lander->unk_F4.x;
            E5CC4_floor_dist(lander, n, &dist);
            if (dist > r) {
                touch = 0;
            } else {
                psvec_scale(n, r - dist, &hit2);
                touch = 1;
            }
            if (touch == 1) {
                E5CC4_land(lander, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4, &hit2);
                lander->unk_138 |= 0x40000000;
            }
        } else {
            res = fn_1_DF2A4(&lander->unk_60, &lander->unk_54, lander->unk_C4, (E5CC4Vec *)&lbl_1_data_3E184, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4,
                             &hit, &lander->unk_88, lander->unk_1A0 * lander->unk_F4.x, lander->unk_1A4 * lander->unk_F4.y);
            if (res != 0) {
                lander->unk_138 |= 0x40000000;
                if (res != 3) {
                    lander->unk_138 |= 0x8000000;
                }
                E5CC4_land(lander, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4, &hit);
            }
        }
    }

    for (q = objs, i = 0; i < count; q++, i++) {
        if ((q->unk_138 & 2) != 0) {
            continue;
        }
        if ((q->unk_138 & 0x2000) == 0) {
            fn_80008BA8(&q->unk_60, &q->unk_54, 12);
            q->unk_50 = lbl_8006D0B4(E5CC4_len2(&q->unk_44));
            if (__fabs(q->unk_50) < 1.1920928955078125e-07) {
                q->unk_138 |= 0x10000000;
                E5CC4_set_vel(q, 0);
            } else {
                q->unk_138 &= ~0x10000000ULL;
                psvec_add(&q->unk_54, &q->unk_44, &q->unk_54);
            }
            psvec_add(&q->unk_78, &q->unk_6C, &q->unk_78);
        }
        lbl_8006D7DC(&q->unk_54);
        mathutil_mtxA_rotate_z((10430.3779296875f * q->unk_78.z));
        mathutil_mtxA_rotate_y((10430.3779296875f * q->unk_78.y));
        mathutil_mtxA_rotate_x((10430.3779296875f * q->unk_78.x));
        lbl_8006E13C(&q->unk_F4);
        lbl_8006DB74(q->unk_C4);
    }
}
#pragma inline_max_size reset
#pragma opt_propagation reset
/* fzgx:end fn_1_E5CC4 */

/* fzgx:begin fn_1_E733C */
#ifndef FZGX_POOL_6780_DECLARED
#ifdef __MWERKS__
extern f32 lbl_1_rodata_6780[236];
#else
extern f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
#endif
static inline f32 fn_1_E733C_operand(f32 right, f32 left) { return left * right; }
typedef struct {
    u8 pad_0[0x20];
    f32 zero;       /* 0x020: 0.0f */
    u8 pad_24[0xC];
    f32 tenth;      /* 0x030: 0.1f */
    u8 pad_34[0x4];
    f32 ten;        /* 0x038: 10.0f */
    u8 pad_3C[0x4C];
    f32 sixty;      /* 0x088: 60.0f */
#ifdef __MWERKS__
    u8 pad_8C[0x2A0];
    f32 neg_tenth;  /* 0x32C: -0.1f, lbl_1_rodata_6A98.at_14 */
#endif
} PhysPoolE733C;
#ifdef __MWERKS__
#define E733C_NEG_TENTH (pool->neg_tenth)
#else
#define E733C_NEG_TENTH PHYS_6A98_F32(at_14)
#endif

void fn_1_E733C(u8 *obj, s16 count) {
    const PhysPoolE733C *pool = (const PhysPoolE733C *)&lbl_1_rodata_6780;

    f32 f;
    s32 v;
    s32 t;
    s16 i;
    f = pool->zero;
    if (count == 0) {
        return;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].unk_10, 3) || PAD_BIT((&lbl_1_bss_9F8[0].unk_10)[10], 3)) {
        (lbl_1_bss_7B14C)[0] = ((s16 *)lbl_1_bss_7B14C)[0] - 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].unk_10, 2) || PAD_BIT((&lbl_1_bss_9F8[0].unk_10)[10], 2)) {
        (lbl_1_bss_7B14C)[0] = ((s16 *)lbl_1_bss_7B14C)[0] + 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].unk_10, 0) || PAD_BIT((&lbl_1_bss_9F8[0].unk_10)[10], 0)) {
        f = E733C_NEG_TENTH;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].unk_10, 1) || PAD_BIT((&lbl_1_bss_9F8[0].unk_10)[10], 1)) {
        f = pool->tenth;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].unk_0, 8) || PAD_BIT((&lbl_1_bss_9F8[0].unk_0)[10], 8)) {
        f = fn_1_E733C_operand(pool->ten, f);
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].unk_0, 9) || PAD_BIT((&lbl_1_bss_9F8[0].unk_0)[10], 9)) {
        f = f / pool->ten;
    }
    v = ((s16 *)lbl_1_bss_7B14C)[0];
    if (v > 4) {
        t = 0;
    } else {
        t = 4;
        if ((s16)v >= 0) {
            t = v;
        }
    }
    (lbl_1_bss_7B14C)[0] = t;
    for (i = 0; i < count;) {
        switch (((s16 *)lbl_1_bss_7B14C)[0]) {
        case 0:
            *(f32 *)(obj + 0x18) = *(f32 *)(obj + 0x18) + f;
            break;
        case 1:
            *(f32 *)(obj + 0x1C) = *(f32 *)(obj + 0x1C) + f;
            break;
        case 2:
            *(f32 *)(obj + 0x20) = *(f32 *)(obj + 0x20) + f;
            break;
        case 3:
            *(f32 *)(obj + 0x24) = *(f32 *)(obj + 0x24) + f;
            break;
        case 4:
            *(f32 *)(obj + 0x28) = *(f32 *)(obj + 0x28) + f / (pool->sixty);
            break;
        }
        i++;
        obj += sizeof(PhysElem);
    }
}
/* fzgx:end fn_1_E733C */

/* fzgx:begin fn_1_E7524 */
/* The fields lie in lbl_1_bss_7B14C (0x2C4 past lbl_1_bss_7AE88): outside MWCC the view starts there. */
#ifdef __MWERKS__
typedef struct {
    u8 pad_0[0x2C4];
    s16 unk_2C4;
    u8 pad_2C6[0x1A];
    f32 unk_2E0;
    u8 pad_2E4[0xC];
    s16 unk_2F0;
} PhysDebugState;
#define PHYS_DEBUG_STATE_BASE lbl_1_bss_7AE88
#else
typedef struct {
    s16 unk_2C4;
    u8 pad_2C6[0x1A];
    f32 unk_2E0;
    u8 pad_2E4[0xC];
    s16 unk_2F0;
} PhysDebugState;
#define PHYS_DEBUG_STATE_BASE lbl_1_bss_7B14C
#endif

typedef struct {
    u8 *v[5];
} PhysDebugWords;

/* the TU literal pool, read through one base like the other section objects */
typedef struct {
    u8 pad_0[0x24];
    f32 five;
    u8 pad_28[0xC];
    f32 half;
    f32 ten;
    u8 pad_3C[0x4C];
    f32 sixty;
    u8 pad_8C[0x4C];
    f64 d216;
#ifdef __MWERKS__
    u8 pad_E0[0x250];
    PhysDebugWords words;  /* lbl_1_rodata_6A98.at_18..at_28, string pointers */
    u32 color0;            /* lbl_1_rodata_6A98.at_2C */
    u32 color1;            /* lbl_1_rodata_6A98.at_30 */
    f32 f450;              /* lbl_1_rodata_6A98.at_34: 450.0f */
#endif
} PhysDebugPool;
#ifdef __MWERKS__
#define E7524_WORDS (pool->words)
#define E7524_COLOR0 (pool->color0)
#define E7524_COLOR1 (pool->color1)
#define E7524_F450 (pool->f450)
#else
#define E7524_WORDS (*(const PhysDebugWords *)&lbl_1_rodata_6A98.at_18)
#define E7524_COLOR0 (lbl_1_rodata_6A98.at_2C)
#define E7524_COLOR1 (lbl_1_rodata_6A98.at_30)
#define E7524_F450 PHYS_6A98_F32(at_34)
#endif

static u32 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_gap_0[12] = {0x50594C4F, 0x4E000000, 0x464C4147, 0x30000000, 0x524F434B, 0x00000000, 0x53524F43, 0x4B000000, 0x434F494E, 0x00000000, 0x4554414E, 0x4B000000}; /* fzgx-allow: A1 measured pool bytes and bindings */
#ifdef __MWERKS__
static union { struct { void *p_0[56]; u32 w_E0[72]; } r; u32 w[0x80]; } fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_unk_30 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {lbl_1_data_3DC98__fzgx_offset_0, lbl_1_data_3DCA0__fzgx_offset_0, lbl_1_data_3DCA8__fzgx_offset_0, lbl_1_data_3DCB0__fzgx_offset_0, lbl_1_data_3DCB8__fzgx_offset_0, lbl_1_data_3DCC0__fzgx_offset_0, fn_1_E1A00__fzgx_offset_90, fn_1_E1A00__fzgx_offset_1E4,
    fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4,
    fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1D4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4,
    fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4,
    fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_A0, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_50, fn_1_E1A00__fzgx_offset_1A4, fn_1_E1A00__fzgx_offset_1E4,
    fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_80, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_60, fn_1_E1A00__fzgx_offset_194, fn_1_E1A00__fzgx_offset_1E4,
    fn_1_E1A00__fzgx_offset_C0, fn_1_E1A00__fzgx_offset_1E4, fn_1_E1A00__fzgx_offset_184, fn_1_E1A00__fzgx_offset_1B4, fn_1_E1A00__fzgx_offset_1C4, fn_1_E1A00__fzgx_offset_70, fn_1_E1A00__fzgx_offset_B0, fn_1_E1A00__fzgx_offset_174},
    {0x46617670, 0x7772736E, 0x66745400, 0x70687973, 0x2E630000, 0x4C494753, 0x5F454E45, 0x42414C4C,
    0x30310000, 0x4C494753, 0x5F454E45, 0x52494E47, 0x30315F41, 0x5F4C4F44, 0x00000000, 0x4C494753,
    0x5F454E45, 0x52494E47, 0x30325F41, 0x5F4C4F44, 0x00000000, 0x4C494753, 0x5F454E45, 0x52494E47,
    0x30335F41, 0x5F4C4F44, 0x00000000, 0x504F4400, 0x454E454C, 0x494E4730, 0x31000000, 0x454E454C,
    0x494E4730, 0x32000000, 0x454E4546, 0x4C415348, 0x30310000, 0x49574100, 0x46617677, 0x72000000,
    0x2532640A, 0x00000000, 0x69642020, 0x3A202532, 0x640A0000, 0x74797065, 0x3A202573, 0x0A000000,
    0x65202020, 0x3A202535, 0x2E33660A, 0x00000000, 0x6D202020, 0x3A202535, 0x2E33660A, 0x00000000,
    0x75202020, 0x3A202535, 0x2E33660A, 0x00000000, 0x6D752020, 0x3A202535, 0x2E33660A, 0x00000000,
    0x6B202020, 0x3A202535, 0x2E33660A, 0x00000000, 0x46202020, 0x3A200000, 0x25352E33, 0x66200000}
}}; /* fzgx-allow: A1 measured pool bytes and bindings */
#else
/* The matching build copies retail .data here: lbl_1_data_3DCC8's six object-type names, then the
   jump table of fn_1_E1A00's switch (bg_for.c), which every other compiler builds from that switch.
   fn_1_E7524 reads only the name table. */
#include "rel/main_rel/data/lbl_1_data_3DCC8.h"
#define fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_unk_30 (*(struct { u8 *w[6]; } *)&lbl_1_data_3DCC8)
#endif
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s230[0x9C] = {0x25, 0x35, 0x2E, 0x33, 0x66, 0x0A, 0x00, 0x00, 0x61, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x00, 0x00, 0x76, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x00, 0x00, 0x6D, 0x61, 0x67, 0x76, 0x3A, 0x20, 0x25, 0x35, 0x2E, 0x33, 0x66, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x70, 0x6F, 0x73, 0x20, 0x3A, 0x20, 0x00, 0x00, 0x77, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x00, 0x00, 0x72, 0x6F, 0x74, 0x20, 0x3A, 0x20, 0x00, 0x00, 0x72, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x25, 0x35, 0x2E, 0x33, 0x66, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x73, 0x63, 0x6C, 0x20, 0x3A, 0x20, 0x00, 0x00, 0x73, 0x65, 0x63, 0x74, 0x3A, 0x20, 0x25, 0x33, 0x64, 0x0A, 0x00, 0x00, 0x6E, 0x6F, 0x72, 0x6D, 0x3A, 0x20, 0x00, 0x00, 0x43, 0x61, 0x72, 0x20, 0x00, 0x00, 0x00, 0x00, 0x53, 0x74, 0x67, 0x20, 0x00, 0x00, 0x00, 0x00, 0x50, 0x68, 0x79, 0x73, 0x20, 0x00, 0x00, 0x00, 0x48, 0x49, 0x54, 0x20, 0x3A, 0x20, 0x25, 0x73, 0x0A, 0x00, 0x00, 0x00, 0x63, 0x61, 0x72, 0x20, 0x3A, 0x00, 0x00, 0x00, 0x25, 0x64, 0x20, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s2cc[0x248] = {0x0A, 0x00, 0x00, 0x00, 0x4E, 0x4F, 0x44, 0x49, 0x53, 0x50, 0x00, 0x00, 0x4E, 0x4F, 0x43, 0x41, 0x4C, 0x43, 0x00, 0x00, 0x49, 0x4E, 0x46, 0x4F, 0x00, 0x00, 0x00, 0x00, 0x4E, 0x4F, 0x47, 0x52, 0x41, 0x56, 0x49, 0x54, 0x59, 0x00, 0x00, 0x00, 0x4E, 0x4F, 0x43, 0x4F, 0x4C, 0x49, 0x5F, 0x43, 0x41, 0x52, 0x00, 0x00, 0x4E, 0x4F, 0x43, 0x4F, 0x4C, 0x49, 0x5F, 0x53, 0x54, 0x47, 0x00, 0x00, 0x4E, 0x4F, 0x43, 0x4F, 0x4C, 0x49, 0x5F, 0x50, 0x48, 0x59, 0x53, 0x00, 0x44, 0x49, 0x53, 0x50, 0x56, 0x45, 0x43, 0x00, 0x4E, 0x4F, 0x41, 0x49, 0x52, 0x00, 0x00, 0x00, 0x49, 0x4E, 0x46, 0x43, 0x41, 0x52, 0x00, 0x00, 0x43, 0x41, 0x52, 0x48, 0x49, 0x54, 0x5F, 0x56, 0x41, 0x4E, 0x49, 0x53, 0x48, 0x00, 0x00, 0x00, 0x42, 0x59, 0x5F, 0x43, 0x4F, 0x4C, 0x49, 0x44, 0x41, 0x54, 0x41, 0x00, 0x46, 0x4C, 0x47, 0x5F, 0x49, 0x4E, 0x46, 0x4F, 0x00, 0x00, 0x00, 0x00, 0x53, 0x54, 0x4F, 0x50, 0x00, 0x00, 0x00, 0x00, 0x43, 0x48, 0x4B, 0x5F, 0x42, 0x59, 0x43, 0x4F, 0x4C, 0x00, 0x00, 0x00, 0x4C, 0x41, 0x4E, 0x44, 0x00, 0x00, 0x00, 0x00, 0x55, 0x50, 0x44, 0x5F, 0x4C, 0x4F, 0x41, 0x44, 0x5F, 0x4E, 0x52, 0x4D, 0x00, 0x00, 0x00, 0x00, 0x49, 0x44, 0x5F, 0x53, 0x45, 0x43, 0x54, 0x5F, 0x44, 0x49, 0x53, 0x50, 0x00, 0x00, 0x00, 0x00, 0x4E, 0x4F, 0x53, 0x45, 0x4E, 0x54, 0x00, 0x00, 0x53, 0x45, 0x4E, 0x54, 0x00, 0x00, 0x00, 0x00, 0x43, 0x4F, 0x4C, 0x49, 0x5F, 0x44, 0x49, 0x53, 0x50, 0x00, 0x00, 0x00, 0x44, 0x49, 0x53, 0x50, 0x5F, 0x56, 0x45, 0x4C, 0x4F, 0x43, 0x49, 0x54, 0x59, 0x00, 0x00, 0x00, 0x44, 0x49, 0x53, 0x50, 0x5F, 0x4E, 0x4F, 0x52, 0x4D, 0x41, 0x4C, 0x00, 0x4E, 0x4F, 0x43, 0x4F, 0x4C, 0x49, 0x5F, 0x53, 0x45, 0x4E, 0x54, 0x00, 0x55, 0x53, 0x45, 0x5F, 0x54, 0x52, 0x4E, 0x53, 0x4C, 0x00, 0x00, 0x00, 0x4F, 0x42, 0x45, 0x59, 0x5F, 0x42, 0x47, 0x5F, 0x4F, 0x50, 0x00, 0x00, 0x44, 0x49, 0x46, 0x5F, 0x53, 0x45, 0x43, 0x54, 0x5F, 0x4F, 0x4B, 0x00, 0x53, 0x54, 0x41, 0x42, 0x4C, 0x45, 0x00, 0x00, 0x53, 0x54, 0x41, 0x59, 0x00, 0x00, 0x00, 0x00, 0x48, 0x49, 0x54, 0x5F, 0x50, 0x48, 0x59, 0x53, 0x00, 0x00, 0x00, 0x00, 0x48, 0x49, 0x54, 0x5F, 0x53, 0x54, 0x47, 0x00, 0x48, 0x49, 0x54, 0x5F, 0x43, 0x41, 0x52, 0x00, 0x4C, 0x41, 0x4E, 0x44, 0x32, 0x53, 0x54, 0x41, 0x4E, 0x44, 0x00, 0x00, 0x43, 0x4F, 0x4C, 0x49, 0x5F, 0x50, 0x5F, 0x43, 0x41, 0x52, 0x00, 0x00, 0x4F, 0x55, 0x54, 0x4F, 0x46, 0x5F, 0x43, 0x4C, 0x49, 0x50, 0x00, 0x00, 0x47, 0x45, 0x54, 0x00, 0x4F, 0x42, 0x45, 0x59, 0x5F, 0x53, 0x54, 0x43, 0x4F, 0x4C, 0x49, 0x00, 0x55, 0x53, 0x45, 0x5F, 0x53, 0x48, 0x41, 0x44, 0x4F, 0x57, 0x00, 0x00, 0x49, 0x47, 0x4E, 0x5F, 0x55, 0x50, 0x56, 0x45, 0x43, 0x00, 0x00, 0x00, 0x44, 0x4D, 0x47, 0x5F, 0x43, 0x41, 0x52, 0x00, 0x4C, 0x41, 0x54, 0x45, 0x5F, 0x56, 0x41, 0x4E, 0x49, 0x53, 0x48, 0x00, 0x52, 0x49, 0x56, 0x49, 0x56, 0x45, 0x00, 0x00, 0x45, 0x46, 0x46, 0x45, 0x43, 0x54, 0x00, 0x00, 0x50, 0x4F, 0x53, 0x54, 0x5F, 0x42, 0x47, 0x00, 0x46, 0x4C, 0x47, 0x32, 0x00, 0x00, 0x00, 0x00, 0x46, 0x4C, 0x47, 0x31, 0x00, 0x00, 0x00, 0x00, 0x46, 0x4C, 0x47, 0x30, 0x00, 0x00, 0x00, 0x00, 0x25, 0x73, 0x0A, 0x00, 0x25, 0x32, 0x2E, 0x32, 0x66, 0x20, 0x4B, 0x6D, 0x2F, 0x48, 0x0A, 0x00, 0x25, 0x32, 0x2E, 0x32, 0x66, 0x20, 0x6D, 0x2F, 0x66, 0x0A, 0x00, 0x00, 0x25, 0x73, 0x20, 0x3A, 0x20, 0x00, 0x00, 0x00, 0x25, 0x32, 0x2E, 0x32, 0x66, 0x20, 0x00, 0x00, 0x25, 0x32, 0x2E, 0x32, 0x66, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC1, 0xA0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46, 0x61, 0x76, 0x70, 0x77, 0x72, 0x00, 0x00, 0x65, 0x00, 0x00, 0x00, 0x6D, 0x00, 0x00, 0x00, 0x75, 0x00, 0x00, 0x00, 0x6D, 0x75, 0x00, 0x00, 0x6B, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s514[0x10] = {0x5B, 0x82, 0xD4, 0x82, 0xC2, 0x82, 0xE8, 0x82, 0xC4, 0x82, 0xB7, 0x82, 0xC6, 0x5D, 0x0A, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s524[0x24] = {0x4C, 0x28, 0x30, 0x29, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x83, 0x49, 0x83, 0x75, 0x83, 0x57, 0x83, 0x46, 0x82, 0xE8, 0x82, 0xB9, 0x82, 0xC1, 0x82, 0xC6, 0x32, 0x82, 0xDE, 0x81, 0x5B, 0x82, 0xD4, 0x0A, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s548[0x30] = {0x59, 0x28, 0x31, 0x29, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x83, 0x49, 0x83, 0x75, 0x83, 0x57, 0x83, 0x46, 0x82, 0xE8, 0x82, 0xB9, 0x82, 0xC1, 0x82, 0xC6, 0x28, 0x82, 0xCC, 0x81, 0x5B, 0x82, 0xAE, 0x82, 0xE7, 0x82, 0xD1, 0x82, 0xC4, 0x82, 0xA1, 0x29, 0x0A, 0x00, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s578[0x1C] = {0x59, 0x28, 0x30, 0x29, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x83, 0x4A, 0x83, 0x81, 0x83, 0x89, 0x82, 0xE8, 0x82, 0xB9, 0x82, 0xC1, 0x82, 0xC6, 0x0A, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s594[0x20] = {0x2B, 0x28, 0x30, 0x7C, 0x31, 0x29, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x83, 0x70, 0x83, 0x89, 0x83, 0x81, 0x81, 0x5B, 0x83, 0x5E, 0x82, 0xA2, 0x82, 0xC0, 0x82, 0xE8, 0x0A, 0x00, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s5b4[0x1C] = {0x53, 0x54, 0x49, 0x43, 0x4B, 0x28, 0x31, 0x29, 0x20, 0x3A, 0x20, 0x82, 0xE4, 0x82, 0xA9, 0x28, 0x41, 0x6E, 0x67, 0x20, 0x3A, 0x20, 0x25, 0x33, 0x64, 0x29, 0x0A, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s5d0[0x1C] = {0x5A, 0x28, 0x31, 0x29, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x82, 0xE4, 0x82, 0xA9, 0x82, 0xE8, 0x82, 0xB9, 0x82, 0xC1, 0x82, 0xC6, 0x0A, 0x00, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s5ec[0x20] = {0x43, 0x28, 0x31, 0x29, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x82, 0xD9, 0x82, 0xA4, 0x82, 0xBE, 0x82, 0xA2, 0x82, 0xD9, 0x82, 0xA4, 0x82, 0xB1, 0x82, 0xA4, 0x0A, 0x00, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s60c[0x28] = {0x4C, 0x52, 0x28, 0x31, 0x29, 0x20, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x82, 0xCD, 0x82, 0xC1, 0x82, 0xB5, 0x82, 0xE1, 0x82, 0xBB, 0x82, 0xAD, 0x82, 0xC7, 0x28, 0x25, 0x32, 0x2E, 0x32, 0x66, 0x4B, 0x6D, 0x2F, 0x48, 0x29, 0x0A, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s634[0x28] = {0x41, 0x28, 0x31, 0x29, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3A, 0x20, 0x82, 0xCD, 0x82, 0xC1, 0x82, 0xB5, 0x82, 0xE1, 0x2D, 0x21, 0x28, 0x42, 0x28, 0x31, 0x29, 0x82, 0xE8, 0x82, 0xB9, 0x82, 0xC1, 0x82, 0xC6, 0x29, 0x0A, 0x00, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s65c[0x10] = {0x5B, 0x25, 0x73, 0x83, 0x70, 0x83, 0x89, 0x83, 0x81, 0x81, 0x5B, 0x83, 0x5E, 0x5D, 0x0A, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u8 fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s66c[0x10] = {0x25, 0x33, 0x73, 0x3A, 0x20, 0x00, 0x00, 0x00, 0x42, 0x49, 0x47, 0x52, 0x4F, 0x43, 0x4B, 0x30}; /* fzgx-allow: A1 measured pool bytes and bindings */

#pragma opt_common_subs off
void fn_1_E7524(PhysDebugObj *obj) {
    f32 fzgx_live;
    PhysDebugState *state = (PhysDebugState *)((PhysDebugState *)&PHYS_DEBUG_STATE_BASE);
    PhysDebugPool *pool = (PhysDebugPool *)&lbl_1_rodata_6780;
    PhysDebugWords words;
    u32 color0;
    u32 color1;
    s16 i;

    words = E7524_WORDS;
    fn_1_4955C(pool->half, pool->half);
    fn_1_496FC(pool->ten, pool->ten);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s514);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s524);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s548);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s578);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s594);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s5b4, state->unk_2F0);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s5d0);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s5ec);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s60c, pool->d216 * state->unk_2E0);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s634);
    fn_1_496FC(E7524_F450, pool->five);
    fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s65c, fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_unk_30.w[obj->unk_A]);

    for (i = 0; i < 5; i++) {
        if (i == state->unk_2C4) {
            color0 = E7524_COLOR0;
            fn_1_49514(FONT_COLOR_WORD_AT(&color0));
        }
        fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s66c, words.v[i]);
        switch (i) {
        case 0:
            fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s230, obj->unk_18);
            break;
        case 1:
            fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s230, obj->unk_1C);
            break;
        case 2:
            fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s230, obj->unk_20);
            break;
        case 3:
            fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s230, obj->unk_24);
            break;
        case 4:
            fzgx_live = pool->sixty;
            fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s230, fzgx_live * obj->unk_28);
            break;
        default:
            fn_1_4AE0C((const char *)fn_1_E733C__fzgx_pool_native_lbl_1_data_3DC98_s2cc);
            break;
        }
        color1 = E7524_COLOR1;
        fn_1_49514(FONT_COLOR_WORD_AT(&color1));
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_E7524 */

/* fzgx:begin fn_1_E7764 */
/* local view of one 0x1A8-byte entry of the six tables at lbl_1_bss_7AE88 */
typedef struct {
    u8 pad_0[0x8];
    s16 unk_8;
    u8 pad_A[0x2];
    s16 unk_C;
    u8 pad_E[0x46];
    f32 unk_54;
    f32 unk_58;
    f32 unk_5C;
    f32 unk_60[3];
    u8 pad_6C[0x18];
    f32 unk_84;
    u8 pad_88[0x6C];
    f32 unk_F4;
    u8 pad_F8[0x40];
    u64 unk_138;
    u8 pad_140[0x68];
} E7764Entry;

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one section
 * base; the fzgx_pool_gap_ objects span the retail data in between, which this function does not touch */
#ifdef __MWERKS__
E7764Entry *fn_1_E7764_fzgx_obj_lbl_1_bss_7AE88;
s16 fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_4;
s16 fn_1_E7764_fzgx_pool_gap_7AE8E;
E7764Entry *fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_8;
s16 fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_C;
s16 fn_1_E7764_fzgx_pool_gap_7AE96;
E7764Entry *fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_10;
s16 fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_14;
s16 fn_1_E7764_fzgx_pool_gap_7AE9E;
E7764Entry *fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_18;
s16 fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_1C;
s16 fn_1_E7764_fzgx_pool_gap_7AEA6;
E7764Entry *fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_20;
s16 fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_24;
s16 fn_1_E7764_fzgx_pool_gap_7AEAE;
E7764Entry *fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_28;
s16 fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_2C;
s16 fn_1_E7764_fzgx_pool_gap_7AEB6;
u8 fn_1_E7764_fzgx_pool_gap_7AEB8[0x294];
#else
#define fn_1_E7764_fzgx_obj_lbl_1_bss_7AE88 (*(E7764Entry **)&lbl_1_bss_7AE88.unk_0)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_4 (lbl_1_bss_7AE88.unk_4)
#define fn_1_E7764_fzgx_pool_gap_7AE8E (*(s16 *)&lbl_1_bss_7AE88.pad_6)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_8 (*(E7764Entry **)&lbl_1_bss_7AE88.unk_8)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_C (lbl_1_bss_7AE88.unk_C)
#define fn_1_E7764_fzgx_pool_gap_7AE96 (*(s16 *)&lbl_1_bss_7AE88.pad_E)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_10 (*(E7764Entry **)&lbl_1_bss_7AE88.unk_10)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_14 (lbl_1_bss_7AE88.unk_14)
#define fn_1_E7764_fzgx_pool_gap_7AE9E (*(s16 *)&lbl_1_bss_7AE88.pad_16)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_18 (*(E7764Entry **)&lbl_1_bss_7AE88.unk_18)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_1C (lbl_1_bss_7AE88.unk_1C)
#define fn_1_E7764_fzgx_pool_gap_7AEA6 (*(s16 *)&lbl_1_bss_7AE88.pad_1E)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_20 (*(E7764Entry **)&lbl_1_bss_7AE88.unk_20)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_24 (lbl_1_bss_7AE88.unk_24)
#define fn_1_E7764_fzgx_pool_gap_7AEAE (*(s16 *)&lbl_1_bss_7AE88.pad_26)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_28 (*(E7764Entry **)&lbl_1_bss_7AE88.unk_28)
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_2C (lbl_1_bss_7AE88.unk_2C)
#define fn_1_E7764_fzgx_pool_gap_7AEB6 (*(s16 *)&lbl_1_bss_7AE88.pad_2E)
#define fn_1_E7764_fzgx_pool_gap_7AEB8 (*(u8 (*)[0x294])&lbl_1_bss_7AEB8)
#endif
#ifdef __MWERKS__
u8 fn_1_E7764_fzgx_obj_lbl_1_bss_7B14C[0x2C];
s16 fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2C;
s16 fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2E;
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E7764_fzgx_obj_lbl_1_bss_7B14C (*(u8 (*)[44])(lbl_1_bss_7B14C__fzgx_owner + 0x0))
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2C (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x2C))
#define fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2E (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x2E))
#endif

#pragma section code_type ".fzgxpool"
static const u32 fn_1_E7764_fzgx_pool_table1[9] = {0xBF800000, 0x3F7FFFFE, 0x3F800001, 0xBF800001, 0xBF7FFFFE, 0x00000000, 0x3E800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E7764_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.0f;
}
static const u32 fn_1_E7764_fzgx_pool_table2[3] = {0x3F800000, 0x00FF00FF, 0x3DCCCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E7764_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.5f;
}
static const u32 fn_1_E7764_fzgx_pool_table3[18] = {0x41200000, 0x43360B61, 0x43300000, 0x00000000, 0xBB326750, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x38C90FDB, 0x3FC00000, 0xB4000000, 0x34000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E7764_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_1_E7764_fzgx_pool_table4[32] = {0x42700000, 0x49742400, 0x48742400, 0x41A00000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0xBC23D70A, 0x3C23D70A, 0xBF8147AE, 0x38D1B717, 0x00000000, 0x3F800000, 0x00000000, 0x3F7D70A4, 0x40000000, 0x80000000, 0x406B0000, 0x00000000, 0x400921FB, 0x60000000, 0x40100000, 0x00000000, 0x404E0000, 0x00000000, 0x3F8147AE, 0x3D4CCCCD, 0x3F8020C5, 0x3F666666};  /* fzgx-allow: A1 retail pool bytes */
/* MWCC sets up section bases in a function in reverse order of their first use in the file. Retail sets up
 * .bss before .rodata, so the .rodata base is first used here (the tables in one function) and the .bss
 * base only after it, by the layout primer below. */
__declspec(section ".fzgxpool") static void fn_1_E7764_fzgx_pool_keep(void) { const u32 *volatile cp; cp = fn_1_E7764_fzgx_pool_table1; cp = fn_1_E7764_fzgx_pool_table2; cp = fn_1_E7764_fzgx_pool_table3; cp = fn_1_E7764_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E7764_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_E7764_fzgx_obj_lbl_1_bss_7AE88;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_4;
    s = *(u8 *)&fn_1_E7764_fzgx_pool_gap_7AE8E;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_8;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_C;
    s = *(u8 *)&fn_1_E7764_fzgx_pool_gap_7AE96;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_10;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_14;
    s = *(u8 *)&fn_1_E7764_fzgx_pool_gap_7AE9E;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_18;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_1C;
    s = *(u8 *)&fn_1_E7764_fzgx_pool_gap_7AEA6;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_20;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_24;
    s = *(u8 *)&fn_1_E7764_fzgx_pool_gap_7AEAE;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_28;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_2C;
    s = *(u8 *)&fn_1_E7764_fzgx_pool_gap_7AEB6;
    s = *(u8 *)&fn_1_E7764_fzgx_pool_gap_7AEB8;
    s = *(u8 *)&fn_1_E7764_fzgx_obj_lbl_1_bss_7B14C;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2C;
    s = *(u8 *)&fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2E;
}
#pragma section code_type ".text"

static inline s16 E7764Count(s16 id) {
    switch (id) {
    case 0: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_4;
    case 1: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_C;
    case 2: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_14;
    case 3: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_1C;
    case 4: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_24;
    case 5: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_2C;
    default: return -1;
    }
}

static inline E7764Entry *E7764Base(s16 id) {
    switch (id) {
    case 0: return fn_1_E7764_fzgx_obj_lbl_1_bss_7AE88;
    case 1: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_8;
    case 2: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_10;
    case 3: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_18;
    case 4: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_20;
    case 5: return fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_28;
    default: return 0;
    }
}

static inline void E7764Place(E7764Entry *e, f32 scale) {
    f32 k = 5.0f;

    e->unk_54 = FZGX_FMULS_CAST(scale, (e->unk_8 % 5)) - FZGX_FMULS(0.5f * scale, k);
    e->unk_58 = scale * (e->unk_8 / 25);
    e->unk_5C = FZGX_FMULS_CAST(scale, ((e->unk_8 % 25) / 5)) - FZGX_FMULS(0.5f * scale, k);
    fn_80008BA8(e->unk_60, &e->unk_54, 0xC);
}

static inline void E7764Loop1(void) {
    s16 count;
    s16 j;
    u8 *name = lbl_1_data_3DDA8;
    s16 group;
    E7764Entry *e;

    for (group = 0; group < 6; group++) {
        count = E7764Count(group);
        e = E7764Base(group);
        for (j = 0; j < count; j++, e++) {
            fn_1_E1A00((Fn1E1A00Object *)(void *)(e), (u8 *)(void *)(name));
        }
    }
}

void fn_1_E7764(void) {
    s16 mode;
    s16 v;
    s16 i;
    s16 j;
    s16 n;
    E7764Entry *e;

    mode = 2;
    if (__rlwinm(lbl_1_bss_9F8[0].unk_2, 25, 31, 31)) {
        mode = 0;
    }
    if (__rlwinm(lbl_1_bss_9F8[0].unk_2, 27, 31, 31)) {
        mode = 1;
    }
    if (__rlwinm(lbl_1_bss_9F8[0].unk_2, 28, 31, 31)) {
        mode = 2;
    }
    if (__rlwinm(lbl_1_bss_9F8[0].unk_2, 26, 31, 31)) {
        mode = 4;
    }
    if (__rlwinm(lbl_1_bss_9F8[0].unk_0, 21, 31, 31)) {
        mode = 3;
        if (__rlwinm(lbl_1_bss_9F8[0].unk_2, 25, 31, 31)) {
            mode = 5;
        }
        if (__rlwinm(lbl_1_bss_9F8[0].unk_2, 28, 31, 31)) {
            mode = 3;
        }
    }
    fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2E = 5;
    if (__rlwinm((&lbl_1_bss_9F8[0].unk_2)[10], 25, 31, 31)) {
        fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2E = 100;
    }
    if (__rlwinm((&lbl_1_bss_9F8[0].unk_2)[10], 26, 31, 31)) {
        fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2E = 1;
    }
    if (__rlwinm((&lbl_1_bss_9F8[0].unk_2)[10], 28, 31, 31) || __rlwinm((&lbl_1_bss_9F8[0].unk_2)[10], 27, 31, 31)) {
        fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2E = 25;
    }
    fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2C = 0;
    v = fn_1_E733C__fn_1_E7764_lbl_1_bss_7B14C__fzgx_offset_2E;
    switch (mode) {
    case 0: fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_4 = v; break;
    case 1: fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_C = v; break;
    case 2: fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_14 = v; break;
    case 3: fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_1C = v; break;
    case 4: fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_24 = v; break;
    case 5: fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_2C = v; break;
    }
    fn_1_E1C10();
    E7764Loop1();
    for (i = 0; i < 6; i++) {
        n = E7764Count(i);
        switch (i) {
        case 0: e = fn_1_E7764_fzgx_obj_lbl_1_bss_7AE88; break;
        case 1: e = fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_8; break;
        case 2: e = fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_10; break;
        case 3: e = fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_18; break;
        case 4: e = fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_20; break;
        case 5: e = fn_1_E733C__fn_1_E7764_lbl_1_bss_7AE88__fzgx_offset_28; break;
        default: e = 0; break;
        }
        for (j = 0; j < n; j++, e++) {
            fn_1_E252C(i, j, (void *)e);
        }
    }
    for (n = 0; n < 6; n++) {
        j = E7764Count(n);
        e = E7764Base(n);
        for (i = 0; i < j; i++, e++) {
            e->unk_138 |= 0x8;
            e->unk_138 &= ~0x40ULL;
            if (e->unk_C == 1) {
                e->unk_138 |= 0x40;
            }
            e->unk_138 &= ~0x10000ULL;
            e->unk_138 &= ~0x2000000ULL;
            E7764Place(e, 3.0f * (e->unk_84 * e->unk_F4));
        }
    }
}
/* fzgx:end fn_1_E7764 */

/* fzgx:begin fn_1_E7E00 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_E7E00__lbl_1_bss_7AE88;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_4;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_6;
uptr fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_8;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_C;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_E;
uptr fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_10;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_14;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_16;
uptr fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_18;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_1C;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_1E;
uptr fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_20;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_24;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_26;
uptr fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_28;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_2C;
u16 fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_2E;
u32 fn_1_E7E00__lbl_1_bss_7AEB8;
u32 fn_1_E7E00__lbl_1_bss_7AEB8__fzgx_offset_4[164];
#else
#define fn_1_E7E00__lbl_1_bss_7AE88 (lbl_1_bss_7AE88.unk_0)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_4 (*(u16 *)&lbl_1_bss_7AE88.unk_4)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_6 (*(u16 *)&lbl_1_bss_7AE88.pad_6)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_8 (lbl_1_bss_7AE88.unk_8)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_C (*(u16 *)&lbl_1_bss_7AE88.unk_C)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_E (*(u16 *)&lbl_1_bss_7AE88.pad_E)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_10 (*(uptr *)&lbl_1_bss_7AE88.unk_10)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_14 (*(u16 *)&lbl_1_bss_7AE88.unk_14)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_16 (*(u16 *)&lbl_1_bss_7AE88.pad_16)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_18 (lbl_1_bss_7AE88.unk_18)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_1C (*(u16 *)&lbl_1_bss_7AE88.unk_1C)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_1E (*(u16 *)&lbl_1_bss_7AE88.pad_1E)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_20 (lbl_1_bss_7AE88.unk_20)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_24 (*(u16 *)&lbl_1_bss_7AE88.unk_24)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_26 (*(u16 *)&lbl_1_bss_7AE88.pad_26)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_28 (lbl_1_bss_7AE88.unk_28)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_2C (*(u16 *)&lbl_1_bss_7AE88.unk_2C)
#define fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_2E (*(u16 *)&lbl_1_bss_7AE88.pad_2E)
#define fn_1_E7E00__lbl_1_bss_7AEB8 (lbl_1_bss_7AEB8.unk_0)
#define fn_1_E7E00__lbl_1_bss_7AEB8__fzgx_offset_4 (*(u32 (*)[164])lbl_1_bss_7AEB8.pad_4)
#endif
#ifdef __MWERKS__
u32 fn_1_E7E00__lbl_1_bss_7B14C[13];
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E7E00__lbl_1_bss_7B14C (*(u32 (*)[13])(lbl_1_bss_7B14C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_E7E00__lbl_1_bss_7B180[2];
#else
#define fn_1_E7E00__lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
#ifdef __MWERKS__
u32 fn_1_E7E00__lbl_1_bss_7B188[2];
#else
#define fn_1_E7E00__lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_E7E00__lbl_1_bss_7B190[2];
#else
#define fn_1_E7E00__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_E7E00_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_4;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_6;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_8;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_C;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_E;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_10;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_14;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_16;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_18;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_1C;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_1E;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_20;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_24;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_26;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_28;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_2C;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_2E;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AEB8;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7AEB8__fzgx_offset_4;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7B14C;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_E7E00__lbl_1_bss_7B190;
}
#pragma section code_type ".text"

void fn_1_E7E00(void) {
    uptr v0;
    uptr v1;
    uptr v2;
    uptr v3;
    uptr v4;
    uptr v5;
    
    if ((fn_1_E7E00__lbl_1_bss_7AEB8 & ~0x7FFFFFFF) != 0) {
    fn_1_8D168((Sig_fn_1_8D168_Fn1_8D168State *)((u8 *)(&fn_1_E7E00__lbl_1_bss_7AEB8) + 528));
    fn_1_E7E00__lbl_1_bss_7AEB8 = (fn_1_E7E00__lbl_1_bss_7AEB8 & 0x7FFFFFFF);
    }
    v0 = fn_1_E7E00__lbl_1_bss_7AE88;
    if (v0 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v0, (const char *)lbl_1_data_3DDB4, 2647);
    fn_1_E7E00__lbl_1_bss_7AE88 = 0;
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_4 = 0;
    }
    v1 = fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_8;
    if (v1 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v1, (const char *)lbl_1_data_3DDB4, 2648);
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_8 = 0;
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_C = 0;
    }
    v2 = fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_10;
    if (v2 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v2, (const char *)lbl_1_data_3DDB4, 2649);
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_10 = 0;
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_14 = 0;
    }
    v3 = fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_18;
    if (v3 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v3, (const char *)lbl_1_data_3DDB4, 2650);
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_18 = 0;
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_1C = 0;
    }
    v4 = fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_20;
    if (v4 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v4, (const char *)lbl_1_data_3DDB4, 2651);
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_20 = 0;
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_24 = 0;
    }
    v5 = fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_28;
    if (v5 != 0) {
    fn_1_46B4(lbl_801A6410, (void *)(uptr)v5, (const char *)lbl_1_data_3DDB4, 2652);
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_28 = 0;
    fn_1_E7E00__lbl_1_bss_7AE88__fzgx_offset_2C = 0;
    }
}
/* fzgx:end fn_1_E7E00 */

/* fzgx:begin fn_1_E7F88 */
/* the retail TU's .bss words this function uses, at their retail offsets, so MWCC addresses them off one section
 * base; the fzgx_pool_gap_ objects span the retail data in between, which this function does not touch */
#ifdef __MWERKS__
u8 *fn_1_E7F88__fzgx_obj_lbl_1_bss_7AE88;
s16 fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_4;
s16 fn_1_E7F88__fzgx_pool_gap_7AE8E;
u8 *fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_8;
s16 fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_C;
s16 fn_1_E7F88__fzgx_pool_gap_7AE96;
u8 *fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_10;
s16 fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_14;
s16 fn_1_E7F88__fzgx_pool_gap_7AE9E;
u8 *fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_18;
s16 fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_1C;
s16 fn_1_E7F88__fzgx_pool_gap_7AEA6;
u8 *fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_20;
s16 fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_24;
s16 fn_1_E7F88__fzgx_pool_gap_7AEAE;
u8 *fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_28;
s16 fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_2C;
s16 fn_1_E7F88__fzgx_pool_gap_7AEB6;
u8 fn_1_E7F88__fzgx_pool_gap_7AEB8[0x294];
#else
#define fn_1_E7F88__fzgx_obj_lbl_1_bss_7AE88 (*(u8 **)&lbl_1_bss_7AE88.unk_0)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_4 (lbl_1_bss_7AE88.unk_4)
#define fn_1_E7F88__fzgx_pool_gap_7AE8E (*(s16 *)&lbl_1_bss_7AE88.pad_6)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_8 (*(u8 **)&lbl_1_bss_7AE88.unk_8)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_C (lbl_1_bss_7AE88.unk_C)
#define fn_1_E7F88__fzgx_pool_gap_7AE96 (*(s16 *)&lbl_1_bss_7AE88.pad_E)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_10 (*(u8 **)&lbl_1_bss_7AE88.unk_10)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_14 (lbl_1_bss_7AE88.unk_14)
#define fn_1_E7F88__fzgx_pool_gap_7AE9E (*(s16 *)&lbl_1_bss_7AE88.pad_16)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_18 (*(u8 **)&lbl_1_bss_7AE88.unk_18)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_1C (lbl_1_bss_7AE88.unk_1C)
#define fn_1_E7F88__fzgx_pool_gap_7AEA6 (*(s16 *)&lbl_1_bss_7AE88.pad_1E)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_20 (*(u8 **)&lbl_1_bss_7AE88.unk_20)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_24 (lbl_1_bss_7AE88.unk_24)
#define fn_1_E7F88__fzgx_pool_gap_7AEAE (*(s16 *)&lbl_1_bss_7AE88.pad_26)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_28 (*(u8 **)&lbl_1_bss_7AE88.unk_28)
#define fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_2C (lbl_1_bss_7AE88.unk_2C)
#define fn_1_E7F88__fzgx_pool_gap_7AEB6 (*(s16 *)&lbl_1_bss_7AE88.pad_2E)
#define fn_1_E7F88__fzgx_pool_gap_7AEB8 (*(u8 (*)[0x294])&lbl_1_bss_7AEB8)
#endif
#ifdef __MWERKS__
s16 fn_1_E7F88__fzgx_obj_lbl_1_bss_7B14C;
s16 fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_2;
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E7F88__fzgx_obj_lbl_1_bss_7B14C (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x0))
#define fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_2 (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x2))
#endif
u8 fn_1_E7F88__fzgx_pool_gap_7B150[0xC];
#ifdef __MWERKS__
E7F88Vec fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_10;
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_10 (*(E7F88Vec *)(lbl_1_bss_7B14C__fzgx_owner + 0x10))
#endif
u8 fn_1_E7F88__fzgx_pool_gap_7B168[0x10];
#ifdef __MWERKS__
s16 fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_2C;
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_2C (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x2C))
#endif

typedef struct {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x2];
    s16 unk_E;
    u8 pad_10[0x128];
    u64 unk_138;
    u8 pad_140[0x68];
} E7F88Entry;
#pragma section code_type ".fzgxpool"
static const u32 fn_1_E7F88__fzgx_pool_table1[15] = {0xBF800000, 0x3F7FFFFE, 0x3F800001, 0xBF800001, 0xBF7FFFFE, 0x00000000, 0x3E800000, 0x00000000, 0x00000000, 0x40A00000, 0x3F800000, 0x00FF00FF, 0x3DCCCCCD, 0x3F000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E7F88_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
}
static const u32 fn_1_E7F88_fzgx_pool_table2[16] = {0x43300000, 0x00000000, 0xBB326750, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x38C90FDB, 0x3FC00000, 0xB4000000, 0x34000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_1_E7F88__fzgx_pool_table3[179] = {0x42700000, 0x49742400, 0x48742400, 0x41A00000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0xBC23D70A, 0x3C23D70A, 0xBF8147AE, 0x38D1B717, 0x00000000, 0x3F800000, 0x00000000, 0x3F7D70A4, 0x40000000, 0x80000000, 0x406B0000, 0x00000000, 0x400921FB, 0x60000000, 0x40100000, 0x00000000, 0x404E0000, 0x00000000, 0x3F8147AE, 0x3D4CCCCD, 0x3F8020C5, 0x3F666666, 0x40400000, 0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000, 0x3F4CCCCD, 0x3ADA740E, 0x3E99999A, 0x3C888889, 0x4B189680, 0x4A989680, 0x42C80000, 0x00000000, 0x3F800000, 0x00000000, 0x01060002, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x00FE0001, 0x005800A6, 0x005800A6, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005A00A8, 0x005C00A8, 0x01000002, 0x005F00A8, 0x005C00A8, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x01020002, 0x00020103, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x3C8EFA35, 0xC0400000, 0x40400000, 0xC0400000, 0x40400000, 0x41200000, 0x3F000000, 0x3F000000, 0x3F000000, 0x3F000000, 0x43A00000, 0x43600000, 0x00000000, 0x43700000, 0x437F0000, 0x44200000, 0x43F00000, 0x3FA2A2A3, 0x00000000, 0x3F800000, 0x00000000, 0xC61C4000, 0x46AFC800, 0x4622F983, 0x3ECCCCCD, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x3F800000, 0x00000000, 0x42480000, 0xBDCCCCCD, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FF0000, 0xFFFFFF00, 0x43E10000, 0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
/* MWCC sets up section bases in a function in reverse order of their first use in the file. Retail sets up
 * .bss before .rodata, so the .rodata base is first used here (three tables in one function) and the .bss
 * base only after it, by the layout primer below. */
__declspec(section ".fzgxpool") static void fzgx_pool_keep(void) { const u32 *volatile cp; cp = fn_1_E7F88__fzgx_pool_table1; cp = fn_1_E7F88_fzgx_pool_table2; cp = fn_1_E7F88__fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E7F88_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_E7F88__fzgx_obj_lbl_1_bss_7AE88;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_4;
    s = *(u8 *)&fn_1_E7F88__fzgx_pool_gap_7AE8E;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_8;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_C;
    s = *(u8 *)&fn_1_E7F88__fzgx_pool_gap_7AE96;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_10;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_14;
    s = *(u8 *)&fn_1_E7F88__fzgx_pool_gap_7AE9E;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_18;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_1C;
    s = *(u8 *)&fn_1_E7F88__fzgx_pool_gap_7AEA6;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_20;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_24;
    s = *(u8 *)&fn_1_E7F88__fzgx_pool_gap_7AEAE;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_28;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_2C;
    s = *(u8 *)&fn_1_E7F88__fzgx_pool_gap_7AEB6;
    s = *(u8 *)&fn_1_E7F88__fzgx_pool_gap_7AEB8;
    s = *(u8 *)&fn_1_E7F88__fzgx_obj_lbl_1_bss_7B14C;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_2;
    s = *(u8 *)&fn_1_E7F88__fzgx_pool_gap_7B150;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_10;
    s = *(u8 *)&fn_1_E7F88__fzgx_pool_gap_7B168;
    s = *(u8 *)&fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_2C;
}
#pragma section code_type ".text"
static inline s16 E7F88Count(s16 id) {
    switch (id) {
    case 0: return fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_4;
    case 1: return fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_C;
    case 2: return fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_14;
    case 3: return fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_1C;
    case 4: return fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_24;
    case 5: return fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_2C;
    default: return -1;
    }
}

static inline E7F88Entry *E7F88Base(s16 id) {
    switch (id) {
    case 0: return (E7F88Entry *)fn_1_E7F88__fzgx_obj_lbl_1_bss_7AE88;
    case 1: return (E7F88Entry *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_8;
    case 2: return (E7F88Entry *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_10;
    case 3: return (E7F88Entry *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_18;
    case 4: return (E7F88Entry *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_20;
    case 5: return (E7F88Entry *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_28;
    default: return 0;
    }
}

static inline void E7F88Objects(void) {
    s16 i;
    s16 group;
    E7F88Entry *entry;
    s16 count;

    fn_1_9C724();
    for (group = 0; group < 6; group++) {
        count = E7F88Count(group);
        entry = E7F88Base(group);
        if (entry != 0 && entry->unk_A == 4 &&
#ifndef __MWERKS__
            COLI_HDR->sub54 != NULL && (u32)entry->unk_E < (u32)COLI_HDR->sub54Count && /* host only: no placed objects, retail reads low memory */
#endif
            (entry->unk_138 & 0x80000000000ULL) == 0) {
            fn_80077E0C(COLI_HDR->sub54[entry->unk_E].unk_8->frames->object);
            fn_80076134();
        }
        for (i = 0; i < count; i++, entry++) {
            if ((entry->unk_138 & 0x80000000000ULL) == 0) {
                PHYS_DD890_CALL(entry);
            }
        }
    }
    fn_1_9CC40();
}

void fn_1_E7F88(void) {
    void *obj;

    lbl_8006DCA4();
    lbl_8006E0A4(&lbl_1_data_3E184);
    mathutil_mtxA_rotate_z(182.04444885253906f * fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_2C);
    fn_80072558();
    fn_1_E5AE0(100, 100, 1000.0f, 1000.0f);
    {
        E7F88Color c1 = {0x00, 0xFF, 0xFF, 0x00};
        E7F88Color c2 = {0xFF, 0x00, 0x00, 0x00};
        E7F88Color *color;
        lbl_8006DCA4();
        color = &c2;
        if (fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_2 == 2) {
            color = &c1;
        }
        {
            E7F88Vec origin = {0.0f, 0.0f, 0.0f};
            fn_1_5773C( (E5AE0Vec *)(E7F88Vec *)(&origin), (E5AE0Vec *)(E7F88Vec *)(&fn_1_E7F88__lbl_1_bss_7B14C__fzgx_offset_10), (u8 *)(E7F88Color *)(color));
        }
    }
    E7F88Objects();
    if (fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_4 != 0) {
        obj = (void *)fn_1_E7F88__fzgx_obj_lbl_1_bss_7AE88;
    }
    if (fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_C != 0) {
        obj = (void *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_8;
    }
    if (fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_14 != 0) {
        obj = (void *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_10;
    }
    if (fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_1C != 0) {
        obj = (void *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_18;
    }
    if (fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_24 != 0) {
        obj = (void *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_20;
    }
    if (fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_2C != 0) {
        obj = (void *)fn_1_E7F88__lbl_1_bss_7AE88__fzgx_offset_28;
    }
    fn_1_E7524( (PhysDebugObj *)(void *)(obj));
}
/* fzgx:end fn_1_E7F88 */

/* fzgx:begin fn_1_E828C */
typedef struct { f32 x; f32 y; f32 z; } E828CVec;


/* the retail TU's .bss words this function uses, at their retail offsets, so MWCC addresses them off one section
 * base; the fzgx_pool_gap_ objects span the retail data in between, which this function does not touch */
#ifdef __MWERKS__
u8 * fn_1_E828C_fzgx_obj_lbl_1_bss_7AE88;
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_4;
s16 fn_1_E828C_fzgx_pool_gap_7AE8E;
u8 * fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_8;
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_C;
s16 fn_1_E828C_fzgx_pool_gap_7AE96;
u8 * fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_10;
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_14;
s16 fn_1_E828C_fzgx_pool_gap_7AE9E;
u8 * fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_18;
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_1C;
s16 fn_1_E828C_fzgx_pool_gap_7AEA6;
u8 * fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_20;
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_24;
s16 fn_1_E828C_fzgx_pool_gap_7AEAE;
u8 * fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_28;
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_2C;
s16 fn_1_E828C_fzgx_pool_gap_7AEB6;
u8 fn_1_E828C_fzgx_pool_gap_7AEB8[0x294];
#else
#define fn_1_E828C_fzgx_obj_lbl_1_bss_7AE88 (*(u8 **)&lbl_1_bss_7AE88.unk_0)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_4 (lbl_1_bss_7AE88.unk_4)
#define fn_1_E828C_fzgx_pool_gap_7AE8E (*(s16 *)&lbl_1_bss_7AE88.pad_6)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_8 (*(u8 **)&lbl_1_bss_7AE88.unk_8)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_C (lbl_1_bss_7AE88.unk_C)
#define fn_1_E828C_fzgx_pool_gap_7AE96 (*(s16 *)&lbl_1_bss_7AE88.pad_E)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_10 (*(u8 **)&lbl_1_bss_7AE88.unk_10)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_14 (lbl_1_bss_7AE88.unk_14)
#define fn_1_E828C_fzgx_pool_gap_7AE9E (*(s16 *)&lbl_1_bss_7AE88.pad_16)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_18 (*(u8 **)&lbl_1_bss_7AE88.unk_18)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_1C (lbl_1_bss_7AE88.unk_1C)
#define fn_1_E828C_fzgx_pool_gap_7AEA6 (*(s16 *)&lbl_1_bss_7AE88.pad_1E)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_20 (*(u8 **)&lbl_1_bss_7AE88.unk_20)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_24 (lbl_1_bss_7AE88.unk_24)
#define fn_1_E828C_fzgx_pool_gap_7AEAE (*(s16 *)&lbl_1_bss_7AE88.pad_26)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_28 (*(u8 **)&lbl_1_bss_7AE88.unk_28)
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_2C (lbl_1_bss_7AE88.unk_2C)
#define fn_1_E828C_fzgx_pool_gap_7AEB6 (*(s16 *)&lbl_1_bss_7AE88.pad_2E)
#define fn_1_E828C_fzgx_pool_gap_7AEB8 (*(u8 (*)[0x294])&lbl_1_bss_7AEB8)
#endif
#ifdef __MWERKS__
s16 fn_1_E828C_fzgx_obj_lbl_1_bss_7B14C;
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2;
E828CVec fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_4;
E828CVec fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_10;
f32 fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_1C;
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E828C_fzgx_obj_lbl_1_bss_7B14C (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x0))
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2 (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x2))
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_4 (*(E828CVec *)(lbl_1_bss_7B14C__fzgx_owner + 0x4))
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_10 (*(E828CVec *)(lbl_1_bss_7B14C__fzgx_owner + 0x10))
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_1C (*(f32 *)(lbl_1_bss_7B14C__fzgx_owner + 0x1C))
#endif
u8 fn_1_E828C_fzgx_pool_gap_7B16C[0xC];
#ifdef __MWERKS__
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2C;
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2C (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x2C))
#endif
s16 fn_1_E828C_fzgx_pool_gap_7B17E;
#ifdef __MWERKS__
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_30;
s16 fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_32;
#else
FZGX_OWNER(lbl_1_bss_7B14C);
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_30 (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x30))
#define fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_32 (*(s16 *)(lbl_1_bss_7B14C__fzgx_owner + 0x32))
#endif


/* local view of lbl_1_bss_9F8 */
typedef struct {
    u8 pad_0[0x14];
    u16 unk_14;
    u16 unk_16;
    u8 pad_18[0x4];
    u16 unk_1C;
    u8 pad_1E[0x32];
} E828CButtons;
#pragma section code_type ".fzgxpool"
static const u32 fn_1_E828C_fzgx_pool_table1[9] = {0xBF800000, 0x3F7FFFFE, 0x3F800001, 0xBF800001, 0xBF7FFFFE, 0x00000000, 0x3E800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E828C_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.0f;
}
static const u32 fn_1_E828C_fzgx_pool_table2[2] = {0x3F800000, 0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E828C_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
}
static const u32 fn_1_E828C_fzgx_pool_table3[2] = {0x3F000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E828C_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
}
static const u32 fn_1_E828C_fzgx_pool_table4[16] = {0x43300000, 0x00000000, 0xBB326750, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x38C90FDB, 0x3FC00000, 0xB4000000, 0x34000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E828C_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_1_E828C_fzgx_pool_table9[185] = {0x42700000, 0x49742400, 0x48742400, 0x41A00000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0xBC23D70A, 0x3C23D70A, 0xBF8147AE, 0x38D1B717, 0x00000000, 0x3F800000, 0x00000000, 0x3F7D70A4, 0x40000000, 0x80000000, 0x406B0000, 0x00000000, 0x400921FB, 0x60000000, 0x40100000, 0x00000000, 0x404E0000, 0x00000000, 0x3F8147AE, 0x3D4CCCCD, 0x3F8020C5, 0x3F666666, 0x40400000, 0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000, 0x3F4CCCCD, 0x3ADA740E, 0x3E99999A, 0x3C888889, 0x4B189680, 0x4A989680, 0x42C80000, 0x00000000, 0x3F800000, 0x00000000, 0x01060002, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x00FE0001, 0x005800A6, 0x005800A6, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005A00A8, 0x005C00A8, 0x01000002, 0x005F00A8, 0x005C00A8, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x01020002, 0x00020103, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x3C8EFA35, 0xC0400000, 0x40400000, 0xC0400000, 0x40400000, 0x41200000, 0x3F000000, 0x3F000000, 0x3F000000, 0x3F000000, 0x43A00000, 0x43600000, 0x00000000, 0x43700000, 0x437F0000, 0x44200000, 0x43F00000, 0x3FA2A2A3, 0x00000000, 0x3F800000, 0x00000000, 0xC61C4000, 0x46AFC800, 0x4622F983, 0x3ECCCCCD, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x3F800000, 0x00000000, 0x42480000, 0xBDCCCCCD, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FF0000, 0xFFFFFF00, 0x43E10000, 0x00FF00FF, 0x00FFFF00, 0xFF000000, 0x00000000, 0x00000000, 0x00000000, 0x447A0000};  /* fzgx-allow: A1 retail pool bytes */
/* MWCC sets up section bases in a function in reverse order of their first use in the file: this primer
 * uses the .rodata base before the layout primer below uses the .bss base, as retail orders them. */
__declspec(section ".fzgxpool") static void fn_1_E828C_fzgx_pool_keep(void) { const u32 *volatile cp; cp = fn_1_E828C_fzgx_pool_table1; cp = fn_1_E828C_fzgx_pool_table2; cp = fn_1_E828C_fzgx_pool_table3; cp = fn_1_E828C_fzgx_pool_table4; cp = fn_1_E828C_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E828C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_E828C_fzgx_obj_lbl_1_bss_7AE88;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_4;
    s = *(u8 *)&fn_1_E828C_fzgx_pool_gap_7AE8E;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_8;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_C;
    s = *(u8 *)&fn_1_E828C_fzgx_pool_gap_7AE96;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_10;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_14;
    s = *(u8 *)&fn_1_E828C_fzgx_pool_gap_7AE9E;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_18;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_1C;
    s = *(u8 *)&fn_1_E828C_fzgx_pool_gap_7AEA6;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_20;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_24;
    s = *(u8 *)&fn_1_E828C_fzgx_pool_gap_7AEAE;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_28;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_2C;
    s = *(u8 *)&fn_1_E828C_fzgx_pool_gap_7AEB6;
    s = *(u8 *)&fn_1_E828C_fzgx_pool_gap_7AEB8;
    s = *(u8 *)&fn_1_E828C_fzgx_obj_lbl_1_bss_7B14C;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_4;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_10;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_1C;
    s = *(u8 *)&fn_1_E828C_fzgx_pool_gap_7B16C;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2C;
    s = *(u8 *)&fn_1_E828C_fzgx_pool_gap_7B17E;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_30;
    s = *(u8 *)&fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_32;
}
#pragma section code_type ".text"
static inline s16 E828CCount(s16 id) {
    switch (id) {
    case 0: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_4;
    case 1: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_C;
    case 2: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_14;
    case 3: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_1C;
    case 4: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_24;
    case 5: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_2C;
    default: return -1;
    }
}

static inline u8 *E828CBase(s16 id) {
    switch (id) {
    case 0: return fn_1_E828C_fzgx_obj_lbl_1_bss_7AE88;
    case 1: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_8;
    case 2: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_10;
    case 3: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_18;
    case 4: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_20;
    case 5: return fn_1_E828C__fn_1_E828C_lbl_1_bss_7AE88__fzgx_offset_28;
    default: return 0;
    }
}

#define BUTTONS ((E828CButtons *)&lbl_1_bss_9F8)

void fn_1_E828C(void) {
    E828CVec up = {0.0f, 1.0f, 0.0f};
    f32 mtx[3][4];
    s16 group;

    fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2C += FZGX_FMULS_CAST(5.0f, lbl_1_bss_BF0[8]);
    fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2C = (fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2C + 360) % 360;
    lbl_8006D7DC(&lbl_1_data_3E184);
    mathutil_mtxA_rotate_z(182.04444885253906f * fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2C);
    lbl_8006DB74(mtx);
    lbl_8006DBAC(mtx);
    lbl_8006E1C0(&up, &fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_4);
    if ((BUTTONS->unk_14 >> 4) & 1) {
        fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2C = 0;
    }
    for (group = 0; group < 6; group++) {
        fn_1_E733C(E828CBase(group), E828CCount(group));
    }
    {
        E828CVec offset = {50.0f, 0.0f, 0.0f};
        if ((BUTTONS->unk_16 >> 7) & 1) {
            fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_30 += 0xB6;
        }
        if ((BUTTONS->unk_16 >> 6) & 1) {
            fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_30 -= 0xB6;
        }
        fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_30 %= 0x10000;
        if ((BUTTONS->unk_16 >> 5) & 1) {
            fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_32 -= 0xB6;
        }
        if ((BUTTONS->unk_16 >> 4) & 1) {
            fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_32 += 0xB6;
        }
        fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_32 %= 0x10000;
        lbl_8006D758();
        mathutil_mtxA_rotate_y(fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_32);
        mathutil_mtxA_rotate_z(fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_30);
        lbl_8006E1B0(&offset, &fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_10);
    }
    if ((BUTTONS->unk_1C >> 8) & 1) {
        fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2 = 1;
    }
    if ((BUTTONS->unk_1C >> 9) & 1) {
        fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2 = 0;
    }
    if ((BUTTONS->unk_16 >> 9) & 1) {
        fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_1C += 0.1f;
    }
    if ((BUTTONS->unk_16 >> 8) & 1) {
        fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_1C -= 0.1f;
    }
    for (group = 0; group < 6; group++) {
        fn_1_E5CC4((E5CC4Obj *)E828CBase(group), E828CCount(group));
    }
}
/* fzgx:end fn_1_E828C */

/* fzgx:begin fn_1_E86FC */
u32 fn_1_E86FC(StringValueTable* table, const char* string) {
    StringValueEntry* entry;
    u32 best_value;
    s32 best_length;
    s32 count;

    if (table == 0) {
        return 0;
    }

    entry = table->entries;
    count = table->count;
    best_length = 0;
    best_value = 0;

    while (count > 0) {
        u32 length;

        if (((char *)strstr( (u8 *)((const char *)FZGX_MMU_ADDR(entry->string)), (const u8 *)(const char *)(string))) != 0) {
            length = (u32)strlen(string);
            if (*(const u8 *)(FZGX_MMU_ADDR(entry->string) + length) == 0) {
                length++;
            }
            if ((s32)length > best_length) {
                best_value = entry->value;
                best_length = length;
            }
        }

        count--;
        entry++;
    }

    return best_value;
}
/* fzgx:end fn_1_E86FC */

/* fzgx:begin fn_1_E87A4 */
void fn_1_E87A4(f64 value0, f64 value1) {
    s32 converted0;
    s32 converted1;
    void* object;

    converted0 = value0;
    converted1 = value1;
    object = lbl_1_bss_7AEB8.pad_210;
    fn_1_8CED0(object, converted0, converted1);
    fn_1_8D0A4(object);
}
/* fzgx:end fn_1_E87A4 */

/* fzgx:begin fn_1_E87FC */
typedef struct {
    u8 pad_0[AV_HOOK_STATE_OFS];   /* the hook record's `state` (avdisp_mat.c) */
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
} PhysObj;

void fn_1_E87FC(PhysObj *obj) {
    u8 *entry;
    s16 i;
    Obj_1_bss_7AEB8 *global;
    u8 work[0x30];

    fn_800734A8(obj->unk_C, obj->unk_10, obj->unk_18, 4);
    fn_80072EDC(obj->unk_C, 1);
    fn_800745A4(obj->unk_10, 0, 0, obj->unk_14, 0, 0x7d);
    fn_80073778(lbl_1_bss_7AEB8.pad_274, obj->unk_18);
    global = &lbl_1_bss_7AEB8;

    i = 0;
    entry = (u8 *)global;
    while (i < global->unk_1E4) {
        f32 value = global->unk_20C;
        fn_80015C1C((f32 *)work, global->unk_1EC, global->unk_1F0,
                    global->unk_1F4, global->unk_1F8, global->unk_1FC,
                    global->unk_200, global->unk_204, global->unk_208, value);
        lbl_8006DFFC(work, entry + 4, work);
        GXLoadTexMtxImm(work, obj->unk_14, 0);
        entry += 0x30;
        i++;
    }

    obj->unk_C++;
    obj->unk_18++;
    obj->unk_14++;
    obj->unk_10++;
}
#undef BUTTONS
/* fzgx:end fn_1_E87FC */

/* fzgx:begin fn_1_E8938 */
#ifndef FZGX_POOL_6780_DECLARED
#ifdef __MWERKS__
extern f32 lbl_1_rodata_6780[236];
#else
extern f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
#endif
/* (*((fn_1_E8938_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)): .bss size 0x14C, referenced by 87 functions, shape {'object': 253} */
/* object reached through (*((fn_1_E8938_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)).unk_A4 */
typedef struct {
u8 pad_0[0x19];
u8 unk_19; /* 1 loads, 0 stores */
} fn_1_E8938_Obj_1_bss_8B3A0_AtA4;
typedef struct {
s16 unk_0; /* 12 loads, 2 stores */
u8 pad_2[0x2];
s16 unk_4; /* 13 loads, 0 stores */
u8 pad_6[0x2];
s16 unk_8; /* 7 loads, 2 stores */
u8 pad_A[0x4];
s16 unk_E; /* 24 loads, 0 stores */
u8 pad_10[0x4];
u8 unk_14; /* 7 loads, 2 stores */
u8 pad_15[0x19];
s16 unk_2E; /* 1 loads, 0 stores */
u8 pad_30[0x5C];
s16 unk_8C; /* 2 loads, 0 stores */
u8 pad_8E[0x2];
s16 unk_90; /* 15 loads, 0 stores */
s16 unk_92; /* 1 loads, 0 stores */
u32 unk_94; /* 60 loads, 3 stores */
u8 pad_98[0x6];
u8 unk_9E; /* 7 loads, 0 stores */
u8 unk_9F; /* 8 loads, 3 stores */
u8 pad_A0[0x4];
fn_1_E8938_Obj_1_bss_8B3A0_AtA4 *unk_A4; /* 4 loads, 0 stores */
u8 pad_A8[0x8];
s16 unk_B0; /* 1 loads, 1 stores */
s16 unk_B2; /* 1 loads, 1 stores */
u8 pad_B4[0xC];
s16 unk_C0; /* 2 loads, 4 stores */
s16 unk_C2; /* 2 loads, 4 stores */
u8 pad_C4[0xC];
s16 unk_D0; /* 1 loads, 2 stores */
s16 unk_D2; /* 1 loads, 2 stores */
u8 pad_D4[0xC];
u32 unk_E0; /* 0 loads, 2 stores */
u32 unk_E4; /* 0 loads, 1 stores */
u32 unk_E8; /* 0 loads, 1 stores */
u32 unk_EC; /* 0 loads, 1 stores */
u32 unk_F0; /* 2 loads, 2 stores */
u32 unk_F4; /* 0 loads, 1 stores */
u32 unk_F8; /* 0 loads, 1 stores */
u32 unk_FC; /* 0 loads, 1 stores */
u32 unk_100; /* 2 loads, 2 stores */
u32 unk_104; /* 0 loads, 1 stores */
u32 unk_108; /* 0 loads, 1 stores */
u32 unk_10C; /* 0 loads, 1 stores */
u32 unk_110; /* 2 loads, 2 stores */
u32 unk_114; /* 0 loads, 1 stores */
u32 unk_118; /* 0 loads, 1 stores */
u32 unk_11C; /* 0 loads, 1 stores */
u32 unk_120; /* 0 loads, 2 stores */
u32 unk_124; /* 1 loads, 2 stores */
u8 unk_128; /* 0 loads, 1 stores */
u8 unk_129; /* 1 loads, 2 stores */
u8 pad_12A[0x2];
s16 unk_12C; /* 4 loads, 0 stores */
s16 unk_12E; /* 1 loads, 0 stores */
s16 unk_130; /* 1 loads, 0 stores */
s16 unk_132; /* 1 loads, 0 stores */
s16 unk_134; /* 1 loads, 0 stores */
s16 unk_136; /* 1 loads, 0 stores */
s16 unk_138; /* 1 loads, 0 stores */
s16 unk_13A; /* 1 loads, 0 stores */
s16 unk_13C; /* 1 loads, 0 stores */
u8 pad_13E[0x2];
u32 unk_140; /* 3 loads, 0 stores */
u8 pad_144[0x2];
s16 unk_146; /* 4 loads, 0 stores */
s16 unk_148; /* 2 loads, 0 stores */
u8 pad_14A[0x2];
} fn_1_E8938_Obj_1_bss_8B3A0;
/* lbl_1_bss_3BE0: .bss size 0x4, referenced by 77 functions, shape {'object': 259, 'pointer': 61} */

/* Generated by `fzgx headers --module main_rel --tu phys.c`: globals of phys.c (referenced by its */
/* functions or living in its .data block), layouts recovered from every access in the module. */
/* (*((fn_1_E8938_Obj_1_bss_7AE88 *)&lbl_1_bss_7AE88)): .bss size 0x30, 11 refs from phys.c */
/* one layout for every TU header that declares this symbol (librarian, typedefs.json) */
typedef struct {
u8 pad_0[0x554];
f32 unk_554; /* 1 loads, 0 stores */
u8 pad_558[0x24];
f32 unk_57C; /* 1 loads, 0 stores */
u8 pad_580[0x6C];
f32 unk_5EC; /* 1 loads, 0 stores */
u8 pad_5F0[0x14EC];
f32 unk_1ADC; /* 1 loads, 0 stores */
u8 pad_1AE0[0x24];
f32 unk_1B04; /* 1 loads, 0 stores */
u8 pad_1B08[0x6C];
f32 unk_1B74; /* 1 loads, 0 stores */
u8 pad_1B78[0xAFC];
f32 unk_2674; /* 1 loads, 0 stores */
u8 pad_2678[0x24];
f32 unk_269C; /* 1 loads, 0 stores */
u8 pad_26A0[0x6C];
f32 unk_270C; /* 1 loads, 0 stores */
u8 pad_2710[0x508C];
f32 unk_779C; /* 2 loads, 0 stores */
u8 pad_77A0[0x24];
f32 unk_77C4; /* 2 loads, 0 stores */
u8 pad_77C8[0x6C];
f32 unk_7834; /* 2 loads, 0 stores */
} fn_1_E8938_Obj_1_bss_7AE88_At10;
typedef struct {
uptr unk_0; /* 13 loads, 3 stores */
s16 unk_4; /* 12 loads, 3 stores */
u8 pad_6[0x2];
uptr unk_8; /* 12 loads, 3 stores */
s16 unk_C; /* 11 loads, 5 stores */
u8 pad_E[0x2];
fn_1_E8938_Obj_1_bss_7AE88_At10 *unk_10; /* 20 loads, 3 stores */
s16 unk_14; /* 11 loads, 5 stores */
u8 pad_16[0x2];
uptr unk_18; /* 12 loads, 3 stores */
s16 unk_1C; /* 11 loads, 3 stores */
u8 pad_1E[0x2];
uptr unk_20; /* 12 loads, 3 stores */
s16 unk_24; /* 11 loads, 4 stores */
u8 pad_26[0x2];
uptr unk_28; /* 12 loads, 3 stores */
s16 unk_2C; /* 12 loads, 5 stores */
u8 pad_2E[0x2];
} fn_1_E8938_Obj_1_bss_7AE88;

/* lbl_1_data_3DC98: .data size 0x6, 4 refs from phys.c */

/* Paired-single vector kernels recovered from retail code (2026-09-15).
 *
 * Retail's x/y lanes are handled by psq_l/psq_st with a displacement and the
 * z lane by lfs/stfs. MWCC's __vec2x32float__ type only ever emits the indexed
 * psq_lx/psq_stx forms, so the displacement form can come only from inline
 * assembly inlined into the caller; the compiler then allocates the registers
 * and schedules these instructions together with the surrounding code, which
 * is what the retail streams show. Pointers are untyped so every per-block Vec
 * typedef can be passed without a cast. */
/* ab = a - b */
typedef struct E8938Render {
u8 pad0[8]; E8938Vec center; f32 radius;
u8 pad18[0xc]; u32 field24; /* Model.buf: the 32-bit handle of the model's texture objects, written natively by the loader */
} E8938Render;
typedef struct E8938Frame { u32 field0; char *name; E8938Render *object; u32 fieldc; } E8938Frame;
typedef struct E8938Model { u32 field0; s32 count; E8938Frame *frames; } E8938Model;
typedef struct E8938Phys {
u32 render; /* 32-bit model handle stored by fn_1_E252C (fn_1_E86FC's value): FZGX_MMU_ADDR */
u32 field4; s16 id; u8 pada[0x4a];
E8938Vec pos; u8 pad60[0x24]; f32 scale;
u8 pad88[0x3c]; f32 matrix[12];
f32 sx, sy, sz; s32 sector;
u8 pad104[0x34]; u64 flags; u8 pad140[0x68];
} E8938Phys;
typedef struct E8938Angles { s16 x,y,z; } E8938Angles;
typedef struct E8938Mtx { f32 m[12]; } E8938Mtx;
static inline ColiSub54 *E8938_find(char *name) {
s16 i;
for (i=0; i < (s32)COLI_HDR->sub54Count; i++) {
if (fn_8006FC5C(((E8938Model *)COLI_HDR->sub54[i].unk_8)->frames->name,
name,((u32)strlen(name))))
return &COLI_HDR->sub54[i];
}
return 0;
}
static inline E8938Phys *E8938_get_impl(fn_1_E8938_Obj_1_bss_7AE88 *groups,s16 group,s16 index) {
switch(group) {
case 0: return &((E8938Phys *)groups->unk_0)[index];
case 1: return &((E8938Phys *)groups->unk_8)[index];
case 2: return &((E8938Phys *)groups->unk_10)[index];
case 3: return &((E8938Phys *)groups->unk_18)[index];
case 4: return &((E8938Phys *)groups->unk_20)[index];
case 5: return &((E8938Phys *)groups->unk_28)[index];
}
return 0;
}
static inline s16 E8938_count_impl(fn_1_E8938_Obj_1_bss_7AE88 *groups,s16 group) {
switch(group) {
case 0: return groups->unk_4;
case 1: return groups->unk_C;
case 2: return groups->unk_14;
case 3: return groups->unk_1C;
case 4: return groups->unk_24;
case 5: return groups->unk_2C;
}
return -1;
}
#if 0
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780[8] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0xBF800000, 0x3F7FFFFE, 0x3F800001, 0xBF800001, 0xBF7FFFFE, 0x0, 0x3E800000, 0x0
};
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_20[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x40A00000
};
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_67A8[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3F800000, 0xFF00FF, 0x3DCCCCCD
};
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_67B4[39] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3F000000, 0x41200000, 0x43360B61, 0x43300000, 0x0, 0xBB326750, 0x0, 0x3F800000,
    0x0, 0x0, 0x3F800000, 0x0, 0x3F800000, 0x0, 0x0, 0x38C90FDB,
    0x3FC00000, 0xB4000000, 0x34000000, 0x43300000, 0x80000000, 0x42700000, 0x49742400, 0x48742400,  /* fzgx-allow: A1 retail data bytes */
    0x41A00000, 0x0, 0x3F800000, 0x0, 0x0, 0x3F800000, 0x0, 0xBC23D70A,
    0x3C23D70A, 0xBF8147AE, 0x38D1B717, 0x0, 0x3F800000, 0x0, 0x3F7D70A4
};
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_D0[81] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x40000000, 0x80000000, 0x406B0000, 0x0, 0x400921FB, 0x60000000, 0x40100000, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x404E0000, 0x0, 0x3F8147AE, 0x3D4CCCCD, 0x3F8020C5, 0x3F666666, 0x40400000, 0x3FE00000,
    0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000, 0x3F4CCCCD, 0x3ADA740E, 0x3E99999A,
    0x3C888889, 0x4B189680, 0x4A989680, 0x42C80000, 0x0, 0x3F800000, 0x0, 0x1060002,
    0x5800A6, 0x5800A6, 0x5800A6, 0x5800A6, 0x5800A6, 0x5800A6, 0x5800A6, 0x5800A6,
    0xFE0001, 0x5800A6, 0x5800A6, 0x5800A7, 0x5800A7, 0x5800A7, 0x5800A7, 0x5800A7,
    0x5800A7, 0x5A00A8, 0x5C00A8, 0x1000002, 0x5F00A8, 0x5C00A8, 0xFE0000, 0xFE0000,
    0xFE0000, 0xFE0000, 0xFE0000, 0xFE0000, 0xFE0000, 0xFE0000, 0xFE0000, 0xFE0000,
    0x1020002, 0x20103, 0xFE0001, 0xFE0001, 0xFE0001, 0xFE0001, 0xFE0001, 0x3C8EFA35,
    0xC0400000, 0x40400000, 0xC0400000, 0x40400000, 0x41200000, 0x3F000000, 0x3F000000, 0x3F000000,  /* fzgx-allow: A1 retail data bytes */
    0x3F000000
};
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6994[92] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x43A00000, 0x43600000, 0x0, 0x43700000, 0x437F0000, 0x44200000, 0x43F00000, 0x3FA2A2A3,
    0x0, 0x3F800000, 0x0, 0xC61C4000, 0x46AFC800, 0x4622F983, 0x3ECCCCCD, lbl_1_data_3DF68__fzgx_offset_0,
    lbl_1_data_3DF70__fzgx_offset_0, lbl_1_data_3DF78__fzgx_offset_0, lbl_1_data_3DF80__fzgx_offset_0, lbl_1_data_3DF8C__fzgx_offset_0, lbl_1_data_3DF98__fzgx_offset_0, lbl_1_data_3DFA4__fzgx_offset_0, lbl_1_data_3DFB0__fzgx_offset_0, lbl_1_data_3DFB8__fzgx_offset_0,
    lbl_1_data_3DFC0__fzgx_offset_0, lbl_1_data_3DFC8__fzgx_offset_0, lbl_1_data_3DFD8__fzgx_offset_0, lbl_1_data_3DFE4__fzgx_offset_0, lbl_1_data_3DFF0__fzgx_offset_0, lbl_1_data_3DFF8__fzgx_offset_0, lbl_1_data_3E004__fzgx_offset_0, lbl_1_data_3E00C__fzgx_offset_0,
    lbl_1_data_3E01C__fzgx_offset_0, lbl_1_data_3E02C__fzgx_offset_0, lbl_1_data_3E034__fzgx_offset_0, lbl_1_data_3E03C__fzgx_offset_0, lbl_1_data_3E048__fzgx_offset_0, lbl_1_data_3E058__fzgx_offset_0, lbl_1_data_3E064__fzgx_offset_0, lbl_1_data_3E070__fzgx_offset_0,
    lbl_1_data_3E07C__fzgx_offset_0, lbl_1_data_3E088__fzgx_offset_0, lbl_1_data_3E094__fzgx_offset_0, lbl_1_data_3E09C__fzgx_offset_0, lbl_1_data_3E0A4__fzgx_offset_0, lbl_1_data_3E0B0__fzgx_offset_0, lbl_1_data_3E0B8__fzgx_offset_0, lbl_1_data_3E0C0__fzgx_offset_0,
    lbl_1_data_3E0CC__fzgx_offset_0, lbl_1_data_3E0D8__fzgx_offset_0, lbl_1_data_3E0E4__fzgx_offset_0, lbl_1_data_3E0E8__fzgx_offset_0, lbl_1_data_3E0F4__fzgx_offset_0, lbl_1_data_3E100__fzgx_offset_0, lbl_1_data_3E10C__fzgx_offset_0, lbl_1_data_3E114__fzgx_offset_0,
    lbl_1_data_3E120__fzgx_offset_0, lbl_1_data_3E128__fzgx_offset_0, lbl_1_data_3E130__fzgx_offset_0, lbl_1_data_3E138__fzgx_offset_0, lbl_1_data_3E140__fzgx_offset_0, lbl_1_data_3E148__fzgx_offset_0, 0x0, 0x3F800000,
    0x0, 0xFFFFFFFF, 0x0, 0x3F800000, 0x0, 0x42480000, 0xBDCCCCCD, lbl_1_data_3E198__fzgx_offset_0,
    lbl_1_data_3E19C__fzgx_offset_0, lbl_1_data_3E1A0__fzgx_offset_0, lbl_1_data_3E1A4__fzgx_offset_0, lbl_1_data_3E1A8__fzgx_offset_0, 0xFF0000, 0xFFFFFF00, 0x43E10000, 0xFF00FF,
    0xFFFF00, 0xFF000000, 0x0, 0x0, 0x0, 0x447A0000, 0x0, 0x3F800000,
    0x0, 0x42480000, 0x0, 0x0
};
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_384[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x0, 0x0
};
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_390[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x0, 0x3F800000
};
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_39C[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0xC0400000  /* fzgx-allow: A1 retail data bytes */
};
static const u32 fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_3A0[16] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0xC0000000, 0x43330000, 0x425C0000, 0x47AFC800, 0x0, 0x0, 0x3F800000, 0xFF0000,  /* fzgx-allow: A1 retail data bytes */
    0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0x43480000, 0xFFFF0000, 0x0
};
#pragma section code_type ".fzgxpool"
static void fzgx_data_layout_lbl_1_rodata_6780(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780;
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_20;
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_67A8;
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_67B4;
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_D0;
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6994;
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_384;
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_390;
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_39C;
    s = *(u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_3A0;
}
#pragma section code_type ".text"
#endif
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780 (pool)
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_20 (pool+0x20)
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_67A8 (pool+0x28)
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_D0 (pool+0xd0)
#ifdef __MWERKS__
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_384 (pool+0x384)
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_390 (pool+0x390)
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_39C (pool+0x39c)
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_3A0 (pool+0x3a0)
#else
/* past the pointer-free pool: lbl_1_rodata_6A98's literal words, by name */
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_384 ((const u8 *)&lbl_1_rodata_6A98.at_6C)
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_390 ((const u8 *)&lbl_1_rodata_6A98.at_78)
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_39C ((const u8 *)&lbl_1_rodata_6A98.at_84)
#define fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_3A0 ((const u8 *)&lbl_1_rodata_6A98.at_88)
#endif
static inline f32 E8938_lensq(E8938Vec *v) {
f32 mag;
mag=v->x*v->x;
mag=__fmadds(v->y,v->y,mag);
mag=__fmadds(v->z,v->z,mag);
return mag;
}
static inline s32 E8938_overlap(E8938Phys *a, E8938Phys *b, u8 *pool) {
E8938Vec d;
f32 r;
psvec_sub(&a->pos, &b->pos, &d);
d.y=*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_20));
r=FZGX_FMULS(a->scale,a->sx);
if ((r+(f32)FZGX_FMULS(b->scale,b->sx))*(r+(f32)FZGX_FMULS(b->scale,b->sx)) >= E8938_lensq(&d)) return 1;
return 0;
}
#pragma opt_lifetimes off
s32 fn_1_E8938(u32 arg0, u32 arg1) {
u8 *p_lbl_1_data_3DC98;
u8 *pool;
fn_1_E8938_Obj_1_bss_7AE88 *p_lbl_1_bss_7AE88;
s32 v0;
s32 v1;
Sig_fn_1_24F10_Fn_1_24F10 *v2;
Sig_fn_1_24F10_Fn_1_24F10 *t0;
E8938Mtx matrix;
char name[32];
E8938Vec delta;
E8938Vec base;
E8938Vec facing;
f32 quat[4];
E8938Vec origin;
E8938Angles angles;
ColiSub54 *entry;
E8938Render *render;
E8938Phys *p;
s16 j;
s16 i;
s16 k;
s32 visible;
s32 near;
s32 middle;
s16 distance;
s32 difference;
s32 mode;
f32 factor1;
f32 factor2;
f32 size;
f32 depth;
f32 f;
p_lbl_1_data_3DC98=(u8 *)&lbl_1_data_3DC98;
p_lbl_1_bss_7AE88=(fn_1_E8938_Obj_1_bss_7AE88 *)&(*((fn_1_E8938_Obj_1_bss_7AE88 *)&lbl_1_bss_7AE88));
pool=(u8 *)(((const f32 *)&lbl_1_rodata_6780));

t0=((Sig_fn_1_24F10_Fn_1_24F10 *)fn_1_86254((*((fn_1_E8938_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)).unk_9E));
v0=0;
v1=0;
v2=t0;
entry=E8938_find((char *)FZGX_DATA_STR(p_lbl_1_data_3DC98, 0x674, lbl_1_data_3E1A8, 0x164));
#ifndef __MWERKS__
if (entry == NULL) return 0; /* host only: lookup miss, retail reads low memory */
#endif
render=((E8938Model *)entry->unk_8)->frames->object;
fn_80073778((void *)FZGX_MMU_ADDR(render->field24),0);
fn_80073778((void *)FZGX_MMU_ADDR(render->field24),1);
origin=*(E8938Vec *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_384));
lbl_8006D7DC(&origin);
lbl_8006DB74(&matrix);
lbl_8006DFE8(&matrix);
fn_80072558();
f=(*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_20))) ;
fn_1_5621C(f,f,f,f);
for (i=2;i<=34;i++) {
if (*((E8938State *)v2->links.unk_49C)->current+3 < i || *((E8938State *)v2->links.unk_49C)->current-2 > i) continue;
sprintf(name,(char *)FZGX_DATA_STR(p_lbl_1_data_3DC98, 0x680, lbl_1_data_3E1A8, 0x170),i);
if (i==11) sprintf(name,(char *)FZGX_DATA_STR(p_lbl_1_data_3DC98, 0x68c, lbl_1_data_3E1A8, 0x17c));
entry=E8938_find(name);
#ifndef __MWERKS__
if (entry == NULL) continue; /* host only: lookup miss, retail reads low memory */
#endif
render=((E8938Model *)entry->unk_8)->frames[((E8938Model *)entry->unk_8)->count-1].object;
if (fn_1_54E34(GCMF_CENTER((u8 *)render),GCMF_RADIUS((u8 *)render))) fn_1_556B8(render);
}
for (j=1;j<=5;j++) {
sprintf(name,(char *)FZGX_DATA_STR(p_lbl_1_data_3DC98, 0x698, lbl_1_data_3E1A8, 0x188),j);
entry=E8938_find(name);
#ifndef __MWERKS__
if (entry == NULL) continue; /* host only: lookup miss, retail reads low memory */
#endif
render=((E8938Model *)entry->unk_8)->frames[((E8938Model *)entry->unk_8)->count-1].object;
if (fn_1_54E34(GCMF_CENTER((u8 *)render),GCMF_RADIUS((u8 *)render))) fn_1_556B8(render);
}
f=(*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_67A8))) ;
fn_1_5621C(f,f,f,f);
fn_80074918(1,1,0);
for(i=0;i<6;i++) {
for(k=0;k<E8938_count_impl(p_lbl_1_bss_7AE88,i) ;k++) {
visible=0; near=0; middle=0;
p=E8938_get_impl(p_lbl_1_bss_7AE88,i,k) ;
lbl_8006DFE8(&p->matrix);
if(fn_1_54F5C(GCMF_CENTER((u8 *)FZGX_MMU_ADDR(p->render)),GCMF_RADIUS((u8 *)FZGX_MMU_ADDR(p->render)),(((p->sx>p->sy?p->sx:p->sy))>p->sz?((p->sx>p->sy?p->sx:p->sy)):p->sz) )) visible=1;
difference=p->sector-*((E8938State *)v2->links.unk_49C)->current;
distance=difference < 0 ? -difference : difference;
if(distance<2) near=1;
else if(distance<4) middle=1;
else continue;
if (!(p->flags & 0x2000000000ULL)) continue;
if(visible!=1 && near!=1) continue;
mode=5;
if(near==1) mode=16;
else if(middle==1) mode=6;
base=*(E8938Vec *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_390));
size=p->sx*p->scale;
depth=(*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_D0))) *size;
fn_1_681C(v2->field475, (u32 *)(void *)(&delta));
psvec_sub(&p->pos,&delta,&delta);
delta.y=(*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_20))) ;
mathutil_mtxA_rotate_x(0x4000);
{
f32 x, z, y, mag;
x=delta.x;
y=delta.y;
mag=x*x;
mag=__fmadds(y,y,mag);
z=delta.z;
mag=__fmadds(z,z,mag);
f=mag;
}
if(((*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_D0))) +size)*((*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_D0))) +size)>=f) {
if(*(s16 *)((u8 *)game_camera_get()+0xa4)==0) continue;
fn_80008BA8(&facing,&v2->field1bc,12);
fn_8006E978( (f32 *)(void *)(quat), (Vec3 *)(void *)(&base), (Vec3 *)(void *)(&facing));
mathutil_mtxA_from_quat(quat);
fn_8006F6A8( (BgForMatrixAngles *)(void *)(&angles));
factor1=(*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_39C))) *size;
psvec_scale(&facing,factor1,&facing);
} else {
facing.x=(*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_20))) ; facing.y=(*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_67A8))) ; facing.z=(*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_20))) ;
fn_8006E978( (f32 *)(void *)(quat), (Vec3 *)(void *)(&base), (Vec3 *)(void *)(&facing));
mathutil_mtxA_from_quat(quat);
fn_8006F6A8( (BgForMatrixAngles *)(void *)(&angles));
factor2=(*(f32 *)(((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_3A0))) *size;
psvec_scale(&facing,factor2,&facing);
}
lbl_8006D7DC(&p->pos);
lbl_8006E0A4(&facing);
mathutil_mtxA_rotate_z(angles.z);
mathutil_mtxA_rotate_y(angles.y);
mathutil_mtxA_rotate_x(angles.x);
lbl_8006E15C(size,size,depth);
lbl_8006DB74(&matrix);
lbl_8006DFE8(&matrix);
fn_80072558();
if(p->id==4 && E8938_overlap(p,&((E8938Phys *)p_lbl_1_bss_7AE88->unk_10)[3],((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780)) ) continue;
if(p->id==15 && E8938_overlap(p,&((E8938Phys *)p_lbl_1_bss_7AE88->unk_10)[16],((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780)) ) continue;
if(p->id==22 && E8938_overlap(p,&((E8938Phys *)p_lbl_1_bss_7AE88->unk_10)[23],((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780)) ) continue;
if(p->id==63 && E8938_overlap(p,&((E8938Phys *)p_lbl_1_bss_7AE88->unk_10)[72],((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780)) ) continue;
if(p->id==69 && E8938_overlap(p,&((E8938Phys *)p_lbl_1_bss_7AE88->unk_10)[72],((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780)) ) continue;
if(p->id==103 && E8938_overlap(p,&((E8938Phys *)p_lbl_1_bss_7AE88->unk_10)[117],((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780)) ) continue;
if(p->id==104 && E8938_overlap(p,&((E8938Phys *)p_lbl_1_bss_7AE88->unk_10)[118],((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780)) ) continue;
if(p->id==115 && E8938_overlap(p,&((E8938Phys *)p_lbl_1_bss_7AE88->unk_10)[116],((u8 *)fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780)) ) continue;
fn_80074918(1,1,0);
fn_800728A8(2,1,0,10);
fn_80072864(1);
fn_80037E30(mode);
fn_800728A8(2,1,0,10);
fn_80072864(2);
fn_80037E30(mode);
}
}
fn_80072864(2);
fn_800728A8(0,1,0,10);
fn_80074918(1,1,1);
return 0;
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_E8938 */

/* fzgx:begin fn_1_E95B4 */
/* table[233..235] are lbl_1_rodata_6A98's literal words at_8C..at_94 */
#ifdef __MWERKS__
#define E95B4_6A98(table, index, field) ((table)[index])
#else
#define E95B4_6A98(table, index, field) PHYS_6A98_F32(field)
#endif
void fn_1_E95B4(void) {
    const f32 *table = lbl_1_rodata_6780;
    Obj_1_bss_7AEB8 *state;
    Obj_1_bss_7AEB8 *state_after;
    Obj_1_bss_7AEB8 *state_final;
    Camera *camera;
    f32 camera_y;

    if ((lbl_1_bss_7AEB8.unk_0 & (0xFFFFFFFFu << 31)) == 0) {
        return;
    }

    camera = ((Camera *)game_camera_get());
    state = &lbl_1_bss_7AEB8;
    state->unk_254 = camera->unk_8;
    camera = ((Camera *)game_camera_get());
    camera_y = state->unk_254;
    state_after = &lbl_1_bss_7AEB8;
    state_after->unk_258 = camera->unk_C;

    if (camera_y < table[10] || camera_y > E95B4_6A98(table, 233, at_8C)) {
        state->unk_254 = E95B4_6A98(table, 234, at_90);
        state_after->unk_258 = fn_1_A6FE8();
    }

    state_final = &lbl_1_bss_7AEB8;
    state_final->unk_25C = table[12];
    state_final->unk_260 = E95B4_6A98(table, 235, at_94);
    fn_1_8D1C8(state_final->pad_210, fn_1_E8938, 0);
}
#undef fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780
#undef fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_20
#undef fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_67A8
#undef fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_D0
#undef fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_384
#undef fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_390
#undef fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_39C
#undef fn_1_E8938__fzgx_pool_rodata_lbl_1_rodata_6780_3A0
/* fzgx:end fn_1_E95B4 */

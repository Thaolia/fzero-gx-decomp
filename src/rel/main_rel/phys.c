#include "types.h"
#include "gcmf_be.h"
#include "font_packet_tail.h"
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/coli_work.h"
#include "mmu_addr.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/phys.h"
#include "psvec.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/bg_for.h"
#include "rel/main_rel/phys_elem.h"
#include "rel/main_rel/spline.h"
#include "mathutil_lc.h"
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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} E3C38Vec;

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

typedef struct {
    u8 pad_0[0x7C];
    E3C38Vec unk_7C;
    u8 pad_88[0x3EC];
    s8 unk_474;
} E3C38Car;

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
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void lbl_8006DAEC(void);
extern void lbl_8006DD14(void *, void *);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2);
extern void lbl_8006DB74(void *);
extern void lbl_8006DCDC(void);
extern void lbl_8006DB30(void);
extern void fn_1_E1408(void *, void *);
extern s16 fn_1_E5430(s16);
extern void * fn_1_E54A8(s16, s16);
extern void fn_1_E1A00(void *, void *);
extern void fn_1_E2DCC(void);
extern void fn_1_E252C(s16 arg0, s16 arg1, Sig_fn_1_E1E9C_fn_1_E1E9C_PhysObj * arg2);
extern void fn_1_E2AE8(void);
extern s16 fn_1_7B054(void);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: unprototyped to match the K&R device definition below */
extern void fn_1_E5930();
#else
extern void fn_1_E5930(void *base, u64 mask);
#endif
extern Obj_1_bss_84428 *fn_1_FB0A8(void);
extern void fn_1_E1C10(void);
extern void fn_1_E87A4(f64, f64);
extern const f32 lbl_1_rodata_6994;
extern f32 lbl_1_rodata_6998[13];
extern u8 lbl_1_bss_9C[12];
extern u32 lbl_801A6410;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern void fn_1_8D1C8(void *object, void *callback, void *arg);
extern void lbl_8006DCA4(void);
extern f32 fn_1_A71AC(void);
extern void fn_8006F828(void *arg0, Vec3 *arg1, f32 arg2);
extern void fn_1_E4A38(uptr arg0, s16 arg1, s16 arg2, Cb arg3);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern f32 lbl_1_rodata_67A8;
extern const E3C38Vec lbl_1_rodata_6A8C;
extern char *strstr(const char *str, const char *needle);
extern size_t strlen(const char *str);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072EDC(s32 arg0, s32 arg1);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80073778(void *obj, s32 index);
extern void fn_80015C1C(f32 *out, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
#ifdef __MWERKS__
extern f32 lbl_1_rodata_6780[236];
#else
#include "rel/main_rel/phys_pool.h"
extern f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
extern f32 fn_1_A6FE8(void);
extern s32 fn_1_E8938(u32 arg0, u32 arg1);
extern u32 fn_1_3F8C0(void);
extern int fn_80008E84(int heap);
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C94C[67];
#else
#define lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
extern void fn_1_EE530(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_7ECB4[72];
#else
#define lbl_1_bss_7ECB4 (*(u8 (*)[72])&GHOST_BSS.unk_3B34)
#endif
extern void fn_1_BC29C(void);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(int index);
extern void fn_1_484CC(s32 index);
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern void fn_1_9C724(void);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail leaves f1 unset at these calls; the definition's f32
 * parameter is overwritten before any read */
extern void fn_1_DD890(void *obj);
#define PHYS_DD890_CALL(obj) fn_1_DD890(obj)
#else
extern void fn_1_DD890(void *obj, f32 unused);
#define PHYS_DD890_CALL(obj) fn_1_DD890(obj, 0.0f)
#endif
extern void fn_1_9CC40(void);
extern const LocalStruct lbl_1_rodata_26F8;
extern s8 fn_1_A5DC4(void);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: the definition's s16 sizes change the argument setup */
extern s32 fn_1_4E92C(const void *src, u32 format, u16 width, u16 height, void *pixels);
#else
extern s32 fn_1_4E92C(const void *src, u32 format, s16 width, s16 height, void *pixels);
#endif
extern u32 lbl_801A66A0;
extern void fn_1_DE9C4(E3C38Obj *obj);
extern void fn_1_DE4B0(void *obj, E3C38Vec *normal);
extern f32 lbl_8006D0B4(f32 value);
extern f32 lbl_8006D534(E3C38Vec *a, E3C38Vec *b);
extern void lbl_8006D5F0(E3C38Vec *a, E3C38Vec *out, f32 scale);
extern f32 lbl_8006D668(void *);
extern void fn_1_E1934(void *obj, void *base, s16 limit);
extern s8 fn_1_86624(void);
extern void *fn_1_86254(s32 index);
extern void fn_1_DFBBC(E3C38Car *car, E3C38Obj *obj);
extern s32 fn_1_E07B8(Obj *obj);
extern void fn_1_E57FC(void *object, void *source);
extern void fn_1_E5988(void *base, void *value);
extern void fn_1_E58CC(void *base, const void *value);
extern void lbl_8006D7DC(void *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern void lbl_8006E13C(void *);
extern void fn_1_E3C38(E3C38Obj *objs, s16 count);
#ifdef __MWERKS__
extern u8 lbl_1_rodata_69D0[188];
#else
#include "rel/main_rel/data/lbl_1_rodata_69D0.h"
#endif
extern void fn_1_4AE0C(const char* format, ...);
extern const f64 lbl_1_rodata_6800;
extern void fn_1_496FC(f32 value1, f32 value2);
extern f32 lbl_1_rodata_69CC;
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_A8EF8(s16 arg0, s16 arg1);
extern f32 __fabsf(f32);
extern u32 lbl_801A63C0;
extern s16 fn_1_DF2A4(E5CC4Vec *pos, E5CC4Vec *prev, void *mtx, E5CC4Vec *point, E5CC4Vec *normal, E5CC4Vec *hit, E5CC4Vec *out, f32 radius, f32 height);
extern u16 lbl_1_bss_7B14C[26];
#include "font_color.h"
#include "fzgx_interior.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/data_str_at.h"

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
extern void lbl_8006DBAC(void *);
extern void lbl_8006E1C0(void *, void *);
extern void lbl_8006D758(void);
extern void lbl_8006E1B0(void *, void *);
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
extern u8 * fn_1_14F04(void);
extern s32 fn_1_20A5C(Vec3 *pos, f32 *out_t);
extern void fn_1_17920(s32 index, f32 t, void *arg1);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail loads the f32 before the integer arguments */
extern f32 fn_1_9E14C(f32 t, s32 count, void *keys);
#define FN_1_9E14C(count, keys, t) fn_1_9E14C(t, count, keys)
#else
extern f32 fn_1_9E14C(s32 count, void *keys, f32 t);
#define FN_1_9E14C(count, keys, t) fn_1_9E14C(count, keys, t)
#endif
extern void lbl_8006E0B4(f32, f32, f32);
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
#ifdef __MWERKS__
extern u32 lbl_1_rodata_6A98[50];
#endif
extern void fn_1_57714(u8 zMode);
extern f32 lbl_1_rodata_67B4[19];
extern void fn_1_5773C(E5AE0Vec *a, E5AE0Vec *b, u8 *c);
extern void lbl_8006E0A4(void *);
extern void fn_80072558(void);
extern void fn_1_E5AE0(s16 a, s16 b, f32 w, f32 h);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern void fn_1_E7524(PhysDebugObj *obj);
extern void lbl_8006DFE8(void *);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern void fn_1_556B8(void *value);
extern s32 fn_1_54F5C(void *arg0, f32 arg1, f32 arg2);
extern int sprintf(char *s, const char *format, ...);
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_1_681C(u32 index, u32 *output);
extern void fn_8006E978(f32 *arg0, Vec3 *arg1, Vec3 *arg2);
extern void mathutil_mtxA_from_quat(void *);
extern void lbl_8006E15C(f32,f32,f32);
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

/* fzgx:begin fn_1_E1C10 */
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
#include "rel/main_rel/scene_state.h"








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

typedef struct RoData_6780 {
    u8 pad_0[0x34];
    f32 unk_34;
    u8 pad_38[0x8];
    f64 unk_40;
    u8 pad_48[0x1CC];
    f32 unk_214;
    u8 pad_218[0x4];
    u32 unk_21C;
    f32 unk_220;
    f32 unk_224;
    f32 unk_228;
    f32 unk_22C;
    f32 unk_230;
} RoData_6780;

typedef struct Node_80077E0C {
    u8 pad[8];
    struct Node_80077E0C *child;
} Node_80077E0C;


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
    f32 sq = x * x;
    f32 y = v->y;
    f32 z = v->z;

    sq = y * y + sq;
    sq = z * z + sq;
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
    result = ax * bx;
    result += ay * by;
    result += az * bz;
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
    y = az * bx;
    y -= ax * bz;
    z = ax * by;
    z -= ay * bx;
    x = ay * bz;
    x -= az * by;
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
            fn_1_DFBBC(car, obj);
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
        fn_1_DE9C4(obj);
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
        fn_1_DE4B0(obj, &obj->unk_11C);
        if ((obj->unk_138 & 0x8000) != 0) {
            len = lbl_8006D0B4(fn_1_E3C38_len2(&obj->unk_2C));
            if ((obj->unk_138 & 0x10000000) == 0 || 0.0f != len) {
                dot = lbl_8006D534(&obj->unk_2C, &obj->unk_11C);
                if (!(dot > 0.0f)) {
                    /* fzgx-allow: S2 volatile view keeps the verified load order */
                    k = -(((obj->unk_138 & 0x10000000) != 0) ? *(volatile f32 *)&obj->unk_20 : obj->unk_24);
                    push = dot * (k * len);
                    side = lbl_8006D0B4(1.0f - (f32)(dot * dot));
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
            fn_1_E1934(cur, objs, count);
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
            fn_1_E07B8((Obj *)cur);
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
                            fn_1_E1A00(obj, lbl_1_data_3DE40);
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

typedef struct {
    u8 unk_00[0x50];
    f32 unk_50;
    u8 unk_54[0x10];
} Sig_fn_1_E52F8_Arg;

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
        return (void *)0;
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
typedef struct {
    u32 unk0;
    f32 value;
} E5734Obj;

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
    e->unk_54.x = (f32)(scale * (e->unk_8 % n)) - 0.5f * scale * n;
    e->unk_54.y = scale * (e->unk_8 / (n * n));
    e->unk_54.z = (f32)(scale * ((e->unk_8 % (n * n)) / n)) - 0.5f * scale * n;
    fn_80008BA8(&e->unk_60, &e->unk_54, 0xC);
}

static inline f32 E5CC4_len2(E5CC4Vec *v) {
    f32 x = v->x;
    f32 sq = x * x;
    f32 y = v->y;
    f32 z = v->z;

    sq = y * y + sq;
    sq = z * z + sq;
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
    result += ay * by;
    result += az * bz;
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
    y -= ax * bz;
    z = ax * by;
    z -= ay * bx;
    x = ay * bz;
    x -= az * by;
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
            side = lbl_8006D0B4(1.0f - (f32)(dot * dot));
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
    fn_1_DE4B0(e, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4);
    if ((e->unk_138 & 0x8000) != 0) {
        len = lbl_8006D0B4(E5CC4_len2(&e->unk_2C));
        if ((e->unk_138 & 0x10000000) == 0 || 0.0f != len) {
            dot = lbl_8006D534(&e->unk_2C, &fn_1_E5CC4__lbl_1_bss_7B14C__fzgx_offset_4);
            if (!(dot > 0.0f)) {
                k = -(((e->unk_138 & 0x10000000) != 0) ? e->unk_20 : e->unk_24);
                push = dot * (k * len);
                side = lbl_8006D0B4(1.0f - (f32)(dot * dot));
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
                fn_1_E1A00(e, &lbl_1_data_3E190);
                E5CC4_place(e, 3.0f * (e->unk_84 * e->unk_F4.x), 5);
                e->unk_44.z = (E5CC4_rand() % 10) / 50.0f;
                e->unk_44.y = (E5CC4_rand() % 10) / 50.0f;
                e->unk_44.x = (E5CC4_rand() % 10) / 50.0f;
                e->unk_138 &= ~8ULL;
                e->unk_6C.x = 0.01745329238474369f * (E5CC4_rand() % 20 + 1);
                e->unk_6C.y = 0.01745329238474369f * (E5CC4_rand() % 20 + 1);
                e->unk_6C.z = 0.01745329238474369f * (E5CC4_rand() % 20 + 1);
            } else if ((lbl_1_bss_9F8[1].unk_0 >> 11) & 1) {
                fn_1_E1A00(e, &lbl_1_data_3E190);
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
            fn_1_E1934(collider, objs, count);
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

    e->unk_54 = (f32)(scale * (e->unk_8 % 5)) - 0.5f * scale * k;
    e->unk_58 = scale * (e->unk_8 / 25);
    e->unk_5C = (f32)(scale * ((e->unk_8 % 25) / 5)) - 0.5f * scale * k;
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
            fn_1_E1A00(e, name);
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
        if (entry != 0 && entry->unk_A == 4 && (entry->unk_138 & 0x80000000000ULL) == 0) {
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

    fn_1_E828C__fn_1_E828C_lbl_1_bss_7B14C__fzgx_offset_2C += (f32)(5.0f * lbl_1_bss_BF0[8]);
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

        if (strstr((const char *)FZGX_MMU_ADDR(entry->string), string) != 0) {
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
    u8 pad_0[0xC];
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
r=a->scale*a->sx;
if ((r+(f32)(b->scale*b->sx))*(r+(f32)(b->scale*b->sx)) >= E8938_lensq(&d)) return 1;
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
render=((E8938Model *)entry->unk_8)->frames[((E8938Model *)entry->unk_8)->count-1].object;
if (fn_1_54E34(GCMF_CENTER((u8 *)render),GCMF_RADIUS((u8 *)render))) fn_1_556B8(render);
}
for (j=1;j<=5;j++) {
sprintf(name,(char *)FZGX_DATA_STR(p_lbl_1_data_3DC98, 0x698, lbl_1_data_3E1A8, 0x188),j);
entry=E8938_find(name);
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
    f32 *table = lbl_1_rodata_6780;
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

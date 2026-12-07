#include "types.h"
#include "fzgx_ppcfp_expr.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/spline.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "rel/main_rel/bg_cas.h"
#include "game/vec3.h"
#include "dolphin/gx.h"
#include "lc_mtx.h"
#include "fzgx_endian.h"
#include "mmu_addr.h"
#include "fzgx_numconv.h"
#include "rel/main_rel/bg_cas_d_work.h"










typedef struct {
    u32 unk_0;
    u32 unk_4;
} CasObj;

typedef struct {
    f32 x, y, z;
} CasVec;

typedef struct {
    CasVec v;
    u8 pad_C[0x34];
} CasMtx;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CCE8_Vec3;

typedef struct F65Color { u8 r, g, b, a; } F65Color;

typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;
} fn_1_1018BC_Model;

typedef struct {
    u8 pad_0[0x20];
    u32 unk_20;
} fn_1_1018BC_Models;

typedef struct {
    u8 pad_0[0x8];
    fn_1_1018BC_Models *unk_8;
} fn_1_1018BC_Library;

typedef struct {
    u8 pad_0[0x10];
    u8 unk_10[0x30];
} fn_1_1018BC_Camera;

typedef struct {
    f32 x, y, z;
} fn_1_1018BC_Vec;

typedef struct {
    u8 r, g, b, a;
} fn_1_1018BC_Color;

typedef struct {
    fn_1_1018BC_Vec unk_0;
    fn_1_1018BC_Color unk_C;
} fn_1_1018BC_Vertex;
extern void *lbl_801A66CC;
extern void *lbl_801A6D00;
extern void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id);
extern void fn_1_1011CC(int, int);
extern void fn_1_1024F8(void);
extern void fn_1_102750(void);
extern void fn_1_102C08(void);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern void fn_1_55210(void *value);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_57720(u32 type, u32 src, u32 dst, u32 op);
extern u32 fn_1_584AC(void);
extern s32 fn_1_58C4(void);
extern void fn_1_681C(u32 index, u32 *output);
extern u32 fn_1_904(void);
extern u32 fn_1_914(void);
extern void fn_1_9A7A8(u32 *value);
extern void fn_1_9AD54(void);
extern void fn_1_9AD88(void);
extern void fn_1_9EDE8(void *);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);
extern void fn_8006E294(void *);
extern void fn_8006EDBC(Vec3 *arg0, Vec3 *arg1, s16 *arg2, s16 *arg3);
extern void fn_800720B0(s32 arg0);
extern void fn_8007245C(u32 value);
extern void fn_800724C8(void);
extern void fn_80072558(void);
extern void fn_80072864(u32 arg0);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_800735C8(s32 index, s32 value);
extern void fn_80073620(s32 index, s32 value);
extern void fn_80073678(u32 arg0);
extern void fn_80073778(void *obj, s32 index);
extern void fn_80073898(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80074660(u32 arg0);
extern void fn_80074788(u32 arg0);
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006D1BC(s32, f32 *, f32 *);
extern s32 lbl_8006D24C(f32, f32);
extern f32 lbl_8006D668(void *);
extern void lbl_8006D758(void);
extern void lbl_8006D7B0(void);
extern void lbl_8006D7DC(void *);
extern void lbl_8006D848(f32);
extern void lbl_8006D8D8(s16 angle);
extern void lbl_8006D9D8(void *);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E0A4(void *);
extern u32 lbl_8006E0C8(void *);
extern void lbl_8006E14C(f32);
extern void lbl_8006E15C(f32, f32, f32);
extern void lbl_8006E1B0(void *, void *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s16);
extern void mathutil_mtxA_rotate_z_s_c(f32, f32);
extern void *memset(void *, int, size_t);
extern void fn_1_FE7D8(u8 *, s32);
extern void fn_1_FEC7C(BgCasDWork *);
extern void fn_1_FED34(BgCasDWork *);
extern void fn_1_FF038(BgCasDWork *);
extern void fn_1_FF420(void *);
extern void fn_1_FF6B8(void *);
extern void fn_1_FFA0C(void *);
extern void fn_1_FFC60(BgCasDWork *);
extern void fn_1_FFE7C(BgCasDWork *);
extern void fn_1_10069C(void *);
extern void fn_800736C0(u32, F65Color);
extern void fn_1_9A508(void);
extern int sprintf(char *s, const char *format, ...);
extern uptr fn_1_435C(uptr value);
extern void fn_1_10161C(void);
extern void fn_1_1018BC(void);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_1_101BC4(uptr arg0);
extern void *fn_80071484(char *arg0);
extern void *fn_80070F44(char *arg0, void *arg1);
extern void GXInvalidateTexAll(void);
extern u8 lbl_1_data_3F0C0__fzgx_offset_0[];
extern u8 lbl_1_data_3F0DC__fzgx_offset_0[];
extern u8 lbl_1_data_3F0F8__fzgx_offset_0[];
extern CasVec lbl_1_rodata_77F8;
extern CasVec lbl_1_rodata_7804;
extern CasMtx *fn_80077B14(CasObj *);
extern fn_1_1018BC_Library *lbl_1_bss_38454;
extern fn_1_1018BC_Camera *camera_get_state_object(void);
extern void fn_1_49410(void);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4AE0C(const char* format, ...);
extern void fn_1_A8EB0(int arg0, int arg1);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_556B8(void *value);
extern void fn_1_57714(u8 zMode);
extern void fn_1_57BBC(fn_1_1018BC_Vertex *, fn_1_1018BC_Vertex *);

/* fzgx:begin fn_1_1014B4 */
#ifdef __MWERKS__
static u32 fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x23
};
static u32 fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_4[65] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x6D5F6675, 0x74320000, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x1
};
#else
/* retail's object lbl_1_data_3EFB8 (0x108 bytes: a word, then the 0x104-byte name table fn_1_1014B4 walks) is one object */
#define fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8 ((u32 *)lbl_1_data_3EFB8)
#define fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_4 ((u32 *)(lbl_1_data_3EFB8 + 4))
#endif
static uptr fn_1_101348__fzgx_pool_data_lbl_1_data_3F0C0[23] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x82A482CB, 0x82A482CB, 0x8382815B, 0x83682882, 0xBB82A482, 0xB382C882, 0xB5290000, 0x82D482E7,
    0x82F182D4, 0x82E782F1, 0x8382815B, 0x83682850, 0x41443029, 0x0, 0x82AE82E9, 0x82AE82E9,
    0x8382815B, 0x83682850, 0x41443129, 0x0, (uptr)lbl_1_data_3F0C0__fzgx_offset_0, (uptr)lbl_1_data_3F0DC__fzgx_offset_0, (uptr)lbl_1_data_3F0F8__fzgx_offset_0
};
#ifdef __MWERKS__
static u32 fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_164[6] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x74657374, 0x5F6D6F64, 0x656C2F25, 0x732F2573, 0x2E74706C, 0x0
};
#else
static char fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_164__fzgx_bytes[24] __attribute__((aligned(4))) = "\x74\x65\x73\x74\x5f\x6d\x6f\x64\x65\x6c\x2f\x25\x73\x2f\x25\x73\x2e\x74\x70\x6c\x00\x00\x00\x00";
#define fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_164 ((u32 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_164__fzgx_bytes)
#endif
#ifdef __MWERKS__
static u32 fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_17C[6] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x74657374, 0x5F6D6F64, 0x656C2F25, 0x732F2573, 0x2E676D61, 0x0
};
#else
static char fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_17C__fzgx_bytes[24] __attribute__((aligned(4))) = "\x74\x65\x73\x74\x5f\x6d\x6f\x64\x65\x6c\x2f\x25\x73\x2f\x25\x73\x2e\x67\x6d\x61\x00\x00\x00\x00";
#define fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_17C ((u32 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_17C__fzgx_bytes)
#endif
#ifdef __MWERKS__
static u32 fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_194[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x436C6F74, 0x6843616C, 0x63000000
};
#else
static char fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_194__fzgx_bytes[12] __attribute__((aligned(4))) = "\x43\x6c\x6f\x74\x68\x43\x61\x6c\x63\x00\x00\x00";
#define fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_194 ((u32 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_194__fzgx_bytes)
#endif
#ifdef __MWERKS__
static u32 fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_1A0[9] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x436C6F74, 0x68446973, 0x70000000, 0x25730000, 0x436C6F74, 0x68205465, 0x7374205B, 0x25735D20,
    0x25640A00
};
#else
static char fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_1A0__fzgx_bytes[36] __attribute__((aligned(4))) = "\x43\x6c\x6f\x74\x68\x44\x69\x73\x70\x00\x00\x00\x25\x73\x00\x00\x43\x6c\x6f\x74\x68\x20\x54\x65\x73\x74\x20\x5b\x25\x73\x5d\x20\x25\x64\x0a\x00";
#define fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_1A0 ((u32 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_1A0__fzgx_bytes)
#endif
#pragma section code_type ".fzgxpool"
static void fzgx_data_layout_lbl_1_data_3EFB8(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8;
    s = *(u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_4;
    s = *(u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3F0C0;
    s = *(u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_164;
    s = *(u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_17C;
    s = *(u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_194;
    s = *(u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_1A0;
}
#pragma section code_type ".text"

void fn_1_1014B4(u32 arg0, u32 arg1) {
    Obj_1_bss_85250 *p = (Obj_1_bss_85250 *)&lbl_1_bss_85250;
    
    char buf[0x108];
    u32 *obj;
    u32 d;
    u32 idx;

    p->unk_4 = 14;
    p->unk_8 = 0;
    p->unk_C = 0;
    p->unk_10 = 0;
    sprintf(buf, (const char *)(((u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_164)), ((u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8) + 4, ((u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8) + 4);
    p->unk_C = (uptr)fn_80071484(buf);
    sprintf(buf, (const char *)(((u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_17C)), ((u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8) + p->unk_8 * 0x104 + 4, ((u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8) + p->unk_8 * 0x104 + 4);
    p->unk_10 = fn_80070F44(buf, (void *)p->unk_C);
    GXInvalidateTexAll();
    fn_1_435C(arg0);
    fn_1_3F8C( (char *)(u8 *)(((u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_194)), (void *)(u32 (*)(void))(fn_1_10161C), (void *)(u32)(0), 5);
    fn_1_435C(arg1);
    fn_1_3F8C( (char *)(u8 *)(((u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8_1A0)), (void *)(u32 (*)(void))(fn_1_1018BC), (void *)(u32)(0), 5);
    p->unk_14 = 1;
    d = FZGX_BE32_LOAD(((u8 *)fn_1_101348__fzgx_pool_data_lbl_1_data_3EFB8) + p->unk_8 * 0x104);
    idx = (p->unk_4 + d) % d;
    p->unk_4 = idx;
    obj = *(u32 **)(((u8 *)p->unk_10) + 8) ;
    obj = (u32 *)FZGX_MMU_ADDR(*(u32 *)((u8 *)obj + idx * 8));  /* the table's entries hold 32-bit handles */
    if (obj != 0 && (obj[1] & 0x10)) {
        fn_1_101BC4( (uptr)(void *)(obj));
    }
}
/* fzgx:end fn_1_1014B4 */

/* fzgx:begin fn_1_10161C */
typedef unsigned char u8;
typedef unsigned short u16;


typedef float f32;


typedef struct {
u8 pad_0[0x8];
u32 unk_8;
} fn_1_10161C_Obj_1_bss_85250_At10;
typedef struct {
u8 unk_0;
u8 unk_1;
u8 unk_2;
u8 pad_3[0x1];
u16 unk_4;
u8 pad_6[0x2];
u32 unk_8;
u8 pad_C[0x4];
u32 unk_10;
f32 unk_14;
f32 unk_18;
u32 unk_1C;
u32 unk_20;
u32 unk_24;
u32 unk_28;
u32 unk_2C;
u32 unk_30;
f32 unk_34;
f32 unk_38;
f32 unk_3C;
f32 unk_40;
u8 pad_44[0x1];
u8 unk_45;
u8 pad_46[0x12];
f32 unk_58;
} fn_1_10161C_Obj_1_bss_85250_At18;
typedef struct {
u32 unk_0;
u32 unk_4;
f32 unk_8;
} fn_1_10161C_Obj_1_bss_85250_At20;
typedef struct {
u32 unk_0;
u32 unk_4;
u32 unk_8;
uptr unk_C;
fn_1_10161C_Obj_1_bss_85250_At10 *unk_10;
u32 unk_14;
fn_1_10161C_Obj_1_bss_85250_At18 *unk_18;
u32 unk_1C;
fn_1_10161C_Obj_1_bss_85250_At20 *unk_20;
u32 unk_24;
u32 unk_28;
u32 unk_2C;
} fn_1_10161C_Obj_1_bss_85250;


typedef struct {
u16 unk_0;
u16 unk_2;
u8 pad_4[0x4];
u16 unk_8;
u16 unk_A;
u8 pad_C[0x4];
u16 unk_10;
u16 unk_12;
u8 pad_14[0x4];
} fn_1_10161C_Obj_1_bss_D58;






typedef struct {
u8 pad_0[0x8];
CasObj **unk_8;
} CasTable;
typedef struct {
u8 unk_0;
u8 unk_1;
u8 unk_2;
u8 pad_3;
u16 unk_4[6];
CasVec unk_10;
u8 pad_1C[0xC];
CasVec unk_28;
CasVec unk_34;
u8 pad_40[0x4];
} fn_1_10161C_CasEntry;
typedef struct {
u32 unk_0;
u32 unk_4;
u32 unk_8;
uptr unk_C;
CasTable *unk_10;
s32 unk_14;
fn_1_10161C_CasEntry *unk_18;
u32 unk_1C;
} CasState;
typedef struct {
u8 pad_0[0x8];
u16 unk_8;
} CasInput;
void fn_1_10161C(void) {
CasState *st = &(*((CasState *)&(*((fn_1_10161C_Obj_1_bss_85250 *)&lbl_1_bss_85250))));
CasObj *obj;
CasMtx *mtx;
obj = (CasObj *)FZGX_MMU_ADDR(((u32 *)st->unk_10->unk_8)[st->unk_4 * 2]);
if (obj == ((void *)0) ) {
return;
}
mtx = fn_80077B14(obj);
if (((*((CasInput *)&(*((fn_1_10161C_Obj_1_bss_D58 *)&lbl_1_bss_D58)))).unk_8 >> 4) & 1) {
st->unk_0 ^= 1;
}
if (((*((CasInput *)&(*((fn_1_10161C_Obj_1_bss_D58 *)&lbl_1_bss_D58)))).unk_8 >> 3) & 1) {
st->unk_14 = ((u32)st->unk_14 + 4) % 3;
if (FZGX_BE32_LOAD(&obj->unk_4) & 0x10) {
u32 i;
u32 j;
for (i = 0; i < st->unk_1C; i++) {
st->unk_18[i].unk_10 = st->unk_18[i].unk_28;
for (j = 0; j < st->unk_18[i].unk_2; j++) {
FZGX_BE_VEC3_STORE(&mtx[st->unk_18[i].unk_4[j]].v, &st->unk_18[i].unk_10);
}
st->unk_18[i].unk_34 = lbl_1_rodata_77F8;
}
}
} else if (((*((CasInput *)&(*((fn_1_10161C_Obj_1_bss_D58 *)&lbl_1_bss_D58)))).unk_8 >> 2) & 1) {
st->unk_14 = ((u32)st->unk_14 + 2) % 3;
if (FZGX_BE32_LOAD(&obj->unk_4) & 0x10) {
u32 i;
u32 j;
for (i = 0; i < st->unk_1C; i++) {
st->unk_18[i].unk_10 = st->unk_18[i].unk_28;
for (j = 0; j < st->unk_18[i].unk_2; j++) {
FZGX_BE_VEC3_STORE(&mtx[st->unk_18[i].unk_4[j]].v, &st->unk_18[i].unk_10);
}
st->unk_18[i].unk_34 = lbl_1_rodata_7804;
}
}
}
if (FZGX_BE32_LOAD(&obj->unk_4) & 0x10) {
switch (st->unk_14) {
case 0:
default:
fn_1_1024F8();
break;
case 1:
fn_1_102750();
break;
case 2:
fn_1_102C08();
break;
}
}
}
/* fzgx:end fn_1_10161C */

/* fzgx:begin fn_1_1018BC */
typedef struct {
    u32 unk_0;
    char unk_4[0x100];
} fn_1_1018BC_Entry;



typedef struct {
    u8 unk_0;
    u8 pad_1[0xF];
    fn_1_1018BC_Vec unk_10;
} fn_1_1018BC_Node;

typedef struct {
    fn_1_1018BC_Node *unk_0;
    fn_1_1018BC_Node *unk_4;
    u8 pad_8[0x10];
} fn_1_1018BC_Edge;

typedef struct {
    u8 pad_0[0x8];
    fn_1_1018BC_Model **unk_8;
} fn_1_1018BC_Table;

/* lbl_1_bss_85250 seen from here: bg_cas.h types unk_20 as 0xC-byte records, but this function walks it in
 * 0x18-byte steps (two node pointers each) */
typedef struct {
    s32 unk_0;
    u32 unk_4;
    u32 unk_8;
    uptr unk_C;
    fn_1_1018BC_Table *unk_10;
    u32 unk_14;
    uptr unk_18;
    u32 unk_1C;
    fn_1_1018BC_Edge *unk_20;
    u32 unk_24;
} fn_1_1018BC_State;







/* the TU's .data from lbl_1_data_3EFB8, at retail offsets, so MWCC addresses it off one section base: the
 * model entry, the three mode names and their table at +0x158, then this function's two formats at +0x1AC and
 * +0x1B0; the gap objects stand for the retail data in between, which this function does not touch */
#ifdef __MWERKS__
fn_1_1018BC_Entry fn_1_10161C__fzgx_obj_lbl_1_data_3EFB8[1] = { { 0x23, "m_fut2" } };
#else
#define fn_1_10161C__fzgx_obj_lbl_1_data_3EFB8 ((fn_1_1018BC_Entry *)lbl_1_data_3EFB8)
#endif
u32 fn_1_10161C__fzgx_pool_gap_104 = 1;
/* the cloth test's three mode names, in Shift-JIS: "uneune (wavy) mode (no control)",
 * "buranburan (dangling) mode (PAD0)", "guruguru (spinning) mode (PAD1)" */
char *fn_1_10161C__fzgx_pool_data_158[3] = {
    "\x82\xa4\x82\xcb\x82\xa4\x82\xcb\x83\x82\x81[\x83h(\x82\xbb\x82\xa4\x82\xb3\x82\xc8\x82\xb5)",
    "\x82\xd4\x82\xe7\x82\xf1\x82\xd4\x82\xe7\x82\xf1\x83\x82\x81[\x83h(PAD0)",
    "\x82\xae\x82\xe9\x82\xae\x82\xe9\x83\x82\x81[\x83h(PAD1)",
};
u32 fn_1_10161C__fzgx_pool_gap_164[0x12] = { 1 };

/* the TU's two zero vectors at lbl_1_rodata_77F8 and 0x7804, ahead of this function's constants */
const f32 fn_1_10161C__fzgx_pool_rodata_77F8[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

/* this function's line colours: retail keeps a red/green pair for each end of the line (.rodata 0x7810) */
const fn_1_1018BC_Color fn_1_10161C__fzgx_pool_rodata_7810 = { 0xFF, 0x00, 0x00, 0xFF };
const fn_1_1018BC_Color fn_1_10161C__fzgx_pool_rodata_7814 = { 0x00, 0xFF, 0x00, 0xFF };
const fn_1_1018BC_Color fn_1_10161C__fzgx_pool_rodata_7818 = { 0xFF, 0x00, 0x00, 0xFF };
const fn_1_1018BC_Color fn_1_10161C__fzgx_pool_rodata_781C = { 0x00, 0xFF, 0x00, 0xFF };

/* ClothDisp, the draw task fn_1_1014B4 registers under that name: draws the selected cloth model, then a line
 * per edge between its nodes, red or green by bit 0 of each node's first byte */
/* without this, MWCC colours the section bases and the camera pointer in a different order */
#pragma opt_common_subs off
void fn_1_1018BC(void) {
    fn_1_1018BC_State *st = (fn_1_1018BC_State *)&lbl_1_bss_85250;
    fn_1_1018BC_Camera *cam;
    fn_1_1018BC_Table *table;
    fn_1_1018BC_Model *model;
    fn_1_1018BC_Vertex v[2];
    u32 i;

    cam = camera_get_state_object();
    table = st->unk_10;
    if (table == NULL) {
        return;
    }
    if ((lbl_1_bss_D58.unk_8 & 1) || ((lbl_1_bss_D58.unk_8 >> 1) & 1)) {
        return;
    }
    model = table->unk_8[st->unk_4 * 2];
    if (model == NULL) {
        return;
    }
    fn_80077B14( (CasObj *)(fn_1_1018BC_Model *)(model));
    fn_1_49410();
    fn_1_496FC(20.0f, 50.0f);
    fn_1_4AE0C("%s", fn_1_10161C__fzgx_pool_data_158[st->unk_14]);
    fn_1_A8EB0(3, 3);
    fn_1_A8DD4("Cloth Test [%s] %d\n", fn_1_10161C__fzgx_obj_lbl_1_data_3EFB8[st->unk_8].unk_4, st->unk_4);
    lbl_8006DCA4();
    lbl_8006E0A4(cam->unk_10);
    lbl_8006E14C(0.5f);
    fn_80072558();
    fn_1_556B8((void *)FZGX_MMU_ADDR(lbl_1_bss_38454->unk_8->unk_20));
    lbl_8006DCA4();
    fn_80072558();
    fn_1_556B8(model);
    if (!(FZGX_BE32_LOAD(&model->unk_4) & 0x10)) {
        return;
    }
    if (st->unk_0 == 0) {
        return;
    }
    fn_1_57714(0xC);
    fn_1_57720(1, 1, 1, 0);
    lbl_8006DCA4();
    lbl_8006E14C(0.9999f);
    fn_80072558();
    for (i = 0; i < st->unk_24; i++) {
        v[0].unk_0 = st->unk_20[i].unk_0->unk_10;
        if (st->unk_20[i].unk_0->unk_0 & 1) {
            v[0].unk_C = fn_1_10161C__fzgx_pool_rodata_7810;
        } else {
            v[0].unk_C = fn_1_10161C__fzgx_pool_rodata_7814;
        }
        v[1].unk_0 = st->unk_20[i].unk_4->unk_10;
        if (st->unk_20[i].unk_4->unk_0 & 1) {
            v[1].unk_C = fn_1_10161C__fzgx_pool_rodata_7818;
        } else {
            v[1].unk_C = fn_1_10161C__fzgx_pool_rodata_781C;
        }
        fn_1_57BBC(&v[0], &v[1]);
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_1018BC */

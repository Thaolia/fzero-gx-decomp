#include "types.h"
#include "rel/main_rel/coli_course.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/cloth.h"
#include "rel/main_rel/bg_common.h"
#include "rel/main_rel/cloth_entry.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx.h"
#include "fpscr.h"
#include "mmu_addr.h"
#include "fzgx_endian.h"
#include "fzgx_ppcfp_expr.h"
#include "fzgx_ppcfp_muleq.h"
#include "rel/main_rel/game_mode.h"



typedef struct Point1024C4 {
    u8 pad[0x10];
    f32 v[3];
} Point1024C4;

struct fn_1_10240C_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_101AE8_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_101BC4_Copy12 { u32 a[3]; };


struct Obj1024F8 {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x18];
    u32 unk_20;
};

struct fn_1_101BC4_Sig_fn_80077B14_fn_80077B14_Arg0 {
    u8 pad_0[4]; u32 unk_4; u8 pad_8[0x18]; u32 unk_20;
};

struct Sig_fn_80077B64_fn_80077B64_Arg0 {
    u8 pad_0[4]; u32 unk_4;
};

typedef struct {
    f32 x, y, z;
} fn_1_102750_Vec;

typedef struct {
    u8 pad_0[0x10];
    fn_1_102750_Vec unk_10;
} fn_1_102750_Camera;

typedef struct {
    f32 x, y, z;
} fn_1_102C08_Vec;
extern struct fn_1_10240C_lbl_801A6410 lbl_801A6410;
extern uptr fn_1_435C(uptr value);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_41A8(void);
extern void fn_800711A8(void *);
extern void fn_80071718(void *);
extern f32 fn_1_1024C4(const Point1024C4 *a, const Point1024C4 *b);
extern f64 __fabs(f64);
extern sptr fn_80077B14(struct Obj1024F8 *);
extern void *fn_80077B64(struct Sig_fn_80077B64_fn_80077B64_Arg0 *);
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_1_10240C(uptr arg0, uptr arg1, s32 arg2);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern u32 lbl_801A66A0;
extern f32 lbl_8006D188(u32);
extern fn_1_102750_Camera *camera_get_state_object(void);
extern f32 lbl_8006D118(f32, f32 *);
extern f32 lbl_8006D0B4(f32);
extern f32 lbl_1_bss_BF0[32];
extern void lbl_8006D758(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(fn_1_102C08_Vec *, fn_1_102C08_Vec *);
extern f32 fn_1_9E14C(s32 count, void *keys, f32 t);
extern void fn_1_105744(void);
extern s32 fn_1_106DB4(u32 arg0, uptr arg1);
extern void fn_1_9D0EC(void *arg0, s32 arg1, void *arg2, s32 (*arg3)(s32, void *));
extern void fn_1_103AA8(void);
extern u32 lbl_1_bss_85288[2];
extern void fn_1_103AD4(void);
extern void fn_1_105768(void);
extern void fn_1_9E5B8(void *);
extern void *fn_1_45D0(int heap, u32 size, const char *file, int line);
extern void fn_80008BA8(void *dst, void *src, u32 size);

/* retail .data 0x3EFB8: the stage model table fn_1_1014B4 walks (word 0x23, the name "m_fut2" at +4, 0x104 bytes per entry, then a word 1) */
u8 lbl_1_data_3EFB8[0x108] = {
    0x00, 0x00, 0x00, 0x23, 0x6D, 0x5F, 0x66, 0x75, 0x74, 0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01
};

/* the cloth test's three mode names, in Shift-JIS: "uneune (wavy) mode (no control)",
 * "buranburan (dangling) mode (PAD0)", "guruguru (spinning) mode (PAD1)" */
char *lbl_1_data_3F110[3] = {
    "\x82\xa4\x82\xcb\x82\xa4\x82\xcb\x83\x82\x81[\x83h(\x82\xbb\x82\xa4\x82\xb3\x82\xc8\x82\xb5)",
    "\x82\xd4\x82\xe7\x82\xf1\x82\xd4\x82\xe7\x82\xf1\x83\x82\x81[\x83h(PAD0)",
    "\x82\xae\x82\xe9\x82\xae\x82\xe9\x83\x82\x81[\x83h(PAD1)",
};

/* fzgx:begin fn_1_1014B4 noprologue */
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

extern int sprintf(char *s, const char *format, ...);
extern uptr fn_1_435C(uptr value);
extern void fn_1_10161C(void);
extern void fn_1_1018BC(void);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_1_101BC4(uptr arg0);
extern void *fn_80071484(char *arg0);
extern void *fn_80070F44(char *arg0, void *arg1);
extern void GXInvalidateTexAll(void);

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
    sprintf(buf, "test_model/%s/%s.tpl", ((u8 *)lbl_1_data_3EFB8) + 4, ((u8 *)lbl_1_data_3EFB8) + 4);
    p->unk_C = (uptr)fn_80071484(buf);
    sprintf(buf, "test_model/%s/%s.gma", ((u8 *)lbl_1_data_3EFB8) + p->unk_8 * 0x104 + 4, ((u8 *)lbl_1_data_3EFB8) + p->unk_8 * 0x104 + 4);
    p->unk_10 = fn_80070F44(buf, (void *)p->unk_C);
    GXInvalidateTexAll();
    fn_1_435C(arg0);
    fn_1_3F8C( "ClothCalc", (void *)(u32 (*)(void))(fn_1_10161C), (void *)(u32)(0), 5);
    fn_1_435C(arg1);
    fn_1_3F8C( "ClothDisp", (void *)(u32 (*)(void))(fn_1_1018BC), (void *)(u32)(0), 5);
    p->unk_14 = 1;
    d = FZGX_BE32_LOAD(((u8 *)lbl_1_data_3EFB8) + p->unk_8 * 0x104);
    idx = (p->unk_4 + d) % d;
    p->unk_4 = idx;
    obj = *(u32 **)(((u8 *)p->unk_10) + 8) ;
    obj = (u32 *)FZGX_MMU_ADDR(*(u32 *)((u8 *)obj + idx * 8));  /* the table's entries hold 32-bit handles */
    if (obj != 0 && (obj[1] & 0x10)) {
        fn_1_101BC4( (uptr)(void *)(obj));
    }
}
/* fzgx:end fn_1_1014B4 */

/* fzgx:begin fn_1_10161C noprologue */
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

/* the TU's first two zero vectors (.rodata 0x77F8 and 0x7804), copied into the cloth nodes by fn_1_10161C */
/* WARNING: compiler-diff device, not original code: the objects are not `const`. A `const` one (static, forward-declared, function-local or
 * extern) lets MWCC load its three words once, ahead of the loop (frame 32 instead of 16, 87.7 %), where retail keeps only the address and
 * reloads them; the section attribute keeps them at .rodata 0x77F8 and 0x7804 (the same spelling as car.c's zero_7C / zero_88) */
__declspec(section ".rodata") static CasVec lbl_1_rodata_77F8 = {0.0f, 0.0f, 0.0f};
__declspec(section ".rodata") static CasVec lbl_1_rodata_7804 = {0.0f, 0.0f, 0.0f};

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
extern void fn_1_1024F8(void);
extern void fn_1_102750(void);
extern void fn_1_102C08(void);
extern void fn_1_57720(u32 type, u32 src, u32 dst, u32 op);
extern void fn_80072558(void);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E14C(f32);
extern void fn_1_10161C(void);
extern void fn_1_1018BC(void);
extern fn_1_1018BC_Library *lbl_1_bss_38454;
extern void fn_1_49410(void);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4AE0C(const char* format, ...);
extern void fn_1_A8EB0(int arg0, int arg1);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_556B8(void *value);
extern void fn_1_57714(u8 zMode);
extern void fn_1_57BBC(fn_1_1018BC_Vertex *, fn_1_1018BC_Vertex *);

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
mtx = (CasMtx *)fn_80077B14((struct Obj1024F8 *)obj);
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

/* fzgx:begin fn_1_1018BC noprologue */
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









/* this function's line colours: retail keeps a red/green pair for each end of the line (.rodata 0x7810) */
static const fn_1_1018BC_Color lbl_1_rodata_7810 = { 0xFF, 0x00, 0x00, 0xFF };
static const fn_1_1018BC_Color lbl_1_rodata_7814 = { 0x00, 0xFF, 0x00, 0xFF };
static const fn_1_1018BC_Color lbl_1_rodata_7818 = { 0xFF, 0x00, 0x00, 0xFF };
static const fn_1_1018BC_Color lbl_1_rodata_781C = { 0x00, 0xFF, 0x00, 0xFF };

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

    cam = (fn_1_1018BC_Camera *)camera_get_state_object();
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
    fn_80077B14((struct Obj1024F8 *)(CasObj *)(fn_1_1018BC_Model *)(model));
    fn_1_49410();
    fn_1_496FC(20.0f, 50.0f);
    fn_1_4AE0C("%s", lbl_1_data_3F110[st->unk_14]);
    fn_1_A8EB0(3, 3);
    fn_1_A8DD4("Cloth Test [%s] %d\n", ((fn_1_1018BC_Entry *)lbl_1_data_3EFB8)[st->unk_8].unk_4, st->unk_4);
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
            v[0].unk_C = lbl_1_rodata_7810;
        } else {
            v[0].unk_C = lbl_1_rodata_7814;
        }
        v[1].unk_0 = st->unk_20[i].unk_4->unk_10;
        if (st->unk_20[i].unk_4->unk_0 & 1) {
            v[1].unk_C = lbl_1_rodata_7818;
        } else {
            v[1].unk_C = lbl_1_rodata_781C;
        }
        fn_1_57BBC(&v[0], &v[1]);
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_1018BC */

/* fzgx:begin fn_1_101AE8 */
struct fn_1_101AE8_lbl_1_bss_85250 {
    u8 pad_0[0xC];
    uptr unk_C;
    uptr unk_10;
    u8 pad_14[0x4];
    uptr unk_18;
    u8 pad_1C[0x4];
    uptr unk_20;
};


void fn_1_101AE8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    struct fn_1_101AE8_lbl_1_bss_85250 *p_lbl_1_bss_85250;
    uptr v0;
    uptr v1;
    uptr v2;
    uptr v3;
    u32 v4;
    uptr v5;
    uptr v6;
    u32 v7;
    p_lbl_1_bss_85250 = (struct fn_1_101AE8_lbl_1_bss_85250 *)&(*((struct fn_1_101AE8_lbl_1_bss_85250 *)&lbl_1_bss_85250));
    fn_1_435C(arg0);
    fn_1_41A8();
    fn_1_435C(arg1);
    fn_1_41A8();
    v0 = p_lbl_1_bss_85250->unk_C;
    if (v0 != 0) {
    fn_80071718((void *)v0);
    p_lbl_1_bss_85250->unk_C = 0;
    }
    v1 = p_lbl_1_bss_85250->unk_10;
    if (v1 != 0) {
    fn_800711A8((void *)v1);
    p_lbl_1_bss_85250->unk_10 = 0;
    }
    v2 = p_lbl_1_bss_85250->unk_18;
    v5 = arg3;
    if (v2 != 0) {
    v5 = (uptr)&(*((struct fn_1_101AE8_lbl_801A6410 *)&lbl_801A6410));
    v3 = (uptr)"cloth.c";
    v4 = *(u32 *)(v5);
    v5 = 257;
    fn_1_46B4((int)v4, (void *)v2, (const char *)v3, 257);
    p_lbl_1_bss_85250->unk_18 = 0;
    }
    v6 = p_lbl_1_bss_85250->unk_20;
    v7 = v4;
    if (v6 != 0) {
    v7 = (*((struct fn_1_101AE8_lbl_801A6410 *)&lbl_801A6410)).unk_0;
    fn_1_46B4(v7, (void *)v6, "cloth.c", 258);
    p_lbl_1_bss_85250->unk_20 = 0;
    }
}
/* fzgx:end fn_1_101AE8 */

/* fzgx:begin fn_1_101BC4 */
/* begin game/main_rel/cloth_types.h (fork-deltawave784/windows-and-types@8c8d7cc3) */
#ifndef GAME_MAIN_REL_CLOTH_TYPES_H
#define GAME_MAIN_REL_CLOTH_TYPES_H

// Types (and the externs that name them) of cloth.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).




#endif  // GAME_MAIN_REL_CLOTH_TYPES_H

/* end game/main_rel/cloth_types.h */







typedef struct Sig_fn_1_1024C4_Point1024C4 {
    u8 pad[0x10]; f32 v[3];
} Sig_fn_1_1024C4_Point1024C4;

/* Preserve the ordered accesses of the chained vector copies. */
static inline void fn_1_101BC4_copy12(volatile struct fn_1_101BC4_Copy12 *dst, const volatile struct fn_1_101BC4_Copy12 *src) {
    *dst = *src;
}

/* an edge record at unk_20: the two node records it joins, its rest length and three constants */
typedef struct {
    uptr a;
    uptr b;
    f32 rest;
    f32 k[3];
} fn_1_101BC4_Edge;

/* the zero vector fn_1_101BC4 copies into the cloth node (.rodata 0x7830) */
static const struct fn_1_101BC4_Copy12 lbl_1_rodata_7830 = {{0, 0, 0}};

void fn_1_101BC4(uptr arg0) {
    Obj_1_bss_85250 *p_lbl_1_bss_85250;
    uptr v0;
    uptr v4;
    uptr v2;
    f64 v3;
    f64 v5;
    uptr v6;
    struct { uptr value; } v1;
    u32 v6_2;
#define v1 v1.value
    uptr v7;
    uptr v8;
    u32 v11;
    sptr v14;
    uptr v12;
    uptr v13;
    uptr v10;
    f32 v15;
    f32 v16;
    uptr v17;
    uptr v20;
    uptr v26;
    u32 v27;
    f32 v28;
    f64 v29;
    uptr v33;
    uptr v35;
    uptr v37;
    uptr v39;
    f64 v40;
    u32 v41;
    uptr v44;
    f32 v46;
    f32 v45;
    u32 v47;
    u32 v48;
    u32 v49;
    f32 v50;
    uptr v51;
    uptr v52;
    f32 v53;
    uptr v59;
    uptr v60;
    f32 v62;
    f32 dz, dy, dx;
    p_lbl_1_bss_85250 = &lbl_1_bss_85250;
    if (arg0 != 0) {
        v7 = (uptr)p_lbl_1_bss_85250->unk_18;
        if (v7 != 0) {
            fn_1_46B4(*(int *)&lbl_801A6410, (void *)v7, "cloth.c", 281);
            p_lbl_1_bss_85250->unk_18 = 0;
        }
        v8 = (uptr)p_lbl_1_bss_85250->unk_20;
        if (v8 != 0) {
            fn_1_46B4(*(int *)&lbl_801A6410, (void *)v8, "cloth.c", 282);
            p_lbl_1_bss_85250->unk_20 = 0;
        }
        v1 = (uptr)fn_80077B64((struct Sig_fn_80077B64_fn_80077B64_Arg0 *)arg0);
        v2 = fn_80077B14( (struct Obj1024F8 *)((struct fn_1_101BC4_Sig_fn_80077B14_fn_80077B14_Arg0 *)arg0));
        p_lbl_1_bss_85250->unk_18 = (Obj_1_bss_85250_At18 *)
            fn_1_4630(*(int *)&lbl_801A6410, FZGX_BE32_LOAD((u32 *)v1) * 68, "cloth.c", 287);
        v3 = 1e-07;
        v4 = 0;
        p_lbl_1_bss_85250->unk_1C = 0;
        while (v4 < FZGX_BE32_LOAD((u32 *)v1)) {
            v10 = (uptr)p_lbl_1_bss_85250->unk_18;
            v0 = p_lbl_1_bss_85250->unk_1C;
            v14 = -1;
            v13 = v10;
            for (v12 = 0; v12 < v0; v12++, v13 += 68) {
                dx = *(f32 *)(v13 + 16);
                dy = *(f32 *)(v13 + 20);
                dz = *(f32 *)(v13 + 24);
                /* v2 is a vertex of the big-endian model, the node records are host data */
                dx -= FZGX_BE_F32_LOAD((f32 *)v2);
                dy -= FZGX_BE_F32_LOAD((f32 *)(v2 + 4));
                dz -= FZGX_BE_F32_LOAD((f32 *)(v2 + 8));
                dx *= dx;
                dx = FZGX_FMADDS(dy, dy, dx);
                dx = FZGX_FMADDS(dz, dz, dx);
                if (dx < v3) {
                    v14 = (sptr)v12;
                    break;
                }
            }
            if ((v14 + 0x10000U) != 65535) {
                v17 = v10 + v14 * 68;
                v0 = (uptr)(u32)(((Obj_1_bss_85250_At18 *)v17)->unk_2 << 1);
                *(u16 *)(v17 + v0 + 4) = v4;
                ((Obj_1_bss_85250_At18 *)((u8 *)p_lbl_1_bss_85250->unk_18 + v14 * 68))->unk_2++;
            } else {
                v20 = v0 * 68;
                v6 = v10 + v20;
#ifdef __MWERKS__
                /* WARNING: compiler-diff device, not original code: the volatile copy, the other branch byte-swaps */
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 40), (struct fn_1_101BC4_Copy12 *)v2);
#else
                /* the vertex is big-endian in the model, the node record host data */
                FZGX_BE_WORD3_COPY(struct fn_1_101BC4_Copy12, v6 + 40, v2);
#endif
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 28), (struct fn_1_101BC4_Copy12 *)(v6 + 40));
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 16), (struct fn_1_101BC4_Copy12 *)(v6 + 28));
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 52), (const struct fn_1_101BC4_Copy12 *)&lbl_1_rodata_7830);
                ((Obj_1_bss_85250_At18 *)v6)->unk_0 = *(u8 *)(v2 + 53);
                ((Obj_1_bss_85250_At18 *)v6)->unk_2 = 1;
                fn_80008BEC((void *)(v6 + 4), 255, 10);
                ((Obj_1_bss_85250_At18 *)v6)->unk_4 = v4;
                ((Obj_1_bss_85250_At18 *)v6)->unk_40 = -1.0f;
                p_lbl_1_bss_85250->unk_1C++;
            }
            v4++;
            v2 += 64;
        }
        v26 = (uptr)p_lbl_1_bss_85250->unk_18;
        v27 = 0;
        while (v27 < p_lbl_1_bss_85250->unk_1C) {
            if ((((Obj_1_bss_85250_At18 *)v26)->unk_0 & 1) != 0) {
                ((Obj_1_bss_85250_At18 *)v26)->unk_0 = 1;
                v28 = 0.0f;
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 0;
                ((Obj_1_bss_85250_At18 *)v26)->unk_40 = v28;
            } else if (*(f32 *)(v26 + 16) > 16.95f) {
                v29 = 1.95;
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 1;
                v5 = ((Obj_1_bss_85250_At18 *)v26)->unk_18;
                if (v5 > v29 || v5 < -1.95) {
                    v28 = 0.0f;
                    ((Obj_1_bss_85250_At18 *)v26)->unk_0 = 1;
                    ((Obj_1_bss_85250_At18 *)v26)->unk_40 = v28;
                }
                if (((Obj_1_bss_85250_At18 *)v26)->unk_14 > 1.5f) {
                    v5 = __fabs(((Obj_1_bss_85250_At18 *)v26)->unk_18);
                    if (v5 > 0.5 && v5 < 0.6) {
                        v28 = 0.0f;
                        ((Obj_1_bss_85250_At18 *)v26)->unk_0 = 1;
                        ((Obj_1_bss_85250_At18 *)v26)->unk_40 = v28;
                    }
                }
            } else if (((Obj_1_bss_85250_At18 *)v26)->unk_14 > 1.5f) {
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 2;
            } else if (((Obj_1_bss_85250_At18 *)v26)->unk_18 > 0.0f) {
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 3;
            } else {
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 4;
            }
            v27++;
            v26 += 68;
        }
        v2 = 0;
        v33 = (uptr)p_lbl_1_bss_85250->unk_18;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v12 = v2 + 1;
            v1 = (uptr)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            while (v12 < p_lbl_1_bss_85250->unk_1C) {
                if (((Obj_1_bss_85250_At18 *)v33)->unk_1 > ((Obj_1_bss_85250_At18 *)v1)->unk_1)
                    fn_1_10240C(v33, v1, 68);
                v12++;
                v1 += 68;
            }
            v2++;
            v33 += 68;
        }
        v2 = 0;
        v1 = (uptr)p_lbl_1_bss_85250->unk_18;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v35 = (uptr)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            v6 = v2 + 1;
            while (v6 < p_lbl_1_bss_85250->unk_1C) {
                if (((Obj_1_bss_85250_At18 *)v1)->unk_1 == ((Obj_1_bss_85250_At18 *)v35)->unk_1 &&
                    ((Obj_1_bss_85250_At18 *)v1)->unk_14 > ((Obj_1_bss_85250_At18 *)v35)->unk_14)
                    fn_1_10240C(v1, v35, 68);
                v6++;
                v35 += 68;
            }
            v2++;
            v1 += 68;
        }
        v2 = 0;
        v1 = (uptr)p_lbl_1_bss_85250->unk_18;
        v3 = 0.00009999999747378752;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v37 = (uptr)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            v6 = v2 + 1;
            while (v6 < p_lbl_1_bss_85250->unk_1C) {
                if (((Obj_1_bss_85250_At18 *)v1)->unk_1 == ((Obj_1_bss_85250_At18 *)v37)->unk_1 &&
                    __fabs((((Obj_1_bss_85250_At18 *)v1)->unk_14 - ((Obj_1_bss_85250_At18 *)v37)->unk_14)) < v3 &&
                    ((Obj_1_bss_85250_At18 *)v1)->unk_18 > ((Obj_1_bss_85250_At18 *)v37)->unk_18)
                    fn_1_10240C(v1, v37, 68);
                v6++;
                v37 += 68;
            }
            v2++;
            v1 += 68;
        }
        v2 = 0;
        v1 = (uptr)p_lbl_1_bss_85250->unk_18;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v39 = (uptr)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            v6 = v2 + 1;
            while (v6 < p_lbl_1_bss_85250->unk_1C) {
                if (((Obj_1_bss_85250_At18 *)v1)->unk_1 == ((Obj_1_bss_85250_At18 *)v39)->unk_1) {
                    v40 = 0.00009999999747378752;
                    if (__fabs((((Obj_1_bss_85250_At18 *)v1)->unk_14 - ((Obj_1_bss_85250_At18 *)v39)->unk_14)) < v40 &&
                        __fabs((((Obj_1_bss_85250_At18 *)v1)->unk_18 - ((Obj_1_bss_85250_At18 *)v39)->unk_18)) < v40 &&
                        *(f32 *)(v1 + 16) > *(f32 *)(v39 + 16))
                        fn_1_10240C(v1, v39, 68);
                }
                v6++;
                v39 += 68;
            }
            v2++;
            v1 += 68;
        }
        v41 = p_lbl_1_bss_85250->unk_1C;
        p_lbl_1_bss_85250->unk_28 = 0;
        v44 = (uptr)p_lbl_1_bss_85250->unk_18;
        p_lbl_1_bss_85250->unk_2C = 0;
        for (v11 = 0; v11 < v41 - 1; v11++) {
            if (((Obj_1_bss_85250_At18 *)v44)->unk_1 == 1 && ((Obj_1_bss_85250_At18 *)v44)->unk_45 == 1) {
                v45 = ((Obj_1_bss_85250_At18 *)v44)->unk_14;
                v46 = ((Obj_1_bss_85250_At18 *)v44)->unk_58;
                v5 = 0.00009999999747378752;
                if (__fabs((v45 - v46)) < v5) {
                    if (__fabs(v45) < v5 && __fabs(v46) < v5)
                        p_lbl_1_bss_85250->unk_28++;
                    p_lbl_1_bss_85250->unk_2C++;
                }
            }
            v44 += 68;
        }
        v47 = p_lbl_1_bss_85250->unk_28;
        v48 = p_lbl_1_bss_85250->unk_2C / v47 - 1;
        p_lbl_1_bss_85250->unk_2C = v48;
        v49 = v47 * (v48 + 1) + v48 * (v47 + 1);
        p_lbl_1_bss_85250->unk_24 = v49;
        p_lbl_1_bss_85250->unk_20 = (Obj_1_bss_85250_At20 *)
            fn_1_4630(*(int *)&lbl_801A6410, v49 * sizeof(fn_1_101BC4_Edge), "cloth.c", 433);
        v2 = 0;
        v4 = (uptr)p_lbl_1_bss_85250->unk_18;
        v6_2 = 0;
        while (v2 < p_lbl_1_bss_85250->unk_1C - 1) {
            if (((Obj_1_bss_85250_At18 *)v4)->unk_1 == 1 && ((Obj_1_bss_85250_At18 *)v4)->unk_45 == 1) {
                v50 = ((Obj_1_bss_85250_At18 *)v4)->unk_14;
                if (__fabs((v50 - ((Obj_1_bss_85250_At18 *)v4)->unk_58)) < 0.00009999999747378752) {
                    v51 = v4 + 68;
                    ((fn_1_101BC4_Edge *)p_lbl_1_bss_85250->unk_20)[v6_2].a = v4;
                    ((fn_1_101BC4_Edge *)p_lbl_1_bss_85250->unk_20)[v6_2].b = v51;
                    v15 = fn_1_1024C4( (const Point1024C4 *)((const Sig_fn_1_1024C4_Point1024C4 *)v4), (const Point1024C4 *)((const Sig_fn_1_1024C4_Point1024C4 *)v51));
                    v0 = (uptr)p_lbl_1_bss_85250->unk_20;
                    v53 = 1.0f;
                    ((fn_1_101BC4_Edge *)v0)[v6_2].rest = v15;
                    v16 = 1.1f;
                    v52 = (uptr)p_lbl_1_bss_85250->unk_20;
                    v28 = 0.95f;
                    ((fn_1_101BC4_Edge *)v52)[v6_2].k[0] = v53;
                    ((fn_1_101BC4_Edge *)p_lbl_1_bss_85250->unk_20)[v6_2].k[1] = v16;
                    ((fn_1_101BC4_Edge *)p_lbl_1_bss_85250->unk_20)[v6_2].k[2] = v28;
                    v6_2++;
                }
            }
            v2++;
            v4 += 68;
        }
        v2 = 0;
        v4 = (uptr)p_lbl_1_bss_85250->unk_18;
        v3 = 0.00009999999747378752;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v60 = v2 + 1;
            v59 = (uptr)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            for (; v60 < p_lbl_1_bss_85250->unk_1C; v60++, v59 += 68) {
                if (((Obj_1_bss_85250_At18 *)v4)->unk_1 == 1 && ((Obj_1_bss_85250_At18 *)v59)->unk_1 == 1 &&
                    __fabs((((Obj_1_bss_85250_At18 *)v4)->unk_18 - ((Obj_1_bss_85250_At18 *)v59)->unk_18)) < v3) {
                    ((fn_1_101BC4_Edge *)p_lbl_1_bss_85250->unk_20)[v6_2].a = v4;
                    ((fn_1_101BC4_Edge *)p_lbl_1_bss_85250->unk_20)[v6_2].b = v59;
                    v15 = fn_1_1024C4( (const Point1024C4 *)((const Sig_fn_1_1024C4_Point1024C4 *)v4), (const Point1024C4 *)((const Sig_fn_1_1024C4_Point1024C4 *)v59));
                    v0 = (uptr)p_lbl_1_bss_85250->unk_20;
                    v62 = 1.0f;
                    ((fn_1_101BC4_Edge *)v0)[v6_2].rest = v15;
                    v16 = 1.1f;
                    v52 = (uptr)p_lbl_1_bss_85250->unk_20;
                    v28 = 0.95f;
                    ((fn_1_101BC4_Edge *)v52)[v6_2].k[0] = v62;
                    ((fn_1_101BC4_Edge *)p_lbl_1_bss_85250->unk_20)[v6_2].k[1] = v16;
                    ((fn_1_101BC4_Edge *)p_lbl_1_bss_85250->unk_20)[v6_2].k[2] = v28;
                    v6_2++;
                    break;
                }
            }
            v2++;
            v4 += 68;
        }
    }
}
/* fzgx:end fn_1_101BC4 */

/* fzgx:begin fn_1_10240C */


void fn_1_10240C(uptr arg0, uptr arg1, s32 arg2) {
    uptr t0;
    t0 = (uptr)fn_1_45D0(lbl_801A6410.unk_0, arg2, "cloth.c", 561);
    fn_80008BA8((void *)t0, (void *)arg0, arg2);
    fn_80008BA8((void *)arg0, (void *)arg1, arg2);
    fn_80008BA8((void *)arg1, (void *)t0, arg2);
    fn_1_46B4(lbl_801A6410.unk_0, (void *)t0, "cloth.c", 565);
}
/* fzgx:end fn_1_10240C */

/* fzgx:begin fn_1_1024C4 */
f32 fn_1_1024C4(const Point1024C4 *a, const Point1024C4 *b) {
    f32 dz = a->v[2] - b->v[2];
    f32 dy = a->v[1] - b->v[1];
    f32 dx = a->v[0] - b->v[0];
    f32 result = dx * dx;
    FZGX_MADD_EQ(result, dy, dy);
    FZGX_MADD_EQ(result, dz, dz);
    return result;
}
/* fzgx:end fn_1_1024C4 */

/* fzgx:begin fn_1_1024F8 */
/* a model table entry (fn_80078DA8): two 32-bit handles, the model and its name */
struct Slot8 {
    u32 ptr;
    u32 pad_4;
};

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} W3_1024F8;

typedef struct {
    W3_1024F8 v;
    u8 pad[0x34];
} Dst1024F8;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u16 unk_4[6];
    W3_1024F8 pos;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    W3_1024F8 vel;
    u8 pad_34[0x10];
} Node1024F8;

typedef struct {
    u8 pad_0[0x10];
    f32 x;
    f32 y;
    f32 z;
} NodeF1024F8;


#define ARR ((Node1024F8 *)p->unk_18)
#define N (&ARR[i])
#define B ((u8 *)N)
#define NF ((NodeF1024F8 *)B)

void fn_1_1024F8(void) {
    Obj_1_bss_85250 *p = (Obj_1_bss_85250 *)&lbl_1_bss_85250;
    struct Slot8 *tab;
    struct Obj1024F8 *obj;
    Dst1024F8 *out;
    u32 i;
    u32 j;
    f64 t;

    tab = (struct Slot8 *)p->unk_10->unk_8;
    obj = (struct Obj1024F8 *)FZGX_MMU_ADDR(tab[p->unk_4].ptr);
    if (obj == 0) {
        return;
    }
    out = (Dst1024F8 *)fn_80077B14(obj);
    if (FZGX_BE32_LOAD(&obj->unk_4) & 0x10) {
        for (i = 0; i < p->unk_1C; i++) {
            Node1024F8 *n = (Node1024F8 *)B;
            n->pos = n->vel;
            for (j = 0; j < N->unk_2; j++) {
                FZGX_BE_WORD3_ASSIGN(out[N->unk_4[j]].v, N->pos);
            }
        }
    }
    for (i = 0; i < p->unk_1C; i++) {
        if (N->unk_1 == 1 && (N->unk_0 & 1) == 0) {
            t = 0.01 * lbl_8006D188((s16)((lbl_801A66A0 + i * i) << 8));
            NF->x += t;
            t = 0.01 * lbl_8006D188((s16)(((lbl_801A66A0 + i * i + i) << 7) + 0x4000));
            NF->y += t;
            t = 0.01 * lbl_8006D188((s16)((lbl_801A66A0 + i * i * i) << 9));
            NF->z += t;
            for (j = 0; j < N->unk_2; j++) {
                FZGX_BE_WORD3_ASSIGN(out[N->unk_4[j]].v, N->pos);
            }
        }
    }
}
/* fzgx:end fn_1_1024F8 */

/* fzgx:begin fn_1_102750 */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u16 unk_4[6];
    fn_1_102750_Vec unk_10;
    fn_1_102750_Vec unk_1C;
    fn_1_102750_Vec unk_28;
    fn_1_102750_Vec unk_34;
    f32 unk_40;
} fn_1_102750_Node;

typedef struct {
    fn_1_102750_Node *unk_0;
    fn_1_102750_Node *unk_4;
    f32 unk_8;
    u8 pad_C[0xC];
} fn_1_102750_Edge;

typedef struct {
    fn_1_102750_Vec unk_0;
    u8 pad_C[0x34];
} fn_1_102750_Vertex;

typedef struct {
    u8 pad_0[0x8];
    u32 *unk_8; /* the table's entries (fn_80078DA8): a model handle and a name handle each */
} fn_1_102750_Table;

/* lbl_1_bss_85250 seen from here: node records of 0x44 bytes at unk_18, edges of 0x18 bytes at unk_20 */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    uptr unk_C;
    fn_1_102750_Table *unk_10;
    u32 unk_14;
    fn_1_102750_Node *unk_18;
    u32 unk_1C;
    fn_1_102750_Edge *unk_20;
    u32 unk_24;
} fn_1_102750_State;


struct Sig_fn_80077B14_fn_80077B14_Arg0;

/* Cloth test mode 1 ("buranburan (dangling) mode" in the mode-name table), run by fn_1_10161C's switch on unk_14:
 * moves the nodes of kind 1 with bit 0 clear by their y velocity, which drops 0.0027 a step, pulls together the
 * two nodes of each edge whose squared length passes unk_8, pushes nodes out to 0.55 from the camera, stores each
 * node's displacement this step in unk_34 and copies the positions into the model's vertices */
void fn_1_102750(void) {
    fn_1_102750_State *st = (fn_1_102750_State *)&lbl_1_bss_85250;
    struct Sig_fn_80077B14_fn_80077B14_Arg0 *model;
    fn_1_102750_Vertex *out;
    fn_1_102750_Camera *cam;
    fn_1_102750_Edge *e;
    u32 i;
    u32 j;
    fn_1_102750_Node *n;

    model = (struct Sig_fn_80077B14_fn_80077B14_Arg0 *)FZGX_MMU_ADDR(st->unk_10->unk_8[st->unk_4 * 2]);
    if (model == NULL) {
        return;
    }
    out = ((fn_1_102750_Vertex *)fn_80077B14( (struct Obj1024F8 *)(struct Sig_fn_80077B14_fn_80077B14_Arg0 *)(model)));
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        if (n->unk_1 == 1 && (n->unk_0 & 1) == 0) {
            n->unk_1C = n->unk_10;
            n->unk_10.y += n->unk_34.y - 0.0013611111376020642;
            if (n->unk_10.y < 0.01f) {
                n->unk_10.y = 0.01f;
            }
            n->unk_34.y -= 0.0027222223579883575f;
        }
    }
    for (i = 0, e = st->unk_20; i < st->unk_24; i++, e++) {
        fn_1_102750_Node *a;
        fn_1_102750_Node *b;
        fn_1_102750_Vec delta;
        f32 len;
        fn_1_102750_Vec *dp = &delta;
        f32 y, z, x;
        f32 d;
        a = e->unk_0;
        b = e->unk_4;
        x = a->unk_10.x - b->unk_10.x;
        y = a->unk_10.y - b->unk_10.y;
        z = a->unk_10.z - b->unk_10.z;
        dp->x = x;
        dp->y = y;
        dp->z = z;
        d = x * x;
        FZGX_MADD_EQ(d, y, y);
        FZGX_MADD_EQ(d, z, z);
        len = d;
        if (len - 0.0001f > e->unk_8) {
            f32 inv, r, s, k, wa, wb;
            inv = lbl_8006D118(len, &len);
            r = lbl_8006D0B4(e->unk_8);
            s = inv * (len - r);
            len = s;
            dp->x *= s;
            dp->y *= s;
            dp->z *= s;
            k = 1.0f / (a->unk_40 + b->unk_40);
            wa = a->unk_40 * k;
            wb = b->unk_40 * k;
            a->unk_10.x -= FZGX_FMULS_CAST(dp->x, wa);
            a->unk_10.y -= FZGX_FMULS_CAST(dp->y, wa);
            a->unk_10.z -= FZGX_FMULS_CAST(dp->z, wa);
            b->unk_10.x += FZGX_FMULS_CAST(dp->x, wb);
            b->unk_10.y += FZGX_FMULS_CAST(dp->y, wb);
            b->unk_10.z += FZGX_FMULS_CAST(dp->z, wb);
        }
    }
    cam = camera_get_state_object();
    for (i = 0, e = st->unk_20; i < st->unk_24; i++, e++) {
        fn_1_102750_Node *a;
        fn_1_102750_Node *b;
        fn_1_102750_Vec v;
        f32 x, y, z, d;
        f32 da, db;
        s32 near;
        a = e->unk_0;
        b = e->unk_4;
        near = 0;
        z = a->unk_10.z - cam->unk_10.z;
        y = a->unk_10.y - cam->unk_10.y;
        x = a->unk_10.x - cam->unk_10.x;
        d = x * x;
        FZGX_MADD_EQ(d, y, y);
        FZGX_MADD_EQ(d, z, z);
        da = lbl_8006D0B4(d);
        z = b->unk_10.z - cam->unk_10.z;
        /* a compound subtraction here: it gives retail's float registers for this distance */
        y = b->unk_10.y;
        y -= cam->unk_10.y;
        x = b->unk_10.x - cam->unk_10.x;
        d = x * x;
        FZGX_MADD_EQ(d, y, y);
        FZGX_MADD_EQ(d, z, z);
        db = lbl_8006D0B4(d);
        if (da < 0.55f || db < 0.55f) {
            near = 1;
        }
        if (near) {
            da = 0.55f / da;
            db = 0.55f / db;
            if ((a->unk_0 & 1) == 0 && da > 1.0f) {
                v.x = a->unk_10.x - cam->unk_10.x;
                v.y = a->unk_10.y - cam->unk_10.y;
                v.z = a->unk_10.z - cam->unk_10.z;
                FZGX_MUL_EQ(v.x, da);
                FZGX_MUL_EQ(v.y, da);
                FZGX_MUL_EQ(v.z, da);
                a->unk_10.x = v.x + cam->unk_10.x;
                a->unk_10.y = v.y + cam->unk_10.y;
                a->unk_10.z = v.z + cam->unk_10.z;
            }
            if ((b->unk_0 & 1) == 0 && db > 1.0f) {
                v.x = b->unk_10.x - cam->unk_10.x;
                v.y = b->unk_10.y - cam->unk_10.y;
                v.z = b->unk_10.z - cam->unk_10.z;
                FZGX_MUL_EQ(v.x, db);
                FZGX_MUL_EQ(v.y, db);
                FZGX_MUL_EQ(v.z, db);
                b->unk_10.x = v.x + cam->unk_10.x;
                b->unk_10.y = v.y + cam->unk_10.y;
                b->unk_10.z = v.z + cam->unk_10.z;
            }
        }
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        n->unk_34.x = n->unk_10.x - n->unk_1C.x;
        n->unk_34.y = n->unk_10.y - n->unk_1C.y;
        n->unk_34.z = n->unk_10.z - n->unk_1C.z;
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        if (n->unk_1 == 1 && (n->unk_0 & 1) == 0) {
            for (j = 0; j < n->unk_2; j++) {
                FZGX_BE_VEC3_STORE(&out[n->unk_4[j]].unk_0, &n->unk_10);
            }
        }
    }
}
/* fzgx:end fn_1_102750 */

/* fzgx:begin fn_1_102C08 */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u16 unk_4[6];
    fn_1_102C08_Vec unk_10;
    fn_1_102C08_Vec unk_1C;
    fn_1_102C08_Vec unk_28;
    fn_1_102C08_Vec unk_34;
    f32 unk_40;
} fn_1_102C08_Node;

typedef struct {
    fn_1_102C08_Node *unk_0;
    fn_1_102C08_Node *unk_4;
    f32 unk_8;
    u8 pad_C[0xC];
} fn_1_102C08_Edge;

typedef struct {
    fn_1_102C08_Vec unk_0;
    u8 pad_C[0x34];
} fn_1_102C08_Vertex;

typedef struct {
    u8 pad_0[0x8];
    u32 *unk_8; /* the table's entries (fn_80078DA8): a model handle and a name handle each */
} fn_1_102C08_Table;

/* lbl_1_bss_85250 seen from here: node records of 0x44 bytes at unk_18, edges of 0x18 bytes at unk_20 */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    uptr unk_C;
    fn_1_102C08_Table *unk_10;
    u32 unk_14;
    fn_1_102C08_Node *unk_18;
    u32 unk_1C;
    fn_1_102C08_Edge *unk_20;
    u32 unk_24;
} fn_1_102C08_State;

struct Sig_fn_80077B14_fn_80077B14_Arg0;


/* Cloth test mode 2 ("guruguru (spinning) mode (PAD1)" in the mode-name table), run by fn_1_10161C's switch on
 * unk_14: builds a matrix that turns by port 1's axis values (lbl_1_bss_BF0 port 1, values 2 and 3) between the
 * calls with (16.4, 0.75, 0) and (-16.4, -0.75, 0), steps the nodes of kind 1 with bit 0 clear as mode 1 does,
 * places every other node at its unk_28 point through that matrix, applies the edges, stores each node's
 * displacement this step in unk_34 and copies all positions into the model's vertices */
void fn_1_102C08(void) {
    fn_1_102C08_State *st = (fn_1_102C08_State *)&lbl_1_bss_85250;
    struct Sig_fn_80077B14_fn_80077B14_Arg0 *model;
    fn_1_102C08_Vertex *out;
    fn_1_102C08_Edge *e;
    u32 i;
    u32 j;
    fn_1_102C08_Node *n;
    f32 mtx[3][4];

    lbl_8006D758();
    lbl_8006E0B4(16.4f, 0.75f, 0.0f);
    mathutil_mtxA_rotate_y(32768.0f * lbl_1_bss_BF0[10]);
    mathutil_mtxA_rotate_z(32768.0f * lbl_1_bss_BF0[11]);
    lbl_8006E0B4(-16.4f, -0.75f, 0.0f);
    lbl_8006DB74(mtx);
    model = (struct Sig_fn_80077B14_fn_80077B14_Arg0 *)FZGX_MMU_ADDR(st->unk_10->unk_8[st->unk_4 * 2]);
    if (model == NULL) {
        return;
    }
    out = ((fn_1_102C08_Vertex *)fn_80077B14( (struct Obj1024F8 *)(struct Sig_fn_80077B14_fn_80077B14_Arg0 *)(model)));
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        if (n->unk_1 == 1 && (n->unk_0 & 1) == 0) {
            n->unk_1C = n->unk_10;
            n->unk_10.y += n->unk_34.y - 0.0013611111376020642;
            if (n->unk_10.y < 0.01f) {
                n->unk_10.y = 0.01f;
            }
            n->unk_34.y -= 0.0027222223579883575f;
        }
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        if (n->unk_1 != 1 || (n->unk_0 & 1) != 0) {
            lbl_8006D758();
            lbl_8006DFC4(mtx);
            lbl_8006E1B0(&n->unk_28, &n->unk_10);
        }
    }
    for (i = 0, e = st->unk_20; i < st->unk_24; i++, e++) {
        fn_1_102C08_Node *a;
        fn_1_102C08_Node *b;
        fn_1_102C08_Vec delta;
        f32 len;
        fn_1_102C08_Vec *dp = &delta;
        f32 y, z, x;
        f32 d;
        a = e->unk_0;
        b = e->unk_4;
        x = a->unk_10.x - b->unk_10.x;
        y = a->unk_10.y - b->unk_10.y;
        z = a->unk_10.z - b->unk_10.z;
        dp->x = x;
        dp->y = y;
        dp->z = z;
        d = x * x;
        FZGX_MADD_EQ(d, y, y);
        FZGX_MADD_EQ(d, z, z);
        len = d;
        if (len - 0.0001f > e->unk_8) {
            f32 inv, r, s, k, wa, wb;
            inv = lbl_8006D118(len, &len);
            r = lbl_8006D0B4(e->unk_8);
            s = inv * (len - r);
            len = s;
            dp->x *= s;
            dp->y *= s;
            dp->z *= s;
            k = 1.0f / (a->unk_40 + b->unk_40);
            wa = a->unk_40 * k;
            wb = b->unk_40 * k;
            a->unk_10.x -= FZGX_FMULS_CAST(dp->x, wa);
            a->unk_10.y -= FZGX_FMULS_CAST(dp->y, wa);
            a->unk_10.z -= FZGX_FMULS_CAST(dp->z, wa);
            b->unk_10.x += FZGX_FMULS_CAST(dp->x, wb);
            b->unk_10.y += FZGX_FMULS_CAST(dp->y, wb);
            b->unk_10.z += FZGX_FMULS_CAST(dp->z, wb);
        }
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        n->unk_34.x = n->unk_10.x - n->unk_1C.x;
        n->unk_34.y = n->unk_10.y - n->unk_1C.y;
        n->unk_34.z = n->unk_10.z - n->unk_1C.z;
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        for (j = 0; j < n->unk_2; j++) {
            FZGX_BE_VEC3_STORE(&out[n->unk_4[j]].unk_0, &n->unk_10);
        }
    }
}
/* fzgx:end fn_1_102C08 */

/* fzgx:begin fn_1_102FD0 */
// Initialize the cloth subsystem and reset its shared state.
void fn_1_102FD0(void) {
    fn_1_105744();
    fn_1_9D0EC((void *)COLI_HDR->sub54, COLI_HDR->sub54Count,
               lbl_1_data_3F244, (s32 (*)(s32, void *))fn_1_106DB4);
    fn_1_103AA8();
    lbl_1_bss_85288[0] = -1;
    lbl_1_bss_85288[1] = -1;
}
/* fzgx:end fn_1_102FD0 */

/* fzgx:begin fn_1_10302C */
// fn_1_10302C: empty in retail (single blr).
void fn_1_10302C(void) {
}
/* fzgx:end fn_1_10302C */

/* fzgx:begin fn_1_103030 */
void fn_1_103030(void) {
    fn_1_103AD4();
    fn_1_105768();
}
/* fzgx:end fn_1_103030 */

/* fzgx:begin fn_1_103054 */
// fn_1_103054: empty in retail (single blr).
void fn_1_103054(void) {
}
/* fzgx:end fn_1_103054 */

/* fzgx:begin fn_1_103058 */
void fn_1_10576C(void);
// Runs the cloth update unless the global state is one of the inactive modes.
void fn_1_103058(void) {
    s16 state = lbl_1_bss_960;

    if (state != 10 && state != 14) {
        fn_1_10576C();
    }
}
/* fzgx:end fn_1_103058 */

/* fzgx:begin fn_1_103090 */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail keeps a copy of the count at +0x74 and a
   self pointer to the point array at +0x78. Outside MWCC they are not stored: they do not fit beside
   the 8-byte list node on LP64, and fn_1_103264 takes the array address from the entry. */
typedef struct ClothState {
    u8 _pad68[0x68];
    void *field_68;
    u8 _pad6c[8];
    void *field_74;
    void *field_78;
    u8 field_7c;
} ClothState;
#endif

void fn_1_103090(LightClothEntry *entry) {
#ifdef __MWERKS__
    ClothState *self = (ClothState *)entry;
    self->field_74 = self->field_68;
    self->field_78 = &self->field_7c;
#endif
}
/* fzgx:end fn_1_103090 */

/* fzgx:begin fn_1_1030A4 */
void fn_1_1030A4(LightClothEntry *self) {
    if (self->count != 0) {
        fn_1_9E5B8(&self->link.node);
    }
}
/* fzgx:end fn_1_1030A4 */

/* PAL (GFZP01) code-only regional fragments of rel/main_rel/cloth.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "rel/main_rel/coli_course.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/cloth.h"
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
extern void *fn_1_45D0(int heap, u32 size, const char *file, int line);
extern void fn_80008BA8(void *dst, void *src, u32 size); /* retail .data 0x3EFB8: the stage model table fn_1_1014B4 walks (word 0x23, the name "m_fut2" at +4, 0x104 bytes per entry, then a word 1) */
extern u8 lbl_1_data_3EFB8[0x108];
/* the cloth test's three mode names, in Shift-JIS: "uneune (wavy) mode (no control)",
 * "buranburan (dangling) mode (PAD0)", "guruguru (spinning) mode (PAD1)" */
extern char *lbl_1_data_3F110[3];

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
void fn_1_1014B4(u32 arg0, u32 arg1);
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
} CasMtx; /* the TU's first two zero vectors (.rodata 0x77F8 and 0x7804), copied into the cloth nodes by fn_1_10161C */
extern CasVec lbl_1_rodata_77F8;
extern CasVec lbl_1_rodata_7804;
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
void fn_1_10161C(void);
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
} fn_1_1018BC_State; /* this function's line colours: retail keeps a red/green pair for each end of the line (.rodata 0x7810) */
extern const fn_1_1018BC_Color lbl_1_rodata_7810;
extern const fn_1_1018BC_Color lbl_1_rodata_7814;
extern const fn_1_1018BC_Color lbl_1_rodata_7818;
extern const fn_1_1018BC_Color lbl_1_rodata_781C; /* without this, MWCC colours the section bases and the camera pointer in a different order */
void fn_1_1018BC(void);
struct fn_1_101AE8_lbl_1_bss_85250 {
    u8 pad_0[0xC];
    uptr unk_C;
    uptr unk_10;
    u8 pad_14[0x4];
    uptr unk_18;
    u8 pad_1C[0x4];
    uptr unk_20;
};
void fn_1_101AE8(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
#ifndef GAME_MAIN_REL_CLOTH_TYPES_H
#define GAME_MAIN_REL_CLOTH_TYPES_H
#endif  // GAME_MAIN_REL_CLOTH_TYPES_H
typedef struct Sig_fn_1_1024C4_Point1024C4 {
    u8 pad[0x10]; f32 v[3];
} Sig_fn_1_1024C4_Point1024C4; /* Preserve the ordered accesses of the chained vector copies. */
static inline void fn_1_101BC4_copy12(volatile struct fn_1_101BC4_Copy12 *dst, const volatile struct fn_1_101BC4_Copy12 *src); /* an edge record at unk_20: the two node records it joins, its rest length and three constants */
typedef struct {
    uptr a;
    uptr b;
    f32 rest;
    f32 k[3];
} fn_1_101BC4_Edge; /* the zero vector fn_1_101BC4 copies into the cloth node (.rodata 0x7830) */
extern const struct fn_1_101BC4_Copy12 lbl_1_rodata_7830;
void fn_1_101BC4(uptr arg0);
void fn_1_10240C(uptr arg0, uptr arg1, s32 arg2);
f32 fn_1_1024C4(const Point1024C4 *a, const Point1024C4 *b);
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
void fn_1_1024F8(void);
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
} fn_1_102750_Table; /* lbl_1_bss_85250 seen from here: node records of 0x44 bytes at unk_18, edges of 0x18 bytes at unk_20 */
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
void fn_1_102750(void);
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
} fn_1_102C08_Table; /* lbl_1_bss_85250 seen from here: node records of 0x44 bytes at unk_18, edges of 0x18 bytes at unk_20 */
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
void fn_1_102C08(void);

/* fzgx:begin fn_1_101AE8 */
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

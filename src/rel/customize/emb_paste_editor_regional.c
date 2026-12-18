/* Previously matched Japan/PAL units of emb_paste_editor.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "fzgx_interior.h"
#include "rel/customize/globals.h"
#include "rel/customize/customize_entry.h"
#include "rel/customize/emb_paste_editor.h"
#include "rel/main_rel/game_mode.h"


#ifdef __MWERKS__
extern s16 lbl_1_bss_96A;
#endif
#ifdef __MWERKS__
extern u8 lbl_3_data_3234[168];
#else
/* records hold pointers: wider than retail's 0xA8 (customize_disp_tbl.h) */
#include "rel/customize/customize_disp_tbl.h"
extern struct CustomizeDispTbl lbl_3_data_3234;
#endif
#ifdef __MWERKS__
extern u8 lbl_3_data_3360__fzgx_offset_0[];
extern u8 lbl_3_data_336C__fzgx_offset_0[];
extern u8 lbl_3_data_3370__fzgx_offset_0[];
extern u8 lbl_3_data_3380__fzgx_offset_0[];
extern u8 lbl_3_data_3388__fzgx_offset_0[];
extern u8 lbl_3_data_3398__fzgx_offset_0[];
extern u8 lbl_3_data_33A8__fzgx_offset_0[];
extern u8 lbl_3_data_33BC__fzgx_offset_0[];
extern u8 lbl_3_data_33CC__fzgx_offset_0[];
extern u8 lbl_3_data_33DC__fzgx_offset_0[];
extern u8 lbl_3_data_33E4__fzgx_offset_0[];
extern u8 lbl_3_data_33F0__fzgx_offset_0[];
extern u8 lbl_3_data_33F8__fzgx_offset_0[];
extern u8 lbl_3_data_3400__fzgx_offset_0[];
extern u8 lbl_3_data_3408__fzgx_offset_0[];
extern u8 lbl_3_data_3410__fzgx_offset_0[];
extern u8 lbl_3_data_3420__fzgx_offset_0[];
extern u8 lbl_3_data_342C__fzgx_offset_0[];
extern u8 lbl_3_data_3444__fzgx_offset_0[];
#else
FZGX_OWNER(lbl_3_data_3360);
#define lbl_3_data_3360__fzgx_offset_0 ((u8 *)(lbl_3_data_3360__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_336C);
#define lbl_3_data_336C__fzgx_offset_0 ((u8 *)(lbl_3_data_336C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3370);
#define lbl_3_data_3370__fzgx_offset_0 ((u8 *)(lbl_3_data_3370__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3380);
#define lbl_3_data_3380__fzgx_offset_0 ((u8 *)(lbl_3_data_3380__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3388);
#define lbl_3_data_3388__fzgx_offset_0 ((u8 *)(lbl_3_data_3388__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3398);
#define lbl_3_data_3398__fzgx_offset_0 ((u8 *)(lbl_3_data_3398__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_33A8);
#define lbl_3_data_33A8__fzgx_offset_0 ((u8 *)(lbl_3_data_33A8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_33BC);
#define lbl_3_data_33BC__fzgx_offset_0 ((u8 *)(lbl_3_data_33BC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_33CC);
#define lbl_3_data_33CC__fzgx_offset_0 ((u8 *)(lbl_3_data_33CC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_33DC);
#define lbl_3_data_33DC__fzgx_offset_0 ((u8 *)(lbl_3_data_33DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_33E4);
#define lbl_3_data_33E4__fzgx_offset_0 ((u8 *)(lbl_3_data_33E4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_33F0);
#define lbl_3_data_33F0__fzgx_offset_0 ((u8 *)(lbl_3_data_33F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_33F8);
#define lbl_3_data_33F8__fzgx_offset_0 ((u8 *)(lbl_3_data_33F8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3400);
#define lbl_3_data_3400__fzgx_offset_0 ((u8 *)(lbl_3_data_3400__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3408);
#define lbl_3_data_3408__fzgx_offset_0 ((u8 *)(lbl_3_data_3408__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3410);
#define lbl_3_data_3410__fzgx_offset_0 ((u8 *)(lbl_3_data_3410__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3420);
#define lbl_3_data_3420__fzgx_offset_0 ((u8 *)(lbl_3_data_3420__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_342C);
#define lbl_3_data_342C__fzgx_offset_0 ((u8 *)(lbl_3_data_342C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3444);
#define lbl_3_data_3444__fzgx_offset_0 ((u8 *)(lbl_3_data_3444__fzgx_owner + 0x0))
#endif

/* fzgx:begin fn_3_12910 */
#include "types.h"

struct fn_3_12910_tbl_ent {
    u32 unk_0;
    u8 *unk_4;
    void (*unk_8)(void);
};

#pragma opt_dead_assignments off
void fn_3_12910(void) {
    Obj_3_bss_7EDD8 *p;
    struct fn_3_12910_tbl_ent *t;
    u32 f;
    u32 idx;

    t = (struct fn_3_12910_tbl_ent *)(((u8 *)&lbl_3_data_3234));
    p = &lbl_3_bss_7EDD8;
    idx = __cntlzw(p->unk_C);
    t[idx].unk_8();

    f = p->unk_C;
    if (!(f & 0x80000000)) {
        if (f & 0x2000000) {
            s32 v = lbl_3_bss_7EDD8.unk_24 - 1;

            lbl_3_bss_7EDD8.unk_24 = (v < -15) ? -15 : ((v > 30) ? 30 : v);
        } else if (f & 0x1000000) {
            if (lbl_3_bss_7EDD8.unk_10 & 0x2000000) {
                s32 v = lbl_3_bss_7EDD8.unk_24 + 1;

                lbl_3_bss_7EDD8.unk_24 = (v < -15) ? -15 : ((v > 0) ? 0 : v);
            } else {
                s32 v = lbl_3_bss_7EDD8.unk_24 - 1;

                lbl_3_bss_7EDD8.unk_24 = (v < 0) ? 0 : ((v > 30) ? 30 : v);
            }
        } else if (f & 0x400000) {
            s32 v = lbl_3_bss_7EDD8.unk_24 - 1;

            lbl_3_bss_7EDD8.unk_24 = (v < 0) ? 0 : ((v > 30) ? 30 : v);
        } else if (!(f & 0x800000)) {
            s32 v = lbl_3_bss_7EDD8.unk_24 + 1;

            lbl_3_bss_7EDD8.unk_24 = (v < -15) ? -15 : ((v > 30) ? 30 : v);
        }

        f = p->unk_C;
        if (f & 0x40000000) {
            s32 v = lbl_3_bss_7EDD8.unk_22 - 1;

            lbl_3_bss_7EDD8.unk_22 = (v < 0) ? 0 : ((v > 10) ? 10 : v);
        } else if (f & 0x20000000) {
            s32 v = lbl_3_bss_7EDD8.unk_22 + 1;

            lbl_3_bss_7EDD8.unk_22 = (v < 0) ? 0 : ((v > 10) ? 10 : v);
        }
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_3_12910 */

/* fzgx:begin fn_3_12E4C noprologue */
#include "types.h"
#include "rel/customize/customize_entry.h"
#include "rel/customize/globals.h"
#include "rel/customize/emb_memcard.h"


struct fn_800356AC_Color { u8 r, g, b, a; }; /* GXColor, passed by value */
#ifndef __MWERKS__
#define FZGX_FN_800356AC_COLOR /* one definition in the whole-file view */
#endif

typedef struct { u32 x; u32 y; u32 z; } fn_3_12E4C_Vec3;
typedef struct { u32 unused0; u32 unused1; fn_3_12E4C_Vec3 first; fn_3_12E4C_Vec3 second; } Data;
typedef struct { u8 pad_000[0x508]; fn_3_12E4C_Vec3 first; fn_3_12E4C_Vec3 second; } SpecialData;
#ifdef __MWERKS__
typedef struct {
    u8 pad_000[0x328];
    s8 kind;
    u8 pad_329[0x67];
    u32 unk_390;
    u8 pad_394[0xc];
    s16 *unk_3A0;
} Customize;
#else
typedef CustomizeEntry Customize;
#endif

void fn_3_12E4C(Customize *self, u8 index, fn_3_12E4C_Vec3 *first, fn_3_12E4C_Vec3 *second) {
    Data *data;
    SpecialData *special;
    u8 state;

    if (self->unk_390 & 0x04000000) {
        data = (Data *)(*(u8 (*)[2400])&lbl_3_data_246C);
        data = (Data *)((u8 *)data +
                        ((u8)(((s16 *)self->unk_3A0)[index * 0x1b0]) << 5));
        *first = data->first;
        *second = data->second;
        return;
    }

    state = self->kind;
    if (state == 4) {
        if (index != 0) {
            data = (Data *)((u8 *)(*(u32 (*)[352])&lbl_3_data_1EEC) + 0x560);
            *first = data->first;
            *second = data->second;
            return;
        }
        data = (Data *)((u8 *)(*(u32 (*)[352])&lbl_3_data_1EEC) + (state << 5));
        *first = data->first;
        *second = data->second;
        return;
    }

    if (state == 0x28) {
        special = (SpecialData *)((u8 *)(*(u32 (*)[352])&lbl_3_data_1EEC) + (index << 5));
        *first = special->first;
        *second = special->second;
        return;
    }

    data = (Data *)((u8 *)(*(u32 (*)[352])&lbl_3_data_1EEC) + (state << 5));
    *first = data->first;
    *second = data->second;
}
/* fzgx:end fn_3_12E4C */

/* fzgx:begin fn_3_12FD4 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/emb_memcard.h"


#if defined(__MWERKS__) || !defined(FZGX_FN_800356AC_COLOR)
struct fn_800356AC_Color { u8 r, g, b, a; }; /* GXColor, passed by value */
#endif

struct fn_3_12FD4_Arg3 {
    f32 unk_0;
};
struct fn_3_12FD4_Arg4 {
    f32 unk_0;
};

void fn_3_12FD4(u32 arg0, u32 arg1, u32 arg2, struct fn_3_12FD4_Arg3 *arg3, struct fn_3_12FD4_Arg4 *arg4) {
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    if (__rlwnm(arg0, 6, 31, 31)) {
        v1 = ((arg2 & 0xFF) << 5);
        arg3->unk_0 = *(f32 *)((u8 *)&lbl_3_data_246C + v1);
        arg4->unk_0 = *(f32 *)((uptr)&lbl_3_data_246C + v1 + 4);
        return;
    }
    v2 = (arg2 & 0xFF);
    v3 = arg2;
    if (v2 == 4) {
        v3 = 43;
    } else {
        if (v2 == 40) {
            v3 = ((arg1 + 40) & 0xFF);
        }
    }
    v4 = ((v3 & 0xFF) << 5);
    arg3->unk_0 = *(f32 *)((u8 *)&lbl_3_data_1EEC + v4);
    arg4->unk_0 = *(f32 *)((uptr)&lbl_3_data_1EEC + v4 + 4);
    return;
}
/* fzgx:end fn_3_12FD4 */

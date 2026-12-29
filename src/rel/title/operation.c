#include "types.h"
#include "mmu_addr.h"
#include "fzgx_interior.h"
#include "rel/title/globals.h"
#include "rel/title/operation.h"
#include "rel/main_rel/loadfile.h"
#include "rel/title/title.h"
#include "font.h"
#include "rel/main_rel/game_task.h"
#include "rel/main_rel/game.h"
#include "game/main_rel/adxt_stop_types.h"
#include "game/vec3.h"
#include "fzgx_layout.h"
#include "game/main_rel/car_types.h"
#include "rel/title/title_snapshot.h"
extern void fn_1_A2D84(u32);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495A0(f32);
extern void fn_1_4D0A0(void);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_4D0D4(void *, f32);
extern void fn_1_5233C(void *arg0, void *arg1);
extern uptr lbl_1_bss_38460[7];
extern u8 lbl_1_data_1E5C0[0x34];
extern u32 lbl_801A6410;
extern u32 lbl_801A63C0;
extern s32 lbl_801A66A0;
extern s32 lbl_801A66B4;
extern f32 lbl_8_rodata_160[10];
extern f32 lbl_8_rodata_198;
extern void fn_1_412A0(u32);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: the prototype's u8 count adds a clrlwi before one call */
extern void fn_1_3EB78();
#else
extern void fn_1_3EB78(u8, u8 *, u8 *, u32 *);
#endif
extern void fn_1_3ED8C(void *, u8, u8, u8, u8, u8, u32);
extern void fn_8_663C(GameTaskHooks *);
extern void fn_1_3EF08(u8);
extern void fn_1_3EF8C(u8);
extern void fn_1_3EFF0(void (*)(void *), u8);
extern void fn_1_3F02C(void (*)(void *));
extern f32 lbl_8006D0B4(f32);
extern void fn_8_C9A8(s32, s32, f32);
extern void GXGetProjectionv(f32 *);
extern void C_MTXOrtho(f32 (*)[4], f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(f32 (*)[4], s32);
extern void fn_80072270(f32 *);
/* The Japanese title loads the projection with the GX call itself. */
#ifdef VERSION_GFZJ01
extern void GXSetProjectionv(f32 *);
#define TITLE_LOAD_PROJECTION GXSetProjectionv
#else
#define TITLE_LOAD_PROJECTION fn_80072270
#endif
extern void fn_1_56000(s32, s32, s32);
extern void fn_1_14DE80(void *parts, void **out1, void **out2, s16 index, f32 alpha);
extern void lbl_8006DAEC(void);
extern void fn_1_14E054(void *parts, void *part, s16 index, f32 alpha);
extern void lbl_8006DBE4(void);
extern void fn_1_14E198(void *parts, void *part, s16 index, f32 alpha);
extern void lbl_8006DC20(void);
extern f32 lbl_8_rodata_2FC[1];
#include "font_color.h"
#include "rel/main_rel/game_mode.h"
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: GXSetTevColor (fn_800371F8) takes its colour by
   value (MWCC passes a pointer to a copy); this unit passes the address of its own copy */
extern u32 fn_800371F8(u32, void *);
#else
extern void fn_800371F8(s32, FontColorRGBA);
#endif
extern void fn_8003462C(u32, u32, u32);
extern void fn_8007245C(u32);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072CC4(u32, u32, u32, u32, u32);
extern void fn_80072D64(u32, u32, u32, u32, u32, u32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80073678(u32);
extern void fn_80073C6C(s32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_800747D0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80074918(u8, s32, u8);
extern void fn_1_4965C(u8);
extern f32 lbl_8006D188(u32);
extern void fn_1_55FF0(f32);
extern u32 fn_1_D0790(void);
extern int fn_8_CF58(void);
extern int fn_8_CF60(void);
extern int fn_8_CF68(void);
extern s32 fn_8_CF70(void);
extern void fn_8_D020(void);
extern void (*lbl_1_bss_26C60)(void);
extern u32 lbl_8_bss_2B8;
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail's argument evaluation order */
extern f32 fn_1_9E14C(f32, s32, void *);
#define FN_1_9E14C(count, keys, t) fn_1_9E14C(t, count, keys)
#else
extern f32 fn_1_9E14C(s32, void *, f32);
#define FN_1_9E14C(count, keys, t) fn_1_9E14C(count, keys, t)
#endif
extern s8 fn_1_5370(s8, s32);
extern void fn_8006CE1C(f32);
extern void fn_1_F7870(void *);
extern f32 lbl_8006D21C(s32);
extern void fn_1_A71CC(void);
extern f32 fn_1_A6FE8(void);
extern void fn_1_A7024(f32, f32, f32, f32);
extern void lbl_8006D758(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void lbl_8006E14C(f32);
extern void fn_80072558(void);
extern void fn_1_556B8(void *);
extern void fn_1_5621C(f32, f32, f32, f32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern void fn_1_A722C(void);
extern void fn_8_C7B0(void *, f32, f32, f32, f32);
struct OperationState;
struct OperationValue;
extern void fn_8_CC2C(struct OperationState *, struct OperationValue *);
extern u32 lbl_8_bss_2BC;
extern void fn_80008BA8(void *, void *, u32);
extern void fn_80008BEC(void *, int, u32);
extern void *fn_1_4630(u32, u32, const char *, int);
extern void fn_1_46B4(int, void *, const char *, int);
extern void fn_8_8C48(void);
extern void fn_8_8C80(void);
extern void fn_8_8E00(void);
extern void fn_8_988C(void);
extern void fn_8_9B04(void);
extern void fn_8_BD08(void);
extern void fn_8_67F8(u32, u32, u32, u32);
extern void fn_8_CC4C(u32, u32);
#include "rel/title/operation_state.h"
#include "rel/title/title_data_views.h"
#ifndef __MWERKS__
#include "rel/title/data/lbl_8_data_827C.h"
#include "rel/title/data/lbl_8_data_82C0.h"
#include "rel/title/data/lbl_8_data_8328.h"
#include "rel/title/data/lbl_8_data_8578.h"
#include "rel/title/data/lbl_8_data_85D8.h"
#include "rel/title/data/lbl_8_data_8644.h"
#include "rel/title/data/lbl_8_data_891C.h"
#include "rel/title/data/lbl_8_data_8958.h"
#include "rel/title/data/lbl_8_data_89B0.h"
#include "rel/title/data/lbl_8_data_97DC.h"
#include "rel/title/data/lbl_8_data_8698.h"
#include "rel/title/data/lbl_8_data_86E8.h"
#include "rel/title/data/lbl_8_data_874C.h"
#include "rel/title/data/lbl_8_data_8868.h"
#include "rel/title/data/lbl_8_data_88AC.h"
#include "rel/title/data/lbl_8_data_88E8.h"
#include "rel/title/data/lbl_8_data_89EC.h"
#include "rel/title/data/lbl_8_data_8A38.h"
#include "rel/title/data/lbl_8_data_8A98.h"
#include "rel/title/data/lbl_8_data_9C04.h"
#endif

/* fzgx:begin fn_8_5C54 */
extern void fn_8_6594(GameTaskHooks *arg0);
extern void fn_8_67B0(void);
extern void fn_1_47F74(s32 index);
extern void fn_1_48140(int);
extern u8 *fn_1_36AD0(void);
extern void fn_1_F47A0(u32);
extern u32 fn_1_F453C(void *arg0, void *arg1, u32 arg2);
extern void fn_1_F4794(u16);
extern void fn_80006E10(const char *);
extern void fn_1_14D728(void *, uptr);
#include "rel/title/title.h"
#include "rel/title/title_garage.h"

struct fn_8_5C54_Sig_fn_1_F453C_fn_1_F453C_Arg0 {
    u8 unk_0[1];
};
struct fn_8_5C54_Sig_fn_1_F453C_fn_1_F453C_Arg1 {
    u32 unk_0;
};

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
} Fn5C54Entry;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6[5];
    u8 unk_B;
} Fn5C54Info;

struct fn_8_5C54_lbl_1_bss_8B3A0 {
    u8 pad_0[0x8];
    u16 unk_8;
};

typedef struct {
    u8 unk_0[4];
    u8 unk_4[0x81BC];
} Fn5C54Big;

extern Fn5C54Entry lbl_1_bss_26B80[];
extern void fn_1_3EF8C(u8);
extern void fn_1_3EC88(s32, Fn5C54Info *);

#define RD(n) fn_1_F453C((struct fn_8_5C54_Sig_fn_1_F453C_fn_1_F453C_Arg0 *)lbl_8_bss_2B0, (struct fn_8_5C54_Sig_fn_1_F453C_fn_1_F453C_Arg1 *)&lbl_8_bss_2AC, (n))

void fn_8_5C54(s32 arg0) {
    u8 locC[4];
    Fn5C54Info info[4];
    u8 loc8[4];
    u32 a;
    u32 count;
    s32 k;
    u32 i;
    u32 j;
    u8 v;
    u8 *src;
    s32 tmp_RD;
    s32 n;

    lbl_8_bss_2AC = 0;
    tmp_RD = RD(8);
    tmp_RD;
    tmp_RD = RD(6);
    a = tmp_RD;
    fn_1_F47A0(RD(32));
    tmp_RD = RD(32);
    lbl_801A63C0 = tmp_RD;
    tmp_RD = RD(5);
    count = tmp_RD;
    tmp_RD = RD(3);
    (*(struct fn_8_5C54_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0).unk_8 = tmp_RD;
    tmp_RD = RD(2);
    tmp_RD;
    n = 0;
    for (i = 0; i < count; i++) {
        tmp_RD = RD(1);
        lbl_1_bss_26B80[i].unk_0 = tmp_RD;
        tmp_RD = RD(6);
        lbl_1_bss_26B80[i].unk_1 = tmp_RD;
        if (lbl_1_bss_26B80[i].unk_0 != 0) {
            tmp_RD = RD(2);
            lbl_1_bss_26B80[i].unk_2 = tmp_RD;
            tmp_RD = RD(7);
            lbl_1_bss_26B80[i].unk_3 = tmp_RD;
            k = n & 0xFF;
            locC[k] = lbl_1_bss_26B80[i].unk_1;
            loc8[k] = lbl_1_bss_26B80[i].unk_2;
            tmp_RD = RD(1);
            if ((u8)tmp_RD) {
                for (j = 0; j < 0x81C0; j++) {
                    tmp_RD = RD(8);
                    v = tmp_RD;
                    ((u8 *)&((Fn5C54Big *)fn_1_36AD0())[i])[j] = v;
                }
                TITLE_GARAGE_CONVERT(&((Fn5C54Big *)fn_1_36AD0())[i]);
                src = ((Fn5C54Big *)fn_1_36AD0())[i].unk_4;
                fn_80008BA8(&info[k], src, 12);
            } else {
                info[k].unk_1 = lbl_1_bss_26B80[i].unk_1;
                info[k].unk_2 = 1 << lbl_1_bss_26B80[i].unk_2;
                info[k].unk_B = lbl_1_bss_26B80[i].unk_3;
                info[k].unk_4 = 0;
                info[k].unk_3 = 0;
                info[k].unk_5 = 0;
                info[k].unk_0 = 0;
                fn_80008BEC(info[i].unk_6, 0x41, 5);
            }
            n++;
        } else {
            lbl_1_bss_26B80[i].unk_2 = 0;
            lbl_1_bss_26B80[i].unk_3 = 0;
        }
    }
    for (k = 0; k < (n & 0xFF); k++) {
        tmp_RD = RD(2);
        ((u8 *)&lbl_1_bss_7EFD8)[k + 0x38] = tmp_RD + 1;
    }
    if (arg0 != 0) {
        fn_1_3EF8C(6);
        fn_1_3ED8C(0, 3, 1, (u8)a, 10, (u8)count, 0);
        fn_1_3EB78(n, locC, loc8, 0);
        fn_1_3EC88(n, info);
        fn_1_3EFF0((void (*)(void *))fn_8_6594, 1);
        fn_1_3F02C((void (*)(void *))fn_8_67B0);
    }
}
/* fzgx:end fn_8_5C54 */

/* fzgx:begin fn_8_5FD4 */
#include "rel/title/title.h"

struct fn_8_5FD4_Sig_fn_1_F453C_fn_1_F453C_Arg0 { u8 unk_0[1]; };
struct fn_8_5FD4_Sig_fn_1_F453C_fn_1_F453C_Arg1 { u32 unk_0; };

typedef struct {
    f32 x, y, z;
} TitleVec;

/* 0x80-byte record read from the title bitstream */
typedef struct {
    u32 a : 15;
    u32 c : 3;
    u32 d : 5;
    u32 e : 5;
    u32 : 4;
    u32 b : 15;
    u32 f : 5;
    u32 g : 5;
    u32 h : 5;
    u32 : 2;
    TitleVec va[4];
    TitleVec vb[4];
    TitleVec vc;
    TitleVec vd;
} fn_8_5FD4_TitleEntry;

typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6;
} TitleRec7;

typedef struct {
    u8 pad_0[0xA0];
    u16 recCount;
    u8 pad_A2[2];
    TitleRec7 recs[(0xFEF0 - 0xA4) / 7];
    u16 count;
    u8 pad_FEF2[0x5A];
    fn_8_5FD4_TitleEntry entries[1];
} fn_8_5FD4_TitleData;

struct fn_8_5FD4_lbl_1_bss_7EFD8 {
    u8 pad_0[0x18];
    u8 unk_18;
    u8 pad_19[0x27];
    fn_8_5FD4_TitleData *unk_40;
};

#define TITLE_READ(n) fn_1_F453C((struct fn_8_5FD4_Sig_fn_1_F453C_fn_1_F453C_Arg0 *)lbl_8_bss_2B0, \
                                 (struct fn_8_5FD4_Sig_fn_1_F453C_fn_1_F453C_Arg1 *)&lbl_8_bss_2AC, n)

static inline f32 title_read_f32(void) {
    u32 bits = TITLE_READ(32);
    return *(f32 *)&bits;
}

void fn_8_5FD4(void) {
    Obj3C30 buf;
    s32 i;
    s32 j;

    fn_1_3EF14(&buf);
    (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->count = TITLE_READ(8);
    (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_18 = buf.unk_8;
    for (i = 0; i < (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->count; i++) {
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].a = TITLE_READ(14);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].b = TITLE_READ(14);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].c = TITLE_READ(4);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].d = TITLE_READ(5);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].e = TITLE_READ(5);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].f = TITLE_READ(5);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].g = TITLE_READ(5);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].h = TITLE_READ(5);
        for (j = 0; j < (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_18; j++) {
            (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].va[j].x = title_read_f32();
            (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].va[j].y = title_read_f32();
            (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].va[j].z = title_read_f32();
            (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].vb[j].x = title_read_f32();
            (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].vb[j].y = title_read_f32();
            (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].vb[j].z = title_read_f32();
        }
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].vc.x = title_read_f32();
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].vc.y = title_read_f32();
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].vc.z = title_read_f32();
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].vd.x = title_read_f32();
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].vd.y = title_read_f32();
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->entries[i].vd.z = title_read_f32();
    }

    (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recCount = TITLE_READ(13);
    for (i = 0; i <= (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recCount; i++) {
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recs[i].b0 = TITLE_READ(8);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recs[i].b3 = TITLE_READ(8);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recs[i].b4 = TITLE_READ(7);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recs[i].b5 = TITLE_READ(7);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recs[i].b6 = TITLE_READ(8);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recs[i].b1 = TITLE_READ(8);
        (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recs[i].b2 = TITLE_READ(8);
    }
    fn_1_F4794((*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recCount);
    (*(struct fn_8_5FD4_lbl_1_bss_7EFD8 *)&lbl_1_bss_7EFD8).unk_40->recCount = 0;
}
/* fzgx:end fn_8_5FD4 */

/* fzgx:begin fn_8_6558 */
// fn_8_6558: returns a constant.
int fn_8_6558(void) {
    return 0;
}
/* fzgx:end fn_8_6558 */

/* fzgx:begin fn_8_6560 */
// fn_8_6560: returns a constant.
int fn_8_6560(void) {
    return 0;
}
/* fzgx:end fn_8_6560 */

/* fzgx:begin fn_8_6568 */
// fn_8_6568: returns a constant.
int fn_8_6568(void) {
    return 2;
}
/* fzgx:end fn_8_6568 */

/* fzgx:begin fn_8_6570 */
s32 fn_8_6570(void) {
    fn_1_D0790();
    return 0;
}
/* fzgx:end fn_8_6570 */

/* fzgx:begin fn_8_6594 */
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32);
#ifdef __MWERKS__
extern u32 lbl_8_bss_2B4;
#endif

void fn_8_6594(GameTaskHooks *arg0) {
    u32 v0;
    u32 t1, t2;
    arg0->unk_A8 = (GameTaskHook)fn_8_6558;
    arg0->unk_C4 = (GameTaskHook)fn_8_6568;
    arg0->unk_CC = (GameTaskHook)fn_8_6560;
    arg0->unk_AC = fn_8_6570;
    fn_1_5370(0, 0);
    arg0->flags = (arg0->flags | 513);
    v0 = (arg0->flags | 0x800000);
    arg0->flags = v0;
    lbl_8_bss_2B4 = 0;
    t1 = fn_1_3F8C0();
    t2 = fn_80008E84(t1);
    fn_1_47F74(148);
    fn_80008E84(t2);
}
/* fzgx:end fn_8_6594 */

/* fzgx:begin fn_8_663C */
#include "rel/main_rel/static_disp_record.h"
#include "rel/title/title_data_views.h"


#ifdef __MWERKS__
#define T663C_DATA(p) u8 *p
#define T663C_DATA_INIT(p) p = (u8 *)&lbl_8_data_7E50
#define T663C_TEXT(p, off) ((p) + (off))
#else
#define T663C_DATA(p) (void)0
#define T663C_DATA_INIT(p) (void)0
#define T663C_TEXT(p, off) ((u8 *)title_data_8AD4_text((off) - 3204))
#endif

void fn_8_663C(GameTaskHooks *arg0) {
    u32 fzgx_value_;
    uptr fzgx_value;
    T663C_DATA(p_lbl_8_data_7E50);
    TitleOperationState *p_lbl_8_bss_2A8;
    u32 v0;
    struct { u32 a[3]; } loc_18;
    struct { u32 a[4]; } loc_8;
    u32 t1;
    u32 t2;

    T663C_DATA_INIT(p_lbl_8_data_7E50);
    p_lbl_8_bss_2A8 = &TITLE_OPERATION;
    fzgx_value = (uptr)(fn_8_6558);
    arg0->unk_A8 = (GameTaskHook)fzgx_value;
    arg0->unk_C4 = (GameTaskHook)(fn_8_6568);
    arg0->unk_CC = (GameTaskHook)(fn_8_6560);
    arg0->unk_AC = (fn_8_6570);
    arg0->flags = (arg0->flags | 513);
    fzgx_value_ = ((arg0->flags | 0x200000) | 256);
    arg0->flags = fzgx_value_;
    arg0->flags = (arg0->flags | 32768);
    v0 = (arg0->flags | 0x1000000);
    arg0->flags = v0;
    p_lbl_8_bss_2A8->unk_C = 0;
    fn_1_5370(1, 0);
    t1 = fn_1_3F8C0();
    t2 = fn_80008E84(t1);
    p_lbl_8_bss_2A8->unk_10 = (uptr)fn_1_4630(lbl_801A6410, sizeof(StaticDispSet), (const char *)T663C_TEXT(p_lbl_8_data_7E50, 3204), 985);
    p_lbl_8_bss_2A8->unk_14 = (uptr)fn_1_4630(lbl_801A6410, sizeof(StaticDispSet), (const char *)T663C_TEXT(p_lbl_8_data_7E50, 3204), 986);
    loc_18.a[2] = 2;
    *(u16 *)((u8 *)&loc_18 + 0) = 7;
    *(u16 *)((u8 *)&loc_18 + 2) = 31;
    *(u16 *)((u8 *)&loc_18 + 4) = 50;
    loc_8.a[2] = 2;
    *(u16 *)((u8 *)&loc_8 + 0) = 7;
    *(u16 *)((u8 *)&loc_8 + 2) = 27;
    *(u16 *)((u8 *)&loc_8 + 4) = 59;
    fn_80006E10((const char *)T663C_TEXT(p_lbl_8_data_7E50, 3216));
    fn_1_14D728(&loc_18, p_lbl_8_bss_2A8->unk_10);
    fn_1_14D728(&loc_8, p_lbl_8_bss_2A8->unk_14);
    fn_80006E10((const char *)T663C_TEXT(p_lbl_8_data_7E50, 3232));
    fn_80008E84(t2);
}
/* fzgx:end fn_8_663C */

/* fzgx:begin fn_8_67B0 */
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32);

void fn_8_67B0(void) {
    u32 t0, t1, t3;
    t0 = fn_1_3F8C0();
    t1 = fn_80008E84(t0);
    fn_1_48140(148);
    t3 = fn_80008E84(t1);
    fn_8_8C80();
}

#undef RD
#undef TITLE_READ
/* fzgx:end fn_8_67B0 */

/* fzgx:begin fn_8_67F8 */
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32);




extern void fn_1_14DBCC(void *);
extern void fn_1_48140(int);

void fn_8_67F8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    uptr v0;
    uptr v1;
    uptr v2;
    uptr v3;
    uptr v4;
    uptr v5;
    uptr v6;
    uptr v7;
    uptr v8;
    sptr v9;
    u32 t0, t1;
    t0 = fn_1_3F8C0();
    t1 = fn_80008E84(t0);
    fn_1_48140(148);
    v0 = lbl_8_bss_2B8;
    v1 = arg1;
    v2 = v0;
    v3 = arg2;
    v4 = arg3;
    if (v0 != 0) {
    fn_1_14DBCC((void *)v2);
    v3 = (uptr)&lbl_801A6410;
    v4 = (uptr)&lbl_8_bss_2B8;
    v2 = *(u32 *)(v3);
    v3 = (uptr)&lbl_8_data_8AD4;
    v1 = *(uptr *)(v4);
    v4 = 1035;
    fn_1_46B4(v2, (void *)v1, (const char *)v3, v4);
    lbl_8_bss_2B8 = 0;
    }
    v5 = lbl_8_bss_2BC;
    v6 = v1;
    v7 = v5;
    v8 = v3;
    v9 = v4;
    if (v5 != 0) {
    fn_1_14DBCC((void *)v7);
    v8 = (uptr)&lbl_801A6410;
    v9 = (uptr)&lbl_8_bss_2BC;
    v7 = *(u32 *)(v8);
    v8 = (uptr)&lbl_8_data_8AD4;
    v6 = *(uptr *)(v9);
    v9 = 1040;
    fn_1_46B4(v7, (void *)v6, (const char *)v8, v9);
    lbl_8_bss_2BC = 0;
    }
    fn_80008E84(t1);
    fn_8_8C80();
}
/* fzgx:end fn_8_67F8 */

/* fzgx:begin fn_8_68D8 */
void fn_8_68D8(void) {
    (*(u32 *)&lbl_8_bss_2C0) = 4;
    *(u32 *)&lbl_8_bss_2A8 = 0;
}
/* fzgx:end fn_8_68D8 */

/* fzgx:begin fn_8_68F4 */
extern u32 fn_1_411A4(u32);








void fn_8_68F4(void) {
    if ((s32)lbl_8_bss_2C0.unk_0 == 1) {
        if (lbl_8_bss_2B0 != 0) {
            fn_1_46B4(lbl_801A6410, (void *)lbl_8_bss_2B0, (const char *)lbl_8_data_8AD4, 1152);
        }
        lbl_8_bss_2B0 = (uptr)fn_1_4630(lbl_801A6410, 0x90000 - 0x4000, (const char *)lbl_8_data_8AD4, 1154);
        if (lbl_801A66B4 == 5) {
            fn_1_411A4(4);
        } else {
            fn_1_411A4(5);
        }
        fn_8_988C();
        fn_8_9B04();
        fn_8_8C48();
        lbl_8_bss_2C0.unk_0--;
    } else if ((s32)lbl_8_bss_2C0.unk_0-- <= 0) {
        fn_8_8E00();
    }
}
/* fzgx:end fn_8_68F4 */

/* fzgx:begin fn_8_69D8 */

struct fn_8_69D8_lbl_801A6410 {
    u32 unk_0;
};

void fn_8_69D8(void) {
    if ((lbl_801A66B4) == 5) {
    fn_1_412A0(4);
    } else {
    fn_1_412A0(5);
    }
    if (lbl_8_bss_2B0 != 0) {
    fn_1_46B4((*(struct fn_8_69D8_lbl_801A6410 *)&lbl_801A6410).unk_0, (void *)lbl_8_bss_2B0, (const char *)&lbl_8_data_8AD4, 1199);
    lbl_8_bss_2B0 = 0;
    }
}
/* fzgx:end fn_8_69D8 */

/* fzgx:begin fn_8_6A50 */
void fn_8_6A50(void) {
    TitleOperationState *p_lbl_8_bss_2A8;
    p_lbl_8_bss_2A8 = &TITLE_OPERATION;
    p_lbl_8_bss_2A8->unk_1C = 0;
    p_lbl_8_bss_2A8->unk_18 = 4;
    p_lbl_8_bss_2A8->unk_0 = 0;
}
/* fzgx:end fn_8_6A50 */

/* fzgx:begin fn_8_6A70 */
struct fn_8_6A70_lbl_801A63C0 {
    u32 unk_0;
};



void fn_8_6A70(void) {
    TitleOperationState *p_lbl_8_bss_2A8;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    s32 v4;
    s32 v5;
    u32 v6;
    u32 v7;

    p_lbl_8_bss_2A8 = &TITLE_OPERATION;
    v0 = p_lbl_8_bss_2A8->unk_18;
    if ((s32)v0 == 1) {
        v0 = 0x2AAB0000;
        v1 = (*(struct fn_8_6A70_lbl_801A63C0 *)&lbl_801A63C0).unk_0;
        v2 = (v0 - 21845);
        v0 = (v1 * (0x676A0000 + 19307));
        v3 = (v0 + 13259);
        v0 = ((v3 >> 16) & 0x7FFF);
        (*(struct fn_8_6A70_lbl_801A63C0 *)&lbl_801A63C0).unk_0 = v3;
        v4 = ((s32)v0 >> 8);
        v5 = v4 % 6;
        switch (v5) {
        case 0:
            v6 = 31;
            break;
        case 1:
            v6 = 32;
            break;
        case 2:
            v6 = 33;
            break;
        case 3:
            v6 = 34;
            break;
        case 4:
            v6 = 35;
            break;
        default:
            v6 = 36;
        }
        v0 = 6;
        fn_1_3EF8C(v0);
        v0 = 0;
        fn_1_3ED8C((void *)0, 3, 1, (v6 & 0xFF), 10, 15, 0);
        v0 = 0;
        fn_1_3EB78(v0, 0, 0, 0);
        fn_1_3EFF0((void (*)(void *))fn_8_663C, 1);
        fn_1_3F02C((void (*)(void *))fn_8_67F8);
        v0 = 0;
        fn_1_3EF08(v0);
        p_lbl_8_bss_2A8->unk_20 = 0;
        if ((lbl_801A66B4) == 5) {
            v0 = 4;
            fn_1_411A4(v0);
        } else {
            v0 = 5;
            fn_1_411A4(v0);
        }
        v7 = p_lbl_8_bss_2A8->unk_18;
        p_lbl_8_bss_2A8->unk_18 = (v7 - 1);
        fn_80008BEC(&p_lbl_8_bss_2A8->unk_24, 0, 60);
        fn_80008BEC(&p_lbl_8_bss_2A8->unk_60, 0, 60);
        fn_80008BEC(&p_lbl_8_bss_2A8->unk_9C, 0, 60);
        fn_80008BEC(&p_lbl_8_bss_2A8->unk_D8, 0, 60);
        p_lbl_8_bss_2A8->unk_114 = 0;
        p_lbl_8_bss_2A8->unk_118 = 0;
        p_lbl_8_bss_2A8->unk_11C = 0;
        p_lbl_8_bss_2A8->unk_120 = 0;
    } else {
        p_lbl_8_bss_2A8->unk_18 = (v0 - 1);
        if ((s32)v0 <= 0) {
            fn_8_BD08();
        }
    }
}
/* fzgx:end fn_8_6A70 */

/* fzgx:begin fn_8_6C50 */
void fn_8_6C50(void) {
    if ((lbl_801A66B4) == 5) {
    fn_1_412A0(4);
    } else {
    fn_1_412A0(5);
    }
}
/* fzgx:end fn_8_6C50 */

/* fzgx:begin fn_8_6C90 */


#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_6C90_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_6C90_fzgx_pool_table2[1] = {TITLE_COLOR_BYTES(0xFFFFFF00)};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_6C90_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_6C90_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_6C90_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_6C90_fzgx_pool_table4[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_6C90_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_6C90_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"




#define PF(o) ((o)==0x08 ? 320.0f : (o)==0x0C ? 640.0f : (o)==0x18 ? 150.0f : (o)==0x20 ? 20.0f : (o)==0x24 ? 0.8333333134651184f : (o)==0x34 ? 0.0f : (o)==0x38 ? 1.0f : (o)==0x3C ? 0.5f : (o)==0x40 ? 0.09f : (o)==0x44 ? 5.0f : 255.0f)
#define PD(o) ((o)==0x00 ? 15.0 : 1.0)
#define PU(o) (*(const u32 *)(pool + (o)))

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s32 fn_8_6C90__fzgx_obj_lbl_8_bss_3D0;
#else
#define fn_8_6C90__fzgx_obj_lbl_8_bss_3D0 (*(s32 *)((u8 *)&lbl_8_bss_3D0 + 0x0))
#endif
u32 fn_8_6C90__fzgx_pool_lbl_8_bss_3D0_fill_3D4[91];
#ifdef __MWERKS__
u8 fn_8_6C90__lbl_8_bss_540;
#else
FZGX_OWNER(lbl_8_bss_540);
#define fn_8_6C90__lbl_8_bss_540 (*(u8 *)(lbl_8_bss_540__fzgx_owner + 0x0))
#endif
u8 fn_8_6C90__fzgx_pool_lbl_8_bss_3D0_gap_541;
u16 fn_8_6C90__fzgx_pool_lbl_8_bss_3D0_gap_541_fill_542;
#ifdef __MWERKS__
u32 fn_8_6C90__lbl_8_bss_544[3];
#else
FZGX_OWNER(lbl_8_bss_544);
#define fn_8_6C90__lbl_8_bss_544 (*(u32 (*)[3])(lbl_8_bss_544__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_6C90__fzgx_obj_lbl_8_bss_550;
#else
/* only an unused layout primer takes its address: the offset is the PowerPC one, not a host member */
FZGX_OWNER(lbl_8_bss_550);
#define fn_8_6C90__fzgx_obj_lbl_8_bss_550 (*(u32 *)(lbl_8_bss_550__fzgx_owner + 0x0))
#endif

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_8_6C90__fzgx_obj_lbl_8_bss_3D0;
    s = *(u8 *)&fn_8_6C90__fzgx_pool_lbl_8_bss_3D0_fill_3D4;
    s = fn_8_6C90__lbl_8_bss_540;
    s = *(u8 *)&fn_8_6C90__fzgx_pool_lbl_8_bss_3D0_gap_541;
    s = *(u8 *)&fn_8_6C90__fzgx_pool_lbl_8_bss_3D0_gap_541_fill_542;
    s = *(u8 *)&fn_8_6C90__lbl_8_bss_544;
    s = *(u8 *)&fn_8_6C90__fzgx_obj_lbl_8_bss_550;
}
#pragma section code_type ".text"

void fn_8_6C90(void) {
    s32 n;
    f64 sq;
    f32 t;
    f32 k;
    u32 p;
    union {
        u32 w;
        u8 b[4];
    } u;

    if ((s32)lbl_8_bss_3CC == (s32)fn_8_6C90__fzgx_obj_lbl_8_bss_3D0 - 0x1e) {
        fn_1_A2D84(0xA9120E00);
    }
    if ((s32)lbl_8_bss_3CC < PD(0x00)) {
        t = (PD(0x10) - (f32)(s32)lbl_8_bss_3CC / PD(0x00));
        n = (PF(0x08) + (PF(0x0C) * t));
    } else if ((s32)lbl_8_bss_3CC > (s32)fn_8_6C90__fzgx_obj_lbl_8_bss_3D0 - PD(0x00)) {
        t = (PD(0x10) - (f32)(s32)(fn_8_6C90__fzgx_obj_lbl_8_bss_3D0 - lbl_8_bss_3CC) / PD(0x00));
        n = (PF(0x08) - (PF(0x0C) * t));
    } else {
        t = PF(0x34);
        n = 320;
    }
    sq = (PF(0x38) - t) * (PF(0x38) - t);
    fn_1_49410();
    fn_1_495B0(0x8000u << 16);
    fn_1_49590(PF(0x3C));
    fn_1_495C8(9);
    fn_1_496FC(n, PF(0x18));
    fn_1_4954C(PF(0x40));
    if ((lbl_801A66B4) == 5) {
        k = PF(0x38);
        fn_1_4955C(k, k);
    } else {
        k = PF(0x24);
        fn_1_4955C(k, k);
    }
    fn_1_495A0(sq);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(PF(0x44));
    fn_1_4AE0C(((const char **)lbl_8_data_81BC)[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(((const char **)lbl_8_data_81F0)[lbl_801A66B4]);
    u.w = fn_8_6C90_fzgx_pool_table2[0];
    u.b[3] = (PF(0x48) * (f32)sq);
    p = u.w;
    fn_1_4D0D4(&p, PF(0x20));
}
#undef PF
#undef PD
#undef PU
/* fzgx:end fn_8_6C90 */

/* fzgx:begin fn_8_6F1C */

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_6F1C_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_6F1C_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_6F1C_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_6F1C_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_6F1C_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_6F1C_fzgx_pool_table4[1] = {TITLE_COLOR_BYTES(0xFFFFFF00)};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_6F1C_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_6F1C_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

struct fn_8_6F1C_lbl_8_rodata_160 {
    f64 unk_0;
    f32 unk_8;
    f32 unk_C;
    f64 unk_10;
    f32 unk_18;
    u8 pad_1C[0x4];
    f32 unk_20;
    f32 unk_24;
    f64 unk_28;
    u8 pad_30[0x4];
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    u32 unk_4C;
};













void fn_8_6F1C(void) {
    struct fn_8_6F1C_lbl_8_rodata_160 *p;
    u32 buf_C;
    u32 buf_8;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f31;
    s32 var_r30;
    s32 count;

    p = &(*(struct fn_8_6F1C_lbl_8_rodata_160 *)&lbl_8_rodata_160);
    if ((*(s32 *)&lbl_8_bss_3CC) == (*(s32 (*)[92])&lbl_8_bss_3D0)[0] - 1) {
        fn_1_A2D84(0xA9120D00U);
    }
    count = lbl_8_bss_3CC;
    if (count < (15.0)) {
        temp_f2 = ((1.0) - (f32)count / (15.0));
        temp_f0 = (640.0f) * temp_f2;
        var_r30 = ((320.0f) + temp_f0);
    } else if (count > (*(s32 (*)[92])&lbl_8_bss_3D0)[0] - (15.0)) {
        temp_f2 = ((1.0) - (f32)((*(s32 (*)[92])&lbl_8_bss_3D0)[0] - count) / (15.0));
        temp_f0 = (640.0f) * temp_f2;
        var_r30 = ((320.0f) - temp_f0);
    } else {
        temp_f2 = (0.0f);
        var_r30 = 0x140;
    }
    temp_f0 = (1.0f) - temp_f2;
    temp_f31 = temp_f0 * temp_f0;
    fn_1_49410();
    fn_1_495B0(0x80000000U);
    fn_1_49590((0.5f));
    fn_1_495C8(9);
    fn_1_496FC(var_r30, (150.0f));
    fn_1_4954C((0.0900000036f));
    if (lbl_801A66B4 == 5) {
        fn_1_4955C((1.0f), (1.0f));
    } else {
        fn_1_4955C((0.833333313f), (0.833333313f));
    }
    fn_1_495A0(temp_f31);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748((5.0f));
    fn_1_4AE0C((const char *)(*(uptr (*)[6])&lbl_8_data_8224)[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C((const char *)(*(uptr (*)[6])&lbl_8_data_8258)[lbl_801A66B4]);
    buf_8 = fn_8_6F1C_fzgx_pool_table4[0];
    *(u8 *)((u8 *)&buf_8 + 3) = (u8)((255.0f) * temp_f31);
    buf_C = buf_8;
    fn_1_4D0D4(&buf_C, (20.0f));
}
/* fzgx:end fn_8_6F1C */

/* fzgx:begin fn_8_71A8 */

typedef struct {
    u8 r, g, b, a;
} Color8_71A8;
#ifdef __MWERKS__
extern u8 fn_8_8C48__fzgx_offset_0[];
extern u8 fn_8_8C80__fzgx_offset_0[];
extern u8 fn_8_8E00__fzgx_offset_0[];
extern u8 fn_8_988C__fzgx_offset_0[];
extern u8 fn_8_9B04__fzgx_offset_0[];
extern u8 fn_8_9B40__fzgx_offset_0[];
extern u8 lbl_8_data_7E50__fzgx_offset_0[];
extern u8 lbl_8_data_7E54__fzgx_offset_0[];
extern u8 lbl_8_data_7E60__fzgx_offset_0[];
extern u8 lbl_8_data_7E6C__fzgx_offset_0[];
extern u8 lbl_8_data_7E78__fzgx_offset_0[];
extern u8 lbl_8_data_7E84__fzgx_offset_0[];
extern u8 lbl_8_data_7E8C__fzgx_offset_0[];
extern u8 lbl_8_data_7E94__fzgx_offset_0[];
extern u8 lbl_8_data_7E9C__fzgx_offset_0[];
extern u8 lbl_8_data_7EA4__fzgx_offset_0[];
extern u8 lbl_8_data_7EB0__fzgx_offset_0[];
extern u8 lbl_8_data_7EC0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED8__fzgx_offset_0[];
extern u8 lbl_8_data_7EE0__fzgx_offset_0[];
extern u8 lbl_8_data_7EEC__fzgx_offset_0[];
extern u8 lbl_8_data_7EF8__fzgx_offset_0[];
extern u8 lbl_8_data_7F08__fzgx_offset_0[];
extern u8 lbl_8_data_7F10__fzgx_offset_0[];
extern u8 lbl_8_data_7F1C__fzgx_offset_0[];
extern u8 lbl_8_data_7F28__fzgx_offset_0[];
extern u8 lbl_8_data_7F38__fzgx_offset_0[];
extern u8 lbl_8_data_7F40__fzgx_offset_0[];
extern u8 lbl_8_data_7F4C__fzgx_offset_0[];
extern u8 lbl_8_data_7F58__fzgx_offset_0[];
extern u8 lbl_8_data_7F68__fzgx_offset_0[];
extern u8 lbl_8_data_7F70__fzgx_offset_0[];
extern u8 lbl_8_data_7F7C__fzgx_offset_0[];
extern u8 lbl_8_data_7F84__fzgx_offset_0[];
extern u8 lbl_8_data_7F90__fzgx_offset_0[];
extern u8 lbl_8_data_7FA0__fzgx_offset_0[];
extern u8 lbl_8_data_7FAC__fzgx_offset_0[];
extern u8 lbl_8_data_7FB8__fzgx_offset_0[];
extern u8 lbl_8_data_7FC0__fzgx_offset_0[];
extern u8 lbl_8_data_7FD4__fzgx_offset_0[];
extern u8 lbl_8_data_7FE4__fzgx_offset_0[];
extern u8 lbl_8_data_7FF4__fzgx_offset_0[];
extern u8 lbl_8_data_8000__fzgx_offset_0[];
extern u8 lbl_8_data_800C__fzgx_offset_0[];
extern u8 lbl_8_data_801C__fzgx_offset_0[];
extern u8 lbl_8_data_8024__fzgx_offset_0[];
extern u8 lbl_8_data_8030__fzgx_offset_0[];
extern u8 lbl_8_data_8038__fzgx_offset_0[];
extern u8 lbl_8_data_8040__fzgx_offset_0[];
extern u8 lbl_8_data_8048__fzgx_offset_0[];
extern u8 lbl_8_data_8104__fzgx_offset_0[];
extern u8 lbl_8_data_8110__fzgx_offset_0[];
extern u8 lbl_8_data_8118__fzgx_offset_0[];
extern u8 lbl_8_data_8124__fzgx_offset_0[];
extern u8 lbl_8_data_812C__fzgx_offset_0[];
extern u8 lbl_8_data_8138__fzgx_offset_0[];
extern u8 lbl_8_data_8140__fzgx_offset_0[];
extern u8 lbl_8_data_8148__fzgx_offset_0[];
extern u8 lbl_8_data_816C__fzgx_offset_0[];
extern u8 lbl_8_data_8174__fzgx_offset_0[];
extern u8 lbl_8_data_819C__fzgx_offset_0[];
extern u8 lbl_8_data_81AC__fzgx_offset_0[];
extern u8 lbl_8_data_81B0__fzgx_offset_0[];
extern u8 lbl_8_data_81D4__fzgx_offset_0[];
extern u8 lbl_8_data_81E0__fzgx_offset_0[];
extern u8 lbl_8_data_8208__fzgx_offset_0[];
extern u8 lbl_8_data_8214__fzgx_offset_0[];
extern u8 lbl_8_data_823C__fzgx_offset_0[];
extern u8 lbl_8_data_8248__fzgx_offset_0[];
extern u8 lbl_8_data_8270__fzgx_offset_0[];
extern u8 lbl_8_data_827C__fzgx_offset_0[];
extern u8 lbl_8_data_82A4__fzgx_offset_0[];
extern u8 lbl_8_data_82C0__fzgx_offset_0[];
extern u8 lbl_8_data_82FC__fzgx_offset_0[];
extern u8 lbl_8_data_8328__fzgx_offset_0[];
#else
FZGX_OWNER(fn_8_8C48);
FZGX_OWNER(fn_8_8C80);
FZGX_OWNER(fn_8_8E00);
FZGX_OWNER(fn_8_988C);
FZGX_OWNER(fn_8_9B04);
FZGX_OWNER(fn_8_9B40);
FZGX_OWNER(lbl_8_data_7E50);
FZGX_OWNER(lbl_8_data_7E54);
FZGX_OWNER(lbl_8_data_7E60);
FZGX_OWNER(lbl_8_data_7E6C);
FZGX_OWNER(lbl_8_data_7E78);
FZGX_OWNER(lbl_8_data_7E84);
FZGX_OWNER(lbl_8_data_7E8C);
FZGX_OWNER(lbl_8_data_7E94);
FZGX_OWNER(lbl_8_data_7E9C);
FZGX_OWNER(lbl_8_data_7EA4);
FZGX_OWNER(lbl_8_data_7EB0);
FZGX_OWNER(lbl_8_data_7EC0);
FZGX_OWNER(lbl_8_data_7ED0);
FZGX_OWNER(lbl_8_data_7ED8);
FZGX_OWNER(lbl_8_data_7EE0);
FZGX_OWNER(lbl_8_data_7EEC);
FZGX_OWNER(lbl_8_data_7EF8);
FZGX_OWNER(lbl_8_data_7F08);
FZGX_OWNER(lbl_8_data_7F10);
FZGX_OWNER(lbl_8_data_7F1C);
FZGX_OWNER(lbl_8_data_7F28);
FZGX_OWNER(lbl_8_data_7F38);
FZGX_OWNER(lbl_8_data_7F40);
FZGX_OWNER(lbl_8_data_7F4C);
FZGX_OWNER(lbl_8_data_7F58);
FZGX_OWNER(lbl_8_data_7F68);
FZGX_OWNER(lbl_8_data_7F70);
FZGX_OWNER(lbl_8_data_7F7C);
FZGX_OWNER(lbl_8_data_7F84);
FZGX_OWNER(lbl_8_data_7F90);
FZGX_OWNER(lbl_8_data_7FA0);
FZGX_OWNER(lbl_8_data_7FAC);
FZGX_OWNER(lbl_8_data_7FB8);
FZGX_OWNER(lbl_8_data_7FC0);
FZGX_OWNER(lbl_8_data_7FD4);
FZGX_OWNER(lbl_8_data_7FE4);
FZGX_OWNER(lbl_8_data_7FF4);
FZGX_OWNER(lbl_8_data_8000);
FZGX_OWNER(lbl_8_data_800C);
FZGX_OWNER(lbl_8_data_801C);
FZGX_OWNER(lbl_8_data_8024);
FZGX_OWNER(lbl_8_data_8030);
FZGX_OWNER(lbl_8_data_8038);
FZGX_OWNER(lbl_8_data_8040);
FZGX_OWNER(lbl_8_data_8048);
FZGX_OWNER(lbl_8_data_8104);
FZGX_OWNER(lbl_8_data_8110);
FZGX_OWNER(lbl_8_data_8118);
FZGX_OWNER(lbl_8_data_8124);
FZGX_OWNER(lbl_8_data_812C);
FZGX_OWNER(lbl_8_data_8138);
FZGX_OWNER(lbl_8_data_8140);
FZGX_OWNER(lbl_8_data_8148);
FZGX_OWNER(lbl_8_data_816C);
FZGX_OWNER(lbl_8_data_8174);
FZGX_OWNER(lbl_8_data_819C);
FZGX_OWNER(lbl_8_data_81AC);
FZGX_OWNER(lbl_8_data_81B0);
FZGX_OWNER(lbl_8_data_81D4);
FZGX_OWNER(lbl_8_data_81E0);
FZGX_OWNER(lbl_8_data_8208);
FZGX_OWNER(lbl_8_data_8214);
FZGX_OWNER(lbl_8_data_823C);
FZGX_OWNER(lbl_8_data_8248);
FZGX_OWNER(lbl_8_data_8270);
FZGX_OWNER(lbl_8_data_827C);
FZGX_OWNER(lbl_8_data_82A4);
FZGX_OWNER(lbl_8_data_82C0);
FZGX_OWNER(lbl_8_data_82FC);
FZGX_OWNER(lbl_8_data_8328);
#define fn_8_8C48__fzgx_offset_0 ((u8 *)(fn_8_8C48__fzgx_owner + 0x0))
#define fn_8_8C80__fzgx_offset_0 ((u8 *)(fn_8_8C80__fzgx_owner + 0x0))
#define fn_8_8E00__fzgx_offset_0 ((u8 *)(fn_8_8E00__fzgx_owner + 0x0))
#define fn_8_988C__fzgx_offset_0 ((u8 *)(fn_8_988C__fzgx_owner + 0x0))
#define fn_8_9B04__fzgx_offset_0 ((u8 *)(fn_8_9B04__fzgx_owner + 0x0))
#define fn_8_9B40__fzgx_offset_0 ((u8 *)(fn_8_9B40__fzgx_owner + 0x0))
#define lbl_8_data_7E50__fzgx_offset_0 ((u8 *)(lbl_8_data_7E50__fzgx_owner + 0x0))
#define lbl_8_data_7E54__fzgx_offset_0 ((u8 *)(lbl_8_data_7E54__fzgx_owner + 0x0))
#define lbl_8_data_7E60__fzgx_offset_0 ((u8 *)(lbl_8_data_7E60__fzgx_owner + 0x0))
#define lbl_8_data_7E6C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E6C__fzgx_owner + 0x0))
#define lbl_8_data_7E78__fzgx_offset_0 ((u8 *)(lbl_8_data_7E78__fzgx_owner + 0x0))
#define lbl_8_data_7E84__fzgx_offset_0 ((u8 *)(lbl_8_data_7E84__fzgx_owner + 0x0))
#define lbl_8_data_7E8C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E8C__fzgx_owner + 0x0))
#define lbl_8_data_7E94__fzgx_offset_0 ((u8 *)(lbl_8_data_7E94__fzgx_owner + 0x0))
#define lbl_8_data_7E9C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E9C__fzgx_owner + 0x0))
#define lbl_8_data_7EA4__fzgx_offset_0 ((u8 *)(lbl_8_data_7EA4__fzgx_owner + 0x0))
#define lbl_8_data_7EB0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EB0__fzgx_owner + 0x0))
#define lbl_8_data_7EC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EC0__fzgx_owner + 0x0))
#define lbl_8_data_7ED0__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED0__fzgx_owner + 0x0))
#define lbl_8_data_7ED8__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED8__fzgx_owner + 0x0))
#define lbl_8_data_7EE0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EE0__fzgx_owner + 0x0))
#define lbl_8_data_7EEC__fzgx_offset_0 ((u8 *)(lbl_8_data_7EEC__fzgx_owner + 0x0))
#define lbl_8_data_7EF8__fzgx_offset_0 ((u8 *)(lbl_8_data_7EF8__fzgx_owner + 0x0))
#define lbl_8_data_7F08__fzgx_offset_0 ((u8 *)(lbl_8_data_7F08__fzgx_owner + 0x0))
#define lbl_8_data_7F10__fzgx_offset_0 ((u8 *)(lbl_8_data_7F10__fzgx_owner + 0x0))
#define lbl_8_data_7F1C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F1C__fzgx_owner + 0x0))
#define lbl_8_data_7F28__fzgx_offset_0 ((u8 *)(lbl_8_data_7F28__fzgx_owner + 0x0))
#define lbl_8_data_7F38__fzgx_offset_0 ((u8 *)(lbl_8_data_7F38__fzgx_owner + 0x0))
#define lbl_8_data_7F40__fzgx_offset_0 ((u8 *)(lbl_8_data_7F40__fzgx_owner + 0x0))
#define lbl_8_data_7F4C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F4C__fzgx_owner + 0x0))
#define lbl_8_data_7F58__fzgx_offset_0 ((u8 *)(lbl_8_data_7F58__fzgx_owner + 0x0))
#define lbl_8_data_7F68__fzgx_offset_0 ((u8 *)(lbl_8_data_7F68__fzgx_owner + 0x0))
#define lbl_8_data_7F70__fzgx_offset_0 ((u8 *)(lbl_8_data_7F70__fzgx_owner + 0x0))
#define lbl_8_data_7F7C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F7C__fzgx_owner + 0x0))
#define lbl_8_data_7F84__fzgx_offset_0 ((u8 *)(lbl_8_data_7F84__fzgx_owner + 0x0))
#define lbl_8_data_7F90__fzgx_offset_0 ((u8 *)(lbl_8_data_7F90__fzgx_owner + 0x0))
#define lbl_8_data_7FA0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FA0__fzgx_owner + 0x0))
#define lbl_8_data_7FAC__fzgx_offset_0 ((u8 *)(lbl_8_data_7FAC__fzgx_owner + 0x0))
#define lbl_8_data_7FB8__fzgx_offset_0 ((u8 *)(lbl_8_data_7FB8__fzgx_owner + 0x0))
#define lbl_8_data_7FC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FC0__fzgx_owner + 0x0))
#define lbl_8_data_7FD4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FD4__fzgx_owner + 0x0))
#define lbl_8_data_7FE4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FE4__fzgx_owner + 0x0))
#define lbl_8_data_7FF4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FF4__fzgx_owner + 0x0))
#define lbl_8_data_8000__fzgx_offset_0 ((u8 *)(lbl_8_data_8000__fzgx_owner + 0x0))
#define lbl_8_data_800C__fzgx_offset_0 ((u8 *)(lbl_8_data_800C__fzgx_owner + 0x0))
#define lbl_8_data_801C__fzgx_offset_0 ((u8 *)(lbl_8_data_801C__fzgx_owner + 0x0))
#define lbl_8_data_8024__fzgx_offset_0 ((u8 *)(lbl_8_data_8024__fzgx_owner + 0x0))
#define lbl_8_data_8030__fzgx_offset_0 ((u8 *)(lbl_8_data_8030__fzgx_owner + 0x0))
#define lbl_8_data_8038__fzgx_offset_0 ((u8 *)(lbl_8_data_8038__fzgx_owner + 0x0))
#define lbl_8_data_8040__fzgx_offset_0 ((u8 *)(lbl_8_data_8040__fzgx_owner + 0x0))
#define lbl_8_data_8048__fzgx_offset_0 ((u8 *)(lbl_8_data_8048__fzgx_owner + 0x0))
#define lbl_8_data_8104__fzgx_offset_0 ((u8 *)(lbl_8_data_8104__fzgx_owner + 0x0))
#define lbl_8_data_8110__fzgx_offset_0 ((u8 *)(lbl_8_data_8110__fzgx_owner + 0x0))
#define lbl_8_data_8118__fzgx_offset_0 ((u8 *)(lbl_8_data_8118__fzgx_owner + 0x0))
#define lbl_8_data_8124__fzgx_offset_0 ((u8 *)(lbl_8_data_8124__fzgx_owner + 0x0))
#define lbl_8_data_812C__fzgx_offset_0 ((u8 *)(lbl_8_data_812C__fzgx_owner + 0x0))
#define lbl_8_data_8138__fzgx_offset_0 ((u8 *)(lbl_8_data_8138__fzgx_owner + 0x0))
#define lbl_8_data_8140__fzgx_offset_0 ((u8 *)(lbl_8_data_8140__fzgx_owner + 0x0))
#define lbl_8_data_8148__fzgx_offset_0 ((u8 *)(lbl_8_data_8148__fzgx_owner + 0x0))
#define lbl_8_data_816C__fzgx_offset_0 ((u8 *)(lbl_8_data_816C__fzgx_owner + 0x0))
#define lbl_8_data_8174__fzgx_offset_0 ((u8 *)(lbl_8_data_8174__fzgx_owner + 0x0))
#define lbl_8_data_819C__fzgx_offset_0 ((u8 *)(lbl_8_data_819C__fzgx_owner + 0x0))
#define lbl_8_data_81AC__fzgx_offset_0 ((u8 *)(lbl_8_data_81AC__fzgx_owner + 0x0))
#define lbl_8_data_81B0__fzgx_offset_0 ((u8 *)(lbl_8_data_81B0__fzgx_owner + 0x0))
#define lbl_8_data_81D4__fzgx_offset_0 ((u8 *)(lbl_8_data_81D4__fzgx_owner + 0x0))
#define lbl_8_data_81E0__fzgx_offset_0 ((u8 *)(lbl_8_data_81E0__fzgx_owner + 0x0))
#define lbl_8_data_8208__fzgx_offset_0 ((u8 *)(lbl_8_data_8208__fzgx_owner + 0x0))
#define lbl_8_data_8214__fzgx_offset_0 ((u8 *)(lbl_8_data_8214__fzgx_owner + 0x0))
#define lbl_8_data_823C__fzgx_offset_0 ((u8 *)(lbl_8_data_823C__fzgx_owner + 0x0))
#define lbl_8_data_8248__fzgx_offset_0 ((u8 *)(lbl_8_data_8248__fzgx_owner + 0x0))
#define lbl_8_data_8270__fzgx_offset_0 ((u8 *)(lbl_8_data_8270__fzgx_owner + 0x0))
#define lbl_8_data_827C__fzgx_offset_0 ((u8 *)(lbl_8_data_827C__fzgx_owner + 0x0))
#define lbl_8_data_82A4__fzgx_offset_0 ((u8 *)(lbl_8_data_82A4__fzgx_owner + 0x0))
#define lbl_8_data_82C0__fzgx_offset_0 ((u8 *)(lbl_8_data_82C0__fzgx_owner + 0x0))
#define lbl_8_data_82FC__fzgx_offset_0 ((u8 *)(lbl_8_data_82FC__fzgx_owner + 0x0))
#define lbl_8_data_8328__fzgx_offset_0 ((u8 *)(lbl_8_data_8328__fzgx_owner + 0x0))
#endif
static struct { u32 w_0[128]; void *p_200[45]; u32 w_2B4[18]; void *p_2FC[8]; u32 w_31C[4]; void *p_32C[8]; u32 w_34C[8]; void *p_36C[6]; u32 w_384[7]; void *p_3A0[6]; u32 w_3B8[7]; void *p_3D4[6]; u32 w_3EC[7]; void *p_408[6]; u32 w_420[7]; } fn_8_71A8_fzgx_pool_data_lbl_8_data_7E50 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        0x4E4F4E00, 0x4D415354, 0x45522052, 0x45435600, 0x4D415354, 0x45522053, 0x454E4400, 0x534C4156,
        0x45205345, 0x4E440000, 0x534C4156, 0x45205245, 0x43560000, 0x494E4954, 0x0, 0x54455354,
        0x0, 0x54455354, 0x454E4400, 0x53455455, 0x50000000, 0x53455455, 0x505F444F, 0x4E450000,
        0x53455455, 0x505F434F, 0x554E5445, 0x52000000, 0x53455455, 0x505F434E, 0x545F444F, 0x4E450000,
        0x554E4C49, 0x4E4B0000, 0x434F494E, 0x0, 0x454E5452, 0x595F5741, 0x49540000, 0x4348414C,
        0x4C454E47, 0x45520000, 0x4348414C, 0x4C454E47, 0x45525F4F, 0x4B000000, 0x454E5452, 0x59000000,
        0x454E5452, 0x595F4F4B, 0x0, 0x53494E47, 0x4C454348, 0x45434B00, 0x53494E47, 0x4C454348,
        0x45434B5F, 0x4F4B0000, 0x434F5552, 0x53450000, 0x434F5552, 0x53455F4F, 0x4B000000, 0x434F5552,
        0x53455F44, 0x41544100, 0x434F5552, 0x53455F44, 0x4154415F, 0x4F4B0000, 0x4D414348, 0x494E4500,
        0x4D414348, 0x494E455F, 0x4F4B0000, 0x434F4E46, 0x49470000, 0x434F4E46, 0x49475F4F, 0x4B000000,
        0x434F554E, 0x54455241, 0x444A5553, 0x54000000, 0x4C494E4B, 0x57414954, 0x0, 0x4C494E4B,
        0x57414954, 0x4F4B0000, 0x4C494E4B, 0x53454C00, 0x4C494E4B, 0x44454C49, 0x56455259, 0x53544152,
        0x54000000, 0x4C494E4B, 0x44454C49, 0x56455259, 0x0, 0x4C494E4B, 0x44454C49, 0x56455259,
        0x4F4B0000, 0x4C494E4B, 0x53454C4F, 0x4B000000, 0x434F5552, 0x53455649, 0x45570000, 0x434F5552,
        0x53455649, 0x45575F4F, 0x4B000000, 0x4C494E4B, 0x52455100, 0x4C494E4B, 0x5354414E, 0x44425900,
        0x4C494E4B, 0x4F4B0000, 0x4C494E4B, 0x0, 0x50415553, 0x45000000, 0x4552524F, 0x52000000
    },
    {
        lbl_8_data_7E50__fzgx_offset_0, lbl_8_data_7E54__fzgx_offset_0, lbl_8_data_7E60__fzgx_offset_0, lbl_8_data_7E6C__fzgx_offset_0, lbl_8_data_7E78__fzgx_offset_0, lbl_8_data_7E84__fzgx_offset_0, lbl_8_data_7E8C__fzgx_offset_0, lbl_8_data_7E94__fzgx_offset_0,
        lbl_8_data_7E9C__fzgx_offset_0, lbl_8_data_7EA4__fzgx_offset_0, lbl_8_data_7EB0__fzgx_offset_0, lbl_8_data_7EC0__fzgx_offset_0, lbl_8_data_7ED0__fzgx_offset_0, lbl_8_data_7ED8__fzgx_offset_0, lbl_8_data_7EE0__fzgx_offset_0, lbl_8_data_7EEC__fzgx_offset_0,
        lbl_8_data_7EF8__fzgx_offset_0, lbl_8_data_7F08__fzgx_offset_0, lbl_8_data_7F10__fzgx_offset_0, lbl_8_data_7F1C__fzgx_offset_0, lbl_8_data_7F28__fzgx_offset_0, lbl_8_data_7F38__fzgx_offset_0, lbl_8_data_7F40__fzgx_offset_0, lbl_8_data_7F4C__fzgx_offset_0,
        lbl_8_data_7F58__fzgx_offset_0, lbl_8_data_7F68__fzgx_offset_0, lbl_8_data_7F70__fzgx_offset_0, lbl_8_data_7F7C__fzgx_offset_0, lbl_8_data_7F84__fzgx_offset_0, lbl_8_data_7F90__fzgx_offset_0, lbl_8_data_7FA0__fzgx_offset_0, lbl_8_data_7FAC__fzgx_offset_0,
        lbl_8_data_7FB8__fzgx_offset_0, lbl_8_data_7FC0__fzgx_offset_0, lbl_8_data_7FD4__fzgx_offset_0, lbl_8_data_7FE4__fzgx_offset_0, lbl_8_data_7FF4__fzgx_offset_0, lbl_8_data_8000__fzgx_offset_0, lbl_8_data_800C__fzgx_offset_0, lbl_8_data_801C__fzgx_offset_0,
        lbl_8_data_8024__fzgx_offset_0, lbl_8_data_8030__fzgx_offset_0, lbl_8_data_8038__fzgx_offset_0, lbl_8_data_8040__fzgx_offset_0, lbl_8_data_8048__fzgx_offset_0
    },
    {
        0x4F564552, 0x54414B45, 0x0, 0x4A554D50, 0x0, 0x454E454D, 0x59484954, 0x0,
        0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C,
        0x0, 0x4C415000
    },
    {
        lbl_8_data_8104__fzgx_offset_0, lbl_8_data_8110__fzgx_offset_0, lbl_8_data_8118__fzgx_offset_0, lbl_8_data_8124__fzgx_offset_0, lbl_8_data_812C__fzgx_offset_0, lbl_8_data_8138__fzgx_offset_0, lbl_8_data_8140__fzgx_offset_0, lbl_8_data_8148__fzgx_offset_0
    },
    {
        0x6D656E75, 0x0, 0x77617463, 0x68000000
    },
    {
        lbl_8_data_816C__fzgx_offset_0, fn_8_988C__fzgx_offset_0, fn_8_9B04__fzgx_offset_0, fn_8_9B40__fzgx_offset_0, lbl_8_data_8174__fzgx_offset_0, fn_8_8C48__fzgx_offset_0, fn_8_8E00__fzgx_offset_0, fn_8_8C80__fzgx_offset_0
    },
    {
        0x41434345, 0x4C455241, 0x544F520A, 0x0, 0x0, 0x8341834E, 0x835A838B, 0xA000000
    },
    {
        lbl_8_data_819C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81B0__fzgx_offset_0
    },
    {
        0x73706565, 0x64207570, 0x2E0A0000, 0x89C191AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_81D4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81E0__fzgx_offset_0
    },
    {
        0x41495220, 0x4252414B, 0x450A0000, 0x83478341, 0x8375838C, 0x815B834C, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_8208__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8214__fzgx_offset_0
    },
    {
        0x736C6F77, 0x20646F77, 0x6E2E0A00, 0x8CB891AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_823C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8248__fzgx_offset_0
    },
    {
        0x53544545, 0x52494E47, 0xA000000, 0x83588365, 0x8341838A, 0x8393834F, 0xA000000
    }
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_43C = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_8270__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_827C__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_827C holds the same pointers */
#define fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_43C (*(struct { void *p_0[6]; } *)&lbl_8_data_827C.at_10)
#endif
static u32 fn_8_71A8__fzgx_pool_data_lbl_8_data_82A4[16] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x436F6E74, 0x726F6C20, 0x796F7572, 0x206D6163, 0x68696E65, 0x20776974, 0x680A0000, 0x83588365,
    0x8341838A, 0x8393834F, 0x82C68341, 0x834E835A, 0x838B82C5, 0x837D8356, 0x839382F0, 0xA000000
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_494 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_82A4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_82C0__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_82C0 holds the same pointers */
#define fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_494 (*(struct { void *p_0[6]; } *)&lbl_8_data_82C0.at_24)
#endif
static u32 fn_8_71A8__fzgx_pool_data_lbl_8_data_82FC[18] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x74686520, 0x73746565, 0x72696E67, 0x20776865, 0x656C2061, 0x6E642074, 0x68652061, 0x6363656C,
    0x65726174, 0x6F722E0A, 0x0, 0x83528393, 0x8367838D, 0x815B838B, 0x82B582C4, 0x82AD82BE,  /* fzgx-allow: A1 retail data bytes */
    0x82B382A2, 0x81420A00  /* fzgx-allow: A1 retail data bytes */
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_4F4 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_82FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8328__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_8328 holds the same pointers */
#define fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_4F4 (*(struct { void *p_0[6]; } *)&lbl_8_data_8328.at_1C)
#endif
#pragma section code_type ".fzgxpool"
static void fn_8_71A8_fzgx_data_layout_lbl_8_data_7E50(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)&fn_8_71A8_fzgx_pool_data_lbl_8_data_7E50;
    s = *(u8 *)&fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_43C;
    s = *(u8 *)fn_8_71A8__fzgx_pool_data_lbl_8_data_82A4;
    s = *(u8 *)&fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_494;
    s = *(u8 *)fn_8_71A8__fzgx_pool_data_lbl_8_data_82FC;
    s = *(u8 *)&fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_4F4;
}
#pragma section code_type ".text"



/* Pool primers: fix the TU literal pool's first-use order (dropped at integration). */
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_71A8_fzgx_pool_primer1(f64 *d, f32 *f)
{
    d[0] = 15.0;
    f[0] = 320.0f;
    f[1] = 640.0f;
    d[1] = 1.0;
    f[2] = 150.0f;
    f[3] = 0.1f;
    f[4] = 20.0f;
    f[5] = 0.8333333f;
}

__declspec(section ".fzgxpool") void fn_8_71A8_fzgx_pool_primer2(f32 *f, s32 i)
{
    f[0] = i;
}

__declspec(section ".fzgxpool") void fn_8_71A8_fzgx_pool_primer3(Color8_71A8 *out)
{
    Color8_71A8 c = { 0xFF, 0xFF, 0xFF, 0x00 };
    *out = c;
}

__declspec(section ".fzgxpool") void fzgx_pool_primer4(f32 *f)
{
    f[0] = 0.0f;
    f[1] = 1.0f;
    f[2] = 0.5f;
    f[3] = 0.09f;
    f[4] = 5.0f;
    f[5] = 255.0f;
}

__declspec(section ".fzgxpool") void fn_8_71A8_fzgx_pool_primer5(Color8_71A8 *out)
{
    Color8_71A8 c = { 0xFF, 0xFF, 0xFF, 0x00 };
    *out = c;
}

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s32 fn_8_71A8__fzgx_obj_lbl_8_bss_3D0;
#else
#define fn_8_71A8__fzgx_obj_lbl_8_bss_3D0 (*(s32 *)((u8 *)&lbl_8_bss_3D0 + 0x0))
#endif
u32 fn_8_71A8__fzgx_pool_lbl_8_bss_3D0_fill_3D4[91];
#ifdef __MWERKS__
u8 fn_8_71A8__lbl_8_bss_540;
#else
FZGX_OWNER(lbl_8_bss_540);
#define fn_8_71A8__lbl_8_bss_540 (*(u8 *)(lbl_8_bss_540__fzgx_owner + 0x0))
#endif
u8 fn_8_71A8__fzgx_pool_lbl_8_bss_3D0_gap_541;
u16 fn_8_71A8__fzgx_pool_lbl_8_bss_3D0_gap_541_fill_542;
#ifdef __MWERKS__
u32 fn_8_71A8__lbl_8_bss_544[3];
#else
FZGX_OWNER(lbl_8_bss_544);
#define fn_8_71A8__lbl_8_bss_544 (*(u32 (*)[3])(lbl_8_bss_544__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_71A8__fzgx_obj_lbl_8_bss_550;
#else
/* only an unused layout primer takes its address: the offset is the PowerPC one, not a host member */
FZGX_OWNER(lbl_8_bss_550);
#define fn_8_71A8__fzgx_obj_lbl_8_bss_550 (*(u32 *)(lbl_8_bss_550__fzgx_owner + 0x0))
#endif

#pragma section code_type ".fzgxpool"
static void fn_8_71A8_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_8_71A8__fzgx_obj_lbl_8_bss_3D0;
    s = *(u8 *)&fn_8_71A8__fzgx_pool_lbl_8_bss_3D0_fill_3D4;
    s = fn_8_71A8__lbl_8_bss_540;
    s = *(u8 *)&fn_8_71A8__fzgx_pool_lbl_8_bss_3D0_gap_541;
    s = *(u8 *)&fn_8_71A8__fzgx_pool_lbl_8_bss_3D0_gap_541_fill_542;
    s = *(u8 *)&fn_8_71A8__lbl_8_bss_544;
    s = *(u8 *)&fn_8_71A8__fzgx_obj_lbl_8_bss_550;
}
#pragma section code_type ".text"

void fn_8_71A8(void)
{
    s32 x;
    f32 t;
    f32 sq;
    s32 cnt;
    s32 end;
    Color8_71A8 c2;

    
    if ((s32)lbl_8_bss_3CC == (s32)fn_8_71A8__fzgx_obj_lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9120A00);
    }
    cnt = lbl_8_bss_3CC;
    if (cnt < 15.0) {
        t = 1.0 - (f32)cnt / 15.0;
        x = 320.0f + (640.0f * t);
    } else {
        end = fn_8_71A8__fzgx_obj_lbl_8_bss_3D0;
        if (cnt > end - 15.0) {
            t = 1.0 - (f32)(end - cnt) / 15.0;
            x = 320.0f - (640.0f * t);
        } else {
            t = 0.0f;
            x = 320;
        }
    }
    sq = (1.0f - t) * (1.0f - t);
    end = fn_8_71A8__fzgx_obj_lbl_8_bss_3D0;
    if (end > cnt && cnt > end - 180) {
        fn_8_CC4C(0x1B7, 0xB1);
    }
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if ((lbl_801A66B4) == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(sq);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C((char *)fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_43C.p_0[*(u32 *)&lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C((char *)fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_494.p_0[*(u32 *)&lbl_801A66B4]);
    fn_1_4AE0C((char *)fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_4F4.p_0[*(u32 *)&lbl_801A66B4]);
    {
        Color8_71A8 c = { 0xFF, 0xFF, 0xFF, 0x00 };
        c.a = 255.0f * sq;
        c2 = c;
        fn_1_4D0D4(&c2, 20.0f);
    }
}
/* fzgx:end fn_8_71A8 */

/* fzgx:begin fn_8_7484 */

typedef struct {
    u8 r, g, b, a;
} Color_8_7484;



/* Primes the TU literal pool in retail order (lbl_8_rodata_160). */

#ifdef __MWERKS__
extern u8 fn_8_8C48__fzgx_offset_0[];
extern u8 fn_8_8C80__fzgx_offset_0[];
extern u8 fn_8_8E00__fzgx_offset_0[];
extern u8 fn_8_988C__fzgx_offset_0[];
extern u8 fn_8_9B04__fzgx_offset_0[];
extern u8 fn_8_9B40__fzgx_offset_0[];
extern u8 lbl_8_data_7E50__fzgx_offset_0[];
extern u8 lbl_8_data_7E54__fzgx_offset_0[];
extern u8 lbl_8_data_7E60__fzgx_offset_0[];
extern u8 lbl_8_data_7E6C__fzgx_offset_0[];
extern u8 lbl_8_data_7E78__fzgx_offset_0[];
extern u8 lbl_8_data_7E84__fzgx_offset_0[];
extern u8 lbl_8_data_7E8C__fzgx_offset_0[];
extern u8 lbl_8_data_7E94__fzgx_offset_0[];
extern u8 lbl_8_data_7E9C__fzgx_offset_0[];
extern u8 lbl_8_data_7EA4__fzgx_offset_0[];
extern u8 lbl_8_data_7EB0__fzgx_offset_0[];
extern u8 lbl_8_data_7EC0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED8__fzgx_offset_0[];
extern u8 lbl_8_data_7EE0__fzgx_offset_0[];
extern u8 lbl_8_data_7EEC__fzgx_offset_0[];
extern u8 lbl_8_data_7EF8__fzgx_offset_0[];
extern u8 lbl_8_data_7F08__fzgx_offset_0[];
extern u8 lbl_8_data_7F10__fzgx_offset_0[];
extern u8 lbl_8_data_7F1C__fzgx_offset_0[];
extern u8 lbl_8_data_7F28__fzgx_offset_0[];
extern u8 lbl_8_data_7F38__fzgx_offset_0[];
extern u8 lbl_8_data_7F40__fzgx_offset_0[];
extern u8 lbl_8_data_7F4C__fzgx_offset_0[];
extern u8 lbl_8_data_7F58__fzgx_offset_0[];
extern u8 lbl_8_data_7F68__fzgx_offset_0[];
extern u8 lbl_8_data_7F70__fzgx_offset_0[];
extern u8 lbl_8_data_7F7C__fzgx_offset_0[];
extern u8 lbl_8_data_7F84__fzgx_offset_0[];
extern u8 lbl_8_data_7F90__fzgx_offset_0[];
extern u8 lbl_8_data_7FA0__fzgx_offset_0[];
extern u8 lbl_8_data_7FAC__fzgx_offset_0[];
extern u8 lbl_8_data_7FB8__fzgx_offset_0[];
extern u8 lbl_8_data_7FC0__fzgx_offset_0[];
extern u8 lbl_8_data_7FD4__fzgx_offset_0[];
extern u8 lbl_8_data_7FE4__fzgx_offset_0[];
extern u8 lbl_8_data_7FF4__fzgx_offset_0[];
extern u8 lbl_8_data_8000__fzgx_offset_0[];
extern u8 lbl_8_data_800C__fzgx_offset_0[];
extern u8 lbl_8_data_801C__fzgx_offset_0[];
extern u8 lbl_8_data_8024__fzgx_offset_0[];
extern u8 lbl_8_data_8030__fzgx_offset_0[];
extern u8 lbl_8_data_8038__fzgx_offset_0[];
extern u8 lbl_8_data_8040__fzgx_offset_0[];
extern u8 lbl_8_data_8048__fzgx_offset_0[];
extern u8 lbl_8_data_8104__fzgx_offset_0[];
extern u8 lbl_8_data_8110__fzgx_offset_0[];
extern u8 lbl_8_data_8118__fzgx_offset_0[];
extern u8 lbl_8_data_8124__fzgx_offset_0[];
extern u8 lbl_8_data_812C__fzgx_offset_0[];
extern u8 lbl_8_data_8138__fzgx_offset_0[];
extern u8 lbl_8_data_8140__fzgx_offset_0[];
extern u8 lbl_8_data_8148__fzgx_offset_0[];
extern u8 lbl_8_data_816C__fzgx_offset_0[];
extern u8 lbl_8_data_8174__fzgx_offset_0[];
extern u8 lbl_8_data_819C__fzgx_offset_0[];
extern u8 lbl_8_data_81AC__fzgx_offset_0[];
extern u8 lbl_8_data_81B0__fzgx_offset_0[];
extern u8 lbl_8_data_81D4__fzgx_offset_0[];
extern u8 lbl_8_data_81E0__fzgx_offset_0[];
extern u8 lbl_8_data_8208__fzgx_offset_0[];
extern u8 lbl_8_data_8214__fzgx_offset_0[];
extern u8 lbl_8_data_823C__fzgx_offset_0[];
extern u8 lbl_8_data_8248__fzgx_offset_0[];
extern u8 lbl_8_data_8270__fzgx_offset_0[];
extern u8 lbl_8_data_827C__fzgx_offset_0[];
extern u8 lbl_8_data_82A4__fzgx_offset_0[];
extern u8 lbl_8_data_82C0__fzgx_offset_0[];
extern u8 lbl_8_data_82FC__fzgx_offset_0[];
extern u8 lbl_8_data_8328__fzgx_offset_0[];
extern u8 lbl_8_data_835C__fzgx_offset_0[];
extern u8 lbl_8_data_8368__fzgx_offset_0[];
extern u8 lbl_8_data_8394__fzgx_offset_0[];
extern u8 lbl_8_data_83B8__fzgx_offset_0[];
extern u8 lbl_8_data_83FC__fzgx_offset_0[];
#else
FZGX_OWNER(fn_8_8C48);
FZGX_OWNER(fn_8_8C80);
FZGX_OWNER(fn_8_8E00);
FZGX_OWNER(fn_8_988C);
FZGX_OWNER(fn_8_9B04);
FZGX_OWNER(fn_8_9B40);
FZGX_OWNER(lbl_8_data_7E50);
FZGX_OWNER(lbl_8_data_7E54);
FZGX_OWNER(lbl_8_data_7E60);
FZGX_OWNER(lbl_8_data_7E6C);
FZGX_OWNER(lbl_8_data_7E78);
FZGX_OWNER(lbl_8_data_7E84);
FZGX_OWNER(lbl_8_data_7E8C);
FZGX_OWNER(lbl_8_data_7E94);
FZGX_OWNER(lbl_8_data_7E9C);
FZGX_OWNER(lbl_8_data_7EA4);
FZGX_OWNER(lbl_8_data_7EB0);
FZGX_OWNER(lbl_8_data_7EC0);
FZGX_OWNER(lbl_8_data_7ED0);
FZGX_OWNER(lbl_8_data_7ED8);
FZGX_OWNER(lbl_8_data_7EE0);
FZGX_OWNER(lbl_8_data_7EEC);
FZGX_OWNER(lbl_8_data_7EF8);
FZGX_OWNER(lbl_8_data_7F08);
FZGX_OWNER(lbl_8_data_7F10);
FZGX_OWNER(lbl_8_data_7F1C);
FZGX_OWNER(lbl_8_data_7F28);
FZGX_OWNER(lbl_8_data_7F38);
FZGX_OWNER(lbl_8_data_7F40);
FZGX_OWNER(lbl_8_data_7F4C);
FZGX_OWNER(lbl_8_data_7F58);
FZGX_OWNER(lbl_8_data_7F68);
FZGX_OWNER(lbl_8_data_7F70);
FZGX_OWNER(lbl_8_data_7F7C);
FZGX_OWNER(lbl_8_data_7F84);
FZGX_OWNER(lbl_8_data_7F90);
FZGX_OWNER(lbl_8_data_7FA0);
FZGX_OWNER(lbl_8_data_7FAC);
FZGX_OWNER(lbl_8_data_7FB8);
FZGX_OWNER(lbl_8_data_7FC0);
FZGX_OWNER(lbl_8_data_7FD4);
FZGX_OWNER(lbl_8_data_7FE4);
FZGX_OWNER(lbl_8_data_7FF4);
FZGX_OWNER(lbl_8_data_8000);
FZGX_OWNER(lbl_8_data_800C);
FZGX_OWNER(lbl_8_data_801C);
FZGX_OWNER(lbl_8_data_8024);
FZGX_OWNER(lbl_8_data_8030);
FZGX_OWNER(lbl_8_data_8038);
FZGX_OWNER(lbl_8_data_8040);
FZGX_OWNER(lbl_8_data_8048);
FZGX_OWNER(lbl_8_data_8104);
FZGX_OWNER(lbl_8_data_8110);
FZGX_OWNER(lbl_8_data_8118);
FZGX_OWNER(lbl_8_data_8124);
FZGX_OWNER(lbl_8_data_812C);
FZGX_OWNER(lbl_8_data_8138);
FZGX_OWNER(lbl_8_data_8140);
FZGX_OWNER(lbl_8_data_8148);
FZGX_OWNER(lbl_8_data_816C);
FZGX_OWNER(lbl_8_data_8174);
FZGX_OWNER(lbl_8_data_819C);
FZGX_OWNER(lbl_8_data_81AC);
FZGX_OWNER(lbl_8_data_81B0);
FZGX_OWNER(lbl_8_data_81D4);
FZGX_OWNER(lbl_8_data_81E0);
FZGX_OWNER(lbl_8_data_8208);
FZGX_OWNER(lbl_8_data_8214);
FZGX_OWNER(lbl_8_data_823C);
FZGX_OWNER(lbl_8_data_8248);
FZGX_OWNER(lbl_8_data_8270);
FZGX_OWNER(lbl_8_data_827C);
FZGX_OWNER(lbl_8_data_82A4);
FZGX_OWNER(lbl_8_data_82C0);
FZGX_OWNER(lbl_8_data_82FC);
FZGX_OWNER(lbl_8_data_8328);
FZGX_OWNER(lbl_8_data_835C);
FZGX_OWNER(lbl_8_data_8368);
FZGX_OWNER(lbl_8_data_8394);
FZGX_OWNER(lbl_8_data_83B8);
FZGX_OWNER(lbl_8_data_83FC);
#define fn_8_8C48__fzgx_offset_0 ((u8 *)(fn_8_8C48__fzgx_owner + 0x0))
#define fn_8_8C80__fzgx_offset_0 ((u8 *)(fn_8_8C80__fzgx_owner + 0x0))
#define fn_8_8E00__fzgx_offset_0 ((u8 *)(fn_8_8E00__fzgx_owner + 0x0))
#define fn_8_988C__fzgx_offset_0 ((u8 *)(fn_8_988C__fzgx_owner + 0x0))
#define fn_8_9B04__fzgx_offset_0 ((u8 *)(fn_8_9B04__fzgx_owner + 0x0))
#define fn_8_9B40__fzgx_offset_0 ((u8 *)(fn_8_9B40__fzgx_owner + 0x0))
#define lbl_8_data_7E50__fzgx_offset_0 ((u8 *)(lbl_8_data_7E50__fzgx_owner + 0x0))
#define lbl_8_data_7E54__fzgx_offset_0 ((u8 *)(lbl_8_data_7E54__fzgx_owner + 0x0))
#define lbl_8_data_7E60__fzgx_offset_0 ((u8 *)(lbl_8_data_7E60__fzgx_owner + 0x0))
#define lbl_8_data_7E6C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E6C__fzgx_owner + 0x0))
#define lbl_8_data_7E78__fzgx_offset_0 ((u8 *)(lbl_8_data_7E78__fzgx_owner + 0x0))
#define lbl_8_data_7E84__fzgx_offset_0 ((u8 *)(lbl_8_data_7E84__fzgx_owner + 0x0))
#define lbl_8_data_7E8C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E8C__fzgx_owner + 0x0))
#define lbl_8_data_7E94__fzgx_offset_0 ((u8 *)(lbl_8_data_7E94__fzgx_owner + 0x0))
#define lbl_8_data_7E9C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E9C__fzgx_owner + 0x0))
#define lbl_8_data_7EA4__fzgx_offset_0 ((u8 *)(lbl_8_data_7EA4__fzgx_owner + 0x0))
#define lbl_8_data_7EB0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EB0__fzgx_owner + 0x0))
#define lbl_8_data_7EC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EC0__fzgx_owner + 0x0))
#define lbl_8_data_7ED0__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED0__fzgx_owner + 0x0))
#define lbl_8_data_7ED8__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED8__fzgx_owner + 0x0))
#define lbl_8_data_7EE0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EE0__fzgx_owner + 0x0))
#define lbl_8_data_7EEC__fzgx_offset_0 ((u8 *)(lbl_8_data_7EEC__fzgx_owner + 0x0))
#define lbl_8_data_7EF8__fzgx_offset_0 ((u8 *)(lbl_8_data_7EF8__fzgx_owner + 0x0))
#define lbl_8_data_7F08__fzgx_offset_0 ((u8 *)(lbl_8_data_7F08__fzgx_owner + 0x0))
#define lbl_8_data_7F10__fzgx_offset_0 ((u8 *)(lbl_8_data_7F10__fzgx_owner + 0x0))
#define lbl_8_data_7F1C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F1C__fzgx_owner + 0x0))
#define lbl_8_data_7F28__fzgx_offset_0 ((u8 *)(lbl_8_data_7F28__fzgx_owner + 0x0))
#define lbl_8_data_7F38__fzgx_offset_0 ((u8 *)(lbl_8_data_7F38__fzgx_owner + 0x0))
#define lbl_8_data_7F40__fzgx_offset_0 ((u8 *)(lbl_8_data_7F40__fzgx_owner + 0x0))
#define lbl_8_data_7F4C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F4C__fzgx_owner + 0x0))
#define lbl_8_data_7F58__fzgx_offset_0 ((u8 *)(lbl_8_data_7F58__fzgx_owner + 0x0))
#define lbl_8_data_7F68__fzgx_offset_0 ((u8 *)(lbl_8_data_7F68__fzgx_owner + 0x0))
#define lbl_8_data_7F70__fzgx_offset_0 ((u8 *)(lbl_8_data_7F70__fzgx_owner + 0x0))
#define lbl_8_data_7F7C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F7C__fzgx_owner + 0x0))
#define lbl_8_data_7F84__fzgx_offset_0 ((u8 *)(lbl_8_data_7F84__fzgx_owner + 0x0))
#define lbl_8_data_7F90__fzgx_offset_0 ((u8 *)(lbl_8_data_7F90__fzgx_owner + 0x0))
#define lbl_8_data_7FA0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FA0__fzgx_owner + 0x0))
#define lbl_8_data_7FAC__fzgx_offset_0 ((u8 *)(lbl_8_data_7FAC__fzgx_owner + 0x0))
#define lbl_8_data_7FB8__fzgx_offset_0 ((u8 *)(lbl_8_data_7FB8__fzgx_owner + 0x0))
#define lbl_8_data_7FC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FC0__fzgx_owner + 0x0))
#define lbl_8_data_7FD4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FD4__fzgx_owner + 0x0))
#define lbl_8_data_7FE4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FE4__fzgx_owner + 0x0))
#define lbl_8_data_7FF4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FF4__fzgx_owner + 0x0))
#define lbl_8_data_8000__fzgx_offset_0 ((u8 *)(lbl_8_data_8000__fzgx_owner + 0x0))
#define lbl_8_data_800C__fzgx_offset_0 ((u8 *)(lbl_8_data_800C__fzgx_owner + 0x0))
#define lbl_8_data_801C__fzgx_offset_0 ((u8 *)(lbl_8_data_801C__fzgx_owner + 0x0))
#define lbl_8_data_8024__fzgx_offset_0 ((u8 *)(lbl_8_data_8024__fzgx_owner + 0x0))
#define lbl_8_data_8030__fzgx_offset_0 ((u8 *)(lbl_8_data_8030__fzgx_owner + 0x0))
#define lbl_8_data_8038__fzgx_offset_0 ((u8 *)(lbl_8_data_8038__fzgx_owner + 0x0))
#define lbl_8_data_8040__fzgx_offset_0 ((u8 *)(lbl_8_data_8040__fzgx_owner + 0x0))
#define lbl_8_data_8048__fzgx_offset_0 ((u8 *)(lbl_8_data_8048__fzgx_owner + 0x0))
#define lbl_8_data_8104__fzgx_offset_0 ((u8 *)(lbl_8_data_8104__fzgx_owner + 0x0))
#define lbl_8_data_8110__fzgx_offset_0 ((u8 *)(lbl_8_data_8110__fzgx_owner + 0x0))
#define lbl_8_data_8118__fzgx_offset_0 ((u8 *)(lbl_8_data_8118__fzgx_owner + 0x0))
#define lbl_8_data_8124__fzgx_offset_0 ((u8 *)(lbl_8_data_8124__fzgx_owner + 0x0))
#define lbl_8_data_812C__fzgx_offset_0 ((u8 *)(lbl_8_data_812C__fzgx_owner + 0x0))
#define lbl_8_data_8138__fzgx_offset_0 ((u8 *)(lbl_8_data_8138__fzgx_owner + 0x0))
#define lbl_8_data_8140__fzgx_offset_0 ((u8 *)(lbl_8_data_8140__fzgx_owner + 0x0))
#define lbl_8_data_8148__fzgx_offset_0 ((u8 *)(lbl_8_data_8148__fzgx_owner + 0x0))
#define lbl_8_data_816C__fzgx_offset_0 ((u8 *)(lbl_8_data_816C__fzgx_owner + 0x0))
#define lbl_8_data_8174__fzgx_offset_0 ((u8 *)(lbl_8_data_8174__fzgx_owner + 0x0))
#define lbl_8_data_819C__fzgx_offset_0 ((u8 *)(lbl_8_data_819C__fzgx_owner + 0x0))
#define lbl_8_data_81AC__fzgx_offset_0 ((u8 *)(lbl_8_data_81AC__fzgx_owner + 0x0))
#define lbl_8_data_81B0__fzgx_offset_0 ((u8 *)(lbl_8_data_81B0__fzgx_owner + 0x0))
#define lbl_8_data_81D4__fzgx_offset_0 ((u8 *)(lbl_8_data_81D4__fzgx_owner + 0x0))
#define lbl_8_data_81E0__fzgx_offset_0 ((u8 *)(lbl_8_data_81E0__fzgx_owner + 0x0))
#define lbl_8_data_8208__fzgx_offset_0 ((u8 *)(lbl_8_data_8208__fzgx_owner + 0x0))
#define lbl_8_data_8214__fzgx_offset_0 ((u8 *)(lbl_8_data_8214__fzgx_owner + 0x0))
#define lbl_8_data_823C__fzgx_offset_0 ((u8 *)(lbl_8_data_823C__fzgx_owner + 0x0))
#define lbl_8_data_8248__fzgx_offset_0 ((u8 *)(lbl_8_data_8248__fzgx_owner + 0x0))
#define lbl_8_data_8270__fzgx_offset_0 ((u8 *)(lbl_8_data_8270__fzgx_owner + 0x0))
#define lbl_8_data_827C__fzgx_offset_0 ((u8 *)(lbl_8_data_827C__fzgx_owner + 0x0))
#define lbl_8_data_82A4__fzgx_offset_0 ((u8 *)(lbl_8_data_82A4__fzgx_owner + 0x0))
#define lbl_8_data_82C0__fzgx_offset_0 ((u8 *)(lbl_8_data_82C0__fzgx_owner + 0x0))
#define lbl_8_data_82FC__fzgx_offset_0 ((u8 *)(lbl_8_data_82FC__fzgx_owner + 0x0))
#define lbl_8_data_8328__fzgx_offset_0 ((u8 *)(lbl_8_data_8328__fzgx_owner + 0x0))
#define lbl_8_data_835C__fzgx_offset_0 ((u8 *)(lbl_8_data_835C__fzgx_owner + 0x0))
#define lbl_8_data_8368__fzgx_offset_0 ((u8 *)(lbl_8_data_8368__fzgx_owner + 0x0))
#define lbl_8_data_8394__fzgx_offset_0 ((u8 *)(lbl_8_data_8394__fzgx_owner + 0x0))
#define lbl_8_data_83B8__fzgx_offset_0 ((u8 *)(lbl_8_data_83B8__fzgx_owner + 0x0))
#define lbl_8_data_83FC__fzgx_offset_0 ((u8 *)(lbl_8_data_83FC__fzgx_owner + 0x0))
#endif
static struct { u32 w_0[128]; void *p_200[45]; u32 w_2B4[18]; void *p_2FC[8]; u32 w_31C[4]; void *p_32C[8]; u32 w_34C[8]; void *p_36C[6]; u32 w_384[7]; void *p_3A0[6]; u32 w_3B8[7]; void *p_3D4[6]; u32 w_3EC[7]; void *p_408[6]; u32 w_420[7]; void *p_43C[6]; u32 w_454[16]; void *p_494[6]; u32 w_4AC[18]; void *p_4F4[6]; u32 w_50C[8]; } fzgx_pool_init_test_pad = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        0x4E4F4E00, 0x4D415354, 0x45522052, 0x45435600, 0x4D415354, 0x45522053, 0x454E4400, 0x534C4156,
        0x45205345, 0x4E440000, 0x534C4156, 0x45205245, 0x43560000, 0x494E4954, 0x0, 0x54455354,
        0x0, 0x54455354, 0x454E4400, 0x53455455, 0x50000000, 0x53455455, 0x505F444F, 0x4E450000,
        0x53455455, 0x505F434F, 0x554E5445, 0x52000000, 0x53455455, 0x505F434E, 0x545F444F, 0x4E450000,
        0x554E4C49, 0x4E4B0000, 0x434F494E, 0x0, 0x454E5452, 0x595F5741, 0x49540000, 0x4348414C,
        0x4C454E47, 0x45520000, 0x4348414C, 0x4C454E47, 0x45525F4F, 0x4B000000, 0x454E5452, 0x59000000,
        0x454E5452, 0x595F4F4B, 0x0, 0x53494E47, 0x4C454348, 0x45434B00, 0x53494E47, 0x4C454348,
        0x45434B5F, 0x4F4B0000, 0x434F5552, 0x53450000, 0x434F5552, 0x53455F4F, 0x4B000000, 0x434F5552,
        0x53455F44, 0x41544100, 0x434F5552, 0x53455F44, 0x4154415F, 0x4F4B0000, 0x4D414348, 0x494E4500,
        0x4D414348, 0x494E455F, 0x4F4B0000, 0x434F4E46, 0x49470000, 0x434F4E46, 0x49475F4F, 0x4B000000,
        0x434F554E, 0x54455241, 0x444A5553, 0x54000000, 0x4C494E4B, 0x57414954, 0x0, 0x4C494E4B,
        0x57414954, 0x4F4B0000, 0x4C494E4B, 0x53454C00, 0x4C494E4B, 0x44454C49, 0x56455259, 0x53544152,
        0x54000000, 0x4C494E4B, 0x44454C49, 0x56455259, 0x0, 0x4C494E4B, 0x44454C49, 0x56455259,
        0x4F4B0000, 0x4C494E4B, 0x53454C4F, 0x4B000000, 0x434F5552, 0x53455649, 0x45570000, 0x434F5552,
        0x53455649, 0x45575F4F, 0x4B000000, 0x4C494E4B, 0x52455100, 0x4C494E4B, 0x5354414E, 0x44425900,
        0x4C494E4B, 0x4F4B0000, 0x4C494E4B, 0x0, 0x50415553, 0x45000000, 0x4552524F, 0x52000000
    },
    {
        lbl_8_data_7E50__fzgx_offset_0, lbl_8_data_7E54__fzgx_offset_0, lbl_8_data_7E60__fzgx_offset_0, lbl_8_data_7E6C__fzgx_offset_0, lbl_8_data_7E78__fzgx_offset_0, lbl_8_data_7E84__fzgx_offset_0, lbl_8_data_7E8C__fzgx_offset_0, lbl_8_data_7E94__fzgx_offset_0,
        lbl_8_data_7E9C__fzgx_offset_0, lbl_8_data_7EA4__fzgx_offset_0, lbl_8_data_7EB0__fzgx_offset_0, lbl_8_data_7EC0__fzgx_offset_0, lbl_8_data_7ED0__fzgx_offset_0, lbl_8_data_7ED8__fzgx_offset_0, lbl_8_data_7EE0__fzgx_offset_0, lbl_8_data_7EEC__fzgx_offset_0,
        lbl_8_data_7EF8__fzgx_offset_0, lbl_8_data_7F08__fzgx_offset_0, lbl_8_data_7F10__fzgx_offset_0, lbl_8_data_7F1C__fzgx_offset_0, lbl_8_data_7F28__fzgx_offset_0, lbl_8_data_7F38__fzgx_offset_0, lbl_8_data_7F40__fzgx_offset_0, lbl_8_data_7F4C__fzgx_offset_0,
        lbl_8_data_7F58__fzgx_offset_0, lbl_8_data_7F68__fzgx_offset_0, lbl_8_data_7F70__fzgx_offset_0, lbl_8_data_7F7C__fzgx_offset_0, lbl_8_data_7F84__fzgx_offset_0, lbl_8_data_7F90__fzgx_offset_0, lbl_8_data_7FA0__fzgx_offset_0, lbl_8_data_7FAC__fzgx_offset_0,
        lbl_8_data_7FB8__fzgx_offset_0, lbl_8_data_7FC0__fzgx_offset_0, lbl_8_data_7FD4__fzgx_offset_0, lbl_8_data_7FE4__fzgx_offset_0, lbl_8_data_7FF4__fzgx_offset_0, lbl_8_data_8000__fzgx_offset_0, lbl_8_data_800C__fzgx_offset_0, lbl_8_data_801C__fzgx_offset_0,
        lbl_8_data_8024__fzgx_offset_0, lbl_8_data_8030__fzgx_offset_0, lbl_8_data_8038__fzgx_offset_0, lbl_8_data_8040__fzgx_offset_0, lbl_8_data_8048__fzgx_offset_0
    },
    {
        0x4F564552, 0x54414B45, 0x0, 0x4A554D50, 0x0, 0x454E454D, 0x59484954, 0x0,
        0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C,
        0x0, 0x4C415000
    },
    {
        lbl_8_data_8104__fzgx_offset_0, lbl_8_data_8110__fzgx_offset_0, lbl_8_data_8118__fzgx_offset_0, lbl_8_data_8124__fzgx_offset_0, lbl_8_data_812C__fzgx_offset_0, lbl_8_data_8138__fzgx_offset_0, lbl_8_data_8140__fzgx_offset_0, lbl_8_data_8148__fzgx_offset_0
    },
    {
        0x6D656E75, 0x0, 0x77617463, 0x68000000
    },
    {
        lbl_8_data_816C__fzgx_offset_0, fn_8_988C__fzgx_offset_0, fn_8_9B04__fzgx_offset_0, fn_8_9B40__fzgx_offset_0, lbl_8_data_8174__fzgx_offset_0, fn_8_8C48__fzgx_offset_0, fn_8_8E00__fzgx_offset_0, fn_8_8C80__fzgx_offset_0
    },
    {
        0x41434345, 0x4C455241, 0x544F520A, 0x0, 0x0, 0x8341834E, 0x835A838B, 0xA000000
    },
    {
        lbl_8_data_819C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81B0__fzgx_offset_0
    },
    {
        0x73706565, 0x64207570, 0x2E0A0000, 0x89C191AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_81D4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81E0__fzgx_offset_0
    },
    {
        0x41495220, 0x4252414B, 0x450A0000, 0x83478341, 0x8375838C, 0x815B834C, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_8208__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8214__fzgx_offset_0
    },
    {
        0x736C6F77, 0x20646F77, 0x6E2E0A00, 0x8CB891AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_823C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8248__fzgx_offset_0
    },
    {
        0x53544545, 0x52494E47, 0xA000000, 0x83588365, 0x8341838A, 0x8393834F, 0xA000000
    },
    {
        lbl_8_data_8270__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_827C__fzgx_offset_0
    },
    {
        0x436F6E74, 0x726F6C20, 0x796F7572, 0x206D6163, 0x68696E65, 0x20776974, 0x680A0000, 0x83588365,
        0x8341838A, 0x8393834F, 0x82C68341, 0x834E835A, 0x838B82C5, 0x837D8356, 0x839382F0, 0xA000000
    },
    {
        lbl_8_data_82A4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_82C0__fzgx_offset_0
    },
    {
        0x74686520, 0x73746565, 0x72696E67, 0x20776865, 0x656C2061, 0x6E642074, 0x68652061, 0x6363656C,
        0x65726174, 0x6F722E0A, 0x0, 0x83528393, 0x8367838D, 0x815B838B, 0x82B582C4, 0x82AD82BE,  /* fzgx-allow: A1 retail data bytes */
        0x82B382A2, 0x81420A00  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_82FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8328__fzgx_offset_0
    },
    {
        0x44415348, 0x20504C41, 0x54450A00, 0x835F8362, 0x83568385, 0x8376838C, 0x815B8367, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    }
};
static struct { void *p_0[6]; u32 w_18[20]; } fzgx_pool_init_test_a = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_835C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8368__fzgx_offset_0
    },
    {
        TITLE_TEXT_WORD(0x53706565), TITLE_TEXT_WORD(0x64207769), TITLE_TEXT_WORD(0x6C6C2074), TITLE_TEXT_WORD(0x656D706F), TITLE_TEXT_WORD(0x72617269), TITLE_TEXT_WORD(0x6C792069), TITLE_TEXT_WORD(0x6E637265), TITLE_TEXT_WORD(0x6173650A),
        0x0, TITLE_TEXT_WORD(0x92CA89DF), TITLE_TEXT_WORD(0x82B782E9), TITLE_TEXT_WORD(0x82C68358), TITLE_TEXT_WORD(0x8373815B), TITLE_TEXT_WORD(0x836882AA), TITLE_TEXT_WORD(0x88EA8E9E), TITLE_TEXT_WORD(0x934982C9),
        TITLE_TEXT_WORD(0x83418362), TITLE_TEXT_WORD(0x837682B5), TITLE_TEXT_WORD(0x82DC82B7), TITLE_TEXT_WORD(0xA000000)
    }
};
static struct { void *p_0[6]; u32 w_18[9]; } fzgx_pool_init_test_b = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_8394__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_83B8__fzgx_offset_0
    },
    {
        TITLE_TEXT_WORD(0x7768656E), TITLE_TEXT_WORD(0x20706173), TITLE_TEXT_WORD(0x73696E67), TITLE_TEXT_WORD(0x206F7665), TITLE_TEXT_WORD(0x72206120), TITLE_TEXT_WORD(0x64617368), TITLE_TEXT_WORD(0x20706C61), TITLE_TEXT_WORD(0x74652E0A),
        0x0
    }
};
static struct {
#ifdef __MWERKS__
    void *p_0[4];
#else
    void *p_0[6]; /* retail's table (lbl_8_data_8420) has six entries, one per language; PAL reads the fifth */
#endif
} fzgx_pool_init_test_c = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_83FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0
#ifndef __MWERKS__
        , lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0
#endif
    }
};


#pragma section code_type ".fzgxpool"
static void fzgx_base_order_data(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: the TU references .data before its other sections */
    s = *(u8 *)&fzgx_pool_init_test_pad;
    s = *(u8 *)&fzgx_pool_init_test_a;
    s = *(u8 *)&fzgx_pool_init_test_b;
    s = *(u8 *)&fzgx_pool_init_test_c;
}
#pragma section code_type ".text"

#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_7484_pool_primer(volatile f32 *f, volatile f64 *d, s32 i) {  /* fzgx-allow: S2 pool primer sink */
    *d = 15.0;
    *f = 320.0f;
    *f = 640.0f;
    *d = 1.0;
    *f = 150.0f;
    *f = 0.1f;
    *f = 20.0f;
    *f = 0.8333333f;
    *d = i;
}

__declspec(section ".fzgxpool") void fn_8_7484_pool_primer2(volatile f32 *f, volatile f64 *d, s32 i, Color_8_7484 *c) {  /* fzgx-allow: S2 pool primer sink */
    Color_8_7484 white = { 0xFF, 0xFF, 0xFF, 0x00 };

    *d = i;
    *c = white;
    *f = 0.0f;
    *f = 1.0f;
    *f = 0.5f;
    *f = 0.09f;
    *f = 5.0f;
    *f = 255.0f;
}

__declspec(section ".fzgxpool") void fn_8_7484_pool_primer3(Color_8_7484 *c) {
    Color_8_7484 white2 = { 0xFF, 0xFF, 0xFF, 0x00 };
    Color_8_7484 white3 = { 0xFF, 0xFF, 0xFF, 0x00 };

    c[0] = white2;
    c[1] = white3;
}

void fn_8_7484(void) {
    s32 x;
    uptr base;
    f32 t;
    f32 alpha;
    s32 now;

    now = lbl_8_bss_3CC;
    base = (uptr)&lbl_8_data_7E50;
    if (now < 15.0) {
        t = 1.0 - (f32)now / 15.0;
        x = (640.0f * t) + 320.0f;
    } else if (now > (s32)lbl_8_bss_3D0.unk_0 - 15.0) {
        t = 1.0 - (f32)((s32)lbl_8_bss_3D0.unk_0 - now) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = 1.0f - t;
    alpha = alpha * alpha;
    if ((s32)lbl_8_bss_3D0.unk_0 - 60 > now && now > (s32)lbl_8_bss_3D0.unk_0 - 180) {
        fn_8_CC4C(0x12e, 0xad);
    }
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(fzgx_pool_init_test_a.p_0[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(fzgx_pool_init_test_b.p_0[lbl_801A66B4]);
    fn_1_4AE0C(fzgx_pool_init_test_c.p_0[lbl_801A66B4]);
    {
        Color_8_7484 arg;
        Color_8_7484 color = { 0xFF, 0xFF, 0xFF, 0x00 };

        color.a = 255.0f * alpha;
        arg = color;
        fn_1_4D0D4(&arg, 20.0f);
    }
}
/* fzgx:end fn_8_7484 */

/* fzgx:begin fn_8_7734 */


typedef struct { u8 r, g, b, a; } Color_8_7734;




#pragma section code_type ".fzgxpool"
void fn_8_7734_primer_a(f64 *o, f32 *p, s32 i) {
    o[0] = 15.0;
    p[0] = 320.0f;
    p[1] = 640.0f;
    o[1] = 1.0;
    p[2] = 150.0f;
    p[3] = 0.1f;
    p[4] = 20.0f;
    p[5] = 0.8333333f;
    p[6] = i;
}
static const u32 fn_8_7734__fzgx_pool_table_b0[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep_b0(void) { const u32 *volatile cp; cp = fn_8_7734__fzgx_pool_table_b0; }  /* fzgx-allow: S2 pool primer sink */
void fn_8_7734_primer_b(f32 *p) {
    p[0] = 0.0f;
    p[1] = 1.0f;
    p[2] = 0.5f;
    p[3] = 0.09f;
    p[4] = 5.0f;
    p[5] = 255.0f;
}
static const u32 fn_8_7734__fzgx_pool_table_tail[3] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep_tail(void) { const u32 *volatile cp; cp = fn_8_7734__fzgx_pool_table_tail; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

void fn_8_7734(void) {
    s32 x;
    f32 t;
    f32 a;
    Color_8_7734 c;
    if ((s32)lbl_8_bss_3CC == (s32)lbl_8_bss_3D0.unk_0 - 1) {
        fn_1_A2D84(0xA9120600);
    }
    if ((s32)lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)(s32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if ((s32)lbl_8_bss_3CC > (s32)lbl_8_bss_3D0.unk_0 - 15.0) {
        t = 1.0 - (f32)((s32)lbl_8_bss_3D0.unk_0 - (s32)lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    a = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0((u32)1 << 31);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if ((lbl_801A66B4) == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(a);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(((const char **)lbl_8_data_8458)[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(((const char **)lbl_8_data_84B8)[lbl_801A66B4]);
    {
        Color_8_7734 base = { 0xFF, 0xFF, 0xFF, 0x00 };
        base.a = 255.0f * a;
        c = base;
        fn_1_4D0D4(&c, 20.0f);
    }
}
/* fzgx:end fn_8_7734 */

/* fzgx:begin fn_8_79C0 */

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_79C0_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_79C0_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_79C0_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_79C0_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_79C0_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_79C0_fzgx_pool_table4[4] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_79C0_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_79C0_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_79C0__fzgx_pool_table5[1] = {TITLE_COLOR_BYTES(0xFFFFFF00)};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_8_79C0__fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
struct fn_8_79C0_lbl_8_bss_3D0 {
    u32 unk_0;
};
struct fn_8_79C0_lbl_8_bss_3CC {
    u32 unk_0;
};
struct fn_8_79C0_lbl_8_rodata_160 {
    f64 unk_0;
    f32 unk_8;
    f32 unk_C;
    f64 unk_10;
    f32 unk_18;
    u8 pad_1C[0x4];
    f32 unk_20;
    f32 unk_24;
    f64 unk_28;
    u8 pad_30[0x4];
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    u8 pad_4C[0x10];
    u32 unk_5C;
};
struct fn_8_79C0_lbl_8_data_84EC {
    u32 unk_0[1];
};
struct fn_8_79C0_lbl_8_data_8554 {
    u32 unk_0[1];
};













struct FzgxCopy_4 { u32 words[1]; };

void fn_8_79C0(void) {
    struct fn_8_79C0_lbl_8_rodata_160 *r;
    u32 spC;
    struct FzgxCopy_4 loc_8;
    f32 temp_f0;
    f32 temp_f31;
    f32 var_f2;
    f32 tmp;
    s32 var_r30;

    r = &(*(struct fn_8_79C0_lbl_8_rodata_160 *)&lbl_8_rodata_160);
    if ((s32) (*(struct fn_8_79C0_lbl_8_bss_3CC *)&lbl_8_bss_3CC).unk_0 == (s32) ((*(struct fn_8_79C0_lbl_8_bss_3D0 *)&lbl_8_bss_3D0).unk_0 - 1)) {
        fn_1_A2D84((0xA9120800U));
    }
    if ((s32) (*(struct fn_8_79C0_lbl_8_bss_3CC *)&lbl_8_bss_3CC).unk_0 < (15.0)) {
        var_f2 = ((1.0) - (f32)(s32) (*(struct fn_8_79C0_lbl_8_bss_3CC *)&lbl_8_bss_3CC).unk_0 / (15.0));
        tmp = (640.0f) * var_f2;
        var_r30 = ((320.0f) + tmp);
    } else if ((s32) (*(struct fn_8_79C0_lbl_8_bss_3CC *)&lbl_8_bss_3CC).unk_0 > (s32) (*(struct fn_8_79C0_lbl_8_bss_3D0 *)&lbl_8_bss_3D0).unk_0 - (15.0)) {
        var_f2 = ((1.0) - (f32)(s32) ((*(struct fn_8_79C0_lbl_8_bss_3D0 *)&lbl_8_bss_3D0).unk_0 - (*(struct fn_8_79C0_lbl_8_bss_3CC *)&lbl_8_bss_3CC).unk_0) / (15.0));
        tmp = (640.0f) * var_f2;
        var_r30 = ((320.0f) - tmp);
    } else {
        var_f2 = (0.0f);
        var_r30 = 0x140;
    }
    temp_f0 = (1.0f) - var_f2;
    temp_f31 = temp_f0 * temp_f0;
    fn_1_49410();
    fn_1_495B0((0x80000000U));
    fn_1_49590(((0.5f)));
    fn_1_495C8((9U));
    fn_1_496FC(var_r30, ((150.0f)));
    fn_1_4954C(((0.0900000036f)));
    if ((lbl_801A66B4) == 5) {
        fn_1_4955C(((1.0f)), ((1.0f)));
    } else {
        fn_1_4955C(((0.833333313f)), ((0.833333313f)));
    }
    fn_1_495A0(temp_f31);
    fn_1_4D0A0();
    fn_1_49738(&fn_1_5233C);
    fn_1_49748(((5.0f)));
    fn_1_4AE0C((const char *)(((uptr *)&(*(struct fn_8_79C0_lbl_8_data_84EC *)&lbl_8_data_84EC))[lbl_801A66B4]));
    fn_1_49738((0U));
    fn_1_4AE0C((const char *)(((uptr *)&(*(struct fn_8_79C0_lbl_8_data_8554 *)&lbl_8_data_8554))[lbl_801A66B4]));
    loc_8.words[0] = fn_8_79C0__fzgx_pool_table5[0];
    (*((u8 *)(&loc_8) + 3)) = ((255.0f) * temp_f31);
    spC = loc_8.words[0];
    fn_1_4D0D4(&spC, ((20.0f)));
}
/* fzgx:end fn_8_79C0 */

/* fzgx:begin fn_8_7C4C */

#ifdef __MWERKS__
extern u8 fn_8_8C48__fzgx_offset_0[];
extern u8 fn_8_8C80__fzgx_offset_0[];
extern u8 fn_8_8E00__fzgx_offset_0[];
extern u8 fn_8_988C__fzgx_offset_0[];
extern u8 fn_8_9B04__fzgx_offset_0[];
extern u8 fn_8_9B40__fzgx_offset_0[];
extern u8 lbl_8_data_7E50__fzgx_offset_0[];
extern u8 lbl_8_data_7E54__fzgx_offset_0[];
extern u8 lbl_8_data_7E60__fzgx_offset_0[];
extern u8 lbl_8_data_7E6C__fzgx_offset_0[];
extern u8 lbl_8_data_7E78__fzgx_offset_0[];
extern u8 lbl_8_data_7E84__fzgx_offset_0[];
extern u8 lbl_8_data_7E8C__fzgx_offset_0[];
extern u8 lbl_8_data_7E94__fzgx_offset_0[];
extern u8 lbl_8_data_7E9C__fzgx_offset_0[];
extern u8 lbl_8_data_7EA4__fzgx_offset_0[];
extern u8 lbl_8_data_7EB0__fzgx_offset_0[];
extern u8 lbl_8_data_7EC0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED8__fzgx_offset_0[];
extern u8 lbl_8_data_7EE0__fzgx_offset_0[];
extern u8 lbl_8_data_7EEC__fzgx_offset_0[];
extern u8 lbl_8_data_7EF8__fzgx_offset_0[];
extern u8 lbl_8_data_7F08__fzgx_offset_0[];
extern u8 lbl_8_data_7F10__fzgx_offset_0[];
extern u8 lbl_8_data_7F1C__fzgx_offset_0[];
extern u8 lbl_8_data_7F28__fzgx_offset_0[];
extern u8 lbl_8_data_7F38__fzgx_offset_0[];
extern u8 lbl_8_data_7F40__fzgx_offset_0[];
extern u8 lbl_8_data_7F4C__fzgx_offset_0[];
extern u8 lbl_8_data_7F58__fzgx_offset_0[];
extern u8 lbl_8_data_7F68__fzgx_offset_0[];
extern u8 lbl_8_data_7F70__fzgx_offset_0[];
extern u8 lbl_8_data_7F7C__fzgx_offset_0[];
extern u8 lbl_8_data_7F84__fzgx_offset_0[];
extern u8 lbl_8_data_7F90__fzgx_offset_0[];
extern u8 lbl_8_data_7FA0__fzgx_offset_0[];
extern u8 lbl_8_data_7FAC__fzgx_offset_0[];
extern u8 lbl_8_data_7FB8__fzgx_offset_0[];
extern u8 lbl_8_data_7FC0__fzgx_offset_0[];
extern u8 lbl_8_data_7FD4__fzgx_offset_0[];
extern u8 lbl_8_data_7FE4__fzgx_offset_0[];
extern u8 lbl_8_data_7FF4__fzgx_offset_0[];
extern u8 lbl_8_data_8000__fzgx_offset_0[];
extern u8 lbl_8_data_800C__fzgx_offset_0[];
extern u8 lbl_8_data_801C__fzgx_offset_0[];
extern u8 lbl_8_data_8024__fzgx_offset_0[];
extern u8 lbl_8_data_8030__fzgx_offset_0[];
extern u8 lbl_8_data_8038__fzgx_offset_0[];
extern u8 lbl_8_data_8040__fzgx_offset_0[];
extern u8 lbl_8_data_8048__fzgx_offset_0[];
extern u8 lbl_8_data_8104__fzgx_offset_0[];
extern u8 lbl_8_data_8110__fzgx_offset_0[];
extern u8 lbl_8_data_8118__fzgx_offset_0[];
extern u8 lbl_8_data_8124__fzgx_offset_0[];
extern u8 lbl_8_data_812C__fzgx_offset_0[];
extern u8 lbl_8_data_8138__fzgx_offset_0[];
extern u8 lbl_8_data_8140__fzgx_offset_0[];
extern u8 lbl_8_data_8148__fzgx_offset_0[];
extern u8 lbl_8_data_816C__fzgx_offset_0[];
extern u8 lbl_8_data_8174__fzgx_offset_0[];
extern u8 lbl_8_data_819C__fzgx_offset_0[];
extern u8 lbl_8_data_81AC__fzgx_offset_0[];
extern u8 lbl_8_data_81B0__fzgx_offset_0[];
extern u8 lbl_8_data_81D4__fzgx_offset_0[];
extern u8 lbl_8_data_81E0__fzgx_offset_0[];
extern u8 lbl_8_data_8208__fzgx_offset_0[];
extern u8 lbl_8_data_8214__fzgx_offset_0[];
extern u8 lbl_8_data_823C__fzgx_offset_0[];
extern u8 lbl_8_data_8248__fzgx_offset_0[];
extern u8 lbl_8_data_8270__fzgx_offset_0[];
extern u8 lbl_8_data_827C__fzgx_offset_0[];
extern u8 lbl_8_data_82A4__fzgx_offset_0[];
extern u8 lbl_8_data_82C0__fzgx_offset_0[];
extern u8 lbl_8_data_82FC__fzgx_offset_0[];
extern u8 lbl_8_data_8328__fzgx_offset_0[];
extern u8 lbl_8_data_835C__fzgx_offset_0[];
extern u8 lbl_8_data_8368__fzgx_offset_0[];
extern u8 lbl_8_data_8394__fzgx_offset_0[];
extern u8 lbl_8_data_83B8__fzgx_offset_0[];
extern u8 lbl_8_data_83FC__fzgx_offset_0[];
extern u8 lbl_8_data_8438__fzgx_offset_0[];
extern u8 lbl_8_data_8448__fzgx_offset_0[];
extern u8 lbl_8_data_8470__fzgx_offset_0[];
extern u8 lbl_8_data_8490__fzgx_offset_0[];
extern u8 lbl_8_data_84D0__fzgx_offset_0[];
extern u8 lbl_8_data_84DC__fzgx_offset_0[];
extern u8 lbl_8_data_8504__fzgx_offset_0[];
extern u8 lbl_8_data_8528__fzgx_offset_0[];
extern u8 lbl_8_data_856C__fzgx_offset_0[];
extern u8 lbl_8_data_8578__fzgx_offset_0[];
extern u8 lbl_8_data_85A0__fzgx_offset_0[];
extern u8 lbl_8_data_85D8__fzgx_offset_0[];
extern u8 lbl_8_data_8618__fzgx_offset_0[];
extern u8 lbl_8_data_8644__fzgx_offset_0[];
#else
FZGX_OWNER(fn_8_8C48);
FZGX_OWNER(fn_8_8C80);
FZGX_OWNER(fn_8_8E00);
FZGX_OWNER(fn_8_988C);
FZGX_OWNER(fn_8_9B04);
FZGX_OWNER(fn_8_9B40);
FZGX_OWNER(lbl_8_data_7E50);
FZGX_OWNER(lbl_8_data_7E54);
FZGX_OWNER(lbl_8_data_7E60);
FZGX_OWNER(lbl_8_data_7E6C);
FZGX_OWNER(lbl_8_data_7E78);
FZGX_OWNER(lbl_8_data_7E84);
FZGX_OWNER(lbl_8_data_7E8C);
FZGX_OWNER(lbl_8_data_7E94);
FZGX_OWNER(lbl_8_data_7E9C);
FZGX_OWNER(lbl_8_data_7EA4);
FZGX_OWNER(lbl_8_data_7EB0);
FZGX_OWNER(lbl_8_data_7EC0);
FZGX_OWNER(lbl_8_data_7ED0);
FZGX_OWNER(lbl_8_data_7ED8);
FZGX_OWNER(lbl_8_data_7EE0);
FZGX_OWNER(lbl_8_data_7EEC);
FZGX_OWNER(lbl_8_data_7EF8);
FZGX_OWNER(lbl_8_data_7F08);
FZGX_OWNER(lbl_8_data_7F10);
FZGX_OWNER(lbl_8_data_7F1C);
FZGX_OWNER(lbl_8_data_7F28);
FZGX_OWNER(lbl_8_data_7F38);
FZGX_OWNER(lbl_8_data_7F40);
FZGX_OWNER(lbl_8_data_7F4C);
FZGX_OWNER(lbl_8_data_7F58);
FZGX_OWNER(lbl_8_data_7F68);
FZGX_OWNER(lbl_8_data_7F70);
FZGX_OWNER(lbl_8_data_7F7C);
FZGX_OWNER(lbl_8_data_7F84);
FZGX_OWNER(lbl_8_data_7F90);
FZGX_OWNER(lbl_8_data_7FA0);
FZGX_OWNER(lbl_8_data_7FAC);
FZGX_OWNER(lbl_8_data_7FB8);
FZGX_OWNER(lbl_8_data_7FC0);
FZGX_OWNER(lbl_8_data_7FD4);
FZGX_OWNER(lbl_8_data_7FE4);
FZGX_OWNER(lbl_8_data_7FF4);
FZGX_OWNER(lbl_8_data_8000);
FZGX_OWNER(lbl_8_data_800C);
FZGX_OWNER(lbl_8_data_801C);
FZGX_OWNER(lbl_8_data_8024);
FZGX_OWNER(lbl_8_data_8030);
FZGX_OWNER(lbl_8_data_8038);
FZGX_OWNER(lbl_8_data_8040);
FZGX_OWNER(lbl_8_data_8048);
FZGX_OWNER(lbl_8_data_8104);
FZGX_OWNER(lbl_8_data_8110);
FZGX_OWNER(lbl_8_data_8118);
FZGX_OWNER(lbl_8_data_8124);
FZGX_OWNER(lbl_8_data_812C);
FZGX_OWNER(lbl_8_data_8138);
FZGX_OWNER(lbl_8_data_8140);
FZGX_OWNER(lbl_8_data_8148);
FZGX_OWNER(lbl_8_data_816C);
FZGX_OWNER(lbl_8_data_8174);
FZGX_OWNER(lbl_8_data_819C);
FZGX_OWNER(lbl_8_data_81AC);
FZGX_OWNER(lbl_8_data_81B0);
FZGX_OWNER(lbl_8_data_81D4);
FZGX_OWNER(lbl_8_data_81E0);
FZGX_OWNER(lbl_8_data_8208);
FZGX_OWNER(lbl_8_data_8214);
FZGX_OWNER(lbl_8_data_823C);
FZGX_OWNER(lbl_8_data_8248);
FZGX_OWNER(lbl_8_data_8270);
FZGX_OWNER(lbl_8_data_827C);
FZGX_OWNER(lbl_8_data_82A4);
FZGX_OWNER(lbl_8_data_82C0);
FZGX_OWNER(lbl_8_data_82FC);
FZGX_OWNER(lbl_8_data_8328);
FZGX_OWNER(lbl_8_data_835C);
FZGX_OWNER(lbl_8_data_8368);
FZGX_OWNER(lbl_8_data_8394);
FZGX_OWNER(lbl_8_data_83B8);
FZGX_OWNER(lbl_8_data_83FC);
FZGX_OWNER(lbl_8_data_8438);
FZGX_OWNER(lbl_8_data_8448);
FZGX_OWNER(lbl_8_data_8470);
FZGX_OWNER(lbl_8_data_8490);
FZGX_OWNER(lbl_8_data_84D0);
FZGX_OWNER(lbl_8_data_84DC);
FZGX_OWNER(lbl_8_data_8504);
FZGX_OWNER(lbl_8_data_8528);
FZGX_OWNER(lbl_8_data_856C);
FZGX_OWNER(lbl_8_data_8578);
FZGX_OWNER(lbl_8_data_85A0);
FZGX_OWNER(lbl_8_data_85D8);
FZGX_OWNER(lbl_8_data_8618);
FZGX_OWNER(lbl_8_data_8644);
#define fn_8_8C48__fzgx_offset_0 ((u8 *)(fn_8_8C48__fzgx_owner + 0x0))
#define fn_8_8C80__fzgx_offset_0 ((u8 *)(fn_8_8C80__fzgx_owner + 0x0))
#define fn_8_8E00__fzgx_offset_0 ((u8 *)(fn_8_8E00__fzgx_owner + 0x0))
#define fn_8_988C__fzgx_offset_0 ((u8 *)(fn_8_988C__fzgx_owner + 0x0))
#define fn_8_9B04__fzgx_offset_0 ((u8 *)(fn_8_9B04__fzgx_owner + 0x0))
#define fn_8_9B40__fzgx_offset_0 ((u8 *)(fn_8_9B40__fzgx_owner + 0x0))
#define lbl_8_data_7E50__fzgx_offset_0 ((u8 *)(lbl_8_data_7E50__fzgx_owner + 0x0))
#define lbl_8_data_7E54__fzgx_offset_0 ((u8 *)(lbl_8_data_7E54__fzgx_owner + 0x0))
#define lbl_8_data_7E60__fzgx_offset_0 ((u8 *)(lbl_8_data_7E60__fzgx_owner + 0x0))
#define lbl_8_data_7E6C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E6C__fzgx_owner + 0x0))
#define lbl_8_data_7E78__fzgx_offset_0 ((u8 *)(lbl_8_data_7E78__fzgx_owner + 0x0))
#define lbl_8_data_7E84__fzgx_offset_0 ((u8 *)(lbl_8_data_7E84__fzgx_owner + 0x0))
#define lbl_8_data_7E8C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E8C__fzgx_owner + 0x0))
#define lbl_8_data_7E94__fzgx_offset_0 ((u8 *)(lbl_8_data_7E94__fzgx_owner + 0x0))
#define lbl_8_data_7E9C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E9C__fzgx_owner + 0x0))
#define lbl_8_data_7EA4__fzgx_offset_0 ((u8 *)(lbl_8_data_7EA4__fzgx_owner + 0x0))
#define lbl_8_data_7EB0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EB0__fzgx_owner + 0x0))
#define lbl_8_data_7EC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EC0__fzgx_owner + 0x0))
#define lbl_8_data_7ED0__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED0__fzgx_owner + 0x0))
#define lbl_8_data_7ED8__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED8__fzgx_owner + 0x0))
#define lbl_8_data_7EE0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EE0__fzgx_owner + 0x0))
#define lbl_8_data_7EEC__fzgx_offset_0 ((u8 *)(lbl_8_data_7EEC__fzgx_owner + 0x0))
#define lbl_8_data_7EF8__fzgx_offset_0 ((u8 *)(lbl_8_data_7EF8__fzgx_owner + 0x0))
#define lbl_8_data_7F08__fzgx_offset_0 ((u8 *)(lbl_8_data_7F08__fzgx_owner + 0x0))
#define lbl_8_data_7F10__fzgx_offset_0 ((u8 *)(lbl_8_data_7F10__fzgx_owner + 0x0))
#define lbl_8_data_7F1C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F1C__fzgx_owner + 0x0))
#define lbl_8_data_7F28__fzgx_offset_0 ((u8 *)(lbl_8_data_7F28__fzgx_owner + 0x0))
#define lbl_8_data_7F38__fzgx_offset_0 ((u8 *)(lbl_8_data_7F38__fzgx_owner + 0x0))
#define lbl_8_data_7F40__fzgx_offset_0 ((u8 *)(lbl_8_data_7F40__fzgx_owner + 0x0))
#define lbl_8_data_7F4C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F4C__fzgx_owner + 0x0))
#define lbl_8_data_7F58__fzgx_offset_0 ((u8 *)(lbl_8_data_7F58__fzgx_owner + 0x0))
#define lbl_8_data_7F68__fzgx_offset_0 ((u8 *)(lbl_8_data_7F68__fzgx_owner + 0x0))
#define lbl_8_data_7F70__fzgx_offset_0 ((u8 *)(lbl_8_data_7F70__fzgx_owner + 0x0))
#define lbl_8_data_7F7C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F7C__fzgx_owner + 0x0))
#define lbl_8_data_7F84__fzgx_offset_0 ((u8 *)(lbl_8_data_7F84__fzgx_owner + 0x0))
#define lbl_8_data_7F90__fzgx_offset_0 ((u8 *)(lbl_8_data_7F90__fzgx_owner + 0x0))
#define lbl_8_data_7FA0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FA0__fzgx_owner + 0x0))
#define lbl_8_data_7FAC__fzgx_offset_0 ((u8 *)(lbl_8_data_7FAC__fzgx_owner + 0x0))
#define lbl_8_data_7FB8__fzgx_offset_0 ((u8 *)(lbl_8_data_7FB8__fzgx_owner + 0x0))
#define lbl_8_data_7FC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FC0__fzgx_owner + 0x0))
#define lbl_8_data_7FD4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FD4__fzgx_owner + 0x0))
#define lbl_8_data_7FE4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FE4__fzgx_owner + 0x0))
#define lbl_8_data_7FF4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FF4__fzgx_owner + 0x0))
#define lbl_8_data_8000__fzgx_offset_0 ((u8 *)(lbl_8_data_8000__fzgx_owner + 0x0))
#define lbl_8_data_800C__fzgx_offset_0 ((u8 *)(lbl_8_data_800C__fzgx_owner + 0x0))
#define lbl_8_data_801C__fzgx_offset_0 ((u8 *)(lbl_8_data_801C__fzgx_owner + 0x0))
#define lbl_8_data_8024__fzgx_offset_0 ((u8 *)(lbl_8_data_8024__fzgx_owner + 0x0))
#define lbl_8_data_8030__fzgx_offset_0 ((u8 *)(lbl_8_data_8030__fzgx_owner + 0x0))
#define lbl_8_data_8038__fzgx_offset_0 ((u8 *)(lbl_8_data_8038__fzgx_owner + 0x0))
#define lbl_8_data_8040__fzgx_offset_0 ((u8 *)(lbl_8_data_8040__fzgx_owner + 0x0))
#define lbl_8_data_8048__fzgx_offset_0 ((u8 *)(lbl_8_data_8048__fzgx_owner + 0x0))
#define lbl_8_data_8104__fzgx_offset_0 ((u8 *)(lbl_8_data_8104__fzgx_owner + 0x0))
#define lbl_8_data_8110__fzgx_offset_0 ((u8 *)(lbl_8_data_8110__fzgx_owner + 0x0))
#define lbl_8_data_8118__fzgx_offset_0 ((u8 *)(lbl_8_data_8118__fzgx_owner + 0x0))
#define lbl_8_data_8124__fzgx_offset_0 ((u8 *)(lbl_8_data_8124__fzgx_owner + 0x0))
#define lbl_8_data_812C__fzgx_offset_0 ((u8 *)(lbl_8_data_812C__fzgx_owner + 0x0))
#define lbl_8_data_8138__fzgx_offset_0 ((u8 *)(lbl_8_data_8138__fzgx_owner + 0x0))
#define lbl_8_data_8140__fzgx_offset_0 ((u8 *)(lbl_8_data_8140__fzgx_owner + 0x0))
#define lbl_8_data_8148__fzgx_offset_0 ((u8 *)(lbl_8_data_8148__fzgx_owner + 0x0))
#define lbl_8_data_816C__fzgx_offset_0 ((u8 *)(lbl_8_data_816C__fzgx_owner + 0x0))
#define lbl_8_data_8174__fzgx_offset_0 ((u8 *)(lbl_8_data_8174__fzgx_owner + 0x0))
#define lbl_8_data_819C__fzgx_offset_0 ((u8 *)(lbl_8_data_819C__fzgx_owner + 0x0))
#define lbl_8_data_81AC__fzgx_offset_0 ((u8 *)(lbl_8_data_81AC__fzgx_owner + 0x0))
#define lbl_8_data_81B0__fzgx_offset_0 ((u8 *)(lbl_8_data_81B0__fzgx_owner + 0x0))
#define lbl_8_data_81D4__fzgx_offset_0 ((u8 *)(lbl_8_data_81D4__fzgx_owner + 0x0))
#define lbl_8_data_81E0__fzgx_offset_0 ((u8 *)(lbl_8_data_81E0__fzgx_owner + 0x0))
#define lbl_8_data_8208__fzgx_offset_0 ((u8 *)(lbl_8_data_8208__fzgx_owner + 0x0))
#define lbl_8_data_8214__fzgx_offset_0 ((u8 *)(lbl_8_data_8214__fzgx_owner + 0x0))
#define lbl_8_data_823C__fzgx_offset_0 ((u8 *)(lbl_8_data_823C__fzgx_owner + 0x0))
#define lbl_8_data_8248__fzgx_offset_0 ((u8 *)(lbl_8_data_8248__fzgx_owner + 0x0))
#define lbl_8_data_8270__fzgx_offset_0 ((u8 *)(lbl_8_data_8270__fzgx_owner + 0x0))
#define lbl_8_data_827C__fzgx_offset_0 ((u8 *)(lbl_8_data_827C__fzgx_owner + 0x0))
#define lbl_8_data_82A4__fzgx_offset_0 ((u8 *)(lbl_8_data_82A4__fzgx_owner + 0x0))
#define lbl_8_data_82C0__fzgx_offset_0 ((u8 *)(lbl_8_data_82C0__fzgx_owner + 0x0))
#define lbl_8_data_82FC__fzgx_offset_0 ((u8 *)(lbl_8_data_82FC__fzgx_owner + 0x0))
#define lbl_8_data_8328__fzgx_offset_0 ((u8 *)(lbl_8_data_8328__fzgx_owner + 0x0))
#define lbl_8_data_835C__fzgx_offset_0 ((u8 *)(lbl_8_data_835C__fzgx_owner + 0x0))
#define lbl_8_data_8368__fzgx_offset_0 ((u8 *)(lbl_8_data_8368__fzgx_owner + 0x0))
#define lbl_8_data_8394__fzgx_offset_0 ((u8 *)(lbl_8_data_8394__fzgx_owner + 0x0))
#define lbl_8_data_83B8__fzgx_offset_0 ((u8 *)(lbl_8_data_83B8__fzgx_owner + 0x0))
#define lbl_8_data_83FC__fzgx_offset_0 ((u8 *)(lbl_8_data_83FC__fzgx_owner + 0x0))
#define lbl_8_data_8438__fzgx_offset_0 ((u8 *)(lbl_8_data_8438__fzgx_owner + 0x0))
#define lbl_8_data_8448__fzgx_offset_0 ((u8 *)(lbl_8_data_8448__fzgx_owner + 0x0))
#define lbl_8_data_8470__fzgx_offset_0 ((u8 *)(lbl_8_data_8470__fzgx_owner + 0x0))
#define lbl_8_data_8490__fzgx_offset_0 ((u8 *)(lbl_8_data_8490__fzgx_owner + 0x0))
#define lbl_8_data_84D0__fzgx_offset_0 ((u8 *)(lbl_8_data_84D0__fzgx_owner + 0x0))
#define lbl_8_data_84DC__fzgx_offset_0 ((u8 *)(lbl_8_data_84DC__fzgx_owner + 0x0))
#define lbl_8_data_8504__fzgx_offset_0 ((u8 *)(lbl_8_data_8504__fzgx_owner + 0x0))
#define lbl_8_data_8528__fzgx_offset_0 ((u8 *)(lbl_8_data_8528__fzgx_owner + 0x0))
#define lbl_8_data_856C__fzgx_offset_0 ((u8 *)(lbl_8_data_856C__fzgx_owner + 0x0))
#define lbl_8_data_8578__fzgx_offset_0 ((u8 *)(lbl_8_data_8578__fzgx_owner + 0x0))
#define lbl_8_data_85A0__fzgx_offset_0 ((u8 *)(lbl_8_data_85A0__fzgx_owner + 0x0))
#define lbl_8_data_85D8__fzgx_offset_0 ((u8 *)(lbl_8_data_85D8__fzgx_owner + 0x0))
#define lbl_8_data_8618__fzgx_offset_0 ((u8 *)(lbl_8_data_8618__fzgx_owner + 0x0))
#define lbl_8_data_8644__fzgx_offset_0 ((u8 *)(lbl_8_data_8644__fzgx_owner + 0x0))
#endif
static struct { u32 w_0[128]; void *p_200[45]; u32 w_2B4[18]; void *p_2FC[8]; u32 w_31C[4]; void *p_32C[8]; u32 w_34C[8]; void *p_36C[6]; u32 w_384[7]; void *p_3A0[6]; u32 w_3B8[7]; void *p_3D4[6]; u32 w_3EC[7]; void *p_408[6]; u32 w_420[7]; void *p_43C[6]; u32 w_454[16]; void *p_494[6]; u32 w_4AC[18]; void *p_4F4[6]; u32 w_50C[8]; void *p_52C[6]; u32 w_544[20]; void *p_594[6]; u32 w_5AC[9]; void *p_5D0[6]; u32 w_5E8[8]; void *p_608[6]; u32 w_620[18]; void *p_668[6]; u32 w_680[7]; void *p_69C[6]; u32 w_6B4[20]; void *p_704[6]; u32 w_71C[7]; } fn_8_7C4C_fzgx_pool_data_lbl_8_data_7E50 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        0x4E4F4E00, 0x4D415354, 0x45522052, 0x45435600, 0x4D415354, 0x45522053, 0x454E4400, 0x534C4156,
        0x45205345, 0x4E440000, 0x534C4156, 0x45205245, 0x43560000, 0x494E4954, 0x0, 0x54455354,
        0x0, 0x54455354, 0x454E4400, 0x53455455, 0x50000000, 0x53455455, 0x505F444F, 0x4E450000,
        0x53455455, 0x505F434F, 0x554E5445, 0x52000000, 0x53455455, 0x505F434E, 0x545F444F, 0x4E450000,
        0x554E4C49, 0x4E4B0000, 0x434F494E, 0x0, 0x454E5452, 0x595F5741, 0x49540000, 0x4348414C,
        0x4C454E47, 0x45520000, 0x4348414C, 0x4C454E47, 0x45525F4F, 0x4B000000, 0x454E5452, 0x59000000,
        0x454E5452, 0x595F4F4B, 0x0, 0x53494E47, 0x4C454348, 0x45434B00, 0x53494E47, 0x4C454348,
        0x45434B5F, 0x4F4B0000, 0x434F5552, 0x53450000, 0x434F5552, 0x53455F4F, 0x4B000000, 0x434F5552,
        0x53455F44, 0x41544100, 0x434F5552, 0x53455F44, 0x4154415F, 0x4F4B0000, 0x4D414348, 0x494E4500,
        0x4D414348, 0x494E455F, 0x4F4B0000, 0x434F4E46, 0x49470000, 0x434F4E46, 0x49475F4F, 0x4B000000,
        0x434F554E, 0x54455241, 0x444A5553, 0x54000000, 0x4C494E4B, 0x57414954, 0x0, 0x4C494E4B,
        0x57414954, 0x4F4B0000, 0x4C494E4B, 0x53454C00, 0x4C494E4B, 0x44454C49, 0x56455259, 0x53544152,
        0x54000000, 0x4C494E4B, 0x44454C49, 0x56455259, 0x0, 0x4C494E4B, 0x44454C49, 0x56455259,
        0x4F4B0000, 0x4C494E4B, 0x53454C4F, 0x4B000000, 0x434F5552, 0x53455649, 0x45570000, 0x434F5552,
        0x53455649, 0x45575F4F, 0x4B000000, 0x4C494E4B, 0x52455100, 0x4C494E4B, 0x5354414E, 0x44425900,
        0x4C494E4B, 0x4F4B0000, 0x4C494E4B, 0x0, 0x50415553, 0x45000000, 0x4552524F, 0x52000000
    },
    {
        lbl_8_data_7E50__fzgx_offset_0, lbl_8_data_7E54__fzgx_offset_0, lbl_8_data_7E60__fzgx_offset_0, lbl_8_data_7E6C__fzgx_offset_0, lbl_8_data_7E78__fzgx_offset_0, lbl_8_data_7E84__fzgx_offset_0, lbl_8_data_7E8C__fzgx_offset_0, lbl_8_data_7E94__fzgx_offset_0,
        lbl_8_data_7E9C__fzgx_offset_0, lbl_8_data_7EA4__fzgx_offset_0, lbl_8_data_7EB0__fzgx_offset_0, lbl_8_data_7EC0__fzgx_offset_0, lbl_8_data_7ED0__fzgx_offset_0, lbl_8_data_7ED8__fzgx_offset_0, lbl_8_data_7EE0__fzgx_offset_0, lbl_8_data_7EEC__fzgx_offset_0,
        lbl_8_data_7EF8__fzgx_offset_0, lbl_8_data_7F08__fzgx_offset_0, lbl_8_data_7F10__fzgx_offset_0, lbl_8_data_7F1C__fzgx_offset_0, lbl_8_data_7F28__fzgx_offset_0, lbl_8_data_7F38__fzgx_offset_0, lbl_8_data_7F40__fzgx_offset_0, lbl_8_data_7F4C__fzgx_offset_0,
        lbl_8_data_7F58__fzgx_offset_0, lbl_8_data_7F68__fzgx_offset_0, lbl_8_data_7F70__fzgx_offset_0, lbl_8_data_7F7C__fzgx_offset_0, lbl_8_data_7F84__fzgx_offset_0, lbl_8_data_7F90__fzgx_offset_0, lbl_8_data_7FA0__fzgx_offset_0, lbl_8_data_7FAC__fzgx_offset_0,
        lbl_8_data_7FB8__fzgx_offset_0, lbl_8_data_7FC0__fzgx_offset_0, lbl_8_data_7FD4__fzgx_offset_0, lbl_8_data_7FE4__fzgx_offset_0, lbl_8_data_7FF4__fzgx_offset_0, lbl_8_data_8000__fzgx_offset_0, lbl_8_data_800C__fzgx_offset_0, lbl_8_data_801C__fzgx_offset_0,
        lbl_8_data_8024__fzgx_offset_0, lbl_8_data_8030__fzgx_offset_0, lbl_8_data_8038__fzgx_offset_0, lbl_8_data_8040__fzgx_offset_0, lbl_8_data_8048__fzgx_offset_0
    },
    {
        0x4F564552, 0x54414B45, 0x0, 0x4A554D50, 0x0, 0x454E454D, 0x59484954, 0x0,
        0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C,
        0x0, 0x4C415000
    },
    {
        lbl_8_data_8104__fzgx_offset_0, lbl_8_data_8110__fzgx_offset_0, lbl_8_data_8118__fzgx_offset_0, lbl_8_data_8124__fzgx_offset_0, lbl_8_data_812C__fzgx_offset_0, lbl_8_data_8138__fzgx_offset_0, lbl_8_data_8140__fzgx_offset_0, lbl_8_data_8148__fzgx_offset_0
    },
    {
        0x6D656E75, 0x0, 0x77617463, 0x68000000
    },
    {
        lbl_8_data_816C__fzgx_offset_0, fn_8_988C__fzgx_offset_0, fn_8_9B04__fzgx_offset_0, fn_8_9B40__fzgx_offset_0, lbl_8_data_8174__fzgx_offset_0, fn_8_8C48__fzgx_offset_0, fn_8_8E00__fzgx_offset_0, fn_8_8C80__fzgx_offset_0
    },
    {
        0x41434345, 0x4C455241, 0x544F520A, 0x0, 0x0, 0x8341834E, 0x835A838B, 0xA000000
    },
    {
        lbl_8_data_819C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81B0__fzgx_offset_0
    },
    {
        0x73706565, 0x64207570, 0x2E0A0000, 0x89C191AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_81D4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81E0__fzgx_offset_0
    },
    {
        0x41495220, 0x4252414B, 0x450A0000, 0x83478341, 0x8375838C, 0x815B834C, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_8208__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8214__fzgx_offset_0
    },
    {
        0x736C6F77, 0x20646F77, 0x6E2E0A00, 0x8CB891AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_823C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8248__fzgx_offset_0
    },
    {
        0x53544545, 0x52494E47, 0xA000000, 0x83588365, 0x8341838A, 0x8393834F, 0xA000000
    },
    {
        lbl_8_data_8270__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_827C__fzgx_offset_0
    },
    {
        0x436F6E74, 0x726F6C20, 0x796F7572, 0x206D6163, 0x68696E65, 0x20776974, 0x680A0000, 0x83588365,
        0x8341838A, 0x8393834F, 0x82C68341, 0x834E835A, 0x838B82C5, 0x837D8356, 0x839382F0, 0xA000000
    },
    {
        lbl_8_data_82A4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_82C0__fzgx_offset_0
    },
    {
        0x74686520, 0x73746565, 0x72696E67, 0x20776865, 0x656C2061, 0x6E642074, 0x68652061, 0x6363656C,
        0x65726174, 0x6F722E0A, 0x0, 0x83528393, 0x8367838D, 0x815B838B, 0x82B582C4, 0x82AD82BE,  /* fzgx-allow: A1 retail data bytes */
        0x82B382A2, 0x81420A00  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_82FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8328__fzgx_offset_0
    },
    {
        0x44415348, 0x20504C41, 0x54450A00, 0x835F8362, 0x83568385, 0x8376838C, 0x815B8367, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_835C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8368__fzgx_offset_0
    },
    {
        0x53706565, 0x64207769, 0x6C6C2074, 0x656D706F, 0x72617269, 0x6C792069, 0x6E637265, 0x6173650A,
        0x0, 0x92CA89DF, 0x82B782E9, 0x82C68358, 0x8373815B, 0x836882AA, 0x88EA8E9E, 0x934982C9,
        0x83418362, 0x837682B5, 0x82DC82B7, 0xA000000
    },
    {
        lbl_8_data_8394__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_83B8__fzgx_offset_0
    },
    {
        0x7768656E, 0x20706173, 0x73696E67, 0x206F7665, 0x72206120, 0x64617368, 0x20706C61, 0x74652E0A,
        0x0
    },
    {
        lbl_8_data_83FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0
    },
    {
        0x4E4F524D, 0x414C2054, 0x55524E0A, 0x0, 0x836D815B, 0x837D838B, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_8438__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8448__fzgx_offset_0
    },
    {
        0x436F726E, 0x6572696E, 0x67207769, 0x74682074, 0x68652073, 0x74656572, 0x696E672E, 0xA000000,
        0x83588365, 0x8341838A, 0x8393834F, 0x82BE82AF, 0x82CC8352, 0x815B8369, 0x838A8393, 0x834F82C5,  /* fzgx-allow: A1 retail data bytes */
        0x82B78142, 0xA000000
    },
    {
        lbl_8_data_8470__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8490__fzgx_offset_0
    },
    {
        0x534C4944, 0x45205455, 0x524E0A00, 0x83588389, 0x83438368, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_84D0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_84DC__fzgx_offset_0
    },
    {
        0x50756C6C, 0x20746865, 0x20706164, 0x646C6520, 0x7768696C, 0x6520636F, 0x726E6572, 0x696E672E,
        0xA000000, 0x8352815B, 0x8369838A, 0x8393834F, 0x928682C9, 0x83708368, 0x838B838C, 0x836F815B,
        0x82F088F8, 0x82AB82DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_8504__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8528__fzgx_offset_0
    },
    {
        0x44524946, 0x54205455, 0x524E0A00, 0x8368838A, 0x83748367, 0x835E815B, 0x83930A00
    }
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_738 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_856C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8578__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_8578 holds the same pointers */
#define fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_738 (*(struct { void *p_0[6]; } *)&lbl_8_data_8578.at_10)
#endif
static u32 fn_8_7C4C__fzgx_pool_data_lbl_8_data_85A0[24] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4272616B, 0x65206265, 0x666F7265, 0x20796F75, 0x20656E74, 0x65722074, 0x68652063, 0x75727665,
    0x20776974, 0x68207468, 0x65206163, 0x63656C65, 0x7261746F, 0x720A0000, 0x8352815B, 0x8369815B,
    0x82CC8EE8, 0x914F82C5, 0x8341834E, 0x835A838B, 0x82F093A5, 0x82F182BE, 0x82DC82DC, 0xA000000
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_7B0 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_85A0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_85D8__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_85D8 holds the same pointers */
#define fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_7B0 (*(struct { void *p_0[6]; } *)&lbl_8_data_85D8.at_28)
#endif
static u32 fn_8_7C4C__fzgx_pool_data_lbl_8_data_8618[23] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x73746570, 0x70656420, 0x6F6E2C20, 0x7468656E, 0x20747572, 0x6E207468, 0x65207374, 0x65657269,
    0x6E672077, 0x6865656C, 0x2E0A0000, 0x8375838C, 0x815B834C, 0x82F08C79, 0x82AD93A5, 0x82DD82C8,  /* fzgx-allow: A1 retail data bytes */
    0x82AA82E7, 0x83588365, 0x8341838A, 0x8393834F, 0x82F090D8, 0x82E882DC, 0x82B70A00
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_824 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_8618__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8644__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_8644 holds the same pointers */
#define fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_824 (*(struct { void *p_0[6]; } *)&lbl_8_data_8644.at_30)
#endif
#pragma section code_type ".fzgxpool"
static void fn_8_7C4C_fzgx_data_layout_lbl_8_data_7E50(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)&fn_8_7C4C_fzgx_pool_data_lbl_8_data_7E50;
    s = *(u8 *)&fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_738;
    s = *(u8 *)fn_8_7C4C__fzgx_pool_data_lbl_8_data_85A0;
    s = *(u8 *)&fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_7B0;
    s = *(u8 *)fn_8_7C4C__fzgx_pool_data_lbl_8_data_8618;
    s = *(u8 *)&fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_824;
}
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_7C4C_fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const unsigned long fn_8_7C4C_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_7C4C_fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_8_7C4C_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_7C4C_fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const unsigned long fn_8_7C4C_fzgx_pool_table4[5] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_7C4C_fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_8_7C4C_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
/* pool +0x60 (the fn_8_7C4C_Color8 literal) and +0x64 (0.3f) are first used by fn_8_7C4C itself */
#pragma section code_type ".text"

typedef struct {
    u8 r, g, b, a;
} fn_8_7C4C_Color8;



/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s32 fn_8_7C4C__fzgx_obj_lbl_8_bss_3D0;
#else
#define fn_8_7C4C__fzgx_obj_lbl_8_bss_3D0 (*(s32 *)((u8 *)&lbl_8_bss_3D0 + 0x0))
#endif
u32 fn_8_7C4C__fzgx_pool_lbl_8_bss_3D0_fill_3D4[91];
#ifdef __MWERKS__
u8 fn_8_7C4C__lbl_8_bss_540;
#else
FZGX_OWNER(lbl_8_bss_540);
#define fn_8_7C4C__lbl_8_bss_540 (*(u8 *)(lbl_8_bss_540__fzgx_owner + 0x0))
#endif
u8 fn_8_7C4C__fzgx_pool_lbl_8_bss_3D0_gap_541;
u16 fn_8_7C4C__fzgx_pool_lbl_8_bss_3D0_gap_541_fill_542;
#ifdef __MWERKS__
u32 fn_8_7C4C__lbl_8_bss_544[3];
#else
FZGX_OWNER(lbl_8_bss_544);
#define fn_8_7C4C__lbl_8_bss_544 (*(u32 (*)[3])(lbl_8_bss_544__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_7C4C__fzgx_obj_lbl_8_bss_550;
#else
/* only an unused layout primer takes its address: the offset is the PowerPC one, not a host member */
FZGX_OWNER(lbl_8_bss_550);
#define fn_8_7C4C__fzgx_obj_lbl_8_bss_550 (*(u32 *)(lbl_8_bss_550__fzgx_owner + 0x0))
#endif

#pragma section code_type ".fzgxpool"
static void fn_8_7C4C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_8_7C4C__fzgx_obj_lbl_8_bss_3D0;
    s = *(u8 *)&fn_8_7C4C__fzgx_pool_lbl_8_bss_3D0_fill_3D4;
    s = fn_8_7C4C__lbl_8_bss_540;
    s = *(u8 *)&fn_8_7C4C__fzgx_pool_lbl_8_bss_3D0_gap_541;
    s = *(u8 *)&fn_8_7C4C__fzgx_pool_lbl_8_bss_3D0_gap_541_fill_542;
    s = *(u8 *)&fn_8_7C4C__lbl_8_bss_544;
    s = *(u8 *)&fn_8_7C4C__fzgx_obj_lbl_8_bss_550;
}
#pragma section code_type ".text"

void fn_8_7C4C(void)
{
    fn_8_7C4C_Color8 arg;
    f32 t;
    s32 x;

    if ((s32)lbl_8_bss_3CC == (s32)fn_8_7C4C__fzgx_obj_lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9120900);
    }
    if ((s32)lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)(s32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if ((s32)lbl_8_bss_3CC > (s32)fn_8_7C4C__fzgx_obj_lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(s32)(fn_8_7C4C__fzgx_obj_lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    fn_1_49410();
    t = (1.0f - t) * (1.0f - t);
    fn_1_495B0(0x80000000);
    fn_1_49590(0.3f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(t);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C((const char *)fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_738.p_0[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(((const char **)(((u8 *)&fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_7B0)))[lbl_801A66B4]);
    fn_1_4AE0C(((const char **)(((u8 *)&fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_824)))[lbl_801A66B4]);
    {
        /* alpha starts at 0 in the retail literal (0xFFFFFF00) and is filled from the fade */
        fn_8_7C4C_Color8 color = { 0xFF, 0xFF, 0xFF, 0x00 };
        color.a = 255.0f * t;
        arg = color;
        fn_1_4D0D4(&arg, 20.0f);
    }
}
/* fzgx:end fn_8_7C4C */

/* fzgx:begin fn_8_7EFC */


typedef struct { u8 r, g, b, a; } fn_8_7EFC_Color;
#ifdef __MWERKS__
typedef struct { u8 pad[0x854]; const char *a[24]; const char *b[27]; const char *c[11]; } fn_8_7EFC_TextData;
#else
/* the three text tables of the retail data, by pointer (retail reaches them as lbl_8_data_7E50 + offset) */
typedef struct { const char **a; const char **b; const char **c; } fn_8_7EFC_TextData;
#endif
#ifdef __MWERKS__
extern void pool_f32(f32);
extern void pool_f64(f64);

/* Primers: reproduce the TU's shared literal pool layout (lbl_8_rodata_160). */
#pragma push
#pragma force_active on
#pragma section code_type ".fzgxpool"
void fn_8_7EFC_shared_pool_primer(s32 n) {
    pool_f64(15.0);
    pool_f32(320.0f);
    pool_f32(640.0f);
    pool_f64(1.0);
    pool_f32(150.0f);
    pool_f32(0.1f);
    pool_f32(20.0f);
    pool_f32(0.8333333f);
    pool_f64(4503601774854144.0);
}
void fn_8_7EFC_shared_pool_primer_b(void) {
    { fn_8_7EFC_Color white = {255, 255, 255, 0}; fn_1_4D0D4(&white, 20.0f); }
    pool_f32(0.0f);
    pool_f32(1.0f);
    pool_f32(0.5f);
    pool_f32(0.09f);
    pool_f32(5.0f);
    pool_f32(255.0f);
}
void fn_8_7EFC_shared_pool_primer_c(void) {
    struct { fn_8_7EFC_Color first[6]; f32 scale; } colors = {
        {{255, 255, 255, 0}, {255, 255, 255, 0}, {255, 255, 255, 0},
         {255, 255, 255, 0}, {255, 255, 255, 0}, {255, 255, 255, 0}},
        0.3f
    };
    fn_1_4D0D4(&colors, 20.0f);
}
#pragma pop
#endif

#pragma push
#pragma opt_lifetimes off
void fn_8_7EFC(void) {
    s32 x;
    f32 t;
    f32 alpha;
#ifdef __MWERKS__
    fn_8_7EFC_TextData *data = (fn_8_7EFC_TextData *)&lbl_8_data_7E50;
#else
    fn_8_7EFC_TextData host_data = { (const char **)&lbl_8_data_8698.at_C, (const char **)&lbl_8_data_86E8.at_1C, (const char **)&lbl_8_data_874C.at_24 };
    fn_8_7EFC_TextData *data = &host_data;
#endif
    fn_8_7EFC_Color color;
    if ((s32)lbl_8_bss_3CC == (s32)lbl_8_bss_3D0.unk_0 - 1)
        fn_1_A2D84(0xA9120100);
    if ((s32)lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)(s32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if ((s32)lbl_8_bss_3CC > (s32)lbl_8_bss_3D0.unk_0 - 15.0) {
        t = 1.0 - (f32)((s32)lbl_8_bss_3D0.unk_0 - (s32)lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) fn_1_4955C(1.0f, 1.0f);
    else fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    /* the table address is held in its own value so the lookup stays an indexed load */
    { const char *text = (const char *)data->a; text = ((const char **)text)[lbl_801A66B4]; fn_1_4AE0C(text); }
    fn_1_49738(0);
    { const char *text = (const char *)data->b; text = ((const char **)text)[lbl_801A66B4]; fn_1_4AE0C(text); }
    { const char *text = (const char *)data->c; text = ((const char **)text)[lbl_801A66B4]; fn_1_4AE0C(text); }
    {
        fn_8_7EFC_Color white = {255, 255, 255, 0};
        white.a = (255.0f * alpha);
        color = white;
        fn_1_4D0D4(&color, 20.0f);
    }
}
#pragma pop
/* fzgx:end fn_8_7EFC */

/* fzgx:begin fn_8_81AC */


typedef struct { u8 r, g, b, a; } Color8;



#pragma section code_type ".fzgxpool"
void fn_8_81AC_primerA(f64 *d, f32 *f, s32 i) {
    d[0] = 15.0;
    f[0] = 320.0f;
    f[1] = 640.0f;
    d[1] = 1.0;
    f[2] = 150.0f;
    f[3] = 0.1f;
    f[4] = 20.0f;
    f[5] = 0.8333333f;
    f[6] = i;
}
static const u32 fn_8_81AC__fzgx_pool_table81AC_b0[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep81AC_b0(void) { const u32 *volatile cp; cp = fn_8_81AC__fzgx_pool_table81AC_b0; }  /* fzgx-allow: S2 pool primer sink */
void fn_8_81AC_primerB(f32 *f) {
    f[0] = 0.0f;
    f[1] = 1.0f;
    f[2] = 0.5f;
    f[3] = 0.09f;
    f[4] = 5.0f;
    f[5] = 255.0f;
}
static const u32 fn_8_81AC__fzgx_pool_table81AC_mid[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep81AC_mid(void) { const u32 *volatile cp; cp = fn_8_81AC__fzgx_pool_table81AC_mid; }  /* fzgx-allow: S2 pool primer sink */
void fn_8_81AC_primerC(f32 *f) {
    f[0] = 0.3f;
}
static const u32 fn_8_81AC__fzgx_pool_table81AC_tail[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep81AC_tail(void) { const u32 *volatile cp; cp = fn_8_81AC__fzgx_pool_table81AC_tail; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
void fn_8_81AC(void) {
    f32 t;
    f32 alpha;
    s32 x;
    if ((s32)lbl_8_bss_3CC == (s32)(lbl_8_bss_3D0.unk_0 - 1)) {
        fn_1_A2D84(0xA9120C00);
    }
    if ((s32)lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)(s32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if ((s32)lbl_8_bss_3CC > (s32)lbl_8_bss_3D0.unk_0 - 15.0) {
        t = 1.0 - (f32)(s32)(lbl_8_bss_3D0.unk_0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_4AE0C(((const char **)lbl_8_data_87DC)[lbl_801A66B4]);
    fn_1_4AE0C(((const char **)lbl_8_data_8840)[lbl_801A66B4]);
    {
        Color8 c2;
        Color8 init = { 0xFF, 0xFF, 0xFF, 0x00 };
        init.a = 255.0f * alpha;
        c2 = init;
        fn_1_4D0D4(&c2, 20.0f);
    }
    if ((s32)lbl_8_bss_3CC < 240 && (s32)lbl_8_bss_3CC > 0) {
        fn_8_CC4C(505, 394);
    }
}
/* fzgx:end fn_8_81AC */

/* fzgx:begin fn_8_8440 */


typedef struct { u8 r,g,b,a; } fn_8_8440_Color;
#ifdef __MWERKS__
typedef struct { u8 pad[0xa2c]; const char *a[21]; const char *b[11]; const char *c[11]; } fn_8_8440_TextData;
#else
/* the three text tables of the retail data, by pointer (retail reaches them as lbl_8_data_7E50 + offset) */
typedef struct { const char **a; const char **b; const char **c; } fn_8_8440_TextData;
#endif
#ifdef __MWERKS__
extern void pool_f32(f32);
extern void pool_f64(f64);
#pragma push
#pragma force_active on
#pragma section code_type ".fzgxpool"
void fn_8_8440_shared_pool_primer(s32 n) {
    pool_f64(15.0);
    pool_f32(320.0f);
    pool_f32(640.0f);
    pool_f64(1.0);
    pool_f32(150.0f);
    pool_f32(0.1f);
    pool_f32(20.0f);
    pool_f32(0.8333333f);
    pool_f64(4503601774854144.0);
}
void fn_8_8440_shared_pool_primer_b(void) {
    { fn_8_8440_Color white = {255,255,255,0}; fn_1_4D0D4(&white,20.0f); }
    pool_f32(0.0f);
    pool_f32(1.0f);
    pool_f32(0.5f);
    pool_f32(0.09f);
    pool_f32(5.0f);
    pool_f32(255.0f);
}
void fn_8_8440_shared_pool_primer_c(void) {
    struct { fn_8_8440_Color first[6]; f32 scale; fn_8_8440_Color last[2]; } colors = {
        {{255,255,255,0}, {255,255,255,0}, {255,255,255,0},
         {255,255,255,0}, {255,255,255,0}, {255,255,255,0}},
        0.3f, {{255,255,255,0}, {255,255,255,0}}
    };
    fn_1_4D0D4(&colors,20.0f);
}
#pragma pop
#endif
#pragma push
#pragma opt_lifetimes off
void fn_8_8440(void) {
    s32 x;
    f32 t;
    f32 alpha;
#ifdef __MWERKS__
    fn_8_8440_TextData *data = (fn_8_8440_TextData *)&lbl_8_data_7E50;
#else
    fn_8_8440_TextData host_data = { (const char **)&lbl_8_data_8868.at_14, (const char **)&lbl_8_data_88AC.at_24, (const char **)&lbl_8_data_88E8.at_14 };
    fn_8_8440_TextData *data = &host_data;
#endif
    fn_8_8440_Color color;
    if ((s32)lbl_8_bss_3CC == (s32)lbl_8_bss_3D0.unk_0 - 1)
        fn_1_A2D84(0xA9120200);
    if ((s32)lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)(s32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if ((s32)lbl_8_bss_3CC > (s32)lbl_8_bss_3D0.unk_0 - 15.0) {
        t = 1.0 - (f32)((s32)lbl_8_bss_3D0.unk_0 - (s32)lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f-t)*(1.0f-t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x,150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) fn_1_4955C(1.0f,1.0f);
    else fn_1_4955C(0.8333333f,0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    { const char *text = (const char *)data->a; text = ((const char **)text)[lbl_801A66B4]; fn_1_4AE0C(text); }
    fn_1_49738(0);
    { const char *text = (const char *)data->b; text = ((const char **)text)[lbl_801A66B4]; fn_1_4AE0C(text); }
    { const char *text = (const char *)data->c; text = ((const char **)text)[lbl_801A66B4]; fn_1_4AE0C(text); }
    {
        fn_8_8440_Color white = {255,255,255,0};
        white.a = (255.0f*alpha);
        color = white;
        fn_1_4D0D4(&color,20.0f);
    }
    fn_8_CC4C(505,394);
}
#pragma pop
/* fzgx:end fn_8_8440 */

/* fzgx:begin fn_8_86FC */


typedef struct { u8 r,g,b,a; } fn_8_86FC_Color;
#ifdef __MWERKS__
extern u8 fn_8_8C48__fzgx_offset_0[];
extern u8 fn_8_8C80__fzgx_offset_0[];
extern u8 fn_8_8E00__fzgx_offset_0[];
extern u8 fn_8_988C__fzgx_offset_0[];
extern u8 fn_8_9B04__fzgx_offset_0[];
extern u8 fn_8_9B40__fzgx_offset_0[];
extern u8 lbl_8_data_7E50__fzgx_offset_0[];
extern u8 lbl_8_data_7E54__fzgx_offset_0[];
extern u8 lbl_8_data_7E60__fzgx_offset_0[];
extern u8 lbl_8_data_7E6C__fzgx_offset_0[];
extern u8 lbl_8_data_7E78__fzgx_offset_0[];
extern u8 lbl_8_data_7E84__fzgx_offset_0[];
extern u8 lbl_8_data_7E8C__fzgx_offset_0[];
extern u8 lbl_8_data_7E94__fzgx_offset_0[];
extern u8 lbl_8_data_7E9C__fzgx_offset_0[];
extern u8 lbl_8_data_7EA4__fzgx_offset_0[];
extern u8 lbl_8_data_7EB0__fzgx_offset_0[];
extern u8 lbl_8_data_7EC0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED8__fzgx_offset_0[];
extern u8 lbl_8_data_7EE0__fzgx_offset_0[];
extern u8 lbl_8_data_7EEC__fzgx_offset_0[];
extern u8 lbl_8_data_7EF8__fzgx_offset_0[];
extern u8 lbl_8_data_7F08__fzgx_offset_0[];
extern u8 lbl_8_data_7F10__fzgx_offset_0[];
extern u8 lbl_8_data_7F1C__fzgx_offset_0[];
extern u8 lbl_8_data_7F28__fzgx_offset_0[];
extern u8 lbl_8_data_7F38__fzgx_offset_0[];
extern u8 lbl_8_data_7F40__fzgx_offset_0[];
extern u8 lbl_8_data_7F4C__fzgx_offset_0[];
extern u8 lbl_8_data_7F58__fzgx_offset_0[];
extern u8 lbl_8_data_7F68__fzgx_offset_0[];
extern u8 lbl_8_data_7F70__fzgx_offset_0[];
extern u8 lbl_8_data_7F7C__fzgx_offset_0[];
extern u8 lbl_8_data_7F84__fzgx_offset_0[];
extern u8 lbl_8_data_7F90__fzgx_offset_0[];
extern u8 lbl_8_data_7FA0__fzgx_offset_0[];
extern u8 lbl_8_data_7FAC__fzgx_offset_0[];
extern u8 lbl_8_data_7FB8__fzgx_offset_0[];
extern u8 lbl_8_data_7FC0__fzgx_offset_0[];
extern u8 lbl_8_data_7FD4__fzgx_offset_0[];
extern u8 lbl_8_data_7FE4__fzgx_offset_0[];
extern u8 lbl_8_data_7FF4__fzgx_offset_0[];
extern u8 lbl_8_data_8000__fzgx_offset_0[];
extern u8 lbl_8_data_800C__fzgx_offset_0[];
extern u8 lbl_8_data_801C__fzgx_offset_0[];
extern u8 lbl_8_data_8024__fzgx_offset_0[];
extern u8 lbl_8_data_8030__fzgx_offset_0[];
extern u8 lbl_8_data_8038__fzgx_offset_0[];
extern u8 lbl_8_data_8040__fzgx_offset_0[];
extern u8 lbl_8_data_8048__fzgx_offset_0[];
extern u8 lbl_8_data_8104__fzgx_offset_0[];
extern u8 lbl_8_data_8110__fzgx_offset_0[];
extern u8 lbl_8_data_8118__fzgx_offset_0[];
extern u8 lbl_8_data_8124__fzgx_offset_0[];
extern u8 lbl_8_data_812C__fzgx_offset_0[];
extern u8 lbl_8_data_8138__fzgx_offset_0[];
extern u8 lbl_8_data_8140__fzgx_offset_0[];
extern u8 lbl_8_data_8148__fzgx_offset_0[];
extern u8 lbl_8_data_816C__fzgx_offset_0[];
extern u8 lbl_8_data_8174__fzgx_offset_0[];
extern u8 lbl_8_data_819C__fzgx_offset_0[];
extern u8 lbl_8_data_81AC__fzgx_offset_0[];
extern u8 lbl_8_data_81B0__fzgx_offset_0[];
extern u8 lbl_8_data_81D4__fzgx_offset_0[];
extern u8 lbl_8_data_81E0__fzgx_offset_0[];
extern u8 lbl_8_data_8208__fzgx_offset_0[];
extern u8 lbl_8_data_8214__fzgx_offset_0[];
extern u8 lbl_8_data_823C__fzgx_offset_0[];
extern u8 lbl_8_data_8248__fzgx_offset_0[];
extern u8 lbl_8_data_8270__fzgx_offset_0[];
extern u8 lbl_8_data_827C__fzgx_offset_0[];
extern u8 lbl_8_data_82A4__fzgx_offset_0[];
extern u8 lbl_8_data_82C0__fzgx_offset_0[];
extern u8 lbl_8_data_82FC__fzgx_offset_0[];
extern u8 lbl_8_data_8328__fzgx_offset_0[];
extern u8 lbl_8_data_835C__fzgx_offset_0[];
extern u8 lbl_8_data_8368__fzgx_offset_0[];
extern u8 lbl_8_data_8394__fzgx_offset_0[];
extern u8 lbl_8_data_83B8__fzgx_offset_0[];
extern u8 lbl_8_data_83FC__fzgx_offset_0[];
extern u8 lbl_8_data_8438__fzgx_offset_0[];
extern u8 lbl_8_data_8448__fzgx_offset_0[];
extern u8 lbl_8_data_8470__fzgx_offset_0[];
extern u8 lbl_8_data_8490__fzgx_offset_0[];
extern u8 lbl_8_data_84D0__fzgx_offset_0[];
extern u8 lbl_8_data_84DC__fzgx_offset_0[];
extern u8 lbl_8_data_8504__fzgx_offset_0[];
extern u8 lbl_8_data_8528__fzgx_offset_0[];
extern u8 lbl_8_data_856C__fzgx_offset_0[];
extern u8 lbl_8_data_8578__fzgx_offset_0[];
extern u8 lbl_8_data_85A0__fzgx_offset_0[];
extern u8 lbl_8_data_85D8__fzgx_offset_0[];
extern u8 lbl_8_data_8618__fzgx_offset_0[];
extern u8 lbl_8_data_8644__fzgx_offset_0[];
extern u8 lbl_8_data_868C__fzgx_offset_0[];
extern u8 lbl_8_data_8698__fzgx_offset_0[];
extern u8 lbl_8_data_86BC__fzgx_offset_0[];
extern u8 lbl_8_data_86E8__fzgx_offset_0[];
extern u8 lbl_8_data_871C__fzgx_offset_0[];
extern u8 lbl_8_data_874C__fzgx_offset_0[];
extern u8 lbl_8_data_8788__fzgx_offset_0[];
extern u8 lbl_8_data_87B4__fzgx_offset_0[];
extern u8 lbl_8_data_87F4__fzgx_offset_0[];
extern u8 lbl_8_data_881C__fzgx_offset_0[];
extern u8 lbl_8_data_8858__fzgx_offset_0[];
extern u8 lbl_8_data_8868__fzgx_offset_0[];
extern u8 lbl_8_data_8894__fzgx_offset_0[];
extern u8 lbl_8_data_88AC__fzgx_offset_0[];
extern u8 lbl_8_data_88E8__fzgx_offset_0[];
extern u8 lbl_8_data_8914__fzgx_offset_0[];
extern u8 lbl_8_data_891C__fzgx_offset_0[];
extern u8 lbl_8_data_893C__fzgx_offset_0[];
extern u8 lbl_8_data_8958__fzgx_offset_0[];
extern u8 lbl_8_data_898C__fzgx_offset_0[];
extern u8 lbl_8_data_89B0__fzgx_offset_0[];
#else
FZGX_OWNER(fn_8_8C48);
FZGX_OWNER(fn_8_8C80);
FZGX_OWNER(fn_8_8E00);
FZGX_OWNER(fn_8_988C);
FZGX_OWNER(fn_8_9B04);
FZGX_OWNER(fn_8_9B40);
FZGX_OWNER(lbl_8_data_7E50);
FZGX_OWNER(lbl_8_data_7E54);
FZGX_OWNER(lbl_8_data_7E60);
FZGX_OWNER(lbl_8_data_7E6C);
FZGX_OWNER(lbl_8_data_7E78);
FZGX_OWNER(lbl_8_data_7E84);
FZGX_OWNER(lbl_8_data_7E8C);
FZGX_OWNER(lbl_8_data_7E94);
FZGX_OWNER(lbl_8_data_7E9C);
FZGX_OWNER(lbl_8_data_7EA4);
FZGX_OWNER(lbl_8_data_7EB0);
FZGX_OWNER(lbl_8_data_7EC0);
FZGX_OWNER(lbl_8_data_7ED0);
FZGX_OWNER(lbl_8_data_7ED8);
FZGX_OWNER(lbl_8_data_7EE0);
FZGX_OWNER(lbl_8_data_7EEC);
FZGX_OWNER(lbl_8_data_7EF8);
FZGX_OWNER(lbl_8_data_7F08);
FZGX_OWNER(lbl_8_data_7F10);
FZGX_OWNER(lbl_8_data_7F1C);
FZGX_OWNER(lbl_8_data_7F28);
FZGX_OWNER(lbl_8_data_7F38);
FZGX_OWNER(lbl_8_data_7F40);
FZGX_OWNER(lbl_8_data_7F4C);
FZGX_OWNER(lbl_8_data_7F58);
FZGX_OWNER(lbl_8_data_7F68);
FZGX_OWNER(lbl_8_data_7F70);
FZGX_OWNER(lbl_8_data_7F7C);
FZGX_OWNER(lbl_8_data_7F84);
FZGX_OWNER(lbl_8_data_7F90);
FZGX_OWNER(lbl_8_data_7FA0);
FZGX_OWNER(lbl_8_data_7FAC);
FZGX_OWNER(lbl_8_data_7FB8);
FZGX_OWNER(lbl_8_data_7FC0);
FZGX_OWNER(lbl_8_data_7FD4);
FZGX_OWNER(lbl_8_data_7FE4);
FZGX_OWNER(lbl_8_data_7FF4);
FZGX_OWNER(lbl_8_data_8000);
FZGX_OWNER(lbl_8_data_800C);
FZGX_OWNER(lbl_8_data_801C);
FZGX_OWNER(lbl_8_data_8024);
FZGX_OWNER(lbl_8_data_8030);
FZGX_OWNER(lbl_8_data_8038);
FZGX_OWNER(lbl_8_data_8040);
FZGX_OWNER(lbl_8_data_8048);
FZGX_OWNER(lbl_8_data_8104);
FZGX_OWNER(lbl_8_data_8110);
FZGX_OWNER(lbl_8_data_8118);
FZGX_OWNER(lbl_8_data_8124);
FZGX_OWNER(lbl_8_data_812C);
FZGX_OWNER(lbl_8_data_8138);
FZGX_OWNER(lbl_8_data_8140);
FZGX_OWNER(lbl_8_data_8148);
FZGX_OWNER(lbl_8_data_816C);
FZGX_OWNER(lbl_8_data_8174);
FZGX_OWNER(lbl_8_data_819C);
FZGX_OWNER(lbl_8_data_81AC);
FZGX_OWNER(lbl_8_data_81B0);
FZGX_OWNER(lbl_8_data_81D4);
FZGX_OWNER(lbl_8_data_81E0);
FZGX_OWNER(lbl_8_data_8208);
FZGX_OWNER(lbl_8_data_8214);
FZGX_OWNER(lbl_8_data_823C);
FZGX_OWNER(lbl_8_data_8248);
FZGX_OWNER(lbl_8_data_8270);
FZGX_OWNER(lbl_8_data_827C);
FZGX_OWNER(lbl_8_data_82A4);
FZGX_OWNER(lbl_8_data_82C0);
FZGX_OWNER(lbl_8_data_82FC);
FZGX_OWNER(lbl_8_data_8328);
FZGX_OWNER(lbl_8_data_835C);
FZGX_OWNER(lbl_8_data_8368);
FZGX_OWNER(lbl_8_data_8394);
FZGX_OWNER(lbl_8_data_83B8);
FZGX_OWNER(lbl_8_data_83FC);
FZGX_OWNER(lbl_8_data_8438);
FZGX_OWNER(lbl_8_data_8448);
FZGX_OWNER(lbl_8_data_8470);
FZGX_OWNER(lbl_8_data_8490);
FZGX_OWNER(lbl_8_data_84D0);
FZGX_OWNER(lbl_8_data_84DC);
FZGX_OWNER(lbl_8_data_8504);
FZGX_OWNER(lbl_8_data_8528);
FZGX_OWNER(lbl_8_data_856C);
FZGX_OWNER(lbl_8_data_8578);
FZGX_OWNER(lbl_8_data_85A0);
FZGX_OWNER(lbl_8_data_85D8);
FZGX_OWNER(lbl_8_data_8618);
FZGX_OWNER(lbl_8_data_8644);
FZGX_OWNER(lbl_8_data_868C);
FZGX_OWNER(lbl_8_data_8698);
FZGX_OWNER(lbl_8_data_86BC);
FZGX_OWNER(lbl_8_data_86E8);
FZGX_OWNER(lbl_8_data_871C);
FZGX_OWNER(lbl_8_data_874C);
FZGX_OWNER(lbl_8_data_8788);
FZGX_OWNER(lbl_8_data_87B4);
FZGX_OWNER(lbl_8_data_87F4);
FZGX_OWNER(lbl_8_data_881C);
FZGX_OWNER(lbl_8_data_8858);
FZGX_OWNER(lbl_8_data_8868);
FZGX_OWNER(lbl_8_data_8894);
FZGX_OWNER(lbl_8_data_88AC);
FZGX_OWNER(lbl_8_data_88E8);
FZGX_OWNER(lbl_8_data_8914);
FZGX_OWNER(lbl_8_data_891C);
FZGX_OWNER(lbl_8_data_893C);
FZGX_OWNER(lbl_8_data_8958);
FZGX_OWNER(lbl_8_data_898C);
FZGX_OWNER(lbl_8_data_89B0);
#define fn_8_8C48__fzgx_offset_0 ((u8 *)(fn_8_8C48__fzgx_owner + 0x0))
#define fn_8_8C80__fzgx_offset_0 ((u8 *)(fn_8_8C80__fzgx_owner + 0x0))
#define fn_8_8E00__fzgx_offset_0 ((u8 *)(fn_8_8E00__fzgx_owner + 0x0))
#define fn_8_988C__fzgx_offset_0 ((u8 *)(fn_8_988C__fzgx_owner + 0x0))
#define fn_8_9B04__fzgx_offset_0 ((u8 *)(fn_8_9B04__fzgx_owner + 0x0))
#define fn_8_9B40__fzgx_offset_0 ((u8 *)(fn_8_9B40__fzgx_owner + 0x0))
#define lbl_8_data_7E50__fzgx_offset_0 ((u8 *)(lbl_8_data_7E50__fzgx_owner + 0x0))
#define lbl_8_data_7E54__fzgx_offset_0 ((u8 *)(lbl_8_data_7E54__fzgx_owner + 0x0))
#define lbl_8_data_7E60__fzgx_offset_0 ((u8 *)(lbl_8_data_7E60__fzgx_owner + 0x0))
#define lbl_8_data_7E6C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E6C__fzgx_owner + 0x0))
#define lbl_8_data_7E78__fzgx_offset_0 ((u8 *)(lbl_8_data_7E78__fzgx_owner + 0x0))
#define lbl_8_data_7E84__fzgx_offset_0 ((u8 *)(lbl_8_data_7E84__fzgx_owner + 0x0))
#define lbl_8_data_7E8C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E8C__fzgx_owner + 0x0))
#define lbl_8_data_7E94__fzgx_offset_0 ((u8 *)(lbl_8_data_7E94__fzgx_owner + 0x0))
#define lbl_8_data_7E9C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E9C__fzgx_owner + 0x0))
#define lbl_8_data_7EA4__fzgx_offset_0 ((u8 *)(lbl_8_data_7EA4__fzgx_owner + 0x0))
#define lbl_8_data_7EB0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EB0__fzgx_owner + 0x0))
#define lbl_8_data_7EC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EC0__fzgx_owner + 0x0))
#define lbl_8_data_7ED0__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED0__fzgx_owner + 0x0))
#define lbl_8_data_7ED8__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED8__fzgx_owner + 0x0))
#define lbl_8_data_7EE0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EE0__fzgx_owner + 0x0))
#define lbl_8_data_7EEC__fzgx_offset_0 ((u8 *)(lbl_8_data_7EEC__fzgx_owner + 0x0))
#define lbl_8_data_7EF8__fzgx_offset_0 ((u8 *)(lbl_8_data_7EF8__fzgx_owner + 0x0))
#define lbl_8_data_7F08__fzgx_offset_0 ((u8 *)(lbl_8_data_7F08__fzgx_owner + 0x0))
#define lbl_8_data_7F10__fzgx_offset_0 ((u8 *)(lbl_8_data_7F10__fzgx_owner + 0x0))
#define lbl_8_data_7F1C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F1C__fzgx_owner + 0x0))
#define lbl_8_data_7F28__fzgx_offset_0 ((u8 *)(lbl_8_data_7F28__fzgx_owner + 0x0))
#define lbl_8_data_7F38__fzgx_offset_0 ((u8 *)(lbl_8_data_7F38__fzgx_owner + 0x0))
#define lbl_8_data_7F40__fzgx_offset_0 ((u8 *)(lbl_8_data_7F40__fzgx_owner + 0x0))
#define lbl_8_data_7F4C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F4C__fzgx_owner + 0x0))
#define lbl_8_data_7F58__fzgx_offset_0 ((u8 *)(lbl_8_data_7F58__fzgx_owner + 0x0))
#define lbl_8_data_7F68__fzgx_offset_0 ((u8 *)(lbl_8_data_7F68__fzgx_owner + 0x0))
#define lbl_8_data_7F70__fzgx_offset_0 ((u8 *)(lbl_8_data_7F70__fzgx_owner + 0x0))
#define lbl_8_data_7F7C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F7C__fzgx_owner + 0x0))
#define lbl_8_data_7F84__fzgx_offset_0 ((u8 *)(lbl_8_data_7F84__fzgx_owner + 0x0))
#define lbl_8_data_7F90__fzgx_offset_0 ((u8 *)(lbl_8_data_7F90__fzgx_owner + 0x0))
#define lbl_8_data_7FA0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FA0__fzgx_owner + 0x0))
#define lbl_8_data_7FAC__fzgx_offset_0 ((u8 *)(lbl_8_data_7FAC__fzgx_owner + 0x0))
#define lbl_8_data_7FB8__fzgx_offset_0 ((u8 *)(lbl_8_data_7FB8__fzgx_owner + 0x0))
#define lbl_8_data_7FC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FC0__fzgx_owner + 0x0))
#define lbl_8_data_7FD4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FD4__fzgx_owner + 0x0))
#define lbl_8_data_7FE4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FE4__fzgx_owner + 0x0))
#define lbl_8_data_7FF4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FF4__fzgx_owner + 0x0))
#define lbl_8_data_8000__fzgx_offset_0 ((u8 *)(lbl_8_data_8000__fzgx_owner + 0x0))
#define lbl_8_data_800C__fzgx_offset_0 ((u8 *)(lbl_8_data_800C__fzgx_owner + 0x0))
#define lbl_8_data_801C__fzgx_offset_0 ((u8 *)(lbl_8_data_801C__fzgx_owner + 0x0))
#define lbl_8_data_8024__fzgx_offset_0 ((u8 *)(lbl_8_data_8024__fzgx_owner + 0x0))
#define lbl_8_data_8030__fzgx_offset_0 ((u8 *)(lbl_8_data_8030__fzgx_owner + 0x0))
#define lbl_8_data_8038__fzgx_offset_0 ((u8 *)(lbl_8_data_8038__fzgx_owner + 0x0))
#define lbl_8_data_8040__fzgx_offset_0 ((u8 *)(lbl_8_data_8040__fzgx_owner + 0x0))
#define lbl_8_data_8048__fzgx_offset_0 ((u8 *)(lbl_8_data_8048__fzgx_owner + 0x0))
#define lbl_8_data_8104__fzgx_offset_0 ((u8 *)(lbl_8_data_8104__fzgx_owner + 0x0))
#define lbl_8_data_8110__fzgx_offset_0 ((u8 *)(lbl_8_data_8110__fzgx_owner + 0x0))
#define lbl_8_data_8118__fzgx_offset_0 ((u8 *)(lbl_8_data_8118__fzgx_owner + 0x0))
#define lbl_8_data_8124__fzgx_offset_0 ((u8 *)(lbl_8_data_8124__fzgx_owner + 0x0))
#define lbl_8_data_812C__fzgx_offset_0 ((u8 *)(lbl_8_data_812C__fzgx_owner + 0x0))
#define lbl_8_data_8138__fzgx_offset_0 ((u8 *)(lbl_8_data_8138__fzgx_owner + 0x0))
#define lbl_8_data_8140__fzgx_offset_0 ((u8 *)(lbl_8_data_8140__fzgx_owner + 0x0))
#define lbl_8_data_8148__fzgx_offset_0 ((u8 *)(lbl_8_data_8148__fzgx_owner + 0x0))
#define lbl_8_data_816C__fzgx_offset_0 ((u8 *)(lbl_8_data_816C__fzgx_owner + 0x0))
#define lbl_8_data_8174__fzgx_offset_0 ((u8 *)(lbl_8_data_8174__fzgx_owner + 0x0))
#define lbl_8_data_819C__fzgx_offset_0 ((u8 *)(lbl_8_data_819C__fzgx_owner + 0x0))
#define lbl_8_data_81AC__fzgx_offset_0 ((u8 *)(lbl_8_data_81AC__fzgx_owner + 0x0))
#define lbl_8_data_81B0__fzgx_offset_0 ((u8 *)(lbl_8_data_81B0__fzgx_owner + 0x0))
#define lbl_8_data_81D4__fzgx_offset_0 ((u8 *)(lbl_8_data_81D4__fzgx_owner + 0x0))
#define lbl_8_data_81E0__fzgx_offset_0 ((u8 *)(lbl_8_data_81E0__fzgx_owner + 0x0))
#define lbl_8_data_8208__fzgx_offset_0 ((u8 *)(lbl_8_data_8208__fzgx_owner + 0x0))
#define lbl_8_data_8214__fzgx_offset_0 ((u8 *)(lbl_8_data_8214__fzgx_owner + 0x0))
#define lbl_8_data_823C__fzgx_offset_0 ((u8 *)(lbl_8_data_823C__fzgx_owner + 0x0))
#define lbl_8_data_8248__fzgx_offset_0 ((u8 *)(lbl_8_data_8248__fzgx_owner + 0x0))
#define lbl_8_data_8270__fzgx_offset_0 ((u8 *)(lbl_8_data_8270__fzgx_owner + 0x0))
#define lbl_8_data_827C__fzgx_offset_0 ((u8 *)(lbl_8_data_827C__fzgx_owner + 0x0))
#define lbl_8_data_82A4__fzgx_offset_0 ((u8 *)(lbl_8_data_82A4__fzgx_owner + 0x0))
#define lbl_8_data_82C0__fzgx_offset_0 ((u8 *)(lbl_8_data_82C0__fzgx_owner + 0x0))
#define lbl_8_data_82FC__fzgx_offset_0 ((u8 *)(lbl_8_data_82FC__fzgx_owner + 0x0))
#define lbl_8_data_8328__fzgx_offset_0 ((u8 *)(lbl_8_data_8328__fzgx_owner + 0x0))
#define lbl_8_data_835C__fzgx_offset_0 ((u8 *)(lbl_8_data_835C__fzgx_owner + 0x0))
#define lbl_8_data_8368__fzgx_offset_0 ((u8 *)(lbl_8_data_8368__fzgx_owner + 0x0))
#define lbl_8_data_8394__fzgx_offset_0 ((u8 *)(lbl_8_data_8394__fzgx_owner + 0x0))
#define lbl_8_data_83B8__fzgx_offset_0 ((u8 *)(lbl_8_data_83B8__fzgx_owner + 0x0))
#define lbl_8_data_83FC__fzgx_offset_0 ((u8 *)(lbl_8_data_83FC__fzgx_owner + 0x0))
#define lbl_8_data_8438__fzgx_offset_0 ((u8 *)(lbl_8_data_8438__fzgx_owner + 0x0))
#define lbl_8_data_8448__fzgx_offset_0 ((u8 *)(lbl_8_data_8448__fzgx_owner + 0x0))
#define lbl_8_data_8470__fzgx_offset_0 ((u8 *)(lbl_8_data_8470__fzgx_owner + 0x0))
#define lbl_8_data_8490__fzgx_offset_0 ((u8 *)(lbl_8_data_8490__fzgx_owner + 0x0))
#define lbl_8_data_84D0__fzgx_offset_0 ((u8 *)(lbl_8_data_84D0__fzgx_owner + 0x0))
#define lbl_8_data_84DC__fzgx_offset_0 ((u8 *)(lbl_8_data_84DC__fzgx_owner + 0x0))
#define lbl_8_data_8504__fzgx_offset_0 ((u8 *)(lbl_8_data_8504__fzgx_owner + 0x0))
#define lbl_8_data_8528__fzgx_offset_0 ((u8 *)(lbl_8_data_8528__fzgx_owner + 0x0))
#define lbl_8_data_856C__fzgx_offset_0 ((u8 *)(lbl_8_data_856C__fzgx_owner + 0x0))
#define lbl_8_data_8578__fzgx_offset_0 ((u8 *)(lbl_8_data_8578__fzgx_owner + 0x0))
#define lbl_8_data_85A0__fzgx_offset_0 ((u8 *)(lbl_8_data_85A0__fzgx_owner + 0x0))
#define lbl_8_data_85D8__fzgx_offset_0 ((u8 *)(lbl_8_data_85D8__fzgx_owner + 0x0))
#define lbl_8_data_8618__fzgx_offset_0 ((u8 *)(lbl_8_data_8618__fzgx_owner + 0x0))
#define lbl_8_data_8644__fzgx_offset_0 ((u8 *)(lbl_8_data_8644__fzgx_owner + 0x0))
#define lbl_8_data_868C__fzgx_offset_0 ((u8 *)(lbl_8_data_868C__fzgx_owner + 0x0))
#define lbl_8_data_8698__fzgx_offset_0 ((u8 *)(lbl_8_data_8698__fzgx_owner + 0x0))
#define lbl_8_data_86BC__fzgx_offset_0 ((u8 *)(lbl_8_data_86BC__fzgx_owner + 0x0))
#define lbl_8_data_86E8__fzgx_offset_0 ((u8 *)(lbl_8_data_86E8__fzgx_owner + 0x0))
#define lbl_8_data_871C__fzgx_offset_0 ((u8 *)(lbl_8_data_871C__fzgx_owner + 0x0))
#define lbl_8_data_874C__fzgx_offset_0 ((u8 *)(lbl_8_data_874C__fzgx_owner + 0x0))
#define lbl_8_data_8788__fzgx_offset_0 ((u8 *)(lbl_8_data_8788__fzgx_owner + 0x0))
#define lbl_8_data_87B4__fzgx_offset_0 ((u8 *)(lbl_8_data_87B4__fzgx_owner + 0x0))
#define lbl_8_data_87F4__fzgx_offset_0 ((u8 *)(lbl_8_data_87F4__fzgx_owner + 0x0))
#define lbl_8_data_881C__fzgx_offset_0 ((u8 *)(lbl_8_data_881C__fzgx_owner + 0x0))
#define lbl_8_data_8858__fzgx_offset_0 ((u8 *)(lbl_8_data_8858__fzgx_owner + 0x0))
#define lbl_8_data_8868__fzgx_offset_0 ((u8 *)(lbl_8_data_8868__fzgx_owner + 0x0))
#define lbl_8_data_8894__fzgx_offset_0 ((u8 *)(lbl_8_data_8894__fzgx_owner + 0x0))
#define lbl_8_data_88AC__fzgx_offset_0 ((u8 *)(lbl_8_data_88AC__fzgx_owner + 0x0))
#define lbl_8_data_88E8__fzgx_offset_0 ((u8 *)(lbl_8_data_88E8__fzgx_owner + 0x0))
#define lbl_8_data_8914__fzgx_offset_0 ((u8 *)(lbl_8_data_8914__fzgx_owner + 0x0))
#define lbl_8_data_891C__fzgx_offset_0 ((u8 *)(lbl_8_data_891C__fzgx_owner + 0x0))
#define lbl_8_data_893C__fzgx_offset_0 ((u8 *)(lbl_8_data_893C__fzgx_owner + 0x0))
#define lbl_8_data_8958__fzgx_offset_0 ((u8 *)(lbl_8_data_8958__fzgx_owner + 0x0))
#define lbl_8_data_898C__fzgx_offset_0 ((u8 *)(lbl_8_data_898C__fzgx_owner + 0x0))
#define lbl_8_data_89B0__fzgx_offset_0 ((u8 *)(lbl_8_data_89B0__fzgx_owner + 0x0))
#endif
static struct { u32 w_0[128]; void *p_200[45]; u32 w_2B4[18]; void *p_2FC[8]; u32 w_31C[4]; void *p_32C[8]; u32 w_34C[8]; void *p_36C[6]; u32 w_384[7]; void *p_3A0[6]; u32 w_3B8[7]; void *p_3D4[6]; u32 w_3EC[7]; void *p_408[6]; u32 w_420[7]; void *p_43C[6]; u32 w_454[16]; void *p_494[6]; u32 w_4AC[18]; void *p_4F4[6]; u32 w_50C[8]; void *p_52C[6]; u32 w_544[20]; void *p_594[6]; u32 w_5AC[9]; void *p_5D0[6]; u32 w_5E8[8]; void *p_608[6]; u32 w_620[18]; void *p_668[6]; u32 w_680[7]; void *p_69C[6]; u32 w_6B4[20]; void *p_704[6]; u32 w_71C[7]; void *p_738[6]; u32 w_750[24]; void *p_7B0[6]; u32 w_7C8[23]; void *p_824[6]; u32 w_83C[6]; void *p_854[6]; u32 w_86C[18]; void *p_8B4[6]; u32 w_8CC[21]; void *p_920[6]; u32 w_938[21]; void *p_98C[6]; u32 w_9A4[19]; void *p_9F0[6]; u32 w_A08[9]; void *p_A2C[6]; u32 w_A44[15]; void *p_A80[6]; u32 w_A98[5]; void *p_AAC[6]; u32 w_AC4[4]; } fn_8_86FC_fzgx_pool_data_lbl_8_data_7E50 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        0x4E4F4E00, 0x4D415354, 0x45522052, 0x45435600, 0x4D415354, 0x45522053, 0x454E4400, 0x534C4156,
        0x45205345, 0x4E440000, 0x534C4156, 0x45205245, 0x43560000, 0x494E4954, 0x0, 0x54455354,
        0x0, 0x54455354, 0x454E4400, 0x53455455, 0x50000000, 0x53455455, 0x505F444F, 0x4E450000,
        0x53455455, 0x505F434F, 0x554E5445, 0x52000000, 0x53455455, 0x505F434E, 0x545F444F, 0x4E450000,
        0x554E4C49, 0x4E4B0000, 0x434F494E, 0x0, 0x454E5452, 0x595F5741, 0x49540000, 0x4348414C,
        0x4C454E47, 0x45520000, 0x4348414C, 0x4C454E47, 0x45525F4F, 0x4B000000, 0x454E5452, 0x59000000,
        0x454E5452, 0x595F4F4B, 0x0, 0x53494E47, 0x4C454348, 0x45434B00, 0x53494E47, 0x4C454348,
        0x45434B5F, 0x4F4B0000, 0x434F5552, 0x53450000, 0x434F5552, 0x53455F4F, 0x4B000000, 0x434F5552,
        0x53455F44, 0x41544100, 0x434F5552, 0x53455F44, 0x4154415F, 0x4F4B0000, 0x4D414348, 0x494E4500,
        0x4D414348, 0x494E455F, 0x4F4B0000, 0x434F4E46, 0x49470000, 0x434F4E46, 0x49475F4F, 0x4B000000,
        0x434F554E, 0x54455241, 0x444A5553, 0x54000000, 0x4C494E4B, 0x57414954, 0x0, 0x4C494E4B,
        0x57414954, 0x4F4B0000, 0x4C494E4B, 0x53454C00, 0x4C494E4B, 0x44454C49, 0x56455259, 0x53544152,
        0x54000000, 0x4C494E4B, 0x44454C49, 0x56455259, 0x0, 0x4C494E4B, 0x44454C49, 0x56455259,
        0x4F4B0000, 0x4C494E4B, 0x53454C4F, 0x4B000000, 0x434F5552, 0x53455649, 0x45570000, 0x434F5552,
        0x53455649, 0x45575F4F, 0x4B000000, 0x4C494E4B, 0x52455100, 0x4C494E4B, 0x5354414E, 0x44425900,
        0x4C494E4B, 0x4F4B0000, 0x4C494E4B, 0x0, 0x50415553, 0x45000000, 0x4552524F, 0x52000000
    },
    {
        lbl_8_data_7E50__fzgx_offset_0, lbl_8_data_7E54__fzgx_offset_0, lbl_8_data_7E60__fzgx_offset_0, lbl_8_data_7E6C__fzgx_offset_0, lbl_8_data_7E78__fzgx_offset_0, lbl_8_data_7E84__fzgx_offset_0, lbl_8_data_7E8C__fzgx_offset_0, lbl_8_data_7E94__fzgx_offset_0,
        lbl_8_data_7E9C__fzgx_offset_0, lbl_8_data_7EA4__fzgx_offset_0, lbl_8_data_7EB0__fzgx_offset_0, lbl_8_data_7EC0__fzgx_offset_0, lbl_8_data_7ED0__fzgx_offset_0, lbl_8_data_7ED8__fzgx_offset_0, lbl_8_data_7EE0__fzgx_offset_0, lbl_8_data_7EEC__fzgx_offset_0,
        lbl_8_data_7EF8__fzgx_offset_0, lbl_8_data_7F08__fzgx_offset_0, lbl_8_data_7F10__fzgx_offset_0, lbl_8_data_7F1C__fzgx_offset_0, lbl_8_data_7F28__fzgx_offset_0, lbl_8_data_7F38__fzgx_offset_0, lbl_8_data_7F40__fzgx_offset_0, lbl_8_data_7F4C__fzgx_offset_0,
        lbl_8_data_7F58__fzgx_offset_0, lbl_8_data_7F68__fzgx_offset_0, lbl_8_data_7F70__fzgx_offset_0, lbl_8_data_7F7C__fzgx_offset_0, lbl_8_data_7F84__fzgx_offset_0, lbl_8_data_7F90__fzgx_offset_0, lbl_8_data_7FA0__fzgx_offset_0, lbl_8_data_7FAC__fzgx_offset_0,
        lbl_8_data_7FB8__fzgx_offset_0, lbl_8_data_7FC0__fzgx_offset_0, lbl_8_data_7FD4__fzgx_offset_0, lbl_8_data_7FE4__fzgx_offset_0, lbl_8_data_7FF4__fzgx_offset_0, lbl_8_data_8000__fzgx_offset_0, lbl_8_data_800C__fzgx_offset_0, lbl_8_data_801C__fzgx_offset_0,
        lbl_8_data_8024__fzgx_offset_0, lbl_8_data_8030__fzgx_offset_0, lbl_8_data_8038__fzgx_offset_0, lbl_8_data_8040__fzgx_offset_0, lbl_8_data_8048__fzgx_offset_0
    },
    {
        0x4F564552, 0x54414B45, 0x0, 0x4A554D50, 0x0, 0x454E454D, 0x59484954, 0x0,
        0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C,
        0x0, 0x4C415000
    },
    {
        lbl_8_data_8104__fzgx_offset_0, lbl_8_data_8110__fzgx_offset_0, lbl_8_data_8118__fzgx_offset_0, lbl_8_data_8124__fzgx_offset_0, lbl_8_data_812C__fzgx_offset_0, lbl_8_data_8138__fzgx_offset_0, lbl_8_data_8140__fzgx_offset_0, lbl_8_data_8148__fzgx_offset_0
    },
    {
        0x6D656E75, 0x0, 0x77617463, 0x68000000
    },
    {
        lbl_8_data_816C__fzgx_offset_0, fn_8_988C__fzgx_offset_0, fn_8_9B04__fzgx_offset_0, fn_8_9B40__fzgx_offset_0, lbl_8_data_8174__fzgx_offset_0, fn_8_8C48__fzgx_offset_0, fn_8_8E00__fzgx_offset_0, fn_8_8C80__fzgx_offset_0
    },
    {
        0x41434345, 0x4C455241, 0x544F520A, 0x0, 0x0, 0x8341834E, 0x835A838B, 0xA000000
    },
    {
        lbl_8_data_819C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81B0__fzgx_offset_0
    },
    {
        0x73706565, 0x64207570, 0x2E0A0000, 0x89C191AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_81D4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81E0__fzgx_offset_0
    },
    {
        0x41495220, 0x4252414B, 0x450A0000, 0x83478341, 0x8375838C, 0x815B834C, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_8208__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8214__fzgx_offset_0
    },
    {
        0x736C6F77, 0x20646F77, 0x6E2E0A00, 0x8CB891AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_823C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8248__fzgx_offset_0
    },
    {
        0x53544545, 0x52494E47, 0xA000000, 0x83588365, 0x8341838A, 0x8393834F, 0xA000000
    },
    {
        lbl_8_data_8270__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_827C__fzgx_offset_0
    },
    {
        0x436F6E74, 0x726F6C20, 0x796F7572, 0x206D6163, 0x68696E65, 0x20776974, 0x680A0000, 0x83588365,
        0x8341838A, 0x8393834F, 0x82C68341, 0x834E835A, 0x838B82C5, 0x837D8356, 0x839382F0, 0xA000000
    },
    {
        lbl_8_data_82A4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_82C0__fzgx_offset_0
    },
    {
        0x74686520, 0x73746565, 0x72696E67, 0x20776865, 0x656C2061, 0x6E642074, 0x68652061, 0x6363656C,
        0x65726174, 0x6F722E0A, 0x0, 0x83528393, 0x8367838D, 0x815B838B, 0x82B582C4, 0x82AD82BE,  /* fzgx-allow: A1 retail data bytes */
        0x82B382A2, 0x81420A00  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_82FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8328__fzgx_offset_0
    },
    {
        0x44415348, 0x20504C41, 0x54450A00, 0x835F8362, 0x83568385, 0x8376838C, 0x815B8367, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_835C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8368__fzgx_offset_0
    },
    {
        0x53706565, 0x64207769, 0x6C6C2074, 0x656D706F, 0x72617269, 0x6C792069, 0x6E637265, 0x6173650A,
        0x0, 0x92CA89DF, 0x82B782E9, 0x82C68358, 0x8373815B, 0x836882AA, 0x88EA8E9E, 0x934982C9,
        0x83418362, 0x837682B5, 0x82DC82B7, 0xA000000
    },
    {
        lbl_8_data_8394__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_83B8__fzgx_offset_0
    },
    {
        0x7768656E, 0x20706173, 0x73696E67, 0x206F7665, 0x72206120, 0x64617368, 0x20706C61, 0x74652E0A,
        0x0
    },
    {
        lbl_8_data_83FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0
    },
    {
        0x4E4F524D, 0x414C2054, 0x55524E0A, 0x0, 0x836D815B, 0x837D838B, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_8438__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8448__fzgx_offset_0
    },
    {
        0x436F726E, 0x6572696E, 0x67207769, 0x74682074, 0x68652073, 0x74656572, 0x696E672E, 0xA000000,
        0x83588365, 0x8341838A, 0x8393834F, 0x82BE82AF, 0x82CC8352, 0x815B8369, 0x838A8393, 0x834F82C5,  /* fzgx-allow: A1 retail data bytes */
        0x82B78142, 0xA000000
    },
    {
        lbl_8_data_8470__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8490__fzgx_offset_0
    },
    {
        0x534C4944, 0x45205455, 0x524E0A00, 0x83588389, 0x83438368, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_84D0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_84DC__fzgx_offset_0
    },
    {
        0x50756C6C, 0x20746865, 0x20706164, 0x646C6520, 0x7768696C, 0x6520636F, 0x726E6572, 0x696E672E,
        0xA000000, 0x8352815B, 0x8369838A, 0x8393834F, 0x928682C9, 0x83708368, 0x838B838C, 0x836F815B,
        0x82F088F8, 0x82AB82DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_8504__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8528__fzgx_offset_0
    },
    {
        0x44524946, 0x54205455, 0x524E0A00, 0x8368838A, 0x83748367, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_856C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8578__fzgx_offset_0
    },
    {
        0x4272616B, 0x65206265, 0x666F7265, 0x20796F75, 0x20656E74, 0x65722074, 0x68652063, 0x75727665,
        0x20776974, 0x68207468, 0x65206163, 0x63656C65, 0x7261746F, 0x720A0000, 0x8352815B, 0x8369815B,
        0x82CC8EE8, 0x914F82C5, 0x8341834E, 0x835A838B, 0x82F093A5, 0x82F182BE, 0x82DC82DC, 0xA000000
    },
    {
        lbl_8_data_85A0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_85D8__fzgx_offset_0
    },
    {
        0x73746570, 0x70656420, 0x6F6E2C20, 0x7468656E, 0x20747572, 0x6E207468, 0x65207374, 0x65657269,
        0x6E672077, 0x6865656C, 0x2E0A0000, 0x8375838C, 0x815B834C, 0x82F08C79, 0x82AD93A5, 0x82DD82C8,  /* fzgx-allow: A1 retail data bytes */
        0x82AA82E7, 0x83588365, 0x8341838A, 0x8393834F, 0x82F090D8, 0x82E882DC, 0x82B70A00
    },
    {
        lbl_8_data_8618__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8644__fzgx_offset_0
    },
    {
        0x424F4F53, 0x5445520A, 0x0, 0x8375815B, 0x83588367, 0xA000000
    },
    {
        lbl_8_data_868C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8698__fzgx_offset_0
    },
    {
        0x54686520, 0x73706565, 0x64206F66, 0x20746865, 0x206D6163, 0x68696E65, 0x2077696C, 0x6C20696E,
        0x7374616E, 0x746C790A, 0x0, 0x328EFC96, 0xDA82A982, 0xE78E6797, 0x7089C294, 0x5C82C582,
        0xB781420A, 0x0
    },
    {
        lbl_8_data_86BC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_86E8__fzgx_offset_0
    },
    {
        0x696E6372, 0x65617365, 0x20627920, 0x70726573, 0x73696E67, 0x20746865, 0x20626F6F, 0x73742062,
        0x7574746F, 0x6E206F6E, 0x63652E0A, 0x0, 0x8F758AD4, 0x934982C9, 0x83588373, 0x815B8368,  /* fzgx-allow: A1 retail data bytes */
        0x82AA8341, 0x83628376, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_871C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_874C__fzgx_offset_0
    },
    {
        0x55736520, 0x74686520, 0x626F6F73, 0x74657220, 0x6173206D, 0x616E7920, 0x74696D65, 0x73206173,
        0x20796F75, 0x2077616E, 0x743B0A00, 0x8375815B, 0x8358835E, 0x815B82C9, 0x89F19094, 0x90A78CC0,  /* fzgx-allow: A1 retail data bytes */
        0x82CD82A0, 0x82E882DC, 0x82B982F1, 0x82AA8141, 0xA000000
    },
    {
        lbl_8_data_8788__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_87B4__fzgx_offset_0
    },
    {
        0x686F7765, 0x7665722C, 0x20757361, 0x67652064, 0x65706C65, 0x74657320, 0x74686520, 0x656E6572,
        0x67792E0A, 0x0, 0x8E679770, 0x82B782E9, 0x82C68347, 0x836C838B, 0x834D815B, 0x82F08FC1,
        0x94EF82B5, 0x82DC82B7, 0x81420A00  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_87F4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_881C__fzgx_offset_0
    },
    {
        0x454E4552, 0x4759204D, 0x45544552, 0xA000000, 0x83478369, 0x8357815B, 0x8381815B, 0x835E815B,
        0xA000000
    },
    {
        lbl_8_data_8858__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8868__fzgx_offset_0
    },
    {
        0x4E6F2065, 0x6E657267, 0x792C206E, 0x6F20626F, 0x6F73742E, 0xA000000, 0x8347836C, 0x838B834D,
        0x815B82AA, 0x3082C982, 0xC882E982, 0xC6837581, 0x5B835883, 0x5E815B82, 0xCD0A0000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_8894__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_88AC__fzgx_offset_0
    },
    {
        0x8E679770, 0x82C582AB, 0x82DC82B9, 0x82F18142, 0xA000000
    },
    {
        lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_88E8__fzgx_offset_0
    },
    {
        0x5049540A, 0x0, 0x83738362, 0x83670A00
    }
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_AD4 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_8914__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_891C__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_891C holds the same pointers */
#define fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_AD4 (*(struct { void *p_0[6]; } *)&lbl_8_data_891C.at_8)
#endif
static u32 fn_8_86FC__fzgx_pool_data_lbl_8_data_893C[14] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x456E6572, 0x67792063, 0x616E2062, 0x65207265, 0x706C656E, 0x69736865, 0x640A0000, 0x83738362,
    0x83678347, 0x838A8341, 0x82F09196, 0x8D7382B7, 0x82E982C6, 0xA000000
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B24 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_893C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8958__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_8958 holds the same pointers */
#define fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B24 (*(struct { void *p_0[6]; } *)&lbl_8_data_8958.at_1C)
#endif
static u32 fn_8_86FC__fzgx_pool_data_lbl_8_data_898C[16] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x62792074, 0x72617665, 0x6C696E67, 0x20746872, 0x6F756768, 0x20746865, 0x20706974, 0x20617265,
    0x612E0A00, 0x8347836C, 0x838B834D, 0x815B82AA, 0x89F1959C, 0x82B582DC, 0x82B78142, 0xA000000  /* fzgx-allow: A1 retail data bytes */
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B7C = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_898C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_89B0__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_89B0 holds the same pointers */
#define fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B7C (*(struct { void *p_0[6]; } *)&lbl_8_data_89B0.at_1C)
#endif
#pragma section code_type ".fzgxpool"
static void fn_8_86FC_fzgx_data_layout_lbl_8_data_7E50(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)&fn_8_86FC_fzgx_pool_data_lbl_8_data_7E50;
    s = *(u8 *)&fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_AD4;
    s = *(u8 *)fn_8_86FC__fzgx_pool_data_lbl_8_data_893C;
    s = *(u8 *)&fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B24;
    s = *(u8 *)fn_8_86FC__fzgx_pool_data_lbl_8_data_898C;
    s = *(u8 *)&fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B7C;
}
#pragma section code_type ".text"

#ifdef __MWERKS__
extern void primer_d(f64);
extern void primer_f(f32);
extern void primer_c(fn_8_86FC_Color);
#pragma section code_type ".fzgxpool"
void fn_8_86FC_shared_pool_primer(void) {
 primer_d(15.0); primer_f(320.0f); primer_f(640.0f); primer_d(1.0);
 primer_f(150.0f); primer_f(0.1f); primer_f(20.0f); primer_f(0.8333333f);
 primer_d(4503601774854144.0);
}
void fn_8_86FC_shared_pool_primer2(void) {
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
 primer_f(0.0f);
 primer_f(1.0f); primer_f(0.5f); primer_f(0.09f); primer_f(5.0f); primer_f(255.0f);
}
void fn_8_86FC_shared_pool_primer3(void) {
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
 primer_f(0.3f);
}
void fn_8_86FC_shared_pool_primer4(void) {
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
 { fn_8_86FC_Color c = {255,255,255,0}; primer_c(c); }
}
#pragma section code_type ".text"
#endif
void fn_8_86FC(void) {
    s32 x;
    f32 t, alpha;
    
    if ((s32)lbl_8_bss_3CC == (s32)lbl_8_bss_3D0.unk_0-1)
        fn_1_A2D84(0xA9120300);
    if ((s32)lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)(s32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f*t);
    } else if ((s32)lbl_8_bss_3CC > (s32)lbl_8_bss_3D0.unk_0 - 15.0) {
        t = 1.0 - (f32)((s32)lbl_8_bss_3D0.unk_0-(s32)lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f*t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f-t)*(1.0f-t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x,150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) fn_1_4955C(1.0f,1.0f);
    else fn_1_4955C(0.8333333f,0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    { const char **table = ((const char * *)(((u8 *)&fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_AD4))); fn_1_4AE0C(table[lbl_801A66B4]); }
    fn_1_49738(0);
    { const char **table = ((const char * *)(((u8 *)&fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B24))); fn_1_4AE0C(table[lbl_801A66B4]); }
    { const char **table = ((const char * *)(((u8 *)&fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B7C))); fn_1_4AE0C(table[lbl_801A66B4]); }
    { fn_8_86FC_Color copy; fn_8_86FC_Color c = {255,255,255,0};
    c.a = 255.0f*alpha;
    copy = c; fn_1_4D0D4(&copy,20.0f); }
    fn_8_CC4C(505,394);
}
/* fzgx:end fn_8_86FC */

/* fzgx:begin fn_8_89B8 */


typedef struct { u8 r, g, b, a; } fn_8_89B8_Color;
#ifdef __MWERKS__
typedef struct {
    u8 pad[0xBA8];
    const char *a[24];
    const char *b[25];
    const char *c[1];
} fn_8_89B8_TextData;
#else
/* the three text tables of the retail data, by pointer (retail reaches them as lbl_8_data_7E50 + offset) */
typedef struct { const char **a; const char **b; const char **c; } fn_8_89B8_TextData;
#endif

#ifdef __MWERKS__
/* Literal-pool primer: reproduces the TU's shared literal pool layout. */
extern void primer_d(f64);
extern void primer_f(f32);
extern void fn_8_89B8_primer_c(fn_8_89B8_Color);
#pragma push
#pragma force_active on
#pragma section code_type ".fzgxpool"
void fn_8_89B8_shared_pool_primer(void) {
    primer_d(15.0); primer_f(320.0f); primer_f(640.0f); primer_d(1.0);
    primer_f(150.0f); primer_f(0.1f); primer_f(20.0f); primer_f(0.8333333f);
    primer_d(4503601774854144.0);
}
void fn_8_89B8_shared_pool_primer2(void) {
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    primer_f(0.0f);
    primer_f(1.0f); primer_f(0.5f); primer_f(0.09f); primer_f(5.0f); primer_f(255.0f);
}
void fn_8_89B8_shared_pool_primer3(void) {
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    primer_f(0.3f);
}
void fn_8_89B8_shared_pool_primer4(void) {
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
    { fn_8_89B8_Color c = {255, 255, 255, 0}; fn_8_89B8_primer_c(c); }
}
#pragma pop
#endif

#pragma push
#pragma opt_lifetimes off
void fn_8_89B8(void) {
    s32 x;
    f32 t;
    f32 alpha;
#ifdef __MWERKS__
    fn_8_89B8_TextData *data = (fn_8_89B8_TextData *)&lbl_8_data_7E50;
#else
    fn_8_89B8_TextData host_data = { (const char **)&lbl_8_data_89EC.at_C, (const char **)&lbl_8_data_8A38.at_20, (const char **)&lbl_8_data_8A98.at_24 };
    fn_8_89B8_TextData *data = &host_data;
#endif
    fn_8_89B8_Color color;

    if ((s32)lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)(s32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if ((s32)lbl_8_bss_3CC > (s32)lbl_8_bss_3D0.unk_0 - 15.0) {
        t = 1.0 - (f32)((s32)lbl_8_bss_3D0.unk_0 - (s32)lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) fn_1_4955C(1.0f, 1.0f);
    else fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    { const char *text = (const char *)data->a; text = ((const char **)text)[lbl_801A66B4]; fn_1_4AE0C(text); }
    fn_1_49738(0);
    { const char *text = (const char *)data->b; text = ((const char **)text)[lbl_801A66B4]; fn_1_4AE0C(text); }
    { const char *text = (const char *)data->c; text = ((const char **)text)[lbl_801A66B4]; fn_1_4AE0C(text); }
    {
        fn_8_89B8_Color white = {255, 255, 255, 0};
        white.a = (255.0f * alpha);
        color = white;
        fn_1_4D0D4(&color, 20.0f);
    }
    fn_8_CC4C(0x1b7, 0xb1);
}
#pragma pop
/* fzgx:end fn_8_89B8 */

/* fzgx:begin fn_8_8C44 */
// fn_8_8C44: empty in retail (single blr).
void fn_8_8C44(void) {
}
/* fzgx:end fn_8_8C44 */

/* fzgx:begin fn_8_8C48 */

extern void fn_8_5FD4(void);

void fn_8_8C48(void) {
    TitleOperationState *p_lbl_8_bss_2A8;
    p_lbl_8_bss_2A8 = &TITLE_OPERATION;
    lbl_1_bss_26C60 = fn_8_5FD4;
    p_lbl_8_bss_2A8->unk_12C = 0;
    p_lbl_8_bss_2A8->unk_124 = 0;
    p_lbl_8_bss_2A8->unk_130 = 0;
    p_lbl_8_bss_2A8->unk_134 = -1;
    p_lbl_8_bss_2A8->unk_138 = 0;
}
/* fzgx:end fn_8_8C48 */

/* fzgx:begin fn_8_8C80 */
struct fn_8_8C80_lbl_801A6410 {
    u32 unk_0;
};






extern void fn_1_469BC(void);
extern u32 fn_1_46EE8(void);

void fn_8_8C80(void) {
    TitleOperationState *base;
    uptr *v0;
    uptr *v1;
    uptr *v2;
    uptr *v3;
    uptr (*v4)[4];
    s32 v5;
    s32 v6;
    u32 v7;

    base = &TITLE_OPERATION;
    fn_1_469BC();
    fn_1_46EE8();
    v0 = base->unk_13C;
    v1 = base->unk_160;
    v2 = base->unk_184;
    v3 = base->unk_1A8;
    v4 = base->unk_1CC;
    for (v5 = 0; v5 < 9; v5++) {
        if (v0[0] != 0) {
            fn_1_46B4((*(struct fn_8_8C80_lbl_801A6410 *)&lbl_801A6410).unk_0, (void *)v0[0], (const char *)&(*(u8 (*)[])&lbl_8_data_8AD4), 1975);
            v0[0] = 0;
        }
        if (v1[0] != 0) {
            fn_1_46B4((*(struct fn_8_8C80_lbl_801A6410 *)&lbl_801A6410).unk_0, (void *)v1[0], (const char *)&(*(u8 (*)[])&lbl_8_data_8AD4), 1979);
            v1[0] = 0;
        }
        if (v2[0] != 0) {
            fn_1_46B4((*(struct fn_8_8C80_lbl_801A6410 *)&lbl_801A6410).unk_0, (void *)v2[0], (const char *)&(*(u8 (*)[])&lbl_8_data_8AD4), 1983);
            v2[0] = 0;
        }
        if (v3[0] != 0) {
            fn_1_46B4((*(struct fn_8_8C80_lbl_801A6410 *)&lbl_801A6410).unk_0, (void *)v3[0], (const char *)&(*(u8 (*)[])&lbl_8_data_8AD4), 1987);
            v3[0] = 0;
        }
        v7 = 0;
        for (v6 = 0; v6 < 4; v6++) {
            if (v4[0][v6] != 0) {
                fn_1_46B4((*(struct fn_8_8C80_lbl_801A6410 *)&lbl_801A6410).unk_0, (void *)v4[0][v6], (const char *)&(*(u8 (*)[])&lbl_8_data_8AD4), 1992);
                v4[0][v6] = v7;
            }
        }
        v0++;
        v1++;
        v2++;
        v3++;
        v4++;
    }
}
/* fzgx:end fn_8_8C80 */

/* fzgx:begin fn_8_8E00 */

typedef struct { f32 v[13]; } TitleView;
typedef struct { f32 v[12]; } TitleMtx;
typedef Obj3C30 TitleWork;
typedef struct {
    u8 pad[0x484];
    uptr a;
    void *b, *c, *d, *e, *f, *g;
} TitleMachine;
#if !FZGX_RETAIL_LAYOUT
/* The retail snapshot is a retail-layout CarBody: its seven pointer slots (0x484..0x4A0) are
   saved and restored around the copy, the rest lands member-wise where the host CarBody has it. */
_Static_assert(__builtin_offsetof(TitleMachine, a) == __builtin_offsetof(CarBody, unk_484), "TitleMachine a");
_Static_assert(__builtin_offsetof(TitleMachine, g) == __builtin_offsetof(CarBody, unk_49C), "TitleMachine g");
_Static_assert(sizeof(CarBody) - __builtin_offsetof(CarBody, unk_4A0) == 0x620 - 0x4A0, "CarBody tail");
static void title_machine_load(CarBody *body, const void *snapshot) {
    fn_80008BA8(body, (void *)snapshot, 0x484);
    fn_80008BA8(&body->unk_4A0, (u8 *)snapshot + 0x4A0, 0x620 - 0x4A0);
}
#define TITLE_MACHINE_LOAD(machine, snapshot) title_machine_load((CarBody *)(machine), (void *)(snapshot))
#else
#define TITLE_MACHINE_LOAD(machine, snapshot) fn_80008BA8(machine, (void *)(snapshot), 0x620)
#endif
typedef struct {
    u32 a;
    u8 pad4[0xc];
    u32 b;
    u32 pad14;
    u32 c;
    u32 pad1c;
    u32 d;
    u32 pad24;
    u32 e;
    u32 pad2c;
    u32 f;
    u8 pad34[0x24];
    u32 h;
    u32 pad5c;
    u32 g;
} TitleModels;
typedef struct { u32 a,b; TitleModels *models; } TitleResource;
typedef struct { uptr pad[4]; TitleResource *a,*b; } TitleResources;
typedef struct { f32 a,b,c,d,e; } TitleMotion;
typedef TitleOperationState TitleCtx;
typedef struct { s32 unk_0, unk_4, unk_8, unk_C; } TitleCue;
typedef struct { s32 unk_0, unk_4; } TitleStep;
#ifdef __MWERKS__
typedef struct {
    u8 pad[0xca4];
    void (*unk_CA4[13])(void);
    TitleCue unk_CD8[13];
    u32 pad_DA8[27];
    TitleStep unk_E14[9];
} TitleData;
#define TITLE_8E00_DATA(data) TitleData *data = (TitleData *)&lbl_8_data_7E50
#define TITLE_8E00_STEPS(data) (data)->unk_E14
#define TITLE_8E00_STEP_KEY(step, i) (step)->unk_4
#define TITLE_8E00_CUES(data) (data)->unk_CD8
#define TITLE_8E00_CALLBACKS(data) (data)->unk_CA4
#else
#define TITLE_8E00_DATA(data) (void)0
#define TITLE_8E00_STEPS(data) ((TitleStep *)0)
#define TITLE_8E00_STEP_KEY(step, i) title_step_key(i)
#define TITLE_8E00_CUES(data) ((TitleCue *)title_data_8AD4_cues())
#define TITLE_8E00_CALLBACKS(data) title_data_8AD4_callbacks()
#endif

extern TitleMotion lbl_1_bss_C70;
extern u8 lbl_1_bss_CC0;
#ifdef __MWERKS__
extern s16 lbl_1_bss_96A;
#endif
extern void fn_8_5C54(s32);
extern void fn_1_3FBF4(u32);
extern TitleMachine *fn_1_86254(u32);
#ifndef __MWERKS__
/* the car table answers NULL outside a race: retail reads low memory, the host takes a zeroed machine */
#include "fzgx_nonnull.h"
#define fn_1_86254(i) ((TitleMachine *)fzgx_nonnull(fn_1_86254(i)))
#endif
extern uptr fn_1_2C688(void *machine);
extern void fn_1_985EC(void *);
extern void fn_1_F2E50(u32);
extern void fn_1_F38C0(void);
extern void fn_1_F2EB8(void);
extern void camera_init(void);
extern void fn_1_3308(void);
extern int fn_1_3F038(void);
extern void fn_1_D0D68(s32);
extern void fn_1_A1588(void *, u8);
extern void fn_1_3F894(void);
extern f32 lbl_8006D668(void *);
extern void fn_8006E978(f32 *, Vec3 *, Vec3 *);
extern void mathutil_mtxA_from_quat(void *);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(Vec3 *);
extern void fn_1_56298(f32, f32, f32, f32);
#define RF(off) RF_##off
#define RF_0x20 20.0f
#define RF_0x34 0.0f
#define RF_0x38 1.0f
#define RF_0xac 60.0f
#define RF_0xb0 0.7f
#define RF_0xb4 0.01f
#define RF_0xb8 240.0f
#define RF_0xbc 45.0f
#define RF_0xc0 0.001f
#define RF_0xc4 100.0f
#define RF_0xc8 -200.0f
#define RF_0xcc 120.0f
#define RF_0xd0 200.0f
#define RF_0xd4 -120.0f
#define RF_0xd8 -0.01f
#define RF_0xdc 10.0f
#define RF_0xe0 -10240.0f
#define RF_0xe4 1.8f
#define RF_0xe8 -1.8f
#define RF_0xec -20.0f
#define RF_0xf0 -4096.0f
#define RF_0xf4 -2048.0f
#define RF_0xf8 1.1f
#define RF_0xfc -0.51f
#define RF_0x100 4096.0f
#define RF_0x104 -1.1f
#define RF_0x108 0.8f
#define RD(off) 1.0
#define RV(off) (*(Vec3 *)((u8 *)pool + (off)))

typedef struct { u8 r,g,b,a; } TitlePoolColor;
#ifdef __MWERKS__
extern void fn_8_8E00_pool_color(TitlePoolColor *);
#pragma section code_type ".fzgxpool"
void fzgx_fn_8_8E00_pool_a(volatile f64 *d, volatile f32 *f, s32 n) {  /* fzgx-allow: S2 volatile keeps the verified access order */
    d[0]=15.0; f[0]=320.0f; f[1]=640.0f;
    d[1]=1.0; f[2]=150.0f; f[3]=0.1f;
    f[4]=20.0f; f[5]=0.8333333134651184f; f[6]=n;
}
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_fn_8_8E00_pool_b(volatile f32 *f) {  /* fzgx-allow: S2 volatile keeps the verified access order */
    TitlePoolColor c={255,255,255,0};
    fn_8_8E00_pool_color(&c);
    f[0]=0.0f; f[1]=1.0f; f[2]=0.5f; f[3]=0.09f; f[4]=5.0f; f[5]=255.0f;
}
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_fn_8_8E00_pool_c(volatile f32 *f) {  /* fzgx-allow: S2 volatile keeps the verified access order */
    TitlePoolColor c0={255,255,255,0},c1={255,255,255,0},c2={255,255,255,0},c3={255,255,255,0},c4={255,255,255,0},c5={255,255,255,0};
    fn_8_8E00_pool_color(&c0); fn_8_8E00_pool_color(&c1); fn_8_8E00_pool_color(&c2); fn_8_8E00_pool_color(&c3); fn_8_8E00_pool_color(&c4); fn_8_8E00_pool_color(&c5);
    f[0]=0.3f;
}
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_fn_8_8E00_pool_d(void) {
    TitlePoolColor c0={255,255,255,0},c1={255,255,255,0},c2={255,255,255,0},c3={255,255,255,0},c4={255,255,255,0};
    fn_8_8E00_pool_color(&c0); fn_8_8E00_pool_color(&c1); fn_8_8E00_pool_color(&c2); fn_8_8E00_pool_color(&c3); fn_8_8E00_pool_color(&c4);
}
#pragma section code_type ".text"
#endif

#pragma opt_propagation off
void fn_8_8E00(void) {
    f32 *pool = lbl_8_rodata_160;
    TITLE_8E00_DATA(data);
    TitleCtx *ctx = &TITLE_OPERATION;
    u32 w12,w11,w10,w9,w8,w7,w6,w5,w4,w3,w2,w1,w0;
    s32 count;
    TitleWork work;
    TitleMtx m1, m0;
    TitleView view;
    Vec3 up, eye;
    f32 quat[4];
    void *save_b, *save_c, *save_d, *save_e;
    TitleStep *step;
    u32 *p25C; uptr *p13C, *p160;
    uptr (*p1CC)[4];
    uptr *p1A8, *p184;
    s32 i;
    TitleMachine *machine;
    uptr save_a;
    void *save_f, *save_g;
    TitleCue *cue;
    s32 j;
    struct { TitleMotion *p; } motion;
    s32 next_count;
    s32 mode;
    void *model0, *model1, *model2, *model3, *model4, *model5, *model6, *model7;
    f32 x, tx, sz;
    f32 a,b,c,d,e;
    f32 scale;
    f32 v;
    TitleView *src;
    fn_1_3EF14(&work);
    if (ctx->unk_124 <= 0) fn_1_3FBF4(0);
    {
        p25C=ctx->unk_25C;
        p13C=ctx->unk_13C;
        p160=ctx->unk_160;
        step=TITLE_8E00_STEPS(data);
        p1CC=ctx->unk_1CC;
        p1A8=ctx->unk_1A8;
        p184=ctx->unk_184;
        for (i=0; i<9; i++, step++, p25C++, p13C++, p160++, p1CC++, p1A8++, p184++) {
            if (ctx->unk_12C == TITLE_8E00_STEP_KEY(step, i)) {
                fn_80008BA8((void *)ctx->unk_8, (void *)p13C[0], p25C[0]);
                fn_8_5C54(0);
                machine=fn_1_86254(0);
                save_a=machine->a; save_b=machine->b; save_c=machine->c; save_d=machine->d; save_e=machine->e; save_f=machine->f; save_g=machine->g;
                TITLE_MACHINE_LOAD(machine, p160[0]);
                machine->a=save_a; machine->b=save_b; machine->c=save_c; machine->d=save_d; machine->e=save_e; machine->f=save_f; machine->g=save_g;
                TITLE_QUERY_LOAD(machine->b, p1CC[0][0]);
                TITLE_QUERY_LOAD(machine->c, p1CC[0][1]);
                TITLE_QUERY_LOAD(machine->d, p1CC[0][2]);
                TITLE_QUERY_LOAD(machine->e, p1CC[0][3]);
                TITLE_MOTION_LOAD(machine->f, p1A8[0]);
                TITLE_PROGRESS_LOAD(machine->g, p184[0]);
                fn_1_2C688(machine);
                fn_1_985EC(machine);
                lbl_1_bss_26C60();
                fn_1_F2E50(1);
                fn_1_F38C0();
                fn_1_F2EB8();
                camera_init();
                fn_1_3308();
            }
        }
    }
    if (fn_1_3F038()) { lbl_1_bss_96A=0xa3; return; }
    lbl_1_data_3D544.unk_0 |= 0x40000000;
    fn_1_D0D68(0);
    if (ctx->unk_12C>3 && ctx->unk_0==0) {
        fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)lbl_1_bss_6EAD0.unk_0->unk_0,0x34);
        ctx->unk_0=1;
    }
    {
        cue=TITLE_8E00_CUES(data);
        for (j=0;j<13;j++,cue++) {
            if (ctx->unk_12C==cue->unk_0 && cue->unk_4==-1) {
                ctx->unk_12C=59940;
            } else if (ctx->unk_12C==cue->unk_0) {
                s32 timer, enabled, duration;
                duration=cue->unk_4;
                enabled=cue->unk_8;
                timer=cue->unk_C;
                ctx->unk_124=duration;
                ctx->unk_128=duration;
                ctx->unk_130=enabled;
                ctx->unk_280=timer;
                ctx->unk_134=j;
                if (enabled) fn_1_3FBF4(1);
            }
        }
    }
    if (ctx->unk_130 && ctx->unk_280<=0) {
        fn_1_3FBF4(0); ctx->unk_130=0; ctx->unk_280=0;
    }
    {
        s32 timer=ctx->unk_280;
        count = ctx->unk_124;
        ctx->unk_280=timer-1;
        if (count>0) {
            s32 index=ctx->unk_134;
            ctx->unk_124=count-1;
            if (index>=0 && index<13) {
                void (**callbacks)(void) = TITLE_8E00_CALLBACKS(data);
                callbacks[index]();
            }
        }
    }
    if (ctx->unk_12C>59940)
        fn_8006CE1C((ctx->unk_12C-59940)/RF(0xac));
    if (ctx->unk_12C>60000) { fn_8006CE1C(RF(0x38)); fn_1_3F894(); }
    {
        src=(TitleView *)&lbl_1_data_1E5C0;
        mode=lbl_801A66B4;
        motion.p=&lbl_1_bss_C70;
        count = ctx->unk_12C;
        next_count = count + 1;
        ctx->unk_12C = next_count;
        view=*src;
        a=motion.p->a; b=motion.p->b; c=motion.p->c; d=motion.p->d; e=motion.p->e;
    }
    if (mode==5 && !(*(TitleResources *)&lbl_1_bss_38460).a) return;
    if (mode!=5 && !(*(TitleResources *)&lbl_1_bss_38460).b) return;
    if (mode==5) {
        model0=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).a->models->a); model1=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).a->models->b);
        model2=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).a->models->c); model3=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).a->models->d);
        model4=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).a->models->e); model5=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).a->models->f);
        model6=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).a->models->g); model7=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).a->models->h);
    } else {
        model0=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).b->models->a); model1=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).b->models->b);
        model2=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).b->models->c); model3=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).b->models->d);
        model4=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).b->models->e); model5=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).b->models->f);
        model6=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).b->models->g); model7=(void *)FZGX_MMU_ADDR((*(TitleResources *)&lbl_1_bss_38460).b->models->h);
    }
    {
        f32 input3 = src->v[3];
        f32 factor = RF(0xb0);
        f32 p3 = input3*factor;
        f32 p4 = src->v[4]*factor;
        view.v[3]=p3-p4;
        view.v[4]=p3+p4;
    }
    view.v[5]=src->v[5];
    fn_1_F7870(&view);
    scale=RF(0xb4)/(RF(0xb8)/lbl_8006D21C(0x1000));
    fn_1_A71CC();
    fn_1_A7024(RF(0xbc),fn_1_A6FE8(),RF(0xc0),RF(0xc4));
    { static const u32 fzgx_pool_u0[1]={0},fzgx_pool_u1[1]={0},fzgx_pool_u2[1]={0x3f800000}; u32 uz,uy,ux; ux=fzgx_pool_u0[0]; uy=fzgx_pool_u1[0]; uz=fzgx_pool_u2[0]; *(u32 *)&up.x=ux; *(u32 *)&up.y=uy; *(u32 *)&up.z=uz; { Vec3 temp={0.0f,0.0f,0.01f}; x=RF(0xc8)*scale; temp.x=x; temp.y=RF(0xcc)*scale; eye=temp; } }
    lbl_8006D668(&eye);
    fn_8006E978(quat,&up,&eye);
    mathutil_mtxA_from_quat(quat);
    lbl_8006DB74(&m0);
    lbl_8006D758();
    tx=RF(0xd0)*scale;
    lbl_8006E0B4(tx,RF(0xd4)*scale,RF(0xd8));
    sz=RF(0xdc)*scale; lbl_8006E14C(sz);
    lbl_8006DB74(&m1);
    lbl_8006DBAC((Vec3 *)&m1);
    fn_80072558();
    if (model3) fn_1_556B8(model3);
    fn_1_5621C(RF(0x38),(RD(0x10)-__fabs(d)),(RD(0x10)-__fabs(d)),RF(0x38));
    lbl_8006DBAC((Vec3 *)&m1);
    mathutil_mtxA_rotate_x((RF(0xe0)*d));
    lbl_8006E0B4(RF(0xe4),RF(0x34),RF(0x34));
    fn_80072558();
    if (model0) fn_1_556B8(model0);
    v=RF(0x38); fn_1_5621C(v,v,v,v);
    fn_1_5621C(RF(0x38),(RD(0x10)-__fabs(e)),(RD(0x10)-__fabs(e)),RF(0x38));
    lbl_8006DBAC((Vec3 *)&m1);
    mathutil_mtxA_rotate_x((RF(0xe0)*e));
    lbl_8006E0B4(RF(0xe8),RF(0x34),RF(0x34));
    fn_80072558();
    if (model4) fn_1_556B8(model4);
    v=RF(0x38); fn_1_5621C(v,v,v,v);
    { static const u32 fzgx_pool_u0[1]={0},fzgx_pool_u1[1]={0},fzgx_pool_u2[1]={0x3f800000}; u32 uz,uy,ux; ux=fzgx_pool_u0[0]; uy=fzgx_pool_u1[0]; uz=fzgx_pool_u2[0]; *(u32 *)&up.x=ux; *(u32 *)&up.y=uy; *(u32 *)&up.z=uz; { Vec3 temp={0.0f,0.0f,0.01f}; temp.x=x; temp.y=RF(0xec)*scale; eye=temp; } }
    lbl_8006D668(&eye);
    fn_8006E978(quat,&up,&eye);
    mathutil_mtxA_from_quat(quat);
    lbl_8006DB74(&m0);
    lbl_8006D758();
    lbl_8006E0B4(tx,RF(0x20)*scale,RF(0xd8));
    mathutil_mtxA_rotate_z((RF(0xf0)*a));
    mathutil_mtxA_rotate_x((RF(0xf4)*b));
    lbl_8006E14C(sz);
    lbl_8006DB74(&m1);
    fn_80072558();
    if (model5) fn_1_556B8(model5);
    if (c>RF(0x34)) fn_1_5621C(RF(0x38),(RD(0x10)-__fabs(c)),(RD(0x10)-__fabs(c)),RF(0x38));
    lbl_8006DBAC((Vec3 *)&m1);
    lbl_8006E0B4(RF(0xf8),RF(0x34),RF(0xfc));
    if (c>RF(0x34)) mathutil_mtxA_rotate_y((RF(0x100)*c));
    if (model6) fn_1_556B8(model6);
    v=RF(0x38); fn_1_5621C(v,v,v,v);
    if (c<RF(0x34)) fn_1_5621C(RF(0x38),(RD(0x10)-__fabs(c)),(RD(0x10)-__fabs(c)),RF(0x38));
    lbl_8006DBAC((Vec3 *)&m1);
    lbl_8006E0B4(RF(0x104),RF(0x34),RF(0xfc));
    if (c<RF(0x34)) mathutil_mtxA_rotate_y((RF(0x100)*c));
    if (model7) fn_1_556B8(model7);
    v=RF(0x38); fn_1_5621C(v,v,v,v);
    if ((lbl_1_bss_CC0>>6)&1) ctx->unk_138=5;
    if (ctx->unk_138>0) { v=RF(0x108); fn_1_56298(v,v,v,v); ctx->unk_138--; }
    lbl_8006DBAC((Vec3 *)&m1);
    fn_80072558();
    if (model1) fn_1_556B8(model1);
    lbl_8006DBAC((Vec3 *)&m1);
    fn_80072558();
    if (ctx->unk_138>0) { v=RF(0x108); fn_1_56298(v,v,v,v); }
    fn_1_556B8(model2);
    v=RF(0x34); fn_1_56298(v,v,v,v);
    fn_1_A722C();
}
#pragma opt_propagation reset
#undef RF
#undef RD
#undef RV
#undef RF_0x20
#undef RF_0x34
#undef RF_0x38
#undef RF_0xac
#undef RF_0xb0
#undef RF_0xb4
#undef RF_0xb8
#undef RF_0xbc
#undef RF_0xc0
#undef RF_0xc4
#undef RF_0xc8
#undef RF_0xcc
#undef RF_0xd0
#undef RF_0xd4
#undef RF_0xd8
#undef RF_0xdc
#undef RF_0xe0
#undef RF_0xe4
#undef RF_0xe8
#undef RF_0xec
#undef RF_0xf0
#undef RF_0xf4
#undef RF_0xf8
#undef RF_0xfc
#undef RF_0x100
#undef RF_0x104
#undef RF_0x108
/* fzgx:end fn_8_8E00 */

/* fzgx:begin fn_8_988C */
extern int sprintf(char *, const char *, ...);

struct fn_8_988C_lbl_801A6410 {
    u32 unk_0;
};






extern u32 lbl_1_bss_970;
extern const f32 lbl_8_rodata_194;

extern void DCFlushRange(void *, u32);
extern void fn_1_A8F78(void);
extern void fn_1_4BB0(void);

#ifdef __MWERKS__
#define T988C_DATA(data) uptr data
#define T988C_DATA_INIT(data) data = (uptr)(*(u8 (*)[])&lbl_8_data_7E50)
#define T988C_SRC_DECL(src) u32 *src
#define T988C_SRC_INIT(src, data) src = (u32 *)((data) + 0xe14)
#define T988C_SRC_NEXT(src) src += 2
#define T988C_NAME(src, i) (src)[0]
#define T988C_FMT_REP(data) ((const char *)((data) + 0xe78))
#define T988C_FMT_FZC(data) ((const char *)((data) + 0xe90))
#define T988C_FILE(data) ((const char *)((data) + 0xc84))
#else
#define T988C_DATA(data) (void)0
#define T988C_DATA_INIT(data) (void)0
#define T988C_SRC_DECL(src) (void)0
#define T988C_SRC_INIT(src, data) (void)0
#define T988C_SRC_NEXT(src) (void)0
#define T988C_NAME(src, i) title_step_name(i)
#define T988C_FMT_REP(data) title_data_8C5C_rep_format()
#define T988C_FMT_FZC(data) title_data_8C5C_fzc_format()
#define T988C_FILE(data) title_data_8AD4_text(0)
#endif

void fn_8_988C(void) {
    T988C_DATA(data);
    TitleOperationState *ctx;
    T988C_SRC_DECL(src);
    u32 *v25C;
    uptr *v13C;
    uptr *v160;
    uptr *v184;
    uptr *v1A8;
    uptr *v1CC;
    LoadFile res;
    u8 buf[0xfc];
    s32 i;
    uptr base;
    s32 j;
    uptr dest;

    T988C_DATA_INIT(data);
    ctx = &TITLE_OPERATION;
    fn_1_A8F78();
    fn_1_4BB0();
    fn_8006CE1C(lbl_8_rodata_194);
    lbl_1_bss_970 = 1200;
    T988C_SRC_INIT(src, data);
    v25C = ctx->unk_25C;
    v13C = ctx->unk_13C;
    v160 = ctx->unk_160;
    v184 = ctx->unk_184;
    v1A8 = ctx->unk_1A8;
    v1CC = ctx->unk_1CC[0];
    for (i = 0; i < 9; i++) {
        sprintf((char *)buf, T988C_FMT_REP(data), T988C_NAME(src, i));
        if (fn_1_45730((const char *)buf, &res) != 0) {
            v25C[0] = fn_1_45B2C(&res);
            v13C[0] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, v25C[0], T988C_FILE(data), 2454);
            DCFlushRange((void *)v13C[0], v25C[0] + 32);
            fn_1_458A0(&res, (void *)v13C[0], (v25C[0] + 31) & ~31, 0);
            fn_1_45850(&res);
        }
        sprintf((char *)buf, T988C_FMT_FZC(data), T988C_NAME(src, i));
        if (fn_1_45730((const char *)buf, &res) != 0) {
            v160[0] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x620, T988C_FILE(data), 2472);
            v184[0] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x1fc, T988C_FILE(data), 2473);
            v1A8[0] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x194, T988C_FILE(data), 2474);
            for (j = 0; j < 4; j++) {
                v1CC[j] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0xc0, T988C_FILE(data), 2476);
            }
            fn_1_458A0(&res, (void *)ctx->unk_8, (fn_1_45B2C(&res) + 31) & ~31, 0);
            fn_1_45850(&res);
            TITLE_SNAPSHOT_CONVERT((void *)ctx->unk_8);
            base = ctx->unk_8;
            fn_80008BA8((void *)v160[0], (void *)base, 0x5a0);
            fn_80008BA8((void *)v184[0], (void *)(base + 0x5a0), 0x1fc);
            dest = base + 0x79c;
            for (j = 0; j < 4; j++) {
                fn_80008BA8((void *)v1CC[j], (void *)dest, 0xc0);
                dest += 0xc0;
            }
            fn_80008BA8((void *)v1A8[0], (void *)dest, 0x194);
        }
        T988C_SRC_NEXT(src);
        v25C++;
        v13C++;
        v160++;
        v184++;
        v1A8++;
        v1CC += 4;
    }
}
/* fzgx:end fn_8_988C */

/* fzgx:begin fn_8_9B04 */
extern void fn_8_5C54(s32);

void fn_8_9B04(void) {
    fn_80008BA8((void *)TITLE_OPERATION.unk_8, (void *)TITLE_OPERATION.unk_13C[0], TITLE_OPERATION.unk_25C[0]);
    fn_8_5C54(1);
}
/* fzgx:end fn_8_9B04 */

/* fzgx:begin fn_8_9B40 */
// fn_8_9B40: empty in retail (single blr).
void fn_8_9B40(void) {
}
/* fzgx:end fn_8_9B40 */

/* fzgx:begin fn_8_9B44 */

typedef struct {
    u8 r, g, b, a;
} fn_8_9B44_Color;

typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x24];
} fn_8_9B44_Sub;

/* The TU's own .bss objects, addressed off one section base (lbl_8_bss_2A8). */
#ifdef __MWERKS__
s16 fn_8_988C__fzgx_obj_lbl_8_bss_2A8;
s32 fn_8_9B44_fzgx_obj_lbl_8_bss_2AC;
#else
#define fn_8_988C__fzgx_obj_lbl_8_bss_2A8 (*(s16 *)((u8 *)&lbl_8_bss_2A8 + 0x0))
#define fn_8_9B44_fzgx_obj_lbl_8_bss_2AC (*(s32 *)((u8 *)&lbl_8_bss_2AC + 0x0))
#endif
#ifdef __MWERKS__
s32 fn_8_9B44_fzgx_obj_lbl_8_bss_2B0;
#else
#define fn_8_9B44_fzgx_obj_lbl_8_bss_2B0 (*(s32 *)((u8 *)&lbl_8_bss_2B0 + 0x0))
#endif
#ifdef __MWERKS__
s32 fn_8_9B44_fzgx_obj_lbl_8_bss_2B4;
s32 fn_8_9B44_fzgx_obj_lbl_8_bss_2B8;
s32 fn_8_9B44_fzgx_obj_lbl_8_bss_2BC;
u8 fn_8_9B44_fzgx_obj_lbl_8_bss_2C0[0xC];
fn_8_9B44_Sub fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C;
fn_8_9B44_Sub fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_48;
fn_8_9B44_Sub fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_84;
fn_8_9B44_Sub fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0;
s32 fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_FC[4];
s32 fn_8_988C__fzgx_obj_lbl_8_bss_3CC;
s32 fn_8_988C__fzgx_obj_lbl_8_bss_3D0;
#else
#define fn_8_9B44_fzgx_obj_lbl_8_bss_2B4 (*(s32 *)((u8 *)&lbl_8_bss_2B4 + 0x0))
#define fn_8_9B44_fzgx_obj_lbl_8_bss_2B8 (*(s32 *)((u8 *)&lbl_8_bss_2B8 + 0x0))
#define fn_8_9B44_fzgx_obj_lbl_8_bss_2BC (*(s32 *)((u8 *)&lbl_8_bss_2BC + 0x0))
#define fn_8_9B44_fzgx_obj_lbl_8_bss_2C0 (*(u8 (*)[12])((u8 *)&lbl_8_bss_2C0 + 0x0))
#define fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C (*(fn_8_9B44_Sub *)((u8 *)&lbl_8_bss_2C0 + 0xC))
#define fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_48 (*(fn_8_9B44_Sub *)((u8 *)&lbl_8_bss_2C0 + 0x48))
#define fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_84 (*(fn_8_9B44_Sub *)((u8 *)&lbl_8_bss_2C0 + 0x84))
#define fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0 (*(fn_8_9B44_Sub *)((u8 *)&lbl_8_bss_2C0 + 0xC0))
#define fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_FC (*(s32 (*)[4])((u8 *)&lbl_8_bss_2C0 + 0xFC))
#define fn_8_988C__fzgx_obj_lbl_8_bss_3CC (*(s32 *)((u8 *)&lbl_8_bss_3CC + 0x0))
#define fn_8_988C__fzgx_obj_lbl_8_bss_3D0 (*(s32 *)((u8 *)&lbl_8_bss_3D0 + 0x0))
#endif



#pragma section RX ".fzgxpool" ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_primer_fn_8_9B44(void) {
    volatile u32 sink; /* primer: fixes the .bss first-access order */
    sink = fn_8_988C__fzgx_obj_lbl_8_bss_2A8;
    sink = fn_8_9B44_fzgx_obj_lbl_8_bss_2AC;
    sink = fn_8_9B44_fzgx_obj_lbl_8_bss_2B0;
    sink = fn_8_9B44_fzgx_obj_lbl_8_bss_2B4;
    sink = fn_8_9B44_fzgx_obj_lbl_8_bss_2B8;
    sink = fn_8_9B44_fzgx_obj_lbl_8_bss_2BC;
    sink = fn_8_9B44_fzgx_obj_lbl_8_bss_2C0[0];
    sink = fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C.unk_4;
    sink = fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_48.unk_4;
    sink = fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_84.unk_4;
    sink = fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0.unk_4;
    sink = fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_FC[0];
    sink = fn_8_988C__fzgx_obj_lbl_8_bss_3CC;
    sink = fn_8_988C__fzgx_obj_lbl_8_bss_3D0;
}

/* The retail TU's literal pool (lbl_8_rodata_160) in retail order, up to this function's
 * own literals. Dropped at integration. */
#pragma section code_type ".fzgxpool"
static void fzgx_pool_layout_00(void) {
    volatile f64 d;  /* fzgx-allow: S2 layout primer sink: MWCC pools literals in first-use order */
    volatile f32 s;  /* fzgx-allow: S2 layout primer sink */
    volatile s32 n;  /* fzgx-allow: S2 layout primer source */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.1f;
    s = 20.0f;
    s = 0.8333333f;
    s = n;
}
static const u32 fn_8_988C__fzgx_pool_30[1] = {0xFFFFFF00};
static void fzgx_pool_layout_34(void) {
    volatile f32 s;  /* fzgx-allow: S2 layout primer sink */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_988C__fzgx_pool_4C[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};
static const f32 fn_8_988C__fzgx_pool_64[1] = {0.3f};
static const u32 fn_8_988C__fzgx_pool_68[5] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};
static const f32 fn_8_988C__fzgx_pool_7C[12] = {
    0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.01f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.01f,
};
static void fzgx_pool_layout_AC(void) {
    volatile f32 s;  /* fzgx-allow: S2 layout primer sink */
    s = 60.0f;
}
static const f32 fn_8_988C__fzgx_pool_B0[23] = {
    0.7f, 0.01f, 240.0f, 45.0f, 0.001f, 100.0f, -200.0f, 120.0f, 200.0f, -120.0f, -0.01f,
    10.0f, -10240.0f, 1.8f, -1.8f, -20.0f, -4096.0f, -2048.0f, 1.1f, -0.51f, 4096.0f, -1.1f, 0.8f,
};
#pragma section code_type ".text"

/* Inlined helper: MWCC keeps an inline parameter a real variable (it is not propagated into
 * its single use), so the ratio is evaluated before the 2.0f / 1.0f constants. */

void fn_8_9B44(void) {
    f32 first;
    s32 x;
    f32 t;
    f32 alpha;
    f32 f;
    f64 blend;

    if (fn_8_988C__fzgx_obj_lbl_8_bss_3CC == fn_8_988C__fzgx_obj_lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9100100);
    }
    if (fn_8_988C__fzgx_obj_lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)fn_8_988C__fzgx_obj_lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (fn_8_988C__fzgx_obj_lbl_8_bss_3CC > fn_8_988C__fzgx_obj_lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(fn_8_988C__fzgx_obj_lbl_8_bss_3D0 - fn_8_988C__fzgx_obj_lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);

    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(((char **)lbl_8_data_96AC)[lbl_801A66B4]);
    fn_1_49738(0);
    {
        fn_8_9B44_Color arg;
        fn_8_9B44_Color color = {255, 255, 255, 0};
        color.a = 255.0f * alpha;
        arg = color;
        fn_1_4D0D4(&arg, 20.0f);
    }

    if (fn_8_988C__fzgx_obj_lbl_8_bss_3CC < fn_8_988C__fzgx_obj_lbl_8_bss_3D0 - 180) {
        /* alpha is reused as the curve scale from here on */
        alpha = (f32)fn_8_988C__fzgx_obj_lbl_8_bss_3CC / (fn_8_988C__fzgx_obj_lbl_8_bss_3D0 - 180);
        alpha = 2.0f * (1.0f - alpha);
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        first = FN_1_9E14C(lbl_8_data_95B8.unk_0, (void *)lbl_8_data_95B8.unk_4, 0.0f);
        FN_1_9E14C(lbl_8_data_95B8.unk_8, (void *)lbl_8_data_95B8.unk_C, 0.0f);
        FN_1_9E14C(lbl_8_data_95B8.unk_10, (void *)lbl_8_data_95B8.unk_14, 0.0f);
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C.unk_C = FN_1_9E14C(lbl_8_data_95B8.unk_0, (void *)lbl_8_data_95B8.unk_4, alpha);
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C.unk_10 = FN_1_9E14C(lbl_8_data_95B8.unk_8, (void *)lbl_8_data_95B8.unk_C, alpha);
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C.unk_14 = FN_1_9E14C(lbl_8_data_95B8.unk_10, (void *)lbl_8_data_95B8.unk_14, alpha);
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C.unk_4 = FN_1_9E14C(lbl_8_data_95B8.unk_18, (void *)lbl_8_data_95B8.unk_1C, alpha);
        /* the product is held, so it stays fmul + fadd */
        blend = 0.85 * (fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C.unk_C - first);
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C.unk_C = first + blend;
    }

    fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0.unk_C = -160.0f;
    fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0.unk_10 = 90.0f;
    if (fn_8_988C__fzgx_obj_lbl_8_bss_3CC > fn_8_988C__fzgx_obj_lbl_8_bss_3D0 - 60) {
        f = (fn_8_988C__fzgx_obj_lbl_8_bss_3D0 - fn_8_988C__fzgx_obj_lbl_8_bss_3CC) / 60.0f;
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0.unk_4 = f;
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0.unk_4 = f * f;
    } else if (fn_8_988C__fzgx_obj_lbl_8_bss_3CC < 60) {
        f = fn_8_988C__fzgx_obj_lbl_8_bss_3CC / 60.0f;
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0.unk_4 = f;
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0.unk_4 = f * f;
    } else {
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_C0.unk_4 = 1.0f;
    }
    fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_FC[0] = 0;
    if (fn_8_988C__fzgx_obj_lbl_8_bss_3CC < fn_8_988C__fzgx_obj_lbl_8_bss_3D0 - 90 && fn_8_988C__fzgx_obj_lbl_8_bss_3CC > fn_8_988C__fzgx_obj_lbl_8_bss_3D0 - 180 &&
        fn_8_988C__fzgx_obj_lbl_8_bss_3CC % 30 > 10) {
        fn_8_988C__fn_8_9B44_lbl_8_bss_2C0__fzgx_offset_FC[0] = 1;
    }
}
/* fzgx:end fn_8_9B44 */

/* fzgx:begin fn_8_9FB4 */

typedef struct {
    u8 r, g, b, a;
} Color_8_9FB4;

typedef struct {
    s32 type;
    f32 time;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} CurveKey_8_9FB4;

typedef struct {
    s16 unk_0;
    u8 pad_2[0x2];
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x24];
} Sprite_8_9FB4;





/* Pool primers: fix the TU literal pool's first-use order (dropped at integration). */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s16 fn_8_9FB4__fzgx_obj_lbl_8_bss_2A8;
#else
#define fn_8_9FB4__fzgx_obj_lbl_8_bss_2A8 (*(s16 *)((u8 *)&lbl_8_bss_2A8 + 0x0))
#endif
u16 fn_8_9FB4__fzgx_pool_lbl_8_bss_2A8_gap_2AA;
#ifdef __MWERKS__
u32 fn_8_9FB4__fzgx_obj_lbl_8_bss_2AC;
#else
#define fn_8_9FB4__fzgx_obj_lbl_8_bss_2AC (*(u32 *)((u8 *)&lbl_8_bss_2AC + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_9FB4__fzgx_obj_lbl_8_bss_2B0;
#else
#define fn_8_9FB4__fzgx_obj_lbl_8_bss_2B0 (*(u32 *)((u8 *)&lbl_8_bss_2B0 + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_9FB4__lbl_8_bss_2B4;
u32 fn_8_9FB4__lbl_8_bss_2B8;
u32 fn_8_9FB4__lbl_8_bss_2BC;
#else
#define fn_8_9FB4__lbl_8_bss_2B4 (*(u32 *)((u8 *)&lbl_8_bss_2B4 + 0x0))
#define fn_8_9FB4__lbl_8_bss_2B8 (*(u32 *)((u8 *)&lbl_8_bss_2B8 + 0x0))
#define fn_8_9FB4__lbl_8_bss_2BC (*(u32 *)((u8 *)&lbl_8_bss_2BC + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_9FB4__fzgx_obj_lbl_8_bss_2C0[3];
Sprite_8_9FB4 fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C[2];
Sprite_8_9FB4 fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84;
Sprite_8_9FB4 fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C0;
u32 fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_FC[4];
s32 fn_8_9FB4__fzgx_obj_lbl_8_bss_3CC;
s32 fn_8_9FB4__fzgx_obj_lbl_8_bss_3D0;
u32 fn_8_9FB4__lbl_8_bss_3D0__fzgx_offset_4[91];
#else
#define fn_8_9FB4__fzgx_obj_lbl_8_bss_2C0 (*(u32 (*)[3])((u8 *)&lbl_8_bss_2C0 + 0x0))
#define fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C (*(Sprite_8_9FB4 (*)[2])((u8 *)&lbl_8_bss_2C0 + 0xC))
#define fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84 (*(Sprite_8_9FB4 *)((u8 *)&lbl_8_bss_2C0 + 0x84))
#define fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C0 (*(Sprite_8_9FB4 *)((u8 *)&lbl_8_bss_2C0 + 0xC0))
#define fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_FC (*(u32 (*)[4])((u8 *)&lbl_8_bss_2C0 + 0xFC))
#define fn_8_9FB4__fzgx_obj_lbl_8_bss_3CC (*(s32 *)((u8 *)&lbl_8_bss_3CC + 0x0))
#define fn_8_9FB4__fzgx_obj_lbl_8_bss_3D0 (*(s32 *)((u8 *)&lbl_8_bss_3D0 + 0x0))
#define fn_8_9FB4__lbl_8_bss_3D0__fzgx_offset_4 (*(u32 (*)[91])((u8 *)&lbl_8_bss_3D0 + 0x4))
#endif

#pragma section code_type ".fzgxpool"
static void fn_8_9FB4_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_8_9FB4__fzgx_obj_lbl_8_bss_2A8;
    s = *(u8 *)&fn_8_9FB4__fzgx_pool_lbl_8_bss_2A8_gap_2AA;
    s = *(u8 *)&fn_8_9FB4__fzgx_obj_lbl_8_bss_2AC;
    s = *(u8 *)&fn_8_9FB4__fzgx_obj_lbl_8_bss_2B0;
    s = *(u8 *)&fn_8_9FB4__lbl_8_bss_2B4;
    s = *(u8 *)&fn_8_9FB4__lbl_8_bss_2B8;
    s = *(u8 *)&fn_8_9FB4__lbl_8_bss_2BC;
    s = *(u8 *)&fn_8_9FB4__fzgx_obj_lbl_8_bss_2C0;
    s = *(u8 *)&fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C;
    s = *(u8 *)&fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84;
    s = *(u8 *)&fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C0;
    s = *(u8 *)&fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_FC;
    s = *(u8 *)&fn_8_9FB4__fzgx_obj_lbl_8_bss_3CC;
    s = *(u8 *)&fn_8_9FB4__fzgx_obj_lbl_8_bss_3D0;
    s = *(u8 *)&fn_8_9FB4__lbl_8_bss_3D0__fzgx_offset_4;
}
#pragma section code_type ".text"


#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_9FB4_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.1f;
    s = 20.0f;
    s = 0.8333333f;
    d = 4503601774854144.0;
}
static const u32 fn_8_9FB4_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_9FB4_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_9FB4_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_9FB4_fzgx_pool_prime3(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_9FB4_fzgx_pool_table4[49] = {  /* fzgx-allow: A1 retail pool bytes */
    0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x3E99999A, 0xFFFFFF00,
    0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0, 0, 0x3F800000, 0,
    0, 0x3C23D70A, 0, 0, 0x3F800000, 0, 0, 0x3C23D70A,
    0x42700000, 0x3F333333, 0x3C23D70A, 0x43700000, 0x42340000, 0x3A83126F, 0x42C80000, 0xC3480000,
    0x42F00000, 0x43480000, 0xC2F00000, 0xBC23D70A, 0x41200000, 0xC6200000, 0x3FE66666, 0xBFE66666,
    0xC1A00000, 0xC5800000, 0xC5000000, 0x3F8CCCCD, 0xBF028F5C, 0x45800000, 0xBF8CCCCD, 0x3F4CCCCD,
    0xFFFFFF00
};
__declspec(section ".fzgxpool") static void fn_8_9FB4_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_9FB4_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_9FB4_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
#pragma section code_type ".text"

void fn_8_9FB4(void) {
    s32 x;
    s32 end;
    s32 cnt;
    f32 t;
    f32 sq;
    f32 base;
    f64 d;

    
    cnt = fn_8_9FB4__fzgx_obj_lbl_8_bss_3CC;
    if (cnt < 15.0) {
        t = 1.0 - (f32)cnt / 15.0;
        x = 320.0f + (640.0f * t);
    } else {
        end = fn_8_9FB4__fzgx_obj_lbl_8_bss_3D0;
        if (cnt > end - 15.0) {
            t = 1.0 - (f32)(end - cnt) / 15.0;
            x = 320.0f - (640.0f * t);
        } else {
            t = 0.0f;
            x = 320;
        }
    }
    sq = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(sq);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(((char **)lbl_8_data_9778)[lbl_801A66B4]);
    fn_1_49738(0);
    {
        Color_8_9FB4 arg;
        Color_8_9FB4 color = { 0xFF, 0xFF, 0xFF, 0x00 };

        color.a = 255.0f * sq;
        arg = color;
        fn_1_4D0D4(&arg, 20.0f);
    }

    {
    s32 duration;
    if (fn_8_9FB4__fzgx_obj_lbl_8_bss_3CC > fn_8_9FB4__fzgx_obj_lbl_8_bss_3D0 - 30) {
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C[0].unk_C = 112.0f - 272.0f * (fn_8_9FB4__fzgx_obj_lbl_8_bss_3D0 - fn_8_9FB4__fzgx_obj_lbl_8_bss_3CC) / 30.0f;
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C[0].unk_10 = 90.0f;
    } else {
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C[0].unk_C = -160.0f;
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C[0].unk_10 = 90.0f;
    }
    fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_C[0].unk_0 = 0;
    fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84.unk_0 = lbl_801A66A0 << 9;
    duration = fn_8_9FB4__fzgx_obj_lbl_8_bss_3D0 - 90;
    if (fn_8_9FB4__fzgx_obj_lbl_8_bss_3CC < duration) {
        t = (f32)fn_8_9FB4__fzgx_obj_lbl_8_bss_3CC / duration;
        t = 2.0f * (1.0f - t);
        if (t > 1.0f) {
            t = 1.0f;
        }
        base = FN_1_9E14C(lbl_8_data_9270.unk_0, (CurveKey_8_9FB4 *)lbl_8_data_9270.unk_4, 0.0f);
        FN_1_9E14C(lbl_8_data_9270.unk_8, (CurveKey_8_9FB4 *)lbl_8_data_9270.unk_C, 0.0f);
        FN_1_9E14C(lbl_8_data_9270.unk_10, (CurveKey_8_9FB4 *)lbl_8_data_9270.unk_14, 0.0f);
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84.unk_C = FN_1_9E14C(lbl_8_data_9270.unk_0, (CurveKey_8_9FB4 *)lbl_8_data_9270.unk_4, t);
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84.unk_10 = FN_1_9E14C(lbl_8_data_9270.unk_8, (CurveKey_8_9FB4 *)lbl_8_data_9270.unk_C, t);
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84.unk_14 = FN_1_9E14C(lbl_8_data_9270.unk_10, (CurveKey_8_9FB4 *)lbl_8_data_9270.unk_14, t);
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84.unk_10 -= 70.0f;
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84.unk_4 = FN_1_9E14C(lbl_8_data_9270.unk_18, (CurveKey_8_9FB4 *)lbl_8_data_9270.unk_1C, t);
        d = 0.85 * (fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84.unk_C - base);
        fn_8_9FB4__lbl_8_bss_2C0__fzgx_offset_84.unk_C = base + d;
    }
    }
}
/* fzgx:end fn_8_9FB4 */

/* fzgx:begin fn_8_A3A4 */
#ifdef __MWERKS__
extern u8 fn_8_6C90__fzgx_offset_0[];
extern u8 fn_8_6F1C__fzgx_offset_0[];
extern u8 fn_8_71A8__fzgx_offset_0[];
extern u8 fn_8_7484__fzgx_offset_0[];
extern u8 fn_8_7734__fzgx_offset_0[];
extern u8 fn_8_79C0__fzgx_offset_0[];
extern u8 fn_8_7C4C__fzgx_offset_0[];
extern u8 fn_8_7EFC__fzgx_offset_0[];
extern u8 fn_8_81AC__fzgx_offset_0[];
extern u8 fn_8_8440__fzgx_offset_0[];
extern u8 fn_8_86FC__fzgx_offset_0[];
extern u8 fn_8_89B8__fzgx_offset_0[];
extern u8 fn_8_8C44__fzgx_offset_0[];
extern u8 fn_8_8C48__fzgx_offset_0[];
extern u8 fn_8_8C80__fzgx_offset_0[];
extern u8 fn_8_8E00__fzgx_offset_0[];
extern u8 fn_8_988C__fzgx_offset_0[];
extern u8 fn_8_9B04__fzgx_offset_0[];
extern u8 fn_8_9B40__fzgx_offset_0[];
extern u8 fn_8_9B44__fzgx_offset_0[];
extern u8 fn_8_9FB4__fzgx_offset_0[];
extern u8 fn_8_A3A4__fzgx_offset_0[];
extern u8 fn_8_A954__fzgx_offset_0[];
extern u8 fn_8_ABBC__fzgx_offset_0[];
extern u8 fn_8_ADF4__fzgx_offset_0[];
extern u8 fn_8_B138__fzgx_offset_0[];
extern u8 fn_8_B380__fzgx_offset_0[];
extern u8 fn_8_B840__fzgx_offset_0[];
extern u8 fn_8_BAEC__fzgx_offset_0[];
extern u8 fn_8_BC04__fzgx_offset_0[];
extern u8 lbl_8_data_7E50__fzgx_offset_0[];
extern u8 lbl_8_data_7E54__fzgx_offset_0[];
extern u8 lbl_8_data_7E60__fzgx_offset_0[];
extern u8 lbl_8_data_7E6C__fzgx_offset_0[];
extern u8 lbl_8_data_7E78__fzgx_offset_0[];
extern u8 lbl_8_data_7E84__fzgx_offset_0[];
extern u8 lbl_8_data_7E8C__fzgx_offset_0[];
extern u8 lbl_8_data_7E94__fzgx_offset_0[];
extern u8 lbl_8_data_7E9C__fzgx_offset_0[];
extern u8 lbl_8_data_7EA4__fzgx_offset_0[];
extern u8 lbl_8_data_7EB0__fzgx_offset_0[];
extern u8 lbl_8_data_7EC0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED8__fzgx_offset_0[];
extern u8 lbl_8_data_7EE0__fzgx_offset_0[];
extern u8 lbl_8_data_7EEC__fzgx_offset_0[];
extern u8 lbl_8_data_7EF8__fzgx_offset_0[];
extern u8 lbl_8_data_7F08__fzgx_offset_0[];
extern u8 lbl_8_data_7F10__fzgx_offset_0[];
extern u8 lbl_8_data_7F1C__fzgx_offset_0[];
extern u8 lbl_8_data_7F28__fzgx_offset_0[];
extern u8 lbl_8_data_7F38__fzgx_offset_0[];
extern u8 lbl_8_data_7F40__fzgx_offset_0[];
extern u8 lbl_8_data_7F4C__fzgx_offset_0[];
extern u8 lbl_8_data_7F58__fzgx_offset_0[];
extern u8 lbl_8_data_7F68__fzgx_offset_0[];
extern u8 lbl_8_data_7F70__fzgx_offset_0[];
extern u8 lbl_8_data_7F7C__fzgx_offset_0[];
extern u8 lbl_8_data_7F84__fzgx_offset_0[];
extern u8 lbl_8_data_7F90__fzgx_offset_0[];
extern u8 lbl_8_data_7FA0__fzgx_offset_0[];
extern u8 lbl_8_data_7FAC__fzgx_offset_0[];
extern u8 lbl_8_data_7FB8__fzgx_offset_0[];
extern u8 lbl_8_data_7FC0__fzgx_offset_0[];
extern u8 lbl_8_data_7FD4__fzgx_offset_0[];
extern u8 lbl_8_data_7FE4__fzgx_offset_0[];
extern u8 lbl_8_data_7FF4__fzgx_offset_0[];
extern u8 lbl_8_data_8000__fzgx_offset_0[];
extern u8 lbl_8_data_800C__fzgx_offset_0[];
extern u8 lbl_8_data_801C__fzgx_offset_0[];
extern u8 lbl_8_data_8024__fzgx_offset_0[];
extern u8 lbl_8_data_8030__fzgx_offset_0[];
extern u8 lbl_8_data_8038__fzgx_offset_0[];
extern u8 lbl_8_data_8040__fzgx_offset_0[];
extern u8 lbl_8_data_8048__fzgx_offset_0[];
extern u8 lbl_8_data_8104__fzgx_offset_0[];
extern u8 lbl_8_data_8110__fzgx_offset_0[];
extern u8 lbl_8_data_8118__fzgx_offset_0[];
extern u8 lbl_8_data_8124__fzgx_offset_0[];
extern u8 lbl_8_data_812C__fzgx_offset_0[];
extern u8 lbl_8_data_8138__fzgx_offset_0[];
extern u8 lbl_8_data_8140__fzgx_offset_0[];
extern u8 lbl_8_data_8148__fzgx_offset_0[];
extern u8 lbl_8_data_816C__fzgx_offset_0[];
extern u8 lbl_8_data_8174__fzgx_offset_0[];
extern u8 lbl_8_data_819C__fzgx_offset_0[];
extern u8 lbl_8_data_81AC__fzgx_offset_0[];
extern u8 lbl_8_data_81B0__fzgx_offset_0[];
extern u8 lbl_8_data_81D4__fzgx_offset_0[];
extern u8 lbl_8_data_81E0__fzgx_offset_0[];
extern u8 lbl_8_data_8208__fzgx_offset_0[];
extern u8 lbl_8_data_8214__fzgx_offset_0[];
extern u8 lbl_8_data_823C__fzgx_offset_0[];
extern u8 lbl_8_data_8248__fzgx_offset_0[];
extern u8 lbl_8_data_8270__fzgx_offset_0[];
extern u8 lbl_8_data_827C__fzgx_offset_0[];
extern u8 lbl_8_data_82A4__fzgx_offset_0[];
extern u8 lbl_8_data_82C0__fzgx_offset_0[];
extern u8 lbl_8_data_82FC__fzgx_offset_0[];
extern u8 lbl_8_data_8328__fzgx_offset_0[];
extern u8 lbl_8_data_835C__fzgx_offset_0[];
extern u8 lbl_8_data_8368__fzgx_offset_0[];
extern u8 lbl_8_data_8394__fzgx_offset_0[];
extern u8 lbl_8_data_83B8__fzgx_offset_0[];
extern u8 lbl_8_data_83FC__fzgx_offset_0[];
extern u8 lbl_8_data_8438__fzgx_offset_0[];
extern u8 lbl_8_data_8448__fzgx_offset_0[];
extern u8 lbl_8_data_8470__fzgx_offset_0[];
extern u8 lbl_8_data_8490__fzgx_offset_0[];
extern u8 lbl_8_data_84D0__fzgx_offset_0[];
extern u8 lbl_8_data_84DC__fzgx_offset_0[];
extern u8 lbl_8_data_8504__fzgx_offset_0[];
extern u8 lbl_8_data_8528__fzgx_offset_0[];
extern u8 lbl_8_data_856C__fzgx_offset_0[];
extern u8 lbl_8_data_8578__fzgx_offset_0[];
extern u8 lbl_8_data_85A0__fzgx_offset_0[];
extern u8 lbl_8_data_85D8__fzgx_offset_0[];
extern u8 lbl_8_data_8618__fzgx_offset_0[];
extern u8 lbl_8_data_8644__fzgx_offset_0[];
extern u8 lbl_8_data_868C__fzgx_offset_0[];
extern u8 lbl_8_data_8698__fzgx_offset_0[];
extern u8 lbl_8_data_86BC__fzgx_offset_0[];
extern u8 lbl_8_data_86E8__fzgx_offset_0[];
extern u8 lbl_8_data_871C__fzgx_offset_0[];
extern u8 lbl_8_data_874C__fzgx_offset_0[];
extern u8 lbl_8_data_8788__fzgx_offset_0[];
extern u8 lbl_8_data_87B4__fzgx_offset_0[];
extern u8 lbl_8_data_87F4__fzgx_offset_0[];
extern u8 lbl_8_data_881C__fzgx_offset_0[];
extern u8 lbl_8_data_8858__fzgx_offset_0[];
extern u8 lbl_8_data_8868__fzgx_offset_0[];
extern u8 lbl_8_data_8894__fzgx_offset_0[];
extern u8 lbl_8_data_88AC__fzgx_offset_0[];
extern u8 lbl_8_data_88E8__fzgx_offset_0[];
extern u8 lbl_8_data_8914__fzgx_offset_0[];
extern u8 lbl_8_data_891C__fzgx_offset_0[];
extern u8 lbl_8_data_893C__fzgx_offset_0[];
extern u8 lbl_8_data_8958__fzgx_offset_0[];
extern u8 lbl_8_data_898C__fzgx_offset_0[];
extern u8 lbl_8_data_89B0__fzgx_offset_0[];
extern u8 lbl_8_data_89E4__fzgx_offset_0[];
extern u8 lbl_8_data_89EC__fzgx_offset_0[];
extern u8 lbl_8_data_8A10__fzgx_offset_0[];
extern u8 lbl_8_data_8A38__fzgx_offset_0[];
extern u8 lbl_8_data_8A70__fzgx_offset_0[];
extern u8 lbl_8_data_8A98__fzgx_offset_0[];
extern u8 lbl_8_data_8BF8__fzgx_offset_0[];
extern u8 lbl_8_data_8C04__fzgx_offset_0[];
extern u8 lbl_8_data_8C10__fzgx_offset_0[];
extern u8 lbl_8_data_8C1C__fzgx_offset_0[];
extern u8 lbl_8_data_8C28__fzgx_offset_0[];
extern u8 lbl_8_data_8C34__fzgx_offset_0[];
extern u8 lbl_8_data_8C40__fzgx_offset_0[];
extern u8 lbl_8_data_8C48__fzgx_offset_0[];
extern u8 lbl_8_data_8C5C__fzgx_offset_0[];
extern u8 lbl_8_data_8CF8__fzgx_offset_0[];
extern u8 lbl_8_data_8E4C__fzgx_offset_0[];
extern u8 lbl_8_data_8F8C__fzgx_offset_0[];
extern u8 lbl_8_data_8FB4__fzgx_offset_0[];
extern u8 lbl_8_data_8FF0__fzgx_offset_0[];
extern u8 lbl_8_data_9054__fzgx_offset_0[];
extern u8 lbl_8_data_911C__fzgx_offset_0[];
extern u8 lbl_8_data_91D0__fzgx_offset_0[];
extern u8 lbl_8_data_91F8__fzgx_offset_0[];
extern u8 lbl_8_data_9234__fzgx_offset_0[];
extern u8 lbl_8_data_9298__fzgx_offset_0[];
extern u8 lbl_8_data_93C4__fzgx_offset_0[];
extern u8 lbl_8_data_9518__fzgx_offset_0[];
extern u8 lbl_8_data_9540__fzgx_offset_0[];
extern u8 lbl_8_data_957C__fzgx_offset_0[];
extern u8 lbl_8_data_9668__fzgx_offset_0[];
extern u8 lbl_8_data_9690__fzgx_offset_0[];
extern u8 lbl_8_data_96C4__fzgx_offset_0[];
extern u8 lbl_8_data_970C__fzgx_offset_0[];
extern u8 lbl_8_data_9790__fzgx_offset_0[];
extern u8 lbl_8_data_97DC__fzgx_offset_0[];
extern u8 lbl_8_data_9844__fzgx_offset_0[];
extern u8 lbl_8_data_989C__fzgx_offset_0[];
extern u8 lbl_8_data_9924__fzgx_offset_0[];
extern u8 lbl_8_data_9970__fzgx_offset_0[];
extern u8 lbl_8_data_99D4__fzgx_offset_0[];
extern u8 lbl_8_data_9A30__fzgx_offset_0[];
extern u8 lbl_8_data_9AD0__fzgx_offset_0[];
extern u8 lbl_8_data_9B24__fzgx_offset_0[];
extern u8 lbl_8_data_9BA4__fzgx_offset_0[];
extern u8 lbl_8_data_9C04__fzgx_offset_0[];
extern u8 lbl_8_data_9CB8__fzgx_offset_0[];
extern u8 lbl_8_data_9D44__fzgx_offset_0[];
extern u8 lbl_8_data_9E1C__fzgx_offset_0[];
extern u8 lbl_8_data_9F44__fzgx_offset_0[];
#else
FZGX_OWNER(fn_8_6C90);
FZGX_OWNER(fn_8_6F1C);
FZGX_OWNER(fn_8_71A8);
FZGX_OWNER(fn_8_7484);
FZGX_OWNER(fn_8_7734);
FZGX_OWNER(fn_8_79C0);
FZGX_OWNER(fn_8_7C4C);
FZGX_OWNER(fn_8_7EFC);
FZGX_OWNER(fn_8_81AC);
FZGX_OWNER(fn_8_8440);
FZGX_OWNER(fn_8_86FC);
FZGX_OWNER(fn_8_89B8);
FZGX_OWNER(fn_8_8C44);
FZGX_OWNER(fn_8_8C48);
FZGX_OWNER(fn_8_8C80);
FZGX_OWNER(fn_8_8E00);
FZGX_OWNER(fn_8_988C);
FZGX_OWNER(fn_8_9B04);
FZGX_OWNER(fn_8_9B40);
FZGX_OWNER(fn_8_9B44);
FZGX_OWNER(fn_8_9FB4);
FZGX_OWNER(fn_8_A3A4);
FZGX_OWNER(fn_8_A954);
FZGX_OWNER(fn_8_ABBC);
FZGX_OWNER(fn_8_ADF4);
FZGX_OWNER(fn_8_B138);
FZGX_OWNER(fn_8_B380);
FZGX_OWNER(fn_8_B840);
FZGX_OWNER(fn_8_BAEC);
FZGX_OWNER(fn_8_BC04);
FZGX_OWNER(lbl_8_data_7E50);
FZGX_OWNER(lbl_8_data_7E54);
FZGX_OWNER(lbl_8_data_7E60);
FZGX_OWNER(lbl_8_data_7E6C);
FZGX_OWNER(lbl_8_data_7E78);
FZGX_OWNER(lbl_8_data_7E84);
FZGX_OWNER(lbl_8_data_7E8C);
FZGX_OWNER(lbl_8_data_7E94);
FZGX_OWNER(lbl_8_data_7E9C);
FZGX_OWNER(lbl_8_data_7EA4);
FZGX_OWNER(lbl_8_data_7EB0);
FZGX_OWNER(lbl_8_data_7EC0);
FZGX_OWNER(lbl_8_data_7ED0);
FZGX_OWNER(lbl_8_data_7ED8);
FZGX_OWNER(lbl_8_data_7EE0);
FZGX_OWNER(lbl_8_data_7EEC);
FZGX_OWNER(lbl_8_data_7EF8);
FZGX_OWNER(lbl_8_data_7F08);
FZGX_OWNER(lbl_8_data_7F10);
FZGX_OWNER(lbl_8_data_7F1C);
FZGX_OWNER(lbl_8_data_7F28);
FZGX_OWNER(lbl_8_data_7F38);
FZGX_OWNER(lbl_8_data_7F40);
FZGX_OWNER(lbl_8_data_7F4C);
FZGX_OWNER(lbl_8_data_7F58);
FZGX_OWNER(lbl_8_data_7F68);
FZGX_OWNER(lbl_8_data_7F70);
FZGX_OWNER(lbl_8_data_7F7C);
FZGX_OWNER(lbl_8_data_7F84);
FZGX_OWNER(lbl_8_data_7F90);
FZGX_OWNER(lbl_8_data_7FA0);
FZGX_OWNER(lbl_8_data_7FAC);
FZGX_OWNER(lbl_8_data_7FB8);
FZGX_OWNER(lbl_8_data_7FC0);
FZGX_OWNER(lbl_8_data_7FD4);
FZGX_OWNER(lbl_8_data_7FE4);
FZGX_OWNER(lbl_8_data_7FF4);
FZGX_OWNER(lbl_8_data_8000);
FZGX_OWNER(lbl_8_data_800C);
FZGX_OWNER(lbl_8_data_801C);
FZGX_OWNER(lbl_8_data_8024);
FZGX_OWNER(lbl_8_data_8030);
FZGX_OWNER(lbl_8_data_8038);
FZGX_OWNER(lbl_8_data_8040);
FZGX_OWNER(lbl_8_data_8048);
FZGX_OWNER(lbl_8_data_8104);
FZGX_OWNER(lbl_8_data_8110);
FZGX_OWNER(lbl_8_data_8118);
FZGX_OWNER(lbl_8_data_8124);
FZGX_OWNER(lbl_8_data_812C);
FZGX_OWNER(lbl_8_data_8138);
FZGX_OWNER(lbl_8_data_8140);
FZGX_OWNER(lbl_8_data_8148);
FZGX_OWNER(lbl_8_data_816C);
FZGX_OWNER(lbl_8_data_8174);
FZGX_OWNER(lbl_8_data_819C);
FZGX_OWNER(lbl_8_data_81AC);
FZGX_OWNER(lbl_8_data_81B0);
FZGX_OWNER(lbl_8_data_81D4);
FZGX_OWNER(lbl_8_data_81E0);
FZGX_OWNER(lbl_8_data_8208);
FZGX_OWNER(lbl_8_data_8214);
FZGX_OWNER(lbl_8_data_823C);
FZGX_OWNER(lbl_8_data_8248);
FZGX_OWNER(lbl_8_data_8270);
FZGX_OWNER(lbl_8_data_827C);
FZGX_OWNER(lbl_8_data_82A4);
FZGX_OWNER(lbl_8_data_82C0);
FZGX_OWNER(lbl_8_data_82FC);
FZGX_OWNER(lbl_8_data_8328);
FZGX_OWNER(lbl_8_data_835C);
FZGX_OWNER(lbl_8_data_8368);
FZGX_OWNER(lbl_8_data_8394);
FZGX_OWNER(lbl_8_data_83B8);
FZGX_OWNER(lbl_8_data_83FC);
FZGX_OWNER(lbl_8_data_8438);
FZGX_OWNER(lbl_8_data_8448);
FZGX_OWNER(lbl_8_data_8470);
FZGX_OWNER(lbl_8_data_8490);
FZGX_OWNER(lbl_8_data_84D0);
FZGX_OWNER(lbl_8_data_84DC);
FZGX_OWNER(lbl_8_data_8504);
FZGX_OWNER(lbl_8_data_8528);
FZGX_OWNER(lbl_8_data_856C);
FZGX_OWNER(lbl_8_data_8578);
FZGX_OWNER(lbl_8_data_85A0);
FZGX_OWNER(lbl_8_data_85D8);
FZGX_OWNER(lbl_8_data_8618);
FZGX_OWNER(lbl_8_data_8644);
FZGX_OWNER(lbl_8_data_868C);
FZGX_OWNER(lbl_8_data_8698);
FZGX_OWNER(lbl_8_data_86BC);
FZGX_OWNER(lbl_8_data_86E8);
FZGX_OWNER(lbl_8_data_871C);
FZGX_OWNER(lbl_8_data_874C);
FZGX_OWNER(lbl_8_data_8788);
FZGX_OWNER(lbl_8_data_87B4);
FZGX_OWNER(lbl_8_data_87F4);
FZGX_OWNER(lbl_8_data_881C);
FZGX_OWNER(lbl_8_data_8858);
FZGX_OWNER(lbl_8_data_8868);
FZGX_OWNER(lbl_8_data_8894);
FZGX_OWNER(lbl_8_data_88AC);
FZGX_OWNER(lbl_8_data_88E8);
FZGX_OWNER(lbl_8_data_8914);
FZGX_OWNER(lbl_8_data_891C);
FZGX_OWNER(lbl_8_data_893C);
FZGX_OWNER(lbl_8_data_8958);
FZGX_OWNER(lbl_8_data_898C);
FZGX_OWNER(lbl_8_data_89B0);
FZGX_OWNER(lbl_8_data_89E4);
FZGX_OWNER(lbl_8_data_89EC);
FZGX_OWNER(lbl_8_data_8A10);
FZGX_OWNER(lbl_8_data_8A38);
FZGX_OWNER(lbl_8_data_8A70);
FZGX_OWNER(lbl_8_data_8A98);
FZGX_OWNER(lbl_8_data_8BF8);
FZGX_OWNER(lbl_8_data_8C04);
FZGX_OWNER(lbl_8_data_8C10);
FZGX_OWNER(lbl_8_data_8C1C);
FZGX_OWNER(lbl_8_data_8C28);
FZGX_OWNER(lbl_8_data_8C34);
FZGX_OWNER(lbl_8_data_8C40);
FZGX_OWNER(lbl_8_data_8C48);
FZGX_OWNER(lbl_8_data_8C5C);
FZGX_OWNER(lbl_8_data_8CF8);
FZGX_OWNER(lbl_8_data_8E4C);
FZGX_OWNER(lbl_8_data_8F8C);
FZGX_OWNER(lbl_8_data_8FB4);
FZGX_OWNER(lbl_8_data_8FF0);
FZGX_OWNER(lbl_8_data_9054);
FZGX_OWNER(lbl_8_data_911C);
FZGX_OWNER(lbl_8_data_91D0);
FZGX_OWNER(lbl_8_data_91F8);
FZGX_OWNER(lbl_8_data_9234);
FZGX_OWNER(lbl_8_data_9298);
FZGX_OWNER(lbl_8_data_93C4);
FZGX_OWNER(lbl_8_data_9518);
FZGX_OWNER(lbl_8_data_9540);
FZGX_OWNER(lbl_8_data_957C);
FZGX_OWNER(lbl_8_data_9668);
FZGX_OWNER(lbl_8_data_9690);
FZGX_OWNER(lbl_8_data_96C4);
FZGX_OWNER(lbl_8_data_970C);
FZGX_OWNER(lbl_8_data_9790);
FZGX_OWNER(lbl_8_data_97DC);
FZGX_OWNER(lbl_8_data_9844);
FZGX_OWNER(lbl_8_data_989C);
FZGX_OWNER(lbl_8_data_9924);
FZGX_OWNER(lbl_8_data_9970);
FZGX_OWNER(lbl_8_data_99D4);
FZGX_OWNER(lbl_8_data_9A30);
FZGX_OWNER(lbl_8_data_9AD0);
FZGX_OWNER(lbl_8_data_9B24);
FZGX_OWNER(lbl_8_data_9BA4);
FZGX_OWNER(lbl_8_data_9C04);
FZGX_OWNER(lbl_8_data_9CB8);
FZGX_OWNER(lbl_8_data_9D44);
FZGX_OWNER(lbl_8_data_9E1C);
FZGX_OWNER(lbl_8_data_9F44);
#define fn_8_6C90__fzgx_offset_0 ((u8 *)(fn_8_6C90__fzgx_owner + 0x0))
#define fn_8_6F1C__fzgx_offset_0 ((u8 *)(fn_8_6F1C__fzgx_owner + 0x0))
#define fn_8_71A8__fzgx_offset_0 ((u8 *)(fn_8_71A8__fzgx_owner + 0x0))
#define fn_8_7484__fzgx_offset_0 ((u8 *)(fn_8_7484__fzgx_owner + 0x0))
#define fn_8_7734__fzgx_offset_0 ((u8 *)(fn_8_7734__fzgx_owner + 0x0))
#define fn_8_79C0__fzgx_offset_0 ((u8 *)(fn_8_79C0__fzgx_owner + 0x0))
#define fn_8_7C4C__fzgx_offset_0 ((u8 *)(fn_8_7C4C__fzgx_owner + 0x0))
#define fn_8_7EFC__fzgx_offset_0 ((u8 *)(fn_8_7EFC__fzgx_owner + 0x0))
#define fn_8_81AC__fzgx_offset_0 ((u8 *)(fn_8_81AC__fzgx_owner + 0x0))
#define fn_8_8440__fzgx_offset_0 ((u8 *)(fn_8_8440__fzgx_owner + 0x0))
#define fn_8_86FC__fzgx_offset_0 ((u8 *)(fn_8_86FC__fzgx_owner + 0x0))
#define fn_8_89B8__fzgx_offset_0 ((u8 *)(fn_8_89B8__fzgx_owner + 0x0))
#define fn_8_8C44__fzgx_offset_0 ((u8 *)(fn_8_8C44__fzgx_owner + 0x0))
#define fn_8_8C48__fzgx_offset_0 ((u8 *)(fn_8_8C48__fzgx_owner + 0x0))
#define fn_8_8C80__fzgx_offset_0 ((u8 *)(fn_8_8C80__fzgx_owner + 0x0))
#define fn_8_8E00__fzgx_offset_0 ((u8 *)(fn_8_8E00__fzgx_owner + 0x0))
#define fn_8_988C__fzgx_offset_0 ((u8 *)(fn_8_988C__fzgx_owner + 0x0))
#define fn_8_9B04__fzgx_offset_0 ((u8 *)(fn_8_9B04__fzgx_owner + 0x0))
#define fn_8_9B40__fzgx_offset_0 ((u8 *)(fn_8_9B40__fzgx_owner + 0x0))
#define fn_8_9B44__fzgx_offset_0 ((u8 *)(fn_8_9B44__fzgx_owner + 0x0))
#define fn_8_9FB4__fzgx_offset_0 ((u8 *)(fn_8_9FB4__fzgx_owner + 0x0))
#define fn_8_A3A4__fzgx_offset_0 ((u8 *)(fn_8_A3A4__fzgx_owner + 0x0))
#define fn_8_A954__fzgx_offset_0 ((u8 *)(fn_8_A954__fzgx_owner + 0x0))
#define fn_8_ABBC__fzgx_offset_0 ((u8 *)(fn_8_ABBC__fzgx_owner + 0x0))
#define fn_8_ADF4__fzgx_offset_0 ((u8 *)(fn_8_ADF4__fzgx_owner + 0x0))
#define fn_8_B138__fzgx_offset_0 ((u8 *)(fn_8_B138__fzgx_owner + 0x0))
#define fn_8_B380__fzgx_offset_0 ((u8 *)(fn_8_B380__fzgx_owner + 0x0))
#define fn_8_B840__fzgx_offset_0 ((u8 *)(fn_8_B840__fzgx_owner + 0x0))
#define fn_8_BAEC__fzgx_offset_0 ((u8 *)(fn_8_BAEC__fzgx_owner + 0x0))
#define fn_8_BC04__fzgx_offset_0 ((u8 *)(fn_8_BC04__fzgx_owner + 0x0))
#define lbl_8_data_7E50__fzgx_offset_0 ((u8 *)(lbl_8_data_7E50__fzgx_owner + 0x0))
#define lbl_8_data_7E54__fzgx_offset_0 ((u8 *)(lbl_8_data_7E54__fzgx_owner + 0x0))
#define lbl_8_data_7E60__fzgx_offset_0 ((u8 *)(lbl_8_data_7E60__fzgx_owner + 0x0))
#define lbl_8_data_7E6C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E6C__fzgx_owner + 0x0))
#define lbl_8_data_7E78__fzgx_offset_0 ((u8 *)(lbl_8_data_7E78__fzgx_owner + 0x0))
#define lbl_8_data_7E84__fzgx_offset_0 ((u8 *)(lbl_8_data_7E84__fzgx_owner + 0x0))
#define lbl_8_data_7E8C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E8C__fzgx_owner + 0x0))
#define lbl_8_data_7E94__fzgx_offset_0 ((u8 *)(lbl_8_data_7E94__fzgx_owner + 0x0))
#define lbl_8_data_7E9C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E9C__fzgx_owner + 0x0))
#define lbl_8_data_7EA4__fzgx_offset_0 ((u8 *)(lbl_8_data_7EA4__fzgx_owner + 0x0))
#define lbl_8_data_7EB0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EB0__fzgx_owner + 0x0))
#define lbl_8_data_7EC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EC0__fzgx_owner + 0x0))
#define lbl_8_data_7ED0__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED0__fzgx_owner + 0x0))
#define lbl_8_data_7ED8__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED8__fzgx_owner + 0x0))
#define lbl_8_data_7EE0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EE0__fzgx_owner + 0x0))
#define lbl_8_data_7EEC__fzgx_offset_0 ((u8 *)(lbl_8_data_7EEC__fzgx_owner + 0x0))
#define lbl_8_data_7EF8__fzgx_offset_0 ((u8 *)(lbl_8_data_7EF8__fzgx_owner + 0x0))
#define lbl_8_data_7F08__fzgx_offset_0 ((u8 *)(lbl_8_data_7F08__fzgx_owner + 0x0))
#define lbl_8_data_7F10__fzgx_offset_0 ((u8 *)(lbl_8_data_7F10__fzgx_owner + 0x0))
#define lbl_8_data_7F1C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F1C__fzgx_owner + 0x0))
#define lbl_8_data_7F28__fzgx_offset_0 ((u8 *)(lbl_8_data_7F28__fzgx_owner + 0x0))
#define lbl_8_data_7F38__fzgx_offset_0 ((u8 *)(lbl_8_data_7F38__fzgx_owner + 0x0))
#define lbl_8_data_7F40__fzgx_offset_0 ((u8 *)(lbl_8_data_7F40__fzgx_owner + 0x0))
#define lbl_8_data_7F4C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F4C__fzgx_owner + 0x0))
#define lbl_8_data_7F58__fzgx_offset_0 ((u8 *)(lbl_8_data_7F58__fzgx_owner + 0x0))
#define lbl_8_data_7F68__fzgx_offset_0 ((u8 *)(lbl_8_data_7F68__fzgx_owner + 0x0))
#define lbl_8_data_7F70__fzgx_offset_0 ((u8 *)(lbl_8_data_7F70__fzgx_owner + 0x0))
#define lbl_8_data_7F7C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F7C__fzgx_owner + 0x0))
#define lbl_8_data_7F84__fzgx_offset_0 ((u8 *)(lbl_8_data_7F84__fzgx_owner + 0x0))
#define lbl_8_data_7F90__fzgx_offset_0 ((u8 *)(lbl_8_data_7F90__fzgx_owner + 0x0))
#define lbl_8_data_7FA0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FA0__fzgx_owner + 0x0))
#define lbl_8_data_7FAC__fzgx_offset_0 ((u8 *)(lbl_8_data_7FAC__fzgx_owner + 0x0))
#define lbl_8_data_7FB8__fzgx_offset_0 ((u8 *)(lbl_8_data_7FB8__fzgx_owner + 0x0))
#define lbl_8_data_7FC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FC0__fzgx_owner + 0x0))
#define lbl_8_data_7FD4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FD4__fzgx_owner + 0x0))
#define lbl_8_data_7FE4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FE4__fzgx_owner + 0x0))
#define lbl_8_data_7FF4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FF4__fzgx_owner + 0x0))
#define lbl_8_data_8000__fzgx_offset_0 ((u8 *)(lbl_8_data_8000__fzgx_owner + 0x0))
#define lbl_8_data_800C__fzgx_offset_0 ((u8 *)(lbl_8_data_800C__fzgx_owner + 0x0))
#define lbl_8_data_801C__fzgx_offset_0 ((u8 *)(lbl_8_data_801C__fzgx_owner + 0x0))
#define lbl_8_data_8024__fzgx_offset_0 ((u8 *)(lbl_8_data_8024__fzgx_owner + 0x0))
#define lbl_8_data_8030__fzgx_offset_0 ((u8 *)(lbl_8_data_8030__fzgx_owner + 0x0))
#define lbl_8_data_8038__fzgx_offset_0 ((u8 *)(lbl_8_data_8038__fzgx_owner + 0x0))
#define lbl_8_data_8040__fzgx_offset_0 ((u8 *)(lbl_8_data_8040__fzgx_owner + 0x0))
#define lbl_8_data_8048__fzgx_offset_0 ((u8 *)(lbl_8_data_8048__fzgx_owner + 0x0))
#define lbl_8_data_8104__fzgx_offset_0 ((u8 *)(lbl_8_data_8104__fzgx_owner + 0x0))
#define lbl_8_data_8110__fzgx_offset_0 ((u8 *)(lbl_8_data_8110__fzgx_owner + 0x0))
#define lbl_8_data_8118__fzgx_offset_0 ((u8 *)(lbl_8_data_8118__fzgx_owner + 0x0))
#define lbl_8_data_8124__fzgx_offset_0 ((u8 *)(lbl_8_data_8124__fzgx_owner + 0x0))
#define lbl_8_data_812C__fzgx_offset_0 ((u8 *)(lbl_8_data_812C__fzgx_owner + 0x0))
#define lbl_8_data_8138__fzgx_offset_0 ((u8 *)(lbl_8_data_8138__fzgx_owner + 0x0))
#define lbl_8_data_8140__fzgx_offset_0 ((u8 *)(lbl_8_data_8140__fzgx_owner + 0x0))
#define lbl_8_data_8148__fzgx_offset_0 ((u8 *)(lbl_8_data_8148__fzgx_owner + 0x0))
#define lbl_8_data_816C__fzgx_offset_0 ((u8 *)(lbl_8_data_816C__fzgx_owner + 0x0))
#define lbl_8_data_8174__fzgx_offset_0 ((u8 *)(lbl_8_data_8174__fzgx_owner + 0x0))
#define lbl_8_data_819C__fzgx_offset_0 ((u8 *)(lbl_8_data_819C__fzgx_owner + 0x0))
#define lbl_8_data_81AC__fzgx_offset_0 ((u8 *)(lbl_8_data_81AC__fzgx_owner + 0x0))
#define lbl_8_data_81B0__fzgx_offset_0 ((u8 *)(lbl_8_data_81B0__fzgx_owner + 0x0))
#define lbl_8_data_81D4__fzgx_offset_0 ((u8 *)(lbl_8_data_81D4__fzgx_owner + 0x0))
#define lbl_8_data_81E0__fzgx_offset_0 ((u8 *)(lbl_8_data_81E0__fzgx_owner + 0x0))
#define lbl_8_data_8208__fzgx_offset_0 ((u8 *)(lbl_8_data_8208__fzgx_owner + 0x0))
#define lbl_8_data_8214__fzgx_offset_0 ((u8 *)(lbl_8_data_8214__fzgx_owner + 0x0))
#define lbl_8_data_823C__fzgx_offset_0 ((u8 *)(lbl_8_data_823C__fzgx_owner + 0x0))
#define lbl_8_data_8248__fzgx_offset_0 ((u8 *)(lbl_8_data_8248__fzgx_owner + 0x0))
#define lbl_8_data_8270__fzgx_offset_0 ((u8 *)(lbl_8_data_8270__fzgx_owner + 0x0))
#define lbl_8_data_827C__fzgx_offset_0 ((u8 *)(lbl_8_data_827C__fzgx_owner + 0x0))
#define lbl_8_data_82A4__fzgx_offset_0 ((u8 *)(lbl_8_data_82A4__fzgx_owner + 0x0))
#define lbl_8_data_82C0__fzgx_offset_0 ((u8 *)(lbl_8_data_82C0__fzgx_owner + 0x0))
#define lbl_8_data_82FC__fzgx_offset_0 ((u8 *)(lbl_8_data_82FC__fzgx_owner + 0x0))
#define lbl_8_data_8328__fzgx_offset_0 ((u8 *)(lbl_8_data_8328__fzgx_owner + 0x0))
#define lbl_8_data_835C__fzgx_offset_0 ((u8 *)(lbl_8_data_835C__fzgx_owner + 0x0))
#define lbl_8_data_8368__fzgx_offset_0 ((u8 *)(lbl_8_data_8368__fzgx_owner + 0x0))
#define lbl_8_data_8394__fzgx_offset_0 ((u8 *)(lbl_8_data_8394__fzgx_owner + 0x0))
#define lbl_8_data_83B8__fzgx_offset_0 ((u8 *)(lbl_8_data_83B8__fzgx_owner + 0x0))
#define lbl_8_data_83FC__fzgx_offset_0 ((u8 *)(lbl_8_data_83FC__fzgx_owner + 0x0))
#define lbl_8_data_8438__fzgx_offset_0 ((u8 *)(lbl_8_data_8438__fzgx_owner + 0x0))
#define lbl_8_data_8448__fzgx_offset_0 ((u8 *)(lbl_8_data_8448__fzgx_owner + 0x0))
#define lbl_8_data_8470__fzgx_offset_0 ((u8 *)(lbl_8_data_8470__fzgx_owner + 0x0))
#define lbl_8_data_8490__fzgx_offset_0 ((u8 *)(lbl_8_data_8490__fzgx_owner + 0x0))
#define lbl_8_data_84D0__fzgx_offset_0 ((u8 *)(lbl_8_data_84D0__fzgx_owner + 0x0))
#define lbl_8_data_84DC__fzgx_offset_0 ((u8 *)(lbl_8_data_84DC__fzgx_owner + 0x0))
#define lbl_8_data_8504__fzgx_offset_0 ((u8 *)(lbl_8_data_8504__fzgx_owner + 0x0))
#define lbl_8_data_8528__fzgx_offset_0 ((u8 *)(lbl_8_data_8528__fzgx_owner + 0x0))
#define lbl_8_data_856C__fzgx_offset_0 ((u8 *)(lbl_8_data_856C__fzgx_owner + 0x0))
#define lbl_8_data_8578__fzgx_offset_0 ((u8 *)(lbl_8_data_8578__fzgx_owner + 0x0))
#define lbl_8_data_85A0__fzgx_offset_0 ((u8 *)(lbl_8_data_85A0__fzgx_owner + 0x0))
#define lbl_8_data_85D8__fzgx_offset_0 ((u8 *)(lbl_8_data_85D8__fzgx_owner + 0x0))
#define lbl_8_data_8618__fzgx_offset_0 ((u8 *)(lbl_8_data_8618__fzgx_owner + 0x0))
#define lbl_8_data_8644__fzgx_offset_0 ((u8 *)(lbl_8_data_8644__fzgx_owner + 0x0))
#define lbl_8_data_868C__fzgx_offset_0 ((u8 *)(lbl_8_data_868C__fzgx_owner + 0x0))
#define lbl_8_data_8698__fzgx_offset_0 ((u8 *)(lbl_8_data_8698__fzgx_owner + 0x0))
#define lbl_8_data_86BC__fzgx_offset_0 ((u8 *)(lbl_8_data_86BC__fzgx_owner + 0x0))
#define lbl_8_data_86E8__fzgx_offset_0 ((u8 *)(lbl_8_data_86E8__fzgx_owner + 0x0))
#define lbl_8_data_871C__fzgx_offset_0 ((u8 *)(lbl_8_data_871C__fzgx_owner + 0x0))
#define lbl_8_data_874C__fzgx_offset_0 ((u8 *)(lbl_8_data_874C__fzgx_owner + 0x0))
#define lbl_8_data_8788__fzgx_offset_0 ((u8 *)(lbl_8_data_8788__fzgx_owner + 0x0))
#define lbl_8_data_87B4__fzgx_offset_0 ((u8 *)(lbl_8_data_87B4__fzgx_owner + 0x0))
#define lbl_8_data_87F4__fzgx_offset_0 ((u8 *)(lbl_8_data_87F4__fzgx_owner + 0x0))
#define lbl_8_data_881C__fzgx_offset_0 ((u8 *)(lbl_8_data_881C__fzgx_owner + 0x0))
#define lbl_8_data_8858__fzgx_offset_0 ((u8 *)(lbl_8_data_8858__fzgx_owner + 0x0))
#define lbl_8_data_8868__fzgx_offset_0 ((u8 *)(lbl_8_data_8868__fzgx_owner + 0x0))
#define lbl_8_data_8894__fzgx_offset_0 ((u8 *)(lbl_8_data_8894__fzgx_owner + 0x0))
#define lbl_8_data_88AC__fzgx_offset_0 ((u8 *)(lbl_8_data_88AC__fzgx_owner + 0x0))
#define lbl_8_data_88E8__fzgx_offset_0 ((u8 *)(lbl_8_data_88E8__fzgx_owner + 0x0))
#define lbl_8_data_8914__fzgx_offset_0 ((u8 *)(lbl_8_data_8914__fzgx_owner + 0x0))
#define lbl_8_data_891C__fzgx_offset_0 ((u8 *)(lbl_8_data_891C__fzgx_owner + 0x0))
#define lbl_8_data_893C__fzgx_offset_0 ((u8 *)(lbl_8_data_893C__fzgx_owner + 0x0))
#define lbl_8_data_8958__fzgx_offset_0 ((u8 *)(lbl_8_data_8958__fzgx_owner + 0x0))
#define lbl_8_data_898C__fzgx_offset_0 ((u8 *)(lbl_8_data_898C__fzgx_owner + 0x0))
#define lbl_8_data_89B0__fzgx_offset_0 ((u8 *)(lbl_8_data_89B0__fzgx_owner + 0x0))
#define lbl_8_data_89E4__fzgx_offset_0 ((u8 *)(lbl_8_data_89E4__fzgx_owner + 0x0))
#define lbl_8_data_89EC__fzgx_offset_0 ((u8 *)(lbl_8_data_89EC__fzgx_owner + 0x0))
#define lbl_8_data_8A10__fzgx_offset_0 ((u8 *)(lbl_8_data_8A10__fzgx_owner + 0x0))
#define lbl_8_data_8A38__fzgx_offset_0 ((u8 *)(lbl_8_data_8A38__fzgx_owner + 0x0))
#define lbl_8_data_8A70__fzgx_offset_0 ((u8 *)(lbl_8_data_8A70__fzgx_owner + 0x0))
#define lbl_8_data_8A98__fzgx_offset_0 ((u8 *)(lbl_8_data_8A98__fzgx_owner + 0x0))
#define lbl_8_data_8BF8__fzgx_offset_0 ((u8 *)(lbl_8_data_8BF8__fzgx_owner + 0x0))
#define lbl_8_data_8C04__fzgx_offset_0 ((u8 *)(lbl_8_data_8C04__fzgx_owner + 0x0))
#define lbl_8_data_8C10__fzgx_offset_0 ((u8 *)(lbl_8_data_8C10__fzgx_owner + 0x0))
#define lbl_8_data_8C1C__fzgx_offset_0 ((u8 *)(lbl_8_data_8C1C__fzgx_owner + 0x0))
#define lbl_8_data_8C28__fzgx_offset_0 ((u8 *)(lbl_8_data_8C28__fzgx_owner + 0x0))
#define lbl_8_data_8C34__fzgx_offset_0 ((u8 *)(lbl_8_data_8C34__fzgx_owner + 0x0))
#define lbl_8_data_8C40__fzgx_offset_0 ((u8 *)(lbl_8_data_8C40__fzgx_owner + 0x0))
#define lbl_8_data_8C48__fzgx_offset_0 ((u8 *)(lbl_8_data_8C48__fzgx_owner + 0x0))
#define lbl_8_data_8C5C__fzgx_offset_0 ((u8 *)(lbl_8_data_8C5C__fzgx_owner + 0x0))
#define lbl_8_data_8CF8__fzgx_offset_0 ((u8 *)(lbl_8_data_8CF8__fzgx_owner + 0x0))
#define lbl_8_data_8E4C__fzgx_offset_0 ((u8 *)(lbl_8_data_8E4C__fzgx_owner + 0x0))
#define lbl_8_data_8F8C__fzgx_offset_0 ((u8 *)(lbl_8_data_8F8C__fzgx_owner + 0x0))
#define lbl_8_data_8FB4__fzgx_offset_0 ((u8 *)(lbl_8_data_8FB4__fzgx_owner + 0x0))
#define lbl_8_data_8FF0__fzgx_offset_0 ((u8 *)(lbl_8_data_8FF0__fzgx_owner + 0x0))
#define lbl_8_data_9054__fzgx_offset_0 ((u8 *)(lbl_8_data_9054__fzgx_owner + 0x0))
#define lbl_8_data_911C__fzgx_offset_0 ((u8 *)(lbl_8_data_911C__fzgx_owner + 0x0))
#define lbl_8_data_91D0__fzgx_offset_0 ((u8 *)(lbl_8_data_91D0__fzgx_owner + 0x0))
#define lbl_8_data_91F8__fzgx_offset_0 ((u8 *)(lbl_8_data_91F8__fzgx_owner + 0x0))
#define lbl_8_data_9234__fzgx_offset_0 ((u8 *)(lbl_8_data_9234__fzgx_owner + 0x0))
#define lbl_8_data_9298__fzgx_offset_0 ((u8 *)(lbl_8_data_9298__fzgx_owner + 0x0))
#define lbl_8_data_93C4__fzgx_offset_0 ((u8 *)(lbl_8_data_93C4__fzgx_owner + 0x0))
#define lbl_8_data_9518__fzgx_offset_0 ((u8 *)(lbl_8_data_9518__fzgx_owner + 0x0))
#define lbl_8_data_9540__fzgx_offset_0 ((u8 *)(lbl_8_data_9540__fzgx_owner + 0x0))
#define lbl_8_data_957C__fzgx_offset_0 ((u8 *)(lbl_8_data_957C__fzgx_owner + 0x0))
#define lbl_8_data_9668__fzgx_offset_0 ((u8 *)(lbl_8_data_9668__fzgx_owner + 0x0))
#define lbl_8_data_9690__fzgx_offset_0 ((u8 *)(lbl_8_data_9690__fzgx_owner + 0x0))
#define lbl_8_data_96C4__fzgx_offset_0 ((u8 *)(lbl_8_data_96C4__fzgx_owner + 0x0))
#define lbl_8_data_970C__fzgx_offset_0 ((u8 *)(lbl_8_data_970C__fzgx_owner + 0x0))
#define lbl_8_data_9790__fzgx_offset_0 ((u8 *)(lbl_8_data_9790__fzgx_owner + 0x0))
#define lbl_8_data_97DC__fzgx_offset_0 ((u8 *)(lbl_8_data_97DC__fzgx_owner + 0x0))
#define lbl_8_data_9844__fzgx_offset_0 ((u8 *)(lbl_8_data_9844__fzgx_owner + 0x0))
#define lbl_8_data_989C__fzgx_offset_0 ((u8 *)(lbl_8_data_989C__fzgx_owner + 0x0))
#define lbl_8_data_9924__fzgx_offset_0 ((u8 *)(lbl_8_data_9924__fzgx_owner + 0x0))
#define lbl_8_data_9970__fzgx_offset_0 ((u8 *)(lbl_8_data_9970__fzgx_owner + 0x0))
#define lbl_8_data_99D4__fzgx_offset_0 ((u8 *)(lbl_8_data_99D4__fzgx_owner + 0x0))
#define lbl_8_data_9A30__fzgx_offset_0 ((u8 *)(lbl_8_data_9A30__fzgx_owner + 0x0))
#define lbl_8_data_9AD0__fzgx_offset_0 ((u8 *)(lbl_8_data_9AD0__fzgx_owner + 0x0))
#define lbl_8_data_9B24__fzgx_offset_0 ((u8 *)(lbl_8_data_9B24__fzgx_owner + 0x0))
#define lbl_8_data_9BA4__fzgx_offset_0 ((u8 *)(lbl_8_data_9BA4__fzgx_owner + 0x0))
#define lbl_8_data_9C04__fzgx_offset_0 ((u8 *)(lbl_8_data_9C04__fzgx_owner + 0x0))
#define lbl_8_data_9CB8__fzgx_offset_0 ((u8 *)(lbl_8_data_9CB8__fzgx_owner + 0x0))
#define lbl_8_data_9D44__fzgx_offset_0 ((u8 *)(lbl_8_data_9D44__fzgx_owner + 0x0))
#define lbl_8_data_9E1C__fzgx_offset_0 ((u8 *)(lbl_8_data_9E1C__fzgx_owner + 0x0))
#define lbl_8_data_9F44__fzgx_offset_0 ((u8 *)(lbl_8_data_9F44__fzgx_owner + 0x0))
#endif
static struct { u32 w_0[128]; void *p_200[45]; u32 w_2B4[18]; void *p_2FC[8]; u32 w_31C[4]; void *p_32C[8]; u32 w_34C[8]; void *p_36C[6]; u32 w_384[7]; void *p_3A0[6]; u32 w_3B8[7]; void *p_3D4[6]; u32 w_3EC[7]; void *p_408[6]; u32 w_420[7]; void *p_43C[6]; u32 w_454[16]; void *p_494[6]; u32 w_4AC[18]; void *p_4F4[6]; u32 w_50C[8]; void *p_52C[6]; u32 w_544[20]; void *p_594[6]; u32 w_5AC[9]; void *p_5D0[6]; u32 w_5E8[8]; void *p_608[6]; u32 w_620[18]; void *p_668[6]; u32 w_680[7]; void *p_69C[6]; u32 w_6B4[20]; void *p_704[6]; u32 w_71C[7]; void *p_738[6]; u32 w_750[24]; void *p_7B0[6]; u32 w_7C8[23]; void *p_824[6]; u32 w_83C[6]; void *p_854[6]; u32 w_86C[18]; void *p_8B4[6]; u32 w_8CC[21]; void *p_920[6]; u32 w_938[21]; void *p_98C[6]; u32 w_9A4[19]; void *p_9F0[6]; u32 w_A08[9]; void *p_A2C[6]; u32 w_A44[15]; void *p_A80[6]; u32 w_A98[5]; void *p_AAC[6]; u32 w_AC4[4]; void *p_AD4[6]; u32 w_AEC[14]; void *p_B24[6]; u32 w_B3C[16]; void *p_B7C[6]; u32 w_B94[5]; void *p_BA8[6]; u32 w_BC0[18]; void *p_C08[6]; u32 w_C20[19]; void *p_C6C[6]; u32 w_C84[8]; void *p_CA4[13]; u32 w_CD8[79]; void *p_E14[1]; u32 w_E18[1]; void *p_E1C[1]; u32 w_E20[1]; void *p_E24[1]; u32 w_E28[1]; void *p_E2C[1]; u32 w_E30[1]; void *p_E34[1]; u32 w_E38[1]; void *p_E3C[1]; u32 w_E40[1]; void *p_E44[1]; u32 w_E48[1]; void *p_E4C[1]; u32 w_E50[1]; void *p_E54[1]; u32 w_E58[226]; void *p_11E0[1]; u32 w_11E4[1]; void *p_11E8[1]; u32 w_11EC[1]; void *p_11F0[1]; u32 w_11F4[1]; void *p_11F8[1]; u32 w_11FC[1]; void *p_1200[1]; u32 w_1204[136]; void *p_1424[1]; u32 w_1428[1]; void *p_142C[1]; u32 w_1430[1]; void *p_1434[1]; u32 w_1438[1]; void *p_143C[1]; u32 w_1440[1]; void *p_1444[1]; u32 w_1448[201]; void *p_176C[1]; u32 w_1770[1]; void *p_1774[1]; u32 w_1778[1]; void *p_177C[1]; u32 w_1780[1]; void *p_1784[1]; u32 w_1788[1]; void *p_178C[12]; u32 w_17BC[40]; void *p_185C[6]; u32 w_1874[45]; void *p_1928[6]; u32 w_1940[39]; } fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_gap_0 = {
    {
        0x4E4F4E00, 0x4D415354, 0x45522052, 0x45435600, 0x4D415354, 0x45522053, 0x454E4400, 0x534C4156,
        0x45205345, 0x4E440000, 0x534C4156, 0x45205245, 0x43560000, 0x494E4954, 0x00000000, 0x54455354,
        0x00000000, 0x54455354, 0x454E4400, 0x53455455, 0x50000000, 0x53455455, 0x505F444F, 0x4E450000,
        0x53455455, 0x505F434F, 0x554E5445, 0x52000000, 0x53455455, 0x505F434E, 0x545F444F, 0x4E450000,
        0x554E4C49, 0x4E4B0000, 0x434F494E, 0x00000000, 0x454E5452, 0x595F5741, 0x49540000, 0x4348414C,
        0x4C454E47, 0x45520000, 0x4348414C, 0x4C454E47, 0x45525F4F, 0x4B000000, 0x454E5452, 0x59000000,
        0x454E5452, 0x595F4F4B, 0x00000000, 0x53494E47, 0x4C454348, 0x45434B00, 0x53494E47, 0x4C454348,
        0x45434B5F, 0x4F4B0000, 0x434F5552, 0x53450000, 0x434F5552, 0x53455F4F, 0x4B000000, 0x434F5552,
        0x53455F44, 0x41544100, 0x434F5552, 0x53455F44, 0x4154415F, 0x4F4B0000, 0x4D414348, 0x494E4500,
        0x4D414348, 0x494E455F, 0x4F4B0000, 0x434F4E46, 0x49470000, 0x434F4E46, 0x49475F4F, 0x4B000000,
        0x434F554E, 0x54455241, 0x444A5553, 0x54000000, 0x4C494E4B, 0x57414954, 0x00000000, 0x4C494E4B,
        0x57414954, 0x4F4B0000, 0x4C494E4B, 0x53454C00, 0x4C494E4B, 0x44454C49, 0x56455259, 0x53544152,
        0x54000000, 0x4C494E4B, 0x44454C49, 0x56455259, 0x00000000, 0x4C494E4B, 0x44454C49, 0x56455259,
        0x4F4B0000, 0x4C494E4B, 0x53454C4F, 0x4B000000, 0x434F5552, 0x53455649, 0x45570000, 0x434F5552,
        0x53455649, 0x45575F4F, 0x4B000000, 0x4C494E4B, 0x52455100, 0x4C494E4B, 0x5354414E, 0x44425900,
        0x4C494E4B, 0x4F4B0000, 0x4C494E4B, 0x00000000, 0x50415553, 0x45000000, 0x4552524F, 0x52000000
    },
    {
        lbl_8_data_7E50__fzgx_offset_0, lbl_8_data_7E54__fzgx_offset_0, lbl_8_data_7E60__fzgx_offset_0, lbl_8_data_7E6C__fzgx_offset_0, lbl_8_data_7E78__fzgx_offset_0, lbl_8_data_7E84__fzgx_offset_0, lbl_8_data_7E8C__fzgx_offset_0, lbl_8_data_7E94__fzgx_offset_0,
        lbl_8_data_7E9C__fzgx_offset_0, lbl_8_data_7EA4__fzgx_offset_0, lbl_8_data_7EB0__fzgx_offset_0, lbl_8_data_7EC0__fzgx_offset_0, lbl_8_data_7ED0__fzgx_offset_0, lbl_8_data_7ED8__fzgx_offset_0, lbl_8_data_7EE0__fzgx_offset_0, lbl_8_data_7EEC__fzgx_offset_0,
        lbl_8_data_7EF8__fzgx_offset_0, lbl_8_data_7F08__fzgx_offset_0, lbl_8_data_7F10__fzgx_offset_0, lbl_8_data_7F1C__fzgx_offset_0, lbl_8_data_7F28__fzgx_offset_0, lbl_8_data_7F38__fzgx_offset_0, lbl_8_data_7F40__fzgx_offset_0, lbl_8_data_7F4C__fzgx_offset_0,
        lbl_8_data_7F58__fzgx_offset_0, lbl_8_data_7F68__fzgx_offset_0, lbl_8_data_7F70__fzgx_offset_0, lbl_8_data_7F7C__fzgx_offset_0, lbl_8_data_7F84__fzgx_offset_0, lbl_8_data_7F90__fzgx_offset_0, lbl_8_data_7FA0__fzgx_offset_0, lbl_8_data_7FAC__fzgx_offset_0,
        lbl_8_data_7FB8__fzgx_offset_0, lbl_8_data_7FC0__fzgx_offset_0, lbl_8_data_7FD4__fzgx_offset_0, lbl_8_data_7FE4__fzgx_offset_0, lbl_8_data_7FF4__fzgx_offset_0, lbl_8_data_8000__fzgx_offset_0, lbl_8_data_800C__fzgx_offset_0, lbl_8_data_801C__fzgx_offset_0,
        lbl_8_data_8024__fzgx_offset_0, lbl_8_data_8030__fzgx_offset_0, lbl_8_data_8038__fzgx_offset_0, lbl_8_data_8040__fzgx_offset_0, lbl_8_data_8048__fzgx_offset_0
    },
    {
        0x4F564552, 0x54414B45, 0x00000000, 0x4A554D50, 0x00000000, 0x454E454D, 0x59484954, 0x00000000,
        0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C,
        0x00000000, 0x4C415000
    },
    {
        lbl_8_data_8104__fzgx_offset_0, lbl_8_data_8110__fzgx_offset_0, lbl_8_data_8118__fzgx_offset_0, lbl_8_data_8124__fzgx_offset_0, lbl_8_data_812C__fzgx_offset_0, lbl_8_data_8138__fzgx_offset_0, lbl_8_data_8140__fzgx_offset_0, lbl_8_data_8148__fzgx_offset_0
    },
    {
        0x6D656E75, 0x00000000, 0x77617463, 0x68000000
    },
    {
        lbl_8_data_816C__fzgx_offset_0, fn_8_988C__fzgx_offset_0, fn_8_9B04__fzgx_offset_0, fn_8_9B40__fzgx_offset_0, lbl_8_data_8174__fzgx_offset_0, fn_8_8C48__fzgx_offset_0, fn_8_8E00__fzgx_offset_0, fn_8_8C80__fzgx_offset_0
    },
    {
        0x41434345, 0x4C455241, 0x544F520A, 0x00000000, 0x00000000, 0x8341834E, 0x835A838B, 0x0A000000
    },
    {
        lbl_8_data_819C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81B0__fzgx_offset_0
    },
    {
        0x73706565, 0x64207570, 0x2E0A0000, 0x89C191AC, 0x82B582DC, 0x82B78142, 0x0A000000
    },
    {
        lbl_8_data_81D4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81E0__fzgx_offset_0
    },
    {
        0x41495220, 0x4252414B, 0x450A0000, 0x83478341, 0x8375838C, 0x815B834C, 0x0A000000  /* fzgx-allow: A1 retail data bytes and bindings */
    },
    {
        lbl_8_data_8208__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8214__fzgx_offset_0
    },
    {
        0x736C6F77, 0x20646F77, 0x6E2E0A00, 0x8CB891AC, 0x82B582DC, 0x82B78142, 0x0A000000
    },
    {
        lbl_8_data_823C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8248__fzgx_offset_0
    },
    {
        0x53544545, 0x52494E47, 0x0A000000, 0x83588365, 0x8341838A, 0x8393834F, 0x0A000000
    },
    {
        lbl_8_data_8270__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_827C__fzgx_offset_0
    },
    {
        0x436F6E74, 0x726F6C20, 0x796F7572, 0x206D6163, 0x68696E65, 0x20776974, 0x680A0000, 0x83588365,
        0x8341838A, 0x8393834F, 0x82C68341, 0x834E835A, 0x838B82C5, 0x837D8356, 0x839382F0, 0x0A000000
    },
    {
        lbl_8_data_82A4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_82C0__fzgx_offset_0
    },
    {
        0x74686520, 0x73746565, 0x72696E67, 0x20776865, 0x656C2061, 0x6E642074, 0x68652061, 0x6363656C,
        0x65726174, 0x6F722E0A, 0x00000000, 0x83528393, 0x8367838D, 0x815B838B, 0x82B582C4, 0x82AD82BE,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x82B382A2, 0x81420A00  /* fzgx-allow: A1 retail data bytes and bindings */
    },
    {
        lbl_8_data_82FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8328__fzgx_offset_0
    },
    {
        0x44415348, 0x20504C41, 0x54450A00, 0x835F8362, 0x83568385, 0x8376838C, 0x815B8367, 0x0A000000  /* fzgx-allow: A1 retail data bytes and bindings */
    },
    {
        lbl_8_data_835C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8368__fzgx_offset_0
    },
    {
        0x53706565, 0x64207769, 0x6C6C2074, 0x656D706F, 0x72617269, 0x6C792069, 0x6E637265, 0x6173650A,
        0x00000000, 0x92CA89DF, 0x82B782E9, 0x82C68358, 0x8373815B, 0x836882AA, 0x88EA8E9E, 0x934982C9,
        0x83418362, 0x837682B5, 0x82DC82B7, 0x0A000000
    },
    {
        lbl_8_data_8394__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_83B8__fzgx_offset_0
    },
    {
        0x7768656E, 0x20706173, 0x73696E67, 0x206F7665, 0x72206120, 0x64617368, 0x20706C61, 0x74652E0A,
        0x00000000
    },
    {
        lbl_8_data_83FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0
    },
    {
        0x4E4F524D, 0x414C2054, 0x55524E0A, 0x00000000, 0x836D815B, 0x837D838B, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_8438__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8448__fzgx_offset_0
    },
    {
        0x436F726E, 0x6572696E, 0x67207769, 0x74682074, 0x68652073, 0x74656572, 0x696E672E, 0x0A000000,
        0x83588365, 0x8341838A, 0x8393834F, 0x82BE82AF, 0x82CC8352, 0x815B8369, 0x838A8393, 0x834F82C5,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x82B78142, 0x0A000000
    },
    {
        lbl_8_data_8470__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8490__fzgx_offset_0
    },
    {
        0x534C4944, 0x45205455, 0x524E0A00, 0x83588389, 0x83438368, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_84D0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_84DC__fzgx_offset_0
    },
    {
        0x50756C6C, 0x20746865, 0x20706164, 0x646C6520, 0x7768696C, 0x6520636F, 0x726E6572, 0x696E672E,
        0x0A000000, 0x8352815B, 0x8369838A, 0x8393834F, 0x928682C9, 0x83708368, 0x838B838C, 0x836F815B,
        0x82F088F8, 0x82AB82DC, 0x82B78142, 0x0A000000
    },
    {
        lbl_8_data_8504__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8528__fzgx_offset_0
    },
    {
        0x44524946, 0x54205455, 0x524E0A00, 0x8368838A, 0x83748367, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_856C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8578__fzgx_offset_0
    },
    {
        0x4272616B, 0x65206265, 0x666F7265, 0x20796F75, 0x20656E74, 0x65722074, 0x68652063, 0x75727665,
        0x20776974, 0x68207468, 0x65206163, 0x63656C65, 0x7261746F, 0x720A0000, 0x8352815B, 0x8369815B,
        0x82CC8EE8, 0x914F82C5, 0x8341834E, 0x835A838B, 0x82F093A5, 0x82F182BE, 0x82DC82DC, 0x0A000000
    },
    {
        lbl_8_data_85A0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_85D8__fzgx_offset_0
    },
    {
        0x73746570, 0x70656420, 0x6F6E2C20, 0x7468656E, 0x20747572, 0x6E207468, 0x65207374, 0x65657269,
        0x6E672077, 0x6865656C, 0x2E0A0000, 0x8375838C, 0x815B834C, 0x82F08C79, 0x82AD93A5, 0x82DD82C8,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x82AA82E7, 0x83588365, 0x8341838A, 0x8393834F, 0x82F090D8, 0x82E882DC, 0x82B70A00
    },
    {
        lbl_8_data_8618__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8644__fzgx_offset_0
    },
    {
        0x424F4F53, 0x5445520A, 0x00000000, 0x8375815B, 0x83588367, 0x0A000000
    },
    {
        lbl_8_data_868C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8698__fzgx_offset_0
    },
    {
        0x54686520, 0x73706565, 0x64206F66, 0x20746865, 0x206D6163, 0x68696E65, 0x2077696C, 0x6C20696E,
        0x7374616E, 0x746C790A, 0x00000000, 0x328EFC96, 0xDA82A982, 0xE78E6797, 0x7089C294, 0x5C82C582,
        0xB781420A, 0x00000000
    },
    {
        lbl_8_data_86BC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_86E8__fzgx_offset_0
    },
    {
        0x696E6372, 0x65617365, 0x20627920, 0x70726573, 0x73696E67, 0x20746865, 0x20626F6F, 0x73742062,
        0x7574746F, 0x6E206F6E, 0x63652E0A, 0x00000000, 0x8F758AD4, 0x934982C9, 0x83588373, 0x815B8368,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x82AA8341, 0x83628376, 0x82B582DC, 0x82B78142, 0x0A000000
    },
    {
        lbl_8_data_871C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_874C__fzgx_offset_0
    },
    {
        0x55736520, 0x74686520, 0x626F6F73, 0x74657220, 0x6173206D, 0x616E7920, 0x74696D65, 0x73206173,
        0x20796F75, 0x2077616E, 0x743B0A00, 0x8375815B, 0x8358835E, 0x815B82C9, 0x89F19094, 0x90A78CC0,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x82CD82A0, 0x82E882DC, 0x82B982F1, 0x82AA8141, 0x0A000000
    },
    {
        lbl_8_data_8788__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_87B4__fzgx_offset_0
    },
    {
        0x686F7765, 0x7665722C, 0x20757361, 0x67652064, 0x65706C65, 0x74657320, 0x74686520, 0x656E6572,
        0x67792E0A, 0x00000000, 0x8E679770, 0x82B782E9, 0x82C68347, 0x836C838B, 0x834D815B, 0x82F08FC1,
        0x94EF82B5, 0x82DC82B7, 0x81420A00  /* fzgx-allow: A1 retail data bytes and bindings */
    },
    {
        lbl_8_data_87F4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_881C__fzgx_offset_0
    },
    {
        0x454E4552, 0x4759204D, 0x45544552, 0x0A000000, 0x83478369, 0x8357815B, 0x8381815B, 0x835E815B,
        0x0A000000
    },
    {
        lbl_8_data_8858__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8868__fzgx_offset_0
    },
    {
        0x4E6F2065, 0x6E657267, 0x792C206E, 0x6F20626F, 0x6F73742E, 0x0A000000, 0x8347836C, 0x838B834D,
        0x815B82AA, 0x3082C982, 0xC882E982, 0xC6837581, 0x5B835883, 0x5E815B82, 0xCD0A0000  /* fzgx-allow: A1 retail data bytes and bindings */
    },
    {
        lbl_8_data_8894__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_88AC__fzgx_offset_0
    },
    {
        0x8E679770, 0x82C582AB, 0x82DC82B9, 0x82F18142, 0x0A000000
    },
    {
        lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_88E8__fzgx_offset_0
    },
    {
        0x5049540A, 0x00000000, 0x83738362, 0x83670A00
    },
    {
        lbl_8_data_8914__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_891C__fzgx_offset_0
    },
    {
        0x456E6572, 0x67792063, 0x616E2062, 0x65207265, 0x706C656E, 0x69736865, 0x640A0000, 0x83738362,
        0x83678347, 0x838A8341, 0x82F09196, 0x8D7382B7, 0x82E982C6, 0x0A000000
    },
    {
        lbl_8_data_893C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8958__fzgx_offset_0
    },
    {
        0x62792074, 0x72617665, 0x6C696E67, 0x20746872, 0x6F756768, 0x20746865, 0x20706974, 0x20617265,
        0x612E0A00, 0x8347836C, 0x838B834D, 0x815B82AA, 0x89F1959C, 0x82B582DC, 0x82B78142, 0x0A000000  /* fzgx-allow: A1 retail data bytes and bindings */
    },
    {
        lbl_8_data_898C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_89B0__fzgx_offset_0
    },
    {
        0x4A554D50, 0x0A000000, 0x83578383, 0x83938376, 0x0A000000
    },
    {
        lbl_8_data_89E4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_89EC__fzgx_offset_0
    },
    {
        0x50756C6C, 0x206F7220, 0x70726573, 0x73207468, 0x65207374, 0x65657269, 0x6E672077, 0x6865656C,
        0x20746F0A, 0x00000000, 0x83588365, 0x8341838A, 0x8393834F, 0x82CC8FE3, 0x89BA82C5, 0x94F28B97,
        0x97A382E2, 0x0A000000
    },
    {
        lbl_8_data_8A10__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8A38__fzgx_offset_0
    },
    {
        0x61646A75, 0x73742079, 0x6F757220, 0x6C656170, 0x20616E64, 0x206C616E, 0x64696E67, 0x20706F69,
        0x6E742E0A, 0x00000000, 0x9285926E, 0x926E935F, 0x82F08352, 0x83938367, 0x838D815B, 0x838B82C5,
        0x82AB82DC, 0x82B78142, 0x00000000
    },
    {
        lbl_8_data_8A70__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8A98__fzgx_offset_0
    },
    {
        0x6F706572, 0x6174696F, 0x6E2E6300, 0x76656869, 0x636C655F, 0x70617274, 0x732F0000, 0x2E2E0000
    },
    {
        fn_8_6C90__fzgx_offset_0, fn_8_6F1C__fzgx_offset_0, fn_8_71A8__fzgx_offset_0, fn_8_7484__fzgx_offset_0, fn_8_7734__fzgx_offset_0, fn_8_79C0__fzgx_offset_0, fn_8_7C4C__fzgx_offset_0, fn_8_7EFC__fzgx_offset_0,
        fn_8_81AC__fzgx_offset_0, fn_8_8440__fzgx_offset_0, fn_8_86FC__fzgx_offset_0, fn_8_89B8__fzgx_offset_0, fn_8_8C44__fzgx_offset_0
    },
    {
        0x00000064, 0x00000078, 0x00000000, 0x00000000, 0x000000F0, 0x00000078, 0x00000000, 0x00000000,
        0x000001D6, 0x000000B4, 0x00000000, 0x00000000, 0x000002DA, 0x0000012C, 0x00000001, 0x000000B4,
        0x00000424, 0x0000012C, 0x00000001, 0x00000096, 0x0000058C, 0x0000012C, 0x00000001, 0x00000096,
        0x000006F4, 0x0000012C, 0x00000001, 0x00000096, 0x00000898, 0x0000012C, 0x00000001, 0x000000B4,
        0x000009C4, 0x00000096, 0x00000000, 0x00000000, 0x00000AAA, 0x000000F0, 0x00000001, 0x00000096,
        0x00000B72, 0x000000F0, 0x00000001, 0x00000078, 0x00000C94, 0x000000F0, 0x00000001, 0x00000096,
        0x00000D98, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x72756E5F, 0x73746F70, 0x00000000, 0x6C656674,
        0x5F726967, 0x68740000, 0x64617368, 0x5F706C61, 0x74650000, 0x6E6F726D, 0x616C5F74, 0x75726E00,
        0x736C6964, 0x655F7475, 0x726E0000, 0x64726966, 0x745F7475, 0x726E0000, 0x626F6F73, 0x74000000,
        0x626F6F73, 0x745F656E, 0x65726779, 0x5F706974, 0x00000000, 0x6A756D70, 0x00000000
    },
    {
        lbl_8_data_8BF8__fzgx_offset_0
    },
    {
        0x00000001
    },
    {
        lbl_8_data_8C04__fzgx_offset_0
    },
    {
        0x00000186
    },
    {
        lbl_8_data_8C10__fzgx_offset_0
    },
    {
        0x000002D0
    },
    {
        lbl_8_data_8C1C__fzgx_offset_0
    },
    {
        0x0000041A
    },
    {
        lbl_8_data_8C28__fzgx_offset_0
    },
    {
        0x00000582
    },
    {
        lbl_8_data_8C34__fzgx_offset_0
    },
    {
        0x000006EA
    },
    {
        lbl_8_data_8C40__fzgx_offset_0
    },
    {
        0x00000852
    },
    {
        lbl_8_data_8C48__fzgx_offset_0
    },
    {
        0x00000A8C
    },
    {
        lbl_8_data_8C5C__fzgx_offset_0
    },
    {
        0x00000C6C, 0x91808DEC, 0x90E096BE, 0x82F082CD, 0x82B682DF, 0x82DC82B7, 0x2889BC29, 0x00000000,
        0x6F706572, 0x6174696F, 0x6E2F6F70, 0x5F726570, 0x5F25732E, 0x62696E00, 0x6F706572, 0x6174696F,
        0x6E2F6F70, 0x5F667A63, 0x5F25732E, 0x62696E00, 0x00000002, 0x00000000, 0xC3310001, 0x00000000,
        0x00000000, 0x00000002, 0x3E4CCCCD, 0xC3384C3C, 0xC2DF49F5, 0xC2DF49F5, 0x00000002, 0x3E888894,
        0xC3422432, 0xC334D3C3, 0xC334D3C3, 0x00000002, 0x3EAAAA9F, 0xC34F0C4D, 0xC333E14D, 0xC333E14D,
        0x00000002, 0x3EC44439, 0xC3554339, 0xC1F785A1, 0xC1F785A1, 0x00000002, 0x3ED55561, 0xC352BE9E,
        0x4374BD7B, 0x4374BD7B, 0x00000002, 0x3EDDDDD3, 0xC34CEB1A, 0x44051B0D, 0x44051B0D, 0x00000002,
        0x3EE66666, 0xC340FF47, 0x447DFB25, 0x447DFB25, 0x00000002, 0x3EEEEEFA, 0xC32B0DE2, 0x44C64FF1,
        0x44C64FF1, 0x00000002, 0x3F000000, 0xC2D404D1, 0x44F82800, 0x44F82800, 0x00000002, 0x3F04444A,
        0xC293E0B9, 0x44E13F8C, 0x44E13F8C, 0x00000002, 0x3F0CCCCD, 0xC1AB3B95, 0x44AD92D7, 0x44AD92D7,
        0x00000002, 0x3F155550, 0x419E547E, 0x448A7A41, 0x448A7A41, 0x00000002, 0x3F1DDDE3, 0x4254149B,
        0x44609AE5, 0x44609AE5, 0x00000002, 0x3F2EEEE9, 0x42CB9059, 0x4411FFD1, 0x4411FFD1, 0x00000002,
        0x3F44444A, 0x4309FEE7, 0x4397BAD2, 0x4397BAD2, 0x00000002, 0x3F800000, 0x43200001, 0x00000000,
        0x00000000, 0x00000002, 0x00000000, 0x430A0000, 0x00000000, 0x00000000, 0x00000002, 0x3E3BBBA5,
        0x42FA8AC1, 0xC358AE88, 0xC358AE88, 0x00000002, 0x3EB33333, 0x422B9999, 0xC45618EB, 0xC45618EB,
        0x00000002, 0x3ECCCCCD, 0xC0D9A25B, 0xC48D8BB9, 0xC48D8BB9, 0x00000002, 0x3ED55561, 0xC1D364DA,  /* fzgx-allow: A1 retail data bytes and bindings */
        0xC497A3C4, 0xC497A3C4, 0x00000002, 0x3EDDDDD3, 0xC23CF40B, 0xC49C1166, 0xC49C1166, 0x00000002,
        0x3EE66666, 0xC28815B1, 0xC48C32AD, 0xC48C32AD, 0x00000002, 0x3EEEEEFA, 0xC2A93FB7, 0xC42CC9D5,
        0xC42CC9D5, 0x00000002, 0x3EF7776C, 0xC2B62961, 0xC2AFE1AB, 0xC2AFE1AB, 0x00000002, 0x3F04444A,
        0xC29B69DD, 0x4428EC3B, 0x4428EC3B, 0x00000002, 0x3F088883, 0xC28210C4, 0x4446A0B3, 0x4446A0B3,
        0x00000002, 0x3F111117, 0xC21523F3, 0x444E14EE, 0x444E14EE, 0x00000002, 0x3F19999A, 0xC12DEF9D,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x443B1D1F, 0x443B1D1F, 0x00000002, 0x3F2AAAB0, 0x420086A2, 0x44069524, 0x44069524, 0x00000002,
        0x3F400000, 0x42852D03, 0x4395617F, 0x4395617F, 0x00000002, 0x3F800000, 0x42B40000, 0x00000000,
        0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x3F800000,
        0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000002, 0x3F1489D2, 0x3F4B8876, 0x3F800000, 0x3F800000, 0x00000002, 0x3F800000, 0x3F800000,
        0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x3F000000, 0x00000000, 0x00000000, 0x00000002,
        0x3F000000, 0x3F000000, 0x00000000, 0x00000000, 0x00000002, 0x3F800000, 0x3F000000, 0x00000000,
        0x00000000, 0x00000011
    },
    {
        lbl_8_data_8CF8__fzgx_offset_0
    },
    {
        0x00000010
    },
    {
        lbl_8_data_8E4C__fzgx_offset_0
    },
    {
        0x00000002
    },
    {
        lbl_8_data_8F8C__fzgx_offset_0
    },
    {
        0x00000003
    },
    {
        lbl_8_data_8FB4__fzgx_offset_0
    },
    {
        0x00000003
    },
    {
        lbl_8_data_8FF0__fzgx_offset_0
    },
    {
        0x00000002, 0x00000000, 0xC3217ED1, 0x00000000, 0x00000000, 0x00000002, 0x3E4CCCCD, 0xC31B9B4C,
        0x42A4DBAD, 0x42A4DBAD, 0x00000002, 0x3E888894, 0xC31390E0, 0x432D7FB5, 0x432D7FB5, 0x00000002,
        0x3EA2222D, 0xC307B4AC, 0x439F1510, 0x439F1510, 0x00000002, 0x3EC44439, 0xC2D2F218, 0x4414AB3C,
        0x4414AB3C, 0x00000002, 0x3EF7776C, 0xC1D543EC, 0x44706B8A, 0x44706B8A, 0x00000002, 0x3F04444A,
        0x40C46408, 0x446BDB20, 0x446BDB20, 0x00000002, 0x3F155550, 0x42705F0D, 0x442C36F6, 0x442C36F6,
        0x00000002, 0x3F37777D, 0x42FCA869, 0x43A57D79, 0x43A57D79, 0x00000002, 0x3F800000, 0x43202EB2,
        0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x42B42FD8, 0x00000000, 0x00000000, 0x00000002,
        0x3E5DDDF4, 0x42925369, 0xC34D21D5, 0xC34D21D5, 0x00000002, 0x3E911106, 0x4260C236, 0xC394E1A0,
        0xC394E1A0, 0x00000002, 0x3ECCCCCD, 0x41BF0DB1, 0xC3283823, 0xC3283823, 0x00000002, 0x3EF7776C,
        0x41B451A4, 0x4319CCB0, 0x4319CCB0, 0x00000002, 0x3F0CCCCD, 0x421BE2C8, 0x438CDA1A, 0x438CDA1A,
        0x00000002, 0x3F19999A, 0x425295C8, 0x43808191, 0x43808191, 0x00000002, 0x3F333333, 0x429365D2,
        0x432231F9, 0x432231F9, 0x00000002, 0x3F800000, 0x42B6D13E, 0x00000000, 0x00000000, 0x00000002,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x3F800000, 0x00000000, 0x00000000,
        0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x3F263B15,
        0x3F5BC6DA, 0x3F800000, 0x3F800000, 0x00000002, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000,
        0x00000002, 0x00000000, 0x3F000000, 0x00000000, 0x00000000, 0x00000002, 0x3F000000, 0x3F000000,
        0x00000000, 0x00000000, 0x00000002, 0x3F800000, 0x3F000000, 0x00000000, 0x00000000, 0x0000000A
    },
    {
        lbl_8_data_9054__fzgx_offset_0
    },
    {
        0x00000009
    },
    {
        lbl_8_data_911C__fzgx_offset_0
    },
    {
        0x00000002
    },
    {
        lbl_8_data_91D0__fzgx_offset_0
    },
    {
        0x00000003
    },
    {
        lbl_8_data_91F8__fzgx_offset_0
    },
    {
        0x00000003
    },
    {
        lbl_8_data_9234__fzgx_offset_0
    },
    {
        0x00000002, 0x00000000, 0xC28E0000, 0x00000000, 0x00000000, 0x00000002, 0x3E5DDDF4, 0xC2B19D58,
        0xC3882D9D, 0xC3882D9D, 0x00000002, 0x3E911106, 0xC2E2CCCD, 0xC3EB5763, 0xC3EB5763, 0x00000002,
        0x3EA2222D, 0xC302C5CE, 0xC40DD103, 0xC40DD103, 0x00000002, 0x3EB33333, 0xC316E3AD, 0xC41B09B6,
        0xC41B09B6, 0x00000002, 0x3EC44439, 0xC32ADE56, 0xC3FF7027, 0xC3FF7027, 0x00000002, 0x3ED55561,
        0xC335DF67, 0xC23DDF81, 0xC23DDF81, 0x00000002, 0x3EE66666, 0xC329F335, 0x44631D07, 0x44631D07,
        0x00000002, 0x3EEEEEFA, 0xC31595FD, 0x44BD975E, 0x44BD975E, 0x00000002, 0x3F000000, 0xC2AA0EC0,
        0x44F9E25F, 0x44F9E25F, 0x00000002, 0x3F04444A, 0xC25306B7, 0x44DF9788, 0x44DF9788, 0x00000002,
        0x3F111117, 0x4191C7E9, 0x448F59C7, 0x448F59C7, 0x00000002, 0x3F22221D, 0x429E76A5, 0x44363635,
        0x44363635, 0x00000002, 0x3F44444A, 0x430DF8D3, 0x438344A9, 0x438344A9, 0x00000002, 0x3F800000,
        0x43200001, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x42B40000, 0x00000000, 0x00000000,
        0x00000002, 0x3E5DDDF4, 0x4299AD22, 0xC34B5279, 0xC34B5279, 0x00000002, 0x3EA2222D, 0x422DCFE5,
        0xC3FB039C, 0xC3FB039C, 0x00000002, 0x3EC44439, 0xC0195FFA, 0xC469E361, 0xC469E361, 0x00000002,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x3ED55561, 0xC21A8213, 0xC498316B, 0xC498316B, 0x00000002, 0x3EDDDDD3, 0xC26F646C, 0xC4A02A33,
        0xC4A02A33, 0x00000002, 0x3EE66666, 0xC2A2ACE0, 0xC4944660, 0xC4944660, 0x00000002, 0x3EEEEEFA,
        0xC2C6C6AD, 0xC4494850, 0xC4494850, 0x00000002, 0x3EF7776C, 0xC2D859C2, 0xC33999BC, 0xC33999BC,
        0x00000002, 0x3F000000, 0xC2D32642, 0x43C90A00, 0x43C90A00, 0x00000002, 0x3F04444A, 0xC2BD8BA0,
        0x443D8222, 0x443D8222, 0x00000002, 0x3F088883, 0xC2A09D25, 0x44630D5D, 0x44630D5D, 0x00000002,
        0x3F0CCCCD, 0xC280FF84, 0x446D701C, 0x446D701C, 0x00000002, 0x3F155550, 0xC205736C, 0x445EF709,
        0x445EF709, 0x00000002, 0x3F266666, 0x4192FE76, 0x44231349, 0x44231349, 0x00000002, 0x3F37777D,
        0x425780D8, 0x43D1DAB4, 0x43D1DAB4, 0x00000002, 0x3F800000, 0x42B40000, 0x00000000, 0x00000000,
        0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x3F800000, 0x00000000,
        0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
        0x3F000000, 0x3F37AEFF, 0x3FAB1E3A, 0x3FAB1E3A, 0x00000002, 0x3F800000, 0x3F800000, 0x00000000,
        0x00000000, 0x00000002, 0x00000000, 0x3F000000, 0x00000000, 0x00000000, 0x00000002, 0x3F000000,
        0x3F000000, 0x00000000, 0x00000000, 0x00000002, 0x3F800000, 0x3F000000, 0x00000000, 0x00000000,
        0x0000000F
    },
    {
        lbl_8_data_9298__fzgx_offset_0
    },
    {
        0x00000011
    },
    {
        lbl_8_data_93C4__fzgx_offset_0
    },
    {
        0x00000002
    },
    {
        lbl_8_data_9518__fzgx_offset_0
    },
    {
        0x00000003
    },
    {
        lbl_8_data_9540__fzgx_offset_0
    },
    {
        0x00000003
    },
    {
        lbl_8_data_957C__fzgx_offset_0, fn_8_9B44__fzgx_offset_0, fn_8_9FB4__fzgx_offset_0, fn_8_A3A4__fzgx_offset_0, fn_8_A954__fzgx_offset_0, fn_8_ABBC__fzgx_offset_0, fn_8_BAEC__fzgx_offset_0, fn_8_ADF4__fzgx_offset_0,
        fn_8_B138__fzgx_offset_0, fn_8_BC04__fzgx_offset_0, fn_8_B380__fzgx_offset_0, fn_8_B840__fzgx_offset_0
    },
    {
        0x000001E0, 0x000001E0, 0x000001E0, 0x000001E0, 0x000001E0, 0x0000001E, 0x0000012C, 0x0000012C,
        0x0000001E, 0x000001E0, 0x000001E0, 0x000001E0, 0x000001E0, 0x000001E0, 0x000001E0, 0x000001E0,
        0x0000001E, 0x0000012C, 0x0000012C, 0x0000001E, 0x000001E0, 0x000001E0, 0x0000000B, 0x4120746F,
        0x74616C20, 0x6F662034, 0x30202B20, 0x616C7068, 0x61206361, 0x72642076, 0x61726961, 0x74696F6E,
        0x732E0000, 0x834A815B, 0x836882CD, 0x91539594, 0x82C53431, 0x8EED97DE, 0x2B83BF81, 0x420A0000
    },
    {
        lbl_8_data_9668__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9690__fzgx_offset_0
    },
    {
        0x596F7520, 0x77696C6C, 0x20676574, 0x20616E20, 0x6F726967, 0x696E616C, 0x206D6163, 0x68696E65,
        0x0A617320, 0x796F7520, 0x63726561, 0x74652074, 0x68652046, 0x2D5A4552, 0x4F204C49, 0x43454E53,
        0x45204341, 0x52442E00, 0x2F626366, 0x66383034, 0x302F462D, 0x5A45524F, 0x20838983, 0x43835A83,
        0x93835883, 0x4A815B83, 0x682F6263, 0x66666666, 0x66662F82, 0xF08DEC90, 0xAC82B782, 0xE982C60A,
        0x2F626366, 0x66666630, 0x302F8349, 0x838A8357, 0x8369838B, 0x837D8356, 0x83932F62, 0x63666666,
        0x6666662F, 0x82AA82E0, 0x82E782A6, 0x82DC82B7, 0x81420A00  /* fzgx-allow: A1 retail data bytes and bindings */
    },
    {
        lbl_8_data_96C4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_970C__fzgx_offset_0
    },
    {
        0x596F7520, 0x77696C6C, 0x20656172, 0x6E207468, 0x65205069, 0x6C6F7420, 0x506F696E, 0x74732062,
        0x7920706C, 0x6179696E, 0x670A7769, 0x74682079, 0x6F757220, 0x462D5A45, 0x524F204C, 0x4943454E,
        0x53452043, 0x4152442E, 0x00000000, 0x834A815B, 0x836882F0, 0x8E6782C1, 0x82C48376, 0x838C8343,
        0x82B782E9, 0x82C60A2F, 0x62636666, 0x38303430, 0x2F837083, 0x43838D83, 0x62836783, 0x7C834383,
        0x9383672F, 0x62636666, 0x66666666, 0x2F82AA93, 0xFC82E882, 0xDC82B781, 0x42000000
    }
}; /* fzgx-allow: A1 measured pool bytes and bindings */
#ifdef __MWERKS__
static const char *fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_description[6] = {(const char *)(uptr)lbl_8_data_9790__fzgx_offset_0, (const char *)(uptr)lbl_8_data_81AC__fzgx_offset_0, (const char *)(uptr)lbl_8_data_81AC__fzgx_offset_0, (const char *)(uptr)lbl_8_data_81AC__fzgx_offset_0, (const char *)(uptr)lbl_8_data_81AC__fzgx_offset_0, (const char *)(uptr)lbl_8_data_97DC__fzgx_offset_0}; /* fzgx-allow: A1 measured pool bytes and bindings */
#else
/* read-only copy of the retail table; lbl_8_data_97DC holds the same pointers */
#define fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_description ((const char **)&lbl_8_data_97DC.at_50)
#endif
static struct { u32 w_0[50]; void *p_C8[6]; u32 w_E0[38]; void *p_178[6]; u32 w_190[57]; void *p_274[6]; u32 w_28C[47]; void *p_348[6]; u32 w_360[63]; void *p_45C[6]; u32 w_474[83]; void *p_5C0[6]; u32 w_5D8[128]; void *p_7D8[6]; } fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_gap_19F4 = {
    {
        0x436F6C6C, 0x65637420, 0x616E6420, 0x65786368, 0x616E6765, 0x20746865, 0x2050696C, 0x6F742050,
        0x6F696E74, 0x730A666F, 0x72207061, 0x72747320, 0x6974656D, 0x7320746F, 0x20627569, 0x6C640A79,
        0x6F757220, 0x6F776E20, 0x63757374, 0x6F6D206D, 0x61636869, 0x6E652E00, 0x82B182CC, 0x837C8343,
        0x83938367, 0x82F08F57, 0x82DF82E9, 0x82C62F62, 0x63666638, 0x3034302F, 0x8370815B, 0x836382CC,
        0x8CF08AB7, 0x2F626366, 0x66666666, 0x662F82AA, 0x82C582AB, 0x82DC82B7, 0x81420A8E, 0xA995AA82,  /* fzgx-allow: A1 retail data bytes and bindings */
        0xBE82AF82, 0xCC837D83, 0x56839382, 0xC9834A83, 0x58835E83, 0x7D834383, 0x5982B582, 0xC482AD82,
        0xBE82B382, 0xA2814200
    },
    {
        lbl_8_data_9844__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_989C__fzgx_offset_0
    },
    {
        0x596F7520, 0x63616E20, 0x73617665, 0x206F7468, 0x65722069, 0x6E666F72, 0x6D617469, 0x6F6E206C,
        0x696B650A, 0x70696C6F, 0x74207261, 0x6E6B2065, 0x61726E69, 0x6E677320, 0x616E6420, 0x72616369,
        0x6E672064, 0x6174612E, 0x00000000, 0x82B182CC, 0x91BC82C9, 0x82E08370, 0x8343838D, 0x83628367,
        0x83898393, 0x834E82CC, 0x8A6C93BE, 0x82E20A83, 0x76838C83, 0x43836681, 0x5B835E82, 0xF0835A81,
        0x5B837582, 0xB782E982, 0xB182C682, 0xAA82C582, 0xAB82DC82, 0xB7814200
    },
    {
        lbl_8_data_9924__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9970__fzgx_offset_0
    },
    {
        0x596F7520, 0x77696C6C, 0x20676574, 0x20796F75, 0x72207061, 0x7373776F, 0x72640A62, 0x7920706C,
        0x6179696E, 0x67207468, 0x65205469, 0x6D652041, 0x74746163, 0x6B204D6F, 0x64650A77, 0x69746820,
        0x796F7572, 0x20462D5A, 0x45524F20, 0x4C494345, 0x4E534520, 0x43415244, 0x2E000000, 0x462D5A45,
        0x524F8389, 0x8343835A, 0x83938358, 0x834A815B, 0x836882F0, 0x8E679770, 0x82B582C4, 0x0A2F6263,
        0x66663830, 0x34302F83, 0x5E834383, 0x80834183, 0x5E836283, 0x4E838281, 0x5B83682F, 0x62636666,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x66666666, 0x2F82F083, 0x76838C83, 0x4382B782, 0xE982C60A, 0x2F626366, 0x66666630, 0x302F8370,
        0x8358838F, 0x815B8368, 0x2F626366, 0x66666666, 0x662F82AA, 0x955C8EA6, 0x82B382EA, 0x82DC82B7,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x81420000  /* fzgx-allow: A1 retail data bytes and bindings */
    },
    {
        lbl_8_data_99D4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9A30__fzgx_offset_0
    },
    {
        0x456E7465, 0x7220796F, 0x75722070, 0x61737377, 0x6F726420, 0x61742074, 0x68650A46, 0x2D5A4552,
        0x4F206F66, 0x66696369, 0x616C2077, 0x65627369, 0x74652074, 0x6F206A6F, 0x696E0A74, 0x68652049,
        0x6E746572, 0x6E657420, 0x52616E6B, 0x696E6721, 0x00000000, 0x462D5A45, 0x524F8CF6, 0x8EAE8379,
        0x815B8357, 0x82C58370, 0x8358838F, 0x815B8368, 0x82F093FC, 0x97CD82B7, 0x82EA82CE, 0x81410A2F,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x62636666, 0x38303430, 0x2F834383, 0x93835E81, 0x5B836C83, 0x62836783, 0x89839383, 0x4C839383,
        0x4F2F6263, 0x66666666, 0x66662F82, 0xC98E5189, 0xC182C582, 0xAB82DC82, 0xB7814200
    },
    {
        lbl_8_data_9AD0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9B24__fzgx_offset_0
    },
    {
        0x596F7520, 0x63616E20, 0x65786368, 0x616E6765, 0x20796F75, 0x7220462D, 0x5A45524F, 0x20475820,
        0x64617461, 0x0A776974, 0x6820462D, 0x5A45524F, 0x20415820, 0x62792075, 0x73696E67, 0x0A746865,
        0x204E494E, 0x54454E44, 0x4F204741, 0x4D454355, 0x4245204D, 0x656D6F72, 0x79204361, 0x72642E00,
        0x2F626366, 0x66383034, 0x302F836A, 0x83938365, 0x83938368, 0x815B8351, 0x815B8380, 0x834C8385,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x815B8375, 0x9770835C, 0x83748367, 0x0A462D5A, 0x45524F20, 0x47582F62, 0x63666666, 0x6666662F,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x82CC8366, 0x815B835E, 0x82CC93FC, 0x82C182BD, 0x83818382, 0x838A815B, 0x834A815B, 0x836882F0,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x0A8E6797, 0x7082B782, 0xE982C681, 0x412F6263, 0x66666666, 0x30302F46, 0x2D5A4552, 0x4F204158,
        0x2F626366, 0x66666666, 0x662F82C6, 0x0A984193, 0xAE82C582, 0xAB82DC82, 0xB7814200
    },
    {
        lbl_8_data_9BA4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9C04__fzgx_offset_0
    },
    {
        0x596F7520, 0x63616E20, 0x6C6F6164, 0x20796F75, 0x7220462D, 0x5A45524F, 0x20475820, 0x6D616368,
        0x696E6520, 0x64617461, 0x0A66726F, 0x6D20796F, 0x7572204D, 0x656D6F72, 0x79204361, 0x72642061,
        0x6E642079, 0x6F752063, 0x616E0A61, 0x6C736F20, 0x646F776E, 0x6C6F6164, 0x20746865, 0x20462D5A,
        0x45524F20, 0x4158206D, 0x61636869, 0x6E652064, 0x6174610A, 0x746F2079, 0x6F757220, 0x4D656D6F,
        0x72792043, 0x6172642E, 0x00000000, 0x83818382, 0x838A815B, 0x834A815B, 0x836882F0, 0x917D93FC,
        0x82B782E9, 0x82C68141, 0x2F626366, 0x66383034, 0x302F836A, 0x83938365, 0x83938368, 0x815B0A83,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x51815B83, 0x80834C83, 0x85815B83, 0x75977083, 0x5C837483, 0x67462D5A, 0x45524F20, 0x47582F62,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x63666666, 0x6666662F, 0x82CC0A83, 0x7D835683, 0x93836681, 0x5B835E82, 0xCC838D81, 0x5B836882,
        0xE22F6263, 0x66666666, 0x30302F46, 0x2D5A4552, 0x4F204158, 0x2F626366, 0x66666666, 0x662F82CC,
        0x0A835883, 0x79835683, 0x83838B83, 0x66815B83, 0x5E82F083, 0x5F834583, 0x93838D81, 0x5B836882,
        0xC582AB82, 0xDC82B781, 0x42000000
    },
    {
        lbl_8_data_9CB8__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9D44__fzgx_offset_0
    },
    {
        0x506C6561, 0x7365206D, 0x616B6520, 0x73757265, 0x20746865, 0x72652069, 0x73206E6F, 0x20666F72,
        0x6569676E, 0x206F626A, 0x65637420, 0x696E2074, 0x68650A73, 0x6C6F742C, 0x20626566, 0x6F726520,
        0x796F7520, 0x696E7365, 0x72742074, 0x6865204D, 0x656D6F72, 0x79204361, 0x72642E20, 0x4D656D6F,
        0x72790A43, 0x61726473, 0x20776974, 0x686F7574, 0x20462D5A, 0x45524F20, 0x47582067, 0x616D6520,
        0x64617461, 0x2063616E, 0x206E6F74, 0x2062650A, 0x75736564, 0x2E20446F, 0x206E6F74, 0x20746F75,
        0x63682074, 0x6865204D, 0x656D6F72, 0x79204361, 0x72642064, 0x7572696E, 0x67207468, 0x65206761,
        0x6D650A70, 0x6C61792E, 0x20497420, 0x63616E20, 0x64616D61, 0x67652074, 0x68652066, 0x696C652E,
        0x20497420, 0x69732072, 0x65636F6D, 0x6D656E64, 0x65642074, 0x6F0A7361, 0x7665206F, 0x6E6C7920,
        0x74686520, 0x462D5A45, 0x524F2047, 0x58206461, 0x74612069, 0x6E207468, 0x65204D65, 0x6D6F7279,
        0x20436172, 0x642E0000, 0x2F626338, 0x30383038, 0x302F8381, 0x8382838A, 0x815B834A, 0x815B8368,  /* fzgx-allow: A1 retail data bytes and bindings */
        0x82F08DB7, 0x82B58D9E, 0x82DE914F, 0x82C98358, 0x838D8362, 0x836782C9, 0x88D98FED, 0x82AA82C8,
        0x82A282B1, 0x82C682F0, 0x0A8A6D94, 0x4682B582, 0xC489BA82, 0xB382A281, 0x422F6263, 0x35303530,
        0x61302F46, 0x2D5A4552, 0x4F204758, 0x2F626338, 0x30383038, 0x302F88C8, 0x8A4F82CC, 0x8366815B,
        0x835E82F0, 0x0A93FC82, 0xEA82C882, 0xA282C58E, 0x67977082, 0xB782E982, 0xB182C682, 0xF090848F,
        0xA782B582, 0xDC82B781, 0x420A8376, 0x838C8343, 0x928682CC, 0x834A815B, 0x836882CC, 0x94B282AB,
        0x8DB782B5, 0x82CD8141, 0x90E291CE, 0x82C982A8, 0x82E282DF, 0x82AD82BE, 0x82B382A2, 0x81420000  /* fzgx-allow: A1 retail data bytes and bindings */
    },
    {
        lbl_8_data_9E1C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9F44__fzgx_offset_0
    }
}; /* fzgx-allow: A1 measured pool bytes and bindings */
static char fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points0[8] = {0x31, 0x30, 0x30, 0x30, 0x50, 0x54, 0x53, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static char fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points1[8] = {0x32, 0x30, 0x30, 0x30, 0x50, 0x54, 0x53, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static char fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points2[8] = {0x34, 0x30, 0x30, 0x30, 0x50, 0x54, 0x53, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static char fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points3[8] = {0x38, 0x30, 0x30, 0x30, 0x50, 0x54, 0x53, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_data_base_prime(void) {
    const void *volatile s;  /* fzgx-allow: S2 data base primer sink: the retail TU addressed .data off its section base before its literal pool; the section is dropped at integration */
    s = fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_description;
    s = fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points0;
    s = fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points1;
    s = fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points2;
    s = fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points3;
}
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_A3A4_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_A3A4_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_A3A4_fzgx_pool_table4[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_A3A4_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_8_A3A4_fzgx_pool_table6[17] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_8_A3A4_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 60.0f;
    s = 0.699999988079071f;
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 45.0f;
    s = 0.0010000000474974513f;
    s = 100.0f;
    s = -200.0f;
    s = 120.0f;
    s = 200.0f;
    s = -120.0f;
    s = -0.009999999776482582f;
    s = 10.0f;
    s = -10240.0f;
    s = 1.7999999523162842f;
    s = -1.7999999523162842f;
    s = -20.0f;
    s = -4096.0f;
    s = -2048.0f;
    s = 1.100000023841858f;
    s = -0.5099999904632568f;
    s = 4096.0f;
    s = -1.100000023841858f;
    s = 0.800000011920929f;
}
static const u32 fn_8_A3A4_fzgx_pool_table8[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_8_A3A4_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
static const u32 fn_8_A3A4_fzgx_pool_table10[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_8_A3A4_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 112.0f;
    s = 272.0f;
    s = 30.0f;
    s = 70.0f;
}
static const u32 fn_8_A3A4_fzgx_pool_table12[1] = {TITLE_COLOR_BYTES(0xFFFFFF00)};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_8_A3A4_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_A3A4__fzgx_pool_table13[1] = {0xFF4040FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fn_8_A3A4__fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.1111111640930176f;
    s = 160.0f;
}
static const u32 fn_8_A3A4_fzgx_pool_table15[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A3A4_fzgx_pool_keep15(void) { const u32 *volatile cp; cp = fn_8_A3A4_fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

extern void fn_1_494DC(s16);
#include "font_color.h"
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *);
#endif


void fn_8_A3A4(void) {
    s32 pos;
    u32 arg;
    u32 tmp;
    u32 v140;
    TitleOperationState *bss = &TITLE_OPERATION;
    f32 t;
    f32 u;
    f32 lab_t0;

    
    if (bss->unk_124 < (15.0)) {
        t = (1.0) - (f32)bss->unk_124 / (15.0);
        pos = ((320.0f) + ((640.0f) * t));
    } else if (bss->unk_124 > bss->unk_128 - (15.0)) {
        t = (1.0) - (f32)(bss->unk_128 - bss->unk_124) / (15.0);
        pos = ((320.0f) - ((640.0f) * t));
    } else {
        t = (0.0f);
        pos = 0x140;
    }

    u = (1.0f) - t;
    t = u * u;

    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590((0.5f));
    fn_1_495C8(9);
    fn_1_496FC(pos, (345.0f));
    fn_1_4954C((0.0900000036f));
    fn_1_4955C((0.833333313f), (0.833333313f));
    fn_1_495A0(t);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748((5.0f));
    fn_1_4AE0C(fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_description[(*(u32 *)&lbl_801A66B4)]);
    fn_1_49738(0);

    tmp = fn_8_A3A4_fzgx_pool_table12[0];
    ((u8 *)&tmp)[3] = ((255.0f) * t);
    arg = tmp;
    fn_1_4D0D4(&arg, (20.0f));

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738(fn_8_CC2C);
    fn_1_49748((5.0f));
    fn_1_49590((0.5f));
    fn_1_495C8(9);
    fn_1_496FC(pos, (345.0f));
    fn_1_4954C((0.0900000036f));
    fn_1_4955C((1.0f), (1.11111116f));
    v140 = fn_8_A3A4__fzgx_pool_table13[0];
    fn_1_49514(FONT_COLOR_WORD_AT(&v140));

    if (bss->unk_124 <= bss->unk_128 && bss->unk_124 > bss->unk_128 * 2 / 3) {
        t = (f32)(bss->unk_124 - bss->unk_128 * 2 / 3) / (bss->unk_128 / 3);
        fn_1_495A0(lbl_8006D0B4(t));
        fn_1_496FC((160.0f),
                   (150.0f) - (60.0f) * ((1.0f) - t) * ((1.0f) - t));
        fn_1_4AE0C(fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points0);
    }

    if (bss->unk_124 <= bss->unk_128 * 5 / 6 && bss->unk_124 > bss->unk_128 * 3 / 6) {
        t = (f32)(bss->unk_124 - bss->unk_128 * 3 / 6) / (bss->unk_128 / 3);
        lab_t0 = lbl_8006D0B4(t);
        fn_1_495A0(lab_t0);
        fn_1_496FC((160.0f),
                   (150.0f) - (60.0f) * ((1.0f) - t) * ((1.0f) - t));
        fn_1_4AE0C(fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points1);
    }

    if (bss->unk_124 <= bss->unk_128 * 2 / 3 && bss->unk_124 > bss->unk_128 / 3) {
        t = (f32)(bss->unk_124 - bss->unk_128 / 3) / (bss->unk_128 / 3);
        fn_1_495A0(lbl_8006D0B4(t));
        fn_1_496FC((160.0f),
                   (150.0f) - (60.0f) * ((1.0f) - t) * ((1.0f) - t));
        fn_1_4AE0C(fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points2);
    }

    if (bss->unk_124 <= bss->unk_128 * 3 / 6 && bss->unk_124 > bss->unk_128 / 6) {
        t = (f32)(bss->unk_124 - bss->unk_128 / 6) / (bss->unk_128 / 3);
        fn_1_495A0(lbl_8006D0B4(t));
        fn_1_496FC((160.0f),
                   (150.0f) - (60.0f) * ((1.0f) - t) * ((1.0f) - t));
        fn_1_4AE0C(fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_points3);
    }

    bss->unk_24.unk_0 = 0;
    bss->unk_9C.unk_0 = lbl_801A66A0 << 9;
}
/* fzgx:end fn_8_A3A4 */

/* fzgx:begin fn_8_A954 */

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_A954_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_A954_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_A954_fzgx_pool_table4[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_A954_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_8_A954_fzgx_pool_table6[17] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_8_A954_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 60.0f;
    s = 0.699999988079071f;
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 45.0f;
    s = 0.0010000000474974513f;
    s = 100.0f;
    s = -200.0f;
    s = 120.0f;
    s = 200.0f;
    s = -120.0f;
    s = -0.009999999776482582f;
    s = 10.0f;
    s = -10240.0f;
    s = 1.7999999523162842f;
    s = -1.7999999523162842f;
    s = -20.0f;
    s = -4096.0f;
    s = -2048.0f;
    s = 1.100000023841858f;
    s = -0.5099999904632568f;
    s = 4096.0f;
    s = -1.100000023841858f;
    s = 0.800000011920929f;
}
static const u32 fn_8_A954_fzgx_pool_table8[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_8_A954_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
static const u32 fn_8_A954_fzgx_pool_table10[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_8_A954_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 112.0f;
    s = 272.0f;
    s = 30.0f;
    s = 70.0f;
}
static const u32 fn_8_A954_fzgx_pool_table12[2] = {0xFFFFFF00, 0xFF4040FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_8_A954_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.1111111640930176f;
    s = 160.0f;
}
static const u32 fn_8_A954_fzgx_pool_table14[1] = {TITLE_COLOR_BYTES(0xFFFFFF00)};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_A954_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_8_A954_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"




void fn_8_A954(void) {
    TitleOperationState *s = &TITLE_OPERATION;
    s32 position;
    f32 t;
    f32 opacity;
    if (s->unk_124 < (15.0)) {
        t = ((1.0) - (f32)s->unk_124 / (15.0));
        position = ((320.0f) + (640.0f) * t);
    } else if (s->unk_124 > s->unk_128 - (15.0)) {
        t = ((1.0) - (f32)(s->unk_128 - s->unk_124) / (15.0));
        position = ((320.0f) - (640.0f) * t);
    } else {
        t = (0.0f);
        position = 320;
    }
    t = (1.0f) - t;
    opacity = t * t;
    fn_1_49410();
    fn_1_495B0(0x8000u << 16);
    fn_1_49590((0.5f));
    fn_1_495C8(9);
    fn_1_496FC(position, (345.0f));
    fn_1_4954C((0.0900000036f));
    fn_1_4955C((0.833333313f), (0.833333313f));
    fn_1_495A0(opacity);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748((5.0f));
    fn_1_4AE0C(((const char **)lbl_8_data_990C)[lbl_801A66B4]);
    fn_1_49738(0);
    {
        u32 copy;
        u32 color = fn_8_A954_fzgx_pool_table14[0];
        ((u8 *)&color)[3] = ((255.0f) * opacity);
        copy = color;
        fn_1_4D0D4(&copy, (20.0f));
    }
    if (s->unk_124 == s->unk_128 / 2 + 60) {
        s->unk_120 = 120;
        s->unk_11C = 1;
    }
    s->unk_24.unk_0 = 0;
    s->unk_9C.unk_0 = (lbl_801A66A0 << 9);
}
/* fzgx:end fn_8_A954 */

/* fzgx:begin fn_8_ABBC */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_ABBC_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_ABBC_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_ABBC_fzgx_pool_table4[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_ABBC_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_8_ABBC_fzgx_pool_table6[17] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_8_ABBC_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 60.0f;
    s = 0.699999988079071f;
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 45.0f;
    s = 0.0010000000474974513f;
    s = 100.0f;
    s = -200.0f;
    s = 120.0f;
    s = 200.0f;
    s = -120.0f;
    s = -0.009999999776482582f;
    s = 10.0f;
    s = -10240.0f;
    s = 1.7999999523162842f;
    s = -1.7999999523162842f;
    s = -20.0f;
    s = -4096.0f;
    s = -2048.0f;
    s = 1.100000023841858f;
    s = -0.5099999904632568f;
    s = 4096.0f;
    s = -1.100000023841858f;
    s = 0.800000011920929f;
}
static const u32 fn_8_ABBC_fzgx_pool_table8[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_8_ABBC_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
static const u32 fn_8_ABBC_fzgx_pool_table10[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_8_ABBC_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 112.0f;
    s = 272.0f;
    s = 30.0f;
    s = 70.0f;
}
static const u32 fn_8_ABBC_fzgx_pool_table12[2] = {0xFFFFFF00, 0xFF4040FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_8_ABBC_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.1111111640930176f;
    s = 160.0f;
}
static const u32 fn_8_ABBC_fzgx_pool_table14[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ABBC_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_8_ABBC_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct {
    u8 r, g, b, a;
} fn_8_ABBC_Color;









void fn_8_ABBC(void) {
    TitleOperationState *p;
    s32 x;
    f32 t;
    f32 alpha;

    p = &TITLE_OPERATION;
    if (p->unk_124 < 15.0) {
        t = 1.0 - (f32)p->unk_124 / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (p->unk_124 > p->unk_128 - 15.0) {
        t = 1.0 - (f32)(p->unk_128 - p->unk_124) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C((*(char * (*)[6])&lbl_8_data_99BC)[lbl_801A66B4]);
    fn_1_49738(0);
    {
        fn_8_ABBC_Color color2;
        fn_8_ABBC_Color color = { 255, 255, 255, 0 };
        color.a = 255.0f * alpha;
        color2 = color;
        fn_1_4D0D4(&color2, 20.0f);
    }
    p->unk_24.unk_0 = 0;
    p->unk_9C.unk_0 = lbl_801A66A0 << 9;
}
/* fzgx:end fn_8_ABBC */

/* fzgx:begin fn_8_ADF4 */
struct fn_8_ADF4_sub {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    u8 pad_14[0x28];
};

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s16 fn_8_ADF4__fzgx_obj_lbl_8_bss_2A8;
u32 fn_8_ADF4__fzgx_obj_lbl_8_bss_2AC;
#else
#define fn_8_ADF4__fzgx_obj_lbl_8_bss_2A8 (*(s16 *)((u8 *)&lbl_8_bss_2A8 + 0x0))
#define fn_8_ADF4__fzgx_obj_lbl_8_bss_2AC (*(u32 *)((u8 *)&lbl_8_bss_2AC + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_ADF4__fzgx_obj_lbl_8_bss_2B0;
#else
#define fn_8_ADF4__fzgx_obj_lbl_8_bss_2B0 (*(u32 *)((u8 *)&lbl_8_bss_2B0 + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_ADF4__fzgx_obj_lbl_8_bss_2B4;
u32 fn_8_ADF4__fzgx_obj_lbl_8_bss_2B8;
u32 fn_8_ADF4__fzgx_obj_lbl_8_bss_2BC;
u32 fn_8_ADF4__fzgx_obj_lbl_8_bss_2C0[3];
struct fn_8_ADF4_sub fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C;
struct fn_8_ADF4_sub fn_8_ADF4__lbl_8_bss_2C0__fzgx_offset_48;
struct fn_8_ADF4_sub fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_84;
struct fn_8_ADF4_sub fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C0;
u32 fn_8_ADF4__lbl_8_bss_2C0__fzgx_offset_FC[4];
s32 fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC;
s32 fn_8_ADF4__fzgx_obj_lbl_8_bss_3D0;
#else
#define fn_8_ADF4__fzgx_obj_lbl_8_bss_2B4 (*(u32 *)((u8 *)&lbl_8_bss_2B4 + 0x0))
#define fn_8_ADF4__fzgx_obj_lbl_8_bss_2B8 (*(u32 *)((u8 *)&lbl_8_bss_2B8 + 0x0))
#define fn_8_ADF4__fzgx_obj_lbl_8_bss_2BC (*(u32 *)((u8 *)&lbl_8_bss_2BC + 0x0))
#define fn_8_ADF4__fzgx_obj_lbl_8_bss_2C0 (*(u32 (*)[3])((u8 *)&lbl_8_bss_2C0 + 0x0))
#define fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C (*(struct fn_8_ADF4_sub *)((u8 *)&lbl_8_bss_2C0 + 0xC))
#define fn_8_ADF4__lbl_8_bss_2C0__fzgx_offset_48 (*(struct fn_8_ADF4_sub *)((u8 *)&lbl_8_bss_2C0 + 0x48))
#define fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_84 (*(struct fn_8_ADF4_sub *)((u8 *)&lbl_8_bss_2C0 + 0x84))
#define fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C0 (*(struct fn_8_ADF4_sub *)((u8 *)&lbl_8_bss_2C0 + 0xC0))
#define fn_8_ADF4__lbl_8_bss_2C0__fzgx_offset_FC (*(u32 (*)[4])((u8 *)&lbl_8_bss_2C0 + 0xFC))
#define fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC (*(s32 *)((u8 *)&lbl_8_bss_3CC + 0x0))
#define fn_8_ADF4__fzgx_obj_lbl_8_bss_3D0 (*(s32 *)((u8 *)&lbl_8_bss_3D0 + 0x0))
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_8_ADF4__fzgx_obj_lbl_8_bss_2A8;
    s = fn_8_ADF4__fzgx_obj_lbl_8_bss_2AC;
    s = fn_8_ADF4__fzgx_obj_lbl_8_bss_2B0;
    s = fn_8_ADF4__fzgx_obj_lbl_8_bss_2B4;
    s = fn_8_ADF4__fzgx_obj_lbl_8_bss_2B8;
    s = fn_8_ADF4__fzgx_obj_lbl_8_bss_2BC;
    s = fn_8_ADF4__fzgx_obj_lbl_8_bss_2C0[0];
    s = fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C.unk_4;
    s = fn_8_ADF4__lbl_8_bss_2C0__fzgx_offset_48.unk_4;
    s = fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_84.unk_4;
    s = fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C0.unk_4;
    s = fn_8_ADF4__lbl_8_bss_2C0__fzgx_offset_FC[0];
    s = fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC;
    s = fn_8_ADF4__fzgx_obj_lbl_8_bss_3D0;
}
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_ADF4_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_ADF4_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_ADF4_fzgx_pool_table4[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_ADF4_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_8_ADF4_fzgx_pool_table6[17] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_8_ADF4_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 60.0f;
    s = 0.699999988079071f;
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 45.0f;
    s = 0.0010000000474974513f;
    s = 100.0f;
    s = -200.0f;
    s = 120.0f;
    s = 200.0f;
    s = -120.0f;
    s = -0.009999999776482582f;
    s = 10.0f;
    s = -10240.0f;
    s = 1.7999999523162842f;
    s = -1.7999999523162842f;
    s = -20.0f;
    s = -4096.0f;
    s = -2048.0f;
    s = 1.100000023841858f;
    s = -0.5099999904632568f;
    s = 4096.0f;
    s = -1.100000023841858f;
    s = 0.800000011920929f;
}
static const u32 fn_8_ADF4_fzgx_pool_table8[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_8_ADF4_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
static const u32 fn_8_ADF4_fzgx_pool_table10[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_8_ADF4_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 112.0f;
    s = 272.0f;
    s = 30.0f;
    s = 70.0f;
}
static const u32 fn_8_ADF4_fzgx_pool_table12[2] = {0xFFFFFF00, 0xFF4040FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_8_ADF4_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.1111111640930176f;
    s = 160.0f;
}
static const u32 fn_8_ADF4_fzgx_pool_table14[2] = {0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_8_ADF4_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_ADF4_fzgx_pool_table15[1] = {TITLE_COLOR_BYTES(0xFFFFFF00)};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_ADF4_fzgx_pool_keep15(void) { const u32 *volatile cp; cp = fn_8_ADF4_fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -100.0f;
}
static const u32 fn_8_ADF4__fzgx_pool_table17[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep17(void) { const u32 *volatile cp; cp = fn_8_ADF4__fzgx_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct {
    u8 r, g, b, a;
} fn_8_ADF4_Color;



void fn_8_ADF4(u32 lab_unused0) {
    s32 cb;
    f32 t;
    f32 alpha;
    f32 inv;
    fn_8_ADF4_Color color2;
    s32 ca;
    s32 x;

    if (fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC == fn_8_ADF4__fzgx_obj_lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9121600);
    }

    if (fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC < 15.0) {
        t = (1.0 - (f32)fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC / 15.0);
        x = 320.0f + (640.0f * t);
    } else if (fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC > fn_8_ADF4__fzgx_obj_lbl_8_bss_3D0 - 15.0) {
        t = (1.0 - (f32)(fn_8_ADF4__fzgx_obj_lbl_8_bss_3D0 - fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC) / 15.0);
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);

    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333134651184f, 0.8333333134651184f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(((const char **)lbl_8_data_9AB8)[lbl_801A66B4]);
    fn_1_49738(0);
    {
        fn_8_ADF4_Color color = *(const fn_8_ADF4_Color *)fn_8_ADF4_fzgx_pool_table15;
        color.a = 255.0f * alpha;
        color2 = color;
        fn_1_4D0D4(&color2, 20.0f);
    }

    fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C0.unk_4 = 0.0f;
    fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_84.unk_4 = 0.0f;
    fn_8_ADF4__lbl_8_bss_2C0__fzgx_offset_48.unk_4 = 0.0f;
    fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C.unk_4 = 1.0f;
    fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C.unk_C = 0.0f;
    fn_8_ADF4__fn_8_ADF4_lbl_8_bss_2C0__fzgx_offset_C.unk_10 = 90.0f;

    if (fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC > fn_8_ADF4__fzgx_obj_lbl_8_bss_3D0 - 30) {
        alpha = (fn_8_ADF4__fzgx_obj_lbl_8_bss_3D0 - fn_8_ADF4__fzgx_obj_lbl_8_bss_3CC) / 30.0f;
        inv = 1.0f - alpha;
        alpha = alpha * alpha;
        alpha = alpha * alpha;
        ca = (100.0f * inv);
        fn_8_C9A8(ca, ca, alpha);
        cb = (-100.0f * inv);
        fn_8_C9A8(ca, cb, alpha);
        fn_8_C9A8(cb, ca, alpha);
        fn_8_C9A8(cb, cb, alpha);
    } else {
        fn_8_C9A8(0, 0, 1.0f);
    }
}
/* fzgx:end fn_8_ADF4 */

/* fzgx:begin fn_8_B138 */
struct fn_8_B138_layer {
    u8 pad_0[4];
    f32 unk_4;
    u8 pad_8[4];
    f32 unk_c;
    f32 unk_10;
    u8 pad_14[0x28];
};

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s16 fn_8_B138__fzgx_obj_lbl_8_bss_2A8;
u32 fn_8_B138__fzgx_obj_lbl_8_bss_2AC;
#else
#define fn_8_B138__fzgx_obj_lbl_8_bss_2A8 (*(s16 *)((u8 *)&lbl_8_bss_2A8 + 0x0))
#define fn_8_B138__fzgx_obj_lbl_8_bss_2AC (*(u32 *)((u8 *)&lbl_8_bss_2AC + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_B138__fzgx_obj_lbl_8_bss_2B0;
#else
#define fn_8_B138__fzgx_obj_lbl_8_bss_2B0 (*(u32 *)((u8 *)&lbl_8_bss_2B0 + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_B138__fzgx_obj_lbl_8_bss_2B4;
u32 fn_8_B138__fzgx_obj_lbl_8_bss_2B8;
u32 fn_8_B138__fzgx_obj_lbl_8_bss_2BC;
u32 fn_8_B138__fzgx_obj_lbl_8_bss_2C0[3];
struct fn_8_B138_layer fn_8_B138__fn_8_B138_lbl_8_bss_2C0__fzgx_offset_C[4];
u32 fn_8_B138__lbl_8_bss_2C0__fzgx_offset_FC[4];
s32 fn_8_B138__fzgx_obj_lbl_8_bss_3CC;
s32 fn_8_B138__fzgx_obj_lbl_8_bss_3D0;
#else
#define fn_8_B138__fzgx_obj_lbl_8_bss_2B4 (*(u32 *)((u8 *)&lbl_8_bss_2B4 + 0x0))
#define fn_8_B138__fzgx_obj_lbl_8_bss_2B8 (*(u32 *)((u8 *)&lbl_8_bss_2B8 + 0x0))
#define fn_8_B138__fzgx_obj_lbl_8_bss_2BC (*(u32 *)((u8 *)&lbl_8_bss_2BC + 0x0))
#define fn_8_B138__fzgx_obj_lbl_8_bss_2C0 (*(u32 (*)[3])((u8 *)&lbl_8_bss_2C0 + 0x0))
#define fn_8_B138__fn_8_B138_lbl_8_bss_2C0__fzgx_offset_C (*(struct fn_8_B138_layer (*)[4])((u8 *)&lbl_8_bss_2C0 + 0xC))
#define fn_8_B138__lbl_8_bss_2C0__fzgx_offset_FC (*(u32 (*)[4])((u8 *)&lbl_8_bss_2C0 + 0xFC))
#define fn_8_B138__fzgx_obj_lbl_8_bss_3CC (*(s32 *)((u8 *)&lbl_8_bss_3CC + 0x0))
#define fn_8_B138__fzgx_obj_lbl_8_bss_3D0 (*(s32 *)((u8 *)&lbl_8_bss_3D0 + 0x0))
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_8_B138__fzgx_obj_lbl_8_bss_2A8;
    s = fn_8_B138__fzgx_obj_lbl_8_bss_2AC;
    s = fn_8_B138__fzgx_obj_lbl_8_bss_2B0;
    s = fn_8_B138__fzgx_obj_lbl_8_bss_2B4;
    s = fn_8_B138__fzgx_obj_lbl_8_bss_2B8;
    s = fn_8_B138__fzgx_obj_lbl_8_bss_2BC;
    s = fn_8_B138__fzgx_obj_lbl_8_bss_2C0[0];
    s = fn_8_B138__fn_8_B138_lbl_8_bss_2C0__fzgx_offset_C[0].unk_4;
    s = fn_8_B138__lbl_8_bss_2C0__fzgx_offset_FC[0];
    s = fn_8_B138__fzgx_obj_lbl_8_bss_3CC;
    s = fn_8_B138__fzgx_obj_lbl_8_bss_3D0;
}
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_B138_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_B138_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_B138_fzgx_pool_table4[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_B138_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_8_B138_fzgx_pool_table6[17] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_8_B138_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 60.0f;
    s = 0.699999988079071f;
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 45.0f;
    s = 0.0010000000474974513f;
    s = 100.0f;
    s = -200.0f;
    s = 120.0f;
    s = 200.0f;
    s = -120.0f;
    s = -0.009999999776482582f;
    s = 10.0f;
    s = -10240.0f;
    s = 1.7999999523162842f;
    s = -1.7999999523162842f;
    s = -20.0f;
    s = -4096.0f;
    s = -2048.0f;
    s = 1.100000023841858f;
    s = -0.5099999904632568f;
    s = 4096.0f;
    s = -1.100000023841858f;
    s = 0.800000011920929f;
}
static const u32 fn_8_B138_fzgx_pool_table8[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_8_B138_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
static const u32 fn_8_B138_fzgx_pool_table10[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_8_B138_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 112.0f;
    s = 272.0f;
    s = 30.0f;
    s = 70.0f;
}
static const u32 fn_8_B138_fzgx_pool_table12[2] = {0xFFFFFF00, 0xFF4040FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_8_B138_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.1111111640930176f;
    s = 160.0f;
}
static const u32 fn_8_B138_fzgx_pool_table14[3] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_8_B138_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -100.0f;
}
static const u32 fn_8_B138_fzgx_pool_table16[1] = {TITLE_COLOR_BYTES(0xFFFFFF00)};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B138_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_8_B138_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"



static inline void fn_8_B138_set_layer(struct fn_8_B138_layer *layer, f32 a, f32 b, f32 c) {
    layer->unk_4 = a;
    layer->unk_c = b;
    layer->unk_10 = c;
}

void fn_8_B138(void) {
    u8 *pool;
    s32 current;
    s32 limit;
    s32 target;
    f32 blend;
    f32 alpha;
    u32 copy;
    u32 color;

    pool = (u8 *)&(*(u8 (*)[])&lbl_8_rodata_160);
    current = fn_8_B138__fzgx_obj_lbl_8_bss_3CC;
    if (current < (15.0)) {
        blend = ((1.0) - ((f32)current / (15.0)));
        target = (((640.0f) * blend) + (320.0f));
    } else {
        limit = fn_8_B138__fzgx_obj_lbl_8_bss_3D0;
        if (current > (limit - (15.0))) {
            blend = ((1.0) - ((f32)(limit - current) / (15.0)));
            target = ((320.0f) - (((blend) * ((640.0f)))));
        } else {
            blend = (0.0f);
            target = 0x140;
        }
    }

    {
        f32 d = (1.0f) - blend;
        alpha = d * d;
    }
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590((0.5f));
    fn_1_495C8(9);
    fn_1_496FC(target, (345.0f));
    fn_1_4954C((0.0900000036f));
    fn_1_4955C((0.833333313f), (0.833333313f));
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748((5.0f));
    fn_1_4AE0C(((const char **)lbl_8_data_9B8C)[lbl_801A66B4]);
    fn_1_49738(0);
    color = ((0)[fn_8_B138_fzgx_pool_table16]);
    ((u8 *)&color)[3] = ((255.0f) * alpha);
    copy = color;
    fn_1_4D0D4(&copy, (20.0f));
    fn_8_B138_set_layer(&fn_8_B138__fn_8_B138_lbl_8_bss_2C0__fzgx_offset_C[0], (1.0f), (0.0f), (90.0f));
    fn_8_C9A8(0, 0, (1.0f));
}
/* fzgx:end fn_8_B138 */

/* fzgx:begin fn_8_B380 */

typedef struct {
    s32 type;
    f32 time;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} Sig_fn_1_9DDA8_fn_1_9DDA8_CurveKey;

typedef struct {
    u8 r, g, b, a;
} OpColor;

typedef struct {
    u32 count;
    Sig_fn_1_9DDA8_fn_1_9DDA8_CurveKey *keys;
} OpCurve;

typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
} OpSprite;

extern void fn_1_53B14(void *, f32, f32, f32, f32, f32);



/* Pool primers: fix the TU literal pool's first-use order (dropped at integration). */
#pragma section RX ".text"

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s16 fn_8_B380__fzgx_obj_lbl_8_bss_2A8;
#else
#define fn_8_B380__fzgx_obj_lbl_8_bss_2A8 (*(s16 *)((u8 *)&lbl_8_bss_2A8 + 0x0))
#endif
u16 fn_8_B380__fzgx_pool_gap_bss_2AA;
#ifdef __MWERKS__
u32 fn_8_B380__fzgx_obj_lbl_8_bss_2AC;
#else
#define fn_8_B380__fzgx_obj_lbl_8_bss_2AC (*(u32 *)((u8 *)&lbl_8_bss_2AC + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_B380__fzgx_obj_lbl_8_bss_2B0;
#else
#define fn_8_B380__fzgx_obj_lbl_8_bss_2B0 (*(u32 *)((u8 *)&lbl_8_bss_2B0 + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_B380__lbl_8_bss_2B4;
u32 fn_8_B380__lbl_8_bss_2B8;
u32 fn_8_B380__lbl_8_bss_2BC;
#else
#define fn_8_B380__lbl_8_bss_2B4 (*(u32 *)((u8 *)&lbl_8_bss_2B4 + 0x0))
#define fn_8_B380__lbl_8_bss_2B8 (*(u32 *)((u8 *)&lbl_8_bss_2B8 + 0x0))
#define fn_8_B380__lbl_8_bss_2BC (*(u32 *)((u8 *)&lbl_8_bss_2BC + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_8_B380__fn_8_B380_fzgx_obj_lbl_8_bss_2C0[18];
OpSprite fn_8_B380__fn_8_B380_lbl_8_bss_2C0__fzgx_offset_48;
u32 fn_8_B380__lbl_8_bss_2C0__fzgx_offset_60[24];
OpSprite fn_8_B380__fn_8_B380_lbl_8_bss_2C0__fzgx_offset_C0;
u32 fn_8_B380__lbl_8_bss_2C0__fzgx_offset_D8[10];
s32 fn_8_B380__lbl_8_bss_2C0__fzgx_offset_100;
u32 fn_8_B380__lbl_8_bss_2C0__fzgx_offset_104[2];
s32 fn_8_B380__fzgx_obj_lbl_8_bss_3CC;
s32 fn_8_B380__fzgx_obj_lbl_8_bss_3D0;
u32 fn_8_B380__lbl_8_bss_3D0__fzgx_offset_4[91];
#else
#define fn_8_B380__fn_8_B380_fzgx_obj_lbl_8_bss_2C0 (*(u32 (*)[18])((u8 *)&lbl_8_bss_2C0 + 0x0))
#define fn_8_B380__fn_8_B380_lbl_8_bss_2C0__fzgx_offset_48 (*(OpSprite *)((u8 *)&lbl_8_bss_2C0 + 0x48))
#define fn_8_B380__lbl_8_bss_2C0__fzgx_offset_60 (*(u32 (*)[24])((u8 *)&lbl_8_bss_2C0 + 0x60))
#define fn_8_B380__fn_8_B380_lbl_8_bss_2C0__fzgx_offset_C0 (*(OpSprite *)((u8 *)&lbl_8_bss_2C0 + 0xC0))
#define fn_8_B380__lbl_8_bss_2C0__fzgx_offset_D8 (*(u32 (*)[10])((u8 *)&lbl_8_bss_2C0 + 0xD8))
#define fn_8_B380__lbl_8_bss_2C0__fzgx_offset_100 (*(s32 *)((u8 *)&lbl_8_bss_2C0 + 0x100))
#define fn_8_B380__lbl_8_bss_2C0__fzgx_offset_104 (*(u32 (*)[2])((u8 *)&lbl_8_bss_2C0 + 0x104))
#define fn_8_B380__fzgx_obj_lbl_8_bss_3CC (*(s32 *)((u8 *)&lbl_8_bss_3CC + 0x0))
#define fn_8_B380__fzgx_obj_lbl_8_bss_3D0 (*(s32 *)((u8 *)&lbl_8_bss_3D0 + 0x0))
#define fn_8_B380__lbl_8_bss_3D0__fzgx_offset_4 (*(u32 (*)[91])((u8 *)&lbl_8_bss_3D0 + 0x4))
#endif

#pragma section code_type ".fzgxpool"
static void fn_8_B380_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_8_B380__fzgx_obj_lbl_8_bss_2A8;
    s = *(u8 *)&fn_8_B380__fzgx_pool_gap_bss_2AA;
    s = *(u8 *)&fn_8_B380__fzgx_obj_lbl_8_bss_2AC;
    s = *(u8 *)&fn_8_B380__fzgx_obj_lbl_8_bss_2B0;
    s = *(u8 *)&fn_8_B380__lbl_8_bss_2B4;
    s = *(u8 *)&fn_8_B380__lbl_8_bss_2B8;
    s = *(u8 *)&fn_8_B380__lbl_8_bss_2BC;
    s = *(u8 *)&fn_8_B380__fn_8_B380_fzgx_obj_lbl_8_bss_2C0;
    s = *(u8 *)&fn_8_B380__fn_8_B380_lbl_8_bss_2C0__fzgx_offset_48;
    s = *(u8 *)&fn_8_B380__lbl_8_bss_2C0__fzgx_offset_60;
    s = *(u8 *)&fn_8_B380__fn_8_B380_lbl_8_bss_2C0__fzgx_offset_C0;
    s = *(u8 *)&fn_8_B380__lbl_8_bss_2C0__fzgx_offset_D8;
    s = *(u8 *)&fn_8_B380__lbl_8_bss_2C0__fzgx_offset_100;
    s = *(u8 *)&fn_8_B380__lbl_8_bss_2C0__fzgx_offset_104;
    s = *(u8 *)&fn_8_B380__fzgx_obj_lbl_8_bss_3CC;
    s = *(u8 *)&fn_8_B380__fzgx_obj_lbl_8_bss_3D0;
    s = *(u8 *)&fn_8_B380__lbl_8_bss_3D0__fzgx_offset_4;
}
#pragma section code_type ".text"

#ifdef __MWERKS__
extern u8 fn_8_6C90__fzgx_offset_0[];
extern u8 fn_8_6F1C__fzgx_offset_0[];
extern u8 fn_8_71A8__fzgx_offset_0[];
extern u8 fn_8_7484__fzgx_offset_0[];
extern u8 fn_8_7734__fzgx_offset_0[];
extern u8 fn_8_79C0__fzgx_offset_0[];
extern u8 fn_8_7C4C__fzgx_offset_0[];
extern u8 fn_8_7EFC__fzgx_offset_0[];
extern u8 fn_8_81AC__fzgx_offset_0[];
extern u8 fn_8_8440__fzgx_offset_0[];
extern u8 fn_8_86FC__fzgx_offset_0[];
extern u8 fn_8_89B8__fzgx_offset_0[];
extern u8 fn_8_8C44__fzgx_offset_0[];
extern u8 fn_8_8C48__fzgx_offset_0[];
extern u8 fn_8_8C80__fzgx_offset_0[];
extern u8 fn_8_8E00__fzgx_offset_0[];
extern u8 fn_8_988C__fzgx_offset_0[];
extern u8 fn_8_9B04__fzgx_offset_0[];
extern u8 fn_8_9B40__fzgx_offset_0[];
extern u8 fn_8_9B44__fzgx_offset_0[];
extern u8 fn_8_9FB4__fzgx_offset_0[];
extern u8 fn_8_A3A4__fzgx_offset_0[];
extern u8 fn_8_A954__fzgx_offset_0[];
extern u8 fn_8_ABBC__fzgx_offset_0[];
extern u8 fn_8_ADF4__fzgx_offset_0[];
extern u8 fn_8_B138__fzgx_offset_0[];
extern u8 fn_8_B380__fzgx_offset_0[];
extern u8 fn_8_B840__fzgx_offset_0[];
extern u8 fn_8_BAEC__fzgx_offset_0[];
extern u8 fn_8_BC04__fzgx_offset_0[];
extern u8 lbl_8_data_7E50__fzgx_offset_0[];
extern u8 lbl_8_data_7E54__fzgx_offset_0[];
extern u8 lbl_8_data_7E60__fzgx_offset_0[];
extern u8 lbl_8_data_7E6C__fzgx_offset_0[];
extern u8 lbl_8_data_7E78__fzgx_offset_0[];
extern u8 lbl_8_data_7E84__fzgx_offset_0[];
extern u8 lbl_8_data_7E8C__fzgx_offset_0[];
extern u8 lbl_8_data_7E94__fzgx_offset_0[];
extern u8 lbl_8_data_7E9C__fzgx_offset_0[];
extern u8 lbl_8_data_7EA4__fzgx_offset_0[];
extern u8 lbl_8_data_7EB0__fzgx_offset_0[];
extern u8 lbl_8_data_7EC0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED0__fzgx_offset_0[];
extern u8 lbl_8_data_7ED8__fzgx_offset_0[];
extern u8 lbl_8_data_7EE0__fzgx_offset_0[];
extern u8 lbl_8_data_7EEC__fzgx_offset_0[];
extern u8 lbl_8_data_7EF8__fzgx_offset_0[];
extern u8 lbl_8_data_7F08__fzgx_offset_0[];
extern u8 lbl_8_data_7F10__fzgx_offset_0[];
extern u8 lbl_8_data_7F1C__fzgx_offset_0[];
extern u8 lbl_8_data_7F28__fzgx_offset_0[];
extern u8 lbl_8_data_7F38__fzgx_offset_0[];
extern u8 lbl_8_data_7F40__fzgx_offset_0[];
extern u8 lbl_8_data_7F4C__fzgx_offset_0[];
extern u8 lbl_8_data_7F58__fzgx_offset_0[];
extern u8 lbl_8_data_7F68__fzgx_offset_0[];
extern u8 lbl_8_data_7F70__fzgx_offset_0[];
extern u8 lbl_8_data_7F7C__fzgx_offset_0[];
extern u8 lbl_8_data_7F84__fzgx_offset_0[];
extern u8 lbl_8_data_7F90__fzgx_offset_0[];
extern u8 lbl_8_data_7FA0__fzgx_offset_0[];
extern u8 lbl_8_data_7FAC__fzgx_offset_0[];
extern u8 lbl_8_data_7FB8__fzgx_offset_0[];
extern u8 lbl_8_data_7FC0__fzgx_offset_0[];
extern u8 lbl_8_data_7FD4__fzgx_offset_0[];
extern u8 lbl_8_data_7FE4__fzgx_offset_0[];
extern u8 lbl_8_data_7FF4__fzgx_offset_0[];
extern u8 lbl_8_data_8000__fzgx_offset_0[];
extern u8 lbl_8_data_800C__fzgx_offset_0[];
extern u8 lbl_8_data_801C__fzgx_offset_0[];
extern u8 lbl_8_data_8024__fzgx_offset_0[];
extern u8 lbl_8_data_8030__fzgx_offset_0[];
extern u8 lbl_8_data_8038__fzgx_offset_0[];
extern u8 lbl_8_data_8040__fzgx_offset_0[];
extern u8 lbl_8_data_8048__fzgx_offset_0[];
extern u8 lbl_8_data_8104__fzgx_offset_0[];
extern u8 lbl_8_data_8110__fzgx_offset_0[];
extern u8 lbl_8_data_8118__fzgx_offset_0[];
extern u8 lbl_8_data_8124__fzgx_offset_0[];
extern u8 lbl_8_data_812C__fzgx_offset_0[];
extern u8 lbl_8_data_8138__fzgx_offset_0[];
extern u8 lbl_8_data_8140__fzgx_offset_0[];
extern u8 lbl_8_data_8148__fzgx_offset_0[];
extern u8 lbl_8_data_816C__fzgx_offset_0[];
extern u8 lbl_8_data_8174__fzgx_offset_0[];
extern u8 lbl_8_data_819C__fzgx_offset_0[];
extern u8 lbl_8_data_81AC__fzgx_offset_0[];
extern u8 lbl_8_data_81B0__fzgx_offset_0[];
extern u8 lbl_8_data_81D4__fzgx_offset_0[];
extern u8 lbl_8_data_81E0__fzgx_offset_0[];
extern u8 lbl_8_data_8208__fzgx_offset_0[];
extern u8 lbl_8_data_8214__fzgx_offset_0[];
extern u8 lbl_8_data_823C__fzgx_offset_0[];
extern u8 lbl_8_data_8248__fzgx_offset_0[];
extern u8 lbl_8_data_8270__fzgx_offset_0[];
extern u8 lbl_8_data_827C__fzgx_offset_0[];
extern u8 lbl_8_data_82A4__fzgx_offset_0[];
extern u8 lbl_8_data_82C0__fzgx_offset_0[];
extern u8 lbl_8_data_82FC__fzgx_offset_0[];
extern u8 lbl_8_data_8328__fzgx_offset_0[];
extern u8 lbl_8_data_835C__fzgx_offset_0[];
extern u8 lbl_8_data_8368__fzgx_offset_0[];
extern u8 lbl_8_data_8394__fzgx_offset_0[];
extern u8 lbl_8_data_83B8__fzgx_offset_0[];
extern u8 lbl_8_data_83FC__fzgx_offset_0[];
extern u8 lbl_8_data_8438__fzgx_offset_0[];
extern u8 lbl_8_data_8448__fzgx_offset_0[];
extern u8 lbl_8_data_8470__fzgx_offset_0[];
extern u8 lbl_8_data_8490__fzgx_offset_0[];
extern u8 lbl_8_data_84D0__fzgx_offset_0[];
extern u8 lbl_8_data_84DC__fzgx_offset_0[];
extern u8 lbl_8_data_8504__fzgx_offset_0[];
extern u8 lbl_8_data_8528__fzgx_offset_0[];
extern u8 lbl_8_data_856C__fzgx_offset_0[];
extern u8 lbl_8_data_8578__fzgx_offset_0[];
extern u8 lbl_8_data_85A0__fzgx_offset_0[];
extern u8 lbl_8_data_85D8__fzgx_offset_0[];
extern u8 lbl_8_data_8618__fzgx_offset_0[];
extern u8 lbl_8_data_8644__fzgx_offset_0[];
extern u8 lbl_8_data_868C__fzgx_offset_0[];
extern u8 lbl_8_data_8698__fzgx_offset_0[];
extern u8 lbl_8_data_86BC__fzgx_offset_0[];
extern u8 lbl_8_data_86E8__fzgx_offset_0[];
extern u8 lbl_8_data_871C__fzgx_offset_0[];
extern u8 lbl_8_data_874C__fzgx_offset_0[];
extern u8 lbl_8_data_8788__fzgx_offset_0[];
extern u8 lbl_8_data_87B4__fzgx_offset_0[];
extern u8 lbl_8_data_87F4__fzgx_offset_0[];
extern u8 lbl_8_data_881C__fzgx_offset_0[];
extern u8 lbl_8_data_8858__fzgx_offset_0[];
extern u8 lbl_8_data_8868__fzgx_offset_0[];
extern u8 lbl_8_data_8894__fzgx_offset_0[];
extern u8 lbl_8_data_88AC__fzgx_offset_0[];
extern u8 lbl_8_data_88E8__fzgx_offset_0[];
extern u8 lbl_8_data_8914__fzgx_offset_0[];
extern u8 lbl_8_data_891C__fzgx_offset_0[];
extern u8 lbl_8_data_893C__fzgx_offset_0[];
extern u8 lbl_8_data_8958__fzgx_offset_0[];
extern u8 lbl_8_data_898C__fzgx_offset_0[];
extern u8 lbl_8_data_89B0__fzgx_offset_0[];
extern u8 lbl_8_data_89E4__fzgx_offset_0[];
extern u8 lbl_8_data_89EC__fzgx_offset_0[];
extern u8 lbl_8_data_8A10__fzgx_offset_0[];
extern u8 lbl_8_data_8A38__fzgx_offset_0[];
extern u8 lbl_8_data_8A70__fzgx_offset_0[];
extern u8 lbl_8_data_8A98__fzgx_offset_0[];
extern u8 lbl_8_data_8BF8__fzgx_offset_0[];
extern u8 lbl_8_data_8C04__fzgx_offset_0[];
extern u8 lbl_8_data_8C10__fzgx_offset_0[];
extern u8 lbl_8_data_8C1C__fzgx_offset_0[];
extern u8 lbl_8_data_8C28__fzgx_offset_0[];
extern u8 lbl_8_data_8C34__fzgx_offset_0[];
extern u8 lbl_8_data_8C40__fzgx_offset_0[];
extern u8 lbl_8_data_8C48__fzgx_offset_0[];
extern u8 lbl_8_data_8C5C__fzgx_offset_0[];
extern u8 lbl_8_data_8CF8__fzgx_offset_0[];
extern u8 lbl_8_data_8E4C__fzgx_offset_0[];
extern u8 lbl_8_data_8F8C__fzgx_offset_0[];
extern u8 lbl_8_data_8FB4__fzgx_offset_0[];
extern u8 lbl_8_data_8FF0__fzgx_offset_0[];
extern u8 lbl_8_data_9054__fzgx_offset_0[];
extern u8 lbl_8_data_911C__fzgx_offset_0[];
extern u8 lbl_8_data_91D0__fzgx_offset_0[];
extern u8 lbl_8_data_91F8__fzgx_offset_0[];
extern u8 lbl_8_data_9234__fzgx_offset_0[];
extern u8 lbl_8_data_9298__fzgx_offset_0[];
extern u8 lbl_8_data_93C4__fzgx_offset_0[];
extern u8 lbl_8_data_9518__fzgx_offset_0[];
extern u8 lbl_8_data_9540__fzgx_offset_0[];
extern u8 lbl_8_data_957C__fzgx_offset_0[];
extern u8 lbl_8_data_9668__fzgx_offset_0[];
extern u8 lbl_8_data_9690__fzgx_offset_0[];
extern u8 lbl_8_data_96C4__fzgx_offset_0[];
extern u8 lbl_8_data_970C__fzgx_offset_0[];
extern u8 lbl_8_data_9790__fzgx_offset_0[];
extern u8 lbl_8_data_97DC__fzgx_offset_0[];
extern u8 lbl_8_data_9844__fzgx_offset_0[];
extern u8 lbl_8_data_989C__fzgx_offset_0[];
extern u8 lbl_8_data_9924__fzgx_offset_0[];
extern u8 lbl_8_data_9970__fzgx_offset_0[];
extern u8 lbl_8_data_99D4__fzgx_offset_0[];
extern u8 lbl_8_data_9A30__fzgx_offset_0[];
extern u8 lbl_8_data_9AD0__fzgx_offset_0[];
extern u8 lbl_8_data_9B24__fzgx_offset_0[];
extern u8 lbl_8_data_9BA4__fzgx_offset_0[];
extern u8 lbl_8_data_9C04__fzgx_offset_0[];
extern u8 lbl_8_data_9CB8__fzgx_offset_0[];
extern u8 lbl_8_data_9D44__fzgx_offset_0[];
extern u8 lbl_8_data_9E1C__fzgx_offset_0[];
extern u8 lbl_8_data_9F44__fzgx_offset_0[];
#else
FZGX_OWNER(fn_8_6C90);
FZGX_OWNER(fn_8_6F1C);
FZGX_OWNER(fn_8_71A8);
FZGX_OWNER(fn_8_7484);
FZGX_OWNER(fn_8_7734);
FZGX_OWNER(fn_8_79C0);
FZGX_OWNER(fn_8_7C4C);
FZGX_OWNER(fn_8_7EFC);
FZGX_OWNER(fn_8_81AC);
FZGX_OWNER(fn_8_8440);
FZGX_OWNER(fn_8_86FC);
FZGX_OWNER(fn_8_89B8);
FZGX_OWNER(fn_8_8C44);
FZGX_OWNER(fn_8_8C48);
FZGX_OWNER(fn_8_8C80);
FZGX_OWNER(fn_8_8E00);
FZGX_OWNER(fn_8_988C);
FZGX_OWNER(fn_8_9B04);
FZGX_OWNER(fn_8_9B40);
FZGX_OWNER(fn_8_9B44);
FZGX_OWNER(fn_8_9FB4);
FZGX_OWNER(fn_8_A3A4);
FZGX_OWNER(fn_8_A954);
FZGX_OWNER(fn_8_ABBC);
FZGX_OWNER(fn_8_ADF4);
FZGX_OWNER(fn_8_B138);
FZGX_OWNER(fn_8_B380);
FZGX_OWNER(fn_8_B840);
FZGX_OWNER(fn_8_BAEC);
FZGX_OWNER(fn_8_BC04);
FZGX_OWNER(lbl_8_data_7E50);
FZGX_OWNER(lbl_8_data_7E54);
FZGX_OWNER(lbl_8_data_7E60);
FZGX_OWNER(lbl_8_data_7E6C);
FZGX_OWNER(lbl_8_data_7E78);
FZGX_OWNER(lbl_8_data_7E84);
FZGX_OWNER(lbl_8_data_7E8C);
FZGX_OWNER(lbl_8_data_7E94);
FZGX_OWNER(lbl_8_data_7E9C);
FZGX_OWNER(lbl_8_data_7EA4);
FZGX_OWNER(lbl_8_data_7EB0);
FZGX_OWNER(lbl_8_data_7EC0);
FZGX_OWNER(lbl_8_data_7ED0);
FZGX_OWNER(lbl_8_data_7ED8);
FZGX_OWNER(lbl_8_data_7EE0);
FZGX_OWNER(lbl_8_data_7EEC);
FZGX_OWNER(lbl_8_data_7EF8);
FZGX_OWNER(lbl_8_data_7F08);
FZGX_OWNER(lbl_8_data_7F10);
FZGX_OWNER(lbl_8_data_7F1C);
FZGX_OWNER(lbl_8_data_7F28);
FZGX_OWNER(lbl_8_data_7F38);
FZGX_OWNER(lbl_8_data_7F40);
FZGX_OWNER(lbl_8_data_7F4C);
FZGX_OWNER(lbl_8_data_7F58);
FZGX_OWNER(lbl_8_data_7F68);
FZGX_OWNER(lbl_8_data_7F70);
FZGX_OWNER(lbl_8_data_7F7C);
FZGX_OWNER(lbl_8_data_7F84);
FZGX_OWNER(lbl_8_data_7F90);
FZGX_OWNER(lbl_8_data_7FA0);
FZGX_OWNER(lbl_8_data_7FAC);
FZGX_OWNER(lbl_8_data_7FB8);
FZGX_OWNER(lbl_8_data_7FC0);
FZGX_OWNER(lbl_8_data_7FD4);
FZGX_OWNER(lbl_8_data_7FE4);
FZGX_OWNER(lbl_8_data_7FF4);
FZGX_OWNER(lbl_8_data_8000);
FZGX_OWNER(lbl_8_data_800C);
FZGX_OWNER(lbl_8_data_801C);
FZGX_OWNER(lbl_8_data_8024);
FZGX_OWNER(lbl_8_data_8030);
FZGX_OWNER(lbl_8_data_8038);
FZGX_OWNER(lbl_8_data_8040);
FZGX_OWNER(lbl_8_data_8048);
FZGX_OWNER(lbl_8_data_8104);
FZGX_OWNER(lbl_8_data_8110);
FZGX_OWNER(lbl_8_data_8118);
FZGX_OWNER(lbl_8_data_8124);
FZGX_OWNER(lbl_8_data_812C);
FZGX_OWNER(lbl_8_data_8138);
FZGX_OWNER(lbl_8_data_8140);
FZGX_OWNER(lbl_8_data_8148);
FZGX_OWNER(lbl_8_data_816C);
FZGX_OWNER(lbl_8_data_8174);
FZGX_OWNER(lbl_8_data_819C);
FZGX_OWNER(lbl_8_data_81AC);
FZGX_OWNER(lbl_8_data_81B0);
FZGX_OWNER(lbl_8_data_81D4);
FZGX_OWNER(lbl_8_data_81E0);
FZGX_OWNER(lbl_8_data_8208);
FZGX_OWNER(lbl_8_data_8214);
FZGX_OWNER(lbl_8_data_823C);
FZGX_OWNER(lbl_8_data_8248);
FZGX_OWNER(lbl_8_data_8270);
FZGX_OWNER(lbl_8_data_827C);
FZGX_OWNER(lbl_8_data_82A4);
FZGX_OWNER(lbl_8_data_82C0);
FZGX_OWNER(lbl_8_data_82FC);
FZGX_OWNER(lbl_8_data_8328);
FZGX_OWNER(lbl_8_data_835C);
FZGX_OWNER(lbl_8_data_8368);
FZGX_OWNER(lbl_8_data_8394);
FZGX_OWNER(lbl_8_data_83B8);
FZGX_OWNER(lbl_8_data_83FC);
FZGX_OWNER(lbl_8_data_8438);
FZGX_OWNER(lbl_8_data_8448);
FZGX_OWNER(lbl_8_data_8470);
FZGX_OWNER(lbl_8_data_8490);
FZGX_OWNER(lbl_8_data_84D0);
FZGX_OWNER(lbl_8_data_84DC);
FZGX_OWNER(lbl_8_data_8504);
FZGX_OWNER(lbl_8_data_8528);
FZGX_OWNER(lbl_8_data_856C);
FZGX_OWNER(lbl_8_data_8578);
FZGX_OWNER(lbl_8_data_85A0);
FZGX_OWNER(lbl_8_data_85D8);
FZGX_OWNER(lbl_8_data_8618);
FZGX_OWNER(lbl_8_data_8644);
FZGX_OWNER(lbl_8_data_868C);
FZGX_OWNER(lbl_8_data_8698);
FZGX_OWNER(lbl_8_data_86BC);
FZGX_OWNER(lbl_8_data_86E8);
FZGX_OWNER(lbl_8_data_871C);
FZGX_OWNER(lbl_8_data_874C);
FZGX_OWNER(lbl_8_data_8788);
FZGX_OWNER(lbl_8_data_87B4);
FZGX_OWNER(lbl_8_data_87F4);
FZGX_OWNER(lbl_8_data_881C);
FZGX_OWNER(lbl_8_data_8858);
FZGX_OWNER(lbl_8_data_8868);
FZGX_OWNER(lbl_8_data_8894);
FZGX_OWNER(lbl_8_data_88AC);
FZGX_OWNER(lbl_8_data_88E8);
FZGX_OWNER(lbl_8_data_8914);
FZGX_OWNER(lbl_8_data_891C);
FZGX_OWNER(lbl_8_data_893C);
FZGX_OWNER(lbl_8_data_8958);
FZGX_OWNER(lbl_8_data_898C);
FZGX_OWNER(lbl_8_data_89B0);
FZGX_OWNER(lbl_8_data_89E4);
FZGX_OWNER(lbl_8_data_89EC);
FZGX_OWNER(lbl_8_data_8A10);
FZGX_OWNER(lbl_8_data_8A38);
FZGX_OWNER(lbl_8_data_8A70);
FZGX_OWNER(lbl_8_data_8A98);
FZGX_OWNER(lbl_8_data_8BF8);
FZGX_OWNER(lbl_8_data_8C04);
FZGX_OWNER(lbl_8_data_8C10);
FZGX_OWNER(lbl_8_data_8C1C);
FZGX_OWNER(lbl_8_data_8C28);
FZGX_OWNER(lbl_8_data_8C34);
FZGX_OWNER(lbl_8_data_8C40);
FZGX_OWNER(lbl_8_data_8C48);
FZGX_OWNER(lbl_8_data_8C5C);
FZGX_OWNER(lbl_8_data_8CF8);
FZGX_OWNER(lbl_8_data_8E4C);
FZGX_OWNER(lbl_8_data_8F8C);
FZGX_OWNER(lbl_8_data_8FB4);
FZGX_OWNER(lbl_8_data_8FF0);
FZGX_OWNER(lbl_8_data_9054);
FZGX_OWNER(lbl_8_data_911C);
FZGX_OWNER(lbl_8_data_91D0);
FZGX_OWNER(lbl_8_data_91F8);
FZGX_OWNER(lbl_8_data_9234);
FZGX_OWNER(lbl_8_data_9298);
FZGX_OWNER(lbl_8_data_93C4);
FZGX_OWNER(lbl_8_data_9518);
FZGX_OWNER(lbl_8_data_9540);
FZGX_OWNER(lbl_8_data_957C);
FZGX_OWNER(lbl_8_data_9668);
FZGX_OWNER(lbl_8_data_9690);
FZGX_OWNER(lbl_8_data_96C4);
FZGX_OWNER(lbl_8_data_970C);
FZGX_OWNER(lbl_8_data_9790);
FZGX_OWNER(lbl_8_data_97DC);
FZGX_OWNER(lbl_8_data_9844);
FZGX_OWNER(lbl_8_data_989C);
FZGX_OWNER(lbl_8_data_9924);
FZGX_OWNER(lbl_8_data_9970);
FZGX_OWNER(lbl_8_data_99D4);
FZGX_OWNER(lbl_8_data_9A30);
FZGX_OWNER(lbl_8_data_9AD0);
FZGX_OWNER(lbl_8_data_9B24);
FZGX_OWNER(lbl_8_data_9BA4);
FZGX_OWNER(lbl_8_data_9C04);
FZGX_OWNER(lbl_8_data_9CB8);
FZGX_OWNER(lbl_8_data_9D44);
FZGX_OWNER(lbl_8_data_9E1C);
FZGX_OWNER(lbl_8_data_9F44);
#define fn_8_6C90__fzgx_offset_0 ((u8 *)(fn_8_6C90__fzgx_owner + 0x0))
#define fn_8_6F1C__fzgx_offset_0 ((u8 *)(fn_8_6F1C__fzgx_owner + 0x0))
#define fn_8_71A8__fzgx_offset_0 ((u8 *)(fn_8_71A8__fzgx_owner + 0x0))
#define fn_8_7484__fzgx_offset_0 ((u8 *)(fn_8_7484__fzgx_owner + 0x0))
#define fn_8_7734__fzgx_offset_0 ((u8 *)(fn_8_7734__fzgx_owner + 0x0))
#define fn_8_79C0__fzgx_offset_0 ((u8 *)(fn_8_79C0__fzgx_owner + 0x0))
#define fn_8_7C4C__fzgx_offset_0 ((u8 *)(fn_8_7C4C__fzgx_owner + 0x0))
#define fn_8_7EFC__fzgx_offset_0 ((u8 *)(fn_8_7EFC__fzgx_owner + 0x0))
#define fn_8_81AC__fzgx_offset_0 ((u8 *)(fn_8_81AC__fzgx_owner + 0x0))
#define fn_8_8440__fzgx_offset_0 ((u8 *)(fn_8_8440__fzgx_owner + 0x0))
#define fn_8_86FC__fzgx_offset_0 ((u8 *)(fn_8_86FC__fzgx_owner + 0x0))
#define fn_8_89B8__fzgx_offset_0 ((u8 *)(fn_8_89B8__fzgx_owner + 0x0))
#define fn_8_8C44__fzgx_offset_0 ((u8 *)(fn_8_8C44__fzgx_owner + 0x0))
#define fn_8_8C48__fzgx_offset_0 ((u8 *)(fn_8_8C48__fzgx_owner + 0x0))
#define fn_8_8C80__fzgx_offset_0 ((u8 *)(fn_8_8C80__fzgx_owner + 0x0))
#define fn_8_8E00__fzgx_offset_0 ((u8 *)(fn_8_8E00__fzgx_owner + 0x0))
#define fn_8_988C__fzgx_offset_0 ((u8 *)(fn_8_988C__fzgx_owner + 0x0))
#define fn_8_9B04__fzgx_offset_0 ((u8 *)(fn_8_9B04__fzgx_owner + 0x0))
#define fn_8_9B40__fzgx_offset_0 ((u8 *)(fn_8_9B40__fzgx_owner + 0x0))
#define fn_8_9B44__fzgx_offset_0 ((u8 *)(fn_8_9B44__fzgx_owner + 0x0))
#define fn_8_9FB4__fzgx_offset_0 ((u8 *)(fn_8_9FB4__fzgx_owner + 0x0))
#define fn_8_A3A4__fzgx_offset_0 ((u8 *)(fn_8_A3A4__fzgx_owner + 0x0))
#define fn_8_A954__fzgx_offset_0 ((u8 *)(fn_8_A954__fzgx_owner + 0x0))
#define fn_8_ABBC__fzgx_offset_0 ((u8 *)(fn_8_ABBC__fzgx_owner + 0x0))
#define fn_8_ADF4__fzgx_offset_0 ((u8 *)(fn_8_ADF4__fzgx_owner + 0x0))
#define fn_8_B138__fzgx_offset_0 ((u8 *)(fn_8_B138__fzgx_owner + 0x0))
#define fn_8_B380__fzgx_offset_0 ((u8 *)(fn_8_B380__fzgx_owner + 0x0))
#define fn_8_B840__fzgx_offset_0 ((u8 *)(fn_8_B840__fzgx_owner + 0x0))
#define fn_8_BAEC__fzgx_offset_0 ((u8 *)(fn_8_BAEC__fzgx_owner + 0x0))
#define fn_8_BC04__fzgx_offset_0 ((u8 *)(fn_8_BC04__fzgx_owner + 0x0))
#define lbl_8_data_7E50__fzgx_offset_0 ((u8 *)(lbl_8_data_7E50__fzgx_owner + 0x0))
#define lbl_8_data_7E54__fzgx_offset_0 ((u8 *)(lbl_8_data_7E54__fzgx_owner + 0x0))
#define lbl_8_data_7E60__fzgx_offset_0 ((u8 *)(lbl_8_data_7E60__fzgx_owner + 0x0))
#define lbl_8_data_7E6C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E6C__fzgx_owner + 0x0))
#define lbl_8_data_7E78__fzgx_offset_0 ((u8 *)(lbl_8_data_7E78__fzgx_owner + 0x0))
#define lbl_8_data_7E84__fzgx_offset_0 ((u8 *)(lbl_8_data_7E84__fzgx_owner + 0x0))
#define lbl_8_data_7E8C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E8C__fzgx_owner + 0x0))
#define lbl_8_data_7E94__fzgx_offset_0 ((u8 *)(lbl_8_data_7E94__fzgx_owner + 0x0))
#define lbl_8_data_7E9C__fzgx_offset_0 ((u8 *)(lbl_8_data_7E9C__fzgx_owner + 0x0))
#define lbl_8_data_7EA4__fzgx_offset_0 ((u8 *)(lbl_8_data_7EA4__fzgx_owner + 0x0))
#define lbl_8_data_7EB0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EB0__fzgx_owner + 0x0))
#define lbl_8_data_7EC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EC0__fzgx_owner + 0x0))
#define lbl_8_data_7ED0__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED0__fzgx_owner + 0x0))
#define lbl_8_data_7ED8__fzgx_offset_0 ((u8 *)(lbl_8_data_7ED8__fzgx_owner + 0x0))
#define lbl_8_data_7EE0__fzgx_offset_0 ((u8 *)(lbl_8_data_7EE0__fzgx_owner + 0x0))
#define lbl_8_data_7EEC__fzgx_offset_0 ((u8 *)(lbl_8_data_7EEC__fzgx_owner + 0x0))
#define lbl_8_data_7EF8__fzgx_offset_0 ((u8 *)(lbl_8_data_7EF8__fzgx_owner + 0x0))
#define lbl_8_data_7F08__fzgx_offset_0 ((u8 *)(lbl_8_data_7F08__fzgx_owner + 0x0))
#define lbl_8_data_7F10__fzgx_offset_0 ((u8 *)(lbl_8_data_7F10__fzgx_owner + 0x0))
#define lbl_8_data_7F1C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F1C__fzgx_owner + 0x0))
#define lbl_8_data_7F28__fzgx_offset_0 ((u8 *)(lbl_8_data_7F28__fzgx_owner + 0x0))
#define lbl_8_data_7F38__fzgx_offset_0 ((u8 *)(lbl_8_data_7F38__fzgx_owner + 0x0))
#define lbl_8_data_7F40__fzgx_offset_0 ((u8 *)(lbl_8_data_7F40__fzgx_owner + 0x0))
#define lbl_8_data_7F4C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F4C__fzgx_owner + 0x0))
#define lbl_8_data_7F58__fzgx_offset_0 ((u8 *)(lbl_8_data_7F58__fzgx_owner + 0x0))
#define lbl_8_data_7F68__fzgx_offset_0 ((u8 *)(lbl_8_data_7F68__fzgx_owner + 0x0))
#define lbl_8_data_7F70__fzgx_offset_0 ((u8 *)(lbl_8_data_7F70__fzgx_owner + 0x0))
#define lbl_8_data_7F7C__fzgx_offset_0 ((u8 *)(lbl_8_data_7F7C__fzgx_owner + 0x0))
#define lbl_8_data_7F84__fzgx_offset_0 ((u8 *)(lbl_8_data_7F84__fzgx_owner + 0x0))
#define lbl_8_data_7F90__fzgx_offset_0 ((u8 *)(lbl_8_data_7F90__fzgx_owner + 0x0))
#define lbl_8_data_7FA0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FA0__fzgx_owner + 0x0))
#define lbl_8_data_7FAC__fzgx_offset_0 ((u8 *)(lbl_8_data_7FAC__fzgx_owner + 0x0))
#define lbl_8_data_7FB8__fzgx_offset_0 ((u8 *)(lbl_8_data_7FB8__fzgx_owner + 0x0))
#define lbl_8_data_7FC0__fzgx_offset_0 ((u8 *)(lbl_8_data_7FC0__fzgx_owner + 0x0))
#define lbl_8_data_7FD4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FD4__fzgx_owner + 0x0))
#define lbl_8_data_7FE4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FE4__fzgx_owner + 0x0))
#define lbl_8_data_7FF4__fzgx_offset_0 ((u8 *)(lbl_8_data_7FF4__fzgx_owner + 0x0))
#define lbl_8_data_8000__fzgx_offset_0 ((u8 *)(lbl_8_data_8000__fzgx_owner + 0x0))
#define lbl_8_data_800C__fzgx_offset_0 ((u8 *)(lbl_8_data_800C__fzgx_owner + 0x0))
#define lbl_8_data_801C__fzgx_offset_0 ((u8 *)(lbl_8_data_801C__fzgx_owner + 0x0))
#define lbl_8_data_8024__fzgx_offset_0 ((u8 *)(lbl_8_data_8024__fzgx_owner + 0x0))
#define lbl_8_data_8030__fzgx_offset_0 ((u8 *)(lbl_8_data_8030__fzgx_owner + 0x0))
#define lbl_8_data_8038__fzgx_offset_0 ((u8 *)(lbl_8_data_8038__fzgx_owner + 0x0))
#define lbl_8_data_8040__fzgx_offset_0 ((u8 *)(lbl_8_data_8040__fzgx_owner + 0x0))
#define lbl_8_data_8048__fzgx_offset_0 ((u8 *)(lbl_8_data_8048__fzgx_owner + 0x0))
#define lbl_8_data_8104__fzgx_offset_0 ((u8 *)(lbl_8_data_8104__fzgx_owner + 0x0))
#define lbl_8_data_8110__fzgx_offset_0 ((u8 *)(lbl_8_data_8110__fzgx_owner + 0x0))
#define lbl_8_data_8118__fzgx_offset_0 ((u8 *)(lbl_8_data_8118__fzgx_owner + 0x0))
#define lbl_8_data_8124__fzgx_offset_0 ((u8 *)(lbl_8_data_8124__fzgx_owner + 0x0))
#define lbl_8_data_812C__fzgx_offset_0 ((u8 *)(lbl_8_data_812C__fzgx_owner + 0x0))
#define lbl_8_data_8138__fzgx_offset_0 ((u8 *)(lbl_8_data_8138__fzgx_owner + 0x0))
#define lbl_8_data_8140__fzgx_offset_0 ((u8 *)(lbl_8_data_8140__fzgx_owner + 0x0))
#define lbl_8_data_8148__fzgx_offset_0 ((u8 *)(lbl_8_data_8148__fzgx_owner + 0x0))
#define lbl_8_data_816C__fzgx_offset_0 ((u8 *)(lbl_8_data_816C__fzgx_owner + 0x0))
#define lbl_8_data_8174__fzgx_offset_0 ((u8 *)(lbl_8_data_8174__fzgx_owner + 0x0))
#define lbl_8_data_819C__fzgx_offset_0 ((u8 *)(lbl_8_data_819C__fzgx_owner + 0x0))
#define lbl_8_data_81AC__fzgx_offset_0 ((u8 *)(lbl_8_data_81AC__fzgx_owner + 0x0))
#define lbl_8_data_81B0__fzgx_offset_0 ((u8 *)(lbl_8_data_81B0__fzgx_owner + 0x0))
#define lbl_8_data_81D4__fzgx_offset_0 ((u8 *)(lbl_8_data_81D4__fzgx_owner + 0x0))
#define lbl_8_data_81E0__fzgx_offset_0 ((u8 *)(lbl_8_data_81E0__fzgx_owner + 0x0))
#define lbl_8_data_8208__fzgx_offset_0 ((u8 *)(lbl_8_data_8208__fzgx_owner + 0x0))
#define lbl_8_data_8214__fzgx_offset_0 ((u8 *)(lbl_8_data_8214__fzgx_owner + 0x0))
#define lbl_8_data_823C__fzgx_offset_0 ((u8 *)(lbl_8_data_823C__fzgx_owner + 0x0))
#define lbl_8_data_8248__fzgx_offset_0 ((u8 *)(lbl_8_data_8248__fzgx_owner + 0x0))
#define lbl_8_data_8270__fzgx_offset_0 ((u8 *)(lbl_8_data_8270__fzgx_owner + 0x0))
#define lbl_8_data_827C__fzgx_offset_0 ((u8 *)(lbl_8_data_827C__fzgx_owner + 0x0))
#define lbl_8_data_82A4__fzgx_offset_0 ((u8 *)(lbl_8_data_82A4__fzgx_owner + 0x0))
#define lbl_8_data_82C0__fzgx_offset_0 ((u8 *)(lbl_8_data_82C0__fzgx_owner + 0x0))
#define lbl_8_data_82FC__fzgx_offset_0 ((u8 *)(lbl_8_data_82FC__fzgx_owner + 0x0))
#define lbl_8_data_8328__fzgx_offset_0 ((u8 *)(lbl_8_data_8328__fzgx_owner + 0x0))
#define lbl_8_data_835C__fzgx_offset_0 ((u8 *)(lbl_8_data_835C__fzgx_owner + 0x0))
#define lbl_8_data_8368__fzgx_offset_0 ((u8 *)(lbl_8_data_8368__fzgx_owner + 0x0))
#define lbl_8_data_8394__fzgx_offset_0 ((u8 *)(lbl_8_data_8394__fzgx_owner + 0x0))
#define lbl_8_data_83B8__fzgx_offset_0 ((u8 *)(lbl_8_data_83B8__fzgx_owner + 0x0))
#define lbl_8_data_83FC__fzgx_offset_0 ((u8 *)(lbl_8_data_83FC__fzgx_owner + 0x0))
#define lbl_8_data_8438__fzgx_offset_0 ((u8 *)(lbl_8_data_8438__fzgx_owner + 0x0))
#define lbl_8_data_8448__fzgx_offset_0 ((u8 *)(lbl_8_data_8448__fzgx_owner + 0x0))
#define lbl_8_data_8470__fzgx_offset_0 ((u8 *)(lbl_8_data_8470__fzgx_owner + 0x0))
#define lbl_8_data_8490__fzgx_offset_0 ((u8 *)(lbl_8_data_8490__fzgx_owner + 0x0))
#define lbl_8_data_84D0__fzgx_offset_0 ((u8 *)(lbl_8_data_84D0__fzgx_owner + 0x0))
#define lbl_8_data_84DC__fzgx_offset_0 ((u8 *)(lbl_8_data_84DC__fzgx_owner + 0x0))
#define lbl_8_data_8504__fzgx_offset_0 ((u8 *)(lbl_8_data_8504__fzgx_owner + 0x0))
#define lbl_8_data_8528__fzgx_offset_0 ((u8 *)(lbl_8_data_8528__fzgx_owner + 0x0))
#define lbl_8_data_856C__fzgx_offset_0 ((u8 *)(lbl_8_data_856C__fzgx_owner + 0x0))
#define lbl_8_data_8578__fzgx_offset_0 ((u8 *)(lbl_8_data_8578__fzgx_owner + 0x0))
#define lbl_8_data_85A0__fzgx_offset_0 ((u8 *)(lbl_8_data_85A0__fzgx_owner + 0x0))
#define lbl_8_data_85D8__fzgx_offset_0 ((u8 *)(lbl_8_data_85D8__fzgx_owner + 0x0))
#define lbl_8_data_8618__fzgx_offset_0 ((u8 *)(lbl_8_data_8618__fzgx_owner + 0x0))
#define lbl_8_data_8644__fzgx_offset_0 ((u8 *)(lbl_8_data_8644__fzgx_owner + 0x0))
#define lbl_8_data_868C__fzgx_offset_0 ((u8 *)(lbl_8_data_868C__fzgx_owner + 0x0))
#define lbl_8_data_8698__fzgx_offset_0 ((u8 *)(lbl_8_data_8698__fzgx_owner + 0x0))
#define lbl_8_data_86BC__fzgx_offset_0 ((u8 *)(lbl_8_data_86BC__fzgx_owner + 0x0))
#define lbl_8_data_86E8__fzgx_offset_0 ((u8 *)(lbl_8_data_86E8__fzgx_owner + 0x0))
#define lbl_8_data_871C__fzgx_offset_0 ((u8 *)(lbl_8_data_871C__fzgx_owner + 0x0))
#define lbl_8_data_874C__fzgx_offset_0 ((u8 *)(lbl_8_data_874C__fzgx_owner + 0x0))
#define lbl_8_data_8788__fzgx_offset_0 ((u8 *)(lbl_8_data_8788__fzgx_owner + 0x0))
#define lbl_8_data_87B4__fzgx_offset_0 ((u8 *)(lbl_8_data_87B4__fzgx_owner + 0x0))
#define lbl_8_data_87F4__fzgx_offset_0 ((u8 *)(lbl_8_data_87F4__fzgx_owner + 0x0))
#define lbl_8_data_881C__fzgx_offset_0 ((u8 *)(lbl_8_data_881C__fzgx_owner + 0x0))
#define lbl_8_data_8858__fzgx_offset_0 ((u8 *)(lbl_8_data_8858__fzgx_owner + 0x0))
#define lbl_8_data_8868__fzgx_offset_0 ((u8 *)(lbl_8_data_8868__fzgx_owner + 0x0))
#define lbl_8_data_8894__fzgx_offset_0 ((u8 *)(lbl_8_data_8894__fzgx_owner + 0x0))
#define lbl_8_data_88AC__fzgx_offset_0 ((u8 *)(lbl_8_data_88AC__fzgx_owner + 0x0))
#define lbl_8_data_88E8__fzgx_offset_0 ((u8 *)(lbl_8_data_88E8__fzgx_owner + 0x0))
#define lbl_8_data_8914__fzgx_offset_0 ((u8 *)(lbl_8_data_8914__fzgx_owner + 0x0))
#define lbl_8_data_891C__fzgx_offset_0 ((u8 *)(lbl_8_data_891C__fzgx_owner + 0x0))
#define lbl_8_data_893C__fzgx_offset_0 ((u8 *)(lbl_8_data_893C__fzgx_owner + 0x0))
#define lbl_8_data_8958__fzgx_offset_0 ((u8 *)(lbl_8_data_8958__fzgx_owner + 0x0))
#define lbl_8_data_898C__fzgx_offset_0 ((u8 *)(lbl_8_data_898C__fzgx_owner + 0x0))
#define lbl_8_data_89B0__fzgx_offset_0 ((u8 *)(lbl_8_data_89B0__fzgx_owner + 0x0))
#define lbl_8_data_89E4__fzgx_offset_0 ((u8 *)(lbl_8_data_89E4__fzgx_owner + 0x0))
#define lbl_8_data_89EC__fzgx_offset_0 ((u8 *)(lbl_8_data_89EC__fzgx_owner + 0x0))
#define lbl_8_data_8A10__fzgx_offset_0 ((u8 *)(lbl_8_data_8A10__fzgx_owner + 0x0))
#define lbl_8_data_8A38__fzgx_offset_0 ((u8 *)(lbl_8_data_8A38__fzgx_owner + 0x0))
#define lbl_8_data_8A70__fzgx_offset_0 ((u8 *)(lbl_8_data_8A70__fzgx_owner + 0x0))
#define lbl_8_data_8A98__fzgx_offset_0 ((u8 *)(lbl_8_data_8A98__fzgx_owner + 0x0))
#define lbl_8_data_8BF8__fzgx_offset_0 ((u8 *)(lbl_8_data_8BF8__fzgx_owner + 0x0))
#define lbl_8_data_8C04__fzgx_offset_0 ((u8 *)(lbl_8_data_8C04__fzgx_owner + 0x0))
#define lbl_8_data_8C10__fzgx_offset_0 ((u8 *)(lbl_8_data_8C10__fzgx_owner + 0x0))
#define lbl_8_data_8C1C__fzgx_offset_0 ((u8 *)(lbl_8_data_8C1C__fzgx_owner + 0x0))
#define lbl_8_data_8C28__fzgx_offset_0 ((u8 *)(lbl_8_data_8C28__fzgx_owner + 0x0))
#define lbl_8_data_8C34__fzgx_offset_0 ((u8 *)(lbl_8_data_8C34__fzgx_owner + 0x0))
#define lbl_8_data_8C40__fzgx_offset_0 ((u8 *)(lbl_8_data_8C40__fzgx_owner + 0x0))
#define lbl_8_data_8C48__fzgx_offset_0 ((u8 *)(lbl_8_data_8C48__fzgx_owner + 0x0))
#define lbl_8_data_8C5C__fzgx_offset_0 ((u8 *)(lbl_8_data_8C5C__fzgx_owner + 0x0))
#define lbl_8_data_8CF8__fzgx_offset_0 ((u8 *)(lbl_8_data_8CF8__fzgx_owner + 0x0))
#define lbl_8_data_8E4C__fzgx_offset_0 ((u8 *)(lbl_8_data_8E4C__fzgx_owner + 0x0))
#define lbl_8_data_8F8C__fzgx_offset_0 ((u8 *)(lbl_8_data_8F8C__fzgx_owner + 0x0))
#define lbl_8_data_8FB4__fzgx_offset_0 ((u8 *)(lbl_8_data_8FB4__fzgx_owner + 0x0))
#define lbl_8_data_8FF0__fzgx_offset_0 ((u8 *)(lbl_8_data_8FF0__fzgx_owner + 0x0))
#define lbl_8_data_9054__fzgx_offset_0 ((u8 *)(lbl_8_data_9054__fzgx_owner + 0x0))
#define lbl_8_data_911C__fzgx_offset_0 ((u8 *)(lbl_8_data_911C__fzgx_owner + 0x0))
#define lbl_8_data_91D0__fzgx_offset_0 ((u8 *)(lbl_8_data_91D0__fzgx_owner + 0x0))
#define lbl_8_data_91F8__fzgx_offset_0 ((u8 *)(lbl_8_data_91F8__fzgx_owner + 0x0))
#define lbl_8_data_9234__fzgx_offset_0 ((u8 *)(lbl_8_data_9234__fzgx_owner + 0x0))
#define lbl_8_data_9298__fzgx_offset_0 ((u8 *)(lbl_8_data_9298__fzgx_owner + 0x0))
#define lbl_8_data_93C4__fzgx_offset_0 ((u8 *)(lbl_8_data_93C4__fzgx_owner + 0x0))
#define lbl_8_data_9518__fzgx_offset_0 ((u8 *)(lbl_8_data_9518__fzgx_owner + 0x0))
#define lbl_8_data_9540__fzgx_offset_0 ((u8 *)(lbl_8_data_9540__fzgx_owner + 0x0))
#define lbl_8_data_957C__fzgx_offset_0 ((u8 *)(lbl_8_data_957C__fzgx_owner + 0x0))
#define lbl_8_data_9668__fzgx_offset_0 ((u8 *)(lbl_8_data_9668__fzgx_owner + 0x0))
#define lbl_8_data_9690__fzgx_offset_0 ((u8 *)(lbl_8_data_9690__fzgx_owner + 0x0))
#define lbl_8_data_96C4__fzgx_offset_0 ((u8 *)(lbl_8_data_96C4__fzgx_owner + 0x0))
#define lbl_8_data_970C__fzgx_offset_0 ((u8 *)(lbl_8_data_970C__fzgx_owner + 0x0))
#define lbl_8_data_9790__fzgx_offset_0 ((u8 *)(lbl_8_data_9790__fzgx_owner + 0x0))
#define lbl_8_data_97DC__fzgx_offset_0 ((u8 *)(lbl_8_data_97DC__fzgx_owner + 0x0))
#define lbl_8_data_9844__fzgx_offset_0 ((u8 *)(lbl_8_data_9844__fzgx_owner + 0x0))
#define lbl_8_data_989C__fzgx_offset_0 ((u8 *)(lbl_8_data_989C__fzgx_owner + 0x0))
#define lbl_8_data_9924__fzgx_offset_0 ((u8 *)(lbl_8_data_9924__fzgx_owner + 0x0))
#define lbl_8_data_9970__fzgx_offset_0 ((u8 *)(lbl_8_data_9970__fzgx_owner + 0x0))
#define lbl_8_data_99D4__fzgx_offset_0 ((u8 *)(lbl_8_data_99D4__fzgx_owner + 0x0))
#define lbl_8_data_9A30__fzgx_offset_0 ((u8 *)(lbl_8_data_9A30__fzgx_owner + 0x0))
#define lbl_8_data_9AD0__fzgx_offset_0 ((u8 *)(lbl_8_data_9AD0__fzgx_owner + 0x0))
#define lbl_8_data_9B24__fzgx_offset_0 ((u8 *)(lbl_8_data_9B24__fzgx_owner + 0x0))
#define lbl_8_data_9BA4__fzgx_offset_0 ((u8 *)(lbl_8_data_9BA4__fzgx_owner + 0x0))
#define lbl_8_data_9C04__fzgx_offset_0 ((u8 *)(lbl_8_data_9C04__fzgx_owner + 0x0))
#define lbl_8_data_9CB8__fzgx_offset_0 ((u8 *)(lbl_8_data_9CB8__fzgx_owner + 0x0))
#define lbl_8_data_9D44__fzgx_offset_0 ((u8 *)(lbl_8_data_9D44__fzgx_owner + 0x0))
#define lbl_8_data_9E1C__fzgx_offset_0 ((u8 *)(lbl_8_data_9E1C__fzgx_owner + 0x0))
#define lbl_8_data_9F44__fzgx_offset_0 ((u8 *)(lbl_8_data_9F44__fzgx_owner + 0x0))
#endif
static struct { u32 w_0[128]; void *p_200[45]; u32 w_2B4[18]; void *p_2FC[8]; u32 w_31C[4]; void *p_32C[8]; u32 w_34C[8]; void *p_36C[6]; u32 w_384[7]; void *p_3A0[6]; u32 w_3B8[7]; void *p_3D4[6]; u32 w_3EC[7]; void *p_408[6]; u32 w_420[7]; void *p_43C[6]; u32 w_454[16]; void *p_494[6]; u32 w_4AC[18]; void *p_4F4[6]; u32 w_50C[8]; void *p_52C[6]; u32 w_544[20]; void *p_594[6]; u32 w_5AC[9]; void *p_5D0[6]; u32 w_5E8[8]; void *p_608[6]; u32 w_620[18]; void *p_668[6]; u32 w_680[7]; void *p_69C[6]; u32 w_6B4[20]; void *p_704[6]; u32 w_71C[7]; void *p_738[6]; u32 w_750[24]; void *p_7B0[6]; u32 w_7C8[23]; void *p_824[6]; u32 w_83C[6]; void *p_854[6]; u32 w_86C[18]; void *p_8B4[6]; u32 w_8CC[21]; void *p_920[6]; u32 w_938[21]; void *p_98C[6]; u32 w_9A4[19]; void *p_9F0[6]; u32 w_A08[9]; void *p_A2C[6]; u32 w_A44[15]; void *p_A80[6]; u32 w_A98[5]; void *p_AAC[6]; u32 w_AC4[4]; void *p_AD4[6]; u32 w_AEC[14]; void *p_B24[6]; u32 w_B3C[16]; void *p_B7C[6]; u32 w_B94[5]; void *p_BA8[6]; u32 w_BC0[18]; void *p_C08[6]; u32 w_C20[19]; void *p_C6C[6]; u32 w_C84[8]; void *p_CA4[13]; u32 w_CD8[79]; void *p_E14[1]; u32 w_E18[1]; void *p_E1C[1]; u32 w_E20[1]; void *p_E24[1]; u32 w_E28[1]; void *p_E2C[1]; u32 w_E30[1]; void *p_E34[1]; u32 w_E38[1]; void *p_E3C[1]; u32 w_E40[1]; void *p_E44[1]; u32 w_E48[1]; void *p_E4C[1]; u32 w_E50[1]; void *p_E54[1]; u32 w_E58[225]; } fn_8_B380_fzgx_pool_data_lbl_8_data_7E50 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        0x4E4F4E00, 0x4D415354, 0x45522052, 0x45435600, 0x4D415354, 0x45522053, 0x454E4400, 0x534C4156,
        0x45205345, 0x4E440000, 0x534C4156, 0x45205245, 0x43560000, 0x494E4954, 0x0, 0x54455354,
        0x0, 0x54455354, 0x454E4400, 0x53455455, 0x50000000, 0x53455455, 0x505F444F, 0x4E450000,
        0x53455455, 0x505F434F, 0x554E5445, 0x52000000, 0x53455455, 0x505F434E, 0x545F444F, 0x4E450000,
        0x554E4C49, 0x4E4B0000, 0x434F494E, 0x0, 0x454E5452, 0x595F5741, 0x49540000, 0x4348414C,
        0x4C454E47, 0x45520000, 0x4348414C, 0x4C454E47, 0x45525F4F, 0x4B000000, 0x454E5452, 0x59000000,
        0x454E5452, 0x595F4F4B, 0x0, 0x53494E47, 0x4C454348, 0x45434B00, 0x53494E47, 0x4C454348,
        0x45434B5F, 0x4F4B0000, 0x434F5552, 0x53450000, 0x434F5552, 0x53455F4F, 0x4B000000, 0x434F5552,
        0x53455F44, 0x41544100, 0x434F5552, 0x53455F44, 0x4154415F, 0x4F4B0000, 0x4D414348, 0x494E4500,
        0x4D414348, 0x494E455F, 0x4F4B0000, 0x434F4E46, 0x49470000, 0x434F4E46, 0x49475F4F, 0x4B000000,
        0x434F554E, 0x54455241, 0x444A5553, 0x54000000, 0x4C494E4B, 0x57414954, 0x0, 0x4C494E4B,
        0x57414954, 0x4F4B0000, 0x4C494E4B, 0x53454C00, 0x4C494E4B, 0x44454C49, 0x56455259, 0x53544152,
        0x54000000, 0x4C494E4B, 0x44454C49, 0x56455259, 0x0, 0x4C494E4B, 0x44454C49, 0x56455259,
        0x4F4B0000, 0x4C494E4B, 0x53454C4F, 0x4B000000, 0x434F5552, 0x53455649, 0x45570000, 0x434F5552,
        0x53455649, 0x45575F4F, 0x4B000000, 0x4C494E4B, 0x52455100, 0x4C494E4B, 0x5354414E, 0x44425900,
        0x4C494E4B, 0x4F4B0000, 0x4C494E4B, 0x0, 0x50415553, 0x45000000, 0x4552524F, 0x52000000
    },
    {
        lbl_8_data_7E50__fzgx_offset_0, lbl_8_data_7E54__fzgx_offset_0, lbl_8_data_7E60__fzgx_offset_0, lbl_8_data_7E6C__fzgx_offset_0, lbl_8_data_7E78__fzgx_offset_0, lbl_8_data_7E84__fzgx_offset_0, lbl_8_data_7E8C__fzgx_offset_0, lbl_8_data_7E94__fzgx_offset_0,
        lbl_8_data_7E9C__fzgx_offset_0, lbl_8_data_7EA4__fzgx_offset_0, lbl_8_data_7EB0__fzgx_offset_0, lbl_8_data_7EC0__fzgx_offset_0, lbl_8_data_7ED0__fzgx_offset_0, lbl_8_data_7ED8__fzgx_offset_0, lbl_8_data_7EE0__fzgx_offset_0, lbl_8_data_7EEC__fzgx_offset_0,
        lbl_8_data_7EF8__fzgx_offset_0, lbl_8_data_7F08__fzgx_offset_0, lbl_8_data_7F10__fzgx_offset_0, lbl_8_data_7F1C__fzgx_offset_0, lbl_8_data_7F28__fzgx_offset_0, lbl_8_data_7F38__fzgx_offset_0, lbl_8_data_7F40__fzgx_offset_0, lbl_8_data_7F4C__fzgx_offset_0,
        lbl_8_data_7F58__fzgx_offset_0, lbl_8_data_7F68__fzgx_offset_0, lbl_8_data_7F70__fzgx_offset_0, lbl_8_data_7F7C__fzgx_offset_0, lbl_8_data_7F84__fzgx_offset_0, lbl_8_data_7F90__fzgx_offset_0, lbl_8_data_7FA0__fzgx_offset_0, lbl_8_data_7FAC__fzgx_offset_0,
        lbl_8_data_7FB8__fzgx_offset_0, lbl_8_data_7FC0__fzgx_offset_0, lbl_8_data_7FD4__fzgx_offset_0, lbl_8_data_7FE4__fzgx_offset_0, lbl_8_data_7FF4__fzgx_offset_0, lbl_8_data_8000__fzgx_offset_0, lbl_8_data_800C__fzgx_offset_0, lbl_8_data_801C__fzgx_offset_0,
        lbl_8_data_8024__fzgx_offset_0, lbl_8_data_8030__fzgx_offset_0, lbl_8_data_8038__fzgx_offset_0, lbl_8_data_8040__fzgx_offset_0, lbl_8_data_8048__fzgx_offset_0
    },
    {
        0x4F564552, 0x54414B45, 0x0, 0x4A554D50, 0x0, 0x454E454D, 0x59484954, 0x0,
        0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C,
        0x0, 0x4C415000
    },
    {
        lbl_8_data_8104__fzgx_offset_0, lbl_8_data_8110__fzgx_offset_0, lbl_8_data_8118__fzgx_offset_0, lbl_8_data_8124__fzgx_offset_0, lbl_8_data_812C__fzgx_offset_0, lbl_8_data_8138__fzgx_offset_0, lbl_8_data_8140__fzgx_offset_0, lbl_8_data_8148__fzgx_offset_0
    },
    {
        0x6D656E75, 0x0, 0x77617463, 0x68000000
    },
    {
        lbl_8_data_816C__fzgx_offset_0, fn_8_988C__fzgx_offset_0, fn_8_9B04__fzgx_offset_0, fn_8_9B40__fzgx_offset_0, lbl_8_data_8174__fzgx_offset_0, fn_8_8C48__fzgx_offset_0, fn_8_8E00__fzgx_offset_0, fn_8_8C80__fzgx_offset_0
    },
    {
        0x41434345, 0x4C455241, 0x544F520A, 0x0, 0x0, 0x8341834E, 0x835A838B, 0xA000000
    },
    {
        lbl_8_data_819C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81B0__fzgx_offset_0
    },
    {
        0x73706565, 0x64207570, 0x2E0A0000, 0x89C191AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_81D4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81E0__fzgx_offset_0
    },
    {
        0x41495220, 0x4252414B, 0x450A0000, 0x83478341, 0x8375838C, 0x815B834C, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_8208__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8214__fzgx_offset_0
    },
    {
        0x736C6F77, 0x20646F77, 0x6E2E0A00, 0x8CB891AC, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_823C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8248__fzgx_offset_0
    },
    {
        0x53544545, 0x52494E47, 0xA000000, 0x83588365, 0x8341838A, 0x8393834F, 0xA000000
    },
    {
        lbl_8_data_8270__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_827C__fzgx_offset_0
    },
    {
        0x436F6E74, 0x726F6C20, 0x796F7572, 0x206D6163, 0x68696E65, 0x20776974, 0x680A0000, 0x83588365,
        0x8341838A, 0x8393834F, 0x82C68341, 0x834E835A, 0x838B82C5, 0x837D8356, 0x839382F0, 0xA000000
    },
    {
        lbl_8_data_82A4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_82C0__fzgx_offset_0
    },
    {
        0x74686520, 0x73746565, 0x72696E67, 0x20776865, 0x656C2061, 0x6E642074, 0x68652061, 0x6363656C,
        0x65726174, 0x6F722E0A, 0x0, 0x83528393, 0x8367838D, 0x815B838B, 0x82B582C4, 0x82AD82BE,  /* fzgx-allow: A1 retail data bytes */
        0x82B382A2, 0x81420A00  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_82FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8328__fzgx_offset_0
    },
    {
        0x44415348, 0x20504C41, 0x54450A00, 0x835F8362, 0x83568385, 0x8376838C, 0x815B8367, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_835C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8368__fzgx_offset_0
    },
    {
        0x53706565, 0x64207769, 0x6C6C2074, 0x656D706F, 0x72617269, 0x6C792069, 0x6E637265, 0x6173650A,
        0x0, 0x92CA89DF, 0x82B782E9, 0x82C68358, 0x8373815B, 0x836882AA, 0x88EA8E9E, 0x934982C9,
        0x83418362, 0x837682B5, 0x82DC82B7, 0xA000000
    },
    {
        lbl_8_data_8394__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_83B8__fzgx_offset_0
    },
    {
        0x7768656E, 0x20706173, 0x73696E67, 0x206F7665, 0x72206120, 0x64617368, 0x20706C61, 0x74652E0A,
        0x0
    },
    {
        lbl_8_data_83FC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0
    },
    {
        0x4E4F524D, 0x414C2054, 0x55524E0A, 0x0, 0x836D815B, 0x837D838B, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_8438__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8448__fzgx_offset_0
    },
    {
        0x436F726E, 0x6572696E, 0x67207769, 0x74682074, 0x68652073, 0x74656572, 0x696E672E, 0xA000000,
        0x83588365, 0x8341838A, 0x8393834F, 0x82BE82AF, 0x82CC8352, 0x815B8369, 0x838A8393, 0x834F82C5,  /* fzgx-allow: A1 retail data bytes */
        0x82B78142, 0xA000000
    },
    {
        lbl_8_data_8470__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8490__fzgx_offset_0
    },
    {
        0x534C4944, 0x45205455, 0x524E0A00, 0x83588389, 0x83438368, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_84D0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_84DC__fzgx_offset_0
    },
    {
        0x50756C6C, 0x20746865, 0x20706164, 0x646C6520, 0x7768696C, 0x6520636F, 0x726E6572, 0x696E672E,
        0xA000000, 0x8352815B, 0x8369838A, 0x8393834F, 0x928682C9, 0x83708368, 0x838B838C, 0x836F815B,
        0x82F088F8, 0x82AB82DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_8504__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8528__fzgx_offset_0
    },
    {
        0x44524946, 0x54205455, 0x524E0A00, 0x8368838A, 0x83748367, 0x835E815B, 0x83930A00
    },
    {
        lbl_8_data_856C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8578__fzgx_offset_0
    },
    {
        0x4272616B, 0x65206265, 0x666F7265, 0x20796F75, 0x20656E74, 0x65722074, 0x68652063, 0x75727665,
        0x20776974, 0x68207468, 0x65206163, 0x63656C65, 0x7261746F, 0x720A0000, 0x8352815B, 0x8369815B,
        0x82CC8EE8, 0x914F82C5, 0x8341834E, 0x835A838B, 0x82F093A5, 0x82F182BE, 0x82DC82DC, 0xA000000
    },
    {
        lbl_8_data_85A0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_85D8__fzgx_offset_0
    },
    {
        0x73746570, 0x70656420, 0x6F6E2C20, 0x7468656E, 0x20747572, 0x6E207468, 0x65207374, 0x65657269,
        0x6E672077, 0x6865656C, 0x2E0A0000, 0x8375838C, 0x815B834C, 0x82F08C79, 0x82AD93A5, 0x82DD82C8,  /* fzgx-allow: A1 retail data bytes */
        0x82AA82E7, 0x83588365, 0x8341838A, 0x8393834F, 0x82F090D8, 0x82E882DC, 0x82B70A00
    },
    {
        lbl_8_data_8618__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8644__fzgx_offset_0
    },
    {
        0x424F4F53, 0x5445520A, 0x0, 0x8375815B, 0x83588367, 0xA000000
    },
    {
        lbl_8_data_868C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8698__fzgx_offset_0
    },
    {
        0x54686520, 0x73706565, 0x64206F66, 0x20746865, 0x206D6163, 0x68696E65, 0x2077696C, 0x6C20696E,
        0x7374616E, 0x746C790A, 0x0, 0x328EFC96, 0xDA82A982, 0xE78E6797, 0x7089C294, 0x5C82C582,
        0xB781420A, 0x0
    },
    {
        lbl_8_data_86BC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_86E8__fzgx_offset_0
    },
    {
        0x696E6372, 0x65617365, 0x20627920, 0x70726573, 0x73696E67, 0x20746865, 0x20626F6F, 0x73742062,
        0x7574746F, 0x6E206F6E, 0x63652E0A, 0x0, 0x8F758AD4, 0x934982C9, 0x83588373, 0x815B8368,  /* fzgx-allow: A1 retail data bytes */
        0x82AA8341, 0x83628376, 0x82B582DC, 0x82B78142, 0xA000000
    },
    {
        lbl_8_data_871C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_874C__fzgx_offset_0
    },
    {
        0x55736520, 0x74686520, 0x626F6F73, 0x74657220, 0x6173206D, 0x616E7920, 0x74696D65, 0x73206173,
        0x20796F75, 0x2077616E, 0x743B0A00, 0x8375815B, 0x8358835E, 0x815B82C9, 0x89F19094, 0x90A78CC0,  /* fzgx-allow: A1 retail data bytes */
        0x82CD82A0, 0x82E882DC, 0x82B982F1, 0x82AA8141, 0xA000000
    },
    {
        lbl_8_data_8788__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_87B4__fzgx_offset_0
    },
    {
        0x686F7765, 0x7665722C, 0x20757361, 0x67652064, 0x65706C65, 0x74657320, 0x74686520, 0x656E6572,
        0x67792E0A, 0x0, 0x8E679770, 0x82B782E9, 0x82C68347, 0x836C838B, 0x834D815B, 0x82F08FC1,
        0x94EF82B5, 0x82DC82B7, 0x81420A00  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_87F4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_881C__fzgx_offset_0
    },
    {
        0x454E4552, 0x4759204D, 0x45544552, 0xA000000, 0x83478369, 0x8357815B, 0x8381815B, 0x835E815B,
        0xA000000
    },
    {
        lbl_8_data_8858__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8868__fzgx_offset_0
    },
    {
        0x4E6F2065, 0x6E657267, 0x792C206E, 0x6F20626F, 0x6F73742E, 0xA000000, 0x8347836C, 0x838B834D,
        0x815B82AA, 0x3082C982, 0xC882E982, 0xC6837581, 0x5B835883, 0x5E815B82, 0xCD0A0000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_8894__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_88AC__fzgx_offset_0
    },
    {
        0x8E679770, 0x82C582AB, 0x82DC82B9, 0x82F18142, 0xA000000
    },
    {
        lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_88E8__fzgx_offset_0
    },
    {
        0x5049540A, 0x0, 0x83738362, 0x83670A00
    },
    {
        lbl_8_data_8914__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_891C__fzgx_offset_0
    },
    {
        0x456E6572, 0x67792063, 0x616E2062, 0x65207265, 0x706C656E, 0x69736865, 0x640A0000, 0x83738362,
        0x83678347, 0x838A8341, 0x82F09196, 0x8D7382B7, 0x82E982C6, 0xA000000
    },
    {
        lbl_8_data_893C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8958__fzgx_offset_0
    },
    {
        0x62792074, 0x72617665, 0x6C696E67, 0x20746872, 0x6F756768, 0x20746865, 0x20706974, 0x20617265,
        0x612E0A00, 0x8347836C, 0x838B834D, 0x815B82AA, 0x89F1959C, 0x82B582DC, 0x82B78142, 0xA000000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_898C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_89B0__fzgx_offset_0
    },
    {
        0x4A554D50, 0xA000000, 0x83578383, 0x83938376, 0xA000000
    },
    {
        lbl_8_data_89E4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_89EC__fzgx_offset_0
    },
    {
        0x50756C6C, 0x206F7220, 0x70726573, 0x73207468, 0x65207374, 0x65657269, 0x6E672077, 0x6865656C,
        0x20746F0A, 0x0, 0x83588365, 0x8341838A, 0x8393834F, 0x82CC8FE3, 0x89BA82C5, 0x94F28B97,
        0x97A382E2, 0xA000000
    },
    {
        lbl_8_data_8A10__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8A38__fzgx_offset_0
    },
    {
        0x61646A75, 0x73742079, 0x6F757220, 0x6C656170, 0x20616E64, 0x206C616E, 0x64696E67, 0x20706F69,
        0x6E742E0A, 0x0, 0x9285926E, 0x926E935F, 0x82F08352, 0x83938367, 0x838D815B, 0x838B82C5,
        0x82AB82DC, 0x82B78142, 0x0
    },
    {
        lbl_8_data_8A70__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_8A98__fzgx_offset_0
    },
    {
        0x6F706572, 0x6174696F, 0x6E2E6300, 0x76656869, 0x636C655F, 0x70617274, 0x732F0000, 0x2E2E0000
    },
    {
        fn_8_6C90__fzgx_offset_0, fn_8_6F1C__fzgx_offset_0, fn_8_71A8__fzgx_offset_0, fn_8_7484__fzgx_offset_0, fn_8_7734__fzgx_offset_0, fn_8_79C0__fzgx_offset_0, fn_8_7C4C__fzgx_offset_0, fn_8_7EFC__fzgx_offset_0,
        fn_8_81AC__fzgx_offset_0, fn_8_8440__fzgx_offset_0, fn_8_86FC__fzgx_offset_0, fn_8_89B8__fzgx_offset_0, fn_8_8C44__fzgx_offset_0
    },
    {
        0x64, 0x78, 0x0, 0x0, 0xF0, 0x78, 0x0, 0x0,
        0x1D6, 0xB4, 0x0, 0x0, 0x2DA, 0x12C, 0x1, 0xB4,
        0x424, 0x12C, 0x1, 0x96, 0x58C, 0x12C, 0x1, 0x96,
        0x6F4, 0x12C, 0x1, 0x96, 0x898, 0x12C, 0x1, 0xB4,
        0x9C4, 0x96, 0x0, 0x0, 0xAAA, 0xF0, 0x1, 0x96,
        0xB72, 0xF0, 0x1, 0x78, 0xC94, 0xF0, 0x1, 0x96,
        0xD98, 0xFFFFFFFF, 0x0, 0x0, 0x72756E5F, 0x73746F70, 0x0, 0x6C656674,
        0x5F726967, 0x68740000, 0x64617368, 0x5F706C61, 0x74650000, 0x6E6F726D, 0x616C5F74, 0x75726E00,
        0x736C6964, 0x655F7475, 0x726E0000, 0x64726966, 0x745F7475, 0x726E0000, 0x626F6F73, 0x74000000,
        0x626F6F73, 0x745F656E, 0x65726779, 0x5F706974, 0x0, 0x6A756D70, 0x0
    },
    {
        lbl_8_data_8BF8__fzgx_offset_0
    },
    {
        0x1
    },
    {
        lbl_8_data_8C04__fzgx_offset_0
    },
    {
        0x186
    },
    {
        lbl_8_data_8C10__fzgx_offset_0
    },
    {
        0x2D0
    },
    {
        lbl_8_data_8C1C__fzgx_offset_0
    },
    {
        0x41A
    },
    {
        lbl_8_data_8C28__fzgx_offset_0
    },
    {
        0x582
    },
    {
        lbl_8_data_8C34__fzgx_offset_0
    },
    {
        0x6EA
    },
    {
        lbl_8_data_8C40__fzgx_offset_0
    },
    {
        0x852
    },
    {
        lbl_8_data_8C48__fzgx_offset_0
    },
    {
        0xA8C
    },
    {
        lbl_8_data_8C5C__fzgx_offset_0
    },
    {
        0xC6C, 0x91808DEC, 0x90E096BE, 0x82F082CD, 0x82B682DF, 0x82DC82B7, 0x2889BC29, 0x0,
        0x6F706572, 0x6174696F, 0x6E2F6F70, 0x5F726570, 0x5F25732E, 0x62696E00, 0x6F706572, 0x6174696F,
        0x6E2F6F70, 0x5F667A63, 0x5F25732E, 0x62696E00, 0x2, 0x0, 0xC3310001, 0x0,
        0x0, 0x2, 0x3E4CCCCD, 0xC3384C3C, 0xC2DF49F5, 0xC2DF49F5, 0x2, 0x3E888894,
        0xC3422432, 0xC334D3C3, 0xC334D3C3, 0x2, 0x3EAAAA9F, 0xC34F0C4D, 0xC333E14D, 0xC333E14D,
        0x2, 0x3EC44439, 0xC3554339, 0xC1F785A1, 0xC1F785A1, 0x2, 0x3ED55561, 0xC352BE9E,
        0x4374BD7B, 0x4374BD7B, 0x2, 0x3EDDDDD3, 0xC34CEB1A, 0x44051B0D, 0x44051B0D, 0x2,
        0x3EE66666, 0xC340FF47, 0x447DFB25, 0x447DFB25, 0x2, 0x3EEEEEFA, 0xC32B0DE2, 0x44C64FF1,
        0x44C64FF1, 0x2, 0x3F000000, 0xC2D404D1, 0x44F82800, 0x44F82800, 0x2, 0x3F04444A,
        0xC293E0B9, 0x44E13F8C, 0x44E13F8C, 0x2, 0x3F0CCCCD, 0xC1AB3B95, 0x44AD92D7, 0x44AD92D7,
        0x2, 0x3F155550, 0x419E547E, 0x448A7A41, 0x448A7A41, 0x2, 0x3F1DDDE3, 0x4254149B,
        0x44609AE5, 0x44609AE5, 0x2, 0x3F2EEEE9, 0x42CB9059, 0x4411FFD1, 0x4411FFD1, 0x2,
        0x3F44444A, 0x4309FEE7, 0x4397BAD2, 0x4397BAD2, 0x2, 0x3F800000, 0x43200001, 0x0,
        0x0, 0x2, 0x0, 0x430A0000, 0x0, 0x0, 0x2, 0x3E3BBBA5,
        0x42FA8AC1, 0xC358AE88, 0xC358AE88, 0x2, 0x3EB33333, 0x422B9999, 0xC45618EB, 0xC45618EB,
        0x2, 0x3ECCCCCD, 0xC0D9A25B, 0xC48D8BB9, 0xC48D8BB9, 0x2, 0x3ED55561, 0xC1D364DA,  /* fzgx-allow: A1 retail data bytes */
        0xC497A3C4, 0xC497A3C4, 0x2, 0x3EDDDDD3, 0xC23CF40B, 0xC49C1166, 0xC49C1166, 0x2,
        0x3EE66666, 0xC28815B1, 0xC48C32AD, 0xC48C32AD, 0x2, 0x3EEEEEFA, 0xC2A93FB7, 0xC42CC9D5,
        0xC42CC9D5, 0x2, 0x3EF7776C, 0xC2B62961, 0xC2AFE1AB, 0xC2AFE1AB, 0x2, 0x3F04444A,
        0xC29B69DD, 0x4428EC3B, 0x4428EC3B, 0x2, 0x3F088883, 0xC28210C4, 0x4446A0B3, 0x4446A0B3,
        0x2, 0x3F111117, 0xC21523F3, 0x444E14EE, 0x444E14EE, 0x2, 0x3F19999A, 0xC12DEF9D,  /* fzgx-allow: A1 retail data bytes */
        0x443B1D1F, 0x443B1D1F, 0x2, 0x3F2AAAB0, 0x420086A2, 0x44069524, 0x44069524, 0x2,
        0x3F400000, 0x42852D03, 0x4395617F, 0x4395617F, 0x2, 0x3F800000, 0x42B40000, 0x0,
        0x0, 0x2, 0x0, 0x0, 0x0, 0x0, 0x2, 0x3F800000,
        0x0, 0x0, 0x0, 0x2, 0x0, 0x0, 0x0, 0x0,
        0x2, 0x3F1489D2, 0x3F4B8876, 0x3F800000, 0x3F800000, 0x2, 0x3F800000, 0x3F800000,
        0x0, 0x0, 0x2, 0x0, 0x3F000000, 0x0, 0x0, 0x2,
        0x3F000000, 0x3F000000, 0x0, 0x0, 0x2, 0x3F800000, 0x3F000000, 0x0,
        0x0
    }
};
static OpCurve fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_11DC[5] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x11, (Sig_fn_1_9DDA8_fn_1_9DDA8_CurveKey *)lbl_8_data_8CF8__fzgx_offset_0}, {0x10, (Sig_fn_1_9DDA8_fn_1_9DDA8_CurveKey *)lbl_8_data_8E4C__fzgx_offset_0},
    {0x2, (Sig_fn_1_9DDA8_fn_1_9DDA8_CurveKey *)lbl_8_data_8F8C__fzgx_offset_0}, {0x3, (Sig_fn_1_9DDA8_fn_1_9DDA8_CurveKey *)lbl_8_data_8FB4__fzgx_offset_0},
    {0x3, (Sig_fn_1_9DDA8_fn_1_9DDA8_CurveKey *)lbl_8_data_8FF0__fzgx_offset_0}
};
static struct { u32 w_0[136]; void *p_220[1]; u32 w_224[1]; void *p_228[1]; u32 w_22C[1]; void *p_230[1]; u32 w_234[1]; void *p_238[1]; u32 w_23C[1]; void *p_240[1]; u32 w_244[201]; void *p_568[1]; u32 w_56C[1]; void *p_570[1]; u32 w_574[1]; void *p_578[1]; u32 w_57C[1]; void *p_580[1]; u32 w_584[1]; void *p_588[12]; u32 w_5B8[40]; void *p_658[6]; u32 w_670[45]; void *p_724[6]; u32 w_73C[39]; void *p_7D8[6]; u32 w_7F0[50]; void *p_8B8[6]; u32 w_8D0[38]; void *p_968[6]; u32 w_980[57]; void *p_A64[6]; u32 w_A7C[47]; void *p_B38[6]; u32 w_B50[63]; } fn_8_B380__fzgx_pool_data_lbl_8_data_9054 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        0x2, 0x0, 0xC3217ED1, 0x0, 0x0, 0x2, 0x3E4CCCCD, 0xC31B9B4C,
        0x42A4DBAD, 0x42A4DBAD, 0x2, 0x3E888894, 0xC31390E0, 0x432D7FB5, 0x432D7FB5, 0x2,
        0x3EA2222D, 0xC307B4AC, 0x439F1510, 0x439F1510, 0x2, 0x3EC44439, 0xC2D2F218, 0x4414AB3C,
        0x4414AB3C, 0x2, 0x3EF7776C, 0xC1D543EC, 0x44706B8A, 0x44706B8A, 0x2, 0x3F04444A,
        0x40C46408, 0x446BDB20, 0x446BDB20, 0x2, 0x3F155550, 0x42705F0D, 0x442C36F6, 0x442C36F6,
        0x2, 0x3F37777D, 0x42FCA869, 0x43A57D79, 0x43A57D79, 0x2, 0x3F800000, 0x43202EB2,
        0x0, 0x0, 0x2, 0x0, 0x42B42FD8, 0x0, 0x0, 0x2,
        0x3E5DDDF4, 0x42925369, 0xC34D21D5, 0xC34D21D5, 0x2, 0x3E911106, 0x4260C236, 0xC394E1A0,
        0xC394E1A0, 0x2, 0x3ECCCCCD, 0x41BF0DB1, 0xC3283823, 0xC3283823, 0x2, 0x3EF7776C,
        0x41B451A4, 0x4319CCB0, 0x4319CCB0, 0x2, 0x3F0CCCCD, 0x421BE2C8, 0x438CDA1A, 0x438CDA1A,
        0x2, 0x3F19999A, 0x425295C8, 0x43808191, 0x43808191, 0x2, 0x3F333333, 0x429365D2,
        0x432231F9, 0x432231F9, 0x2, 0x3F800000, 0x42B6D13E, 0x0, 0x0, 0x2,
        0x0, 0x0, 0x0, 0x0, 0x2, 0x3F800000, 0x0, 0x0,
        0x0, 0x2, 0x0, 0x0, 0x0, 0x0, 0x2, 0x3F263B15,
        0x3F5BC6DA, 0x3F800000, 0x3F800000, 0x2, 0x3F800000, 0x3F800000, 0x0, 0x0,
        0x2, 0x0, 0x3F000000, 0x0, 0x0, 0x2, 0x3F000000, 0x3F000000,
        0x0, 0x0, 0x2, 0x3F800000, 0x3F000000, 0x0, 0x0, 0xA
    },
    {
        lbl_8_data_9054__fzgx_offset_0
    },
    {
        0x9
    },
    {
        lbl_8_data_911C__fzgx_offset_0
    },
    {
        0x2
    },
    {
        lbl_8_data_91D0__fzgx_offset_0
    },
    {
        0x3
    },
    {
        lbl_8_data_91F8__fzgx_offset_0
    },
    {
        0x3
    },
    {
        lbl_8_data_9234__fzgx_offset_0
    },
    {
        0x2, 0x0, 0xC28E0000, 0x0, 0x0, 0x2, 0x3E5DDDF4, 0xC2B19D58,
        0xC3882D9D, 0xC3882D9D, 0x2, 0x3E911106, 0xC2E2CCCD, 0xC3EB5763, 0xC3EB5763, 0x2,
        0x3EA2222D, 0xC302C5CE, 0xC40DD103, 0xC40DD103, 0x2, 0x3EB33333, 0xC316E3AD, 0xC41B09B6,
        0xC41B09B6, 0x2, 0x3EC44439, 0xC32ADE56, 0xC3FF7027, 0xC3FF7027, 0x2, 0x3ED55561,
        0xC335DF67, 0xC23DDF81, 0xC23DDF81, 0x2, 0x3EE66666, 0xC329F335, 0x44631D07, 0x44631D07,
        0x2, 0x3EEEEEFA, 0xC31595FD, 0x44BD975E, 0x44BD975E, 0x2, 0x3F000000, 0xC2AA0EC0,
        0x44F9E25F, 0x44F9E25F, 0x2, 0x3F04444A, 0xC25306B7, 0x44DF9788, 0x44DF9788, 0x2,
        0x3F111117, 0x4191C7E9, 0x448F59C7, 0x448F59C7, 0x2, 0x3F22221D, 0x429E76A5, 0x44363635,
        0x44363635, 0x2, 0x3F44444A, 0x430DF8D3, 0x438344A9, 0x438344A9, 0x2, 0x3F800000,
        0x43200001, 0x0, 0x0, 0x2, 0x0, 0x42B40000, 0x0, 0x0,
        0x2, 0x3E5DDDF4, 0x4299AD22, 0xC34B5279, 0xC34B5279, 0x2, 0x3EA2222D, 0x422DCFE5,
        0xC3FB039C, 0xC3FB039C, 0x2, 0x3EC44439, 0xC0195FFA, 0xC469E361, 0xC469E361, 0x2,  /* fzgx-allow: A1 retail data bytes */
        0x3ED55561, 0xC21A8213, 0xC498316B, 0xC498316B, 0x2, 0x3EDDDDD3, 0xC26F646C, 0xC4A02A33,
        0xC4A02A33, 0x2, 0x3EE66666, 0xC2A2ACE0, 0xC4944660, 0xC4944660, 0x2, 0x3EEEEEFA,
        0xC2C6C6AD, 0xC4494850, 0xC4494850, 0x2, 0x3EF7776C, 0xC2D859C2, 0xC33999BC, 0xC33999BC,
        0x2, 0x3F000000, 0xC2D32642, 0x43C90A00, 0x43C90A00, 0x2, 0x3F04444A, 0xC2BD8BA0,
        0x443D8222, 0x443D8222, 0x2, 0x3F088883, 0xC2A09D25, 0x44630D5D, 0x44630D5D, 0x2,
        0x3F0CCCCD, 0xC280FF84, 0x446D701C, 0x446D701C, 0x2, 0x3F155550, 0xC205736C, 0x445EF709,
        0x445EF709, 0x2, 0x3F266666, 0x4192FE76, 0x44231349, 0x44231349, 0x2, 0x3F37777D,
        0x425780D8, 0x43D1DAB4, 0x43D1DAB4, 0x2, 0x3F800000, 0x42B40000, 0x0, 0x0,
        0x2, 0x0, 0x0, 0x0, 0x0, 0x2, 0x3F800000, 0x0,
        0x0, 0x0, 0x2, 0x0, 0x0, 0x0, 0x0, 0x2,
        0x3F000000, 0x3F37AEFF, 0x3FAB1E3A, 0x3FAB1E3A, 0x2, 0x3F800000, 0x3F800000, 0x0,
        0x0, 0x2, 0x0, 0x3F000000, 0x0, 0x0, 0x2, 0x3F000000,
        0x3F000000, 0x0, 0x0, 0x2, 0x3F800000, 0x3F000000, 0x0, 0x0,
        0xF
    },
    {
        lbl_8_data_9298__fzgx_offset_0
    },
    {
        0x11
    },
    {
        lbl_8_data_93C4__fzgx_offset_0
    },
    {
        0x2
    },
    {
        lbl_8_data_9518__fzgx_offset_0
    },
    {
        0x3
    },
    {
        lbl_8_data_9540__fzgx_offset_0
    },
    {
        0x3
    },
    {
        lbl_8_data_957C__fzgx_offset_0, fn_8_9B44__fzgx_offset_0, fn_8_9FB4__fzgx_offset_0, fn_8_A3A4__fzgx_offset_0, fn_8_A954__fzgx_offset_0, fn_8_ABBC__fzgx_offset_0, fn_8_BAEC__fzgx_offset_0, fn_8_ADF4__fzgx_offset_0,
        fn_8_B138__fzgx_offset_0, fn_8_BC04__fzgx_offset_0, fn_8_B380__fzgx_offset_0, fn_8_B840__fzgx_offset_0
    },
    {
        0x1E0, 0x1E0, 0x1E0, 0x1E0, 0x1E0, 0x1E, 0x12C, 0x12C,
        0x1E, 0x1E0, 0x1E0, 0x1E0, 0x1E0, 0x1E0, 0x1E0, 0x1E0,
        0x1E, 0x12C, 0x12C, 0x1E, 0x1E0, 0x1E0, 0xB, 0x4120746F,
        0x74616C20, 0x6F662034, 0x30202B20, 0x616C7068, 0x61206361, 0x72642076, 0x61726961, 0x74696F6E,
        0x732E0000, 0x834A815B, 0x836882CD, 0x91539594, 0x82C53431, 0x8EED97DE, 0x2B83BF81, 0x420A0000
    },
    {
        lbl_8_data_9668__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9690__fzgx_offset_0
    },
    {
        0x596F7520, 0x77696C6C, 0x20676574, 0x20616E20, 0x6F726967, 0x696E616C, 0x206D6163, 0x68696E65,
        0xA617320, 0x796F7520, 0x63726561, 0x74652074, 0x68652046, 0x2D5A4552, 0x4F204C49, 0x43454E53,
        0x45204341, 0x52442E00, 0x2F626366, 0x66383034, 0x302F462D, 0x5A45524F, 0x20838983, 0x43835A83,
        0x93835883, 0x4A815B83, 0x682F6263, 0x66666666, 0x66662F82, 0xF08DEC90, 0xAC82B782, 0xE982C60A,
        0x2F626366, 0x66666630, 0x302F8349, 0x838A8357, 0x8369838B, 0x837D8356, 0x83932F62, 0x63666666,
        0x6666662F, 0x82AA82E0, 0x82E782A6, 0x82DC82B7, 0x81420A00  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_96C4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_970C__fzgx_offset_0
    },
    {
        0x596F7520, 0x77696C6C, 0x20656172, 0x6E207468, 0x65205069, 0x6C6F7420, 0x506F696E, 0x74732062,
        0x7920706C, 0x6179696E, 0x670A7769, 0x74682079, 0x6F757220, 0x462D5A45, 0x524F204C, 0x4943454E,
        0x53452043, 0x4152442E, 0x0, 0x834A815B, 0x836882F0, 0x8E6782C1, 0x82C48376, 0x838C8343,
        0x82B782E9, 0x82C60A2F, 0x62636666, 0x38303430, 0x2F837083, 0x43838D83, 0x62836783, 0x7C834383,
        0x9383672F, 0x62636666, 0x66666666, 0x2F82AA93, 0xFC82E882, 0xDC82B781, 0x42000000
    },
    {
        lbl_8_data_9790__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_97DC__fzgx_offset_0
    },
    {
        0x436F6C6C, 0x65637420, 0x616E6420, 0x65786368, 0x616E6765, 0x20746865, 0x2050696C, 0x6F742050,
        0x6F696E74, 0x730A666F, 0x72207061, 0x72747320, 0x6974656D, 0x7320746F, 0x20627569, 0x6C640A79,
        0x6F757220, 0x6F776E20, 0x63757374, 0x6F6D206D, 0x61636869, 0x6E652E00, 0x82B182CC, 0x837C8343,
        0x83938367, 0x82F08F57, 0x82DF82E9, 0x82C62F62, 0x63666638, 0x3034302F, 0x8370815B, 0x836382CC,
        0x8CF08AB7, 0x2F626366, 0x66666666, 0x662F82AA, 0x82C582AB, 0x82DC82B7, 0x81420A8E, 0xA995AA82,  /* fzgx-allow: A1 retail data bytes */
        0xBE82AF82, 0xCC837D83, 0x56839382, 0xC9834A83, 0x58835E83, 0x7D834383, 0x5982B582, 0xC482AD82,
        0xBE82B382, 0xA2814200
    },
    {
        lbl_8_data_9844__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_989C__fzgx_offset_0
    },
    {
        0x596F7520, 0x63616E20, 0x73617665, 0x206F7468, 0x65722069, 0x6E666F72, 0x6D617469, 0x6F6E206C,
        0x696B650A, 0x70696C6F, 0x74207261, 0x6E6B2065, 0x61726E69, 0x6E677320, 0x616E6420, 0x72616369,
        0x6E672064, 0x6174612E, 0x0, 0x82B182CC, 0x91BC82C9, 0x82E08370, 0x8343838D, 0x83628367,
        0x83898393, 0x834E82CC, 0x8A6C93BE, 0x82E20A83, 0x76838C83, 0x43836681, 0x5B835E82, 0xF0835A81,
        0x5B837582, 0xB782E982, 0xB182C682, 0xAA82C582, 0xAB82DC82, 0xB7814200
    },
    {
        lbl_8_data_9924__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9970__fzgx_offset_0
    },
    {
        0x596F7520, 0x77696C6C, 0x20676574, 0x20796F75, 0x72207061, 0x7373776F, 0x72640A62, 0x7920706C,
        0x6179696E, 0x67207468, 0x65205469, 0x6D652041, 0x74746163, 0x6B204D6F, 0x64650A77, 0x69746820,
        0x796F7572, 0x20462D5A, 0x45524F20, 0x4C494345, 0x4E534520, 0x43415244, 0x2E000000, 0x462D5A45,
        0x524F8389, 0x8343835A, 0x83938358, 0x834A815B, 0x836882F0, 0x8E679770, 0x82B582C4, 0xA2F6263,
        0x66663830, 0x34302F83, 0x5E834383, 0x80834183, 0x5E836283, 0x4E838281, 0x5B83682F, 0x62636666,  /* fzgx-allow: A1 retail data bytes */
        0x66666666, 0x2F82F083, 0x76838C83, 0x4382B782, 0xE982C60A, 0x2F626366, 0x66666630, 0x302F8370,
        0x8358838F, 0x815B8368, 0x2F626366, 0x66666666, 0x662F82AA, 0x955C8EA6, 0x82B382EA, 0x82DC82B7,  /* fzgx-allow: A1 retail data bytes */
        0x81420000  /* fzgx-allow: A1 retail data bytes */
    },
    {
        lbl_8_data_99D4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9A30__fzgx_offset_0
    },
    {
        0x456E7465, 0x7220796F, 0x75722070, 0x61737377, 0x6F726420, 0x61742074, 0x68650A46, 0x2D5A4552,
        0x4F206F66, 0x66696369, 0x616C2077, 0x65627369, 0x74652074, 0x6F206A6F, 0x696E0A74, 0x68652049,
        0x6E746572, 0x6E657420, 0x52616E6B, 0x696E6721, 0x0, 0x462D5A45, 0x524F8CF6, 0x8EAE8379,
        0x815B8357, 0x82C58370, 0x8358838F, 0x815B8368, 0x82F093FC, 0x97CD82B7, 0x82EA82CE, 0x81410A2F,  /* fzgx-allow: A1 retail data bytes */
        0x62636666, 0x38303430, 0x2F834383, 0x93835E81, 0x5B836C83, 0x62836783, 0x89839383, 0x4C839383,
        0x4F2F6263, 0x66666666, 0x66662F82, 0xC98E5189, 0xC182C582, 0xAB82DC82, 0xB7814200
    },
    {
        lbl_8_data_9AD0__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9B24__fzgx_offset_0
    },
    {
        0x596F7520, 0x63616E20, 0x65786368, 0x616E6765, 0x20796F75, 0x7220462D, 0x5A45524F, 0x20475820,
        0x64617461, 0xA776974, 0x6820462D, 0x5A45524F, 0x20415820, 0x62792075, 0x73696E67, 0xA746865,
        0x204E494E, 0x54454E44, 0x4F204741, 0x4D454355, 0x4245204D, 0x656D6F72, 0x79204361, 0x72642E00,
        0x2F626366, 0x66383034, 0x302F836A, 0x83938365, 0x83938368, 0x815B8351, 0x815B8380, 0x834C8385,  /* fzgx-allow: A1 retail data bytes */
        0x815B8375, 0x9770835C, 0x83748367, 0xA462D5A, 0x45524F20, 0x47582F62, 0x63666666, 0x6666662F,  /* fzgx-allow: A1 retail data bytes */
        0x82CC8366, 0x815B835E, 0x82CC93FC, 0x82C182BD, 0x83818382, 0x838A815B, 0x834A815B, 0x836882F0,  /* fzgx-allow: A1 retail data bytes */
        0xA8E6797, 0x7082B782, 0xE982C681, 0x412F6263, 0x66666666, 0x30302F46, 0x2D5A4552, 0x4F204158,
        0x2F626366, 0x66666666, 0x662F82C6, 0xA984193, 0xAE82C582, 0xAB82DC82, 0xB7814200
    }
};
#ifdef __MWERKS__
static struct { void *p_0[6]; } fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_1E50 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_9BA4__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9C04__fzgx_offset_0
    }
};
#else
/* read-only copy of the retail table; lbl_8_data_9C04 holds the same pointers */
#define fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_1E50 (*(struct { void *p_0[6]; } *)&lbl_8_data_9C04.at_9C)
#endif
static struct { u32 w_0[83]; void *p_14C[6]; u32 w_164[128]; } fn_8_B380__fzgx_pool_data_lbl_8_data_9CB8 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        0x596F7520, 0x63616E20, 0x6C6F6164, 0x20796F75, 0x7220462D, 0x5A45524F, 0x20475820, 0x6D616368,
        0x696E6520, 0x64617461, 0xA66726F, 0x6D20796F, 0x7572204D, 0x656D6F72, 0x79204361, 0x72642061,
        0x6E642079, 0x6F752063, 0x616E0A61, 0x6C736F20, 0x646F776E, 0x6C6F6164, 0x20746865, 0x20462D5A,
        0x45524F20, 0x4158206D, 0x61636869, 0x6E652064, 0x6174610A, 0x746F2079, 0x6F757220, 0x4D656D6F,
        0x72792043, 0x6172642E, 0x0, 0x83818382, 0x838A815B, 0x834A815B, 0x836882F0, 0x917D93FC,
        0x82B782E9, 0x82C68141, 0x2F626366, 0x66383034, 0x302F836A, 0x83938365, 0x83938368, 0x815B0A83,  /* fzgx-allow: A1 retail data bytes */
        0x51815B83, 0x80834C83, 0x85815B83, 0x75977083, 0x5C837483, 0x67462D5A, 0x45524F20, 0x47582F62,  /* fzgx-allow: A1 retail data bytes */
        0x63666666, 0x6666662F, 0x82CC0A83, 0x7D835683, 0x93836681, 0x5B835E82, 0xCC838D81, 0x5B836882,
        0xE22F6263, 0x66666666, 0x30302F46, 0x2D5A4552, 0x4F204158, 0x2F626366, 0x66666666, 0x662F82CC,
        0xA835883, 0x79835683, 0x83838B83, 0x66815B83, 0x5E82F083, 0x5F834583, 0x93838D81, 0x5B836882,
        0xC582AB82, 0xDC82B781, 0x42000000
    },
    {
        lbl_8_data_9CB8__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9D44__fzgx_offset_0
    },
    {
        0x506C6561, 0x7365206D, 0x616B6520, 0x73757265, 0x20746865, 0x72652069, 0x73206E6F, 0x20666F72,
        0x6569676E, 0x206F626A, 0x65637420, 0x696E2074, 0x68650A73, 0x6C6F742C, 0x20626566, 0x6F726520,
        0x796F7520, 0x696E7365, 0x72742074, 0x6865204D, 0x656D6F72, 0x79204361, 0x72642E20, 0x4D656D6F,
        0x72790A43, 0x61726473, 0x20776974, 0x686F7574, 0x20462D5A, 0x45524F20, 0x47582067, 0x616D6520,
        0x64617461, 0x2063616E, 0x206E6F74, 0x2062650A, 0x75736564, 0x2E20446F, 0x206E6F74, 0x20746F75,
        0x63682074, 0x6865204D, 0x656D6F72, 0x79204361, 0x72642064, 0x7572696E, 0x67207468, 0x65206761,
        0x6D650A70, 0x6C61792E, 0x20497420, 0x63616E20, 0x64616D61, 0x67652074, 0x68652066, 0x696C652E,
        0x20497420, 0x69732072, 0x65636F6D, 0x6D656E64, 0x65642074, 0x6F0A7361, 0x7665206F, 0x6E6C7920,
        0x74686520, 0x462D5A45, 0x524F2047, 0x58206461, 0x74612069, 0x6E207468, 0x65204D65, 0x6D6F7279,
        0x20436172, 0x642E0000, 0x2F626338, 0x30383038, 0x302F8381, 0x8382838A, 0x815B834A, 0x815B8368,  /* fzgx-allow: A1 retail data bytes */
        0x82F08DB7, 0x82B58D9E, 0x82DE914F, 0x82C98358, 0x838D8362, 0x836782C9, 0x88D98FED, 0x82AA82C8,
        0x82A282B1, 0x82C682F0, 0xA8A6D94, 0x4682B582, 0xC489BA82, 0xB382A281, 0x422F6263, 0x35303530,
        0x61302F46, 0x2D5A4552, 0x4F204758, 0x2F626338, 0x30383038, 0x302F88C8, 0x8A4F82CC, 0x8366815B,
        0x835E82F0, 0xA93FC82, 0xEA82C882, 0xA282C58E, 0x67977082, 0xB782E982, 0xB182C682, 0xF090848F,
        0xA782B582, 0xDC82B781, 0x420A8376, 0x838C8343, 0x928682CC, 0x834A815B, 0x836882CC, 0x94B282AB,
        0x8DB782B5, 0x82CD8141, 0x90E291CE, 0x82C982A8, 0x82E282DF, 0x82AD82BE, 0x82B382A2, 0x81420000  /* fzgx-allow: A1 retail data bytes */
    }
};
static struct { void *p_0[6]; u32 w_18[35]; } fn_8_B380__fzgx_pool_data_lbl_8_data_A01C = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {
        lbl_8_data_9E1C__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_81AC__fzgx_offset_0, lbl_8_data_9F44__fzgx_offset_0
    },
    {
        TITLE_TEXT_WORD(0x31303030), TITLE_TEXT_WORD(0x50545300), TITLE_TEXT_WORD(0x32303030), TITLE_TEXT_WORD(0x50545300), TITLE_TEXT_WORD(0x34303030), TITLE_TEXT_WORD(0x50545300), TITLE_TEXT_WORD(0x38303030), TITLE_TEXT_WORD(0x50545300),
        TITLE_TEXT_WORD(0x462D5A45), TITLE_TEXT_WORD(0x524F204C), TITLE_TEXT_WORD(0x4943454E), TITLE_TEXT_WORD(0x53452043), TITLE_TEXT_WORD(0x41524400), TITLE_TEXT_WORD(0x494E5445), TITLE_TEXT_WORD(0x524E4554), TITLE_TEXT_WORD(0x2052414E),
        TITLE_TEXT_WORD(0x4B494E47), 0x0, TITLE_TEXT_WORD(0x4E494E54), TITLE_TEXT_WORD(0x454E444F), TITLE_TEXT_WORD(0x2047414D), TITLE_TEXT_WORD(0x45435542), TITLE_TEXT_WORD(0x45204D45), TITLE_TEXT_WORD(0x4D4F5259),
        TITLE_TEXT_WORD(0x20434152), TITLE_TEXT_WORD(0x44000000), TITLE_TEXT_WORD(0x68747470), 0x0, TITLE_TEXT_WORD(0x3A000000), TITLE_TEXT_WORD(0x2F2F0000), TITLE_TEXT_WORD(0x662D7A65), TITLE_TEXT_WORD(0x726F2E6A),
        TITLE_TEXT_WORD(0x70000000), TITLE_TEXT_WORD(0x2F000000), 0x0
    }
};

#pragma section code_type ".fzgxpool"
static void fn_8_B380_fzgx_data_layout_lbl_8_data_7E50(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)&fn_8_B380_fzgx_pool_data_lbl_8_data_7E50;
    s = *(u8 *)fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_11DC;
    s = *(u8 *)&fn_8_B380__fzgx_pool_data_lbl_8_data_9054;
    s = *(u8 *)&fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_1E50;
    s = *(u8 *)&fn_8_B380__fzgx_pool_data_lbl_8_data_9CB8;
    s = *(u8 *)&fn_8_B380__fzgx_pool_data_lbl_8_data_A01C;
}
#pragma section code_type ".text"

#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_B380_fzgx_pool_primer1(volatile f32 *f, volatile f64 *d, s32 i) {  /* fzgx-allow: S2 pool primer sink */
    *d = 15.0;
    *f = 320.0f;
    *f = 640.0f;
    *d = 1.0;
    *f = 150.0f;
    *f = 0.1f;
    *f = 20.0f;
    *f = 0.8333333f;
    *d = i;
}

__declspec(section ".fzgxpool") void fn_8_B380_fzgx_pool_primer2(volatile f32 *f, OpColor *c) {  /* fzgx-allow: S2 pool primer sink */
    OpColor c0 = { 0xFF, 0xFF, 0xFF, 0x00 };

    *c = c0;
    *f = 0.0f;
    *f = 1.0f;
    *f = 0.5f;
    *f = 0.09f;
    *f = 5.0f;
    *f = 255.0f;
}

__declspec(section ".fzgxpool") void fn_8_B380_fzgx_pool_primer3(void) {
    /* retail pool 0x4C..0xAB: color initializers and two six-float tables */
    static const u32 fzgx_pool_words24[24] = {  /* fzgx-allow: A1 retail pool bytes */
        0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x3E99999A, 0xFFFFFF00,
        0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000,
        0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A
    };
}

__declspec(section ".fzgxpool") void fn_8_B380_fzgx_pool_primer5(volatile f32 *f, OpColor *c) {  /* fzgx-allow: S2 pool primer sink */

    *f = 60.0f;
    *f = 0.7f;
    *f = 0.01f;
    *f = 240.0f;
    *f = 45.0f;
    *f = 0.001f;
    *f = 100.0f;
    *f = -200.0f;
    *f = 120.0f;
    *f = 200.0f;
    *f = -120.0f;
    *f = -0.01f;
    *f = 10.0f;
    *f = -10240.0f;
    *f = 1.8f;
    *f = -1.8f;
    *f = -20.0f;
    *f = -4096.0f;
    *f = -2048.0f;
    *f = 1.1f;
    *f = -0.51f;
    *f = 4096.0f;
    *f = -1.1f;
    *f = 0.8f;
}

__declspec(section ".fzgxpool") void fzgx_pool_primer6(volatile f32 *f, volatile f64 *d, OpColor *c) {  /* fzgx-allow: S2 pool primer sink */
    OpColor c0 = { 0xFF, 0xFF, 0xFF, 0x00 };

    *f = 345.0f;
    *f = 2.0f;
    *d = 0.85;
    *f = -160.0f;
    *f = 90.0f;
    *c = c0;
}

__declspec(section ".fzgxpool") void fzgx_pool_primer7(void) {
    static const u32 fzgx_pool_words14[14] = { /* fzgx-allow: A1 retail pool bytes */
        0xFFFFFF00, 0x42E00000, 0x43880000, 0x41F00000,
        0x428C0000, 0xFFFFFF00, 0xFF4040FF, 0x3F8E38E4,
        0x43200000, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00,
        0xC2C80000, 0xFFFFFF00
    };
}


static inline void op_update_banner(OpSprite *banner) {
#define dur fn_8_B380__fzgx_obj_lbl_8_bss_3D0
#define timer fn_8_B380__fzgx_obj_lbl_8_bss_3CC
    f32 t;
    banner->unk_C = -160.0f;
    banner->unk_10 = 90.0f;
    if (timer > dur - 60) {
        t = (dur - timer) / 60.0f;
        banner->unk_4 = t;
        banner->unk_4 = t * t;
    } else {
        banner->unk_4 = 1.0f;
    }
    fn_8_B380__lbl_8_bss_2C0__fzgx_offset_100 = 0;
    if (timer < dur - 90 && timer > dur - 180 && timer % 30 > 10) {
        fn_8_B380__lbl_8_bss_2C0__fzgx_offset_100 = 1;
    }
}
#undef dur
#undef timer


void fn_8_B380(void) {

    s32 dur;
    OpSprite *logo;
    OpSprite *banner;
    OpCurve *curves;
    OpCurve *curvesY;
    OpCurve *curvesZ;
    s32 x;
    f32 ratio;
    f32 scale;
#define fade scale
    f32 base;
    f32 t;
    f64 delta;
    s32 timer;

    if (fn_8_B380__fzgx_obj_lbl_8_bss_3CC == fn_8_B380__fzgx_obj_lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9121000);
    }

    if (fn_8_B380__fzgx_obj_lbl_8_bss_3CC < 15.0) {
        ratio = 1.0 - (f32)fn_8_B380__fzgx_obj_lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * ratio);
    } else if (fn_8_B380__fzgx_obj_lbl_8_bss_3CC > fn_8_B380__fzgx_obj_lbl_8_bss_3D0 - 15.0) {
        ratio = 1.0 - (f32)(fn_8_B380__fzgx_obj_lbl_8_bss_3D0 - fn_8_B380__fzgx_obj_lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * ratio);
    } else {
        ratio = 0.0f;
        x = 320;
    }
    fade = (1.0f - ratio) * (1.0f - ratio);

    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(fade);
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(((char * *)(((u8 *)&fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_1E50)))[lbl_801A66B4]);
    fn_1_49738(0);

{
    OpColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    color.a = 255.0f * fade;
    fn_1_53B14(&color, x, 345.0f, 541.0f, 100.0f, 0.11f);
}

    if (fn_8_B380__fzgx_obj_lbl_8_bss_3CC < fn_8_B380__fzgx_obj_lbl_8_bss_3D0 - 180) {
        scale = (f32)fn_8_B380__fzgx_obj_lbl_8_bss_3CC / (fn_8_B380__fzgx_obj_lbl_8_bss_3D0 - 180);
        scale = 2.0f * (1.0f - scale);
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        curves = ((OpCurve *)(((u8 *)fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_11DC)));
        base = FN_1_9E14C(fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_11DC[0].count, curves[0].keys, 0.0f);
        curvesY = ((OpCurve *)fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_11DC);
        FN_1_9E14C(curvesY[1].count, curvesY[1].keys, 0.0f);
        curvesZ = ((OpCurve *)fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_11DC);
        FN_1_9E14C(curvesZ[2].count, curvesZ[2].keys, 0.0f);
        t = FN_1_9E14C(fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_11DC[0].count, ((OpCurve *)fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_11DC)[0].keys, scale);
        logo = &fn_8_B380__fn_8_B380_lbl_8_bss_2C0__fzgx_offset_48;
        logo->unk_C = t;
        logo->unk_10 = FN_1_9E14C(curvesY[1].count, curvesY[1].keys, scale);
        logo->unk_14 = FN_1_9E14C(curvesZ[2].count, curvesZ[2].keys, scale);
        logo->unk_4 = FN_1_9E14C(curvesZ[3].count, curvesZ[3].keys, scale);
        delta = 0.85 * (logo->unk_C - base);
        t = 20.0f * scale;
        logo->unk_C = base + delta;
        logo->unk_10 = logo->unk_10 + t;
    }

    op_update_banner(&fn_8_B380__fn_8_B380_lbl_8_bss_2C0__fzgx_offset_C0);

    fn_1_49410();
    if (lbl_801A66B4 == 5) {
        fn_1_4955C(0.48f, 0.48f);
    } else {
        fn_1_4955C(0.44f, 0.44f);
    }
    fn_1_495C8(18);
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_496FC(591.0f, 289.0f);
    fn_1_4AE0C(((char * *)(((u8 *)&fn_8_B380__fzgx_pool_data_lbl_8_data_A01C)))[lbl_801A66B4]);
}
#undef fade
/* fzgx:end fn_8_B380 */

/* fzgx:begin fn_8_B840 */

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_B840_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_B840_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_B840_fzgx_pool_table4[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_B840_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_8_B840_fzgx_pool_table6[17] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_8_B840_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 60.0f;
    s = 0.699999988079071f;
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 45.0f;
    s = 0.0010000000474974513f;
    s = 100.0f;
    s = -200.0f;
    s = 120.0f;
    s = 200.0f;
    s = -120.0f;
    s = -0.009999999776482582f;
    s = 10.0f;
    s = -10240.0f;
    s = 1.7999999523162842f;
    s = -1.7999999523162842f;
    s = -20.0f;
    s = -4096.0f;
    s = -2048.0f;
    s = 1.100000023841858f;
    s = -0.5099999904632568f;
    s = 4096.0f;
    s = -1.100000023841858f;
    s = 0.800000011920929f;
}
static const u32 fn_8_B840_fzgx_pool_table8[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_8_B840_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
static const u32 fn_8_B840_fzgx_pool_table10[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_8_B840_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 112.0f;
    s = 272.0f;
    s = 30.0f;
    s = 70.0f;
}
static const u32 fn_8_B840_fzgx_pool_table12[2] = {0xFFFFFF00, 0xFF4040FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_8_B840_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.1111111640930176f;
    s = 160.0f;
}
static const u32 fn_8_B840_fzgx_pool_table14[3] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_8_B840_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -100.0f;
}
static const u32 fn_8_B840_fzgx_pool_table16[2] = {0xFFFFFF00, 0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_8_B840_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_B840_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 541.0f;
    s = 0.10999999940395355f;
    s = 0.47999998927116394f;
    s = 0.4399999976158142f;
    s = 591.0f;
    s = 289.0f;
}
#pragma section code_type ".text"


extern void fn_1_53B14(void *, f32, f32, f32, f32, f32);

typedef struct { u8 r, g, b, a; } fn_8_B840_TitleColor;

void fn_8_B840(void) {
    f32 t;
    f32 opacity;
    s32 frame = lbl_8_bss_3CC;
    s32 x;
    if (frame < 15.0) {
        t = 1.0 - (f32)frame / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (frame > (s32)lbl_8_bss_3D0.unk_0 - 15.0) {
        t = 1.0 - (f32)((s32)lbl_8_bss_3D0.unk_0 - frame) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    t = 1.0f - t;
    opacity = t * t;
    fn_1_49410();
    fn_1_495B0(1U << 31);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333134651184f, 0.8333333134651184f);
    fn_1_495A0(opacity);
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(((const char **)lbl_8_data_9E04)[lbl_801A66B4]);
    fn_1_49738(0);
    {
        fn_8_B840_TitleColor color = {255, 255, 255, 255};
        color.a = (255.0f * opacity);
        fn_1_53B14(&color, x, 345.0f, 541.0f, 100.0f, 0.11f);
    }
    fn_1_49410();
    if ((lbl_801A66B4) == 5) {
        fn_1_4955C(0.48f, 0.48f);
    } else {
        fn_1_4955C(0.44f, 0.44f);
    }
    fn_1_495C8(18);
    fn_1_495B0(1U << 31);
    fn_1_49590(0.5f);
    fn_1_496FC(591.0f, 289.0f);
    fn_1_4AE0C(((const char **)lbl_8_data_A01C)[lbl_801A66B4]);
}
/* fzgx:end fn_8_B840 */

/* fzgx:begin fn_8_BAEC */



void fn_8_BAEC(void) {
    TitleOperationState *base;

    base = &TITLE_OPERATION;
    if (base->unk_124 == base->unk_128 / 2) {
        fn_80008BEC(&base->unk_24, 0, sizeof(base->unk_24));
        fn_80008BEC(&base->unk_60, 0, sizeof(base->unk_60));
        fn_80008BEC(&base->unk_9C, 0, sizeof(base->unk_9C));
        fn_80008BEC(&base->unk_D8, 0, sizeof(base->unk_D8));
        fn_1_5370(1, 0);
    }

    base->unk_9C.unk_0 = lbl_801A66A0 * 512;
    fn_8006CE1C(lbl_8_rodata_198 - (f32)__fabs((f32)(base->unk_128 / 2 - base->unk_124)) / (base->unk_128 / 2));
}
/* fzgx:end fn_8_BAEC */

/* fzgx:begin fn_8_BC04 */





void fn_8_BC04(void) {
    TitleOperationState *p;

    p = &TITLE_OPERATION;
    if (p->unk_124 == p->unk_128 / 2) {
        fn_80008BEC(&p->unk_24, 0, sizeof(p->unk_24));
        fn_80008BEC(&p->unk_60, 0, sizeof(p->unk_60));
        fn_80008BEC(&p->unk_9C, 0, sizeof(p->unk_9C));
        fn_80008BEC(&p->unk_D8, 0, sizeof(p->unk_D8));
        fn_1_5370(1, 0);
    }
    fn_8006CE1C(lbl_8_rodata_198 - (f32)__fabs((f32)(p->unk_124 - p->unk_128 / 2)) / (p->unk_128 / 2));
}
/* fzgx:end fn_8_BC04 */

/* fzgx:begin fn_8_BD08 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_BD08_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_BD08_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_BD08_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_BD08_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_BD08_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_BD08_fzgx_pool_table4[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_BD08_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_BD08_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_8_BD08__fzgx_pool_table6[17] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_8_BD08__fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 60.0f;
    s = 0.699999988079071f;
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 45.0f;
    s = 0.0010000000474974513f;
    s = 100.0f;
    s = -200.0f;
    s = 120.0f;
    s = 200.0f;
    s = -120.0f;
    s = -0.009999999776482582f;
    s = 10.0f;
    s = -10240.0f;
    s = 1.7999999523162842f;
    s = -1.7999999523162842f;
    s = -20.0f;
    s = -4096.0f;
    s = -2048.0f;
    s = 1.100000023841858f;
    s = -0.5099999904632568f;
    s = 4096.0f;
    s = -1.100000023841858f;
    s = 0.800000011920929f;
}
static const u32 fn_8_BD08__fzgx_pool_table8[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_8_BD08__fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
static const u32 fn_8_BD08__fzgx_pool_table10[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_8_BD08__fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 112.0f;
    s = 272.0f;
    s = 30.0f;
    s = 70.0f;
}
static const u32 fn_8_BD08__fzgx_pool_table12[2] = {0xFFFFFF00, 0xFF4040FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_8_BD08__fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.1111111640930176f;
    s = 160.0f;
}
static const u32 fn_8_BD08__fzgx_pool_table14[3] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_8_BD08__fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -100.0f;
}
static const u32 fn_8_BD08__fzgx_pool_table16[2] = {0xFFFFFF00, 0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_8_BD08__fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 541.0f;
    s = 0.10999999940395355f;
    s = 0.47999998927116394f;
    s = 0.4399999976158142f;
    s = 591.0f;
    s = 289.0f;
}
static const u32 fn_8_BD08__fzgx_pool_table18[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_8_BD08__fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_BD08_fzgx_pool_table19[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_BD08_fzgx_pool_keep19(void) { const u32 *volatile cp; cp = fn_8_BD08_fzgx_pool_table19; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_BD08_fzgx_pool_prime20(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 6.5f;
    s = 81.25f;
    s = 26.0f;
    s = 620.0f;
}
static const u32 fn_8_BD08_fzgx_pool_table21[1] = {0x00000080};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_BD08_fzgx_pool_keep21(void) { const u32 *volatile cp; cp = fn_8_BD08_fzgx_pool_table21; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct {
    s32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x14];
    f32 unk_2C;
    s32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u8 pad_3C[sizeof(FontDrawPacket) - 0x3C];
} BD08Packet;

#ifdef __MWERKS__
struct fn_8_BD08_data {
    u8 pad_0[0x1790];
    void (*funcs[11])(void);
    s32 lens[11];
    s32 durs[11];
    s32 count;
    u8 pad_1818[0x2204 - 0x1818];
    char str0[0x14];
    char str1[0x14];
    char str2[0x14];
};
#define BD08_DATA(data) struct fn_8_BD08_data *data = (struct fn_8_BD08_data *)&lbl_8_data_7E50
#define BD08_STR(data, n) (data)->str##n
#define BD08_COUNT(data) (data)->count
#define BD08_DURS(data) (data)->durs
#define BD08_LENS(data) (data)->lens
#define BD08_FUNCS(data) (void (**)(void))(0x1790 + (u8 *)(data))
#else
#define BD08_DATA(data) (void)0
#define BD08_STR(data, n) title_data_A01C_text(n)
#define BD08_COUNT(data) title_data_95B8_count()
#define BD08_DURS(data) title_data_95B8_durs()
#define BD08_LENS(data) title_data_95B8_lens()
#define BD08_FUNCS(data) title_data_95B8_funcs()
#endif

extern BD08Packet lbl_1_rodata_26F8;
#ifdef __MWERKS__
extern s16 lbl_1_bss_96A;
#endif

struct OperationState;
struct OperationValue;
extern void fn_1_494DC(s16);
extern void fn_1_4CF3C(const char *, f32, ...);
extern int fn_1_3F038(void);
extern void fn_1_A1588(void *, u8);
extern void fn_1_3F894(void);


#pragma opt_propagation off
void fn_8_BD08(void) {
    Obj3C30 buf;
    BD08Packet pkt;
    BD08_DATA(data);
    TitleOperationState *bss = &TITLE_OPERATION;
    s32 *durs;
    s32 *lens;
    s32 frame;
    s32 count;
    s32 i;
    s32 sum;
    s32 idx;
    void (**funcs)(void);

    fn_1_3EF14(&buf);
    pkt = lbl_1_rodata_26F8;
    pkt.unk_0 = 0x12;
    pkt.unk_38 = fn_8_BD08_fzgx_pool_table19[0];
    pkt.unk_2C = 0.5f;
    pkt.unk_30 = 6;
    pkt.unk_4 = 320.0f;
    pkt.unk_8 = 0.0f;
    pkt.unk_14 = 6.5f;
    pkt.unk_10 = 81.25f;
    fn_1_4F734((FontDrawPacket *)&pkt);
    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738(fn_8_CC2C);
    fn_1_49748(5.0f);
    fn_1_49590(0.5f);
    fn_1_495C8(1);
    fn_1_496FC(320.0f, 26.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(1.1111112f, 1.1111112f);
    if (bss->unk_20 < 0x96F) {
        fn_1_4CF3C(BD08_STR(data, 0), 620.0f);
    } else if (bss->unk_20 < 0xBE5) {
        fn_1_4CF3C(BD08_STR(data, 1), 620.0f);
    } else if (bss->unk_20 < 0xFB4) {
        fn_1_4CF3C(BD08_STR(data, 2), 620.0f);
    }
    if (fn_1_3F038() != 0) {
        lbl_1_bss_96A = 0xA3;
        return;
    }
    if (bss->unk_20 > 3 && bss->unk_0 == 0) {
        fn_1_A1588((void *)lbl_1_bss_6EAD0.unk_0->unk_0, 0x34);
        bss->unk_0 = 1;
    }
    count = BD08_COUNT(data);
    durs = BD08_DURS(data);
    lens = BD08_LENS(data);
    frame = bss->unk_20;
    sum = 0;
    for (i = 0; i < count; i++) {
        if (sum == frame) {
            bss->unk_134 = i;
            bss->unk_124 = bss->unk_128 = *durs;
        }
        sum += *lens;
        durs++;
        lens++;
    }
    if (bss->unk_124 <= 0) {
        bss->unk_124 = 0;
        bss->unk_128 = 0;
        bss->unk_134 = -1;
    }
    bss->unk_9C.unk_0 = bss->unk_24.unk_0 = bss->unk_60.unk_0 = lbl_801A66A0 << 9;
    if (bss->unk_124 > 0) {
        bss->unk_124--;
        idx = bss->unk_134;
        if (idx >= 0 && idx < count) {
            {
                s32 off4 = idx * (s32)sizeof(void (*)(void));
                funcs = BD08_FUNCS(data);
                (*(void (**)(void))((u8 *)funcs + off4))();
            }
        }
    }
    if (bss->unk_20 == 0xFB4) {
        bss->unk_20 = 59940;
    }
    if (bss->unk_20 >= 59940) {
        if (bss->unk_1C != 0) {
            fn_8006CE1C(1.0f);
        } else {
            fn_8006CE1C((bss->unk_20 - 59940) / 60.0f);
        }
    }
    if (bss->unk_20 > 60000) {
        fn_8006CE1C(1.0f);
        fn_1_3F894();
    }
    bss->unk_20++;
}
#pragma opt_propagation reset
/* fzgx:end fn_8_BD08 */

/* fzgx:begin fn_8_C038 */
typedef struct TitlePart {
    s16 angle;
    u8 pad_2[2];
    f32 scale;
    u8 pad_8[4];
    f32 x;
    f32 y;
    u8 pad_14[0x28];
} TitlePart;

/* The TU's own .bss objects, addressed off one section base (lbl_8_bss_2A8). */
#ifdef __MWERKS__
s16 fn_8_C038__fzgx_obj_lbl_8_bss_2A8;
s32 fn_8_C038_fzgx_obj_lbl_8_bss_2AC;
#else
#define fn_8_C038__fzgx_obj_lbl_8_bss_2A8 (*(s16 *)((u8 *)&lbl_8_bss_2A8 + 0x0))
#define fn_8_C038_fzgx_obj_lbl_8_bss_2AC (*(s32 *)((u8 *)&lbl_8_bss_2AC + 0x0))
#endif
#ifdef __MWERKS__
s32 fn_8_C038_fzgx_obj_lbl_8_bss_2B0;
#else
#define fn_8_C038_fzgx_obj_lbl_8_bss_2B0 (*(s32 *)((u8 *)&lbl_8_bss_2B0 + 0x0))
#endif
#ifdef __MWERKS__
s32 fn_8_C038_fzgx_obj_lbl_8_bss_2B4;
#else
#define fn_8_C038_fzgx_obj_lbl_8_bss_2B4 (*(s32 *)((u8 *)&lbl_8_bss_2B4 + 0x0))
#endif
#ifdef __MWERKS__
void *fn_8_C038_fzgx_obj_lbl_8_bss_2B8;
void *fn_8_C038_fzgx_obj_lbl_8_bss_2BC;
#else
#define fn_8_C038_fzgx_obj_lbl_8_bss_2B8 (*(void **)&lbl_8_bss_2B8)
#define fn_8_C038_fzgx_obj_lbl_8_bss_2BC (*(void **)&lbl_8_bss_2BC)
#endif
#ifdef __MWERKS__
u8 fn_8_C038_fzgx_obj_lbl_8_bss_2C0[0xC];
TitlePart fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_C;
TitlePart fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_48;
TitlePart fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_84;
TitlePart fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_C0;
s32 fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_FC;
s32 fn_8_C038__lbl_8_bss_2C0__fzgx_offset_100;
s32 fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_104;
s32 fn_8_C038__lbl_8_bss_2C0__fzgx_offset_108;
s32 fn_8_C038__fzgx_obj_lbl_8_bss_3CC;
s32 fn_8_C038__fzgx_obj_lbl_8_bss_3D0;
#else
#define fn_8_C038_fzgx_obj_lbl_8_bss_2C0 (*(u8 (*)[12])((u8 *)&lbl_8_bss_2C0 + 0x0))
#define fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_C (*(TitlePart *)((u8 *)&lbl_8_bss_2C0 + 0xC))
#define fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_48 (*(TitlePart *)((u8 *)&lbl_8_bss_2C0 + 0x48))
#define fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_84 (*(TitlePart *)((u8 *)&lbl_8_bss_2C0 + 0x84))
#define fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_C0 (*(TitlePart *)((u8 *)&lbl_8_bss_2C0 + 0xC0))
#define fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_FC (*(s32 *)((u8 *)&lbl_8_bss_2C0 + 0xFC))
#define fn_8_C038__lbl_8_bss_2C0__fzgx_offset_100 (*(s32 *)((u8 *)&lbl_8_bss_2C0 + 0x100))
#define fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_104 (*(s32 *)((u8 *)&lbl_8_bss_2C0 + 0x104))
#define fn_8_C038__lbl_8_bss_2C0__fzgx_offset_108 (*(s32 *)((u8 *)&lbl_8_bss_2C0 + 0x108))
#define fn_8_C038__fzgx_obj_lbl_8_bss_3CC (*(s32 *)((u8 *)&lbl_8_bss_3CC + 0x0))
#define fn_8_C038__fzgx_obj_lbl_8_bss_3D0 (*(s32 *)((u8 *)&lbl_8_bss_3D0 + 0x0))
#endif

#pragma section code_type ".fzgxpool"
static void fn_8_C038_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_8_C038__fzgx_obj_lbl_8_bss_2A8;
    s = *(u8 *)&fn_8_C038_fzgx_obj_lbl_8_bss_2AC;
    s = *(u8 *)&fn_8_C038_fzgx_obj_lbl_8_bss_2B0;
    s = *(u8 *)&fn_8_C038_fzgx_obj_lbl_8_bss_2B4;
    s = *(u8 *)&fn_8_C038_fzgx_obj_lbl_8_bss_2B8;
    s = *(u8 *)&fn_8_C038_fzgx_obj_lbl_8_bss_2BC;
    s = *(u8 *)&fn_8_C038_fzgx_obj_lbl_8_bss_2C0;
    s = *(u8 *)&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_C;
    s = *(u8 *)&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_48;
    s = *(u8 *)&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_84;
    s = *(u8 *)&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_C0;
    s = *(u8 *)&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_FC;
    s = *(u8 *)&fn_8_C038__lbl_8_bss_2C0__fzgx_offset_100;
    s = *(u8 *)&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_104;
    s = *(u8 *)&fn_8_C038__lbl_8_bss_2C0__fzgx_offset_108;
    s = *(u8 *)&fn_8_C038__fzgx_obj_lbl_8_bss_3CC;
    s = *(u8 *)&fn_8_C038__fzgx_obj_lbl_8_bss_3D0;
}
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_C038_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_C038_fzgx_pool_table4[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_8_C038_fzgx_pool_table6[17] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 60.0f;
    s = 0.699999988079071f;
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 45.0f;
    s = 0.0010000000474974513f;
    s = 100.0f;
    s = -200.0f;
    s = 120.0f;
    s = 200.0f;
    s = -120.0f;
    s = -0.009999999776482582f;
    s = 10.0f;
    s = -10240.0f;
    s = 1.7999999523162842f;
    s = -1.7999999523162842f;
    s = -20.0f;
    s = -4096.0f;
    s = -2048.0f;
    s = 1.100000023841858f;
    s = -0.5099999904632568f;
    s = 4096.0f;
    s = -1.100000023841858f;
    s = 0.800000011920929f;
}
static const u32 fn_8_C038_fzgx_pool_table8[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
static const u32 fn_8_C038_fzgx_pool_table10[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 112.0f;
    s = 272.0f;
    s = 30.0f;
    s = 70.0f;
}
static const u32 fn_8_C038_fzgx_pool_table12[2] = {0xFFFFFF00, 0xFF4040FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.1111111640930176f;
    s = 160.0f;
}
static const u32 fn_8_C038_fzgx_pool_table14[3] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -100.0f;
}
static const u32 fn_8_C038_fzgx_pool_table16[2] = {0xFFFFFF00, 0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 541.0f;
    s = 0.10999999940395355f;
    s = 0.47999998927116394f;
    s = 0.4399999976158142f;
    s = 591.0f;
    s = 289.0f;
}
static const u32 fn_8_C038_fzgx_pool_table18[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_C038_fzgx_pool_table19[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep19(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table19; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_prime20(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 6.5f;
    s = 81.25f;
    s = 26.0f;
    s = 620.0f;
}
static const u32 fn_8_C038_fzgx_pool_table21[1] = {TITLE_COLOR_BYTES(0x00000080)};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C038_fzgx_pool_keep21(void) { const u32 *volatile cp; cp = fn_8_C038_fzgx_pool_table21; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime22(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 448.0f;
    s = -1.0f;
    s = 481.0f;
    s = 641.0f;
    s = 1.5e-5f;
    s = 6e-5f;
    s = 5e-5f;
    d = 90.0;
    d = 60.0;
    d = 30.0;
    s = 0.009f;
    s = -177.0f;
    s = 108.0f;
    s = -0.009f;
    s = -71.0f;
}
#pragma section code_type ".text"

typedef struct TitleCamera {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
} TitleCamera;

typedef struct fn_8_C038_TitleModels {
    u8 pad_0[0x38];
    u32 unk_38;
    u8 pad_3C[4];
    u32 unk_40;
    u8 pad_44[4];
    u32 unk_48;
    u8 pad_4C[4];
    u32 unk_50;
} fn_8_C038_TitleModels;

typedef struct TitleScene {
    u8 pad_0[8];
    fn_8_C038_TitleModels *models;
} TitleScene;

typedef struct TitleScenes {
    uptr pad_0[4];
    TitleScene *unk_10;
    TitleScene *unk_14;
} TitleScenes;

typedef struct fn_8_C038_TitleColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} fn_8_C038_TitleColor;


static inline void draw_part(TitlePart *part, void *model, f32 k, f32 scale) {
    fn_1_56000(1, 7, 1);
    lbl_8006D758();
    lbl_8006E0B4(part->x * k, (part->y - 30.0f) * k, -0.01f);
    mathutil_mtxA_rotate_y(part->angle);
    lbl_8006E14C(scale * part->scale);
    fn_80072558();
    fn_1_556B8(model);
    fn_1_56000(1, 3, 1);
}

static inline void draw_emblem(TitlePart *part, void *model, f32 k, void **a, void **b) {
    lbl_8006D758();
    lbl_8006E0B4(part->x * k, (part->y - 30.0f) * k, -0.01f);
    mathutil_mtxA_rotate_x(0x1000);
    mathutil_mtxA_rotate_y(part->angle);
    lbl_8006E14C(0.001f * part->scale);
    fn_80072558();
    fn_1_14DE80(model, a, b, 1, 1.0f);
    lbl_8006DAEC();
    fn_1_14E054(model, *a, 1, 1.0f);
    lbl_8006DBE4();
    fn_1_14E198(model, *b, 1, 1.0f);
    lbl_8006DC20();
}

static inline void draw_band(void *model, f32 x, f32 y, f32 k) {
    lbl_8006D758();
    lbl_8006E0B4(x * k, y * k, -0.009f);
    lbl_8006E14C(1.5e-5f);
    fn_80072558();
    fn_1_5621C(1.0f, 1.0f, 0.0f, 1.0f);
    fn_1_556B8(model);
    fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
}

#pragma opt_dead_assignments off
void fn_8_C038(void) {
    f32 c;
    f32 sc;
    f32 d;
    TitleCamera camera;
    f32 ortho[4][4];
    f32 projection[7];
    void *shadow;
    void *glow;
    fn_8_C038_TitleColor color;
    void *emblem;
    void *ring0;
    void *ring1;
    void *band;
    void *logo;
    f32 a;
    f32 b;
    f32 x;
    f32 y;
    f32 k;
    s32 n;
    f32 t;

    shadow = 0;
    glow = 0;
    c = (*(TitleCamera *)&lbl_1_data_1E5C0).unk_C;
    a = c;
    a *= 0.7f;
    sc = 0.7f;
    b = (*(TitleCamera *)&lbl_1_data_1E5C0).unk_10 * sc;
    camera = (*(TitleCamera *)&lbl_1_data_1E5C0);
    camera.unk_C = a - b;
    camera.unk_10 = a + b;
    camera.unk_14 = (*(TitleCamera *)&lbl_1_data_1E5C0).unk_14;
    fn_1_F7870(&camera);
    if (lbl_801A66B4 == 5 && (*(TitleScenes *)&lbl_1_bss_38460).unk_10 == 0) {
        return;
    }
    if (lbl_801A66B4 != 5 && (*(TitleScenes *)&lbl_1_bss_38460).unk_14 == 0) {
        return;
    }
    if (lbl_801A66B4 == 5) {
        ring0 = (void *)FZGX_MMU_ADDR((*(TitleScenes *)&lbl_1_bss_38460).unk_10->models->unk_40);
        ring1 = (void *)FZGX_MMU_ADDR((*(TitleScenes *)&lbl_1_bss_38460).unk_10->models->unk_50);
        logo = (void *)FZGX_MMU_ADDR((*(TitleScenes *)&lbl_1_bss_38460).unk_10->models->unk_38);
        band = (void *)FZGX_MMU_ADDR((*(TitleScenes *)&lbl_1_bss_38460).unk_10->models->unk_48);
    } else {
        ring0 = (void *)FZGX_MMU_ADDR((*(TitleScenes *)&lbl_1_bss_38460).unk_14->models->unk_40);
        ring1 = (void *)FZGX_MMU_ADDR((*(TitleScenes *)&lbl_1_bss_38460).unk_14->models->unk_50);
        logo = (void *)FZGX_MMU_ADDR((*(TitleScenes *)&lbl_1_bss_38460).unk_14->models->unk_38);
        band = (void *)FZGX_MMU_ADDR((*(TitleScenes *)&lbl_1_bss_38460).unk_14->models->unk_48);
    }
    GXGetProjectionv(projection);
    C_MTXOrtho(ortho, 0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 100.0f);
    fn_800737E4(ortho, 1);
    lbl_8006D758();
    fn_80072558();
    color = *(fn_8_C038_TitleColor *)fn_8_C038_fzgx_pool_table21;
    fn_8_C7B0(&color, -1.0f, 481.0f, -1.0f, 641.0f);
    TITLE_LOAD_PROJECTION(projection);
    fn_1_A71CC();
    fn_1_A7024(45.0f, fn_1_A6FE8(), 0.001f, 100.0f);
    k = 0.01f / (240.0f / lbl_8006D21C(0x1000));
    if (logo != 0) {
        draw_part(&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_C0, logo, k, 1.5e-5f);
    }
    if (ring0 != 0) {
        draw_part(&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_C, ring0, k, 6e-5f);
    }
    if (ring1 != 0) {
        draw_part(&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_48, ring1, k, 5e-5f);
    }
    if (fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_104 != 0 && fn_8_C038__lbl_8_bss_2C0__fzgx_offset_108 <= 0) {
        emblem = fn_8_C038_fzgx_obj_lbl_8_bss_2BC;
    } else if (fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_104 != 0) {
        n = fn_8_C038__lbl_8_bss_2C0__fzgx_offset_108;
        t = (n - 60) / 30.0f;
        if (n > 90.0) {
            emblem = (n % 10 > 9) ? fn_8_C038_fzgx_obj_lbl_8_bss_2BC : fn_8_C038_fzgx_obj_lbl_8_bss_2B8;
        } else if (n > 60.0) {
            emblem = (n % 10 > 6) ? fn_8_C038_fzgx_obj_lbl_8_bss_2BC : fn_8_C038_fzgx_obj_lbl_8_bss_2B8;
        } else if (n > 30.0) {
            emblem = (n % 10 > 4) ? fn_8_C038_fzgx_obj_lbl_8_bss_2BC : fn_8_C038_fzgx_obj_lbl_8_bss_2B8;
        } else {
            emblem = (n % 10 > 1) ? fn_8_C038_fzgx_obj_lbl_8_bss_2BC : fn_8_C038_fzgx_obj_lbl_8_bss_2B8;
        }
        fn_8_C038__lbl_8_bss_2C0__fzgx_offset_108--;
    } else {
        emblem = fn_8_C038_fzgx_obj_lbl_8_bss_2B8;
    }
    if (emblem != 0) {
        fn_1_56000(1, 7, 1);
        draw_emblem(&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_84, emblem, k, &shadow, &glow);
        fn_1_56000(1, 3, 1);
        draw_emblem(&fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_84, emblem, k, &shadow, &glow);
    }
    if (band != 0) {
        k = 0.009f / (240.0f / lbl_8006D21C(0x1000));
        fn_1_56000(1, 7, 1);
        if (fn_8_C038__lbl_8_bss_2C0__fzgx_offset_100 != 0) {
            draw_band(band, -177.0f, 108.0f, k);
        }
        if (fn_8_C038__fn_8_C038_lbl_8_bss_2C0__fzgx_offset_FC != 0) {
            draw_band(band, -71.0f, 60.0f, k);
        }
        fn_1_56000(1, 3, 1);
    }
    fn_1_A722C();
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_8_C038 */

/* fzgx:begin fn_8_C7B0 */
#include "dolphin/gx.h"

/* Game code writes the pipe through a pointer, which can alias other memory: retail reloads
   the z constant for every vertex, which the named GXWGFifo object would let the compiler skip. */
#define GXPosition3f32(x, y, z) (GX_FIFO_LITERAL_F32(x), GX_FIFO_LITERAL_F32(y), GX_FIFO_LITERAL_F32(z))

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 15.0;
    s = 320.0f;
    s = 640.0f;
    d = 1.0;
    s = 150.0f;
    s = 0.10000000149011612f;
    s = 20.0f;
    s = 0.8333333134651184f;
    d = 4503601774854144.0;
}
static const u32 fn_8_C7B0_fzgx_pool_table2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_8_C7B0_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 1.0f;
    s = 0.5f;
    s = 0.09000000357627869f;
    s = 5.0f;
    s = 255.0f;
}
static const u32 fn_8_C7B0_fzgx_pool_table4[6] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_8_C7B0_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_8_C7B0_fzgx_pool_table6[17] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3C23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_8_C7B0_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 60.0f;
    s = 0.699999988079071f;
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 45.0f;
    s = 0.0010000000474974513f;
    s = 100.0f;
    s = -200.0f;
    s = 120.0f;
    s = 200.0f;
    s = -120.0f;
    s = -0.009999999776482582f;
    s = 10.0f;
    s = -10240.0f;
    s = 1.7999999523162842f;
    s = -1.7999999523162842f;
    s = -20.0f;
    s = -4096.0f;
    s = -2048.0f;
    s = 1.100000023841858f;
    s = -0.5099999904632568f;
    s = 4096.0f;
    s = -1.100000023841858f;
    s = 0.800000011920929f;
}
static const u32 fn_8_C7B0_fzgx_pool_table8[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_8_C7B0_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 345.0f;
    s = 2.0f;
    d = 0.85;
    s = -160.0f;
    s = 90.0f;
}
static const u32 fn_8_C7B0_fzgx_pool_table10[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_8_C7B0_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 112.0f;
    s = 272.0f;
    s = 30.0f;
    s = 70.0f;
}
static const u32 fn_8_C7B0_fzgx_pool_table12[2] = {0xFFFFFF00, 0xFF4040FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_8_C7B0_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.1111111640930176f;
    s = 160.0f;
}
static const u32 fn_8_C7B0_fzgx_pool_table14[3] = {0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_8_C7B0_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -100.0f;
}
static const u32 fn_8_C7B0_fzgx_pool_table16[2] = {0xFFFFFF00, 0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_8_C7B0_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 541.0f;
    s = 0.10999999940395355f;
    s = 0.47999998927116394f;
    s = 0.4399999976158142f;
    s = 591.0f;
    s = 289.0f;
}
static const u32 fn_8_C7B0_fzgx_pool_table18[2] = {0xFFFFFFFF, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_C7B0_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_8_C7B0_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 6.5f;
    s = 81.25f;
    s = 26.0f;
    s = 620.0f;
}
static const u32 fn_8_C7B0__fzgx_pool_table20[1] = {0x00000080};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_8_C7B0__fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime21(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 448.0f;
    s = -1.0f;
    s = 481.0f;
    s = 641.0f;
    s = 1.4999999621068127e-05f;
    s = 5.999999848427251e-05f;
    s = 4.999999873689376e-05f;
}
static const u32 fn_8_C7B0__fzgx_pool_table22[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep22(void) { const u32 *volatile cp; cp = fn_8_C7B0__fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime23(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 90.0;
    d = 60.0;
    d = 30.0;
    s = 0.008999999612569809f;
    s = -177.0f;
    s = 108.0f;
    s = -0.008999999612569809f;
    s = -71.0f;
}
static const u32 fn_8_C7B0__fzgx_pool_table24[1] = {TITLE_COLOR_BYTES(0xFFC80000)};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep24(void) { const u32 *volatile cp; cp = fn_8_C7B0__fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime25(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.0f;
    s = 0.029999999329447746f;
    s = 40.0f;
    s = -0.029999999329447746f;
    s = 5.500000042957254e-05f;
    s = 32768.0f;
    d = 4503599627370496.0;
}
#pragma section code_type ".text"

void fn_8_C7B0(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    u32 loc_8;

    fn_80074918(1, 7, 1);
    fn_80074788(1);
    fn_80074660(0);
    fn_80073678(1);
    fn_80073C6C(0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    fn_80072AB0(0, 0, 0);
    fn_800734A8(0, 255, 255, 4);
    fn_80072C24(0, 15, 15, 15, 2);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 7, 7, 1);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_80072864(2);
    fn_8007245C(512);
    loc_8 = *(u32 *)(arg0);
    fn_800371F8(1, FONT_COLOR_BYTES_AT(&loc_8));
    fn_8003462C(128, 7, 4);
    GXPosition3f32(arg3, arg1, lbl_8_rodata_2FC[0]);
    GXPosition3f32(arg4, arg1, lbl_8_rodata_2FC[0]);
    GXPosition3f32(arg4, arg2, lbl_8_rodata_2FC[0]);
    GXPosition3f32(arg3, arg2, lbl_8_rodata_2FC[0]);
    fn_80074918(1, 3, 1);
}
#undef GXPosition3f32
/* fzgx:end fn_8_C7B0 */

/* fzgx:begin fn_8_C9A8 */


#include "font_color.h"
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *);
#endif

/* Retail reads these strings as lbl_8_data_7E50 + offset; they sit inside lbl_8_data_A01C. */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define C9A8_STR(data, off) ((char *)(data) + (off))
#else
#define C9A8_STR(data, off) ((char *)title_data_A01C_str((off) - 0x21cc))
#endif

void fn_8_C9A8(s32 x, s32 y, f32 alpha) {
    u32 copy;
    u32 color;
    u8 *data = (u8 *)&lbl_8_data_7E50;
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590((0.5f));
    fn_1_495C8(8);
    fn_1_4954C((0.0900000036f));
    fn_1_495A0(alpha);
    fn_1_4965C(4);
    fn_1_49738(fn_1_5233C);
    fn_1_49748((3.0f));
    color = fn_8_C7B0__fzgx_pool_table24[0];
    ((u8 *)&color)[3] = ((255.0f) * alpha);
    copy = color;
    fn_1_49514(FONT_COLOR_BYTES_AT(&copy));
    fn_1_4955C((2.0f), (2.0f));
    fn_1_496FC((x + 100), (y + 240));
    fn_1_4AE0C(C9A8_STR(data, 0x224c));
    fn_1_4955C((2.0f), (2.0f));
    fn_1_496FC((x + 189), (y + 240));
    fn_1_4AE0C(C9A8_STR(data, 0x2254));
    fn_1_4955C((1.0f), (2.0f));
    fn_1_496FC((x + 221), (y + 240));
    fn_1_4AE0C(C9A8_STR(data, 0x2258));
    fn_1_4955C((2.0f), (2.0f));
    fn_1_496FC((x + 269), (y + 240));
    fn_1_4AE0C(C9A8_STR(data, 0x225c));
    fn_1_4955C((1.0f), (2.0f));
    fn_1_496FC((x + 520), (y + 240));
    fn_1_4AE0C(C9A8_STR(data, 0x2268));
}
/* fzgx:end fn_8_C9A8 */

/* fzgx:begin fn_8_CC2C */
struct OperationValue {
    f32 value;
    u8 unk04[0x08];
    f32 delta;
};

struct OperationState {
    u8 unk00[0x54];
    f32 delta;
};

void fn_8_CC2C(struct OperationState *state, struct OperationValue *value) {
    f32 current;
    f32 delta;

    current = value->value;
    value->value = current + (delta = state->delta);
    value->delta = value->delta + delta;
}
/* fzgx:end fn_8_CC2C */

/* fzgx:begin fn_8_CC4C */
struct fn_8_CC4C_lbl_801A66B4 { u32 unk_0; };
struct fn_8_CC4C_lbl_8_rodata_160 {
u8 pad_0[0x20]; f32 unk_20; u8 pad_24[4]; f64 unk_28;
u8 pad_30[4]; f32 unk_34; f32 unk_38; u8 pad_3C[0x7C];
f32 unk_B8; f32 unk_BC; f32 unk_C0; f32 unk_C4;
u8 pad_C8[0xE8]; f32 unk_1B0; u8 pad_1B4[0x38];
f32 unk_1EC; f32 unk_1F0; f32 unk_1F4; f32 unk_1F8; f32 unk_1FC; f64 unk_200;
};
struct fn_8_CC4C_ModelEntry { u32 model; u32 name; };
struct fn_8_CC4C_Models { s32 count; u32 base; struct fn_8_CC4C_ModelEntry *entries; };
struct fn_8_CC4C_lbl_1_bss_38460 { uptr pad_0[4]; struct fn_8_CC4C_Models *unk_10; struct fn_8_CC4C_Models *unk_14; };
struct fn_8_CC4C_lbl_801A66C8 { u32 unk_0; };

extern struct fn_8_CC4C_lbl_801A66C8 lbl_801A66C8;

#pragma opt_propagation off
#pragma opt_lifetimes off
void fn_8_CC4C(u32 x, u32 y) {
uptr model;
#define v2 model
u32 arg1 = y;
u32 arg0 = x;
struct fn_8_CC4C_lbl_8_rodata_160 *p_lbl_8_rodata_160;
u32 v0;
f32 v1;
f32 v3;
f32 v13;
f32 v12;
f32 v11;
f32 v4;
f32 v9;
f32 v5;
u32 v6;
f32 v14;
union { f64 d; struct { u32 hi, lo; } w; } cv0, cv1, cv2;
v0 = (*(struct fn_8_CC4C_lbl_801A66B4 *)&lbl_801A66B4).unk_0;
if ((s32)v0 != 5 || (*(struct fn_8_CC4C_lbl_1_bss_38460 *)&lbl_1_bss_38460).unk_10 != 0) {
if ((s32)v0 == 5 || (*(struct fn_8_CC4C_lbl_1_bss_38460 *)&lbl_1_bss_38460).unk_14 != 0) {
if ((s32)v0 == 5) {
v2 = FZGX_MMU_ADDR((*(struct fn_8_CC4C_lbl_1_bss_38460 *)&lbl_1_bss_38460).unk_10->entries[1].model);
} else {
v2 = FZGX_MMU_ADDR((*(struct fn_8_CC4C_lbl_1_bss_38460 *)&lbl_1_bss_38460).unk_14->entries[1].model);
}
fn_1_56000(1,7,1);
v1 = lbl_8006D21C(4096);
v3 = 240.0f;
v1 = v3 / v1;
v4 = 0.03f / v1;
fn_1_A71CC();
fn_1_A7024(45.0f,fn_1_A6FE8(),0.001f,100.0f);
v1 = (lbl_801A66C8.unk_0 % 40);
v9 = v1 / 40.0f;
lbl_8006D758();
v1 = (s32)(arg0 - 320);
v11 = v1 * v4;
v1 = v11;
v12 = (s32)(arg1 - 240) * v4;
lbl_8006E0B4(v1,v12,-0.03f);
v1 = 40.0f;
v1 = v1 * v9;
v13 = (v1 - 20.0f) * v4;
v1 = v13;
lbl_8006E0B4(v1,v13,0.0f);
mathutil_mtxA_rotate_z(-8192);
v1 = 0.000055f;
lbl_8006E14C(v1);
fn_80072558();
v4 = 32768.0f * v9;
v14 = v4;
v1 = lbl_8006D188((s32)v4);
fn_1_55FF0(v1);
v1 = 0.0f;
fn_1_5621C(v1,v1,v1,1.0f);
fn_1_556B8((void *)v2);
v1 = 1.0f;
fn_1_5621C(v1,v1,v1,v1);
lbl_8006D758();
v1 = v11;
lbl_8006E0B4(v1,v12,-0.03f);
v1 = v13;
lbl_8006E0B4(v1,v13,0.0f);
mathutil_mtxA_rotate_z(-8192);
v1 = 0.00005f;
lbl_8006E14C(v1);
fn_80072558();
v1 = lbl_8006D188((s32)v14);
fn_1_55FF0(v1);
v1 = 1.0f;
fn_1_5621C(v1,v1,0.0f,v1);
fn_1_556B8((void *)v2);
v1 = 1.0f;
fn_1_5621C(v1,v1,v1,v1);
fn_1_A722C();
v1 = 1.0f;
fn_1_55FF0(v1);
fn_1_56000(1,3,1);
}
}
}
#undef v2
#pragma opt_lifetimes reset
#pragma opt_propagation reset
/* fzgx:end fn_8_CC4C */

/* fzgx:begin fn_8_CF58 */
// fn_8_CF58: returns a constant.
int fn_8_CF58(void) {
    return 0;
}
/* fzgx:end fn_8_CF58 */

/* fzgx:begin fn_8_CF60 */
// fn_8_CF60: returns a constant.
int fn_8_CF60(void) {
    return 0;
}
/* fzgx:end fn_8_CF60 */

/* fzgx:begin fn_8_CF68 */
// fn_8_CF68: returns a constant.
int fn_8_CF68(void) {
    return 2;
}
/* fzgx:end fn_8_CF68 */

/* fzgx:begin fn_8_CF70 */
s32 fn_8_CF70(void) {
    fn_1_D0790();
    return 0;
}
/* fzgx:end fn_8_CF70 */

/* fzgx:begin fn_8_CF94 */

void fn_8_CF94(GameTaskHooks *arg0) {
    arg0->unk_A8 = (GameTaskHook)fn_8_CF58;
    arg0->unk_C4 = (GameTaskHook)fn_8_CF68;
    arg0->unk_CC = (GameTaskHook)fn_8_CF60;
    arg0->unk_AC = (GameTaskHook)fn_8_CF70;
    arg0->flags = (arg0->flags | 513);
    arg0->flags = ((arg0->flags | 0x200000) | 256);
    arg0->flags = (arg0->flags | 32768);
    arg0->flags = (arg0->flags | 0x1000000);
    fn_1_5370(1, 0);
}
/* fzgx:end fn_8_CF94 */

/* fzgx:begin fn_8_D020 */
// fn_8_D020: empty in retail (single blr).
void fn_8_D020(void) {
}
/* fzgx:end fn_8_D020 */

/* fzgx:begin fn_8_D024 */
extern u32 lbl_8_bss_544[3];

void fn_8_D024(void) {
    lbl_8_bss_544[0] = 4;
}
/* fzgx:end fn_8_D024 */

/* PAL (GFZP01) code-only regional fragments of rel/title/operation.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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
#include "rel/title/title.h"
struct fn_8_5FD4_Sig_fn_1_F453C_fn_1_F453C_Arg0 { u8 unk_0[1]; };
struct fn_8_5FD4_Sig_fn_1_F453C_fn_1_F453C_Arg1 { u32 unk_0; };
typedef struct {
    f32 x, y, z;
} TitleVec; /* 0x80-byte record read from the title bitstream */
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
inline f32 title_read_f32(void);
void fn_8_5FD4(void);
int fn_8_6558(void);
int fn_8_6560(void);
int fn_8_6568(void);
s32 fn_8_6570(void);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32);
#ifdef __MWERKS__
extern u32 lbl_8_bss_2B4;
#endif
void fn_8_6594(GameTaskHooks *arg0);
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
void fn_8_663C(GameTaskHooks *arg0);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32);
void fn_8_67B0(void);
#undef RD
#undef TITLE_READ
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32);
extern void fn_1_14DBCC(void *);
extern void fn_1_48140(int);
void fn_8_67F8(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void fn_8_68D8(void);
extern u32 fn_1_411A4(u32);
void fn_8_68F4(void);
struct fn_8_69D8_lbl_801A6410 {
    u32 unk_0;
};
void fn_8_69D8(void);
void fn_8_6A50(void);
struct fn_8_6A70_lbl_801A63C0 {
    u32 unk_0;
};
void fn_8_6C50(void);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_6C90_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_6C90_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_6C90_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_6C90_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
#define PF(o) ((o)==0x08 ? 320.0f : (o)==0x0C ? 640.0f : (o)==0x18 ? 150.0f : (o)==0x20 ? 20.0f : (o)==0x24 ? 0.8333333134651184f : (o)==0x34 ? 0.0f : (o)==0x38 ? 1.0f : (o)==0x3C ? 0.5f : (o)==0x40 ? 0.09f : (o)==0x44 ? 5.0f : 255.0f)
#define PD(o) ((o)==0x00 ? 15.0 : 1.0)
#define PU(o) (*(const u32 *)(pool + (o)))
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
FZGX_OWNER(lbl_8_bss_550);
#define fn_8_6C90__fzgx_obj_lbl_8_bss_550 (*(u32 *)(lbl_8_bss_550__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
void fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_8_6C90(void);
#undef PF
#undef PD
#undef PU
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_6F1C_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_6F1C_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_6F1C_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_6F1C_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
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
void fn_8_6F1C(void);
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

#ifdef __MWERKS__

#else
#define fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_43C (*(struct { void *p_0[6]; } *)&lbl_8_data_827C.at_10)
#endif

#ifdef __MWERKS__

#else
#define fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_494 (*(struct { void *p_0[6]; } *)&lbl_8_data_82C0.at_24)
#endif

#ifdef __MWERKS__

#else
#define fn_8_71A8__fzgx_pool_data_lbl_8_data_7E50_4F4 (*(struct { void *p_0[6]; } *)&lbl_8_data_8328.at_1C)
#endif
#pragma section code_type ".fzgxpool"
void fn_8_71A8_fzgx_data_layout_lbl_8_data_7E50(void);
#pragma section code_type ".text"
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_71A8_fzgx_pool_primer1(f64 *d, f32 *f);
__declspec(section ".fzgxpool") void fn_8_71A8_fzgx_pool_primer2(f32 *f, s32 i);
__declspec(section ".fzgxpool") void fn_8_71A8_fzgx_pool_primer3(Color8_71A8 *out);
__declspec(section ".fzgxpool") void fzgx_pool_primer4(f32 *f);
__declspec(section ".fzgxpool") void fn_8_71A8_fzgx_pool_primer5(Color8_71A8 *out); /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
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
FZGX_OWNER(lbl_8_bss_550);
#define fn_8_71A8__fzgx_obj_lbl_8_bss_550 (*(u32 *)(lbl_8_bss_550__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
void fn_8_71A8_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_8_71A8(void);
typedef struct {
    u8 r, g, b, a;
} Color_8_7484; /* Primes the TU literal pool in retail order (lbl_8_rodata_160). */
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




#pragma section code_type ".fzgxpool"
void fzgx_base_order_data(void);
#pragma section code_type ".text"
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_7484_pool_primer(volatile f32 *f, volatile f64 *d, s32 i); /* volatile: prototype of a function the USA TU defines */
__declspec(section ".fzgxpool") void fn_8_7484_pool_primer2(volatile f32 *f, volatile f64 *d, s32 i, Color_8_7484 *c); /* volatile: prototype of a function the USA TU defines */
__declspec(section ".fzgxpool") void fn_8_7484_pool_primer3(Color_8_7484 *c);
void fn_8_7484(void);
typedef struct { u8 r, g, b, a; } Color_8_7734;
#pragma section code_type ".fzgxpool"
void fn_8_7734_primer_a(f64 *o, f32 *p, s32 i);

__declspec(section ".fzgxpool") void fzgx_pool_keep_b0(void); /* fzgx-allow: S2 pool primer sink */
void fn_8_7734_primer_b(f32 *p);

__declspec(section ".fzgxpool") void fzgx_pool_keep_tail(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
void fn_8_7734(void);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_79C0_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_79C0_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_79C0_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_79C0_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */

__declspec(section ".fzgxpool") void fzgx_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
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
void fn_8_79C0(void);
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

#ifdef __MWERKS__

#else
#define fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_738 (*(struct { void *p_0[6]; } *)&lbl_8_data_8578.at_10)
#endif

#ifdef __MWERKS__

#else
#define fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_7B0 (*(struct { void *p_0[6]; } *)&lbl_8_data_85D8.at_28)
#endif

#ifdef __MWERKS__

#else
#define fn_8_7C4C__fzgx_pool_data_lbl_8_data_7E50_824 (*(struct { void *p_0[6]; } *)&lbl_8_data_8644.at_30)
#endif
#pragma section code_type ".fzgxpool"
void fn_8_7C4C_fzgx_data_layout_lbl_8_data_7E50(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_7C4C_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_7C4C_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_7C4C_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_7C4C_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
typedef struct {
    u8 r, g, b, a;
} fn_8_7C4C_Color8; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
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
FZGX_OWNER(lbl_8_bss_550);
#define fn_8_7C4C__fzgx_obj_lbl_8_bss_550 (*(u32 *)(lbl_8_bss_550__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
void fn_8_7C4C_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_8_7C4C(void);
typedef struct { u8 r, g, b, a; } fn_8_7EFC_Color;
#ifdef __MWERKS__
typedef struct { u8 pad[0x854]; const char *a[24]; const char *b[27]; const char *c[11]; } fn_8_7EFC_TextData;
#else
typedef struct { const char **a; const char **b; const char **c; } fn_8_7EFC_TextData;
#endif
#ifdef __MWERKS__
extern void pool_f32(f32);
extern void pool_f64(f64); /* Primers: reproduce the TU's shared literal pool layout (lbl_8_rodata_160). */
#pragma force_active on
#pragma section code_type ".fzgxpool"
void fn_8_7EFC_shared_pool_primer(s32 n);
void fn_8_7EFC_shared_pool_primer_b(void);
void fn_8_7EFC_shared_pool_primer_c(void);
#endif
void fn_8_7EFC(void);
typedef struct { u8 r, g, b, a; } Color8;
#pragma section code_type ".fzgxpool"
void fn_8_81AC_primerA(f64 *d, f32 *f, s32 i);

__declspec(section ".fzgxpool") void fzgx_pool_keep81AC_b0(void); /* fzgx-allow: S2 pool primer sink */
void fn_8_81AC_primerB(f32 *f);

__declspec(section ".fzgxpool") void fzgx_pool_keep81AC_mid(void); /* fzgx-allow: S2 pool primer sink */
void fn_8_81AC_primerC(f32 *f);

__declspec(section ".fzgxpool") void fzgx_pool_keep81AC_tail(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
void fn_8_81AC(void);
typedef struct { u8 r,g,b,a; } fn_8_8440_Color;
#ifdef __MWERKS__
typedef struct { u8 pad[0xa2c]; const char *a[21]; const char *b[11]; const char *c[11]; } fn_8_8440_TextData;
#else
typedef struct { const char **a; const char **b; const char **c; } fn_8_8440_TextData;
#endif
#ifdef __MWERKS__
extern void pool_f32(f32);
extern void pool_f64(f64);
#pragma force_active on
#pragma section code_type ".fzgxpool"
void fn_8_8440_shared_pool_primer(s32 n);
void fn_8_8440_shared_pool_primer_b(void);
void fn_8_8440_shared_pool_primer_c(void);
#endif
void fn_8_8440(void);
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

#ifdef __MWERKS__

#else
#define fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_AD4 (*(struct { void *p_0[6]; } *)&lbl_8_data_891C.at_8)
#endif

#ifdef __MWERKS__

#else
#define fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B24 (*(struct { void *p_0[6]; } *)&lbl_8_data_8958.at_1C)
#endif

#ifdef __MWERKS__

#else
#define fn_8_86FC__fzgx_pool_data_lbl_8_data_7E50_B7C (*(struct { void *p_0[6]; } *)&lbl_8_data_89B0.at_1C)
#endif
#pragma section code_type ".fzgxpool"
void fn_8_86FC_fzgx_data_layout_lbl_8_data_7E50(void);
#pragma section code_type ".text"
#ifdef __MWERKS__
extern void primer_d(f64);
extern void primer_f(f32);
extern void primer_c(fn_8_86FC_Color);
#pragma section code_type ".fzgxpool"
void fn_8_86FC_shared_pool_primer(void);
void fn_8_86FC_shared_pool_primer2(void);
void fn_8_86FC_shared_pool_primer3(void);
void fn_8_86FC_shared_pool_primer4(void);
#pragma section code_type ".text"
#endif
void fn_8_86FC(void);
typedef struct { u8 r, g, b, a; } fn_8_89B8_Color;
#ifdef __MWERKS__
typedef struct {
    u8 pad[0xBA8];
    const char *a[24];
    const char *b[25];
    const char *c[1];
} fn_8_89B8_TextData;
#else
typedef struct { const char **a; const char **b; const char **c; } fn_8_89B8_TextData;
#endif
#ifdef __MWERKS__
extern void primer_d(f64);
extern void primer_f(f32);
extern void fn_8_89B8_primer_c(fn_8_89B8_Color);
#pragma force_active on
#pragma section code_type ".fzgxpool"
void fn_8_89B8_shared_pool_primer(void);
void fn_8_89B8_shared_pool_primer2(void);
void fn_8_89B8_shared_pool_primer3(void);
void fn_8_89B8_shared_pool_primer4(void);
#endif
void fn_8_89B8(void);
void fn_8_8C44(void);
extern void fn_8_5FD4(void);
void fn_8_8C48(void);
struct fn_8_8C80_lbl_801A6410 {
    u32 unk_0;
};
extern void fn_1_469BC(void);
extern u32 fn_1_46EE8(void);
void fn_8_8C80(void);
typedef struct { f32 v[13]; } TitleView;
typedef struct { f32 v[12]; } TitleMtx;
typedef Obj3C30 TitleWork;
typedef struct {
    u8 pad[0x484];
    uptr a;
    void *b, *c, *d, *e, *f, *g;
} TitleMachine;
#if !FZGX_RETAIL_LAYOUT
_Static_assert(__builtin_offsetof(TitleMachine, a) == __builtin_offsetof(CarBody, unk_484), "TitleMachine a");
_Static_assert(__builtin_offsetof(TitleMachine, g) == __builtin_offsetof(CarBody, unk_49C), "TitleMachine g");
_Static_assert(sizeof(CarBody) - __builtin_offsetof(CarBody, unk_4A0) == 0x620 - 0x4A0, "CarBody tail");
void title_machine_load(CarBody *body, const void *snapshot);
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
void fzgx_fn_8_8E00_pool_a(volatile f64 *d, volatile f32 *f, s32 n); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_fn_8_8E00_pool_b(volatile f32 *f); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_fn_8_8E00_pool_c(volatile f32 *f); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_fn_8_8E00_pool_d(void);
#pragma section code_type ".text"
#endif
void fn_8_8E00(void);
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
void fn_8_988C(void);
extern void fn_8_5C54(s32);
void fn_8_9B04(void);
void fn_8_9B40(void);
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
} fn_8_9B44_Sub; /* The TU's own .bss objects, addressed off one section base (lbl_8_bss_2A8). */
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
__declspec(section ".fzgxpool") void fzgx_primer_fn_8_9B44(void);
#pragma section code_type ".fzgxpool"
void fzgx_pool_layout_00(void);

void fzgx_pool_layout_34(void);




void fzgx_pool_layout_AC(void);

#pragma section code_type ".text"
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
} Sprite_8_9FB4; /* Pool primers: fix the TU literal pool's first-use order (dropped at integration). */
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
void fn_8_9FB4_fzgx_bss_layout(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_9FB4_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_9FB4_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_9FB4_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_9FB4_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_9FB4_fzgx_pool_prime5(void);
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

#ifdef __MWERKS__

#else
#define fn_8_A3A4__fzgx_pool_native_lbl_8_data_7E50_description ((const char **)&lbl_8_data_97DC.at_50)
#endif





#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_data_base_prime(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */

__declspec(section ".fzgxpool") void fzgx_pool_keep13(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime14(void);

__declspec(section ".fzgxpool") void fn_8_A3A4_fzgx_pool_keep15(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
extern void fn_1_494DC(s16);
#include "font_color.h"
#ifdef __MWERKS__
extern void fn_1_49514(u32 *);
#endif
void fn_8_A3A4(void);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_8_A954_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
void fn_8_A954(void);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_8_ABBC_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
typedef struct {
    u8 r, g, b, a;
} fn_8_ABBC_Color;
void fn_8_ABBC(void);
struct fn_8_ADF4_sub {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    u8 pad_14[0x28];
}; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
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
__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_bss_prime(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */

__declspec(section ".fzgxpool") void fn_8_ADF4_fzgx_pool_keep15(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime16(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep17(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
typedef struct {
    u8 r, g, b, a;
} fn_8_ADF4_Color;
void fn_8_ADF4(u32 lab_unused0);
struct fn_8_B138_layer {
    u8 pad_0[4];
    f32 unk_4;
    u8 pad_8[4];
    f32 unk_c;
    f32 unk_10;
    u8 pad_14[0x28];
}; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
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
__declspec(section ".fzgxpool") void fn_8_B138_fzgx_bss_prime(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_8_B138_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
inline void fn_8_B138_set_layer(struct fn_8_B138_layer *layer, f32 a, f32 b, f32 c);
void fn_8_B138(void);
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
extern void fn_1_53B14(void *, f32, f32, f32, f32, f32); /* Pool primers: fix the TU literal pool's first-use order (dropped at integration). */
#pragma section RX ".text"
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
void fn_8_B380_fzgx_bss_layout(void);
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



#ifdef __MWERKS__

#else
#define fn_8_B380__fzgx_pool_data_lbl_8_data_7E50_1E50 (*(struct { void *p_0[6]; } *)&lbl_8_data_9C04.at_9C)
#endif


#pragma section code_type ".fzgxpool"
void fn_8_B380_fzgx_data_layout_lbl_8_data_7E50(void);
#pragma section code_type ".text"
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_B380_fzgx_pool_primer1(volatile f32 *f, volatile f64 *d, s32 i); /* volatile: prototype of a function the USA TU defines */
__declspec(section ".fzgxpool") void fn_8_B380_fzgx_pool_primer2(volatile f32 *f, OpColor *c); /* volatile: prototype of a function the USA TU defines */
__declspec(section ".fzgxpool") void fn_8_B380_fzgx_pool_primer3(void);
__declspec(section ".fzgxpool") void fn_8_B380_fzgx_pool_primer5(volatile f32 *f, OpColor *c); /* volatile: prototype of a function the USA TU defines */
__declspec(section ".fzgxpool") void fzgx_pool_primer6(volatile f32 *f, volatile f64 *d, OpColor *c); /* volatile: prototype of a function the USA TU defines */
__declspec(section ".fzgxpool") void fzgx_pool_primer7(void);
inline void op_update_banner(OpSprite *banner);
#undef dur
#undef timer
#undef fade
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_B840_fzgx_pool_prime17(void);
#pragma section code_type ".text"
extern void fn_1_53B14(void *, f32, f32, f32, f32, f32);
typedef struct { u8 r, g, b, a; } fn_8_B840_TitleColor;
void fn_8_B840(void);
void fn_8_BAEC(void);
void fn_8_BC04(void);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_BD08_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_BD08_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_BD08_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_BD08_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */

__declspec(section ".fzgxpool") void fn_8_BD08_fzgx_pool_keep19(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_BD08_fzgx_pool_prime20(void);

__declspec(section ".fzgxpool") void fn_8_BD08_fzgx_pool_keep21(void); /* fzgx-allow: S2 pool primer sink */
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
void fn_8_BD08(void);
typedef struct TitlePart {
    s16 angle;
    u8 pad_2[2];
    f32 scale;
    u8 pad_8[4];
    f32 x;
    f32 y;
    u8 pad_14[0x28];
} TitlePart; /* The TU's own .bss objects, addressed off one section base (lbl_8_bss_2A8). */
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
void fn_8_C038_fzgx_bss_layout(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep19(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_prime20(void);

__declspec(section ".fzgxpool") void fn_8_C038_fzgx_pool_keep21(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime22(void);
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
inline void draw_part(TitlePart *part, void *model, f32 k, f32 scale);
inline void draw_emblem(TitlePart *part, void *model, f32 k, void **a, void **b);
inline void draw_band(void *model, f32 x, f32 y, f32 k);
void fn_8_C038(void);
#include "dolphin/gx.h"
#define GXPosition3f32(x, y, z) (GX_FIFO_LITERAL_F32(x), GX_FIFO_LITERAL_F32(y), GX_FIFO_LITERAL_F32(z))
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fn_8_C7B0_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime19(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime21(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep22(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime23(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep24(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime25(void);
#pragma section code_type ".text"
#undef GXPosition3f32
#include "font_color.h"
#ifdef __MWERKS__
extern void fn_1_49514(u32 *);
#endif
void fn_8_C9A8(s32 x, s32 y, f32 alpha);
struct OperationValue {
    f32 value;
    u8 unk04[0x08];
    f32 delta;
};
struct OperationState {
    u8 unk00[0x54];
    f32 delta;
};
void fn_8_CC2C(struct OperationState *state, struct OperationValue *value);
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
void fn_8_CC4C(u32 x, u32 y);
#undef v2
int fn_8_CF58(void);
int fn_8_CF60(void);
int fn_8_CF68(void);
s32 fn_8_CF70(void);
void fn_8_CF94(GameTaskHooks *arg0);
void fn_8_D020(void);
extern u32 lbl_8_bss_544[3];
void fn_8_D024(void);

/* fzgx:begin fn_8_9B04 */
void fn_8_9B04(void) {
    fn_80008BA8((void *)TITLE_OPERATION.unk_8, (void *)TITLE_OPERATION.unk_13C[0], TITLE_OPERATION.unk_25C[0]);
    fn_8_5C54(1);
}
/* fzgx:end fn_8_9B04 */

/* fzgx:begin fn_8_9B40 */
void fn_8_9B40(void) {
}
/* fzgx:end fn_8_9B40 */

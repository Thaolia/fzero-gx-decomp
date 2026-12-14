/* PAL (GFZP01) code-only regional fragments of rel/title/title.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "rel/main_rel/task_pool.h"
#include "rel/main_rel/memcard_card.h"
#include "fzgx_interior.h"
#ifndef __MWERKS__
/* ghost_state.h: ghost.c's .bss block is one object, lbl_1_bss_7B180 */
#include "rel/main_rel/ghost_state.h"
#endif
#define REL_TITLE_GLOBALS_H
#define lbl_8_bss_0 _title_h_lbl_8_bss_0
#include "rel/title/title.h"
#include "rel/main_rel/game_mode.h"
#undef lbl_8_bss_0
#ifdef __MWERKS__
extern u8 lbl_8_bss_0[];
#endif
#include "rel/title/title_state.h"
extern u8 lbl_8_bss_2A8[];
#include "rel/title/operation_state.h"
#include "rel/main_rel/static_disp_record.h"
#include "rel/title/title_data_views.h"
extern u8 lbl_1_bss_58[0x2c];
#ifdef __MWERKS__
extern u8 lbl_1_bss_7C850[0xc];
#else
#define lbl_1_bss_7C850 (*(u8 (*)[0xc])&GHOST_BSS.unk_16D0)
#endif
extern u8 lbl_1_bss_7EFD8[]; /* the real object holds a pointer at 0xA4 (0x158 bytes on LP64: pad and widened pointer); title reads only below it */
extern u8 lbl_1_bss_8B3A0[0x14c + (sizeof(void *) > 4 ? 12 : 0)];
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
extern s16 lbl_1_bss_968;
extern s16 lbl_1_bss_96A;
#endif
extern u32 lbl_1_bss_970;
extern u8 lbl_1_bss_9F8[0x50];
#include "font.h"
extern const FontDrawPacket lbl_1_rodata_26F8;
extern u32 lbl_801A63C0;
extern int lbl_801A6410;
extern u32 lbl_801A66A0;
extern s32 lbl_801A66B4;
#ifdef __MWERKS__
extern u8 lbl_8_rodata_0[0xC2C];
#else
extern const f32 lbl_8_rodata_0[2];
#endif
extern f32 lbl_8_rodata_C;
extern uptr lbl_1_bss_7167C;
extern uptr lbl_1_bss_71680;
extern uptr lbl_1_bss_71684;
#ifdef __MWERKS__
extern s16 lbl_1_bss_964;
#endif
extern void fn_1_3CF0(void *, u32);
extern void fn_1_479F0(s16);
extern void fn_8_AA8(void);
extern void fn_8_B7C(void);
extern void fn_1_A8F78(void);
extern void fn_1_3CC4(void);
extern void fn_1_407C(void);
extern void fn_1_37E98(void);
extern void fn_1_41A8(void);
extern void fn_1_47A60(s16);
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
#endif
extern uptr lbl_1_bss_71688;
extern uptr lbl_1_bss_7168C;
extern void fn_80005E0C(void);
extern void fn_1_A1360(void);
extern void fn_1_48140(int);
extern void fn_1_A1364(void);
extern const f32 lbl_8_rodata_8;
extern s32 fn_1_A66FC(uptr);
extern s32 lbl_1_bss_7180C;
extern u32 fn_1_426C(u32);
extern void fn_8_69D8(void);
extern void fn_8_6C50(void);
extern u32 fn_8_D024(void);
extern u32 fn_8_D5F4(void);
extern char lbl_1_bss_198[];
extern u8 *fn_1_36AD0(void);
extern void fn_1_3F02C(void (*)(void *));
extern void fn_1_F47A0(u32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_80008BEC(void *, int, u32);
#include "rel/main_rel/game_task.h"
extern void fn_8_6594(GameTaskHooks *arg0);
extern void fn_8_67B0(void);
extern void fn_1_F4794(u16);
extern u32 fn_1_D0790(void);
extern void fn_8_8C80(void);
#include "font.h"
#include "rel/title/data/lbl_8_data_318.h"
struct TitleRodata {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8 padC[0x20];
    f32 unk2c;
    f32 unk30;
    f32 unk34;
};
struct FzgxCopy88 { u32 words[sizeof(FontDrawPacket) / 4]; };
/* fn_8_1C90 and the TitleRodata readers read the TU's literal pool through views based at
   lbl_8_rodata_0; the data unit defines its words as separate objects, so outside MWCC each member
   names its own object instead of relying on their link order. */
#ifdef __MWERKS__
#define TITLE_POOL(p, m) p->m
#else
#define TITLE_POOL(p, m) TITLE_POOL_##m
extern const f32 lbl_8_rodata_1C;
extern const f32 lbl_8_rodata_20;
extern const f32 lbl_8_rodata_24;
extern const f32 lbl_8_rodata_28;
extern const f32 lbl_8_rodata_2C;
extern const f32 lbl_8_rodata_30;
extern const f32 lbl_8_rodata_34;
#define TITLE_POOL_unk_0 lbl_8_rodata_0[0]
#define TITLE_POOL_unk0 lbl_8_rodata_0[0]
#define TITLE_POOL_unk_4 lbl_8_rodata_0[1]
#define TITLE_POOL_unk4 lbl_8_rodata_0[1]
#define TITLE_POOL_unk_8 lbl_8_rodata_8
#define TITLE_POOL_unk8 lbl_8_rodata_8
#define TITLE_POOL_unk_C lbl_8_rodata_C
#define TITLE_POOL_unk_1C lbl_8_rodata_1C
#define TITLE_POOL_unk_20 lbl_8_rodata_20
#define TITLE_POOL_unk_24 lbl_8_rodata_24
#define TITLE_POOL_unk_28 lbl_8_rodata_28
#define TITLE_POOL_unk_2C lbl_8_rodata_2C
#define TITLE_POOL_unk_30 lbl_8_rodata_30
#define TITLE_POOL_unk_34 lbl_8_rodata_34
#define TITLE_POOL_unk2c lbl_8_rodata_2C
#define TITLE_POOL_unk30 lbl_8_rodata_30
#define TITLE_POOL_unk34 lbl_8_rodata_34
#endif
extern u8 lbl_1_bss_9C8[];
extern u8 lbl_801A66B8;
extern u8 lbl_801A66BA;
extern s32 fn_1_4CAC(void);
extern void fn_1_4A00(s32, u8, void *);
extern int fn_1_3F038(void);
extern void fn_1_52070(u32);
extern void fn_1_52088(void);
extern u16 fn_1_486C4(u32);
extern u16 fn_1_48690(u32);
extern void fn_8_68F4(void);
extern void fn_8_6A70(void);
extern void fn_8_D034(void);
extern int fn_8_6558(void);
extern int fn_8_6560(void);
extern int fn_8_6568(void);
extern s32 fn_8_6570(void);
extern void fn_1_14D728(void *, uptr);
extern u32 fn_1_3F8C0(void);
extern void *fn_1_4630(u32, u32, void *, u32);
extern void fn_80006E10(const char *);
extern u32 fn_80008E84(u32);
extern s32 fn_1_4C10(void);
extern u32 fn_1_5370(s8, u32);
extern s32 fn_1_3FC38(void);
extern void fn_1_A5EFC(void);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_3EB78(u8, u8 *, u8 *, u32 *);
extern void fn_1_3EFF0(void (*)(void *), u8);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern uptr fn_1_435C(uptr value);
extern void *fn_1_45D0(int, s32, const char *, int);
extern void fn_1_47F74(s32 index);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32 value);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern u32 fn_1_7BA08(u16 maxLights, u16 maxSpecs, u16 maxSets);
extern void fn_1_7BA48(u8 *buf);
extern u32 fn_1_F453C(void *arg0, void *arg1, u32 arg2);
extern char *strcpy(char *dst, const char *src);
extern void fn_8_784(GameTaskHooks *arg0);

extern void fn_8_954(void);
struct _prolog_lbl_801A6410 {
    u32 unk_0;
};
struct _prolog_lbl_1_bss_960 {
    s16 unk_0;
};
struct _prolog_lbl_1_bss_58 {
    u8 pad_0[0x1C];
    u32 unk_1C;
};
struct _prolog_lbl_1_bss_8B3A0 {
    u8 pad_0[0x9E];
    u8 unk_9E;
};
void _prolog(void);
struct fn_8_954_lbl_1_bss_9C8 {
    u8 pad_0[0xA];
    s8 unk_A;
};
struct fn_8_954_lbl_1_bss_9F8 {
    u8 pad_0[8];
    u16 unk_8;
};
struct fn_8_954_lbl_1_bss_8B3A0 {
    u8 pad_0[0x94];
    u32 unk_94;
    u8 pad_98[6];
    u8 unk_9E;
};
inline s32 check_input(struct fn_8_954_lbl_1_bss_9F8 *unused,
                             struct fn_8_954_lbl_1_bss_9C8 *unused2, s32 unused3);
void fn_8_954(void);
void fn_8_AA8(void);
extern u8 lbl_801A66B9;
extern void fn_1_4FEC(void);
extern void fn_1_C3378(void);
extern void fn_1_F7A20(void);
void _epilog(void);
typedef u32 (*fn_8_B7C_Fn0)(void);
struct fn_8_B7C_lbl_8_data_318_0_E16 {
    u8 *pad_0;
    void (*unk_4)(void);
    void (*unk_8)(void);
    void (*unk_C)(void);
};
void fn_8_B7C(void);
void fn_8_BD8(void);
void fn_8_BDC(void);
void fn_8_BE0(void);
typedef struct TitleColor {
    u8 r, g, b, a;
} TitleColor; /* one declaration per callee for the whole unit */
extern void fn_1_3EF08(u8);
extern void fn_1_3EF8C(u8);
extern void fn_1_41104(u32);
extern s32 fn_1_465D0(char *, s32);
extern void fn_1_49514(TitleColor);
extern void fn_1_49528(TitleColor);
extern void fn_1_495C8(u8);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_4D4C8(TitleColor, f32, f32);
extern void fn_1_4FEC(void);
extern void fn_1_52070(u32);
extern void fn_1_52088(void);
extern void fn_1_7B084(int, int);
extern void fn_1_9A958(int, int);
extern void fn_1_C3378(void);
extern void fn_1_F7A20(void);
extern TitleColor fn_800081C8(TitleColor, TitleColor, f32);
extern void fn_8006CE1C(f32);
extern void fn_8_1394(void);
extern f32 fn_8_1FB0(f32 arg0);
extern void fn_8_2124(u32 arg0, u8 *arg1, f32 arg2);
extern void fn_8_2660(f32 arg0, f32 arg1, f32 arg2);
#include "rel/title/data/lbl_8_data_200.h"
#include "rel/title/data/lbl_8_data_318.h"
#include "rel/title/data/lbl_8_data_6C4.h"
#include "font.h"
extern char lbl_8_data_0[4];
extern char lbl_8_data_4[12];
extern char lbl_8_data_10[12];
extern char lbl_8_data_1C[11];
extern char lbl_8_data_28[11];
extern char lbl_8_data_34[5];
extern char lbl_8_data_3C[5];
extern char lbl_8_data_44[8];
extern char lbl_8_data_4C[6];
extern char lbl_8_data_54[11];
extern char lbl_8_data_60[14];
extern char lbl_8_data_70[15];
extern char lbl_8_data_80[7];
extern char lbl_8_data_88[5];
extern char lbl_8_data_90[11];
extern char lbl_8_data_9C[11];
extern char lbl_8_data_A8[14];
extern char lbl_8_data_B8[6];
extern char lbl_8_data_C0[9];
extern char lbl_8_data_CC[12];
extern char lbl_8_data_D8[15];
extern char lbl_8_data_E8[7];
extern char lbl_8_data_F0[10];
extern char lbl_8_data_FC[12];
extern char lbl_8_data_108[15];
extern char lbl_8_data_118[8];
extern char lbl_8_data_120[11];
extern char lbl_8_data_12C[7];
extern char lbl_8_data_134[10];
extern char lbl_8_data_140[14];
extern char lbl_8_data_150[9];
extern char lbl_8_data_15C[11];
extern char lbl_8_data_168[8];
extern char lbl_8_data_170[18];
extern char lbl_8_data_184[13];
extern char lbl_8_data_194[15];
extern char lbl_8_data_1A4[10];
extern char lbl_8_data_1B0[11];
extern char lbl_8_data_1BC[14];
extern char lbl_8_data_1CC[8];
extern char lbl_8_data_1D4[12];
extern char lbl_8_data_1E0[7];
extern char lbl_8_data_1E8[5];
extern char lbl_8_data_1F0[6];
extern char lbl_8_data_1F8[6];
#pragma explicit_zero_data on
char lbl_8_data_0[4] __attribute__((aligned(8))) = "NON";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4[12] __attribute__((aligned(4))) = "MASTER RECV";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_10[12] __attribute__((aligned(8))) = "MASTER SEND";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1C[11] __attribute__((aligned(4))) = "SLAVE SEND";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_28[11] __attribute__((aligned(8))) = "SLAVE RECV";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_34[5] __attribute__((aligned(4))) = "INIT";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3C[5] __attribute__((aligned(4))) = "TEST";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_44[8] __attribute__((aligned(4))) = "TESTEND";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4C[6] __attribute__((aligned(4))) = "SETUP";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_54[11] __attribute__((aligned(4))) = "SETUP_DONE";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_60[14] __attribute__((aligned(8))) = "SETUP_COUNTER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_70[15] __attribute__((aligned(8))) = "SETUP_CNT_DONE";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_80[7] __attribute__((aligned(8))) = "UNLINK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_88[5] __attribute__((aligned(8))) = "COIN";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_90[11] __attribute__((aligned(8))) = "ENTRY_WAIT";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_9C[11] __attribute__((aligned(4))) = "CHALLENGER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_A8[14] __attribute__((aligned(8))) = "CHALLENGER_OK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_B8[6] __attribute__((aligned(8))) = "ENTRY";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_C0[9] __attribute__((aligned(8))) = "ENTRY_OK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_CC[12] __attribute__((aligned(4))) = "SINGLECHECK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_D8[15] __attribute__((aligned(8))) = "SINGLECHECK_OK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_E8[7] __attribute__((aligned(8))) = "COURSE";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_F0[10] __attribute__((aligned(8))) = "COURSE_OK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_FC[12] __attribute__((aligned(4))) = "COURSE_DATA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_108[15] __attribute__((aligned(8))) = "COURSE_DATA_OK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_118[8] __attribute__((aligned(8))) = "MACHINE";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_120[11] __attribute__((aligned(8))) = "MACHINE_OK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_12C[7] __attribute__((aligned(4))) = "CONFIG";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_134[10] __attribute__((aligned(4))) = "CONFIG_OK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_140[14] __attribute__((aligned(8))) = "COUNTERADJUST";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_150[9] __attribute__((aligned(8))) = "LINKWAIT";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_15C[11] __attribute__((aligned(4))) = "LINKWAITOK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_168[8] __attribute__((aligned(8))) = "LINKSEL";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_170[18] __attribute__((aligned(8))) = "LINKDELIVERYSTART";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_184[13] __attribute__((aligned(4))) = "LINKDELIVERY";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_194[15] __attribute__((aligned(4))) = "LINKDELIVERYOK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1A4[10] __attribute__((aligned(4))) = "LINKSELOK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1B0[11] __attribute__((aligned(8))) = "COURSEVIEW";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1BC[14] __attribute__((aligned(4))) = "COURSEVIEW_OK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1CC[8] __attribute__((aligned(4))) = "LINKREQ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1D4[12] __attribute__((aligned(4))) = "LINKSTANDBY";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1E0[7] __attribute__((aligned(8))) = "LINKOK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1E8[5] __attribute__((aligned(8))) = "LINK";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1F0[6] __attribute__((aligned(8))) = "PAUSE";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1F8[6] __attribute__((aligned(8))) = "ERROR";
#pragma explicit_zero_data reset
extern char lbl_8_data_2B4[5];
extern char lbl_8_data_2BC[8];
extern char lbl_8_data_2C4[6];
extern char lbl_8_data_2CC[5];
extern char lbl_8_data_2D4[5];
extern char lbl_8_data_2DC[5];
extern char lbl_8_data_2E4[8];
extern char lbl_8_data_2EC[10];
extern char lbl_8_data_108[];
extern char lbl_8_data_10[];
extern char lbl_8_data_118[];
extern char lbl_8_data_120[];
extern char lbl_8_data_12C[];
extern char lbl_8_data_134[];
extern char lbl_8_data_140[];
extern char lbl_8_data_150[];
extern char lbl_8_data_15C[];
extern char lbl_8_data_168[];
extern char lbl_8_data_170[];
extern char lbl_8_data_184[];
extern char lbl_8_data_194[];
extern char lbl_8_data_1A4[];
extern char lbl_8_data_1B0[];
extern char lbl_8_data_1BC[];
extern char lbl_8_data_1CC[];
extern char lbl_8_data_1C[];
extern char lbl_8_data_1D4[];
extern char lbl_8_data_1E0[];
extern char lbl_8_data_1E8[];
extern char lbl_8_data_1F0[];
extern char lbl_8_data_1F8[];
extern char lbl_8_data_28[];
extern char lbl_8_data_34[];
extern char lbl_8_data_3C[];
extern char lbl_8_data_44[];
extern char lbl_8_data_4C[];
extern char lbl_8_data_4[];
extern char lbl_8_data_54[];
extern char lbl_8_data_60[];
extern char lbl_8_data_70[];
extern char lbl_8_data_80[];
extern char lbl_8_data_88[];
extern char lbl_8_data_90[];
extern char lbl_8_data_9C[];
extern char lbl_8_data_A8[];
extern char lbl_8_data_B8[];
extern char lbl_8_data_C0[];
extern char lbl_8_data_CC[];
extern char lbl_8_data_D8[];
extern char lbl_8_data_E8[];
extern char lbl_8_data_F0[];
extern char lbl_8_data_FC[];
#pragma explicit_zero_data on
Data_lbl_8_data_200 lbl_8_data_200 __attribute__((aligned(8))) = {
    (u8 *)&lbl_8_data_0,
    (u8 *)&lbl_8_data_4,
    (u8 *)&lbl_8_data_10,
    (u8 *)&lbl_8_data_1C,
    (u8 *)&lbl_8_data_28,
    (u8 *)&lbl_8_data_34,
    (u8 *)&lbl_8_data_3C,
    (u8 *)&lbl_8_data_44,
    (u8 *)&lbl_8_data_4C,
    (u8 *)&lbl_8_data_54,
    (u8 *)&lbl_8_data_60,
    (u8 *)&lbl_8_data_70,
    (u8 *)&lbl_8_data_80,
    (u8 *)&lbl_8_data_88,
    (u8 *)&lbl_8_data_90,
    (u8 *)&lbl_8_data_9C,
    (u8 *)&lbl_8_data_A8,
    (u8 *)&lbl_8_data_B8,
    (u8 *)&lbl_8_data_C0,
    (u8 *)&lbl_8_data_CC,
    (u8 *)&lbl_8_data_D8,
    (u8 *)&lbl_8_data_E8,
    (u8 *)&lbl_8_data_F0,
    (u8 *)&lbl_8_data_FC,
    (u8 *)&lbl_8_data_108,
    (u8 *)&lbl_8_data_118,
    (u8 *)&lbl_8_data_120,
    (u8 *)&lbl_8_data_12C,
    (u8 *)&lbl_8_data_134,
    (u8 *)&lbl_8_data_140,
    (u8 *)&lbl_8_data_150,
    (u8 *)&lbl_8_data_15C,
    (u8 *)&lbl_8_data_168,
    (u8 *)&lbl_8_data_170,
    (u8 *)&lbl_8_data_184,
    (u8 *)&lbl_8_data_194,
    (u8 *)&lbl_8_data_1A4,
    (u8 *)&lbl_8_data_1B0,
    (u8 *)&lbl_8_data_1BC,
    (u8 *)&lbl_8_data_1CC,
    (u8 *)&lbl_8_data_1D4,
    (u8 *)&lbl_8_data_1E0,
    (u8 *)&lbl_8_data_1E8,
    (u8 *)&lbl_8_data_1F0,
    (u8 *)&lbl_8_data_1F8
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2B4[5] __attribute__((aligned(4))) = "prog";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2BC[8] __attribute__((aligned(4))) = "memcard";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2C4[6] __attribute__((aligned(4))) = "title";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2CC[5] __attribute__((aligned(4))) = "demo";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2D4[5] __attribute__((aligned(4))) = "menu";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2DC[5] __attribute__((aligned(4))) = "logo";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2E4[8] __attribute__((aligned(4))) = "warning";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2EC[10] __attribute__((aligned(4))) = "operation";
#pragma explicit_zero_data reset
extern char lbl_8_data_2F8[7];
#pragma explicit_zero_data on
char lbl_8_data_2F8[7] __attribute__((aligned(8))) = "rating";
#pragma explicit_zero_data reset
extern char lbl_8_data_300[5];
#pragma explicit_zero_data on
char lbl_8_data_300[5] __attribute__((aligned(8))) = "card";
#pragma explicit_zero_data reset
extern char lbl_8_data_308[8];
#pragma explicit_zero_data on
char lbl_8_data_308[8] __attribute__((aligned(8))) = "ranking";
#pragma explicit_zero_data reset
extern char lbl_8_data_310[6];
#pragma explicit_zero_data on
char lbl_8_data_310[6] __attribute__((aligned(8))) = "movie";
#pragma explicit_zero_data reset
extern u8 lbl_8_data_434[0x44];
extern char lbl_8_data_2B4[];
extern char lbl_8_data_2BC[];
extern char lbl_8_data_2C4[];
extern char lbl_8_data_2CC[];
extern char lbl_8_data_2D4[];
extern char lbl_8_data_2DC[];
extern char lbl_8_data_2E4[];
extern char lbl_8_data_2EC[];
extern char lbl_8_data_2F8[];
extern char lbl_8_data_300[];
extern char lbl_8_data_308[];
extern char lbl_8_data_310[];
extern void fn_8_1304(void);
extern void fn_8_1344(void);
extern void fn_8_1C08(void);
extern void fn_8_1C0C(void);
extern void fn_8_1C10(void);
extern void fn_8_1C14(void);
extern void fn_8_1C18(void);
extern void fn_8_1C90(void);
extern void fn_8_1F64(void);
extern void fn_8_1F74(void);
extern void fn_8_2120(void);
extern void fn_8_25F8(void);
extern void fn_8_4E8C(void);
extern void fn_8_4E90(void);
extern void fn_8_4F64(void);
extern void fn_8_516C(void);
extern void fn_8_520C(void);
extern void fn_8_5210(void);
extern void fn_8_5214(void);
extern void fn_8_5218(void);
extern void fn_8_530C(void);
extern void fn_8_5514(void);
extern void fn_8_55CC(void);
extern void fn_8_5608(void);
extern void fn_8_5810(void);
extern void fn_8_5B44(void);
extern void fn_8_5C4C(void);
extern void fn_8_5C50(void);
extern void fn_8_BD8(void);
extern void fn_8_BDC(void);
extern void fn_8_BE0(void);
extern void fn_8_BE4(void);
extern void fn_8_EC4(void);
#pragma explicit_zero_data on
Data_lbl_8_data_318 lbl_8_data_318 __attribute__((aligned(8))) = {
    (u8 *)&lbl_8_data_2B4,
    fn_8_1F74,
    (void (*)(void))fn_8_1FB0,
    fn_8_2120,
    (u8 *)&lbl_8_data_2BC,
    fn_8_25F8,
    (void (*)(void))fn_8_2660,
    fn_8_4E8C,
    (u8 *)&lbl_8_data_2C4,
    fn_8_1C18,
    fn_8_1C90,
    fn_8_1F64,
    (u8 *)&lbl_8_data_2CC,
    fn_8_1344,
    (void (*)(void))fn_8_1394,
    fn_8_1C08,
    (u8 *)&lbl_8_data_2D4,
    fn_8_1C0C,
    fn_8_1C10,
    fn_8_1C14,
    (u8 *)&lbl_8_data_2DC,
    fn_8_BE4,
    fn_8_EC4,
    fn_8_1304,
    (u8 *)&lbl_8_data_2E4,
    fn_8_BD8,
    fn_8_BDC,
    fn_8_BE0,
    (u8 *)&lbl_8_data_2EC,
    fn_8_4E90,
    fn_8_4F64,
    fn_8_516C,
    (u8 *)&lbl_8_data_2F8,
    fn_8_520C,
    fn_8_5210,
    fn_8_5214,
    (u8 *)&lbl_8_data_300,
    fn_8_5218,
    fn_8_530C,
    fn_8_5514,
    (u8 *)&lbl_8_data_308,
    fn_8_55CC,
    fn_8_5608,
    fn_8_5810,
    (u8 *)&lbl_8_data_310,
    fn_8_5B44,
    fn_8_5C4C,
    fn_8_5C50,
    TITLE_HALF_WORDS(0x2B200000U),
    TITLE_HALF_WORDS(0x012C0006U),
    TITLE_TEXT_WORD(0x4E494E54U),
    TITLE_TEXT_WORD(0x454E444FU),
    0x00000000U,
    TITLE_TEXT_WORD(0x414D5553U),
    TITLE_TEXT_WORD(0x454D454EU),
    TITLE_TEXT_WORD(0x54205649U),
    TITLE_TEXT_WORD(0x53494F4EU),
    0x00000000U,
    TITLE_TEXT_WORD(0x462D5A45U),
    TITLE_TEXT_WORD(0x524F2066U),
    TITLE_TEXT_WORD(0x6F722047U),
    TITLE_TEXT_WORD(0x43000000U),
    TITLE_TEXT_WORD(0x57454C43U),
    TITLE_TEXT_WORD(0x4F4D4520U),
    TITLE_TEXT_WORD(0x544F0000U),
    TITLE_TEXT_WORD(0x4F564552U),
    TITLE_TEXT_WORD(0x20323030U),
    TITLE_TEXT_WORD(0x306B6D2FU),
    TITLE_TEXT_WORD(0x6820574FU),
    TITLE_TEXT_WORD(0x524C4421U),
    0x00000000U
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 lbl_8_data_434[0x44] __attribute__((aligned(4))) = {
    0x74U, 0x69U, 0x74U, 0x6CU, 0x65U, 0x2EU, 0x63U, 0x00U, 0x76U, 0x65U, 0x68U, 0x69U, 0x63U, 0x6CU, 0x65U, 0x2FU, 0x25U, 0x73U, 0x5FU, 0x65U, 0x2EU, 0x61U, 0x72U, 0x63U, 0x2EU, 0x6CU, 0x7AU, 0x00U, 0x6DU, 0x6FU, 0x76U, 0x69U, 0x65U, 0x2FU, 0x73U, 0x74U, 0x6FU, 0x72U, 0x79U, 0x30U, 0x30U, 0x2EU, 0x74U, 0x78U, 0x74U, 0x00U, 0x00U, 0x00U, 0x6DU, 0x6FU, 0x76U, 0x69U, 0x65U, 0x2FU, 0x73U, 0x74U, 0x6FU, 0x72U, 0x79U, 0x30U, 0x31U, 0x41U, 0x2EU, 0x74U, 0x78U, 0x74U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset
u8 lbl_8_data_478[0x1B] = "vehicle/vehicle_sel.arc.lz"; /* Retail reaches the title strings as lbl_8_data_0 + offset; they are separate objects. */
struct Prng {
    u32 unk0;
};
struct fn_8_BE4_Bss58 {
    u8 unk0[0x15];
    u8 unk15;
};
#ifdef __MWERKS__
extern s16 lbl_1_bss_966;
#endif
extern u8 lbl_801A66BA;
extern u32 fn_1_4706C(void);
extern void fn_1_46A60(void);
extern void fn_1_47E54(s32);
extern void fn_1_7FFF0(void);
extern void fn_1_8001C(void);
extern void *fn_1_7F518(s16, void *, s32);
extern int sprintf(char *, const char *, ...);
extern void fn_1_4100C(void);
extern void fn_1_A1340(void);
void fn_8_BE4(void);
extern char lbl_8_data_4D0[12];
extern char lbl_8_data_4DC[32];
extern char lbl_8_data_4FC[12];
extern char lbl_8_data_508[28];
extern char lbl_8_data_524[12];
extern char lbl_8_data_530[24];
extern char lbl_8_data_548[16];
extern char lbl_8_data_558[20];
extern char lbl_8_data_56C[16];
extern char lbl_8_data_57C[28];
extern char lbl_8_data_598[20];
extern char lbl_8_data_5AC[20];
extern char lbl_8_data_5C0[20];
extern char lbl_8_data_5D4[32];
extern char lbl_8_data_5F4[12];
extern char lbl_8_data_600[24];
extern char lbl_8_data_618[12];
extern char lbl_8_data_624[24];
extern char lbl_8_data_63C[20];
extern char lbl_8_data_650[28];
extern char lbl_8_data_66C[16];
extern char lbl_8_data_67C[12];
extern char lbl_8_data_688[20];
extern char lbl_8_data_69C[24];
extern char lbl_8_data_6B4[16];
extern char lbl_8_data_778[77];
extern char lbl_8_data_7C8[11];
extern char lbl_8_data_7D4[11];
extern char lbl_8_data_7E0[11];
extern char lbl_8_data_7EC[11];
extern char lbl_8_data_7F8[108];
extern char lbl_8_data_864[66];
extern char lbl_8_data_8A8[16];
extern char lbl_8_data_8B8[16];
extern char lbl_8_data_8C8[16];
extern char lbl_8_data_8D8[16];
extern char lbl_8_data_8E8[96];
extern char lbl_8_data_948[111];
extern char lbl_8_data_9B8[10];
extern char lbl_8_data_9C4[10];
extern char lbl_8_data_9D0[10];
extern char lbl_8_data_9DC[10];
extern char lbl_8_data_9E8[232];
extern char lbl_8_data_AD0[88];
extern char lbl_8_data_B28[12];
extern char lbl_8_data_B34[12];
extern char lbl_8_data_B40[12];
extern char lbl_8_data_B4C[12];
extern char lbl_8_data_B58[104];
extern char lbl_8_data_BC0[52];
extern char lbl_8_data_BF4[23];
extern char lbl_8_data_C0C[23];
extern char lbl_8_data_C24[23];
extern char lbl_8_data_C3C[23];
extern char lbl_8_data_C54[40];
extern char lbl_8_data_C7C[48];
extern char lbl_8_data_CAC[23];
extern char lbl_8_data_CC4[23];
extern char lbl_8_data_CDC[23];
extern char lbl_8_data_CF4[23];
extern char lbl_8_data_D0C[40];
extern char lbl_8_data_D34[48];
extern char lbl_8_data_D64[23];
extern char lbl_8_data_D7C[23];
extern char lbl_8_data_D94[23];
extern char lbl_8_data_DAC[23];
extern char lbl_8_data_DC4[48];
extern char lbl_8_data_DF4[48];
extern char lbl_8_data_E24[25];
extern char lbl_8_data_E40[25];
extern char lbl_8_data_E5C[25];
extern char lbl_8_data_E78[25];
extern char lbl_8_data_E94[40];
extern char lbl_8_data_EBC[52];
extern char lbl_8_data_EF0[25];
extern char lbl_8_data_F0C[25];
extern char lbl_8_data_F28[25];
extern char lbl_8_data_F44[25];
extern char lbl_8_data_F60[44];
extern char lbl_8_data_F8C[68];
extern char lbl_8_data_FD0[30];
extern char lbl_8_data_FF0[30];
extern char lbl_8_data_1010[30];
extern char lbl_8_data_1030[30];
extern char lbl_8_data_1050[68];
extern char lbl_8_data_1094[68];
extern char lbl_8_data_10D8[30];
extern char lbl_8_data_10F8[30];
extern char lbl_8_data_1118[30];
extern char lbl_8_data_1138[30];
extern char lbl_8_data_1158[68];
extern char lbl_8_data_119C[48];
extern char lbl_8_data_11CC[30];
extern char lbl_8_data_11EC[30];
extern char lbl_8_data_120C[30];
extern char lbl_8_data_122C[30];
extern char lbl_8_data_124C[48];
extern char lbl_8_data_127C[68];
extern char lbl_8_data_12C0[32];
extern char lbl_8_data_12E0[32];
extern char lbl_8_data_1300[32];
extern char lbl_8_data_1320[32];
extern char lbl_8_data_1340[68];
extern char lbl_8_data_1384[68];
extern char lbl_8_data_13C8[32];
extern char lbl_8_data_13E8[32];
extern char lbl_8_data_1408[32];
extern char lbl_8_data_1428[32];
extern char lbl_8_data_1448[68];
extern char lbl_8_data_148C[32];
extern char lbl_8_data_14AC[14];
extern char lbl_8_data_14BC[14];
extern char lbl_8_data_14CC[14];
extern char lbl_8_data_14DC[14];
extern char lbl_8_data_14EC[28];
extern char lbl_8_data_1508[20];
extern char lbl_8_data_151C[14];
extern char lbl_8_data_152C[14];
extern char lbl_8_data_153C[14];
extern char lbl_8_data_154C[14];
extern char lbl_8_data_155C[16];
extern char lbl_8_data_156C[52];
extern char lbl_8_data_15A0[24];
extern char lbl_8_data_15B8[24];
extern char lbl_8_data_15D0[24];
extern char lbl_8_data_15E8[24];
extern char lbl_8_data_1600[52];
extern char lbl_8_data_1634[52];
extern char lbl_8_data_1668[24];
extern char lbl_8_data_1680[24];
extern char lbl_8_data_1698[24];
extern char lbl_8_data_16B0[24];
extern char lbl_8_data_16C8[52];
extern char lbl_8_data_16FC[32];
extern char lbl_8_data_171C[24];
extern char lbl_8_data_1734[24];
extern char lbl_8_data_174C[24];
extern char lbl_8_data_1764[24];
extern char lbl_8_data_177C[36];
extern char lbl_8_data_17A0[52];
extern char lbl_8_data_17D4[26];
extern char lbl_8_data_17F0[26];
extern char lbl_8_data_180C[26];
extern char lbl_8_data_1828[26];
extern char lbl_8_data_1844[48];
extern char lbl_8_data_1874[56];
extern char lbl_8_data_18AC[26];
extern char lbl_8_data_18C8[26];
extern char lbl_8_data_18E4[26];
extern char lbl_8_data_1900[26];
extern char lbl_8_data_191C[56];
extern char lbl_8_data_1954[64];
extern char lbl_8_data_1994[30];
extern char lbl_8_data_19B4[30];
extern char lbl_8_data_19D4[30];
extern char lbl_8_data_19F4[30];
extern char lbl_8_data_1A14[64];
extern char lbl_8_data_1A54[60];
extern char lbl_8_data_1A90[30];
extern char lbl_8_data_1AB0[30];
extern char lbl_8_data_1AD0[30];
extern char lbl_8_data_1AF0[30];
extern char lbl_8_data_1B10[64];
extern char lbl_8_data_1B50[60];
extern char lbl_8_data_1B8C[30];
extern char lbl_8_data_1BAC[30];
extern char lbl_8_data_1BCC[30];
extern char lbl_8_data_1BEC[30];
extern char lbl_8_data_1C0C[68];
extern char lbl_8_data_1C50[64];
extern char lbl_8_data_1C90[32];
extern char lbl_8_data_1CB0[32];
extern char lbl_8_data_1CD0[32];
extern char lbl_8_data_1CF0[32];
extern char lbl_8_data_1D10[60];
extern char lbl_8_data_1D4C[64];
extern char lbl_8_data_1D8C[32];
extern char lbl_8_data_1DAC[32];
extern char lbl_8_data_1DCC[32];
extern char lbl_8_data_1DEC[32];
extern char lbl_8_data_1E0C[64];
extern char lbl_8_data_1E4C[44];
extern char lbl_8_data_1E78[23];
extern char lbl_8_data_1E90[23];
extern char lbl_8_data_1EA8[23];
extern char lbl_8_data_1EC0[23];
extern char lbl_8_data_1ED8[44];
extern char lbl_8_data_1F04[92];
extern char lbl_8_data_1F60[23];
extern char lbl_8_data_1F78[23];
extern char lbl_8_data_1F90[23];
extern char lbl_8_data_1FA8[23];
extern char lbl_8_data_1FC0[108];
extern char lbl_8_data_202C[48];
extern char lbl_8_data_205C[16];
extern char lbl_8_data_206C[16];
extern char lbl_8_data_207C[16];
extern char lbl_8_data_208C[16];
extern char lbl_8_data_209C[56];
extern char lbl_8_data_20D4[84];
extern char lbl_8_data_2128[19];
extern char lbl_8_data_213C[19];
extern char lbl_8_data_2150[19];
extern char lbl_8_data_2164[19];
extern char lbl_8_data_2178[72];
extern char lbl_8_data_21C0[66];
extern char lbl_8_data_2204[16];
extern char lbl_8_data_2214[16];
extern char lbl_8_data_2224[16];
extern char lbl_8_data_2234[16];
extern char lbl_8_data_2244[68];
extern char lbl_8_data_2288[55];
extern char lbl_8_data_22C0[17];
extern char lbl_8_data_22D4[17];
extern char lbl_8_data_22E8[17];
extern char lbl_8_data_22FC[17];
extern char lbl_8_data_2310[68];
extern char lbl_8_data_2354[55];
extern char lbl_8_data_238C[15];
extern char lbl_8_data_239C[15];
extern char lbl_8_data_23AC[15];
extern char lbl_8_data_23BC[15];
extern char lbl_8_data_23CC[68];
extern char lbl_8_data_2410[94];
extern char lbl_8_data_2470[13];
extern char lbl_8_data_2480[13];
extern char lbl_8_data_2490[13];
extern char lbl_8_data_24A0[13];
extern char lbl_8_data_24B0[88];
extern char lbl_8_data_2508[60];
extern char lbl_8_data_2544[13];
extern char lbl_8_data_2554[13];
extern char lbl_8_data_2564[13];
extern char lbl_8_data_2574[13];
extern char lbl_8_data_2584[88];
extern char lbl_8_data_25DC[94];
extern char lbl_8_data_263C[17];
extern char lbl_8_data_2650[17];
extern char lbl_8_data_2664[17];
extern char lbl_8_data_2678[17];
extern char lbl_8_data_268C[108];
extern char lbl_8_data_26F8[38];
extern char lbl_8_data_2720[18];
extern char lbl_8_data_2734[18];
extern char lbl_8_data_2748[18];
extern char lbl_8_data_275C[18];
extern char lbl_8_data_2770[60];
extern char lbl_8_data_27AC[7];
extern char lbl_8_data_27B4[11];
extern char lbl_8_data_27C0[11];
extern char lbl_8_data_27CC[11];
extern char lbl_8_data_27D8[11];
extern char lbl_8_data_27E4[12];
extern char lbl_8_data_27F0[7];
extern char lbl_8_data_27F8[11];
extern char lbl_8_data_2804[11];
extern char lbl_8_data_2810[11];
extern char lbl_8_data_281C[11];
extern char lbl_8_data_2828[12];
extern char lbl_8_data_2834[4];
extern char lbl_8_data_2838[8];
extern char lbl_8_data_2840[8];
extern char lbl_8_data_2848[8];
extern char lbl_8_data_2850[8];
extern char lbl_8_data_2858[8];
extern char lbl_8_data_2860[3];
extern char lbl_8_data_2864[8];
extern char lbl_8_data_286C[8];
extern char lbl_8_data_2874[8];
extern char lbl_8_data_287C[8];
extern char lbl_8_data_2884[8];
extern char lbl_8_data_288C[58];
extern char lbl_8_data_28C8[18];
extern char lbl_8_data_28DC[18];
extern char lbl_8_data_28F0[18];
extern char lbl_8_data_2904[18];
extern char lbl_8_data_2918[64];
extern char lbl_8_data_2958[400];
extern char lbl_8_data_2AE8[10];
extern char lbl_8_data_2AF4[10];
extern char lbl_8_data_2B00[10];
extern char lbl_8_data_2B0C[10];
extern char lbl_8_data_2B18[592];
extern char lbl_8_data_2D68[228];
extern char lbl_8_data_2E4C[10];
extern char lbl_8_data_2E58[10];
extern char lbl_8_data_2E64[10];
extern char lbl_8_data_2E70[10];
extern char lbl_8_data_2E7C[348];
extern char lbl_8_data_2FD8[400];
extern char lbl_8_data_3168[13];
extern char lbl_8_data_3178[13];
extern char lbl_8_data_3188[13];
extern char lbl_8_data_3198[13];
extern char lbl_8_data_31A8[592];
extern char lbl_8_data_33F8[227];
extern char lbl_8_data_34DC[20];
extern char lbl_8_data_34F0[20];
extern char lbl_8_data_3504[20];
extern char lbl_8_data_3518[20];
extern char lbl_8_data_352C[348];
extern char lbl_8_data_3688[82];
extern char lbl_8_data_36DC[20];
extern char lbl_8_data_36F0[20];
extern char lbl_8_data_3704[20];
extern char lbl_8_data_3718[20];
extern char lbl_8_data_372C[96];
extern char lbl_8_data_378C[38];
extern char lbl_8_data_37B4[21];
extern char lbl_8_data_37CC[21];
extern char lbl_8_data_37E4[21];
extern char lbl_8_data_37FC[21];
extern char lbl_8_data_3814[60];
extern char lbl_8_data_3850[49];
extern char lbl_8_data_3884[13];
extern char lbl_8_data_3894[13];
extern char lbl_8_data_38A4[13];
extern char lbl_8_data_38B4[13];
extern char lbl_8_data_38C4[64];
extern char lbl_8_data_3904[21];
extern char lbl_8_data_391C[18];
extern char lbl_8_data_3930[18];
extern char lbl_8_data_3944[18];
extern char lbl_8_data_3958[18];
extern char lbl_8_data_396C[28];
extern char lbl_8_data_3988[8];
extern char lbl_8_data_3990[11];
extern char lbl_8_data_399C[11];
extern char lbl_8_data_39A8[11];
extern char lbl_8_data_39B4[11];
extern char lbl_8_data_39C0[12];
extern char lbl_8_data_39CC[55];
extern char lbl_8_data_3A04[16];
extern char lbl_8_data_3A14[16];
extern char lbl_8_data_3A24[16];
extern char lbl_8_data_3A34[16];
extern char lbl_8_data_3A44[68];
extern char lbl_8_data_3A88[44];
extern char lbl_8_data_3AB4[15];
extern char lbl_8_data_3AC4[15];
extern char lbl_8_data_3AD4[15];
extern char lbl_8_data_3AE4[15];
extern char lbl_8_data_3AF4[56];
extern char lbl_8_data_3B2C[61];
extern char lbl_8_data_3B6C[13];
extern char lbl_8_data_3B7C[13];
extern char lbl_8_data_3B8C[13];
extern char lbl_8_data_3B9C[13];
extern char lbl_8_data_3BAC[68];
extern char lbl_8_data_3BF0[85];
extern char lbl_8_data_3C48[16];
extern char lbl_8_data_3C58[16];
extern char lbl_8_data_3C68[16];
extern char lbl_8_data_3C78[16];
extern char lbl_8_data_3C88[68];
extern char lbl_8_data_3CCC[70];
extern char lbl_8_data_3D14[11];
extern char lbl_8_data_3D20[11];
extern char lbl_8_data_3D2C[11];
extern char lbl_8_data_3D38[11];
extern char lbl_8_data_3D44[84];
extern char lbl_8_data_3D98[51];
extern char lbl_8_data_3DCC[11];
extern char lbl_8_data_3DD8[11];
extern char lbl_8_data_3DE4[11];
extern char lbl_8_data_3DF0[11];
extern char lbl_8_data_3DFC[52];
extern char lbl_8_data_3E30[53];
extern char lbl_8_data_3E68[11];
extern char lbl_8_data_3E74[11];
extern char lbl_8_data_3E80[11];
extern char lbl_8_data_3E8C[11];
extern char lbl_8_data_3E98[52];
extern char lbl_8_data_3ECC[52];
extern char lbl_8_data_3F00[11];
extern char lbl_8_data_3F0C[11];
extern char lbl_8_data_3F18[11];
extern char lbl_8_data_3F24[11];
extern char lbl_8_data_3F30[52];
extern char lbl_8_data_3F64[53];
extern char lbl_8_data_3F9C[11];
extern char lbl_8_data_3FA8[11];
extern char lbl_8_data_3FB4[11];
extern char lbl_8_data_3FC0[11];
extern char lbl_8_data_3FCC[52];
extern char lbl_8_data_4000[57];
extern char lbl_8_data_403C[16];
extern char lbl_8_data_404C[16];
extern char lbl_8_data_405C[16];
extern char lbl_8_data_406C[16];
extern char lbl_8_data_407C[40];
extern char lbl_8_data_40A4[46];
extern char lbl_8_data_40D4[18];
extern char lbl_8_data_40E8[18];
extern char lbl_8_data_40FC[18];
extern char lbl_8_data_4110[18];
extern char lbl_8_data_4124[60];
extern char lbl_8_data_4160[58];
extern char lbl_8_data_419C[13];
extern char lbl_8_data_41AC[13];
extern char lbl_8_data_41BC[13];
extern char lbl_8_data_41CC[13];
extern char lbl_8_data_41DC[60];
extern char lbl_8_data_4218[39];
extern char lbl_8_data_4240[14];
extern char lbl_8_data_4250[14];
extern char lbl_8_data_4260[14];
extern char lbl_8_data_4270[14];
extern char lbl_8_data_4280[68];
extern char lbl_8_data_42C4[61];
extern char lbl_8_data_4304[15];
extern char lbl_8_data_4314[15];
extern char lbl_8_data_4324[15];
extern char lbl_8_data_4334[15];
extern char lbl_8_data_4344[64];
extern char lbl_8_data_4384[53];
extern char lbl_8_data_43BC[15];
extern char lbl_8_data_43CC[15];
extern char lbl_8_data_43DC[15];
extern char lbl_8_data_43EC[15];
extern char lbl_8_data_43FC[40];
extern char lbl_8_data_4424[15];
extern char lbl_8_data_4434[15];
extern char lbl_8_data_4444[15];
extern char lbl_8_data_4454[15];
extern char lbl_8_data_4464[15];
extern char lbl_8_data_4474[15];
extern char lbl_8_data_4484[11];
extern char lbl_8_data_4490[13];
extern char lbl_8_data_44A0[13];
extern char lbl_8_data_44B0[13];
extern char lbl_8_data_44C0[13];
extern char lbl_8_data_44D0[11];
extern char lbl_8_data_44DC[16];
extern char lbl_8_data_44EC[13];
extern char lbl_8_data_44FC[13];
extern char lbl_8_data_450C[13];
extern char lbl_8_data_451C[13];
extern char lbl_8_data_452C[16];
extern char lbl_8_data_453C[13];
extern char lbl_8_data_454C[13];
extern char lbl_8_data_455C[13];
extern char lbl_8_data_456C[13];
extern char lbl_8_data_457C[13];
extern char lbl_8_data_458C[13];
extern char lbl_8_data_459C[81];
extern char lbl_8_data_45F0[11];
extern char lbl_8_data_45FC[11];
extern char lbl_8_data_4608[11];
extern char lbl_8_data_4614[11];
extern char lbl_8_data_4620[104];
extern char lbl_8_data_4688[81];
extern char lbl_8_data_46DC[11];
extern char lbl_8_data_46E8[11];
extern char lbl_8_data_46F4[11];
extern char lbl_8_data_4700[11];
extern char lbl_8_data_470C[104];
extern char lbl_8_data_4774[44];
extern char lbl_8_data_47A0[15];
extern char lbl_8_data_47B0[15];
extern char lbl_8_data_47C0[15];
extern char lbl_8_data_47D0[15];
extern char lbl_8_data_47E0[44];
extern char lbl_8_data_480C[48];
extern char lbl_8_data_483C[16];
extern char lbl_8_data_484C[16];
extern char lbl_8_data_485C[16];
extern char lbl_8_data_486C[16];
extern char lbl_8_data_487C[52];
extern char lbl_8_data_48B0[152];
extern char lbl_8_data_4948[23];
extern char lbl_8_data_4960[23];
extern char lbl_8_data_4978[23];
extern char lbl_8_data_4990[23];
extern char lbl_8_data_49A8[140];
extern char lbl_8_data_4A34[66];
extern char lbl_8_data_4A78[23];
extern char lbl_8_data_4A90[23];
extern char lbl_8_data_4AA8[23];
extern char lbl_8_data_4AC0[23];
extern char lbl_8_data_4AD8[80];
extern char lbl_8_data_4B28[116];
extern char lbl_8_data_4B9C[4];
extern char lbl_8_data_4BA0[4];
extern char lbl_8_data_4BA4[4];
extern char lbl_8_data_4BA8[4];
extern char lbl_8_data_4BAC[188];
extern char lbl_8_data_4C68[117];
extern char lbl_8_data_4CE0[4];
extern char lbl_8_data_4CE4[4];
extern char lbl_8_data_4CE8[4];
extern char lbl_8_data_4CEC[4];
extern char lbl_8_data_4CF0[92];
extern char lbl_8_data_4D4C[5];
extern char lbl_8_data_4D54[9];
extern char lbl_8_data_4D60[9];
extern char lbl_8_data_4D6C[9];
extern char lbl_8_data_4D78[9];
extern char lbl_8_data_4D84[8];
extern char lbl_8_data_4D8C[5];
extern char lbl_8_data_4D94[11];
extern char lbl_8_data_4DA0[11];
extern char lbl_8_data_4DAC[11];
extern char lbl_8_data_4DB8[11];
extern char lbl_8_data_4DC4[8];
extern char lbl_8_data_4DCC[6];
extern char lbl_8_data_4DD4[10];
extern char lbl_8_data_4DE0[10];
extern char lbl_8_data_4DEC[10];
extern char lbl_8_data_4DF8[10];
extern char lbl_8_data_4E04[12];
extern char lbl_8_data_4E10[7];
extern char lbl_8_data_4E18[11];
extern char lbl_8_data_4E24[11];
extern char lbl_8_data_4E30[11];
extern char lbl_8_data_4E3C[11];
extern char lbl_8_data_4E48[12];
extern char lbl_8_data_4E54[7];
extern char lbl_8_data_4E5C[11];
extern char lbl_8_data_4E68[11];
extern char lbl_8_data_4E74[11];
extern char lbl_8_data_4E80[11];
extern char lbl_8_data_4E8C[12];
extern char lbl_8_data_4E98[6];
extern char lbl_8_data_4EA0[10];
extern char lbl_8_data_4EAC[10];
extern char lbl_8_data_4EB8[10];
extern char lbl_8_data_4EC4[10];
extern char lbl_8_data_4ED0[12];
extern char lbl_8_data_4EDC[7];
extern char lbl_8_data_4EE4[11];
extern char lbl_8_data_4EF0[11];
extern char lbl_8_data_4EFC[11];
extern char lbl_8_data_4F08[11];
extern char lbl_8_data_4F14[12];
extern char lbl_8_data_4F20[5];
extern char lbl_8_data_4F28[9];
extern char lbl_8_data_4F34[9];
extern char lbl_8_data_4F40[9];
extern char lbl_8_data_4F4C[9];
extern char lbl_8_data_4F58[8];
extern char lbl_8_data_4F60[323];
extern char lbl_8_data_50A4[4];
extern char lbl_8_data_50A8[4];
extern char lbl_8_data_50AC[4];
extern char lbl_8_data_50B0[4];
extern char lbl_8_data_50B4[368];
extern char lbl_8_data_5224[67];
extern char lbl_8_data_5268[4];
extern char lbl_8_data_526C[4];
extern char lbl_8_data_5270[4];
extern char lbl_8_data_5274[4];
extern char lbl_8_data_5278[68];
extern char lbl_8_data_52BC[68];
extern char lbl_8_data_5300[4];
extern char lbl_8_data_5304[4];
extern char lbl_8_data_5308[4];
extern char lbl_8_data_530C[4];
extern char lbl_8_data_5310[72];
extern char lbl_8_data_5358[53];
extern char lbl_8_data_5390[4];
extern char lbl_8_data_5394[4];
extern char lbl_8_data_5398[4];
extern char lbl_8_data_539C[4];
extern char lbl_8_data_53A0[88];
extern char lbl_8_data_53F8[5];
extern char lbl_8_data_5400[4];
extern char lbl_8_data_5404[4];
extern char lbl_8_data_5408[4];
extern char lbl_8_data_540C[4];
extern char lbl_8_data_5410[8];
extern char lbl_8_data_5418[5];
extern char lbl_8_data_5420[4];
extern char lbl_8_data_5424[4];
extern char lbl_8_data_5428[4];
extern char lbl_8_data_542C[4];
extern char lbl_8_data_5430[8];
extern char lbl_8_data_5438[5];
extern char lbl_8_data_5440[4];
extern char lbl_8_data_5444[4];
extern char lbl_8_data_5448[4];
extern char lbl_8_data_544C[4];
extern char lbl_8_data_5450[8];
extern char lbl_8_data_5458[6];
extern char lbl_8_data_5460[4];
extern char lbl_8_data_5464[4];
extern char lbl_8_data_5468[4];
extern char lbl_8_data_546C[4];
extern char lbl_8_data_5470[8];
extern char lbl_8_data_5478[52];
extern char lbl_8_data_54AC[4];
extern char lbl_8_data_54B0[4];
extern char lbl_8_data_54B4[4];
extern char lbl_8_data_54B8[4];
extern char lbl_8_data_54BC[84];
extern char lbl_8_data_5510[83];
extern char lbl_8_data_5564[4];
extern char lbl_8_data_5568[4];
extern char lbl_8_data_556C[4];
extern char lbl_8_data_5570[4];
extern char lbl_8_data_5574[76];
extern char lbl_8_data_55C0[7];
extern char lbl_8_data_55C8[4];
extern char lbl_8_data_55CC[4];
extern char lbl_8_data_55D0[4];
extern char lbl_8_data_55D4[4];
extern char lbl_8_data_55D8[12];
extern char lbl_8_data_55E4[64];
extern char lbl_8_data_5624[18];
extern char lbl_8_data_5638[18];
extern char lbl_8_data_564C[18];
extern char lbl_8_data_5660[18];
extern char lbl_8_data_5674[220];
extern char lbl_8_data_5750[121];
extern char lbl_8_data_57CC[13];
extern char lbl_8_data_57DC[13];
extern char lbl_8_data_57EC[13];
extern char lbl_8_data_57FC[13];
extern char lbl_8_data_580C[224];
extern char lbl_8_data_58EC[111];
extern char lbl_8_data_595C[18];
extern char lbl_8_data_5970[18];
extern char lbl_8_data_5984[18];
extern char lbl_8_data_5998[18];
extern u8 lbl_8_data_59AC[4];
extern char lbl_8_data_59B0[166];
extern char lbl_8_data_5A58[13];
extern char lbl_8_data_5A68[13];
extern char lbl_8_data_5A78[13];
extern char lbl_8_data_5A88[13];
extern u8 lbl_8_data_5A98[4];
extern char lbl_8_data_5A9C[168];
extern char lbl_8_data_5B44[13];
extern char lbl_8_data_5B54[13];
extern char lbl_8_data_5B64[13];
extern char lbl_8_data_5B74[13];
extern char lbl_8_data_5B84[184];
extern char lbl_8_data_5C3C[38];
extern char lbl_8_data_5C64[13];
extern char lbl_8_data_5C74[13];
extern char lbl_8_data_5C84[13];
extern char lbl_8_data_5C94[13];
extern char lbl_8_data_5CA4[48];
extern char lbl_8_data_5CD4[70];
extern char lbl_8_data_5D1C[13];
extern char lbl_8_data_5D2C[13];
extern char lbl_8_data_5D3C[13];
extern char lbl_8_data_5D4C[13];
extern char lbl_8_data_5D5C[104];
extern char lbl_8_data_5DC4[53];
extern char lbl_8_data_5DFC[13];
extern char lbl_8_data_5E0C[13];
extern char lbl_8_data_5E1C[13];
extern char lbl_8_data_5E2C[13];
extern char lbl_8_data_5E3C[72];
extern char lbl_8_data_5E84[42];
extern char lbl_8_data_5EB0[20];
extern char lbl_8_data_5EC4[20];
extern char lbl_8_data_5ED8[20];
extern char lbl_8_data_5EEC[20];
extern char lbl_8_data_5F00[48];
extern char lbl_8_data_5F30[18];
extern char lbl_8_data_5F44[15];
extern char lbl_8_data_5F54[15];
extern char lbl_8_data_5F64[15];
extern char lbl_8_data_5F74[15];
extern char lbl_8_data_5F84[12];
extern char lbl_8_data_5F90[19];
extern char lbl_8_data_5FA4[18];
extern char lbl_8_data_5FB8[18];
extern char lbl_8_data_5FCC[18];
extern char lbl_8_data_5FE0[18];
extern char lbl_8_data_5FF4[32];
extern char lbl_8_data_6014[26];
extern char lbl_8_data_6030[20];
extern char lbl_8_data_6044[20];
extern char lbl_8_data_6058[20];
extern char lbl_8_data_606C[20];
extern char lbl_8_data_6080[36];
extern char lbl_8_data_60A4[32];
extern char lbl_8_data_60C4[15];
extern char lbl_8_data_60D4[15];
extern char lbl_8_data_60E4[15];
extern char lbl_8_data_60F4[15];
extern char lbl_8_data_6104[20];
extern char lbl_8_data_6118[49];
extern char lbl_8_data_614C[20];
extern char lbl_8_data_6160[20];
extern char lbl_8_data_6174[20];
extern char lbl_8_data_6188[20];
extern char lbl_8_data_619C[36];
extern char lbl_8_data_61C0[13];
extern char lbl_8_data_61D0[16];
extern char lbl_8_data_61E0[16];
extern char lbl_8_data_61F0[16];
extern char lbl_8_data_6200[16];
extern char lbl_8_data_6210[16];
extern char lbl_8_data_6220[44];
extern char lbl_8_data_624C[20];
extern char lbl_8_data_6260[20];
extern char lbl_8_data_6274[20];
extern char lbl_8_data_6288[20];
extern char lbl_8_data_629C[52];
extern Obj_8_data_62D0 lbl_8_data_62D0;
extern char lbl_8_data_6D68[79];
extern u8 lbl_8_data_6DB8[4];
extern char lbl_8_data_6E48[64];
extern char lbl_8_data_6EDC[29];
extern char lbl_8_data_6F3C[484];
extern char lbl_8_data_7218[59];
extern char lbl_8_data_7288[58];
extern char lbl_8_data_7330[42];
extern char lbl_8_data_73B0[68];
extern char lbl_8_data_7494[54];
extern char lbl_8_data_7524[54];
extern char lbl_8_data_75B4[101];
extern char lbl_8_data_76B8[98];
extern char lbl_8_data_77B8[145];
extern char lbl_8_data_7918[44];
extern char lbl_8_data_7998[72];
extern char lbl_8_data_7A30[68];
extern char lbl_8_data_7AC8[40];
extern char lbl_8_data_7B40[32];
extern char lbl_8_data_7B90[50];
#pragma explicit_zero_data on
u8 fzgx_gap_lbl_8_data_4D0[56] = {1};  /* stands for the strings / literals the other functions of the TU put here */
char lbl_8_data_4D0[12] __attribute__((aligned(8))) = "\203Z\203\214\203N\203^\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DC[32] __attribute__((aligned(4))) = "\203f\203t\203H\203\213\203g\203Z\203\214\203N\203^\202\311\223\374\202\350\202\334\202\267\000"
    "\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4FC[12] __attribute__((aligned(4))) = "\203Z\203\214\203N\203^2\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_508[28] __attribute__((aligned(8))) = "\203Z\203J\203\223\203h\203Z\203\214\203N\203^\202\311\223\374\202\350\202\334\202\267\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_524[12] __attribute__((aligned(4))) = "AC\203Z\203\214\203N\203^\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_530[24] __attribute__((aligned(8))) = "AC\203Z\203\214\203N\203^\202\311\223\374\202\350\202\334\202\267\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_548[16] __attribute__((aligned(8))) = "\203\200\201[\203r\201[\203e\203X\203g\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_558[20] __attribute__((aligned(8))) = "\203\200\201[\203r\201[\202\360\202\335\202\334\202\267\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_56C[16] __attribute__((aligned(4))) = "\203J\203X\203^\203}\203C\203Y\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_57C[28] __attribute__((aligned(4))) = "\203J\203X\203^\203}\203C\203Y\202\360\202\250\202\261\202\310\202\242\202\334\202\267\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_598[20] __attribute__((aligned(8))) = "\202\255\202\351\202\334\202\242\202\353Change\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5AC[20] __attribute__((aligned(4))) = "\216\324\202\314\220F\202\360\225\317\202\246\202\334\202\267\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5C0[20] __attribute__((aligned(8))) = "\203X\203g\201[\203\212\201[\203\202\201[\203h\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5D4[32] __attribute__((aligned(4))) = "\203X\203g\201[\203\212\201[\203\202\201[\203h\202\360\202\315\202\266\202\337\202\334\202\267"
    "\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5F4[12] __attribute__((aligned(4))) = "\203\212\203v\203\214\203C\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_600[24] __attribute__((aligned(8))) = "\203\212\203v\203\214\203C\212\323\217\334\203\202\201[\203h\202\305\202\267\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_618[12] __attribute__((aligned(8))) = "\203I\203v\203V\203\207\203\223\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_624[24] __attribute__((aligned(4))) = "\203Q\201[\203\200\202\314\220\335\222\350\202\360\225\317\202\246\202\334\202\267\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_63C[20] __attribute__((aligned(4))) = "\203p\203C\203\215\203b\203g\203\202\201[\203h\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_650[28] __attribute__((aligned(8))) = "\203p\203C\203\215\203b\203g\203\202\201[\203h\202\311\223\374\202\350\202\334\202\267\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_66C[16] __attribute__((aligned(4))) = "\225\\\217\262\221\344\203\202\201[\203h\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_67C[12] __attribute__((aligned(4))) = "\225\\\217\262\221\344\202\305\202\267\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_688[20] __attribute__((aligned(8))) = "\203C\203\223\203^\203r\203\205\201[\203\202\201[\203h\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_69C[24] __attribute__((aligned(4))) = "\203C\203\223\203^\203r\203\205\201[\203\202\201[\203h\202\305\202\267\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6B4[16] __attribute__((aligned(4))) = "\203e\203X\203g\203\202\201[\203h\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
Data_lbl_8_data_6C4 lbl_8_data_6C4 __attribute__((aligned(4))) = {
    TITLE_TEXT_WORD(0x83658358U),
    TITLE_TEXT_WORD(0x83678382U),
    TITLE_TEXT_WORD(0x815B8368U),
    TITLE_TEXT_WORD(0x82C993FCU),
    TITLE_TEXT_WORD(0x82E882DCU),
    TITLE_TEXT_WORD(0x82B70000U),
    (u8 *)&lbl_8_data_4D0,
    (u8 *)&lbl_8_data_4DC,
    0x00000001U,
    (u8 *)&lbl_8_data_4FC,
    (u8 *)&lbl_8_data_508,
    0xFFFFFFFEU,
    (u8 *)&lbl_8_data_524,
    (u8 *)&lbl_8_data_530,
    0xFFFFFFFCU,
    (u8 *)&lbl_8_data_548,
    (u8 *)&lbl_8_data_558,
    0x00000008U,
    (u8 *)&lbl_8_data_56C,
    (u8 *)&lbl_8_data_57C,
    0x00000005U,
    (u8 *)&lbl_8_data_598,
    (u8 *)&lbl_8_data_5AC,
    0x00000006U,
    (u8 *)&lbl_8_data_5C0,
    (u8 *)&lbl_8_data_5D4,
    0x00000009U,
    (u8 *)&lbl_8_data_5F4,
    (u8 *)&lbl_8_data_600,
    0x0000000CU,
    (u8 *)&lbl_8_data_618,
    (u8 *)&lbl_8_data_624,
    0x00000003U,
    (u8 *)&lbl_8_data_63C,
    (u8 *)&lbl_8_data_650,
    0x0000000DU,
    (u8 *)&lbl_8_data_66C,
    (u8 *)&lbl_8_data_67C,
    0x0000000EU,
    (u8 *)&lbl_8_data_688,
    (u8 *)&lbl_8_data_69C,
    0x00000010U,
    (u8 *)&lbl_8_data_6B4,
    (u8 *)&lbl_8_data_6C4,
    0x00000004U
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_778[77] __attribute__((aligned(8))) = "A Memory Card is not inserted in SLOT.\nPlease properly insert a Memory Card.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7C8[11] __attribute__((aligned(8))) = "NOCARD GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7D4[11] __attribute__((aligned(4))) = "NOCARD FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7E0[11] __attribute__((aligned(8))) = "NOCARD SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7EC[11] __attribute__((aligned(4))) = "NOCARD ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7F8[108] __attribute__((aligned(8))) = "SLOT\202\311\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202"
    "\251\202\350\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\314"
    "\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202"
    "\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_864[66] __attribute__((aligned(4))) = "The device in SLOT is not supported.\nPlease insert a Memory Card.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_8A8[16] __attribute__((aligned(8))) = "WRONGDEVICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_8B8[16] __attribute__((aligned(8))) = "WRONGDEVICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_8C8[16] __attribute__((aligned(8))) = "WRONGDEVICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_8D8[16] __attribute__((aligned(8))) = "WRONGDEVICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_8E8[96] __attribute__((aligned(8))) = "SLOT\202\311\202\315\n\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202"
    "\252\202\242]\202\314\202\340\202\314\202\252\202\263\202\263\202\301\202\304\202\242\202\334"
    "\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202"
    "\255\202\276\202\263\202\242\201B\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_948[111] __attribute__((aligned(8))) = "A fatal error has occured.\nTurn the power off and refer to the Nintendo GameCube\nhardware manu"
    "al for details. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_9B8[10] __attribute__((aligned(8))) = "FATAL GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_9C4[10] __attribute__((aligned(4))) = "FATAL FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_9D0[10] __attribute__((aligned(8))) = "FATAL SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_9DC[10] __attribute__((aligned(4))) = "FATAL ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_9E8[232] __attribute__((aligned(8))) = "\222v[\202\277]\226\275[\202\337\202\242]\223I[\202\304\202\253]\202\310\203G\203\211\201[\202"
    "\252\213N[\202\250]\202\261\202\350\202\334\202\265\202\275\201B\n\n\226{[\202\331\202\361]\221"
    "\314[\202\275\202\242]\202\314\203p\203\217\201[\203{\203^\203\223\202\360\211\237[\202\250]\202"
    "\265\202\304\n\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\360\202n\202e\202e\202\311"
    "\202\265\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\216\346[\202\306]\202"
    "\350\210\265[\202\240\202\302\202\251]\202\242\220\340[\202\271\202\302]\226\276[\202\337\202"
    "\242]\217\221[\202\265\202\345]\202\314\n\216w[\202\265]\216\246[\202\266]\202\311\217][\202\265"
    "\202\275\202\252]\202\301\202\304\202\255\202\276\202\263\202\242\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_AD0[88] __attribute__((aligned(8))) = "This data version is incorrect.\nSave game data again in the Game Data menu in Options. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_B28[12] __attribute__((aligned(8))) = "VERSION GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_B34[12] __attribute__((aligned(4))) = "VERSION FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_B40[12] __attribute__((aligned(8))) = "VERSION SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_B4C[12] __attribute__((aligned(4))) = "VERSION ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_B58[104] __attribute__((aligned(8))) = "\203f\201[\203^\202\314\203o\201[\203W\203\207\203\223\202\252\210\341[\202\277\202\252]\202\242"
    "\202\334\202\267\201B\n\203I\203v\203V\203\207\203\223\202\314\203Q\201[\203\200\203f\201[\203^"
    "\202\305\n\203f\201[\203^\202\360\203Z\201[\203u\202\265\222\274[\202\310\202\250]\202\265\202"
    "\304\202\255\202\276\202\263\202\242\201B\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_BC0[52] __attribute__((aligned(8))) = "\203\237 \201c Continue without loading\n  \203\262 \201c Try again \000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_BF4[23] __attribute__((aligned(4))) = "CAPTION_LOAD_RETRY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_C0C[23] __attribute__((aligned(4))) = "CAPTION_LOAD_RETRY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_C24[23] __attribute__((aligned(4))) = "CAPTION_LOAD_RETRY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_C3C[23] __attribute__((aligned(4))) = "CAPTION_LOAD_RETRY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_C54[40] __attribute__((aligned(4))) = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262"
    "\201c\203\212\203g\203\211\203C";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_C7C[48] __attribute__((aligned(4))) = "\203\237 \201c Continue without saving\n\203\262 \201c Try again \000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_CAC[23] __attribute__((aligned(4))) = "CAPTION_SAVE_RETRY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_CC4[23] __attribute__((aligned(4))) = "CAPTION_SAVE_RETRY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_CDC[23] __attribute__((aligned(4))) = "CAPTION_SAVE_RETRY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_CF4[23] __attribute__((aligned(4))) = "CAPTION_SAVE_RETRY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_D0C[40] __attribute__((aligned(4))) = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201"
    "c\203\212\203g\203\211\203C";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_D34[48] __attribute__((aligned(4))) = "\203\237 \201c Continue without saving\n\203\262 \201c Try again\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_D64[23] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_D7C[23] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_D94[23] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_DAC[23] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_DC4[48] __attribute__((aligned(4))) = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]"
    "\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_DF4[48] __attribute__((aligned(4))) = "\203\237 \201c Continue without erasing\n\203\262 \201c Try again ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_E24[25] __attribute__((aligned(4))) = "CAPTION_DELETE_RETRY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_E40[25] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_E5C[25] __attribute__((aligned(4))) = "CAPTION_DELETE_RETRY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_E78[25] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_E94[40] __attribute__((aligned(4))) = "\203\237\201c\217\301[\202\257]\202\263\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262"
    "\201c\203\212\203g\203\211\203C";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_EBC[52] __attribute__((aligned(4))) = "\203\237 \201c Continue without checking\n\203\262 \201c Try again \000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_EF0[25] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_F0C[25] __attribute__((aligned(4))) = "CAPTION_DELETE_RETRY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_F28[25] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_F44[25] __attribute__((aligned(4))) = "CAPTION_DELETE_RETRY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_F60[44] __attribute__((aligned(8))) = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203"
    "\262\201c\203\212\203g\203\211\203C\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_F8C[68] __attribute__((aligned(4))) = "\203\237 \201c Continue without loading\n\203\262 \201c Try again\n\203\264 \201c Choose Slot "
    "\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_FD0[30] __attribute__((aligned(8))) = "CAPTION_LOAD_RETRY_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_FF0[30] __attribute__((aligned(8))) = "CAPTION_LOAD_RETRY_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1010[30] __attribute__((aligned(8))) = "CAPTION_LOAD_RETRY_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1030[30] __attribute__((aligned(8))) = "CAPTION_LOAD_RETRY_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1050[68] __attribute__((aligned(8))) = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262"
    "\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202"
    "\347]\202\324\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1094[68] __attribute__((aligned(4))) = "\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Choose Slot "
    "\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_10D8[30] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_10F8[30] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1118[30] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1138[30] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1158[68] __attribute__((aligned(8))) = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262"
    "\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202"
    "\347]\202\324\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_119C[48] __attribute__((aligned(4))) = "\203\237 \201c Continue without saving\n\203\262 \201c Try again \000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_11CC[30] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_11EC[30] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_120C[30] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_122C[30] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_124C[48] __attribute__((aligned(4))) = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]"
    "\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_127C[68] __attribute__((aligned(4))) = "\203\237 \201c Continue without erasing\n\203\262 \201c Try again\n\203\264 \201c Choose Slot "
    "\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_12C0[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_12E0[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1300[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1320[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1340[68] __attribute__((aligned(8))) = "\203\237\201c\217\301[\202\257]\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262"
    "\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202"
    "\347]\202\324\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1384[68] __attribute__((aligned(4))) = "\203\237 \201c Continue without checking\n\203\262 \201c Try again\n\203\264 \201c Choose Slot "
    "\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_13C8[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_13E8[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1408[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1428[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1448[68] __attribute__((aligned(8))) = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203"
    "\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246"
    "\202\347]\202\324\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_148C[32] __attribute__((aligned(4))) = "Please press the \203\237 Button. \000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_14AC[14] __attribute__((aligned(4))) = "CAPTION_A GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_14BC[14] __attribute__((aligned(4))) = "CAPTION_A FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_14CC[14] __attribute__((aligned(4))) = "CAPTION_A SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_14DC[14] __attribute__((aligned(4))) = "CAPTION_A ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_14EC[28] __attribute__((aligned(4))) = "\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\000\000"
    "\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1508[20] __attribute__((aligned(8))) = "\203\237 \201c Delete file\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_151C[14] __attribute__((aligned(4))) = "CAPTION_A GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_152C[14] __attribute__((aligned(4))) = "CAPTION_A FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_153C[14] __attribute__((aligned(4))) = "CAPTION_A SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_154C[14] __attribute__((aligned(4))) = "CAPTION_A ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_155C[16] __attribute__((aligned(4))) = "\203\237\201c\217\301[\202\257]\202\267\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_156C[52] __attribute__((aligned(4))) = "\203\237 \201c Continue without loading\n\203\264 \201c Choose a Slot ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_15A0[24] __attribute__((aligned(8))) = "CAPTION_LOAD_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_15B8[24] __attribute__((aligned(8))) = "CAPTION_LOAD_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_15D0[24] __attribute__((aligned(8))) = "CAPTION_LOAD_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_15E8[24] __attribute__((aligned(8))) = "CAPTION_LOAD_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1600[52] __attribute__((aligned(8))) = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264"
    "\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1634[52] __attribute__((aligned(4))) = "\203\237 \201c Continue without saving\n\203\264 \201c Choose a Slot \000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1668[24] __attribute__((aligned(8))) = "CAPTION_SAVE_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1680[24] __attribute__((aligned(8))) = "CAPTION_SAVE_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1698[24] __attribute__((aligned(8))) = "CAPTION_SAVE_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_16B0[24] __attribute__((aligned(8))) = "CAPTION_SAVE_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_16C8[52] __attribute__((aligned(8))) = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264"
    "\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_16FC[32] __attribute__((aligned(4))) = "\203\237 \201c Continue without saving\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_171C[24] __attribute__((aligned(4))) = "CAPTION_LIST_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1734[24] __attribute__((aligned(4))) = "CAPTION_LIST_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_174C[24] __attribute__((aligned(4))) = "CAPTION_LIST_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1764[24] __attribute__((aligned(4))) = "CAPTION_LIST_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_177C[36] __attribute__((aligned(4))) = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]"
    "\202\355\202\351\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_17A0[52] __attribute__((aligned(8))) = "\203\237 \201c Continue without erasing\n\203\264 \201c Choose a Slot ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_17D4[26] __attribute__((aligned(4))) = "CAPTION_DELETE_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_17F0[26] __attribute__((aligned(8))) = "CAPTION_DELETE_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_180C[26] __attribute__((aligned(4))) = "CAPTION_DELETE_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1828[26] __attribute__((aligned(8))) = "CAPTION_DELETE_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1844[48] __attribute__((aligned(4))) = "\203\237\201c\202\257\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264\201c\203X"
    "\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1874[56] __attribute__((aligned(4))) = "\203\237 \201c Continue without checking\n\203\264 \201c Choose a Slot \000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_18AC[26] __attribute__((aligned(4))) = "CAPTION_DELETE_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_18C8[26] __attribute__((aligned(8))) = "CAPTION_DELETE_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_18E4[26] __attribute__((aligned(4))) = "CAPTION_DELETE_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1900[26] __attribute__((aligned(8))) = "CAPTION_DELETE_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_191C[56] __attribute__((aligned(4))) = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203"
    "\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1954[64] __attribute__((aligned(4))) = "\203\237 \201c Continue without loading\n\203\262 \201c Try again\n\203\264 \201c Format \000"
    "\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1994[30] __attribute__((aligned(4))) = "CAPTION_LOAD_RETRY_FORMAT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_19B4[30] __attribute__((aligned(4))) = "CAPTION_LOAD_RETRY_FORMAT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_19D4[30] __attribute__((aligned(4))) = "CAPTION_LOAD_RETRY_FORMAT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_19F4[30] __attribute__((aligned(4))) = "CAPTION_LOAD_RETRY_FORMAT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1A14[64] __attribute__((aligned(4))) = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262"
    "\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351\000"
    "\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1A54[60] __attribute__((aligned(4))) = "\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Format ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1A90[30] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY_FORMAT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1AB0[30] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY_FORMAT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1AD0[30] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY_FORMAT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1AF0[30] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY_FORMAT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1B10[64] __attribute__((aligned(8))) = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262"
    "\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351\000"
    "\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1B50[60] __attribute__((aligned(8))) = "\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Format ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1B8C[30] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY_FORMAT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1BAC[30] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY_FORMAT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1BCC[30] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY_FORMAT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1BEC[30] __attribute__((aligned(4))) = "CAPTION_LIST_RETRY_FORMAT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1C0C[68] __attribute__((aligned(4))) = "\203\237\201c\203\212\203X\203g\202\360\202\306\202\347\202\270\202\311\217I[\202\250]\202\355"
    "\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g"
    "\202\267\202\351\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1C50[64] __attribute__((aligned(8))) = "\203\237 \201c Continue without erasing\n\203\262 \201c Try again\n\203\264 \201c Format \000"
    "\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1C90[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_FORMAT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1CB0[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_FORMAT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1CD0[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_FORMAT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1CF0[32] __attribute__((aligned(8))) = "CAPTION_DELETE_RETRY_FORMAT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1D10[60] __attribute__((aligned(8))) = "\203\237\201c\202\257\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203"
    "\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1D4C[64] __attribute__((aligned(4))) = "\203\237 \201c Continue without checking\n\203\262 \201c Try again\n\203\264 \201c Format \000"
    "\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1D8C[32] __attribute__((aligned(4))) = "CAPTION_DELETE_RETRY_FORMAT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1DAC[32] __attribute__((aligned(4))) = "CAPTION_DELETE_RETRY_FORMAT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1DCC[32] __attribute__((aligned(4))) = "CAPTION_DELETE_RETRY_FORMAT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1DEC[32] __attribute__((aligned(4))) = "CAPTION_DELETE_RETRY_FORMAT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1E0C[64] __attribute__((aligned(4))) = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203"
    "\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351"
    "\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1E4C[44] __attribute__((aligned(4))) = "\203\237 \201c Begin without saveing\n\203\262 \201c Try again";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1E78[23] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1E90[23] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1EA8[23] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1EC0[23] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1ED8[44] __attribute__((aligned(8))) = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\216n[\202\315\202\266]\202\337\202\351 \203"
    "\262\201c\203\212\203g\203\211\203C\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1F04[92] __attribute__((aligned(4))) = "\203\237 \201c Begin without saving\n\203\262 \201c Try again\n\203\264 \201c Reset and access s"
    "ystem Memory Card screen";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1F60[23] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1F78[23] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1F90[23] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1FA8[23] __attribute__((aligned(8))) = "CAPTION_SAVE_RETRY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_1FC0[108] __attribute__((aligned(8))) = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\216n[\202\315\202\266]\202\337\202\351 \203"
    "\262\201c\203\212\203g\203\211\203C\n\203\264\201c\203\212\203Z\203b\203g\202\265\202\304\226{["
    "\202\331\202\361]\221\314[\202\275\202\242]\203\201\203\202\203\212\201[\203J\201[\203h\211\346["
    "\202\252]\226\312[\202\337\202\361]\202\326\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_202C[48] __attribute__((aligned(4))) = "Choose the Slot with the Memory Card inserted. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_205C[16] __attribute__((aligned(4))) = "CHOICE_SLOT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_206C[16] __attribute__((aligned(4))) = "CHOICE_SLOT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_207C[16] __attribute__((aligned(4))) = "CHOICE_SLOT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_208C[16] __attribute__((aligned(4))) = "CHOICE_SLOT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_209C[56] __attribute__((aligned(4))) = "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\275\203X\203\215\203b"
    "\203g\202\360\n\221I[\202\246\202\347]\202\361\202\305\202\255\202\276\202\263\202\242\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_20D4[84] __attribute__((aligned(4))) = "Use  \203\255 or \203\265to select.\nPress the \203\237 Button to confirm and the \203\240 Butto"
    "n cancel. \000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2128[19] __attribute__((aligned(8))) = "CAPTION_CHOICE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_213C[19] __attribute__((aligned(4))) = "CAPTION_CHOICE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2150[19] __attribute__((aligned(8))) = "CAPTION_CHOICE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2164[19] __attribute__((aligned(4))) = "CAPTION_CHOICE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2178[72] __attribute__((aligned(8))) = "\203\255\202\251\203\265\202\305\221I[\202\246\202\347]\202\361\202\305\201A\203\237\202\305\214"
    "\210[\202\253]\202\337\202\304\202\255\202\276\202\263\202\242\201B\n\203\240\202\305\203L\203"
    "\203\203\223\203Z\203\213\202\265\202\334\202\267\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_21C0[66] __attribute__((aligned(8))) = "The FILE Data save to the Memory Card\nin SLOT has been cancelled.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2204[16] __attribute__((aligned(4))) = "NOSAVE_EXIT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2214[16] __attribute__((aligned(4))) = "NOSAVE_EXIT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2224[16] __attribute__((aligned(4))) = "NOSAVE_EXIT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2234[16] __attribute__((aligned(4))) = "NOSAVE_EXIT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2244[68] __attribute__((aligned(4))) = "FILE\203f\201[\203^\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\326\202\314\203Z"
    "\201[\203u\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202"
    "\275\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2288[55] __attribute__((aligned(8))) = "The Memory Card in SLOT\nis damaged and cannot be used.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_22C0[17] __attribute__((aligned(8))) = "WRONG_SECTOR GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_22D4[17] __attribute__((aligned(4))) = "WRONG_SECTOR FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_22E8[17] __attribute__((aligned(8))) = "WRONG_SECTOR SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_22FC[17] __attribute__((aligned(4))) = "WRONG_SECTOR ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2310[68] __attribute__((aligned(8))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n\202\261\202\355\202\352\202"
    "\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202"
    "\334\202\271\202\361\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2354[55] __attribute__((aligned(4))) = "The Memory Card in SLOT\nis damaged and cannot be used.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_238C[15] __attribute__((aligned(4))) = "WRONG_CARD GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_239C[15] __attribute__((aligned(4))) = "WRONG_CARD FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_23AC[15] __attribute__((aligned(4))) = "WRONG_CARD SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_23BC[15] __attribute__((aligned(4))) = "WRONG_CARD ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_23CC[68] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n\202\261\202\355\202\352\202"
    "\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202"
    "\334\202\271\202\361\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2410[94] __attribute__((aligned(8))) = "The Memory Card in SLOT\nis corrupted and must be formatted.\nOK to format the Memory Card now"
    "\077";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2470[13] __attribute__((aligned(8))) = "ENCODING GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2480[13] __attribute__((aligned(8))) = "ENCODING FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2490[13] __attribute__((aligned(8))) = "ENCODING SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_24A0[13] __attribute__((aligned(8))) = "ENCODING ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_24B0[88] __attribute__((aligned(8))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\302\202\251]\202\246"
    "\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\223\374[\202"
    "\242]\202\352\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2508[60] __attribute__((aligned(8))) = "The Memory Card in SLOT\nis corrupted and must be formatted.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2544[13] __attribute__((aligned(4))) = "ENCODING GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2554[13] __attribute__((aligned(4))) = "ENCODING FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2564[13] __attribute__((aligned(4))) = "ENCODING SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2574[13] __attribute__((aligned(4))) = "ENCODING ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2584[88] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\302\202\251]\202\246"
    "\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\223\374[\202"
    "\242]\202\352\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_25DC[94] __attribute__((aligned(4))) = "The Memory Card in SLOT\nis corrupted and must be formatted.\nOK to format the Memory Card now"
    "\077";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_263C[17] __attribute__((aligned(4))) = "FORMAT_QUERY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2650[17] __attribute__((aligned(8))) = "FORMAT_QUERY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2664[17] __attribute__((aligned(4))) = "FORMAT_QUERY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2678[17] __attribute__((aligned(8))) = "FORMAT_QUERY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_268C[108] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\203f\201[\203^\202\252\n\202"
    "\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\203t\203H\201[\203}\203b\203g\202"
    "\252\225K\227v\202\305\202\267\201B\n\203t\203H\201[\203}\203b\203g\202\265\202\304\202\340\202"
    "\346\202\353\202\265\202\242\202\305\202\267\202\251\201H\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_26F8[38] __attribute__((aligned(8))) = "OK to format the\nMemory Card in SLOT\077";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2720[18] __attribute__((aligned(8))) = "FORMAT_QUERY2 GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2734[18] __attribute__((aligned(4))) = "FORMAT_QUERY2 FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2748[18] __attribute__((aligned(8))) = "FORMAT_QUERY2 SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_275C[18] __attribute__((aligned(4))) = "FORMAT_QUERY2 ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2770[60] __attribute__((aligned(8))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\360\n\203t\203H\201[\203}\203b\203g"
    "\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_27AC[7] __attribute__((aligned(4))) = "Slot A";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_27B4[11] __attribute__((aligned(4))) = "SLOT_A GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_27C0[11] __attribute__((aligned(8))) = "SLOT_A FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_27CC[11] __attribute__((aligned(4))) = "SLOT_A SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_27D8[11] __attribute__((aligned(8))) = "SLOT_A ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_27E4[12] __attribute__((aligned(4))) = "\203X\203\215\203b\203g\202`\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_27F0[7] __attribute__((aligned(8))) = "Slot B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_27F8[11] __attribute__((aligned(8))) = "SLOT_B GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2804[11] __attribute__((aligned(4))) = "SLOT_B FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2810[11] __attribute__((aligned(8))) = "SLOT_B SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_281C[11] __attribute__((aligned(4))) = "SLOT_B ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2828[12] __attribute__((aligned(8))) = "\203X\203\215\203b\203g\202a\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2834[4] __attribute__((aligned(4))) = "YES";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2838[8] __attribute__((aligned(8))) = "HAI GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2840[8] __attribute__((aligned(8))) = "HAI FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2848[8] __attribute__((aligned(8))) = "HAI SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2850[8] __attribute__((aligned(8))) = "HAI ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2858[8] __attribute__((aligned(8))) = "\202\315\202\242\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2860[3] __attribute__((aligned(8))) = "NO";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2864[8] __attribute__((aligned(4))) = "IIE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_286C[8] __attribute__((aligned(4))) = "IIE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2874[8] __attribute__((aligned(4))) = "IIE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_287C[8] __attribute__((aligned(4))) = "IIE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2884[8] __attribute__((aligned(4))) = "\202\242\202\242\202\246\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_288C[58] __attribute__((aligned(4))) = "Formatting of the Memory Card in SLOT\nhas been cancelled.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_28C8[18] __attribute__((aligned(8))) = "FORMAT_CANCEL GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_28DC[18] __attribute__((aligned(4))) = "FORMAT_CANCEL FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_28F0[18] __attribute__((aligned(8))) = "FORMAT_CANCEL SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2904[18] __attribute__((aligned(4))) = "FORMAT_CANCEL ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2918[64] __attribute__((aligned(8))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203t\203H\201[\203}\203b\203g"
    "\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\265\202\275\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2958[400] __attribute__((aligned(8))) = "The Memory Card in SLOT does not have\nenough free space. F-ZERO GX requires the\nfollowing to s"
    "ave its different types of data:\n(To manage files on the Memory Card,\nplease go to the Nintend"
    "o GameCube\nMemory Card management screen.)\nGame Data: 1 File and 4 Blocks\nGarage Data: 1 File"
    " and 18 Blocks\nGhost Data: 1 File and 3 Blocks\nEmblem Data: 1 File and 3 Blocks\nReplay Data: "
    "1 File and 3\201`13 Blocks\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2AE8[10] __attribute__((aligned(8))) = "NOENT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2AF4[10] __attribute__((aligned(4))) = "NOENT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2B00[10] __attribute__((aligned(8))) = "NOENT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2B0C[10] __attribute__((aligned(4))) = "NOENT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2B18[592] __attribute__((aligned(8))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e["
    "\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t"
    "\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260"
    "\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nF"
    "-ZERO GX\202\314\212e[\202\251\202\255]\203t\203@\203C\203\213\202\360\203Z\201[\203u\202\267"
    "\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310["
    "\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312["
    "\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267"
    "\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202"
    "\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202"
    "\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201"
    "[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202"
    "\310\202\301\202\304\202\255\202\276\202\263\202\242)\n  \203Q\201[\203\200\203f\201[\203^:\203t"
    "\203@\203C\203\213\202P\202\302\202\306\202S\203u\203\215\203b\203N\n \203K\203\214\201[\203W"
    "\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202P\202W\203u\203\215\203b\203N\n "
    "\203S\201[\203X\203g\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203"
    "\215\203b\203N\n\203G\203\223\203u\203\214\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P"
    "\202\302\202\306\202R\203u\203\215\203b\203N\n  \203\212\203v\203\214\203C\203f\201[\203^:\203t"
    "\203@\203C\203\213\202P\202\302\202\306\202R\201`\202P\202R\203u\203\215\203b\203N\n";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2D68[228] __attribute__((aligned(8))) = "There is not enough free space on the\nMemory Card in SLOT. To save FILE Data,\nyou need at leas"
    "t 1 file and REQUIRED blocks.\n(To manage files on the Memory Card,\nplease go to the Nintendo G"
    "ameCube\nMemory Card management screen.)";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2E4C[10] __attribute__((aligned(4))) = "NOENT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2E58[10] __attribute__((aligned(8))) = "NOENT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2E64[10] __attribute__((aligned(4))) = "NOENT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2E70[10] __attribute__((aligned(8))) = "NOENT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2E7C[348] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e["
    "\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t"
    "\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260"
    "\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nF"
    "ILE\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202"
    "\255]\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306REQUIRED\203u\203"
    "\215\203b\203N\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203"
    "\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202"
    "\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{["
    "\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h"
    "\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202"
    "\304\202\255\202\276\202\263\202\242)\n\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_2FD8[400] __attribute__((aligned(8))) = "The Memory Card in SLOT does not have\nenough free space. F-ZERO GX requires the\nfollowing to s"
    "ave its different types of data:\n(To manage files on the Memory Card,\nplease go to the Nintend"
    "o GameCube\nMemory Card management screen.)\nGame Data: 1 File and 4 Blocks\nGarage Data: 1 File"
    " and 18 Blocks\nGhost Data: 1 File and 3 Blocks\nEmblem Data: 1 File and 3 Blocks\nReplay Data: "
    "1 File and 3\201`13 Blocks\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3168[13] __attribute__((aligned(8))) = "INSSPACE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3178[13] __attribute__((aligned(8))) = "INSSPACE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3188[13] __attribute__((aligned(8))) = "INSSPACE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3198[13] __attribute__((aligned(8))) = "INSSPACE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_31A8[592] __attribute__((aligned(8))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e["
    "\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t"
    "\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260"
    "\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nF"
    "-ZERO GX\202\314\212e[\202\251\202\255]\203t\203@\203C\203\213\202\360\203Z\201[\203u\202\267"
    "\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310["
    "\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312["
    "\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267"
    "\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202"
    "\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202"
    "\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201"
    "[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202"
    "\310\202\301\202\304\202\255\202\276\202\263\202\242)\n  \203Q\201[\203\200\203f\201[\203^:\203t"
    "\203@\203C\203\213\202P\202\302\202\306\202S\203u\203\215\203b\203N\n \203K\203\214\201[\203W"
    "\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202P\202W\203u\203\215\203b\203N\n "
    "\203S\201[\203X\203g\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203"
    "\215\203b\203N\n\203G\203\223\203u\203\214\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P"
    "\202\302\202\306\202R\203u\203\215\203b\203N\n  \203\212\203v\203\214\203C\203f\201[\203^:\203t"
    "\203@\203C\203\213\202P\202\302\202\306\202R\201`\202P\202R\203u\203\215\203b\203N\n";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_33F8[227] __attribute__((aligned(8))) = "The Memory Card in SLOT does not\nhave enough free space. At least 1 file\nand REQUIRED blocks a"
    "re needed to save\nFILE Data. (To manage files on the Memory\nCard, please go to the Nintendo Ga"
    "meCube\nMemory Card management screen.)";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_34DC[20] __attribute__((aligned(4))) = "INSSPACE_REPLAY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_34F0[20] __attribute__((aligned(8))) = "INSSPACE_REPLAY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3504[20] __attribute__((aligned(4))) = "INSSPACE_REPLAY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3518[20] __attribute__((aligned(8))) = "INSSPACE_REPLAY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_352C[348] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e["
    "\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t"
    "\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260"
    "\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nF"
    "ILE\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202"
    "\255]\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306REQUIRED\203u\203"
    "\215\203b\203N\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203"
    "\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202"
    "\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{["
    "\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h"
    "\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202"
    "\304\202\255\202\276\202\263\202\242)\n\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3688[82] __attribute__((aligned(8))) = "There is already FILE Data\non the Memory Card in SLOT.\nOK to save over this data\077";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_36DC[20] __attribute__((aligned(4))) = "OVERWRITE_QUERY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_36F0[20] __attribute__((aligned(8))) = "OVERWRITE_QUERY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3704[20] __attribute__((aligned(4))) = "OVERWRITE_QUERY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3718[20] __attribute__((aligned(8))) = "OVERWRITE_QUERY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_372C[96] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n\202\267\202\305\202"
    "\311FILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\267\201B\n\217\343[\202\244\202\355]"
    "\217\221[\202\252]\202\253\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202"
    "\267\202\251\201H\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_378C[38] __attribute__((aligned(4))) = "The FILE Data overwrite\nwas canceled.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_37B4[21] __attribute__((aligned(4))) = "OVERWRITE_CANCEL GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_37CC[21] __attribute__((aligned(4))) = "OVERWRITE_CANCEL FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_37E4[21] __attribute__((aligned(4))) = "OVERWRITE_CANCEL SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_37FC[21] __attribute__((aligned(4))) = "OVERWRITE_CANCEL ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3814[60] __attribute__((aligned(4))) = "FILE\203f\201[\203^\202\314\n\217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\360\222"
    "\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\265\202\275\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3850[49] __attribute__((aligned(8))) = "FILE Data was saved to\nthe Memory Card in SLOT. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3884[13] __attribute__((aligned(4))) = "SAVE_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3894[13] __attribute__((aligned(4))) = "SAVE_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_38A4[13] __attribute__((aligned(4))) = "SAVE_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_38B4[13] __attribute__((aligned(4))) = "SAVE_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_38C4[64] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\326\nFILE\203f\201[\203^\202\314"
    "\203Z\201[\203u\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3904[21] __attribute__((aligned(4))) = "Free blocks in SLOT:";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_391C[18] __attribute__((aligned(4))) = "REMAIN_BLOCKS GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3930[18] __attribute__((aligned(8))) = "REMAIN_BLOCKS FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3944[18] __attribute__((aligned(4))) = "REMAIN_BLOCKS SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3958[18] __attribute__((aligned(8))) = "REMAIN_BLOCKS ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_396C[28] __attribute__((aligned(4))) = "SLOT\202\314\213\363[\202\240]\202\253\203u\203\215\203b\203N\201F\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3988[8] __attribute__((aligned(8))) = "Blocks:";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3990[11] __attribute__((aligned(8))) = "BLOCKS GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_399C[11] __attribute__((aligned(4))) = "BLOCKS FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_39A8[11] __attribute__((aligned(8))) = "BLOCKS SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_39B4[11] __attribute__((aligned(4))) = "BLOCKS ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_39C0[12] __attribute__((aligned(8))) = "\203u\203\215\203b\203N\201F\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_39CC[55] __attribute__((aligned(4))) = "Loading FILE Data from\nthe Memory Card was cancelled. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3A04[16] __attribute__((aligned(4))) = "NOLOAD_EXIT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3A14[16] __attribute__((aligned(4))) = "NOLOAD_EXIT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3A24[16] __attribute__((aligned(4))) = "NOLOAD_EXIT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3A34[16] __attribute__((aligned(4))) = "NOLOAD_EXIT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3A44[68] __attribute__((aligned(4))) = "FILE\203f\201[\203^\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\251\202\347\202"
    "\314\203\215\201[\203h\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334"
    "\202\265\202\275\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3A88[44] __attribute__((aligned(8))) = "The Memory Card in SLOT has been formatted.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3AB4[15] __attribute__((aligned(4))) = "FORMAT_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3AC4[15] __attribute__((aligned(4))) = "FORMAT_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3AD4[15] __attribute__((aligned(4))) = "FORMAT_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3AE4[15] __attribute__((aligned(4))) = "FORMAT_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3AF4[56] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203t\203H\201[\203}\203b\203g"
    "\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3B2C[61] __attribute__((aligned(4))) = "The FILE Data has been loaded\nfrom the Memory Card in SLOT. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3B6C[13] __attribute__((aligned(4))) = "LOAD_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3B7C[13] __attribute__((aligned(4))) = "LOAD_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3B8C[13] __attribute__((aligned(4))) = "LOAD_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3B9C[13] __attribute__((aligned(4))) = "LOAD_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3BAC[68] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\251\202\347\202\314\nFILE\203f\201["
    "\203^\202\314\203\215\201[\203h\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275"
    "\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3BF0[85] __attribute__((aligned(8))) = "The F-ZERO GX FILE Data on\nthe Memory Card in SLOT\nis corrupted and must be deleted.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3C48[16] __attribute__((aligned(8))) = "DATA_BROKEN GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3C58[16] __attribute__((aligned(8))) = "DATA_BROKEN FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3C68[16] __attribute__((aligned(8))) = "DATA_BROKEN SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3C78[16] __attribute__((aligned(8))) = "DATA_BROKEN ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3C88[68] __attribute__((aligned(8))) = "FILE\203f\201[\203^\202\252\202\261\202\355\202\352\202\304\202\242\202\334\202\267\201B\n\203t"
    "\203@\203C\203\213\202\360\217\301[\202\265\202\345\202\244]\213\216[ \202\253\202\345]\202\265"
    "\202\334\202\267\201B\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3CCC[70] __attribute__((aligned(4))) = "The Memory Card in SLOT was removed.\nMemory Card access was stopped. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3D14[11] __attribute__((aligned(4))) = "DETACH GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3D20[11] __attribute__((aligned(8))) = "DETACH FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3D2C[11] __attribute__((aligned(4))) = "DETACH SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3D38[11] __attribute__((aligned(8))) = "DETACH ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3D44[84] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\252\224\262[\202\312]\202\251\202"
    "\352\202\334\202\265\202\275\201B\n\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360"
    "\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\267\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3D98[51] __attribute__((aligned(8))) = "There is no FILE Data on\nthe Memory Card in SLOT. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3DCC[11] __attribute__((aligned(4))) = "NOFILE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3DD8[11] __attribute__((aligned(8))) = "NOFILE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3DE4[11] __attribute__((aligned(4))) = "NOFILE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3DF0[11] __attribute__((aligned(8))) = "NOFILE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3DFC[52] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^"
    "\202\252\202\240\202\350\202\334\202\271\202\361\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3E30[53] __attribute__((aligned(8))) = "There is no Replay Data on\nthe Memory Card in SLOT. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3E68[11] __attribute__((aligned(8))) = "NOFILE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3E74[11] __attribute__((aligned(4))) = "NOFILE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3E80[11] __attribute__((aligned(8))) = "NOFILE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3E8C[11] __attribute__((aligned(4))) = "NOFILE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3E98[52] __attribute__((aligned(8))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^"
    "\202\252\202\240\202\350\202\334\202\271\202\361\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3ECC[52] __attribute__((aligned(4))) = "There is no Ghost Data on\nthe Memory Card in SLOT. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3F00[11] __attribute__((aligned(8))) = "NOFILE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3F0C[11] __attribute__((aligned(4))) = "NOFILE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3F18[11] __attribute__((aligned(8))) = "NOFILE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3F24[11] __attribute__((aligned(4))) = "NOFILE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3F30[52] __attribute__((aligned(8))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^"
    "\202\252\202\240\202\350\202\334\202\271\202\361\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3F64[53] __attribute__((aligned(4))) = "There is no Emblem Data on\nthe Memory Card in SLOT. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3F9C[11] __attribute__((aligned(4))) = "NOFILE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3FA8[11] __attribute__((aligned(8))) = "NOFILE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3FB4[11] __attribute__((aligned(4))) = "NOFILE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3FC0[11] __attribute__((aligned(8))) = "NOFILE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_3FCC[52] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^"
    "\202\252\202\240\202\350\202\334\202\271\202\361\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4000[57] __attribute__((aligned(8))) = "Unable to get the data list\non the Memory Card in SLOT. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_403C[16] __attribute__((aligned(4))) = "NOLIST_EXIT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_404C[16] __attribute__((aligned(4))) = "NOLIST_EXIT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_405C[16] __attribute__((aligned(4))) = "NOLIST_EXIT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_406C[16] __attribute__((aligned(4))) = "NOLIST_EXIT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_407C[40] __attribute__((aligned(4))) = "SLOT\202\314\203f\201[\203^\203\212\203X\203g\202\252\n\202\306\202\352\202\334\202\271\202\361"
    "\202\305\202\265\202\275\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_40A4[46] __attribute__((aligned(4))) = "There is no data on\nthe Memory Card in SLOT. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_40D4[18] __attribute__((aligned(4))) = "LIST_NO_EXIST GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_40E8[18] __attribute__((aligned(8))) = "LIST_NO_EXIST FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_40FC[18] __attribute__((aligned(4))) = "LIST_NO_EXIST SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4110[18] __attribute__((aligned(8))) = "LIST_NO_EXIST ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4124[60] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n\203f\201[\203^\202"
    "\2521\202\302\202\340\202\240\202\350\202\334\202\271\202\361\202\305\202\265\202\275\201B\000"
    "\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4160[58] __attribute__((aligned(8))) = "The data list on the Memory Card\nin SLOT has been loaded.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_419C[13] __attribute__((aligned(4))) = "LIST_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_41AC[13] __attribute__((aligned(4))) = "LIST_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_41BC[13] __attribute__((aligned(4))) = "LIST_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_41CC[13] __attribute__((aligned(4))) = "LIST_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_41DC[60] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203f\201[\203^\203\212\203X"
    "\203g\202\360\223\307[\202\346]\202\335\202\261\202\335\202\334\202\265\202\275\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4218[39] __attribute__((aligned(8))) = "Done checking the Memory Card in SLOT.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4240[14] __attribute__((aligned(8))) = "CHECK_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4250[14] __attribute__((aligned(8))) = "CHECK_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4260[14] __attribute__((aligned(8))) = "CHECK_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4270[14] __attribute__((aligned(8))) = "CHECK_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4280[68] __attribute__((aligned(8))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203`\203F\203b\203N\202\252["
    "\202\265]\217I[\202\343\202\244]\227\271[\202\350\202\345]\202\265[\202\244]\202\334\202\265\202"
    "\275\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_42C4[61] __attribute__((aligned(4))) = "FILE Data deletion on the Memory Card\nin SLOT was cancelled.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4304[15] __attribute__((aligned(4))) = "NODEL_EXIT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4314[15] __attribute__((aligned(4))) = "NODEL_EXIT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4324[15] __attribute__((aligned(4))) = "NODEL_EXIT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4334[15] __attribute__((aligned(4))) = "NODEL_EXIT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4344[64] __attribute__((aligned(4))) = "SLOT\202\314FILE\203f\201[\203^\202\314\215\355[\202\263\202\255]\217\234[\202\266\202\345]\202"
    "\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4384[53] __attribute__((aligned(4))) = "1 FILE Data was erased from the Memory Card in SLOT.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_43BC[15] __attribute__((aligned(4))) = "DELETE_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_43CC[15] __attribute__((aligned(4))) = "DELETE_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_43DC[15] __attribute__((aligned(4))) = "DELETE_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_43EC[15] __attribute__((aligned(4))) = "DELETE_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_43FC[40] __attribute__((aligned(4))) = "SLOT\202\314FILE\203f\201[\203^\202\360\202P\202\302\217\301[\202\257]\202\265\202\334\202\265"
    "\202\275\201B\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4424[15] __attribute__((aligned(4))) = "NOW FORMATTING";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4434[15] __attribute__((aligned(4))) = "FORMAT_NOW GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4444[15] __attribute__((aligned(4))) = "FORMAT_NOW FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4454[15] __attribute__((aligned(4))) = "FORMAT_NOW SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4464[15] __attribute__((aligned(4))) = "FORMAT_NOW ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4474[15] __attribute__((aligned(4))) = "NOW FORMATTING";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4484[11] __attribute__((aligned(4))) = "NOW SAVING";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4490[13] __attribute__((aligned(8))) = "SAVE_NOW GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_44A0[13] __attribute__((aligned(8))) = "SAVE_NOW FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_44B0[13] __attribute__((aligned(8))) = "SAVE_NOW SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_44C0[13] __attribute__((aligned(8))) = "SAVE_NOW ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_44D0[11] __attribute__((aligned(8))) = "NOW SAVING";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_44DC[16] __attribute__((aligned(4))) = "NOW MAKING LIST";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_44EC[13] __attribute__((aligned(4))) = "LIST_NOW GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_44FC[13] __attribute__((aligned(4))) = "LIST_NOW FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_450C[13] __attribute__((aligned(4))) = "LIST_NOW SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_451C[13] __attribute__((aligned(4))) = "LIST_NOW ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_452C[16] __attribute__((aligned(4))) = "NOW MAKING LIST";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_453C[13] __attribute__((aligned(4))) = "NOW CHECKING";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_454C[13] __attribute__((aligned(4))) = "LIST_NOW GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_455C[13] __attribute__((aligned(4))) = "LIST_NOW FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_456C[13] __attribute__((aligned(4))) = "LIST_NOW SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_457C[13] __attribute__((aligned(4))) = "LIST_NOW ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_458C[13] __attribute__((aligned(4))) = "NOW CHECKING";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_459C[81] __attribute__((aligned(4))) = "Accessing the Memory Card in SLOT.\nDo not touch the Memory Card or POWER Button.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_45F0[11] __attribute__((aligned(8))) = "ACCESS GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_45FC[11] __attribute__((aligned(4))) = "ACCESS FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4608[11] __attribute__((aligned(8))) = "ACCESS SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4614[11] __attribute__((aligned(4))) = "ACCESS ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4620[104] __attribute__((aligned(8))) = "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206[\202\277\202"
    "\343\202\244]\202\305\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d["
    "\202\305\202\361]\214\271[\202\260\202\361]\202\311\220G[\202\263\202\355]\202\347\202\310\202"
    "\242\202\305\202\255\202\276\202\263\202\242\201B\n\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4688[81] __attribute__((aligned(8))) = "Accessing the Memory Card in SLOT.\nDo not touch the Memory Card or POWER Button.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_46DC[11] __attribute__((aligned(4))) = "ACCESS GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_46E8[11] __attribute__((aligned(8))) = "ACCESS FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_46F4[11] __attribute__((aligned(4))) = "ACCESS SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4700[11] __attribute__((aligned(8))) = "ACCESS ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_470C[104] __attribute__((aligned(4))) = "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206[\202\277\202"
    "\343\202\244]\202\305\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d["
    "\202\305\202\361]\214\271[\202\260\202\361]\202\311\220G[\202\263\202\355]\202\347\202\310\202"
    "\242\202\305\202\255\202\276\202\263\202\242\201B\n\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4774[44] __attribute__((aligned(4))) = "OK to save FILE to the Memory Card in SLOT\077";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_47A0[15] __attribute__((aligned(8))) = "SAVE_QUERY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_47B0[15] __attribute__((aligned(8))) = "SAVE_QUERY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_47C0[15] __attribute__((aligned(8))) = "SAVE_QUERY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_47D0[15] __attribute__((aligned(8))) = "SAVE_QUERY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_47E0[44] __attribute__((aligned(8))) = "SLOT\202\311FILE\202\360\203Z\201[\203u\202\265\202\304\202\340\n\202\346\202\353\202\265\202"
    "\242\202\305\202\267\202\251\201H\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_480C[48] __attribute__((aligned(4))) = "If you start now,\nyou will not be able to save.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_483C[16] __attribute__((aligned(4))) = "CANNOT_SAVE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_484C[16] __attribute__((aligned(4))) = "CANNOT_SAVE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_485C[16] __attribute__((aligned(4))) = "CANNOT_SAVE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_486C[16] __attribute__((aligned(4))) = "CANNOT_SAVE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_487C[52] __attribute__((aligned(4))) = "\202\261\202\314\202\334\202\334\216n[\202\315\202\266]\202\337\202\275\217\352[\202\316]\215"
    "\207[\202\240\202\242]\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_48B0[152] __attribute__((aligned(8))) = "There are no Memory Cards inserted properly.\nPlease check connections or insert a Memory Card."
    "\nIf you start now, you will not be able to save the game.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4948[23] __attribute__((aligned(8))) = "CANNOT_SAVE_NOCARD GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4960[23] __attribute__((aligned(8))) = "CANNOT_SAVE_NOCARD FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4978[23] __attribute__((aligned(8))) = "CANNOT_SAVE_NOCARD SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4990[23] __attribute__((aligned(8))) = "CANNOT_SAVE_NOCARD ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_49A8[140] __attribute__((aligned(8))) = "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350"
    "\202\334\202\271\202\361\201B\n\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m"
    "[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\202\261\202\314\202\334\202\334\216n[\202\315\202\266]\202\337\202\275\217\352[\202\316]\215"
    "\207[\202\240\202\242]\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4A34[66] __attribute__((aligned(4))) = "The device in SLOT is not supported.\nPlease insert a Memory Card.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4A78[23] __attribute__((aligned(8))) = "CANNOT_SAVE_NOCARD GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4A90[23] __attribute__((aligned(8))) = "CANNOT_SAVE_NOCARD FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4AA8[23] __attribute__((aligned(8))) = "CANNOT_SAVE_NOCARD SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4AC0[23] __attribute__((aligned(8))) = "CANNOT_SAVE_NOCARD ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4AD8[80] __attribute__((aligned(8))) = "\203\201\203\202\203\212\201[\203J\201[\203h\210\310\212O\202\314\202\340\202\314\202\252\214"
    "\251[\202\335]\202\302\202\251\202\350\202\334\202\265\202\275\201B\n\203\201\203\202\203\212"
    "\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4B28[116] __attribute__((aligned(8))) = "Either Game Data was not loaded\nor the original Memory Card,\nfrom which the Game data was load"
    "ed,\nhas been removed.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4B9C[4] __attribute__((aligned(4))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4BA0[4] __attribute__((aligned(8))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4BA4[4] __attribute__((aligned(4))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4BA8[4] __attribute__((aligned(8))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4BAC[188] __attribute__((aligned(4))) = "\203Q\201[\203\200\203f\201[\203^\202\252\203\215\201[\203h\202\263\202\352\202\304\202\242\202"
    "\310\202\242\202\251\n\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202"
    "\275\203\201\203\202\203\212\201[\203J\201[\203h\n\202\305\202\315\202\240\202\350\202\334\202"
    "\271\202\361\201B(\203Q\201[\203\200\203f\201[\203^\202\314\203Z\201[\203u\201A\n\203\215\201["
    "\203h\202\315\201A\203I\203v\203V\203\207\203\223\202\314\203\201\203\202\203\212\201[\203J\201["
    "\203h\n\203\201\203j\203\205\201[\202\251\202\347\211\302[\202\251]\224\\[\202\314\202\244]\202"
    "\305\202\267\201B)\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4C68[117] __attribute__((aligned(8))) = "Either Game Data was not loaded\nor the original Memory Card,\nfrom which the Game data was load"
    "ed,\n has been removed.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4CE0[4] __attribute__((aligned(8))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4CE4[4] __attribute__((aligned(4))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4CE8[4] __attribute__((aligned(8))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4CEC[4] __attribute__((aligned(4))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4CF0[92] __attribute__((aligned(8))) = "\203Q\201[\203\200\203f\201[\203^\202\252\203\215\201[\203h\202\263\202\352\202\304\202\242\202"
    "\310\202\242\202\251\n\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202"
    "\275\203\201\203\202\203\212\201[\203J\201[\203h\n\202\305\202\315\202\240\202\350\202\334\202"
    "\271\202\361\201B\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4D4C[5] __attribute__((aligned(4))) = "Data";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4D54[9] __attribute__((aligned(4))) = "File GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4D60[9] __attribute__((aligned(8))) = "File FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4D6C[9] __attribute__((aligned(4))) = "File SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4D78[9] __attribute__((aligned(8))) = "File ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4D84[8] __attribute__((aligned(4))) = "\203f\201[\203^\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4D8C[5] __attribute__((aligned(4))) = "Game";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4D94[11] __attribute__((aligned(4))) = "System GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DA0[11] __attribute__((aligned(8))) = "System FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DAC[11] __attribute__((aligned(4))) = "System SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DB8[11] __attribute__((aligned(8))) = "System ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DC4[8] __attribute__((aligned(4))) = "\203Q\201[\203\200\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DCC[6] __attribute__((aligned(4))) = "Debug";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DD4[10] __attribute__((aligned(4))) = "Debug GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DE0[10] __attribute__((aligned(8))) = "Debug FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DEC[10] __attribute__((aligned(4))) = "Debug SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4DF8[10] __attribute__((aligned(8))) = "Debug ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E04[12] __attribute__((aligned(4))) = "\203f\203o\203b\203O\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E10[7] __attribute__((aligned(8))) = "Replay";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E18[11] __attribute__((aligned(8))) = "Replay GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E24[11] __attribute__((aligned(4))) = "Replay FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E30[11] __attribute__((aligned(8))) = "Replay SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E3C[11] __attribute__((aligned(4))) = "Replay ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E48[12] __attribute__((aligned(8))) = "\203\212\203v\203\214\203C\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E54[7] __attribute__((aligned(4))) = "Emblem";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E5C[11] __attribute__((aligned(4))) = "Emblem GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E68[11] __attribute__((aligned(8))) = "Emblem FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E74[11] __attribute__((aligned(4))) = "Emblem SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E80[11] __attribute__((aligned(8))) = "Emblem ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E8C[12] __attribute__((aligned(4))) = "\203G\203\223\203u\203\214\203\200\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4E98[6] __attribute__((aligned(8))) = "Ghost";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4EA0[10] __attribute__((aligned(8))) = "Ghost GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4EAC[10] __attribute__((aligned(4))) = "Ghost FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4EB8[10] __attribute__((aligned(8))) = "Ghost SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4EC4[10] __attribute__((aligned(4))) = "Ghost ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4ED0[12] __attribute__((aligned(8))) = "\203S\201[\203X\203g\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4EDC[7] __attribute__((aligned(4))) = "Garage";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4EE4[11] __attribute__((aligned(4))) = "Custom GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4EF0[11] __attribute__((aligned(8))) = "Custom FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4EFC[11] __attribute__((aligned(4))) = "Custom SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4F08[11] __attribute__((aligned(8))) = "Custom ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4F14[12] __attribute__((aligned(4))) = "\203K\203\214\201[\203W\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4F20[5] __attribute__((aligned(8))) = "Game";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4F28[9] __attribute__((aligned(8))) = "Game GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4F34[9] __attribute__((aligned(4))) = "Game FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4F40[9] __attribute__((aligned(8))) = "Game SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4F4C[9] __attribute__((aligned(4))) = "Game ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4F58[8] __attribute__((aligned(8))) = "\203Q\201[\203\200\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_4F60[323] __attribute__((aligned(8))) = "There is not enough free space on the Memory Card\nin %s to save all types of new files.\nExisti"
    "ng F-ZERO GX files may be erased or overwritten.\n(To manage files on the Memory Card, please go"
    " to\nthe Memory Card management screen.) In order to save\na new file, the following number of f"
    "ree files\nand blocks must be available:";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_50A4[4] __attribute__((aligned(4))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_50A8[4] __attribute__((aligned(8))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_50AC[4] __attribute__((aligned(4))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_50B0[4] __attribute__((aligned(8))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_50B4[368] __attribute__((aligned(4))) = "\202\242\202\255\202\302\202\251\202\314\203f\201[\203^\202\315\203Z\201[\203u\202\305\202\253"
    "\202\334\202\271\202\361\201B\n%s\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311"
    "\213\363[\202\240]\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C"
    "\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]"
    "\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\n\203Z\201["
    "\203u\202\267\202\351\202\311\202\315\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340"
    "\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]"
    "\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305"
    "\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]"
    "\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202"
    "\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203"
    "\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202"
    "\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5224[67] __attribute__((aligned(4))) = "/bcffa0a0/1/bcffffff/ File and /bcffa0a0/        /bcffffff/ Blocks";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5268[4] __attribute__((aligned(8))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_526C[4] __attribute__((aligned(4))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5270[4] __attribute__((aligned(8))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5274[4] __attribute__((aligned(4))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5278[68] __attribute__((aligned(8))) = "\203t\203@\203C\203\213/bcffa0a0/1/bcffffff/\202\302 \202\306/bcffa0a0/%4d/bcffffff/\203u\203"
    "\215\203b\203N\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_52BC[68] __attribute__((aligned(4))) = "/bcffa0a0/1/bcffffff/ File and /bcffa0a0/\202R\201`%2d/bcffffff/ Blocks\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5300[4] __attribute__((aligned(8))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5304[4] __attribute__((aligned(4))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5308[4] __attribute__((aligned(8))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_530C[4] __attribute__((aligned(4))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5310[72] __attribute__((aligned(8))) = "\203t\203@\203C\203\213/bcffa0a0/1/bcffffff/\202\302 \202\306/bcffa0a0/\202R\201`%2d/bcffffff/"
    "\203u\203\215\203b\203N\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5358[53] __attribute__((aligned(8))) = "No Memory Card in SLOT.\nPlease insert a Memory Card.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5390[4] __attribute__((aligned(8))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5394[4] __attribute__((aligned(4))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5398[4] __attribute__((aligned(8))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_539C[4] __attribute__((aligned(4))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_53A0[88] __attribute__((aligned(8))) = "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350"
    "\202\334\202\271\202\361\201B\n\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m"
    "[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B"
    "\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_53F8[5] __attribute__((aligned(8))) = "SAVE";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5400[4] __attribute__((aligned(8))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5404[4] __attribute__((aligned(4))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5408[4] __attribute__((aligned(8))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_540C[4] __attribute__((aligned(4))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5410[8] __attribute__((aligned(8))) = "\203Z\201[\203u\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5418[5] __attribute__((aligned(8))) = "LOAD";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5420[4] __attribute__((aligned(8))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5424[4] __attribute__((aligned(4))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5428[4] __attribute__((aligned(8))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_542C[4] __attribute__((aligned(4))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5430[8] __attribute__((aligned(8))) = "\203\215\201[\203h\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5438[5] __attribute__((aligned(8))) = "COPY";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5440[4] __attribute__((aligned(8))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5444[4] __attribute__((aligned(4))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5448[4] __attribute__((aligned(8))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_544C[4] __attribute__((aligned(4))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5450[8] __attribute__((aligned(8))) = "\203R\203s\201[\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5458[6] __attribute__((aligned(8))) = "ERASE";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5460[4] __attribute__((aligned(8))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5464[4] __attribute__((aligned(4))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5468[4] __attribute__((aligned(8))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_546C[4] __attribute__((aligned(4))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5470[8] __attribute__((aligned(8))) = "\202\257 \202\267\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5478[52] __attribute__((aligned(8))) = "This Memory Card cannot be used.\nPlease remove it. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_54AC[4] __attribute__((aligned(4))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_54B0[4] __attribute__((aligned(8))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_54B4[4] __attribute__((aligned(4))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_54B8[4] __attribute__((aligned(8))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_54BC[84] __attribute__((aligned(4))) = "\202\261\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\265]\227p[\202"
    "\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J"
    "\201[\203h\202\360\224\262[\202\312]\202\242\202\304\202\255\202\276\202\263\202\242\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5510[83] __attribute__((aligned(8))) = "Accessing the Memory Card in Slot A. Do not touch the Memory Card or POWER Button.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5564[4] __attribute__((aligned(4))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5568[4] __attribute__((aligned(8))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_556C[4] __attribute__((aligned(4))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5570[4] __attribute__((aligned(8))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5574[76] __attribute__((aligned(4))) = "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206\202\305\202\267"
    "\201B\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d\214\271\202\311\220G\202\347\202"
    "\310\202\242\202\305\202\255\202\276\202\263\202\242\201B\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_55C0[7] __attribute__((aligned(8))) = "Saving";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_55C8[4] __attribute__((aligned(8))) = "GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_55CC[4] __attribute__((aligned(4))) = "FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_55D0[4] __attribute__((aligned(8))) = "SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_55D4[4] __attribute__((aligned(4))) = "ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_55D8[12] __attribute__((aligned(8))) = "\203Z\201[\203u\222\206\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_55E4[64] __attribute__((aligned(4))) = "Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\n";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5624[18] __attribute__((aligned(4))) = "LIST_NO_EXIST GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5638[18] __attribute__((aligned(8))) = "LIST_NO_EXIST FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_564C[18] __attribute__((aligned(4))) = "LIST_NO_EXIST SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5660[18] __attribute__((aligned(8))) = "LIST_NO_EXIST ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5674[220] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n\203f\201[\203^\202"
    "\2521\202\302\202\340\202\240\202\350\202\334\202\271\202\361\202\305\202\265\202\275\201B\n("
    "\202\261\202\355\202\352\202\275\203f\201[\203^\202\252\221\266[\202\273\202\361]\215\335[\202"
    "\264\202\242]\202\265\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J"
    "\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202"
    "\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314["
    "\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305"
    "\202\250\202\261\202\310\202\301\202\304\202\255\202\276\202\263\202\242)";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5750[121] __attribute__((aligned(8))) = "The data list on the Memory Card in SLOT\nhas been read. (Some F-ZERO GX files on\nthe Memory Ca"
    "rd in SLOT are corrupted.)";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_57CC[13] __attribute__((aligned(4))) = "LIST_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_57DC[13] __attribute__((aligned(4))) = "LIST_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_57EC[13] __attribute__((aligned(4))) = "LIST_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_57FC[13] __attribute__((aligned(4))) = "LIST_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_580C[224] __attribute__((aligned(4))) = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203f\201[\203^\203\212\203X"
    "\203g\202\360\223\307[\202\346]\202\335\202\261\202\335\202\334\202\265\202\275\201B\n(\202\261"
    "\202\355\202\352\202\275\203f\201[\203^\202\252\221\266[\202\273\202\361]\215\335[\202\264\202"
    "\242]\202\265\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h"
    "\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227"
    "\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275"
    "\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\202\250"
    "\202\261\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_58EC[111] __attribute__((aligned(4))) = "Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\nPlease go to Options to manage "
    "the Memory Card.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_595C[18] __attribute__((aligned(4))) = "LIST_NO_EXIST GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5970[18] __attribute__((aligned(8))) = "LIST_NO_EXIST FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5984[18] __attribute__((aligned(4))) = "LIST_NO_EXIST SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5998[18] __attribute__((aligned(8))) = "LIST_NO_EXIST ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 lbl_8_data_59AC[4] __attribute__((aligned(4))) = {
    0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_59B0[166] __attribute__((aligned(8))) = "The data list on the Memory Card in SLOT\nhas been read. (Some F-ZERO GX files on\nthe Memory Ca"
    "rd in SLOT are corrupted.\nPlease go to Options manage the Memory Card.)";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5A58[13] __attribute__((aligned(8))) = "LIST_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5A68[13] __attribute__((aligned(8))) = "LIST_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5A78[13] __attribute__((aligned(8))) = "LIST_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5A88[13] __attribute__((aligned(8))) = "LIST_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 lbl_8_data_5A98[4] __attribute__((aligned(8))) = {
    0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5A9C[168] __attribute__((aligned(4))) = "No Memory Card found in Slot A. Please re-insert the\noriginal Memory Card from which the Game d"
    "ata was loaded.\n\203\237 Button \201c Retry\n\203\240 Button \201c Continue without saving\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5B44[13] __attribute__((aligned(4))) = "LIST_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5B54[13] __attribute__((aligned(4))) = "LIST_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5B64[13] __attribute__((aligned(4))) = "LIST_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5B74[13] __attribute__((aligned(4))) = "LIST_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5B84[184] __attribute__((aligned(4))) = "\203X\203\215\203b\203g\202`\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\252\224\262"
    "[\202\312]\202\251\202\352\202\304\202\242\202\334\202\267\201B\n\203Q\201[\203\200\203f\201["
    "\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\202"
    "\360\n\203X\203\215\203b\203g\202`\202\311\202\263\202\265\202\304\203\237\203{\203^\203\223\202"
    "\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n\203L\203\203\203"
    "\223\203Z\203\213\202\267\202\351\202\311\202\315\203\240\202\360\211\237[\202\250]\202\265\202"
    "\304\202\255\202\276\202\263\202\242\201B\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5C3C[38] __attribute__((aligned(4))) = "Are you sure you\nwant to delete this\077";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5C64[13] __attribute__((aligned(4))) = "LIST_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5C74[13] __attribute__((aligned(4))) = "LIST_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5C84[13] __attribute__((aligned(4))) = "LIST_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5C94[13] __attribute__((aligned(4))) = "LIST_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5CA4[48] __attribute__((aligned(4))) = "\226{[\202\331\202\361]\223\226[\202\306\202\244]\202\311\217\301[\202\257]\202\265\202\304\202"
    "\340\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251\077\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5CD4[70] __attribute__((aligned(4))) = "The device in SLOT is not a Memory Card.\nPlease insert a Memory Card.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5D1C[13] __attribute__((aligned(4))) = "LIST_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5D2C[13] __attribute__((aligned(4))) = "LIST_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5D3C[13] __attribute__((aligned(4))) = "LIST_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5D4C[13] __attribute__((aligned(4))) = "LIST_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5D5C[104] __attribute__((aligned(4))) = "\203\201\203\202\203\212\201[\203J\201[\203h\210\310\212O\202\314\202\340\202\314\202\252\214"
    "\251[\202\335]\202\302\202\251\202\350\202\334\202\265\202\275\201B\n\202\261\202\314\202\334"
    "\202\334\202\305\202\315\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\252\225\333["
    "\202\331]\221\266[\202\274\202\361]\202\305\202\253\202\334\202\271\202\361\201B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5DC4[53] __attribute__((aligned(4))) = "Created Emblems cannot be\nsaved to this Memory Card.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5DFC[13] __attribute__((aligned(4))) = "LIST_END GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5E0C[13] __attribute__((aligned(4))) = "LIST_END FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5E1C[13] __attribute__((aligned(4))) = "LIST_END SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5E2C[13] __attribute__((aligned(4))) = "LIST_END ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5E3C[72] __attribute__((aligned(4))) = "\202\261\202\314\202\334\202\334\202\305\202\315\203G\203\223\203u\203\214\203\200\202\314\215"
    "\354[\202\263\202\254]\213\306[\202\345\202\244]\202\252\225\333[\202\331]\221\266[\202\274\202"
    "\361]\202\305\202\253\202\334\202\271\202\361\201B\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5E84[42] __attribute__((aligned(4))) = "The FILE Data exists in SLOT. \nOverwrite\077";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5EB0[20] __attribute__((aligned(8))) = "OVERWRITE_QUERY GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5EC4[20] __attribute__((aligned(4))) = "OVERWRITE_QUERY FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5ED8[20] __attribute__((aligned(8))) = "OVERWRITE_QUERY SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5EEC[20] __attribute__((aligned(4))) = "OVERWRITE_QUERY ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5F00[48] __attribute__((aligned(8))) = "    \217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\265\202\304\202\340\202\346\202\353"
    "\202\265\202\242\202\305\202\267\202\251\201H    \000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5F30[18] __attribute__((aligned(8))) = "Create a New File";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5F44[15] __attribute__((aligned(4))) = "NEW_CREATE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5F54[15] __attribute__((aligned(4))) = "NEW_CREATE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5F64[15] __attribute__((aligned(4))) = "NEW_CREATE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5F74[15] __attribute__((aligned(4))) = "NEW_CREATE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5F84[12] __attribute__((aligned(4))) = "\220V\213K\215\354\220\254\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5F90[19] __attribute__((aligned(8))) = "Create a new file.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5FA4[18] __attribute__((aligned(4))) = "NEW_CREATE_DO GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5FB8[18] __attribute__((aligned(8))) = "NEW_CREATE_DO FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5FCC[18] __attribute__((aligned(4))) = "NEW_CREATE_DO SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5FE0[18] __attribute__((aligned(8))) = "NEW_CREATE_DO ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_5FF4[32] __attribute__((aligned(4))) = "\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\265\202\334\202\267\201B"
    "\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6014[26] __attribute__((aligned(4))) = "Cannot create a new file.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6030[20] __attribute__((aligned(8))) = "NEW_CREATE_DONT GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6044[20] __attribute__((aligned(4))) = "NEW_CREATE_DONT FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6058[20] __attribute__((aligned(8))) = "NEW_CREATE_DONT SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_606C[20] __attribute__((aligned(4))) = "NEW_CREATE_DONT ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6080[36] __attribute__((aligned(8))) = "\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\305\202\253\202\334\202"
    "\271\202\361\201B\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_60A4[32] __attribute__((aligned(4))) = "%d block(s) of space available.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_60C4[15] __attribute__((aligned(4))) = "FREE_SPACE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_60D4[15] __attribute__((aligned(4))) = "FREE_SPACE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_60E4[15] __attribute__((aligned(4))) = "FREE_SPACE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_60F4[15] __attribute__((aligned(4))) = "FREE_SPACE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6104[20] __attribute__((aligned(4))) = "\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6118[49] __attribute__((aligned(8))) = "%d block(s) needed. (%d free block(s) available)";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_614C[20] __attribute__((aligned(4))) = "FREE_NEED_SPACE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6160[20] __attribute__((aligned(8))) = "FREE_NEED_SPACE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6174[20] __attribute__((aligned(4))) = "FREE_NEED_SPACE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6188[20] __attribute__((aligned(8))) = "FREE_NEED_SPACE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_619C[36] __attribute__((aligned(4))) = "%d\203u\203\215\203b\203N\225K\227v(\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N)";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_61C0[13] __attribute__((aligned(8))) = "Corrupt File";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_61D0[16] __attribute__((aligned(8))) = "BROKEN_FILE GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_61E0[16] __attribute__((aligned(8))) = "BROKEN_FILE FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_61F0[16] __attribute__((aligned(8))) = "BROKEN_FILE SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6200[16] __attribute__((aligned(8))) = "BROKEN_FILE ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6210[16] __attribute__((aligned(8))) = "\211\363\202\352\202\275\203t\203@\203C\203\213\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6220[44] __attribute__((aligned(8))) = "This file is corrupted and must be deleted.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_624C[20] __attribute__((aligned(4))) = "BROKEN_FILE_DEL GER";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6260[20] __attribute__((aligned(8))) = "BROKEN_FILE_DEL FRA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6274[20] __attribute__((aligned(4))) = "BROKEN_FILE_DEL SPA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6288[20] __attribute__((aligned(8))) = "BROKEN_FILE_DEL ITA";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_629C[52] __attribute__((aligned(4))) = "\202\261\202\314\203t\203@\203C\203\213\202\315\211\363\202\352\202\304\202\242\202\351\202\314"
    "\202\305\217\301\202\267\225K\227v\202\252\202\240\202\350\202\334\202\267\201B\000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
Obj_8_data_62D0 lbl_8_data_62D0 __attribute__((aligned(8))) = {
    {{(const char *)(&lbl_8_data_778), (const char *)(&lbl_8_data_7C8), (const char *)(&lbl_8_data_7D4), (const char *)(&lbl_8_data_7E0), (const char *)(&lbl_8_data_7EC), (const char *)(&lbl_8_data_7F8)}, {(const char *)(&lbl_8_data_864), (const char *)(&lbl_8_data_8A8), (const char *)(&lbl_8_data_8B8), (const char *)(&lbl_8_data_8C8), (const char *)(&lbl_8_data_8D8), (const char *)(&lbl_8_data_8E8)}, {(const char *)(&lbl_8_data_948), (const char *)(&lbl_8_data_9B8), (const char *)(&lbl_8_data_9C4), (const char *)(&lbl_8_data_9D0), (const char *)(&lbl_8_data_9DC), (const char *)(&lbl_8_data_9E8)}, {(const char *)(&lbl_8_data_AD0), (const char *)(&lbl_8_data_B28), (const char *)(&lbl_8_data_B34), (const char *)(&lbl_8_data_B40), (const char *)(&lbl_8_data_B4C), (const char *)(&lbl_8_data_B58)}, {(const char *)(&lbl_8_data_BC0), (const char *)(&lbl_8_data_BF4), (const char *)(&lbl_8_data_C0C), (const char *)(&lbl_8_data_C24), (const char *)(&lbl_8_data_C3C), (const char *)(&lbl_8_data_C54)}, {(const char *)(&lbl_8_data_C7C), (const char *)(&lbl_8_data_CAC), (const char *)(&lbl_8_data_CC4), (const char *)(&lbl_8_data_CDC), (const char *)(&lbl_8_data_CF4), (const char *)(&lbl_8_data_D0C)}, {(const char *)(&lbl_8_data_D34), (const char *)(&lbl_8_data_D64), (const char *)(&lbl_8_data_D7C), (const char *)(&lbl_8_data_D94), (const char *)(&lbl_8_data_DAC), (const char *)(&lbl_8_data_DC4)}, {(const char *)(&lbl_8_data_DF4), (const char *)(&lbl_8_data_E24), (const char *)(&lbl_8_data_E40), (const char *)(&lbl_8_data_E5C), (const char *)(&lbl_8_data_E78), (const char *)(&lbl_8_data_E94)}, {(const char *)(&lbl_8_data_EBC), (const char *)(&lbl_8_data_EF0), (const char *)(&lbl_8_data_F0C), (const char *)(&lbl_8_data_F28), (const char *)(&lbl_8_data_F44), (const char *)(&lbl_8_data_F60)}, {(const char *)(&lbl_8_data_F8C), (const char *)(&lbl_8_data_FD0), (const char *)(&lbl_8_data_FF0), (const char *)(&lbl_8_data_1010), (const char *)(&lbl_8_data_1030), (const char *)(&lbl_8_data_1050)}, {(const char *)(&lbl_8_data_1094), (const char *)(&lbl_8_data_10D8), (const char *)(&lbl_8_data_10F8), (const char *)(&lbl_8_data_1118), (const char *)(&lbl_8_data_1138), (const char *)(&lbl_8_data_1158)}, {(const char *)(&lbl_8_data_119C), (const char *)(&lbl_8_data_11CC), (const char *)(&lbl_8_data_11EC), (const char *)(&lbl_8_data_120C), (const char *)(&lbl_8_data_122C), (const char *)(&lbl_8_data_124C)}, {(const char *)(&lbl_8_data_127C), (const char *)(&lbl_8_data_12C0), (const char *)(&lbl_8_data_12E0), (const char *)(&lbl_8_data_1300), (const char *)(&lbl_8_data_1320), (const char *)(&lbl_8_data_1340)}, {(const char *)(&lbl_8_data_1384), (const char *)(&lbl_8_data_13C8), (const char *)(&lbl_8_data_13E8), (const char *)(&lbl_8_data_1408), (const char *)(&lbl_8_data_1428), (const char *)(&lbl_8_data_1448)}, {(const char *)(&lbl_8_data_148C), (const char *)(&lbl_8_data_14AC), (const char *)(&lbl_8_data_14BC), (const char *)(&lbl_8_data_14CC), (const char *)(&lbl_8_data_14DC), (const char *)(&lbl_8_data_14EC)}, {(const char *)(&lbl_8_data_1508), (const char *)(&lbl_8_data_151C), (const char *)(&lbl_8_data_152C), (const char *)(&lbl_8_data_153C), (const char *)(&lbl_8_data_154C), (const char *)(&lbl_8_data_155C)}, {(const char *)(&lbl_8_data_156C), (const char *)(&lbl_8_data_15A0), (const char *)(&lbl_8_data_15B8), (const char *)(&lbl_8_data_15D0), (const char *)(&lbl_8_data_15E8), (const char *)(&lbl_8_data_1600)}, {(const char *)(&lbl_8_data_1634), (const char *)(&lbl_8_data_1668), (const char *)(&lbl_8_data_1680), (const char *)(&lbl_8_data_1698), (const char *)(&lbl_8_data_16B0), (const char *)(&lbl_8_data_16C8)}, {(const char *)(&lbl_8_data_16FC), (const char *)(&lbl_8_data_171C), (const char *)(&lbl_8_data_1734), (const char *)(&lbl_8_data_174C), (const char *)(&lbl_8_data_1764), (const char *)(&lbl_8_data_177C)}, {(const char *)(&lbl_8_data_17A0), (const char *)(&lbl_8_data_17D4), (const char *)(&lbl_8_data_17F0), (const char *)(&lbl_8_data_180C), (const char *)(&lbl_8_data_1828), (const char *)(&lbl_8_data_1844)}, {(const char *)(&lbl_8_data_1874), (const char *)(&lbl_8_data_18AC), (const char *)(&lbl_8_data_18C8), (const char *)(&lbl_8_data_18E4), (const char *)(&lbl_8_data_1900), (const char *)(&lbl_8_data_191C)}, {(const char *)(&lbl_8_data_1954), (const char *)(&lbl_8_data_1994), (const char *)(&lbl_8_data_19B4), (const char *)(&lbl_8_data_19D4), (const char *)(&lbl_8_data_19F4), (const char *)(&lbl_8_data_1A14)}, {(const char *)(&lbl_8_data_1A54), (const char *)(&lbl_8_data_1A90), (const char *)(&lbl_8_data_1AB0), (const char *)(&lbl_8_data_1AD0), (const char *)(&lbl_8_data_1AF0), (const char *)(&lbl_8_data_1B10)}, {(const char *)(&lbl_8_data_1B50), (const char *)(&lbl_8_data_1B8C), (const char *)(&lbl_8_data_1BAC), (const char *)(&lbl_8_data_1BCC), (const char *)(&lbl_8_data_1BEC), (const char *)(&lbl_8_data_1C0C)}, {(const char *)(&lbl_8_data_1C50), (const char *)(&lbl_8_data_1C90), (const char *)(&lbl_8_data_1CB0), (const char *)(&lbl_8_data_1CD0), (const char *)(&lbl_8_data_1CF0), (const char *)(&lbl_8_data_1D10)}, {(const char *)(&lbl_8_data_1D4C), (const char *)(&lbl_8_data_1D8C), (const char *)(&lbl_8_data_1DAC), (const char *)(&lbl_8_data_1DCC), (const char *)(&lbl_8_data_1DEC), (const char *)(&lbl_8_data_1E0C)}, {(const char *)(&lbl_8_data_1E4C), (const char *)(&lbl_8_data_1E78), (const char *)(&lbl_8_data_1E90), (const char *)(&lbl_8_data_1EA8), (const char *)(&lbl_8_data_1EC0), (const char *)(&lbl_8_data_1ED8)}, {(const char *)(&lbl_8_data_1F04), (const char *)(&lbl_8_data_1F60), (const char *)(&lbl_8_data_1F78), (const char *)(&lbl_8_data_1F90), (const char *)(&lbl_8_data_1FA8), (const char *)(&lbl_8_data_1FC0)}, {(const char *)(&lbl_8_data_202C), (const char *)(&lbl_8_data_205C), (const char *)(&lbl_8_data_206C), (const char *)(&lbl_8_data_207C), (const char *)(&lbl_8_data_208C), (const char *)(&lbl_8_data_209C)}, {(const char *)(&lbl_8_data_20D4), (const char *)(&lbl_8_data_2128), (const char *)(&lbl_8_data_213C), (const char *)(&lbl_8_data_2150), (const char *)(&lbl_8_data_2164), (const char *)(&lbl_8_data_2178)}, {(const char *)(&lbl_8_data_21C0), (const char *)(&lbl_8_data_2204), (const char *)(&lbl_8_data_2214), (const char *)(&lbl_8_data_2224), (const char *)(&lbl_8_data_2234), (const char *)(&lbl_8_data_2244)}, {(const char *)(&lbl_8_data_2288), (const char *)(&lbl_8_data_22C0), (const char *)(&lbl_8_data_22D4), (const char *)(&lbl_8_data_22E8), (const char *)(&lbl_8_data_22FC), (const char *)(&lbl_8_data_2310)}, {(const char *)(&lbl_8_data_2354), (const char *)(&lbl_8_data_238C), (const char *)(&lbl_8_data_239C), (const char *)(&lbl_8_data_23AC), (const char *)(&lbl_8_data_23BC), (const char *)(&lbl_8_data_23CC)}, {(const char *)(&lbl_8_data_2410), (const char *)(&lbl_8_data_2470), (const char *)(&lbl_8_data_2480), (const char *)(&lbl_8_data_2490), (const char *)(&lbl_8_data_24A0), (const char *)(&lbl_8_data_24B0)}, {(const char *)(&lbl_8_data_2508), (const char *)(&lbl_8_data_2544), (const char *)(&lbl_8_data_2554), (const char *)(&lbl_8_data_2564), (const char *)(&lbl_8_data_2574), (const char *)(&lbl_8_data_2584)}, {(const char *)(&lbl_8_data_25DC), (const char *)(&lbl_8_data_263C), (const char *)(&lbl_8_data_2650), (const char *)(&lbl_8_data_2664), (const char *)(&lbl_8_data_2678), (const char *)(&lbl_8_data_268C)}, {(const char *)(&lbl_8_data_26F8), (const char *)(&lbl_8_data_2720), (const char *)(&lbl_8_data_2734), (const char *)(&lbl_8_data_2748), (const char *)(&lbl_8_data_275C), (const char *)(&lbl_8_data_2770)}, {(const char *)(&lbl_8_data_27AC), (const char *)(&lbl_8_data_27B4), (const char *)(&lbl_8_data_27C0), (const char *)(&lbl_8_data_27CC), (const char *)(&lbl_8_data_27D8), (const char *)(&lbl_8_data_27E4)}, {(const char *)(&lbl_8_data_27F0), (const char *)(&lbl_8_data_27F8), (const char *)(&lbl_8_data_2804), (const char *)(&lbl_8_data_2810), (const char *)(&lbl_8_data_281C), (const char *)(&lbl_8_data_2828)}, {(const char *)(&lbl_8_data_2834), (const char *)(&lbl_8_data_2838), (const char *)(&lbl_8_data_2840), (const char *)(&lbl_8_data_2848), (const char *)(&lbl_8_data_2850), (const char *)(&lbl_8_data_2858)}, {(const char *)(&lbl_8_data_2860), (const char *)(&lbl_8_data_2864), (const char *)(&lbl_8_data_286C), (const char *)(&lbl_8_data_2874), (const char *)(&lbl_8_data_287C), (const char *)(&lbl_8_data_2884)}, {(const char *)(&lbl_8_data_288C), (const char *)(&lbl_8_data_28C8), (const char *)(&lbl_8_data_28DC), (const char *)(&lbl_8_data_28F0), (const char *)(&lbl_8_data_2904), (const char *)(&lbl_8_data_2918)}, {(const char *)(&lbl_8_data_2958), (const char *)(&lbl_8_data_2AE8), (const char *)(&lbl_8_data_2AF4), (const char *)(&lbl_8_data_2B00), (const char *)(&lbl_8_data_2B0C), (const char *)(&lbl_8_data_2B18)}, {(const char *)(&lbl_8_data_2D68), (const char *)(&lbl_8_data_2E4C), (const char *)(&lbl_8_data_2E58), (const char *)(&lbl_8_data_2E64), (const char *)(&lbl_8_data_2E70), (const char *)(&lbl_8_data_2E7C)}, {(const char *)(&lbl_8_data_2FD8), (const char *)(&lbl_8_data_3168), (const char *)(&lbl_8_data_3178), (const char *)(&lbl_8_data_3188), (const char *)(&lbl_8_data_3198), (const char *)(&lbl_8_data_31A8)}, {(const char *)(&lbl_8_data_33F8), (const char *)(&lbl_8_data_34DC), (const char *)(&lbl_8_data_34F0), (const char *)(&lbl_8_data_3504), (const char *)(&lbl_8_data_3518), (const char *)(&lbl_8_data_352C)}, {(const char *)(&lbl_8_data_3688), (const char *)(&lbl_8_data_36DC), (const char *)(&lbl_8_data_36F0), (const char *)(&lbl_8_data_3704), (const char *)(&lbl_8_data_3718), (const char *)(&lbl_8_data_372C)}, {(const char *)(&lbl_8_data_378C), (const char *)(&lbl_8_data_37B4), (const char *)(&lbl_8_data_37CC), (const char *)(&lbl_8_data_37E4), (const char *)(&lbl_8_data_37FC), (const char *)(&lbl_8_data_3814)}, {(const char *)(&lbl_8_data_3850), (const char *)(&lbl_8_data_3884), (const char *)(&lbl_8_data_3894), (const char *)(&lbl_8_data_38A4), (const char *)(&lbl_8_data_38B4), (const char *)(&lbl_8_data_38C4)}, {(const char *)(&lbl_8_data_3904), (const char *)(&lbl_8_data_391C), (const char *)(&lbl_8_data_3930), (const char *)(&lbl_8_data_3944), (const char *)(&lbl_8_data_3958), (const char *)(&lbl_8_data_396C)}, {(const char *)(&lbl_8_data_3988), (const char *)(&lbl_8_data_3990), (const char *)(&lbl_8_data_399C), (const char *)(&lbl_8_data_39A8), (const char *)(&lbl_8_data_39B4), (const char *)(&lbl_8_data_39C0)}, {(const char *)(&lbl_8_data_39CC), (const char *)(&lbl_8_data_3A04), (const char *)(&lbl_8_data_3A14), (const char *)(&lbl_8_data_3A24), (const char *)(&lbl_8_data_3A34), (const char *)(&lbl_8_data_3A44)}, {(const char *)(&lbl_8_data_3A88), (const char *)(&lbl_8_data_3AB4), (const char *)(&lbl_8_data_3AC4), (const char *)(&lbl_8_data_3AD4), (const char *)(&lbl_8_data_3AE4), (const char *)(&lbl_8_data_3AF4)}, {(const char *)(&lbl_8_data_3B2C), (const char *)(&lbl_8_data_3B6C), (const char *)(&lbl_8_data_3B7C), (const char *)(&lbl_8_data_3B8C), (const char *)(&lbl_8_data_3B9C), (const char *)(&lbl_8_data_3BAC)}, {(const char *)(&lbl_8_data_3BF0), (const char *)(&lbl_8_data_3C48), (const char *)(&lbl_8_data_3C58), (const char *)(&lbl_8_data_3C68), (const char *)(&lbl_8_data_3C78), (const char *)(&lbl_8_data_3C88)}, {(const char *)(&lbl_8_data_3CCC), (const char *)(&lbl_8_data_3D14), (const char *)(&lbl_8_data_3D20), (const char *)(&lbl_8_data_3D2C), (const char *)(&lbl_8_data_3D38), (const char *)(&lbl_8_data_3D44)}, {(const char *)(&lbl_8_data_3D98), (const char *)(&lbl_8_data_3DCC), (const char *)(&lbl_8_data_3DD8), (const char *)(&lbl_8_data_3DE4), (const char *)(&lbl_8_data_3DF0), (const char *)(&lbl_8_data_3DFC)}, {(const char *)(&lbl_8_data_3E30), (const char *)(&lbl_8_data_3E68), (const char *)(&lbl_8_data_3E74), (const char *)(&lbl_8_data_3E80), (const char *)(&lbl_8_data_3E8C), (const char *)(&lbl_8_data_3E98)}, {(const char *)(&lbl_8_data_3ECC), (const char *)(&lbl_8_data_3F00), (const char *)(&lbl_8_data_3F0C), (const char *)(&lbl_8_data_3F18), (const char *)(&lbl_8_data_3F24), (const char *)(&lbl_8_data_3F30)}, {(const char *)(&lbl_8_data_3F64), (const char *)(&lbl_8_data_3F9C), (const char *)(&lbl_8_data_3FA8), (const char *)(&lbl_8_data_3FB4), (const char *)(&lbl_8_data_3FC0), (const char *)(&lbl_8_data_3FCC)}, {(const char *)(&lbl_8_data_4000), (const char *)(&lbl_8_data_403C), (const char *)(&lbl_8_data_404C), (const char *)(&lbl_8_data_405C), (const char *)(&lbl_8_data_406C), (const char *)(&lbl_8_data_407C)}, {(const char *)(&lbl_8_data_40A4), (const char *)(&lbl_8_data_40D4), (const char *)(&lbl_8_data_40E8), (const char *)(&lbl_8_data_40FC), (const char *)(&lbl_8_data_4110), (const char *)(&lbl_8_data_4124)}, {(const char *)(&lbl_8_data_4160), (const char *)(&lbl_8_data_419C), (const char *)(&lbl_8_data_41AC), (const char *)(&lbl_8_data_41BC), (const char *)(&lbl_8_data_41CC), (const char *)(&lbl_8_data_41DC)}, {(const char *)(&lbl_8_data_4218), (const char *)(&lbl_8_data_4240), (const char *)(&lbl_8_data_4250), (const char *)(&lbl_8_data_4260), (const char *)(&lbl_8_data_4270), (const char *)(&lbl_8_data_4280)}, {(const char *)(&lbl_8_data_42C4), (const char *)(&lbl_8_data_4304), (const char *)(&lbl_8_data_4314), (const char *)(&lbl_8_data_4324), (const char *)(&lbl_8_data_4334), (const char *)(&lbl_8_data_4344)}, {(const char *)(&lbl_8_data_4384), (const char *)(&lbl_8_data_43BC), (const char *)(&lbl_8_data_43CC), (const char *)(&lbl_8_data_43DC), (const char *)(&lbl_8_data_43EC), (const char *)(&lbl_8_data_43FC)}, {(const char *)(&lbl_8_data_4424), (const char *)(&lbl_8_data_4434), (const char *)(&lbl_8_data_4444), (const char *)(&lbl_8_data_4454), (const char *)(&lbl_8_data_4464), (const char *)(&lbl_8_data_4474)}, {(const char *)(&lbl_8_data_4484), (const char *)(&lbl_8_data_4490), (const char *)(&lbl_8_data_44A0), (const char *)(&lbl_8_data_44B0), (const char *)(&lbl_8_data_44C0), (const char *)(&lbl_8_data_44D0)}, {(const char *)(&lbl_8_data_44DC), (const char *)(&lbl_8_data_44EC), (const char *)(&lbl_8_data_44FC), (const char *)(&lbl_8_data_450C), (const char *)(&lbl_8_data_451C), (const char *)(&lbl_8_data_452C)}, {(const char *)(&lbl_8_data_453C), (const char *)(&lbl_8_data_454C), (const char *)(&lbl_8_data_455C), (const char *)(&lbl_8_data_456C), (const char *)(&lbl_8_data_457C), (const char *)(&lbl_8_data_458C)}, {(const char *)(&lbl_8_data_459C), (const char *)(&lbl_8_data_45F0), (const char *)(&lbl_8_data_45FC), (const char *)(&lbl_8_data_4608), (const char *)(&lbl_8_data_4614), (const char *)(&lbl_8_data_4620)}, {(const char *)(&lbl_8_data_4688), (const char *)(&lbl_8_data_46DC), (const char *)(&lbl_8_data_46E8), (const char *)(&lbl_8_data_46F4), (const char *)(&lbl_8_data_4700), (const char *)(&lbl_8_data_470C)}, {(const char *)(&lbl_8_data_4774), (const char *)(&lbl_8_data_47A0), (const char *)(&lbl_8_data_47B0), (const char *)(&lbl_8_data_47C0), (const char *)(&lbl_8_data_47D0), (const char *)(&lbl_8_data_47E0)}, {(const char *)(&lbl_8_data_480C), (const char *)(&lbl_8_data_483C), (const char *)(&lbl_8_data_484C), (const char *)(&lbl_8_data_485C), (const char *)(&lbl_8_data_486C), (const char *)(&lbl_8_data_487C)}, {(const char *)(&lbl_8_data_48B0), (const char *)(&lbl_8_data_4948), (const char *)(&lbl_8_data_4960), (const char *)(&lbl_8_data_4978), (const char *)(&lbl_8_data_4990), (const char *)(&lbl_8_data_49A8)}, {(const char *)(&lbl_8_data_4A34), (const char *)(&lbl_8_data_4A78), (const char *)(&lbl_8_data_4A90), (const char *)(&lbl_8_data_4AA8), (const char *)(&lbl_8_data_4AC0), (const char *)(&lbl_8_data_4AD8)}, {(const char *)(&lbl_8_data_4B28), (const char *)(&lbl_8_data_4B9C), (const char *)(&lbl_8_data_4BA0), (const char *)(&lbl_8_data_4BA4), (const char *)(&lbl_8_data_4BA8), (const char *)(&lbl_8_data_4BAC)}, {(const char *)(&lbl_8_data_4C68), (const char *)(&lbl_8_data_4CE0), (const char *)(&lbl_8_data_4CE4), (const char *)(&lbl_8_data_4CE8), (const char *)(&lbl_8_data_4CEC), (const char *)(&lbl_8_data_4CF0)}, {(const char *)(&lbl_8_data_4D4C), (const char *)(&lbl_8_data_4D54), (const char *)(&lbl_8_data_4D60), (const char *)(&lbl_8_data_4D6C), (const char *)(&lbl_8_data_4D78), (const char *)(&lbl_8_data_4D84)}, {(const char *)(&lbl_8_data_4D8C), (const char *)(&lbl_8_data_4D94), (const char *)(&lbl_8_data_4DA0), (const char *)(&lbl_8_data_4DAC), (const char *)(&lbl_8_data_4DB8), (const char *)(&lbl_8_data_4DC4)}, {(const char *)(&lbl_8_data_4DCC), (const char *)(&lbl_8_data_4DD4), (const char *)(&lbl_8_data_4DE0), (const char *)(&lbl_8_data_4DEC), (const char *)(&lbl_8_data_4DF8), (const char *)(&lbl_8_data_4E04)}, {(const char *)(&lbl_8_data_4E10), (const char *)(&lbl_8_data_4E18), (const char *)(&lbl_8_data_4E24), (const char *)(&lbl_8_data_4E30), (const char *)(&lbl_8_data_4E3C), (const char *)(&lbl_8_data_4E48)}, {(const char *)(&lbl_8_data_4E54), (const char *)(&lbl_8_data_4E5C), (const char *)(&lbl_8_data_4E68), (const char *)(&lbl_8_data_4E74), (const char *)(&lbl_8_data_4E80), (const char *)(&lbl_8_data_4E8C)}, {(const char *)(&lbl_8_data_4E98), (const char *)(&lbl_8_data_4EA0), (const char *)(&lbl_8_data_4EAC), (const char *)(&lbl_8_data_4EB8), (const char *)(&lbl_8_data_4EC4), (const char *)(&lbl_8_data_4ED0)}, {(const char *)(&lbl_8_data_4EDC), (const char *)(&lbl_8_data_4EE4), (const char *)(&lbl_8_data_4EF0), (const char *)(&lbl_8_data_4EFC), (const char *)(&lbl_8_data_4F08), (const char *)(&lbl_8_data_4F14)}, {(const char *)(&lbl_8_data_4F20), (const char *)(&lbl_8_data_4F28), (const char *)(&lbl_8_data_4F34), (const char *)(&lbl_8_data_4F40), (const char *)(&lbl_8_data_4F4C), (const char *)(&lbl_8_data_4F58)}, {(const char *)(&lbl_8_data_4F60), (const char *)(&lbl_8_data_50A4), (const char *)(&lbl_8_data_50A8), (const char *)(&lbl_8_data_50AC), (const char *)(&lbl_8_data_50B0), (const char *)(&lbl_8_data_50B4)}, {(const char *)(&lbl_8_data_5224), (const char *)(&lbl_8_data_5268), (const char *)(&lbl_8_data_526C), (const char *)(&lbl_8_data_5270), (const char *)(&lbl_8_data_5274), (const char *)(&lbl_8_data_5278)}, {(const char *)(&lbl_8_data_52BC), (const char *)(&lbl_8_data_5300), (const char *)(&lbl_8_data_5304), (const char *)(&lbl_8_data_5308), (const char *)(&lbl_8_data_530C), (const char *)(&lbl_8_data_5310)}, {(const char *)(&lbl_8_data_5358), (const char *)(&lbl_8_data_5390), (const char *)(&lbl_8_data_5394), (const char *)(&lbl_8_data_5398), (const char *)(&lbl_8_data_539C), (const char *)(&lbl_8_data_53A0)}, {(const char *)(&lbl_8_data_53F8), (const char *)(&lbl_8_data_5400), (const char *)(&lbl_8_data_5404), (const char *)(&lbl_8_data_5408), (const char *)(&lbl_8_data_540C), (const char *)(&lbl_8_data_5410)}, {(const char *)(&lbl_8_data_5418), (const char *)(&lbl_8_data_5420), (const char *)(&lbl_8_data_5424), (const char *)(&lbl_8_data_5428), (const char *)(&lbl_8_data_542C), (const char *)(&lbl_8_data_5430)}, {(const char *)(&lbl_8_data_5438), (const char *)(&lbl_8_data_5440), (const char *)(&lbl_8_data_5444), (const char *)(&lbl_8_data_5448), (const char *)(&lbl_8_data_544C), (const char *)(&lbl_8_data_5450)}, {(const char *)(&lbl_8_data_5458), (const char *)(&lbl_8_data_5460), (const char *)(&lbl_8_data_5464), (const char *)(&lbl_8_data_5468), (const char *)(&lbl_8_data_546C), (const char *)(&lbl_8_data_5470)}, {(const char *)(&lbl_8_data_5478), (const char *)(&lbl_8_data_54AC), (const char *)(&lbl_8_data_54B0), (const char *)(&lbl_8_data_54B4), (const char *)(&lbl_8_data_54B8), (const char *)(&lbl_8_data_54BC)}, {(const char *)(&lbl_8_data_5510), (const char *)(&lbl_8_data_5564), (const char *)(&lbl_8_data_5568), (const char *)(&lbl_8_data_556C), (const char *)(&lbl_8_data_5570), (const char *)(&lbl_8_data_5574)}, {(const char *)(&lbl_8_data_55C0), (const char *)(&lbl_8_data_55C8), (const char *)(&lbl_8_data_55CC), (const char *)(&lbl_8_data_55D0), (const char *)(&lbl_8_data_55D4), (const char *)(&lbl_8_data_55D8)}, {(const char *)(&lbl_8_data_55E4), (const char *)(&lbl_8_data_5624), (const char *)(&lbl_8_data_5638), (const char *)(&lbl_8_data_564C), (const char *)(&lbl_8_data_5660), (const char *)(&lbl_8_data_5674)}, {(const char *)(&lbl_8_data_5750), (const char *)(&lbl_8_data_57CC), (const char *)(&lbl_8_data_57DC), (const char *)(&lbl_8_data_57EC), (const char *)(&lbl_8_data_57FC), (const char *)(&lbl_8_data_580C)}, {(const char *)(&lbl_8_data_58EC), (const char *)(&lbl_8_data_595C), (const char *)(&lbl_8_data_5970), (const char *)(&lbl_8_data_5984), (const char *)(&lbl_8_data_5998), (const char *)(&lbl_8_data_59AC)}, {(const char *)(&lbl_8_data_59B0), (const char *)(&lbl_8_data_5A58), (const char *)(&lbl_8_data_5A68), (const char *)(&lbl_8_data_5A78), (const char *)(&lbl_8_data_5A88), (const char *)(&lbl_8_data_5A98)}, {(const char *)(&lbl_8_data_5A9C), (const char *)(&lbl_8_data_5B44), (const char *)(&lbl_8_data_5B54), (const char *)(&lbl_8_data_5B64), (const char *)(&lbl_8_data_5B74), (const char *)(&lbl_8_data_5B84)}, {(const char *)(&lbl_8_data_5C3C), (const char *)(&lbl_8_data_5C64), (const char *)(&lbl_8_data_5C74), (const char *)(&lbl_8_data_5C84), (const char *)(&lbl_8_data_5C94), (const char *)(&lbl_8_data_5CA4)}, {(const char *)(&lbl_8_data_5CD4), (const char *)(&lbl_8_data_5D1C), (const char *)(&lbl_8_data_5D2C), (const char *)(&lbl_8_data_5D3C), (const char *)(&lbl_8_data_5D4C), (const char *)(&lbl_8_data_5D5C)}, {(const char *)(&lbl_8_data_5DC4), (const char *)(&lbl_8_data_5DFC), (const char *)(&lbl_8_data_5E0C), (const char *)(&lbl_8_data_5E1C), (const char *)(&lbl_8_data_5E2C), (const char *)(&lbl_8_data_5E3C)}, {(const char *)(&lbl_8_data_5E84), (const char *)(&lbl_8_data_5EB0), (const char *)(&lbl_8_data_5EC4), (const char *)(&lbl_8_data_5ED8), (const char *)(&lbl_8_data_5EEC), (const char *)(&lbl_8_data_5F00)}, {(const char *)(&lbl_8_data_5F30), (const char *)(&lbl_8_data_5F44), (const char *)(&lbl_8_data_5F54), (const char *)(&lbl_8_data_5F64), (const char *)(&lbl_8_data_5F74), (const char *)(&lbl_8_data_5F84)}, {(const char *)(&lbl_8_data_5F90), (const char *)(&lbl_8_data_5FA4), (const char *)(&lbl_8_data_5FB8), (const char *)(&lbl_8_data_5FCC), (const char *)(&lbl_8_data_5FE0), (const char *)(&lbl_8_data_5FF4)}, {(const char *)(&lbl_8_data_6014), (const char *)(&lbl_8_data_6030), (const char *)(&lbl_8_data_6044), (const char *)(&lbl_8_data_6058), (const char *)(&lbl_8_data_606C), (const char *)(&lbl_8_data_6080)}, {(const char *)(&lbl_8_data_60A4), (const char *)(&lbl_8_data_60C4), (const char *)(&lbl_8_data_60D4), (const char *)(&lbl_8_data_60E4), (const char *)(&lbl_8_data_60F4), (const char *)(&lbl_8_data_6104)}, {(const char *)(&lbl_8_data_6118), (const char *)(&lbl_8_data_614C), (const char *)(&lbl_8_data_6160), (const char *)(&lbl_8_data_6174), (const char *)(&lbl_8_data_6188), (const char *)(&lbl_8_data_619C)}, {(const char *)(&lbl_8_data_61C0), (const char *)(&lbl_8_data_61D0), (const char *)(&lbl_8_data_61E0), (const char *)(&lbl_8_data_61F0), (const char *)(&lbl_8_data_6200), (const char *)(&lbl_8_data_6210)}, {(const char *)(&lbl_8_data_6220), (const char *)(&lbl_8_data_624C), (const char *)(&lbl_8_data_6260), (const char *)(&lbl_8_data_6274), (const char *)(&lbl_8_data_6288), (const char *)(&lbl_8_data_629C)}}
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6D68[79] __attribute__((aligned(8))) = "A Memory Card is not inserted in Slot A.\nPlease properly insert a Memory Card.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 lbl_8_data_6DB8[4] __attribute__((aligned(8))) = {
    0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6DBC[113] __attribute__((aligned(4))) = "\x83X\x83\x8D\x83" "b\x83gA\x82\xC9\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xAA\x8C\xA9[\x82\xDD]\x82\xC2\x82\xA9\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x90\xDA[\x82\xB9\x82\xC2]\x91\xB1[\x82\xBC\x82\xAD]\x82\xF0\x8Am[\x82\xA9\x82\xAD]\x94" "F[\x82\xC9\x82\xF1]\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_6E30[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_6D68,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DBC
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6E48[64] __attribute__((aligned(8))) = "There are %d blocks of free space\non the Memory Card in Slot A.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6E88[59] __attribute__((aligned(8))) = "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\n%d\x83u\x83\x8D\x83" "b\x83N\x82\xCC\x8B\xF3[\x82\xA0]\x82\xAB\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB7";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_6EC4[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_6E48,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6E88
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6EDC[29] __attribute__((aligned(4))) = "The game could not be saved.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6EFC[37] __attribute__((aligned(4))) = "\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xCD\x83Z\x81[\x83u\x82\xB3\x82\xEA\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_6F24[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_6EDC,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6EFC
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_6F3C[484] __attribute__((aligned(4))) = "There is not enough free space on the Memory Card\nin Slot A to save all types of new files .\nE"
    "xisting F-ZERO GX files may be erased or overwritten.\n(To manage files on the Memory Card, plea"
    "se go to the\nNintendo GameCube Memory Card management screen.)\nIn order to save a new file, th"
    "e following number of\nfree files and blocks must be available:\nGame 1 file and 4 blocks\nGarag"
    "e 1 file and 18 blocks\nGhost 1 file and 3 blocks\nEmblem 1 file and 3 blocks\nReplay 1 file and"
    " 3\201`13 blocks\n";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7120[221] __attribute__((aligned(8))) = "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x8B\xF3\x82\xAB\x97" "e\x97\xCA\x82\xAA\x82\xC8\x82\xA2\x82\xA9\x81" "A\x83t\x83@\x83" "C\x83\x8B\x90\x94\x82\xCC\x90\xA7\x8C\xC0\x82\xF0\n\x89z\x82\xA6\x82\xC4\x82\xB5\x82\xDC\x82\xA2\x82\xDC\x82\xB7\x81" "B\x83Z\x81[\x83u\x82\xB7\x82\xE9\x82\xC9\x82\xCD\x8F\xAD\x82\xC8\x82\xAD\x82\xC6\x82\xE0\x83t\x83@\x83" "C\x83\x8B" "1\x82\xC2\x82\xC6\n4\x83u\x83\x8D\x83" "b\x83N\x95K\x97v\x82\xC5\x82\xB7\x81" "B(\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x93\xE0\x97" "e\x82\xF0\x90\xAE\x97\x9D\x82\xB7\x82\xE9\x82\xC9\x82\xCD\x81" "A\n\x96{\x91\xCC\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x89\xE6\x96\xCA\x82\xC5\x8Ds\x82\xC8\x82\xC1\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2)";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7200[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_6F3C,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_7120
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7218[59] __attribute__((aligned(8))) = "The Memory Card in Slot A\nis corrupted and cannot be used.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7254[27] __attribute__((aligned(4))) = "\x83G\x83\x93\x83R\x81[\x83h\x82\xAA\x82\xA8\x82\xA9\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xE6";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7270[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7218,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_7254
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7288[58] __attribute__((aligned(8))) = "The Memory Card in Slot A is damaged\nand cannot be used. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_72C4[81] __attribute__((aligned(4))) = "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x81" "A\x83" "f\x81[\x83^\x82\xAA\n\x82\xB1\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82\xCC\x82\xC5\x8Eg[\x82\xB5]\x97p[\x82\xE6\x82\xA4]\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7318[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7288,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_72C4
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7330[42] __attribute__((aligned(8))) = "Please insert a Memory Card into Slot A. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_735C[60] __attribute__((aligned(4))) = "\x83X\x83\x8D\x83" "b\x83gA\x82\xC9\x8Eg[\x82\xB5]\x97p[\x82\xE6\x82\xA4]\x82\xB7\x82\xE9\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x82\xB3\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7398[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7330,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_735C
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_73B0[68] __attribute__((aligned(8))) = "The device in Slot A is not supported.\nPlease insert a Memory Card.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_73F4[67] __attribute__((aligned(4))) = "\x83X\x83\x8D\x83" "b\x83gA\x82\xC9\x82\xCD\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x88\xC8[\x82\xA2]\x8AO[\x82\xAA\x82\xA2]\x82\xCC\x82\xE0\x82\xCC\x82\xAA\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7438[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_73B0,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_73F4
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7450[42] __attribute__((aligned(8))) = "\x83\x9F\x81" "cContinue without saving\n\x83\xB2\x81" "cTry again";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_747C[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7450,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7494[54] __attribute__((aligned(4))) = "Game Data cannot be loaded.\nContinue without saving\077 ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_74CC[63] __attribute__((aligned(4))) = "\x82\xB1\x82\xCC\x82\xDC\x82\xDC\x82\xC5\x82\xCD\x81" "A\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xF0\n\x83\x8D\x81[\x83h\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x82\xAA\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9?";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_750C[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7494,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_74CC
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7524[54] __attribute__((aligned(4))) = "Game Data cannot be saved.\n Continue without saving\077 ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_755C[63] __attribute__((aligned(4))) = "\x82\xB1\x82\xCC\x82\xDC\x82\xDC\x82\xC5\x82\xCD\x81" "A\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xF0\n\x83Z\x81[\x83u\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x82\xAA\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9?";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_759C[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7524,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_755C
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_75B4[101] __attribute__((aligned(4))) = "Game Data could not be saved.\n You can save and load data from\n the Memory Card menu under Opt"
    "ions. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_761C[131] __attribute__((aligned(4))) = "\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xCD\x83\x8D\x81[\x83h\x82\xB3\x82\xEA\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81" "B\n\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xCC\x83Z\x81[\x83u\x81" "A\x83\x8D\x81[\x83h\x82\xCD\x81" "A\n\x83I\x83v\x83V\x83\x87\x83\x93\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x83\x81\x83j\x83\x85\x81[\x82\xA9\x82\xE7\x89\xC2[\x82\xA9]\x94\\[\x82\xCC\x82\xA4]\x82\xC5\x82\xB7\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_76A0[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_75B4,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_761C
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_76B8[98] __attribute__((aligned(8))) = "Game Data could not be saved.\nYou can save and load data from\nthe Memory Card menu under Optio"
    "ns.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_771C[131] __attribute__((aligned(4))) = "\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xCD\x83Z\x81[\x83u\x82\xB3\x82\xEA\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81" "B\n\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xCC\x83Z\x81[\x83u\x81" "A\x83\x8D\x81[\x83h\x82\xCD\x81" "A\n\x83I\x83v\x83V\x83\x87\x83\x93\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x83\x81\x83j\x83\x85\x81[\x82\xA9\x82\xE7\x89\xC2[\x82\xA9]\x94\\[\x82\xCC\x82\xA4]\x82\xC5\x82\xB7\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_77A0[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_76B8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_771C
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_77B8[145] __attribute__((aligned(8))) = "There is no F-ZERO GX save file\non the Memory Card in Slot A.\nWould you like to create a save "
    "file now\077 \n(1 save file uses 4 blocks of memory.)\n";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_784C[179] __attribute__((aligned(4))) = "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x82\xCD" "F-ZERO GX\x82\xCC\n\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81" "B\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xF0\x8D\xEC[\x82\xB3\x82\xAD]\x90\xAC[\x82\xB9\x82\xA2]\x82\xB5\x82\xC4\x82\xE0\n\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9?(4\x83u\x83\x8D\x83" "b\x83N\x8Eg[\x82\xB5]\x97p[\x82\xE6\x82\xA4]\x82\xB5\x82\xDC\x82\xB7)";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7900[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_77B8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_784C
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7918[44] __attribute__((aligned(8))) = "Advancing to user name\nregistration screen.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7944[59] __attribute__((aligned(4))) = "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x83\x86\x81[\x83U\x81[\x96\xBC[\x82\xDF\x82\xA2]\x82\xF0\x93o[\x82\xC6\x82\xA4]\x98^[\x82\xEB\x82\xAD]\x82\xB5\x82\xDC\x82\xB7\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7980[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7918,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_7944
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7998[72] __attribute__((aligned(8))) = "The Memory Card in Slot A was removed.\n The process has been cancelled.";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_79E0[56] __attribute__((aligned(8))) = "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xAA\x94\xB2\x82\xA9\x82\xEA\x82\xDC\x82\xB5\x82\xBD\x81" "B\n\x8D\xEC\x8B\xC6\x82\xF0\x83L\x83\x83\x83\x93\x83Z\x83\x8B\x82\xB5\x82\xDC\x82\xB7\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7A18[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7998,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_79E0
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7A30[68] __attribute__((aligned(8))) = "Press the \203\237 Button when ready.\n Press the \203\240 Button to cancel. \000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7A74[58] __attribute__((aligned(4))) = "\x8F\x80\x94\xF5\x82\xAA\x82\xC5\x82\xAB\x82\xBD\x82\xE7\x83\x9F\x82\xF0\x89\x9F\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\x83\xA0\x82\xC5\x83L\x83\x83\x83\x93\x83Z\x83\x8B\x82\xB5\x82\xDC\x82\xB7\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7AB0[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7A30,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_7A74
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7AC8[40] __attribute__((aligned(8))) = "The Memory Card process was cancelled. ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7AF0[55] __attribute__((aligned(8))) = "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x8D\xEC[\x82\xB3\x82\xAC]\x8B\xC6[\x82\xE5\x82\xA4]\x82\xF0\x83L\x83\x83\x83\x93\x83Z\x83\x8B\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7B28[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7AC8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_7AF0
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7B40[32] __attribute__((aligned(8))) = "Please press the \203\237 Button. \000\000\000";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7B60[21] __attribute__((aligned(8))) = "\x83\x9F\x82\xF0\x89\x9F\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7B78[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7B40,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_7B60
};
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7B90[50] __attribute__((aligned(8))) = "Register this name on the\nMemory Card in Slot A\077 ";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
char lbl_8_data_7BC4[53] __attribute__((aligned(4))) = "\x82\xB1\x82\xCC\x96\xBC\x91O\x82\xC5\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\n\x93o\x98^\x82\xB5\x82\xC4\x82\xE0\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9?";
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
u8 *lbl_8_data_7BFC[6] __attribute__((aligned(4))) = {
    (u8 *)&lbl_8_data_7B90,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_6DB8,
    (u8 *)&lbl_8_data_7BC4
};
#pragma explicit_zero_data reset
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_prime1(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_data_layout(void);
#pragma section code_type ".text"
#ifdef __MWERKS__
u8 _prolog__fzgx_obj_lbl_8_bss_0;
u8 _prolog__fzgx_pool_lbl_8_bss_0_gap_1;
u8 _prolog__fzgx_obj_lbl_8_bss_2;
u8 _prolog__fzgx_pool_lbl_8_bss_0_gap_3;
f32 _prolog__fzgx_obj_lbl_8_bss_4;
u32 _prolog__lbl_8_bss_4__fzgx_offset_4;
u32 _prolog__fzgx_obj_lbl_8_bss_C[5];
u32 _prolog__lbl_8_bss_20__fzgx_offset_0[128];
f32 _prolog__lbl_8_bss_20__fzgx_offset_200;
s16 _prolog__fzgx_obj_lbl_8_bss_224;
u16 _prolog__fzgx_pool_lbl_8_bss_0_gap_226;
u32 _prolog__fzgx_obj_lbl_8_bss_228;
u32 _prolog__fzgx_obj_lbl_8_bss_22C;
u8 _prolog__fzgx_obj_lbl_8_bss_230;
u8 _prolog__fzgx_pool_lbl_8_bss_0_gap_231;
u16 _prolog__fzgx_pool_lbl_8_bss_0_gap_231_fill_232;
uptr _prolog__fzgx_obj_lbl_8_bss_234;
uptr _prolog__fzgx_obj_lbl_8_bss_238;
u8 _prolog__lbl_8_bss_238__fzgx_offset_4;
u8 _prolog__fzgx_obj_lbl_8_bss_23D;
u16 _prolog__fzgx_pool_lbl_8_bss_0_gap_23E;
u8 _prolog__fzgx_pool_lbl_8_bss_0_gap_23E_fill_240;
u8 _prolog__lbl_8_bss_238__fzgx_offset_9;
u8 _prolog__fzgx_obj_lbl_8_bss_242;
u8 _prolog__lbl_8_bss_242__fzgx_offset_1;
s32 _prolog__lbl_8_bss_242__fzgx_offset_2;
u8 _prolog__lbl_8_bss_242__fzgx_offset_6;
u8 _prolog__lbl_8_bss_242__fzgx_offset_7;
u16 _prolog__lbl_8_bss_242__fzgx_offset_8;
u32 _prolog__lbl_8_bss_242__fzgx_offset_A;
u8 _prolog__lbl_8_bss_242__fzgx_offset_E;
u8 _prolog__lbl_8_bss_242__fzgx_offset_F;
u8 _prolog__lbl_8_bss_242__fzgx_offset_10;
u8 _prolog__lbl_8_bss_242__fzgx_offset_11;
s32 _prolog__lbl_8_bss_242__fzgx_offset_12;
s32 _prolog__lbl_8_bss_242__fzgx_offset_16;
s32 _prolog__lbl_8_bss_242__fzgx_offset_1A;
u8 _prolog__lbl_8_bss_242__fzgx_offset_1E;
u8 _prolog__lbl_8_bss_242__fzgx_offset_1F;
u16 _prolog__lbl_8_bss_242__fzgx_offset_20;
s32 _prolog__lbl_8_bss_242__fzgx_offset_22;
u8 _prolog__lbl_8_bss_242__fzgx_offset_26;
u8 _prolog__lbl_8_bss_242__fzgx_offset_27;
u16 _prolog__lbl_8_bss_242__fzgx_offset_28;
u32 _prolog__lbl_8_bss_242__fzgx_offset_2A[15];
u16 _prolog__fzgx_obj_lbl_8_bss_2A8;
u16 _prolog__fzgx_pool_lbl_8_bss_0_gap_2AA;
u32 _prolog__fzgx_obj_lbl_8_bss_2AC;
u32 _prolog__fzgx_obj_lbl_8_bss_2B0;
u32 _prolog__fzgx_obj_lbl_8_bss_2B4;
u32 _prolog__fzgx_obj_lbl_8_bss_2B8;
u32 _prolog__fzgx_obj_lbl_8_bss_2BC;
u32 _prolog__fzgx_obj_lbl_8_bss_2C0[67];
#pragma section code_type ".fzgxpool"
void fzgx_bss_layout(void);
#pragma section code_type ".text"
#else
#define _prolog__fzgx_obj_lbl_8_bss_0 (TITLE_STATE.unk_0)
#define _prolog__fzgx_pool_lbl_8_bss_0_gap_1 (TITLE_STATE.unk_1)
#define _prolog__fzgx_obj_lbl_8_bss_2 (TITLE_STATE.unk_2)
#define _prolog__fzgx_obj_lbl_8_bss_4 (TITLE_STATE.unk_4)
#define _prolog__lbl_8_bss_20__fzgx_offset_200 (TITLE_STATE.unk_220)
#define _prolog__fzgx_obj_lbl_8_bss_224 (TITLE_STATE.unk_224)
#define _prolog__fzgx_obj_lbl_8_bss_228 (TITLE_STATE.unk_228)
#define _prolog__fzgx_obj_lbl_8_bss_234 (TITLE_STATE.unk_234)
#define _prolog__fzgx_obj_lbl_8_bss_238 (TITLE_STATE.unk_238)
#define _prolog__fzgx_pool_lbl_8_bss_0_gap_23E (TITLE_STATE.unk_23E)
#define _prolog__fzgx_pool_lbl_8_bss_0_gap_23E_fill_240 (TITLE_STATE.unk_240)
#define _prolog__lbl_8_bss_238__fzgx_offset_9 (TITLE_STATE.unk_241)
#define _prolog__fzgx_obj_lbl_8_bss_242 (TITLE_STATE.unk_242)
#define _prolog__lbl_8_bss_242__fzgx_offset_2 (TITLE_STATE.unk_244)
#define _prolog__lbl_8_bss_242__fzgx_offset_6 (TITLE_STATE.unk_248)
#define _prolog__lbl_8_bss_242__fzgx_offset_A (TITLE_STATE.unk_24C)
#define _prolog__lbl_8_bss_242__fzgx_offset_E (TITLE_STATE.unk_250)
#define _prolog__lbl_8_bss_242__fzgx_offset_10 (TITLE_STATE.unk_252)
#define _prolog__lbl_8_bss_242__fzgx_offset_12 (TITLE_STATE.unk_254)
#define _prolog__lbl_8_bss_242__fzgx_offset_16 (TITLE_STATE.unk_258)
#define _prolog__lbl_8_bss_242__fzgx_offset_1A (TITLE_STATE.unk_25C)
#define _prolog__lbl_8_bss_242__fzgx_offset_1E (TITLE_STATE.unk_260)
#define _prolog__lbl_8_bss_242__fzgx_offset_22 (TITLE_STATE.unk_264)
#define _prolog__lbl_8_bss_242__fzgx_offset_26 (TITLE_STATE.unk_268[0])
#endif
typedef struct fn_8_EC4_TitleEntry {
    s32 image;
    u8 flags;
    u8 pad;
    u16 y;
} fn_8_EC4_TitleEntry;
struct fn_8_EC4_Bss58 {
    u8 unk0[0x15];
    s8 unk15;
}; /* title logo lines, two text images per step: -2 = none, -1 = end */

extern u8 lbl_801A66BA;
#ifdef __MWERKS__
extern void fn_80007AB4(TitleColor *);
#else
extern void fn_80007AB4(TitleColor);
#endif
extern s32 fn_1_4E724(FontDrawPacket *);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime9(void);
#pragma section code_type ".text"
#ifdef __MWERKS__
extern u8 _prolog__lbl_8_bss_238__fzgx_offset_9;
extern u8 lbl_8_bss_2;
#endif
void fn_8_1304(void);
#ifdef __MWERKS__
extern f32 lbl_8_bss_4;
extern u8 lbl_8_bss_238__fzgx_offset_A;
#else
#define lbl_8_bss_238__fzgx_offset_A (TITLE_STATE.unk_242)
#endif
void fn_8_1344(void);
struct fn_8_1394_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; };
extern int fn_1_3F038(void);
extern int fn_1_4F734(FontDrawPacket *);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_47E54(s32);
extern void fn_8_0(void);
extern void fn_1_3FC68(s32);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16); /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
void fn_8_1394(void);
void fn_8_1C08(void);
void fn_8_1C0C(void);
void fn_8_1C10(void);
void fn_8_1C14(void);
extern u32 fn_1_4706C(void);
void fn_8_1C18(void);
struct fn_8_1C90_lbl_8_rodata_0 {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0xC];
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
};
struct fn_8_1C90_lbl_1_bss_970 {
    s32 unk_0;
};
extern int fn_1_4F734(FontDrawPacket *);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_8_0(void);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
void fn_8_1C90(void);
#ifdef __MWERKS__
extern u8 lbl_8_bss_2;
#endif
void fn_8_1F64(void);
extern u8 lbl_801A66B8;
void fn_8_1F74(void);
extern u8 lbl_801A66B8;
extern u8 lbl_801A66B9;
struct fn_8_1FB0_lbl_1_bss_58 {
    u8 pad_0[0x15];
    s8 unk_15;
};
#ifdef __MWERKS__
extern s16 lbl_8_bss_224;
#endif
void fn_8_2120(void);
extern void fn_1_49410(void);
extern void fn_1_4D494(void);
extern void fn_1_4AE0C(const char *, ...);
void fn_8_2124(u32 arg0, u8 *arg1, f32 arg2);
extern void fn_1_49410(void);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_4D494(void);
void fn_8_23AC(void *arg0, f32 arg1);
#pragma section code_type ".fzgxpool"
static const u32 _prolog__fzgx_pool_tail13C[1] = {0xFFFFFFFF}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(void);
#pragma section code_type ".text"
extern u8 lbl_801A66B9;
void fn_8_25F8(void);
typedef signed char fn_8_2660_s8;
typedef signed short fn_8_2660_s16;
typedef s32 fn_8_2660_s32;
typedef unsigned char fn_8_2660_u8;
typedef unsigned short fn_8_2660_u16;
typedef u32 fn_8_2660_u32;
typedef float fn_8_2660_f32;
struct TitleInput {
fn_8_2660_u8 pad_0[0x8];
fn_8_2660_u16 unk_8;
fn_8_2660_u8 pad_A[0x6];
fn_8_2660_u16 unk_10;
fn_8_2660_u16 unk_12;
};
struct Title8B3A0 {
fn_8_2660_u8 pad_0[0x9E];
fn_8_2660_u8 unk_9E;
};
struct Title858 {
fn_8_2660_u8 pad_0[0x15];
fn_8_2660_s8 unk_15;
};
extern fn_8_2660_u8 lbl_1_bss_718E0[23008];
extern fn_8_2660_u32 *lbl_1_bss_718C0;
extern fn_8_2660_u8 lbl_1_bss_7AC40;
extern void fn_1_54278(fn_8_2660_s32, fn_8_2660_s32);
extern void fn_1_5428C(fn_8_2660_f32);
extern void *memset(void *, int, size_t);
extern fn_8_2660_s32 fn_1_B800C(fn_8_2660_s32);
extern void fn_1_B80F0(fn_8_2660_s32);
extern fn_8_2660_u8 fn_1_B7C00(void);
extern void fn_1_AA6D8(fn_8_2660_u32, fn_8_2660_u32, void *);
extern fn_8_2660_s32 fn_1_B7C5C(void);
extern void fn_1_5104(void);
extern void fn_1_B7CE4(fn_8_2660_u32, void *);
extern fn_8_2660_s32 fn_1_509C(void);
extern fn_8_2660_s32 fn_1_B7EC4(fn_8_2660_s32);
extern void fn_1_B8338(fn_8_2660_s32);
extern void fn_1_B8E84(fn_8_2660_u32, void *, void *, void *);
extern fn_8_2660_s32 fn_1_B7E98(fn_8_2660_s32);
extern void fn_1_53BD8(void *, fn_8_2660_f32, fn_8_2660_f32, fn_8_2660_f32, fn_8_2660_f32, fn_8_2660_f32);
extern void fn_1_A2D84(fn_8_2660_u32);
extern void fn_1_49410(void);
extern void fn_1_4AEC0(fn_8_2660_u32);
extern void fn_1_4AEB4(fn_8_2660_f32);
extern void fn_1_53C9C(void *, void *, fn_8_2660_f32, fn_8_2660_f32, fn_8_2660_f32, fn_8_2660_f32, fn_8_2660_f32);
extern void fn_1_4A0D8(const char *);
extern void fn_1_C34F0(void);
extern int sprintf(char *, const char *, ...);
extern void fn_1_4FD64(void);
extern void fn_1_4D0A0(void);
#ifdef __MWERKS__
extern void fn_1_4D2AC(void *, fn_8_2660_f32, fn_8_2660_f32);
#else
extern void fn_1_4D2AC(TitleColor, f32, f32);
#endif
extern void OSReport(const char *, ...);
extern fn_8_2660_s32 fn_1_F7954(void);
extern char *strcat(char *, const char *);
extern void fn_1_B7E14(void *);
extern fn_8_2660_u32 fn_1_C3688(void);
extern fn_8_2660_s32 fn_1_B88C4(void);
extern fn_8_2660_s32 fn_1_B8EDC(fn_8_2660_u32);
extern void fn_8_23AC(void *, fn_8_2660_f32);
extern void fn_8_F9E4(uptr, uptr, fn_8_2660_u8);
extern void fn_8_FF9C(void);
extern fn_8_2660_s32 fn_8_FC5C(void);
extern void fn_8_10084(char *);
extern void fn_8_100B4(void);
extern u8 *fn_8_5840(u8 *); /* the names and tables of fn_8_4E90, fn_8_5218, fn_8_5840 and fn_8_5B44 */
u8 fzgx_gap_lbl_8_data_7CDC[200] = {1};  /* stands for the strings / literals the other functions of the TU put here */
char lbl_8_data_7CDC[] = "LightMain";
char lbl_8_data_7CE8[] = "OperationCardDisp";
char lbl_8_data_7CFC[] = "\x82`\x82" "a\x82" "b\x82" "c\x82" "d\x82" "e\x82" "f\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y";
char lbl_8_data_7D34[] = "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8A\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9A";
char lbl_8_data_7D6C[] = "\x81" "C\x81" "D\x81H\x81I\x81{\x81|\x81^\x81_\x81\x81\x81\x83\x81\x84\x81" "F\x81G\x81L\x81M\x81O\x81Q\x81" "b\x81i\x81j\x81m\x81n\x81o\x81p\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81@";
char lbl_8_data_7DAC[] = "\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X";
char lbl_8_data_7DC4[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
char lbl_8_data_7DE0[] = "abcdefghijklmnopqrstuvwxyz";
char lbl_8_data_7DFC[] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
char lbl_8_data_7E20[] = "0123456789";
char lbl_8_data_7E2C[] = "movie/story00";
char lbl_8_data_7E3C[] = "movie/story01A";
char lbl_8_data_7E4C[] = "end";
void fn_8_4E8C(void);
extern u32 fn_8_68D8(void);
extern void fn_1_7BAF8(u8 *buf);
struct fn_8_4E90_lbl_801A6410 {
    u32 unk_0;
};
void fn_8_4E90(void);
void fn_8_4F64(void);
struct fn_8_516C_lbl_801A6410 {
    u32 unk_0;
};
struct fn_8_516C_lbl_1_bss_7C850 {
    u32 unk_0;
};
void fn_8_516C(void);
void fn_8_520C(void);
void fn_8_5210(void);
void fn_8_5214(void);
extern void fn_8_6A50(void);
extern void fn_8_C038(void);
extern void fn_1_7BAF8(u8 *buf);
typedef struct fn_8_5218_TitleData {
    u8 unk0[0x7cdc];
    u8 unk7cdc[0xc];
} fn_8_5218_TitleData;
void fn_8_5218(void);
void fn_8_530C(void);
struct fn_8_5514_lbl_801A6410 {
    u32 unk_0;
};
struct fn_8_5514_lbl_1_bss_7C850 {
    u32 unk_0;
};
void fn_8_5514(void);
#ifdef __MWERKS__
extern u8 lbl_8_bss_238__fzgx_offset_5;
extern u8 lbl_8_bss_238__fzgx_offset_A;
#else
#define lbl_8_bss_238__fzgx_offset_5 (TITLE_STATE.unk_23D)
#define lbl_8_bss_238__fzgx_offset_A (TITLE_STATE.unk_242)
#endif
void fn_8_55CC(void);
void fn_8_5608(void);
#ifdef __MWERKS__
extern u8 lbl_8_bss_238__fzgx_offset_5;
#else
#define lbl_8_bss_238__fzgx_offset_5 (TITLE_STATE.unk_23D)
#endif
void fn_8_5810(void);
#define FIND_CODE(key, codes, n, res)                                         \
    for (i = 0; i < (n); i += 2) {                               \
        if ((key)[0] == ((u8 *)(codes))[i] && (key)[1] == ((u8 *)(codes))[i + 1]) { \
            return (u8 *)&(res)[i / 2];                                          \
        }                                                                  \
    }
u8 *fn_8_5840(u8 *key);
#include "rel/title/title.h"
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u16 unk_A;
    f32 unk_C;
    f32 unk_10;
    u8 unk_14;
    s8 unk_15;
    u8 unk_16;
    s8 unk_17;
    s16 unk_18;
    u8 pad_1A[2];
    u32 unk_1C;
} TitleDisplayState;
extern const f32 lbl_8_rodata_8;
void fn_8_5B44(void);
void fn_8_5C4C(void);
void fn_8_5C50(void);
#undef FIND_CODE

/* fzgx:begin _prolog */
void _prolog(void) {
    TitleState *p_lbl_8_bss_0;
    uptr t0;
    uptr t1;
    p_lbl_8_bss_0 = &TITLE_STATE;
    t0 = (uptr)fn_1_45D0((*(struct _prolog_lbl_801A6410 *)&lbl_801A6410).unk_0, TASK_POOL_SIZE(0x80), (const char *)&lbl_8_data_434, 0x2fc);
    p_lbl_8_bss_0->unk_234 = t0;
    t1 = (uptr)fn_1_45D0((*(struct _prolog_lbl_801A6410 *)&lbl_801A6410).unk_0, TASK_POOL_SIZE(0x80), (const char *)&lbl_8_data_434, 0x2fd);
    p_lbl_8_bss_0->unk_238 = t1;
    fn_1_3CF0((void *)p_lbl_8_bss_0->unk_234, 0x80);
    fn_1_3CF0((void *)p_lbl_8_bss_0->unk_238, 0x80);
    fn_1_479F0((*(struct _prolog_lbl_1_bss_960 *)&lbl_1_bss_960).unk_0);
    lbl_1_bss_7167C = (uptr)fn_8_954;
    lbl_1_bss_71680 = (uptr)fn_8_AA8;
    lbl_1_bss_71684 = (uptr)fn_8_B7C;
    p_lbl_8_bss_0->unk_23C = 0;
    if (lbl_1_bss_964 == 8 && (s32)(*(struct _prolog_lbl_1_bss_58 *)&lbl_1_bss_58).unk_1C != 0) {
    (*(struct _prolog_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0).unk_9E = 0;
    lbl_1_bss_968 = 1;
    } else {
    lbl_1_bss_96A = 158;
    }
    p_lbl_8_bss_0->unk_23D = 0;
    fn_1_A8F78();
}
/* fzgx:end _prolog */

/* fzgx:begin fn_8_25F8 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void) { const u32 *volatile cp; cp = _prolog__fzgx_pool_tail13C; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 280.0f;
    s = 210.0f;
    s = 0.020000003278255463f;
    s = 220.0f;
    s = 0.030000001192092896f;
    s = 40.0f;
    s = 345.0f;
    s = 260.0f;
}
#pragma section code_type ".text"
void fn_8_25F8(void) {
    TitleState *p_lbl_8_bss_0;
    p_lbl_8_bss_0 = &TITLE_STATE;
    if (lbl_801A66B9 == 0) {
    fn_1_4FEC();
    fn_1_C3378();
    fn_1_F7A20();
    lbl_801A66B9 = 1;
    }
    p_lbl_8_bss_0->unk_244 = 0;
    p_lbl_8_bss_0->unk_248 = 255;
    p_lbl_8_bss_0->unk_24C = 0;
}
/* fzgx:end fn_8_25F8 */

/* fzgx:begin fn_8_4E90 */
void fn_8_4E90(void) {
    TitleState *p_lbl_8_bss_0;
    u32 t2;
    uptr t3;
    s32 t6;
    p_lbl_8_bss_0 = &TITLE_STATE;
    if (p_lbl_8_bss_0->unk_23D == 0) {
    p_lbl_8_bss_0->unk_242 = 0;
    fn_8_68D8();
    if (p_lbl_8_bss_0->unk_8 != 0) {
    fn_1_46B4((*(struct fn_8_4E90_lbl_801A6410 *)&lbl_801A6410).unk_0, p_lbl_8_bss_0->unk_8, (const char *)(&lbl_8_data_434), 3479);
    p_lbl_8_bss_0->unk_8 = 0;
    }
    t2 = fn_1_7BA08(32, 32, 64);
    t3 = (uptr)fn_1_45D0((*(struct fn_8_4E90_lbl_801A6410 *)&lbl_801A6410).unk_0, t2, (const char *)&lbl_8_data_434, 3482);
    p_lbl_8_bss_0->unk_8 = (void *)t3;
    fn_1_7BA48((u8 *)t3);
    fn_1_435C(p_lbl_8_bss_0->unk_238);
    t6 = fn_1_3F8C(lbl_8_data_7CDC, fn_1_7BAF8, p_lbl_8_bss_0->unk_8, 2);
    p_lbl_8_bss_0->unk_288 = t6;
    }
}
/* fzgx:end fn_8_4E90 */

/* fzgx:begin fn_8_516C */
void fn_8_516C(void) {
    TitleState *p_lbl_8_bss_0;
    u32 v0;
    p_lbl_8_bss_0 = &TITLE_STATE;
    fn_1_435C(p_lbl_8_bss_0->unk_238);
    if ((s32)p_lbl_8_bss_0->unk_288 != 0) {
    fn_1_426C(p_lbl_8_bss_0->unk_288);
    p_lbl_8_bss_0->unk_288 = 0;
    }
    if (p_lbl_8_bss_0->unk_8 != 0) {
    fn_1_46B4((*(struct fn_8_516C_lbl_801A6410 *)&lbl_801A6410).unk_0, p_lbl_8_bss_0->unk_8, (const char *)&lbl_8_data_434, 3525);
    p_lbl_8_bss_0->unk_8 = 0;
    }
    v0 = (*(struct fn_8_516C_lbl_1_bss_7C850 *)&lbl_1_bss_7C850).unk_0;
    (*(struct fn_8_516C_lbl_1_bss_7C850 *)&lbl_1_bss_7C850).unk_0 = (v0 + 1);
    if (p_lbl_8_bss_0->unk_23D == 0) {
    fn_8_69D8();
    }
}
/* fzgx:end fn_8_516C */

/* fzgx:begin fn_8_5514 */
void fn_8_5514(void) {
    TitleState *p_lbl_8_bss_0;
    u32 v0;
    p_lbl_8_bss_0 = &TITLE_STATE;
    fn_1_435C(p_lbl_8_bss_0->unk_238);
    if ((s32)p_lbl_8_bss_0->unk_28C != 0) {
    fn_1_426C(p_lbl_8_bss_0->unk_28C);
    p_lbl_8_bss_0->unk_28C = 0;
    }
    if ((s32)p_lbl_8_bss_0->unk_288 != 0) {
    fn_1_426C(p_lbl_8_bss_0->unk_288);
    p_lbl_8_bss_0->unk_288 = 0;
    }
    if (p_lbl_8_bss_0->unk_8 != 0) {
    fn_1_46B4((*(struct fn_8_5514_lbl_801A6410 *)&lbl_801A6410).unk_0, p_lbl_8_bss_0->unk_8, (const char *)&lbl_8_data_434, 3680);
    p_lbl_8_bss_0->unk_8 = 0;
    }
    v0 = (*(struct fn_8_5514_lbl_1_bss_7C850 *)&lbl_1_bss_7C850).unk_0;
    (*(struct fn_8_5514_lbl_1_bss_7C850 *)&lbl_1_bss_7C850).unk_0 = (v0 + 1);
    if (p_lbl_8_bss_0->unk_23D == 0) {
    fn_8_6C50();
    }
}
/* fzgx:end fn_8_5514 */

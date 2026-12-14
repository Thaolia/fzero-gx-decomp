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
extern char lbl_8_data_0[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_10[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_28[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_34[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3C[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_44[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4C[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_54[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_60[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_70[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_80[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_88[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_90[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_9C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_A8[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_B8[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_C0[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_CC[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_D8[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_E8[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_F0[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_FC[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_108[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_118[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_120[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_12C[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_134[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_140[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_150[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_15C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_168[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_170[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_184[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_194[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1A4[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1B0[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1BC[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1CC[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1D4[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1E0[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1E8[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1F0[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1F8[6];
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
extern Data_lbl_8_data_200 lbl_8_data_200;
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2B4[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2BC[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2C4[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2CC[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2D4[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2DC[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2E4[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2EC[10];
#pragma explicit_zero_data reset
extern char lbl_8_data_2F8[7];
#pragma explicit_zero_data on
extern char lbl_8_data_2F8[7];
#pragma explicit_zero_data reset
extern char lbl_8_data_300[5];
#pragma explicit_zero_data on
extern char lbl_8_data_300[5];
#pragma explicit_zero_data reset
extern char lbl_8_data_308[8];
#pragma explicit_zero_data on
extern char lbl_8_data_308[8];
#pragma explicit_zero_data reset
extern char lbl_8_data_310[6];
#pragma explicit_zero_data on
extern char lbl_8_data_310[6];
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
extern Data_lbl_8_data_318 lbl_8_data_318;
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 lbl_8_data_434[0x44];
#pragma explicit_zero_data reset
extern u8 lbl_8_data_478[0x1B]; /* Retail reaches the title strings as lbl_8_data_0 + offset; they are separate objects. */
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
extern char lbl_8_data_4D0[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DC[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4FC[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_508[28];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_524[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_530[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_548[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_558[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_56C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_57C[28];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_598[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5AC[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5C0[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5D4[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5F4[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_600[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_618[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_624[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_63C[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_650[28];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_66C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_67C[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_688[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_69C[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6B4[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern Data_lbl_8_data_6C4 lbl_8_data_6C4;
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_778[77];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7C8[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7D4[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7E0[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7EC[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7F8[108];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_864[66];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_8A8[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_8B8[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_8C8[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_8D8[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_8E8[96];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_948[111];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_9B8[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_9C4[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_9D0[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_9DC[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_9E8[232];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_AD0[88];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_B28[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_B34[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_B40[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_B4C[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_B58[104];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_BC0[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_BF4[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_C0C[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_C24[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_C3C[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_C54[40];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_C7C[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_CAC[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_CC4[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_CDC[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_CF4[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_D0C[40];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_D34[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_D64[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_D7C[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_D94[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_DAC[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_DC4[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_DF4[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_E24[25];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_E40[25];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_E5C[25];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_E78[25];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_E94[40];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_EBC[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_EF0[25];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_F0C[25];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_F28[25];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_F44[25];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_F60[44];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_F8C[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_FD0[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_FF0[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1010[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1030[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1050[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1094[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_10D8[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_10F8[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1118[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1138[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1158[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_119C[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_11CC[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_11EC[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_120C[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_122C[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_124C[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_127C[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_12C0[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_12E0[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1300[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1320[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1340[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1384[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_13C8[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_13E8[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1408[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1428[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1448[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_148C[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_14AC[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_14BC[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_14CC[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_14DC[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_14EC[28];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1508[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_151C[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_152C[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_153C[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_154C[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_155C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_156C[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_15A0[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_15B8[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_15D0[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_15E8[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1600[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1634[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1668[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1680[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1698[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_16B0[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_16C8[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_16FC[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_171C[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1734[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_174C[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1764[24];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_177C[36];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_17A0[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_17D4[26];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_17F0[26];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_180C[26];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1828[26];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1844[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1874[56];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_18AC[26];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_18C8[26];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_18E4[26];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1900[26];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_191C[56];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1954[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1994[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_19B4[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_19D4[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_19F4[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1A14[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1A54[60];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1A90[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1AB0[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1AD0[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1AF0[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1B10[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1B50[60];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1B8C[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1BAC[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1BCC[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1BEC[30];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1C0C[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1C50[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1C90[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1CB0[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1CD0[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1CF0[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1D10[60];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1D4C[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1D8C[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1DAC[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1DCC[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1DEC[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1E0C[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1E4C[44];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1E78[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1E90[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1EA8[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1EC0[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1ED8[44];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1F04[92];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1F60[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1F78[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1F90[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1FA8[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_1FC0[108];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_202C[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_205C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_206C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_207C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_208C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_209C[56];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_20D4[84];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2128[19];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_213C[19];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2150[19];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2164[19];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2178[72];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_21C0[66];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2204[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2214[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2224[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2234[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2244[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2288[55];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_22C0[17];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_22D4[17];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_22E8[17];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_22FC[17];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2310[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2354[55];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_238C[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_239C[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_23AC[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_23BC[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_23CC[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2410[94];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2470[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2480[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2490[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_24A0[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_24B0[88];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2508[60];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2544[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2554[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2564[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2574[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2584[88];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_25DC[94];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_263C[17];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2650[17];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2664[17];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2678[17];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_268C[108];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_26F8[38];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2720[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2734[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2748[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_275C[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2770[60];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_27AC[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_27B4[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_27C0[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_27CC[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_27D8[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_27E4[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_27F0[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_27F8[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2804[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2810[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_281C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2828[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2834[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2838[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2840[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2848[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2850[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2858[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2860[3];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2864[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_286C[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2874[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_287C[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2884[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_288C[58];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_28C8[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_28DC[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_28F0[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2904[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2918[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2958[400];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2AE8[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2AF4[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2B00[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2B0C[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2B18[592];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2D68[228];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2E4C[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2E58[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2E64[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2E70[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2E7C[348];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_2FD8[400];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3168[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3178[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3188[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3198[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_31A8[592];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_33F8[227];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_34DC[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_34F0[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3504[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3518[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_352C[348];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3688[82];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_36DC[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_36F0[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3704[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3718[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_372C[96];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_378C[38];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_37B4[21];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_37CC[21];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_37E4[21];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_37FC[21];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3814[60];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3850[49];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3884[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3894[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_38A4[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_38B4[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_38C4[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3904[21];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_391C[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3930[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3944[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3958[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_396C[28];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3988[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3990[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_399C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_39A8[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_39B4[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_39C0[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_39CC[55];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3A04[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3A14[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3A24[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3A34[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3A44[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3A88[44];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3AB4[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3AC4[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3AD4[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3AE4[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3AF4[56];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3B2C[61];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3B6C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3B7C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3B8C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3B9C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3BAC[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3BF0[85];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3C48[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3C58[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3C68[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3C78[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3C88[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3CCC[70];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3D14[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3D20[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3D2C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3D38[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3D44[84];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3D98[51];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3DCC[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3DD8[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3DE4[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3DF0[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3DFC[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3E30[53];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3E68[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3E74[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3E80[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3E8C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3E98[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3ECC[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3F00[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3F0C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3F18[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3F24[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3F30[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3F64[53];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3F9C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3FA8[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3FB4[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3FC0[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_3FCC[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4000[57];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_403C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_404C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_405C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_406C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_407C[40];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_40A4[46];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_40D4[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_40E8[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_40FC[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4110[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4124[60];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4160[58];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_419C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_41AC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_41BC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_41CC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_41DC[60];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4218[39];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4240[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4250[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4260[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4270[14];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4280[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_42C4[61];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4304[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4314[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4324[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4334[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4344[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4384[53];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_43BC[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_43CC[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_43DC[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_43EC[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_43FC[40];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4424[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4434[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4444[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4454[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4464[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4474[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4484[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4490[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_44A0[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_44B0[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_44C0[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_44D0[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_44DC[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_44EC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_44FC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_450C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_451C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_452C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_453C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_454C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_455C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_456C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_457C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_458C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_459C[81];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_45F0[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_45FC[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4608[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4614[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4620[104];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4688[81];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_46DC[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_46E8[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_46F4[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4700[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_470C[104];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4774[44];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_47A0[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_47B0[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_47C0[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_47D0[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_47E0[44];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_480C[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_483C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_484C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_485C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_486C[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_487C[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_48B0[152];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4948[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4960[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4978[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4990[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_49A8[140];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4A34[66];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4A78[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4A90[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4AA8[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4AC0[23];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4AD8[80];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4B28[116];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4B9C[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4BA0[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4BA4[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4BA8[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4BAC[188];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4C68[117];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4CE0[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4CE4[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4CE8[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4CEC[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4CF0[92];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4D4C[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4D54[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4D60[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4D6C[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4D78[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4D84[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4D8C[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4D94[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DA0[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DAC[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DB8[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DC4[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DCC[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DD4[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DE0[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DEC[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4DF8[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E04[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E10[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E18[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E24[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E30[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E3C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E48[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E54[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E5C[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E68[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E74[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E80[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E8C[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4E98[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4EA0[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4EAC[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4EB8[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4EC4[10];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4ED0[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4EDC[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4EE4[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4EF0[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4EFC[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4F08[11];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4F14[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4F20[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4F28[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4F34[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4F40[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4F4C[9];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4F58[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_4F60[323];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_50A4[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_50A8[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_50AC[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_50B0[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_50B4[368];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5224[67];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5268[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_526C[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5270[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5274[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5278[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_52BC[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5300[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5304[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5308[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_530C[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5310[72];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5358[53];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5390[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5394[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5398[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_539C[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_53A0[88];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_53F8[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5400[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5404[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5408[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_540C[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5410[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5418[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5420[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5424[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5428[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_542C[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5430[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5438[5];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5440[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5444[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5448[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_544C[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5450[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5458[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5460[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5464[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5468[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_546C[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5470[8];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5478[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_54AC[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_54B0[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_54B4[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_54B8[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_54BC[84];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5510[83];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5564[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5568[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_556C[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5570[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5574[76];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_55C0[7];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_55C8[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_55CC[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_55D0[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_55D4[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_55D8[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_55E4[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5624[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5638[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_564C[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5660[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5674[220];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5750[121];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_57CC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_57DC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_57EC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_57FC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_580C[224];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_58EC[111];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_595C[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5970[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5984[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5998[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 lbl_8_data_59AC[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_59B0[166];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5A58[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5A68[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5A78[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5A88[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 lbl_8_data_5A98[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5A9C[168];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5B44[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5B54[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5B64[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5B74[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5B84[184];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5C3C[38];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5C64[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5C74[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5C84[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5C94[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5CA4[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5CD4[70];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5D1C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5D2C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5D3C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5D4C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5D5C[104];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5DC4[53];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5DFC[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5E0C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5E1C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5E2C[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5E3C[72];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5E84[42];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5EB0[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5EC4[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5ED8[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5EEC[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5F00[48];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5F30[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5F44[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5F54[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5F64[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5F74[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5F84[12];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5F90[19];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5FA4[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5FB8[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5FCC[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5FE0[18];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_5FF4[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6014[26];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6030[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6044[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6058[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_606C[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6080[36];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_60A4[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_60C4[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_60D4[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_60E4[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_60F4[15];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6104[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6118[49];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_614C[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6160[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6174[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6188[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_619C[36];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_61C0[13];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_61D0[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_61E0[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_61F0[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6200[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6210[16];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6220[44];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_624C[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6260[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6274[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6288[20];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_629C[52];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern Obj_8_data_62D0 lbl_8_data_62D0;
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6D68[79];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 lbl_8_data_6DB8[4];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6DBC[113];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_6E30[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6E48[64];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6E88[59];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_6EC4[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6EDC[29];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6EFC[37];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_6F24[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_6F3C[484];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7120[221];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7200[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7218[59];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7254[27];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7270[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7288[58];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_72C4[81];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7318[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7330[42];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_735C[60];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7398[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_73B0[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_73F4[67];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7438[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7450[42];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_747C[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7494[54];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_74CC[63];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_750C[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7524[54];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_755C[63];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_759C[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_75B4[101];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_761C[131];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_76A0[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_76B8[98];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_771C[131];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_77A0[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_77B8[145];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_784C[179];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7900[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7918[44];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7944[59];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7980[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7998[72];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_79E0[56];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7A18[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7A30[68];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7A74[58];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7AB0[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7AC8[40];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7AF0[55];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7B28[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7B40[32];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7B60[21];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7B78[6];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7B90[50];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern char lbl_8_data_7BC4[53];
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 *lbl_8_data_7BFC[6];
#pragma explicit_zero_data reset
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_prime1(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_data_layout(void);
#pragma section code_type ".text"
#ifdef __MWERKS__
extern u8 _prolog__fzgx_obj_lbl_8_bss_0;
extern u8 _prolog__fzgx_pool_lbl_8_bss_0_gap_1;
extern u8 _prolog__fzgx_obj_lbl_8_bss_2;
extern u8 _prolog__fzgx_pool_lbl_8_bss_0_gap_3;
extern f32 _prolog__fzgx_obj_lbl_8_bss_4;
extern u32 _prolog__lbl_8_bss_4__fzgx_offset_4;
extern u32 _prolog__fzgx_obj_lbl_8_bss_C[5];
extern u32 _prolog__lbl_8_bss_20__fzgx_offset_0[128];
extern f32 _prolog__lbl_8_bss_20__fzgx_offset_200;
extern s16 _prolog__fzgx_obj_lbl_8_bss_224;
extern u16 _prolog__fzgx_pool_lbl_8_bss_0_gap_226;
extern u32 _prolog__fzgx_obj_lbl_8_bss_228;
extern u32 _prolog__fzgx_obj_lbl_8_bss_22C;
extern u8 _prolog__fzgx_obj_lbl_8_bss_230;
extern u8 _prolog__fzgx_pool_lbl_8_bss_0_gap_231;
extern u16 _prolog__fzgx_pool_lbl_8_bss_0_gap_231_fill_232;
extern uptr _prolog__fzgx_obj_lbl_8_bss_234;
extern uptr _prolog__fzgx_obj_lbl_8_bss_238;
extern u8 _prolog__lbl_8_bss_238__fzgx_offset_4;
extern u8 _prolog__fzgx_obj_lbl_8_bss_23D;
extern u16 _prolog__fzgx_pool_lbl_8_bss_0_gap_23E;
extern u8 _prolog__fzgx_pool_lbl_8_bss_0_gap_23E_fill_240;
extern u8 _prolog__lbl_8_bss_238__fzgx_offset_9;
extern u8 _prolog__fzgx_obj_lbl_8_bss_242;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_1;
extern s32 _prolog__lbl_8_bss_242__fzgx_offset_2;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_6;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_7;
extern u16 _prolog__lbl_8_bss_242__fzgx_offset_8;
extern u32 _prolog__lbl_8_bss_242__fzgx_offset_A;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_E;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_F;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_10;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_11;
extern s32 _prolog__lbl_8_bss_242__fzgx_offset_12;
extern s32 _prolog__lbl_8_bss_242__fzgx_offset_16;
extern s32 _prolog__lbl_8_bss_242__fzgx_offset_1A;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_1E;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_1F;
extern u16 _prolog__lbl_8_bss_242__fzgx_offset_20;
extern s32 _prolog__lbl_8_bss_242__fzgx_offset_22;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_26;
extern u8 _prolog__lbl_8_bss_242__fzgx_offset_27;
extern u16 _prolog__lbl_8_bss_242__fzgx_offset_28;
extern u32 _prolog__lbl_8_bss_242__fzgx_offset_2A[15];
extern u16 _prolog__fzgx_obj_lbl_8_bss_2A8;
extern u16 _prolog__fzgx_pool_lbl_8_bss_0_gap_2AA;
extern u32 _prolog__fzgx_obj_lbl_8_bss_2AC;
extern u32 _prolog__fzgx_obj_lbl_8_bss_2B0;
extern u32 _prolog__fzgx_obj_lbl_8_bss_2B4;
extern u32 _prolog__fzgx_obj_lbl_8_bss_2B8;
extern u32 _prolog__fzgx_obj_lbl_8_bss_2BC;
extern u32 _prolog__fzgx_obj_lbl_8_bss_2C0[67];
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
extern const fn_8_EC4_TitleEntry _prolog__fzgx_pool_fn_8_EC4_lines[4][2];
extern u8 lbl_801A66BA;
#ifdef __MWERKS__
extern void fn_80007AB4(TitleColor *);
#else
extern void fn_80007AB4(TitleColor);
#endif
extern s32 fn_1_4E724(FontDrawPacket *);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_prime3(void);
extern const u32 _prolog__fzgx_pool_table4[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime5(void);
extern const u32 _prolog__fzgx_pool_table6[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime7(void);
extern const u32 _prolog__fzgx_pool_table8[1]; /* fzgx-allow: A1 retail pool bytes */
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
extern const u32 _prolog__fzgx_pool_tail13C[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime13(void);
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
extern char lbl_8_data_7CDC[];
extern char lbl_8_data_7CE8[];
extern char lbl_8_data_7CFC[];
extern char lbl_8_data_7D34[];
extern char lbl_8_data_7D6C[];
extern char lbl_8_data_7DAC[];
extern char lbl_8_data_7DC4[];
extern char lbl_8_data_7DE0[];
extern char lbl_8_data_7DFC[];
extern char lbl_8_data_7E20[];
extern char lbl_8_data_7E2C[];
extern char lbl_8_data_7E3C[];
extern char lbl_8_data_7E4C[];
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

/* fzgx:begin fn_8_AA8 */
void fn_8_AA8(void) {
    fn_1_435C(lbl_8_bss_234);
    fn_1_407C();
    fn_1_3CC4();
    fn_1_435C(lbl_8_bss_238);
    fn_1_407C();
}
/* fzgx:end fn_8_AA8 */

/* fzgx:begin _epilog */
void _epilog(void) {
    if (!lbl_801A66B9) {
        fn_1_4FEC();
        fn_1_C3378();
        fn_1_F7A20();
        lbl_801A66B9 = 1;
    }
    if (fn_1_3FC38()) {
        fn_1_37E98();
    }
    fn_1_435C(lbl_8_bss_234);
    fn_1_41A8();
    fn_1_435C(lbl_8_bss_238);
    fn_1_41A8();
    fn_1_47A60(lbl_1_bss_960);
}
/* fzgx:end _epilog */

/* fzgx:begin fn_8_B7C */
void fn_8_B7C(void) {
    struct fn_8_B7C_lbl_8_data_318_0_E16 *p;
    s16 idx;
    p = (struct fn_8_B7C_lbl_8_data_318_0_E16 *)&lbl_8_data_318;
    idx = lbl_1_bss_962;
    p += idx - 153;
    lbl_1_bss_71688 = (uptr)p->unk_8;
    lbl_1_bss_7168C = (uptr)p->unk_C;
    ((fn_8_B7C_Fn0)p->unk_4)();
}
/* fzgx:end fn_8_B7C */

/* fzgx:begin fn_8_BD8 */
void fn_8_BD8(void) {
}
/* fzgx:end fn_8_BD8 */

/* fzgx:begin fn_8_BDC */
void fn_8_BDC(void) {
}
/* fzgx:end fn_8_BDC */

/* fzgx:begin fn_8_BE0 */
void fn_8_BE0(void) {
}
/* fzgx:end fn_8_BE0 */

/* fzgx:begin fn_8_1304 */
#ifdef __MWERKS__
#endif
void fn_8_1304(void) {
    lbl_8_bss_2 = 0;
    _prolog__lbl_8_bss_238__fzgx_offset_9 = 0;
    fn_1_A8F78();
    fn_1_48140(142);
    fn_1_A1364();
}
/* fzgx:end fn_8_1304 */

/* fzgx:begin fn_8_1344 */
#ifdef __MWERKS__
#else
#define lbl_8_bss_238__fzgx_offset_A (TITLE_STATE.unk_242)
#endif
void fn_8_1344(void) {
    lbl_8_bss_238__fzgx_offset_A = 0;
    lbl_8_bss_4 = 0.0f;
    fn_1_47F74(1);
    fn_1_47F74(3);
}
/* fzgx:end fn_8_1344 */

/* fzgx:begin fn_8_1C08 */
void fn_8_1C08(void) {
}
/* fzgx:end fn_8_1C08 */

/* fzgx:begin fn_8_1C0C */
void fn_8_1C0C(void) {
}
/* fzgx:end fn_8_1C0C */

/* fzgx:begin fn_8_1C10 */
void fn_8_1C10(void) {
}
/* fzgx:end fn_8_1C10 */

/* fzgx:begin fn_8_1C14 */
void fn_8_1C14(void) {
}
/* fzgx:end fn_8_1C14 */

/* fzgx:begin fn_8_1C90 */
void fn_8_1C90(void) {
    TitleState *p_lbl_8_bss_0;
    struct fn_8_1C90_lbl_8_rodata_0 *p_lbl_8_rodata_0;
    struct fn_8_1C90_lbl_1_bss_970 *p_bss_970;
    f32 v1;
    f32 v0;
    s16 v3;
    s16 v2;
    f32 v7;
    f32 v6;
    f32 v8;
    f32 v10;
    u32 v11;
    s32 v13;
    FontDrawPacket loc_B8;
    FontDrawPacket loc_60;
    FontDrawPacket loc_8;
    p_lbl_8_bss_0 = &TITLE_STATE;
    p_lbl_8_rodata_0 = (struct fn_8_1C90_lbl_8_rodata_0 *)&lbl_8_rodata_0;
    fn_1_52070(96);
    loc_B8 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v0 = TITLE_POOL(p_lbl_8_rodata_0, unk_2C);
    v1 = TITLE_POOL(p_lbl_8_rodata_0, unk_30);
    loc_B8.image = 256;
    loc_B8.x = v0;
    loc_B8.y = v1;
    loc_B8.z = TITLE_POOL(p_lbl_8_rodata_0, unk_34);
    loc_B8.flags = 13;
    fn_1_51678((FontDrawPacket *)&loc_B8, 256, 0, 0, 250, 34);
    fn_1_4F734((FontDrawPacket *)&loc_B8);
    fn_1_52088();
    fn_1_52070(544);
    p_lbl_8_bss_0->unk_220 = TITLE_POOL(p_lbl_8_rodata_0, unk_8);
    fn_1_52088();
    fn_1_52070(320);
    if (p_lbl_8_bss_0->unk_2 != 0 && (lbl_801A66A0 & 0x18) != 0) {
        loc_8 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
        loc_8.image = 258;
        v2 = ((fn_1_486C4(loc_8.image) >> 2) & 0x3FFF);
        v3 = fn_1_48690(loc_8.image);
        fn_1_51678((FontDrawPacket *)&loc_8, loc_8.image, 0,
                   (((fn_1_486C4(loc_8.image) >> 2) & 0x3FFF) * 3),
                   v3, v2);
        loc_8.x = TITLE_POOL(p_lbl_8_rodata_0, unk_0);
        loc_8.y = TITLE_POOL(p_lbl_8_rodata_0, unk_4);
        loc_8.z = TITLE_POOL(p_lbl_8_rodata_0, unk_8);
        loc_8.flags = 6;
        fn_1_4F734((FontDrawPacket *)&loc_8);
    }
    fn_1_52088();
    fn_1_52070(320);
    loc_60 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v6 = TITLE_POOL(p_lbl_8_rodata_0, unk_0);
    v7 = TITLE_POOL(p_lbl_8_rodata_0, unk_1C);
    v8 = TITLE_POOL(p_lbl_8_rodata_0, unk_20);
    loc_60.image = 768;
    loc_60.flags = 6;
    loc_60.x = TITLE_POOL(p_lbl_8_rodata_0, unk_0);
    loc_60.y = TITLE_POOL(p_lbl_8_rodata_0, unk_1C);
    loc_60.z = TITLE_POOL(p_lbl_8_rodata_0, unk_20);
    loc_60.color[0] = 255;
    loc_60.color[1] = 255;
    loc_60.color[2] = 255;
    loc_60.alpha = TITLE_POOL(p_lbl_8_rodata_0, unk_8);
    loc_60.flags |= 0x4000000;
    loc_60.vertex_callback = (void (*)(const FontDrawPacket* packet, FontVertex* vertices))(fn_8_0);
    fn_1_4F734((FontDrawPacket *)&loc_60);
    v10 = TITLE_POOL(p_lbl_8_rodata_0, unk_24);
    v11 = (loc_60.flags & 0xFBFFFFFF);
    loc_60.flags = v11;
    loc_60.image = 770;
    loc_60.alpha = v10;
    loc_60.z = TITLE_POOL(p_lbl_8_rodata_0, unk_28);
    fn_1_4F734((FontDrawPacket *)&loc_60);
    p_lbl_8_bss_0->unk_220 = TITLE_POOL(p_lbl_8_rodata_0, unk_C);
    fn_1_52088();
    p_bss_970 = (struct fn_8_1C90_lbl_1_bss_970 *)&lbl_1_bss_970;
    if (p_bss_970->unk_0 != 0) {
        v13 = --p_bss_970->unk_0;
        if (v13 == 15 && fn_1_4C10() == 0) {
            fn_1_4A00(0, 15, (void *)p_lbl_8_bss_0->unk_238);
        }
    } else {
        if (fn_1_4C10() == 0) {
            lbl_1_bss_96A = 158;
        }
    }
}
/* fzgx:end fn_8_1C90 */

/* fzgx:begin fn_8_1F64 */
#ifdef __MWERKS__
#endif
void fn_8_1F64(void) {
    lbl_8_bss_2 = 0;
}
/* fzgx:end fn_8_1F64 */

/* fzgx:begin fn_8_1F74 */
void fn_8_1F74(void) {
    fn_8006CE1C(lbl_8_rodata_C);
    if (lbl_801A66B8 == 0) {
    fn_1_A5EFC();
    }
}
/* fzgx:end fn_8_1F74 */

/* fzgx:begin fn_8_4E8C */
void fn_8_4E8C(void) {
}
/* fzgx:end fn_8_4E8C */

/* fzgx:begin fn_8_4F64 */
void fn_8_4F64(void) {
TitleState *state = &TITLE_STATE;
struct TitleRodata *rodata = (struct TitleRodata *) &lbl_8_rodata_0;
struct FzgxCopy88 loc_60;
struct FzgxCopy88 loc_8;
s16 temp_r30;
s16 temp_r29;
if (state->unk_23D != 0) {
fn_1_3F038();
return;
}
if (state->unk_242 != 0) {
if (fn_1_3F038() != 0) {
if (state->unk_0!= 0) {
state->unk_1= 1;
state->unk_0= 0;
return;
}
lbl_1_bss_96A = 0xA3;
}
return;
}
fn_1_52070(0x60);
loc_60 = *(struct FzgxCopy88 *)&lbl_1_rodata_26F8;
loc_60.words[0] = 0x100;
*(f32 *) ((u8 *) &loc_60 + 4) = TITLE_POOL(rodata, unk2c);
*(f32 *) ((u8 *) &loc_60 + 8) = TITLE_POOL(rodata, unk30);
*(f32 *) ((u8 *) &loc_60 + 12) = TITLE_POOL(rodata, unk34);
*(u32 *) ((u8 *) &loc_60 + 0x30) = 0xD;
fn_1_51678((FontDrawPacket *) &loc_60, 0x100, 0, 0, 0xFA, 0x22);
fn_1_4F734((FontDrawPacket *) &loc_60);
fn_1_52088();
fn_1_52070(0x220);
state->unk_220 = TITLE_POOL(rodata, unk8);
fn_1_52088();
fn_1_52070(0x140);
if (state->unk_2!= 0 && (lbl_801A66A0 & 0x18)) {
loc_8 = *(struct FzgxCopy88 *)&lbl_1_rodata_26F8;
loc_8.words[0] = 0x102;
fn_1_51678((FontDrawPacket *) &loc_8, loc_8.words[0], 0,
(((fn_1_486C4(loc_8.words[0]) >> 2) & 0x3FFF) * 3),
(fn_1_48690(loc_8.words[0])), ((fn_1_486C4(0x102) >> 2) & 0x3FFF));
*(f32 *) ((u8 *) &loc_8 + 4) = TITLE_POOL(rodata, unk0);
*(f32 *) ((u8 *) &loc_8 + 8) = TITLE_POOL(rodata, unk4);
*(f32 *) ((u8 *) &loc_8 + 12) = TITLE_POOL(rodata, unk8);
*(u32 *) ((u8 *) &loc_8 + 0x30) = 6;
fn_1_4F734((FontDrawPacket *) &loc_8);
}
fn_1_52088();
fn_8_68F4();
}
/* fzgx:end fn_8_4F64 */

/* fzgx:begin fn_8_520C */
void fn_8_520C(void) {
}
/* fzgx:end fn_8_520C */

/* fzgx:begin fn_8_5210 */
void fn_8_5210(void) {
}
/* fzgx:end fn_8_5210 */

/* fzgx:begin fn_8_5214 */
void fn_8_5214(void) {
}
/* fzgx:end fn_8_5214 */

/* fzgx:begin fn_8_530C */
void fn_8_530C(void) {
    TitleState *state = &TITLE_STATE;
    struct TitleRodata *rodata = (struct TitleRodata *) &lbl_8_rodata_0;
    struct FzgxCopy88 loc_60;
    struct FzgxCopy88 loc_8;

    if (state->unk_23D != 0) {
        fn_1_3F038();
        return;
    }
    if (state->unk_242 != 0) {
        if (fn_1_3F038() != 0) {
            if (state->unk_0!= 0) {
                state->unk_1= 1;
                state->unk_0= 0;
                return;
            }
            lbl_1_bss_96A = 0xA3;
        }
        return;
    }
    fn_1_52070(0x60);
    loc_60 = *(struct FzgxCopy88 *)&lbl_1_rodata_26F8;
    loc_60.words[0] = 0x100;
    *(f32 *) ((u8 *) &loc_60 + 4) = TITLE_POOL(rodata, unk2c);
    *(f32 *) ((u8 *) &loc_60 + 8) = TITLE_POOL(rodata, unk30);
    *(f32 *) ((u8 *) &loc_60 + 12) = TITLE_POOL(rodata, unk34);
    *(u32 *) ((u8 *) &loc_60 + 0x30) = 0xD;
    fn_1_51678((FontDrawPacket *) &loc_60, 0x100, 0, 0, 0xFA, 0x22);
    fn_1_4F734((FontDrawPacket *) &loc_60);
    fn_1_52088();
    fn_1_52070(0x220);
    state->unk_220 = TITLE_POOL(rodata, unk8);
    fn_1_52088();
    fn_1_52070(0x140);
    if (state->unk_2!= 0 && (lbl_801A66A0 & 0x18)) {
        loc_8 = *(struct FzgxCopy88 *)&lbl_1_rodata_26F8;
        loc_8.words[0] = 0x102;
        fn_1_51678((FontDrawPacket *) &loc_8, loc_8.words[0], 0,
                   (((fn_1_486C4(loc_8.words[0]) >> 2) & 0x3FFF) * 3),
                   (fn_1_48690(loc_8.words[0])), ((fn_1_486C4(0x102) >> 2) & 0x3FFF));
        *(f32 *) ((u8 *) &loc_8 + 4) = TITLE_POOL(rodata, unk0);
        *(f32 *) ((u8 *) &loc_8 + 8) = TITLE_POOL(rodata, unk4);
        *(f32 *) ((u8 *) &loc_8 + 12) = TITLE_POOL(rodata, unk8);
        *(u32 *) ((u8 *) &loc_8 + 0x30) = 6;
        fn_1_4F734((FontDrawPacket *) &loc_8);
    }
    fn_1_52088();
    fn_8_6A70();
}
/* fzgx:end fn_8_530C */

/* fzgx:begin fn_8_55CC */
#ifdef __MWERKS__
#else
#define lbl_8_bss_238__fzgx_offset_5 (TITLE_STATE.unk_23D)
#define lbl_8_bss_238__fzgx_offset_A (TITLE_STATE.unk_242)
#endif
void fn_8_55CC(void) {
    if (lbl_8_bss_238__fzgx_offset_5 == 0) {
    lbl_8_bss_238__fzgx_offset_A = 0;
    fn_8_D024();
    }
}
/* fzgx:end fn_8_55CC */

/* fzgx:begin fn_8_5608 */
void fn_8_5608(void) {
    TitleState *state = &TITLE_STATE;
    struct TitleRodata *rodata = (struct TitleRodata *)&lbl_8_rodata_0;
    struct FzgxCopy88 loc_60;
    struct FzgxCopy88 loc_8;

    if (state->unk_23D != 0) {
        fn_1_3F038();
        return;
    }
    if (state->unk_242 != 0) {
        if (fn_1_3F038() != 0) {
            if (state->unk_0!= 0) {
                state->unk_1= 1;
                state->unk_0= 0;
                return;
            }
            lbl_1_bss_96A = 0x9E;
        }
        return;
    }
    fn_1_52070(0x60);
    loc_60 = *(struct FzgxCopy88 *)&lbl_1_rodata_26F8;
    loc_60.words[0] = 0x100;
    *(f32 *)((u8 *)&loc_60 + 4) = TITLE_POOL(rodata, unk2c);
    *(f32 *)((u8 *)&loc_60 + 8) = TITLE_POOL(rodata, unk30);
    *(f32 *)((u8 *)&loc_60 + 12) = TITLE_POOL(rodata, unk34);
    *(u32 *)((u8 *)&loc_60 + 0x30) = 0xD;
    fn_1_51678((FontDrawPacket *)&loc_60, 0x100, 0, 0, 0xFA, 0x22);
    fn_1_4F734((FontDrawPacket *)&loc_60);
    fn_1_52088();
    fn_1_52070(0x220);
    state->unk_220 = TITLE_POOL(rodata, unk8);
    fn_1_52088();
    fn_1_52070(0x140);
    if (state->unk_2!= 0 && (lbl_801A66A0 & 0x18)) {
        loc_8 = *(struct FzgxCopy88 *)&lbl_1_rodata_26F8;
        loc_8.words[0] = 0x102;
        fn_1_51678((FontDrawPacket *)&loc_8, loc_8.words[0], 0,
                   (((fn_1_486C4(loc_8.words[0]) >> 2) & 0x3FFF) * 3),
                   fn_1_48690(loc_8.words[0]),
                   ((fn_1_486C4(0x102) >> 2) & 0x3FFF));
        *(f32 *)((u8 *)&loc_8 + 4) = TITLE_POOL(rodata, unk0);
        *(f32 *)((u8 *)&loc_8 + 8) = TITLE_POOL(rodata, unk4);
        *(f32 *)((u8 *)&loc_8 + 12) = TITLE_POOL(rodata, unk8);
        *(u32 *)((u8 *)&loc_8 + 0x30) = 6;
        fn_1_4F734((FontDrawPacket *)&loc_8);
    }
    fn_1_52088();
    fn_8_D034();
}
/* fzgx:end fn_8_5608 */

/* fzgx:begin fn_8_5810 */
#ifdef __MWERKS__
#else
#define lbl_8_bss_238__fzgx_offset_5 (TITLE_STATE.unk_23D)
#endif
void fn_8_5810(void) {
    if (lbl_8_bss_238__fzgx_offset_5 == 0) {
    fn_8_D5F4();
    }
}
/* fzgx:end fn_8_5810 */

/* fzgx:begin fn_8_5C4C */
void fn_8_5C4C(void) {
}
/* fzgx:end fn_8_5C4C */

/* fzgx:begin fn_8_5C50 */
void fn_8_5C50(void) {
}
#undef FIND_CODE
/* fzgx:end fn_8_5C50 */

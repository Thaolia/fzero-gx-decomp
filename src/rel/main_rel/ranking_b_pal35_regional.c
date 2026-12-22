/* PAL (GFZP01) code-only regional fragments of rel/main_rel/ranking_b.c: the USA blocks of the functions whose PAL retail code is the same. The TU's data is a static section
   scaffold (its objects in retail order; tentative .bss objects get a first-access primer in .fzgxpool; fzgx_gap_* objects stand for the strings and literals the
   other functions of the TU put between them), so that MWCC addresses it off one base register per section as in the whole TU. poolfix retargets the base and
   every scaffold object to the PAL retail symbol and empties the data sections: the data stays the retail one. Symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ranking.h"
#include "rel/main_rel/game_mode.h"
#include "layout_check.h"
#include "rel/main_rel/credit_record.h"
#include "rel/main_rel/data/lbl_1_data_4A430.h"
#include "rel/main_rel/data/lbl_1_data_4B368.h"
#include "rel/main_rel/data/lbl_1_data_4BDCC.h"
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_96A;
#endif
extern void fn_1_157950(void);
extern void fn_1_157FC8(void);
extern u32 fn_1_157920(void);
extern void fn_1_4060(void);

typedef CreditRecord Obj_1_bss_8F574_At0;
CHECK_SIZE(Obj_1_bss_8F574_At0, 0x1C);
extern u8 lbl_1_bss_8F568;
extern f32 lbl_1_bss_8F56C;
extern f32 lbl_1_bss_8F570;
extern Obj_1_bss_8F574_At0 *lbl_1_bss_8F574;
extern u32 lbl_1_bss_8F578;
extern s32 lbl_1_bss_8F57C;
extern s32 lbl_1_bss_8F580;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL credit tables (retail lbl_1_data_54804 / 5578C / 557A8 behind lbl_1_data_4C788): 142 records with the European localization staff, then two single end records.
   USA's three tables (124 / 95 / 89 records) are other data; the strings named here are the PAL fragments' (data/regional/lbl_1_data_49B08_pal50.c and its neighbours) or the 25 PAL-only ones below. */
extern char lbl_1_data_49B28[];
extern char lbl_1_data_49B38[];
extern char lbl_1_data_49B44[];
extern char lbl_1_data_49B58[];
extern char lbl_1_data_49B64[];
extern char lbl_1_data_49B78[];
extern char lbl_1_data_49B8C[];
extern char lbl_1_data_49B9C[];
extern char lbl_1_data_49BB4[];
extern char lbl_1_data_49BC4[];
extern char lbl_1_data_49BDC[];
extern char lbl_1_data_49BEC[];
extern char lbl_1_data_49C04[];
extern char lbl_1_data_49C18[];
extern char lbl_1_data_49C34[];
extern char lbl_1_data_49C44[];
extern char lbl_1_data_49C50[];
extern char lbl_1_data_49C64[];
extern char lbl_1_data_49C74[];
extern char lbl_1_data_49C80[];
extern char lbl_1_data_49C90[];
extern char lbl_1_data_49C9C[];
extern char lbl_1_data_49CAC[];
extern char lbl_1_data_49CBC[];
extern char lbl_1_data_49CCC[];
extern char lbl_1_data_49CE0[];
extern char lbl_1_data_49CF0[];
extern char lbl_1_data_49D10[];
extern char lbl_1_data_49D24[];
extern char lbl_1_data_49D30[];
extern char lbl_1_data_49D40[];
extern char lbl_1_data_49D54[];
extern char lbl_1_data_49D64[];
extern char lbl_1_data_49D70[];
extern char lbl_1_data_49D84[];
extern char lbl_1_data_49D94[];
extern char lbl_1_data_49DA0[];
extern char lbl_1_data_49DB0[];
extern char lbl_1_data_49DC0[];
extern char lbl_1_data_49DD4[];
extern char lbl_1_data_49DE4[];
extern char lbl_1_data_49DF8[];
extern char lbl_1_data_49E08[];
extern char lbl_1_data_49E18[];
extern char lbl_1_data_49E2C[];
extern char lbl_1_data_49E44[];
extern char lbl_1_data_49E58[];
extern char lbl_1_data_49E64[];
extern char lbl_1_data_49E70[];
extern char lbl_1_data_49E80[];
extern char lbl_1_data_49E90[];
extern char lbl_1_data_49E98[];
extern char lbl_1_data_49EA8[];
extern char lbl_1_data_49EB8[];
extern char lbl_1_data_49EC4[];
extern char lbl_1_data_49ED0[];
extern char lbl_1_data_49EDC[];
extern char lbl_1_data_49EF4[];
extern char lbl_1_data_49F14[];
extern char lbl_1_data_49F20[];
extern char lbl_1_data_49F30[];
extern char lbl_1_data_49F3C[];
extern char lbl_1_data_49F48[];
extern char lbl_1_data_49F58[];
extern char lbl_1_data_49F6C[];
extern char lbl_1_data_49F78[];
extern char lbl_1_data_49F84[];
extern char lbl_1_data_49F94[];
extern char lbl_1_data_49FA8[];
extern char lbl_1_data_49FB8[];
extern char lbl_1_data_49FC8[];
extern char lbl_1_data_49FD8[];
extern char lbl_1_data_49FE8[];
extern char lbl_1_data_49FF8[];
extern char lbl_1_data_4A008[];
extern char lbl_1_data_4A014[];
extern char lbl_1_data_4A028[];
extern char lbl_1_data_4A03C[];
extern char lbl_1_data_4A048[];
extern char lbl_1_data_4A060[];
extern char lbl_1_data_4A078[];
extern char lbl_1_data_4A088[];
extern char lbl_1_data_4A094[];
extern char lbl_1_data_4A0A0[];
extern char lbl_1_data_4A0B0[];
extern char lbl_1_data_4A0C4[];
extern char lbl_1_data_4A0D0[];
extern char lbl_1_data_4A0DC[];
extern char lbl_1_data_4A0F0[];
extern char lbl_1_data_4A0FC[];
extern char lbl_1_data_4A118[];
extern char lbl_1_data_4A128[];
extern char lbl_1_data_4A138[];
extern char lbl_1_data_4A14C[];
extern char lbl_1_data_4A158[];
extern char lbl_1_data_4A16C[];
extern char lbl_1_data_4A1AC[];
extern char lbl_1_data_4A1BC[];
extern char lbl_1_data_4A1FC[];
extern char lbl_1_data_4A20C[];
extern char lbl_1_data_4A21C[];
extern char lbl_1_data_4A230[];
extern char lbl_1_data_4A25C[];
extern char lbl_1_data_4A270[];
extern char lbl_1_data_4A284[];
extern char lbl_1_data_4A298[];
extern char lbl_1_data_4A2A8[];
extern char lbl_1_data_4A2EC[];
extern char lbl_1_data_4A328[];
extern char lbl_1_data_4A368[];
extern char lbl_1_data_4A3B0[];
extern char lbl_1_data_4A3F4[];
char lbl_1_data_543BC[] = "COORDINATION";
char lbl_1_data_54430[] = "TORU INAGE";
char lbl_1_data_5443C[] = "EUROPEAN LOCALIZATION";
char lbl_1_data_54454[] = "PRODUCT LOCALIZATION TEAM";
char lbl_1_data_54470[] = "ANDY FEY";
char lbl_1_data_5447C[] = "ENGLISH TEXT";
char lbl_1_data_544AC[] = "TRANSLATION";
char lbl_1_data_544B8[] = "GERMAN";
char lbl_1_data_544C0[] = "DANIEL SCHAEFERS";
char lbl_1_data_544D4[] = "MARTINA DEIMEL";
char lbl_1_data_544E4[] = "HELGE FRIEDRICH";
char lbl_1_data_544F4[] = "FRENCH";
char lbl_1_data_544FC[] = "PIERRE SANCHEZ";
char lbl_1_data_5450C[] = "ANGELIQUE BLANCHEMAISON";
char lbl_1_data_54524[] = "ZADIA MESSERLI";
char lbl_1_data_54534[] = "SPANISH";
char lbl_1_data_5453C[] = "PALMA SANCHEZ DE MOYA RODRIGUEZ";
char lbl_1_data_5455C[] = "MIGUEL LOPEZ GENICIO";
char lbl_1_data_54574[] = "IVAN GARRIDO GONZALEZ";
char lbl_1_data_5458C[] = "ITALIAN";
char lbl_1_data_54594[] = "CHRISTIAN MASSI";
char lbl_1_data_545A4[] = "ANDREA SALVI";
char lbl_1_data_545B4[] = "MARINA PARIS";
char lbl_1_data_545C4[] = "VALIDATION AND TESTING TEAM";
char lbl_1_data_54620[] = "HITOMI NAITOH";
CreditRecord lbl_1_data_54804[142] = {
    {0x0050, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0014, 0x0014, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49B28},
    {0x00A0, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49B38},
    {0x0020, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49B44},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49B58},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49B64},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49B78},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49B8C},
    {0x005A, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49B9C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49BB4},
    {0x005A, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49BC4},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49BDC},
    {0x005A, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49BEC},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49C04},
    {0x005A, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49C18},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49C34},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49C44},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49C50},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49C64},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49C74},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49C80},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49C90},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49C9C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49CAC},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49CBC},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49CCC},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49CE0},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x000E, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49CF0},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49D10},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49D24},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49D30},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49D40},
    {0x005A, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49D54},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49D64},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49D70},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49D84},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49D94},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49DA0},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49DB0},
    {0x0016, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49DC0},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49DD4},
    {0x0016, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49DC0},
    {0x005A, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49DE4},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49DF8},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49E08},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49E18},
    {0x005A, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49E2C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49E44},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49E58},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49E64},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49E70},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49E80},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49E90},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49E98},
    {0x003C, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49EA8},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x000E, 0x000E, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49EB8},
    {0x0012, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49EC4},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x000E, 0x000E, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49ED0},
    {0x0012, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x000E, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49EDC},
    {0x003C, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x000E, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49EF4},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x000E, 0x000E, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49F14},
    {0x0012, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49F20},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x000E, 0x000E, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49F30},
    {0x0012, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49F3C},
    {0x003C, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49F48},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49F58},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49F6C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49F78},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49F84},
    {0x003C, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49F94},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49FA8},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49FB8},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49FC8},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49FD8},
    {0x0028, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49FE8},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_49FF8},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A008},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A014},
    {0x0028, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_4A028},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A03C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x000F, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A048},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x000F, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A060},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A078},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A088},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_4A094},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A0A0},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A0B0},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A0C4},
    {0x00A0, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0018, 0x0014, 0x00000002U, 0xFF0000FFU, (u8 *)&lbl_1_data_4A0D0},
    {0x0030, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49B38},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A0DC},
    {0x0030, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_4A0F0},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A0FC},
    {0x0030, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_543BC},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A118},
    {0x0030, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_49F6C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A128},
    {0x0030, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_4A138},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A14C},
    {0x0030, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_4A158},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A16C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_54430},
    {0x0076, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000007U, 0x80FF80FFU, (u8 *)&lbl_1_data_5443C},
    {0x0020, 0x0000, 0x0018, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_54454},
    {0x0020, 0x0000, 0x0018, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_543BC},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_54470},
    {0x0020, 0x0000, 0x0018, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_5447C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A1AC},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A1BC},
    {0x0020, 0x0000, 0x0018, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_544AC},
    {0x001C, 0x0000, 0x0018, 0x0000, 0x00000000U, 0x0010, 0x000E, 0x00000008U, 0xFFFF80FFU, (u8 *)&lbl_1_data_544B8},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_544C0},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_544D4},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_544E4},
    {0x001C, 0x0000, 0x0018, 0x0000, 0x00000000U, 0x0010, 0x000E, 0x00000008U, 0xFFFF80FFU, (u8 *)&lbl_1_data_544F4},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_544FC},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_5450C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_54524},
    {0x001C, 0x0000, 0x0018, 0x0000, 0x00000000U, 0x0010, 0x000E, 0x00000008U, 0xFFFF80FFU, (u8 *)&lbl_1_data_54534},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_5453C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_5455C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_54574},
    {0x0020, 0x0000, 0x0018, 0x0000, 0x00000000U, 0x0010, 0x000E, 0x00000008U, 0xFFFF80FFU, (u8 *)&lbl_1_data_5458C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_54594},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_545A4},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_545B4},
    {0x0020, 0x0000, 0x0018, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_545C4},
    {0x0076, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_4A1FC},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A20C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A21C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A230},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_54620},
    {0x0020, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A25C},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A270},
    {0x0078, 0x0000, 0x0010, 0x0000, 0x00000000U, 0x0010, 0x0010, 0x00000000U, 0x00FFFFFFU, (u8 *)&lbl_1_data_4A284},
    {0x0018, 0x0000, 0x0020, 0x0000, 0x00000000U, 0x0012, 0x0012, 0x00000001U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A298},
    {0x01E0, 0x0000, 0x0140, 0x0000, 0x00000001U, 0x000E, 0x0010, 0x00000006U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A2A8},
    {0x0012, 0x0000, 0x0140, 0x0000, 0x00000001U, 0x000E, 0x0010, 0x00000006U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A2EC},
    {0x0012, 0x0000, 0x0140, 0x0000, 0x00000001U, 0x000E, 0x0010, 0x00000006U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A328},
    {0x0012, 0x0000, 0x0140, 0x0000, 0x00000001U, 0x000E, 0x0010, 0x00000006U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A368},
    {0x0012, 0x0000, 0x0140, 0x0000, 0x00000001U, 0x000E, 0x0010, 0x00000006U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A3B0},
    {0x0012, 0x0000, 0x0140, 0x0000, 0x00000001U, 0x000E, 0x0010, 0x00000006U, 0xFFFFFFFFU, (u8 *)&lbl_1_data_4A3F4},
    {-0x2, 0x20CE, 0x0000, 0x0000, 0x00000000U, 0x0000, 0x0000, 0x00000000U, 0x00FFFFFFU, 0},
};
CreditRecord lbl_1_data_5578C[1] = {
    {-0x2, 0x13EC, 0x0000, 0x0000, 0x00000000U, 0x0000, 0x0000, 0x00000000U, 0x00FFFFFFU, 0},
};
CreditRecord lbl_1_data_557A8[1] = {
    {-0x2, 0x071C, 0x0000, 0x0000, 0x00000000U, 0x0000, 0x0000, 0x00000000U, 0x00FFFFFFU, 0},
};
uptr lbl_1_data_4C788[3] = {(uptr)lbl_1_data_54804, (uptr)lbl_1_data_5578C, (uptr)lbl_1_data_557A8};
#else
uptr lbl_1_data_4C788[3] = {(uptr)lbl_1_data_4A430, (uptr)lbl_1_data_4B368, (uptr)lbl_1_data_4BDCC};
#endif
f32 fn_1_1577D0(u32 arg0, u32 arg1, f32 arg2);
void fn_1_157820(void);
void fn_1_1578C4(void);
u32 fn_1_157920(void);
u32 fn_1_157930(void);
void fn_1_157940(void);
#include "font.h"
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_96A;
#endif
extern void fn_1_157950(void);
extern void fn_1_157FC8(void);
extern u32 fn_1_157920(void);
extern void fn_1_4060(void);
extern FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_49410(void);
extern void fn_1_495B0(u32);
enum { FONT_DRAW_FLAGS = 3u << 30 };
extern void fn_1_5233C(void *arg0, void *arg1);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_495C8(int);
extern void fn_1_49590(f32);
extern void fn_1_4955C(f32,f32);
#include "font_color.h"
#ifdef __MWERKS__
extern void fn_1_49514(u32*);
#endif
extern void fn_1_494DC(s16);
extern void fn_1_4965C(u8);
extern void fn_1_51678(FontDrawPacket*,u32,s16,s16,s16,s16);
extern int fn_1_4F734(FontDrawPacket*);
extern void fn_1_496FC(f32,f32);
extern void fn_1_495A0(f32);
extern void fn_1_4CF3C(const char*,f32,...);
extern void fn_1_4AE0C(const char*,...);
void fn_1_157950(void);
#include "font.h"
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_96A;
#endif
extern void fn_1_157950(void);
extern void fn_1_157FC8(void);
extern u32 fn_1_157920(void);
extern void fn_1_4060(void);
extern void fn_1_49410(void);
extern void fn_1_496FC(f32, f32);
extern void fn_1_495B0(u32);
#define FONT_DRAW_TEXT_FLAGS ((1U << 31) | (1U << 30))
extern void fn_1_49748(f32);
extern void fn_1_49590(f32);
extern void fn_1_4955C(f32, f32);
#include "font_color.h"
#ifdef __MWERKS__
extern void fn_1_49514(u32 *);
#endif
extern void fn_1_494DC(s16);
extern void fn_1_4965C(u8);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_495A0(f32);
extern void fn_1_4A0D8(const char *);
void fn_1_157FC8(void);
#undef FONT_DRAW_TEXT_FLAGS
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
u8 lbl_1_bss_8F568;
f32 lbl_1_bss_8F56C;
f32 lbl_1_bss_8F570;
Obj_1_bss_8F574_At0 *lbl_1_bss_8F574;
u32 lbl_1_bss_8F578;
s32 lbl_1_bss_8F57C;
s32 lbl_1_bss_8F580;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_8F568;
    s = *(u8 *)&lbl_1_bss_8F56C;
    s = *(u8 *)&lbl_1_bss_8F570;
    s = *(u8 *)&lbl_1_bss_8F574;
    s = *(u8 *)&lbl_1_bss_8F578;
    s = *(u8 *)&lbl_1_bss_8F57C;
    s = *(u8 *)&lbl_1_bss_8F580;
}

/* fzgx:begin fn_1_1577D0 */
f32 fn_1_1577D0(u32 arg0, u32 arg1, f32 arg2) {
    lbl_1_bss_8F568 = arg0;
    lbl_1_bss_8F56C = 0.0f;
    lbl_1_bss_8F570 = arg2;
    lbl_1_bss_8F574 = (Obj_1_bss_8F574_At0 *)lbl_1_data_4C788[(s8)arg1];
    lbl_1_bss_8F578 = 1;
    lbl_1_bss_8F57C = 0;
    lbl_1_bss_8F580 = 600;
    return arg2;
}
/* fzgx:end fn_1_1577D0 */

/* fzgx:begin fn_1_157820 */
void fn_1_157820(void) {
    u8 index;

    if (lbl_1_bss_8F57C == 0) {
        lbl_1_bss_8F56C += lbl_1_bss_8F570;
    } else {
        if (lbl_1_bss_8F580 > 0) {
            lbl_1_bss_8F580 -= 1;
        }

        index = lbl_1_bss_8B3A0.unk_9E;
        if (((*(&lbl_1_bss_9F8[0].unk_8 + index * 10) >> 8) & 1) ||
            lbl_1_bss_8F580 == 0) {
            lbl_1_bss_8F578 = 0;
        }
    }

    if ((s32)fn_1_157920() == 0) {
        fn_1_4060();
    }
}
/* fzgx:end fn_1_157820 */

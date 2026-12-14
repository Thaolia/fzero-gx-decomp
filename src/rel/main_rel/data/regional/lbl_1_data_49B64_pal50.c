/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
#include "rel/main_rel/data/lbl_1_data_4A430.h"
#include "rel/main_rel/data/lbl_1_data_4B368.h"
#include "rel/main_rel/data/lbl_1_data_4BDCC.h"
#include "layout_check.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_53E10[4] __attribute__((aligned(8))) = {0x00, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset


CHECK_SIZE(CreditRecord, 0x1C);
CHECK_SIZE(Data_lbl_1_data_4A430, 0xD90);
CHECK_SIZE(Data_lbl_1_data_4B368, 0xA64);
CHECK_SIZE(Data_lbl_1_data_4BDCC, 0x9BC);

extern char lbl_1_data_49B08[10];
extern char lbl_1_data_49B14[9];
extern u8 lbl_1_data_49B20[8];
extern char lbl_1_data_49B28[14];
extern char lbl_1_data_49B38[9];
extern char lbl_1_data_49B44[18];
extern char lbl_1_data_49B58[9];
extern char lbl_1_data_49B64[18];
extern char lbl_1_data_49B78[17];
extern char lbl_1_data_49B8C[13];
extern char lbl_1_data_49B9C[23];
extern char lbl_1_data_49BB4[15];
extern char lbl_1_data_49BC4[22];
extern char lbl_1_data_49BDC[13];
extern char lbl_1_data_49BEC[23];
extern char lbl_1_data_49C04[17];
extern char lbl_1_data_49C18[26];
extern char lbl_1_data_49C34[13];
extern char lbl_1_data_49C44[12];
extern char lbl_1_data_49C50[17];
extern char lbl_1_data_49C64[14];
extern char lbl_1_data_49C74[11];
extern char lbl_1_data_49C80[15];
extern char lbl_1_data_49C90[11];
extern char lbl_1_data_49C9C[16];
extern char lbl_1_data_49CAC[14];
extern char lbl_1_data_49CBC[15];
extern char lbl_1_data_49CCC[18];
extern char lbl_1_data_49CE0[14];
extern char lbl_1_data_49CF0[30];
extern char lbl_1_data_49D10[19];
extern char lbl_1_data_49D24[11];
extern char lbl_1_data_49D30[13];
extern char lbl_1_data_49D40[19];
extern char lbl_1_data_49D54[16];
extern char lbl_1_data_49D64[10];
extern char lbl_1_data_49D70[20];
extern char lbl_1_data_49D84[15];
extern char lbl_1_data_49D94[12];
extern char lbl_1_data_49DA0[14];
extern char lbl_1_data_49DB0[13];
extern char lbl_1_data_49DC0[17];
extern char lbl_1_data_49DD4[15];
extern char lbl_1_data_49DE4[17];
extern char lbl_1_data_49DF8[15];
extern char lbl_1_data_49E08[13];
extern char lbl_1_data_49E18[19];
extern char lbl_1_data_49E2C[22];
extern char lbl_1_data_49E44[17];
extern char lbl_1_data_49E58[12];
extern char lbl_1_data_49E64[9];
extern char lbl_1_data_49E70[14];
extern char lbl_1_data_49E80[15];
extern char lbl_1_data_49E90[6];
extern char lbl_1_data_49E98[15];
extern char lbl_1_data_49EA8[15];
extern char lbl_1_data_49EB8[9];
extern char lbl_1_data_49EC4[11];
extern char lbl_1_data_49ED0[9];
extern char lbl_1_data_49EDC[24];
extern char lbl_1_data_49EF4[31];
extern char lbl_1_data_49F14[12];
extern char lbl_1_data_49F20[13];
extern char lbl_1_data_49F30[10];
extern char lbl_1_data_49F3C[11];
extern char lbl_1_data_49F48[14];
extern char lbl_1_data_49F58[17];
extern char lbl_1_data_49F6C[10];
extern char lbl_1_data_49F78[10];
extern char lbl_1_data_49F84[14];
extern char lbl_1_data_49F94[20];
extern char lbl_1_data_49FA8[15];
extern char lbl_1_data_49FB8[16];
extern char lbl_1_data_49FC8[15];
extern char lbl_1_data_49FD8[14];
extern char lbl_1_data_49FE8[16];
extern char lbl_1_data_49FF8[16];
extern char lbl_1_data_4A008[12];
extern char lbl_1_data_4A014[17];
extern char lbl_1_data_4A028[17];
extern char lbl_1_data_4A03C[11];
extern char lbl_1_data_4A048[24];
extern char lbl_1_data_4A060[24];
extern char lbl_1_data_4A078[14];
extern char lbl_1_data_4A088[10];
extern char lbl_1_data_4A094[10];
extern char lbl_1_data_4A0A0[15];
extern char lbl_1_data_4A0B0[17];
extern char lbl_1_data_4A0C4[12];
extern char lbl_1_data_4A0D0[9];
extern char lbl_1_data_4A0DC[17];
extern char lbl_1_data_4A0F0[11];
extern char lbl_1_data_4A0FC[15];
extern char lbl_1_data_4A10C[12];
extern char lbl_1_data_4A118[14];
extern char lbl_1_data_4A128[15];
extern char lbl_1_data_4A138[19];
extern char lbl_1_data_4A14C[11];
extern char lbl_1_data_4A158[18];
extern char lbl_1_data_4A16C[15];
extern char lbl_1_data_4A17C[18];
extern char lbl_1_data_4A190[28];
extern char lbl_1_data_4A1AC[15];
extern char lbl_1_data_4A1BC[15];
extern char lbl_1_data_4A1CC[24];
extern char lbl_1_data_4A1E4[12];
extern char lbl_1_data_4A1F0[12];
extern char lbl_1_data_4A1FC[15];
extern char lbl_1_data_4A20C[16];
extern char lbl_1_data_4A21C[17];
extern char lbl_1_data_4A230[12];
extern char lbl_1_data_4A23C[18];
extern char lbl_1_data_4A250[12];
extern char lbl_1_data_4A25C[20];
extern char lbl_1_data_4A270[17];
extern char lbl_1_data_4A284[19];
extern char lbl_1_data_4A298[13];
extern char lbl_1_data_4A2A8[67];
extern char lbl_1_data_4A2EC[57];
extern char lbl_1_data_4A328[62];
extern char lbl_1_data_4A368[70];
extern char lbl_1_data_4A3B0[66];
extern char lbl_1_data_4A3F4[59];
extern char lbl_1_data_4B1C0[27];
extern char lbl_1_data_4B1DC[34];
extern u8 lbl_1_data_4B200[4];
extern char lbl_1_data_4B204[25];
extern char lbl_1_data_4B220[47];
extern char lbl_1_data_4B250[15];
extern char lbl_1_data_4B260[16];
extern char lbl_1_data_4B270[15];
extern char lbl_1_data_4B280[21];
extern char lbl_1_data_4B298[22];
extern char lbl_1_data_4B2B0[13];
extern char lbl_1_data_4B2C0[13];
extern char lbl_1_data_4B2D0[18];
extern char lbl_1_data_4B2E4[18];
extern char lbl_1_data_4B2F8[12];
extern char lbl_1_data_4B304[14];
extern char lbl_1_data_4B314[14];
extern char lbl_1_data_4B324[66];
























#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49B64[18] __attribute__((aligned(4))) = "HIROYUKI SAKAMOTO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49B78[17] __attribute__((aligned(8))) = "PROGRAM DIRECTOR";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49B8C[13] __attribute__((aligned(4))) = "TETSUYA KAKU";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49B9C[23] __attribute__((aligned(4))) = "COURSE DESIGN DIRECTOR";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49BB4[15] __attribute__((aligned(4))) = "JUNICHI YAMADA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49BC4[22] __attribute__((aligned(4))) = "STAGE DESIGN DIRECTOR";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49BDC[13] __attribute__((aligned(4))) = "DAISUKE SATO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49BEC[23] __attribute__((aligned(4))) = "MOTION DESIGN DIRECTOR";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C04[17] __attribute__((aligned(4))) = "MANABU TSUKAMOTO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C18[26] __attribute__((aligned(8))) = "CHARACTER DESIGN DIRECTOR";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C34[13] __attribute__((aligned(4))) = "SANAE TAKEDA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C44[12] __attribute__((aligned(4))) = "PROGRAMMERS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C50[17] __attribute__((aligned(8))) = "YOSHINORI SUZUKI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C64[14] __attribute__((aligned(4))) = "NAOHIRO HIRAO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C74[11] __attribute__((aligned(4))) = "YUTAKA ITO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C80[15] __attribute__((aligned(8))) = "KAZUNORI OYAMA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C90[11] __attribute__((aligned(8))) = "NORIO HAGA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49C9C[16] __attribute__((aligned(4))) = "HIROHITO HORINO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49CAC[14] __attribute__((aligned(4))) = "KOUJI TOKIEDA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49CBC[15] __attribute__((aligned(4))) = "NOBUYUKI MIURA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49CCC[18] __attribute__((aligned(4))) = "SHOJI KATSURAGAWA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49CE0[14] __attribute__((aligned(8))) = "TOYO TERAMOTO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49CF0[30] __attribute__((aligned(8))) = "CHARACTER & MACHINE DESIGNERS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49D10[19] __attribute__((aligned(8))) = "TOSHIHIRO FUJIMAKI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49D24[11] __attribute__((aligned(4))) = "JUN YUKAWA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49D30[13] __attribute__((aligned(8))) = "NAOKI SOMEYA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49D40[19] __attribute__((aligned(8))) = "MICHIHIKO HATOYAMA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49D54[16] __attribute__((aligned(4))) = "STAGE DESIGNERS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49D64[10] __attribute__((aligned(4))) = "YUKIO ODA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49D70[20] __attribute__((aligned(8))) = "KEN-ICHIRO YASUTOMI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49D84[15] __attribute__((aligned(4))) = "NOBUAKI MITAKE";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49D94[12] __attribute__((aligned(4))) = "MARI SASAKI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49DA0[14] __attribute__((aligned(8))) = "MIHO NAKAMURA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49DB0[13] __attribute__((aligned(8))) = "HIROKI KOIKE";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49DC0[17] __attribute__((aligned(8))) = "    (AVANT Inc.)";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49DD4[15] __attribute__((aligned(4))) = "EIKO TAKAHASHI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49DE4[17] __attribute__((aligned(4))) = "MOTION DESIGNERS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49DF8[15] __attribute__((aligned(8))) = "MICHIO SHIRAKO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E08[13] __attribute__((aligned(8))) = "KENTARO NINA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E18[19] __attribute__((aligned(8))) = "TAKAYUKI SORIMACHI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E2C[22] __attribute__((aligned(4))) = "2D GRAPHICS DESIGNERS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E44[17] __attribute__((aligned(4))) = "CHIGAKU FUKUHARA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E58[12] __attribute__((aligned(8))) = "SAIZO NAGAI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E64[9] __attribute__((aligned(4))) = "PLANNERS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E70[14] __attribute__((aligned(8))) = "EIGO KASAHARA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E80[15] __attribute__((aligned(8))) = "TAKESHI OGUCHI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E90[6] __attribute__((aligned(8))) = "MUSIC";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49E98[15] __attribute__((aligned(8))) = "HIDENORI SHOJI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49EA8[15] __attribute__((aligned(8))) = "MUSIC ENGINEER";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49EB8[9] __attribute__((aligned(8))) = "MIXED BY";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49EC4[11] __attribute__((aligned(4))) = " LEFTBROWN";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49ED0[9] __attribute__((aligned(8))) = "MIXED AT";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49EDC[24] __attribute__((aligned(4))) = " MUSICA TECHNOLOGY LTD.";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49EF4[31] __attribute__((aligned(4))) = "THEME SONGS FOR THE CHARACTERS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F14[12] __attribute__((aligned(4))) = "COMPOSED BY";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F20[13] __attribute__((aligned(8))) = " DAIKI KASHO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F30[10] __attribute__((aligned(8))) = "LYRICS BY";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F3C[11] __attribute__((aligned(4))) = " ALAN BRAY";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F48[14] __attribute__((aligned(8))) = "SOUND EFFECTS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F58[17] __attribute__((aligned(8))) = "HARUYOSHI TOMITA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F6C[10] __attribute__((aligned(4))) = "PUBLICITY";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F78[10] __attribute__((aligned(8))) = "KOJI UEDA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F84[14] __attribute__((aligned(4))) = "MASAE OHTOSHI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49F94[20] __attribute__((aligned(4))) = "PUBLICITY DESIGNERS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49FA8[15] __attribute__((aligned(8))) = "AKIRA YAMANAKA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49FB8[16] __attribute__((aligned(8))) = "AKIKO YOSHIZAWA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49FC8[15] __attribute__((aligned(8))) = "MOVIE PRODUCER";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49FD8[14] __attribute__((aligned(8))) = "YOSHIMI FUJII";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49FE8[16] __attribute__((aligned(8))) = "MOVIE DIRECTORS";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_49FF8[16] __attribute__((aligned(8))) = "TOSHIHIKO KAWAI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A008[12] __attribute__((aligned(8))) = "ATSUSHI ABE";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A014[17] __attribute__((aligned(4))) = "SHIMMEI KAWAHARA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A028[17] __attribute__((aligned(8))) = "MOVIE PRODUCTION";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A03C[11] __attribute__((aligned(4))) = "AVANT Inc.";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A048[24] __attribute__((aligned(8))) = "DIGITAL MEDIA LAB.,Inc.";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A060[24] __attribute__((aligned(8))) = "WILCO DREAM STUDIO Inc.";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A078[14] __attribute__((aligned(8))) = "NICE+DAY Inc.";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A088[10] __attribute__((aligned(8))) = "NOVA Inc.";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A094[10] __attribute__((aligned(4))) = "THANKS TO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A0A0[15] __attribute__((aligned(8))) = "KAZUHIRO IZAKI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A0B0[17] __attribute__((aligned(8))) = "YUKINOBU ARIKAWA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A0C4[12] __attribute__((aligned(4))) = "SAKAE OSUMI";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A0D0[9] __attribute__((aligned(8))) = "NINTENDO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A0DC[17] __attribute__((aligned(4))) = "SHIGERU MIYAMOTO";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A0F0[11] __attribute__((aligned(8))) = "SUPERVISOR";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A0FC[15] __attribute__((aligned(4))) = "TAKAYA IMAMURA";
#pragma explicit_zero_data reset
































































































































































































































































































































































































































































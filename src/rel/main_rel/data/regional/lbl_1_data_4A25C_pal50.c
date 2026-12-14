/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
#include "rel/main_rel/data/lbl_1_data_4A430.h"
#include "rel/main_rel/data/lbl_1_data_4B368.h"
#include "rel/main_rel/data/lbl_1_data_4BDCC.h"
#include "layout_check.h"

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
__declspec(section ".data") char lbl_1_data_4A25C[20] __attribute__((aligned(4))) = "NOA PRODUCT TESTING";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A270[17] __attribute__((aligned(4))) = "SUPER MARIO CLUB";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A284[19] __attribute__((aligned(4))) = "EXECUTIVE PRODUCER";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A298[13] __attribute__((aligned(4))) = "SATORU IWATA";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A2A8[67] __attribute__((aligned(4))) = "All Rights of Original \"F-ZERO\" games, including the copyrights of";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A2EC[57] __attribute__((aligned(4))) = "Game, Scenario, Music and Program, reserved by Nintendo.";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A328[62] __attribute__((aligned(4))) = "Excluding the foregoing, Copyright of Program newly developed";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A368[70] __attribute__((aligned(4))) = "by SEGA reserved by SEGA. Copyright of Music composed by daiki kasho,";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A3B0[66] __attribute__((aligned(4))) = "reserved by daiki kasho. \"F-ZERO GX\" copyrights of Game, Scenario";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4A3F4[59] __attribute__((aligned(4))) = "and Music except the above, reserved by Nintendo and SEGA.";
#pragma explicit_zero_data reset






































































































































































































































































































































































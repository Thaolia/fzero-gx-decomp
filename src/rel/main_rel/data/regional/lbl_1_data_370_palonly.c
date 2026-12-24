/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x370..0x4C0 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"
#include "fzgx_endian.h"

typedef struct { u32 v0[3]; u8 *p1[6]; u32 v2; } PalData_lbl_1_data_498;

extern char lbl_1_data_2CC[];
extern char lbl_1_data_2D0[];
extern char lbl_1_data_2D4[];
extern char lbl_1_data_2D8[];
extern char lbl_1_data_2DC[];
extern char lbl_1_data_2E0[];
extern char lbl_1_data_2E4[];
extern char lbl_1_data_2E8[];
extern char lbl_1_data_2EC[];
extern char lbl_1_data_2F0[];
extern char lbl_1_data_2F4[];
extern char lbl_1_data_2F8[];
extern char lbl_1_data_2FC[];
extern char lbl_1_data_300[];
extern char lbl_1_data_304[];
extern char lbl_1_data_308[];
extern char lbl_1_data_30C[];
extern char lbl_1_data_310[];
extern char lbl_1_data_314[];
extern char lbl_1_data_318[];
extern char lbl_1_data_31C[];
extern char lbl_1_data_320[];
extern char lbl_1_data_324[];
extern char lbl_1_data_328[];
extern char lbl_1_data_32C[];
extern char lbl_1_data_330[];
extern char lbl_1_data_334[];
extern char lbl_1_data_338[];
extern char lbl_1_data_33C[];
extern char lbl_1_data_340[];
extern char lbl_1_data_344[];
extern char lbl_1_data_348[];
extern char lbl_1_data_34C[];
extern char lbl_1_data_350[];
extern char lbl_1_data_354[];
extern char lbl_1_data_358[];
extern char lbl_1_data_35C[];
extern char lbl_1_data_360[];
extern char lbl_1_data_364[];
extern char lbl_1_data_368[];
extern char lbl_1_data_36C[];
extern u8 *lbl_1_data_370[41];
extern char lbl_1_data_414[12];
extern u8 lbl_1_data_420[76];
extern char lbl_1_data_45C[4];
extern char lbl_1_data_470[8];
extern char lbl_1_data_478[8];
extern char lbl_1_data_480[8];
extern char lbl_1_data_488[8];
extern char lbl_1_data_490[8];
extern PalData_lbl_1_data_498 lbl_1_data_498;

#pragma explicit_zero_data on
__declspec(section ".data") u8 *lbl_1_data_370[41] __attribute__((aligned(8))) = {
    (u8 *)&lbl_1_data_2CC, (u8 *)&lbl_1_data_2D0, (u8 *)&lbl_1_data_2D4, (u8 *)&lbl_1_data_2D8,
    (u8 *)&lbl_1_data_2DC, (u8 *)&lbl_1_data_2E0, (u8 *)&lbl_1_data_2E4, (u8 *)&lbl_1_data_2E8,
    (u8 *)&lbl_1_data_2EC, (u8 *)&lbl_1_data_2F0, (u8 *)&lbl_1_data_2F4, (u8 *)&lbl_1_data_2F8,
    (u8 *)&lbl_1_data_2FC, (u8 *)&lbl_1_data_300, (u8 *)&lbl_1_data_304, (u8 *)&lbl_1_data_308,
    (u8 *)&lbl_1_data_30C, (u8 *)&lbl_1_data_310, (u8 *)&lbl_1_data_314, (u8 *)&lbl_1_data_318,
    (u8 *)&lbl_1_data_31C, (u8 *)&lbl_1_data_320, (u8 *)&lbl_1_data_324, (u8 *)&lbl_1_data_328,
    (u8 *)&lbl_1_data_32C, (u8 *)&lbl_1_data_330, (u8 *)&lbl_1_data_334, (u8 *)&lbl_1_data_338,
    (u8 *)&lbl_1_data_33C, (u8 *)&lbl_1_data_340, (u8 *)&lbl_1_data_344, (u8 *)&lbl_1_data_348,
    (u8 *)&lbl_1_data_34C, (u8 *)&lbl_1_data_350, (u8 *)&lbl_1_data_354, (u8 *)&lbl_1_data_358,
    (u8 *)&lbl_1_data_35C, (u8 *)&lbl_1_data_360, (u8 *)&lbl_1_data_364, (u8 *)&lbl_1_data_368,
    (u8 *)&lbl_1_data_36C,
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_414[12] __attribute__((aligned(4))) = "\377\377\000\000main.c\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_420[76] __attribute__((aligned(8))) = {0x4F, 0x72, 0x64, 0x20, 0x49, 0x44, 0x3A, 0x20, 0x25, 0x64, 0x0A, 0x32, 0x44, 0x20, 0x49, 0x44, 0x3A, 0x20, 0x25, 0x64, 0x0A, 0x4C, 0x61, 0x73, 0x74, 0x20, 0x49, 0x44, 0x3A, 0x20, 0x25, 0x64, 0x0A, 0x00, 0x00, 0x00, 0x65, 0x6E, 0x00, 0x00, 0x6A, 0x61, 0x00, 0x00, 0x67, 0x72, 0x00, 0x00, 0x66, 0x72, 0x00, 0x00, 0x73, 0x70, 0x00, 0x00, 0x69, 0x74, 0x00, 0x00, 0x6A, 0x61, 0x2E, 0x67, 0x6D, 0x6F, 0x00, 0x00, 0x67, 0x61, 0x6D, 0x65, 0x00, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45C[4] __attribute__((aligned(4))) = "..\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_470[8] __attribute__((aligned(8))) = "ENGLISH\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_478[8] __attribute__((aligned(8))) = "GERMAN\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_480[8] __attribute__((aligned(8))) = "FRENCH\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_488[8] __attribute__((aligned(8))) = "SPANISH\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_490[8] __attribute__((aligned(8))) = "ITALIAN\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PalData_lbl_1_data_498 lbl_1_data_498 __attribute__((aligned(8))) = {
    {FZGX_BE32_WORD(0x4A415041), FZGX_BE32_WORD(0x4E455345), 0x00000000},
    {(u8 *)&lbl_1_data_470, (u8 *)&lbl_1_data_478, (u8 *)&lbl_1_data_480, (u8 *)&lbl_1_data_488, (u8 *)&lbl_1_data_490, (u8 *)&lbl_1_data_498},
    FZGX_BE32_WORD(0x25730000)
};
#pragma explicit_zero_data reset


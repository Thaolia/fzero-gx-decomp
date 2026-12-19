/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x13938..0x13AA8 of title, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"

typedef struct { u32 v0; u8 *p1; u32 v2[2]; u8 *p3; u32 v4; u8 *p5; u32 v6[2]; u8 *p7; u32 v8; u8 *p9; u32 v10[2]; u8 *p11; u32 v12; u8 *p13; u32 v14[2]; u8 *p15; } PalData_lbl_8_data_13938;
typedef struct { u32 v0; u8 *p1; u32 v2[2]; u8 *p3; u32 v4; u8 *p5; u32 v6[2]; u8 *p7; u32 v8; u8 *p9; u32 v10[2]; u8 *p11; u32 v12; u8 *p13; u32 v14[2]; u8 *p15; } PalData_lbl_8_data_13988;
typedef struct { u32 v0; u8 *p1; u32 v2[2]; u8 *p3; u32 v4; u8 *p5; u32 v6[2]; u8 *p7; u32 v8; u8 *p9; u32 v10[2]; u8 *p11; u32 v12; u8 *p13; u32 v14[2]; u8 *p15; } PalData_lbl_8_data_139D8;
typedef struct { u32 v0; u8 *p1; u32 v2[2]; u8 *p3; u32 v4; u8 *p5; u32 v6[2]; u8 *p7; u32 v8; u8 *p9; u32 v10[2]; u8 *p11; u32 v12; u8 *p13; u32 v14[2]; u8 *p15[7]; u32 v16[6]; } PalData_lbl_8_data_13A28;

extern char lbl_8_rodata_AB8[];
extern char lbl_8_rodata_AA8[];
extern char rgn_lbl_8_rodata_B08[];
extern char rgn_lbl_8_rodata_AF8[];
extern char lbl_8_rodata_B54[];
extern char lbl_8_rodata_B4C[];
extern char rgn_lbl_8_rodata_BA0[];
extern char rgn_lbl_8_rodata_B98[];
extern char rgn_lbl_8_rodata_BC8[];
extern char rgn_lbl_8_rodata_BBC[];
extern char lbl_8_rodata_C30[];
extern char rgn_lbl_8_rodata_C24[];
extern char lbl_8_rodata_C98[];
extern char lbl_8_rodata_C8C[];
extern char lbl_8_rodata_CE8[];
extern char lbl_8_rodata_CDC[];
extern char lbl_8_rodata_D10[];
extern char lbl_8_rodata_D04[];
extern char lbl_8_rodata_D64[];
extern char lbl_8_rodata_D58[];
extern char lbl_8_rodata_DB8[];
extern char lbl_8_rodata_DAC[];
extern char lbl_8_rodata_E08[];
extern char lbl_8_rodata_E00[];
extern char lbl_8_rodata_E30[];
extern char lbl_8_rodata_E24[];
extern char lbl_8_rodata_E84[];
extern char lbl_8_rodata_E78[];
extern char lbl_8_rodata_ED4[];
extern char lbl_8_rodata_ECC[];
extern char lbl_8_rodata_F20[];
extern char lbl_8_rodata_F18[];
extern char lbl_8_data_A1E8[];
extern PalData_lbl_8_data_13938 lbl_8_data_13938;
extern PalData_lbl_8_data_13988 lbl_8_data_13988;
extern PalData_lbl_8_data_139D8 lbl_8_data_139D8;
extern PalData_lbl_8_data_13A28 lbl_8_data_13A28;

#pragma explicit_zero_data on
__declspec(section ".data") PalData_lbl_8_data_13938 lbl_8_data_13938 __attribute__((aligned(8))) = {
    0x0000001F,
    (u8 *)&lbl_8_rodata_AB8,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_AA8,
    0x00000020,
    (u8 *)&rgn_lbl_8_rodata_B08,
    {0x00000000, 0x00000000},
    (u8 *)&rgn_lbl_8_rodata_AF8,
    0x00000020,
    (u8 *)&lbl_8_rodata_B54,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_B4C,
    0x0000000C,
    (u8 *)&rgn_lbl_8_rodata_BA0,
    {0x00000000, 0x00000000},
    (u8 *)&rgn_lbl_8_rodata_B98
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PalData_lbl_8_data_13988 lbl_8_data_13988 __attribute__((aligned(8))) = {
    0x0000002C,
    (u8 *)&rgn_lbl_8_rodata_BC8,
    {0x00000000, 0x00000000},
    (u8 *)&rgn_lbl_8_rodata_BBC,
    0x0000002C,
    (u8 *)&lbl_8_rodata_C30,
    {0x00000000, 0x00000000},
    (u8 *)&rgn_lbl_8_rodata_C24,
    0x00000020,
    (u8 *)&lbl_8_rodata_C98,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_C8C,
    0x0000000C,
    (u8 *)&lbl_8_rodata_CE8,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_CDC
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PalData_lbl_8_data_139D8 lbl_8_data_139D8 __attribute__((aligned(8))) = {
    0x00000023,
    (u8 *)&lbl_8_rodata_D10,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_D04,
    0x00000023,
    (u8 *)&lbl_8_rodata_D64,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_D58,
    0x00000022,
    (u8 *)&lbl_8_rodata_DB8,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_DAC,
    0x0000000C,
    (u8 *)&lbl_8_rodata_E08,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_E00
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PalData_lbl_8_data_13A28 lbl_8_data_13A28 __attribute__((aligned(8))) = {
    0x00000022,
    (u8 *)&lbl_8_rodata_E30,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_E24,
    0x00000022,
    (u8 *)&lbl_8_rodata_E84,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_E78,
    0x00000020,
    (u8 *)&lbl_8_rodata_ED4,
    {0x00000000, 0x00000000},
    (u8 *)&lbl_8_rodata_ECC,
    0x0000000C,
    (u8 *)&lbl_8_rodata_F20,
    {0x00000000, 0x00000000},
    {(u8 *)&lbl_8_rodata_F18, (u8 *)&lbl_8_data_A1E8 + 80, (u8 *)&lbl_8_data_13938, (u8 *)&lbl_8_data_13988, (u8 *)&lbl_8_data_139D8, (u8 *)&lbl_8_data_13A28, (u8 *)&lbl_8_data_A1E8},
    {0x00000004, 0x00000004, 0x00000004, 0x00000004, 0x00000004, 0x00000004}
};
#pragma explicit_zero_data reset


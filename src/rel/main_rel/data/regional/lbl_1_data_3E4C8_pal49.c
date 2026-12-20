/* PAL regional fragment (lot 49): USA .data 0x3E4C8..0x3E504 at PAL +0x8558, starts 8-aligned in PAL (USA 4 mod 8). */
#include "types.h"

#include "fzgx_endian.h"
#include "rel/main_rel/data/lbl_1_data_3E4C8.h"
#include "rel/main_rel/data/lbl_1_data_3E514.h"
/* from lbl_1_data_3E4C8.c */
extern char lbl_1_data_3E4F4[13];
extern char lbl_1_data_3E504[13];
extern u32 lbl_1_data_3E52C;
extern char lbl_1_data_3E4BC[];
extern u8 lbl_1_data_3E48C[];
extern u8 lbl_1_data_3E48C[];
extern u8 lbl_1_data_469E0[];
extern u8 lbl_1_data_469EC[];
extern u8 lbl_1_data_46A04[];
extern u8 lbl_1_data_46A10[];

#pragma explicit_zero_data on
__declspec(section ".data") Data_lbl_1_data_3E4C8 lbl_1_data_3E4C8 __attribute__((aligned(8))) = {
    /* Shift-JIS text read as a string */
    FZGX_BE32_WORD(0x8358835EU),
    FZGX_BE32_WORD(0x83628374U),
    FZGX_BE32_WORD(0x8353815BU),
    FZGX_BE32_WORD(0x83588367U),
    0x00000000U,
    (u8 *)&lbl_1_data_3E4BC,
    (u8 *)&lbl_1_data_469E0,
    (u8 *)&lbl_1_data_469EC,
    (u8 *)&lbl_1_data_46A04,
    (u8 *)&lbl_1_data_46A10,
    (u8 *)&lbl_1_data_3E4C8
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_3E4F4[13] __attribute__((aligned(4))) = "SELECT GHOST";
#pragma explicit_zero_data reset

/* pal2c:begin 46A5C-46AB0 */
extern char lbl_1_data_46A5C[16];
extern char lbl_1_data_46A6C[24];
extern char lbl_1_data_46A84[24];
extern char lbl_1_data_46A9C[20];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46A5C[16] __attribute__((aligned(4))) = "AUSWAHL GEIST\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46A6C[24] __attribute__((aligned(4))) = "SELECTION DU FANTOME\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46A84[24] __attribute__((aligned(4))) = "ELIGE UNA NAVE FANTASMA\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46A9C[20] __attribute__((aligned(4))) = "SELEZIONA FANTASMA\000\000";
#pragma explicit_zero_data reset
/* pal2c:end */

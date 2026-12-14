/* PAL regional fragment (lot 49): USA .data 0x3E490..0x3E4C8 at PAL +0x8518, starts 8-aligned in PAL (USA 4 mod 8). */
#include "types.h"

#include "fzgx_endian.h"
#include "rel/main_rel/data/lbl_1_data_3E490.h"
/* from lbl_1_data_3E490.c */
extern char lbl_1_data_3E4BC[12];
extern char lbl_1_data_3E478[];
extern u8 lbl_1_data_3E48C[];
extern u8 lbl_1_data_4695C[];
extern u8 lbl_1_data_46970[];
extern u8 lbl_1_data_46984[];
extern u8 lbl_1_data_46994[];

#pragma explicit_zero_data on
__declspec(section ".data") Data_lbl_1_data_3E490 lbl_1_data_3E490 __attribute__((aligned(8))) = {
    FZGX_BE32_WORD(0x8349838AU),
    FZGX_BE32_WORD(0x83578369U),
    FZGX_BE32_WORD(0x838B837DU),
    FZGX_BE32_WORD(0x83568393U),
    FZGX_BE32_WORD(0x00000000U),
    (u8 *)&lbl_1_data_3E478,
    (u8 *)&lbl_1_data_4695C,
    (u8 *)&lbl_1_data_46970,
    (u8 *)&lbl_1_data_46984,
    (u8 *)&lbl_1_data_46994,
    (u8 *)&lbl_1_data_3E490
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_3E4BC[12] __attribute__((aligned(4))) = "Staff Ghost";
#pragma explicit_zero_data reset

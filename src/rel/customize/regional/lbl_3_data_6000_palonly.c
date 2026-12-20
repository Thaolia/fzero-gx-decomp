/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x6000..0x6048 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char fn_3_19D14[];
extern char fn_3_19D88[];
extern char fn_3_19F40[];
extern char fn_3_19F9C[];
extern char fn_3_19FE0[];
extern char fn_3_19EB8[];
extern char fn_3_1A1B8[];
extern char fn_3_1A024[];
extern char fn_3_19EFC[];
extern char fn_3_19E40[];
extern char fn_3_19DC8[];
extern char fn_3_1A648[];
extern char fn_3_1A488[];
extern char fn_3_1A1D8[];
extern char fn_3_1A264[];
extern char fn_3_1A0F4[];
extern char fn_3_1A068[];
extern char fn_3_1A2EC[];
extern u8 *lbl_3_data_3738[18];

#pragma explicit_zero_data on
__declspec(section ".data") u8 *lbl_3_data_3738[18] __attribute__((aligned(8))) = {
    (u8 *)&fn_3_19D14, (u8 *)&fn_3_19D88, (u8 *)&fn_3_19F40, (u8 *)&fn_3_19F9C,
    (u8 *)&fn_3_19FE0, (u8 *)&fn_3_19EB8, (u8 *)&fn_3_1A1B8, (u8 *)&fn_3_1A024,
    (u8 *)&fn_3_19EFC, (u8 *)&fn_3_19E40, (u8 *)&fn_3_19DC8, (u8 *)&fn_3_1A648,
    (u8 *)&fn_3_1A488, (u8 *)&fn_3_1A1D8, (u8 *)&fn_3_1A264, (u8 *)&fn_3_1A0F4,
    (u8 *)&fn_3_1A068, (u8 *)&fn_3_1A2EC,
};
#pragma explicit_zero_data reset


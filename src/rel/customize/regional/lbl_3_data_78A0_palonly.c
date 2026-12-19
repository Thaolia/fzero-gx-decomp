/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x78A0..0x78A8 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_78A0[4];
extern char lbl_3_data_78A4[4];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_78A0[4] __attribute__((aligned(8))) = "V\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_78A4[4] __attribute__((aligned(4))) = "B\000\000\000";
#pragma explicit_zero_data reset


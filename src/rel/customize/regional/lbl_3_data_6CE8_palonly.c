/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x6CE8..0x6CF8 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_6CE8[8];
extern char lbl_3_data_6CF0[4];
extern char lbl_3_data_6CF4[4];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_6CE8[8] __attribute__((aligned(8))) = "NEIN\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_6CF0[4] __attribute__((aligned(8))) = "NON\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_6CF4[4] __attribute__((aligned(4))) = "NO\000\000";
#pragma explicit_zero_data reset


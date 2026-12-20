/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4008..0x4010 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_4008[8];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_4008[8] __attribute__((aligned(8))) = "NEIN\000\000\000\000";
#pragma explicit_zero_data reset


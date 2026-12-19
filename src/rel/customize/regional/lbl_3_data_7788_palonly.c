/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x7788..0x7798 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_7788[8];
extern char lbl_3_data_7790[8];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7788[8] __attribute__((aligned(8))) = "Cockpit\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7790[8] __attribute__((aligned(8))) = "Cabina\000\000";
#pragma explicit_zero_data reset


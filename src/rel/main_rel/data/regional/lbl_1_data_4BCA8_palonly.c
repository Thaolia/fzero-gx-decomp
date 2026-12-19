/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4BCA8..0x4BCE8 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4BCA8[16];
extern char lbl_1_data_4BCB8[16];
extern char lbl_1_data_4BCC8[16];
extern char lbl_1_data_4BCD8[16];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BCA8[16] __attribute__((aligned(8))) = "Freies Rennen\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BCB8[16] __attribute__((aligned(8))) = "Course libre\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BCC8[16] __attribute__((aligned(8))) = "carrera libre\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BCD8[16] __attribute__((aligned(8))) = "Corsa libera\000\000\000\000";
#pragma explicit_zero_data reset


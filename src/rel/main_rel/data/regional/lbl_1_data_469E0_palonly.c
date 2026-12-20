/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x469E0..0x46A20 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_469E0[12];
extern char lbl_1_data_469EC[24];
extern char lbl_1_data_46A04[12];
extern char lbl_1_data_46A10[16];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_469E0[12] __attribute__((aligned(8))) = "Top-Geist\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_469EC[24] __attribute__((aligned(4))) = "Fant\364me des Cr\351ateurs\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46A04[12] __attribute__((aligned(4))) = "Creadores\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46A10[16] __attribute__((aligned(8))) = "Staff Fantasma\000\000";
#pragma explicit_zero_data reset


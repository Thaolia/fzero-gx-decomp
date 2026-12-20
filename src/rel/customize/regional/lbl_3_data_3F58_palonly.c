/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x3F58..0x3FC8 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char rgn_lbl_3_data_3F58[24];
extern char lbl_3_data_3F70[32];
extern char lbl_3_data_3F90[32];
extern char lbl_3_data_3FB0[24];

#pragma explicit_zero_data on
__declspec(section ".data") char rgn_lbl_3_data_3F58[24] __attribute__((aligned(8))) = "Rainbow Phoenix Teile 2\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3F70[32] __attribute__((aligned(8))) = "El\351ments du Rainbow Phoenix 2\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3F90[32] __attribute__((aligned(8))) = "M\363dulos de la Rainbow Phoenix 2\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3FB0[24] __attribute__((aligned(8))) = "Rainbow Phoenix Pezzi 2\000";
#pragma explicit_zero_data reset


/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4BB70..0x4BBB0 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4BB70[16];
extern char lbl_1_data_4BB80[20];
extern char lbl_1_data_4BB94[16];
extern char lbl_1_data_4BBA4[12];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BB70[16] __attribute__((aligned(8))) = "Streckenkarte\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BB80[20] __attribute__((aligned(8))) = "Plan de la course\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BB94[16] __attribute__((aligned(4))) = "mapa circuito\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BBA4[12] __attribute__((aligned(4))) = "Mappa pista\000";
#pragma explicit_zero_data reset


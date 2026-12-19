/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x70E8..0x7128 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_70E8[24];
extern char lbl_3_data_7100[16];
extern char lbl_3_data_7110[16];
extern char lbl_3_data_7120[8];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_70E8[24] __attribute__((aligned(8))) = "Keine Daten vorhanden\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7100[16] __attribute__((aligned(8))) = "Aucune donn\351e\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7110[16] __attribute__((aligned(8))) = "No hay datos.\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7120[8] __attribute__((aligned(8))) = "Vuoto\000\000\000";
#pragma explicit_zero_data reset


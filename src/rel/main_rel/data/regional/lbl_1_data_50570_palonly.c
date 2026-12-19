/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x50570..0x50598 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_50570[12];
extern char lbl_1_data_5057C[12];
extern char lbl_1_data_50588[8];
extern char lbl_1_data_50590[8];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_50570[12] __attribute__((aligned(8))) = "Panzerung\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_5057C[12] __attribute__((aligned(4))) = "Carrosserie\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_50588[8] __attribute__((aligned(8))) = "Armaz\363n\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_50590[8] __attribute__((aligned(8))) = "Scocca\000\000";
#pragma explicit_zero_data reset


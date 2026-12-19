/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x505A8..0x505C0 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_505A8[8];
extern char lbl_1_data_505B0[8];
#ifdef __MWERKS__
extern u8 lbl_1_data_505B8[8];
#else
extern char lbl_1_data_505B8[10];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_505A8[8] __attribute__((aligned(8))) = "Cockpit\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_505B0[8] __attribute__((aligned(8))) = "Cabina\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_505B8[8] __attribute__((aligned(8))) = {0x41, 0x62, 0x69, 0x74, 0x61, 0x63, 0x6F, 0x6C};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (2 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_505B8[10] __attribute__((aligned(8))) = "Abitacolo\000";
#endif


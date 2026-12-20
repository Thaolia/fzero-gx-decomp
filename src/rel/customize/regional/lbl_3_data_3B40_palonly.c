/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x3B40..0x3B68 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_3B40[12];
extern char lbl_3_data_3B4C[12];
extern char lbl_3_data_3B58[12];
#ifdef __MWERKS__
extern u8 lbl_3_data_3B64[4];
#else
extern char lbl_3_data_3B64[7];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3B40[12] __attribute__((aligned(8))) = "Panzerung\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3B4C[12] __attribute__((aligned(4))) = "Carrosserie\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3B58[12] __attribute__((aligned(8))) = "Carrocer\355a\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_3B64[4] __attribute__((aligned(4))) = {0x53, 0x63, 0x6F, 0x63};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (3 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_3B64[7] __attribute__((aligned(4))) = "Scocca\000";
#endif


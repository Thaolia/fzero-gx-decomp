/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4BC08..0x4BC10 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4BC08[4];
#ifdef __MWERKS__
extern u8 lbl_1_data_4BC0C[4];
#else
extern char lbl_1_data_4BC0C[5];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BC08[4] __attribute__((aligned(8))) = "mit\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4BC0C[4] __attribute__((aligned(4))) = {0x41, 0x76, 0x65, 0x63};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (1 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4BC0C[5] __attribute__((aligned(4))) = "Avec\000";
#endif


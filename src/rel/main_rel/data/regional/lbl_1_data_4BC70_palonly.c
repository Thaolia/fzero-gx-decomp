/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4BC70..0x4BC90 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4BC70[12];
extern char lbl_1_data_4BC7C[12];
#ifdef __MWERKS__
extern u8 lbl_1_data_4BC88[8];
#else
extern char lbl_1_data_4BC88[12];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BC70[12] __attribute__((aligned(8))) = "Horizontale\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BC7C[12] __attribute__((aligned(4))) = "horizontal\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4BC88[8] __attribute__((aligned(8))) = {0x4F, 0x72, 0x69, 0x7A, 0x7A, 0x6F, 0x6E, 0x74};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (4 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4BC88[12] __attribute__((aligned(8))) = "Orizzontale\000";
#endif


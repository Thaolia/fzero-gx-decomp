/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x5680..0x5688 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


#ifdef __MWERKS__
extern u8 lbl_3_data_5680[8];
#else
extern char lbl_3_data_5680[12];
#endif

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_5680[8] __attribute__((aligned(8))) = {0x83, 0xA1, 0x83, 0xAF, 0x20, 0x83, 0x59, 0x81};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (4 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_5680[12] __attribute__((aligned(8))) = "\203\241\203\257 \203Y\201[\203\200\000";
#endif


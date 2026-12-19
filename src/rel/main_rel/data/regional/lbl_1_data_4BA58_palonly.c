/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4BA58..0x4BA90 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4BA58[12];
extern char lbl_1_data_4BA64[8];
extern char lbl_1_data_4BA6C[8];
extern char lbl_1_data_4BA74[8];
extern char lbl_1_data_4BA7C[16];
#ifdef __MWERKS__
extern u8 lbl_1_data_4BA8C[4];
#else
extern char lbl_1_data_4BA8C[7];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BA58[12] __attribute__((aligned(8))) = "Light Load\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BA64[8] __attribute__((aligned(4))) = "Leicht\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BA6C[8] __attribute__((aligned(4))) = "L\351ger\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BA74[8] __attribute__((aligned(4))) = "Ligera\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BA7C[16] __attribute__((aligned(4))) = "Carico leggero\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4BA8C[4] __attribute__((aligned(4))) = {0x8C, 0x79, 0x97, 0xCA};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (3 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4BA8C[7] __attribute__((aligned(4))) = "\214y\227\312\213\211\000";
#endif


/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x76D8..0x76F8 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern u8 lbl_3_data_76D8[8];
extern u8 lbl_3_data_76E0[12];
extern u8 lbl_3_data_76EC[12];

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_76D8[8] __attribute__((aligned(8))) = {0x54, 0x75, 0x72, 0x62, 0x6F, 0x0A, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_76E0[12] __attribute__((aligned(8))) = {0x42, 0x6F, 0x6F, 0x73, 0x74, 0x65, 0x72, 0x0A, 0x00, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_76EC[12] __attribute__((aligned(4))) = {0x50, 0x72, 0x6F, 0x70, 0x75, 0x6C, 0x73, 0x69, 0xF3, 0x6E, 0x0A, 0x00};
#pragma explicit_zero_data reset


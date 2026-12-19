/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x7608..0x7630 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern u8 lbl_3_data_7608[8];
extern u8 lbl_3_data_7610[12];
extern u8 lbl_3_data_761C[12];
extern u8 lbl_3_data_7628[8];

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_7608[8] __attribute__((aligned(8))) = {0x54, 0x65, 0x69, 0x6C, 0x65, 0x0A, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_7610[12] __attribute__((aligned(8))) = {0x45, 0x6C, 0xE9, 0x6D, 0x65, 0x6E, 0x74, 0x73, 0x0A, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_761C[12] __attribute__((aligned(4))) = {0x4D, 0xF3, 0x64, 0x75, 0x6C, 0x6F, 0x73, 0x0A, 0x00, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_7628[8] __attribute__((aligned(8))) = {0x50, 0x65, 0x7A, 0x7A, 0x69, 0x0A, 0x00, 0x00};
#pragma explicit_zero_data reset


/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x6FA0..0x6FE0 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_6FA0[16];
extern u8 lbl_3_data_6FB0[20];
extern u8 lbl_3_data_6FC4[16];
extern u8 lbl_3_data_6FD4[12];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_6FA0[16] __attribute__((aligned(8))) = "Farbe \344ndern\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_6FB0[20] __attribute__((aligned(8))) = {0x43, 0x68, 0x61, 0x6E, 0x67, 0x65, 0x72, 0x0A, 0x6C, 0x61, 0x20, 0x63, 0x6F, 0x75, 0x6C, 0x65, 0x75, 0x72, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_6FC4[16] __attribute__((aligned(4))) = {0x43, 0x61, 0x6D, 0x62, 0x69, 0x61, 0x72, 0x0A, 0x63, 0x6F, 0x6C, 0x6F, 0x72, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_6FD4[12] __attribute__((aligned(4))) = {0x43, 0x61, 0x6D, 0x62, 0x69, 0x61, 0x0A, 0x63, 0x6F, 0x6C, 0x6F, 0x72};
#pragma explicit_zero_data reset


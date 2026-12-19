/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x6F38..0x6F80 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_6F38[16];
extern u8 lbl_3_data_6F48[24];
extern u8 lbl_3_data_6F60[16];
extern char lbl_3_data_6F70[16];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_6F38[16] __attribute__((aligned(8))) = "Teile \344ndern\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_6F48[24] __attribute__((aligned(8))) = {0x43, 0x68, 0x61, 0x6E, 0x67, 0x65, 0x72, 0x20, 0x6C, 0x65, 0x73, 0x0A, 0xE9, 0x6C, 0xE9, 0x6D, 0x65, 0x6E, 0x74, 0x73, 0x00, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_6F60[16] __attribute__((aligned(8))) = {0x43, 0x61, 0x6D, 0x62, 0x69, 0x61, 0x72, 0x0A, 0x6D, 0xF3, 0x64, 0x75, 0x6C, 0x6F, 0x73, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_6F70[16] __attribute__((aligned(8))) = "Cambia pezzi\000\000\000\000";
#pragma explicit_zero_data reset


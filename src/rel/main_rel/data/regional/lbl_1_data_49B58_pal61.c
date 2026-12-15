/* PAL fragment (r810 round 6 lot 61): PAL retail bytes 53E08..53E10 of the main_rel .data, written as C data
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code. */
#include "types.h"


extern u8 lbl_1_data_49B58[8];

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_49B58[8] __attribute__((aligned(8))) = {0x44, 0x49, 0x52, 0x45, 0x43, 0x54, 0x4F, 0x52};
#pragma explicit_zero_data reset


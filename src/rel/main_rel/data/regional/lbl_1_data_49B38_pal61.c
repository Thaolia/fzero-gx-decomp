/* PAL fragment (r810 round 6 lot 61): PAL retail bytes 53DE8..53DF0 of the main_rel .data, written as C data
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code. */
#include "types.h"


extern u8 lbl_1_data_49B38[8];

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_49B38[8] __attribute__((aligned(8))) = {0x50, 0x52, 0x4F, 0x44, 0x55, 0x43, 0x45, 0x52};
#pragma explicit_zero_data reset


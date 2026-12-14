/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4A340[4] __attribute__((aligned(8))) = {0x6E, 0x61, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_413D0[16];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413D0[16] __attribute__((aligned(4))) = " \203S\201[\203X\203g\221I\221\360\000\000";
#pragma explicit_zero_data reset


extern char lbl_1_data_413E0[10];
extern char lbl_1_data_413EC[12];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413E0[10] __attribute__((aligned(4))) = " Pen size";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413EC[12] __attribute__((aligned(4))) = " \203y\203\223\203T\203C\203Y";
#pragma explicit_zero_data reset


extern char lbl_1_data_413F8[8];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413F8[8] __attribute__((aligned(4))) = " Rotate";
#pragma explicit_zero_data reset


/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4A4A0[4] __attribute__((aligned(8))) = {0x67, 0x65, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_41448[16];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41448[16] __attribute__((aligned(4))) = " \203K\203\214\201[\203W\203\215\201[\203h";
#pragma explicit_zero_data reset


extern char lbl_1_data_41458[13];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41458[13] __attribute__((aligned(4))) = " Select slot";
#pragma explicit_zero_data reset


extern char lbl_1_data_41468[16];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41468[16] __attribute__((aligned(4))) = " \203X\203\215\203b\203g\221I\221\360\000\000";
#pragma explicit_zero_data reset


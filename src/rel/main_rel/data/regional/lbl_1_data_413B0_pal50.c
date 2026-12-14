/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4A2D8[4] __attribute__((aligned(8))) = {0x61, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_413B0[16];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413B0[16] __attribute__((aligned(4))) = " \203S\201[\203X\203g\203\215\201[\203h";
#pragma explicit_zero_data reset


extern char lbl_1_data_413C0[14];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413C0[14] __attribute__((aligned(4))) = " Select Ghost";
#pragma explicit_zero_data reset


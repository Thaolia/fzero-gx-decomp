/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_505C0[4] __attribute__((aligned(8))) = {0x6F, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_46318[16];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46318[16] __attribute__((aligned(4))) = "\203R\203b\203N\203s\203b\203g\000\000\000";
#pragma explicit_zero_data reset


extern char lbl_1_data_46328[6];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46328[6] __attribute__((aligned(4))) = "Boost";
#pragma explicit_zero_data reset


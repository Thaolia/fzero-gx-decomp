/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4A508[4] __attribute__((aligned(8))) = {0x00, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_41478[11];
extern char lbl_1_data_41484[8];
extern char lbl_1_data_4148C[16];
extern char lbl_1_data_4149C[12];






#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41484[8] __attribute__((aligned(4))) = " \202\315\202\252\202\267";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4148C[16] __attribute__((aligned(4))) = " Difficulty\201F\000\000";
#pragma explicit_zero_data reset





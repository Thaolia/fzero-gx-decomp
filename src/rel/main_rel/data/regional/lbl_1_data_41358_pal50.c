/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4A1A8[4] __attribute__((aligned(8))) = {0x69, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_41358[12];
extern char lbl_1_data_41364[14];
extern char lbl_1_data_41374[8];
extern char lbl_1_data_4137C[9];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41358[12] __attribute__((aligned(4))) = " \203L\203\203\203\223\203Z\203\213";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41364[14] __attribute__((aligned(4))) = " Change Color";
#pragma explicit_zero_data reset








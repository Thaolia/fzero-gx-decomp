/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4BA90[4] __attribute__((aligned(8))) = {0x8B, 0x89, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_41E78[11];
extern char lbl_1_data_41E84[8];
extern char lbl_1_data_41E8C[16];
extern char lbl_1_data_41E9C[12];









#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41E8C[16] __attribute__((aligned(4))) = "Very Light Load";
#pragma explicit_zero_data reset





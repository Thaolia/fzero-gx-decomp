/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4A138[4] __attribute__((aligned(8))) = {0x81, 0x42, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_41340[7];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41340[7] __attribute__((aligned(4))) = " Enter";
#pragma explicit_zero_data reset


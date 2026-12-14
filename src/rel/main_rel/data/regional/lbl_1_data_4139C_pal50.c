/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4A280[4] __attribute__((aligned(8))) = {0x61, 0x20, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_41390[9];
extern char lbl_1_data_4139C[8];
extern char lbl_1_data_413A4[12];






#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4139C[8] __attribute__((aligned(4))) = " \217\301\202\267\000\000";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413A4[12] __attribute__((aligned(4))) = " Load Ghost";
#pragma explicit_zero_data reset


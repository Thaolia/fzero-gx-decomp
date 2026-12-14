/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4A5F8[4] __attribute__((aligned(8))) = {0x25, 0x73, 0x2E, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_414C0[24];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_414C0[24] __attribute__((aligned(4))) = "\216\237\202\314\203R\201[\203X\202\315%s\202\305\202\267\201B\000\000\000";
#pragma explicit_zero_data reset


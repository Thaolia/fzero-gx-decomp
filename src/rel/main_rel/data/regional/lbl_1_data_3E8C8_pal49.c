/* PAL regional fragment (lot 49): USA .data 0x3E8C8..0x3E8E0 at PAL +0x85A8, starts 8-aligned in PAL (USA 4 mod 8). */
#include "types.h"

/* from lbl_1_data_3E8A0.c */
extern char lbl_1_data_3E8A0[33];
extern char lbl_1_data_3E8C8[9];
extern char lbl_1_data_3E8D4[10];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_3E8C8[9] __attribute__((aligned(8))) = "replay.c";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_3E8D4[10] __attribute__((aligned(4))) = "%x %x %d\n";
#pragma explicit_zero_data reset

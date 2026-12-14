/* PAL regional fragment (lot 49): USA .data 0x3E478..0x3E48C at PAL +0x84D0, starts 8-aligned in PAL (USA 4 mod 8). */
#include "types.h"

/* from lbl_1_data_3E478.c */
extern char lbl_1_data_3E478[17];
extern u8 lbl_1_data_3E48C[4];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_3E478[17] __attribute__((aligned(8))) = "Original Machine";
#pragma explicit_zero_data reset

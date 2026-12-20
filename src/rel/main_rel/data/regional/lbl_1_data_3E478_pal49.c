/* PAL regional fragment (lot 49): USA .data 0x3E478..0x3E48C at PAL +0x84D0, starts 8-aligned in PAL (USA 4 mod 8). */
#include "types.h"

/* from lbl_1_data_3E478.c */
extern char lbl_1_data_3E478[17];
extern u8 lbl_1_data_3E48C[4];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_3E478[17] __attribute__((aligned(8))) = "Original Machine";
#pragma explicit_zero_data reset

/* pal2c:begin 4695C-469A8 */
extern char lbl_1_data_4695C[20];
extern char lbl_1_data_46970[20];
extern char lbl_1_data_46984[16];
extern char lbl_1_data_46994[20];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4695C[20] __attribute__((aligned(4))) = "Original Gleiter\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46970[20] __attribute__((aligned(8))) = "Machine originale\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46984[16] __attribute__((aligned(4))) = "Nave original\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46994[20] __attribute__((aligned(4))) = "Vettura Originale\000\000\000";
#pragma explicit_zero_data reset
/* pal2c:end */

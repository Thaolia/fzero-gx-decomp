/* Moved out of title.c (r730 recut): the first two objects of operation.c's .data (fn_8_663C reaches "operation.c" as 0x7E50 + 0xC84). */
#include "types.h"

extern u8 lbl_8_data_7E50[4];
extern char lbl_8_data_7E54[12];

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_8_data_7E50[4] __attribute__((aligned(8))) = {0x4E, 0x4F, 0x4E, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_8_data_7E54[12] __attribute__((aligned(4))) = "MASTER RECV";
#pragma explicit_zero_data reset

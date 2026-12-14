/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"

extern char lbl_1_data_2A20[25];
extern u8 lbl_1_data_2A40[12];
extern char lbl_1_data_2A4C[5];
extern char lbl_1_data_2A54[9];






#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_2A40[12] __attribute__((aligned(8))) = {
    0x4FU, 0x56U, 0x45U, 0x52U, 0x54U, 0x41U, 0x4BU, 0x45U, 0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_2A4C[5] __attribute__((aligned(4))) = "JUMP";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_2A54[9] __attribute__((aligned(4))) = "ENEMYHIT";
#pragma explicit_zero_data reset


/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x8110..0x8198 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_8118[16];
extern char lbl_3_data_8128[16];
extern char lbl_3_data_8138[16];
extern char lbl_3_data_8148[12];
extern char lbl_3_data_8154[20];
extern char lbl_3_data_8168[16];
extern char lbl_3_data_8178[16];
extern char lbl_3_data_8188[16];

#pragma explicit_zero_data on
__declspec(section ".data") u8 fzgx_gap_c8110[8] __attribute__((aligned(8))) = {0x7A, 0x20, 0x41, 0x2E, 0x00, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8118[16] __attribute__((aligned(8))) = "dans le Slot A.\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8128[16] __attribute__((aligned(8))) = "de la Ranura A.\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8138[16] __attribute__((aligned(8))) = "nello Slot A\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8148[12] __attribute__((aligned(8))) = "in Slot B.\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8154[20] __attribute__((aligned(4))) = "in Steckplatz B.\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8168[16] __attribute__((aligned(8))) = "dans le Slot B.\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8178[16] __attribute__((aligned(8))) = "de la Ranura B.\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8188[16] __attribute__((aligned(8))) = "nello Slot B\000\000\000\000";
#pragma explicit_zero_data reset


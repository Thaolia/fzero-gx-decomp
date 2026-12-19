/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"

extern char lbl_1_data_41E78[11];
extern char lbl_1_data_41E84[8];
extern char lbl_1_data_41E8C[16];
extern char lbl_1_data_41E9C[12];












#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41E9C[12] __attribute__((aligned(4))) = "\222\264\214y\227\312\213\211\000\000\000";
#pragma explicit_zero_data reset

/* pal2c:begin 4BAEC-4BB50 */
extern char fn_1_13FB24[];
extern u8 *jumptable_1_data_41EA8[8];
extern char lbl_1_data_4BB0C[12];
extern char lbl_1_data_4BB18[12];
extern char lbl_1_data_4BB24[12];
extern char lbl_1_data_4BB30[16];
#ifdef __MWERKS__
extern u8 lbl_1_data_4BB40[16];
#else
extern char lbl_1_data_4BB40[17];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") u8 *jumptable_1_data_41EA8[8] __attribute__((aligned(4))) = {
    (u8 *)&fn_1_13FB24 + 96, (u8 *)&fn_1_13FB24 + 60, (u8 *)&fn_1_13FB24 + 96, (u8 *)&fn_1_13FB24 + 44,
    (u8 *)&fn_1_13FB24 + 96, (u8 *)&fn_1_13FB24 + 68, (u8 *)&fn_1_13FB24 + 36, (u8 *)&fn_1_13FB24 + 52,
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BB0C[12] __attribute__((aligned(4))) = "Live Camera\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BB18[12] __attribute__((aligned(8))) = "Live-Kamera\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BB24[12] __attribute__((aligned(4))) = "En direct\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BB30[16] __attribute__((aligned(8))) = "retransmisi\363n\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4BB40[16] __attribute__((aligned(8))) = {0x56, 0x69, 0x73, 0x75, 0x61, 0x6C, 0x65, 0x20, 0x64, 0x61, 0x6C, 0x20, 0x76, 0x69, 0x76, 0x6F};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (1 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4BB40[17] __attribute__((aligned(8))) = "Visuale dal vivo\000";
#endif
/* pal2c:end */

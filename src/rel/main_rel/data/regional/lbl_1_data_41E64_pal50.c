/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"

extern char lbl_1_data_41E50[11];
extern char lbl_1_data_41E5C[8];
extern char lbl_1_data_41E64[12];









#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41E64[12] __attribute__((aligned(4))) = "Medium Load";
#pragma explicit_zero_data reset

/* pal2c:begin 4BA1C-4BA50 */
extern char lbl_1_data_4BA1C[16];
extern char lbl_1_data_4BA2C[12];
extern char lbl_1_data_4BA38[8];
extern char lbl_1_data_4BA40[16];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BA1C[16] __attribute__((aligned(4))) = "Mittelschwer\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BA2C[12] __attribute__((aligned(4))) = "Poids moyen\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BA38[8] __attribute__((aligned(8))) = "Normal\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BA40[16] __attribute__((aligned(8))) = "Carico medio\000\000\000\000";
#pragma explicit_zero_data reset
/* pal2c:end */

/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4BC38..0x4BC58 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4BC38[12];
extern char lbl_1_data_4BC44[12];
#ifdef __MWERKS__
extern u8 lbl_1_data_4BC50[8];
#else
extern char lbl_1_data_4BC50[9];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BC38[12] __attribute__((aligned(8))) = "Vertikal\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BC44[12] __attribute__((aligned(4))) = "Verticale\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4BC50[8] __attribute__((aligned(8))) = {0x76, 0x65, 0x72, 0x74, 0x69, 0x63, 0x61, 0x6C};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (1 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4BC50[9] __attribute__((aligned(8))) = "vertical\000";
#endif


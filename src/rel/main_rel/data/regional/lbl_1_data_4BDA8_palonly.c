/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4BDA8..0x4BDD0 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4BDA8[8];
extern char lbl_1_data_4BDB0[12];
extern char lbl_1_data_4BDBC[12];
#ifdef __MWERKS__
extern u8 lbl_1_data_4BDC8[8];
#else
extern char lbl_1_data_4BDC8[10];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BDA8[8] __attribute__((aligned(8))) = "Klasse\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BDB0[12] __attribute__((aligned(8))) = "CATEGORIE\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BDBC[12] __attribute__((aligned(4))) = "Categor\355a\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4BDC8[8] __attribute__((aligned(8))) = {0x43, 0x61, 0x74, 0x65, 0x67, 0x6F, 0x72, 0x69};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (2 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4BDC8[10] __attribute__((aligned(8))) = "Categoria\000";
#endif


/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x13AE8..0x13B68 of title, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_8_data_13AE8[24];
extern char lbl_8_data_13B00[28];
extern char lbl_8_data_13B1C[28];
extern char lbl_8_data_13B38[24];
extern char lbl_8_data_13B50[24];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_8_data_13AE8[24] __attribute__((aligned(8))) = "Please enter your name.\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_8_data_13B00[28] __attribute__((aligned(8))) = "Bitte gib deinen Namen ein.\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_8_data_13B1C[28] __attribute__((aligned(4))) = "Veuillez entrer votre nom.\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_8_data_13B38[24] __attribute__((aligned(8))) = "Introduce tu nombre.\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_8_data_13B50[24] __attribute__((aligned(8))) = "Inserisci il tuo nome.\000\000";
#pragma explicit_zero_data reset


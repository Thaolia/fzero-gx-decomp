/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4AF50..0x4B080 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4AF50[92];
extern char lbl_1_data_4AFAC[84];
extern char lbl_1_data_4B000[72];
extern char lbl_1_data_4B048[56];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4AF50[92] __attribute__((aligned(8))) = "Weiche den Felsen, die auf die Fahrbahn rollen, aus! Setze deinen Turbo wohl\374berlegt ein!\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4AFAC[84] __attribute__((aligned(4))) = "Evitez les rochers qui tombent devant vous! Utilisez judicieusement vos boosters!\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B000[72] __attribute__((aligned(8))) = "\241Esquiva las rocas que caer\341n en tu camino! \241Aprovecha bien el turbo!\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B048[56] __attribute__((aligned(8))) = "Evita i massi che cadono! Usa il turbo con saggezza!\000\000\000\000";
#pragma explicit_zero_data reset


/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4B410[4] __attribute__((aligned(8))) = {0x21, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_41B90[12];
extern char lbl_1_data_41B9C[8];
extern char lbl_1_data_41BA4[16];
extern char lbl_1_data_41BB4[12];
extern char lbl_1_data_41BC0[53];
extern char lbl_1_data_41BF8[66];
extern char lbl_1_data_41C3C[45];
extern char lbl_1_data_41C6C[56];
extern char lbl_1_data_41CA4[66];
extern char lbl_1_data_41CE8[62];
extern char lbl_1_data_41D28[66];
extern char lbl_1_data_41D6C[56];
extern char lbl_1_data_41DA4[61];
extern char lbl_1_data_41DE4[3];
extern f32 lbl_1_data_41DE8;
extern char lbl_1_data_41DEC[4];






























#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41CE8[62] __attribute__((aligned(4))) = "If you use the Drift Turn effectively, your speed won't drop!";
#pragma explicit_zero_data reset

/* pal2c:begin 4B454-4B580 */
extern char lbl_1_data_4B454[84];
extern char lbl_1_data_4B4A8[68];
extern char lbl_1_data_4B4EC[76];
#ifdef __MWERKS__
extern u8 lbl_1_data_4B538[72];
#else
extern char lbl_1_data_4B538[75];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B454[84] __attribute__((aligned(4))) = "Wenn du geschickt durch die Kurven driftest, verlierst du keine Geschwindigkeit!\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B4A8[68] __attribute__((aligned(8))) = "Utilisez correctement votre d\351rive pour ne pas perdre de vitesse!\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B4EC[76] __attribute__((aligned(4))) = "\241Aprende a hacer giros con derrape para no perder velocidad en las curvas!\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4B538[72] __attribute__((aligned(8))) = {0x55, 0x74, 0x69, 0x6C, 0x69, 0x7A, 0x7A, 0x61, 0x6E, 0x64, 0x6F, 0x20, 0x63, 0x6F, 0x6E, 0x20, 0x65, 0x66, 0x66, 0x69, 0x63, 0x61, 0x63, 0x69, 0x61, 0x20, 0x6C, 0x61, 0x20, 0x53, 0x63, 0x69, 0x76, 0x6F, 0x6C, 0x61, 0x74, 0x61, 0x20, 0x64, 0x65, 0x63, 0x69, 0x73, 0x61, 0x2C, 0x20, 0x6C, 0x61, 0x20, 0x74, 0x75, 0x61, 0x20, 0x76, 0x65, 0x6C, 0x6F, 0x63, 0x69, 0x74, 0xE0, 0x20, 0x6E, 0x6F, 0x6E, 0x20, 0x63, 0x61, 0x6C, 0x65, 0x72};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (3 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4B538[75] __attribute__((aligned(8))) = "Utilizzando con efficacia la Scivolata decisa, la tua velocit\340 non caler\340!\000";
#endif
/* pal2c:end */

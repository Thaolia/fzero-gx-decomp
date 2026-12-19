/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"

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
__declspec(section ".data") char lbl_1_data_41CA4[66] __attribute__((aligned(4))) = "Get the energy tanks along the course to slightly restore energy!";
#pragma explicit_zero_data reset

/* pal2c:begin 4B314-4B410 */
extern char lbl_1_data_4B314[76];
extern char lbl_1_data_4B360[52];
extern char lbl_1_data_4B394[60];
#ifdef __MWERKS__
extern u8 lbl_1_data_4B3D0[64];
#else
extern char lbl_1_data_4B3D0[66];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B314[76] __attribute__((aligned(4))) = "Sammle die Energietanks auf der Strecke ein, um Energie zu regenerieren!\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B360[52] __attribute__((aligned(8))) = "Ramassez les capsules pour r\351cup\351rer de l'\351nergie!\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B394[60] __attribute__((aligned(4))) = "\241Recoge los tanques del circuito para recuperar energ\355a!\000\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4B3D0[64] __attribute__((aligned(8))) = {0x52, 0x65, 0x63, 0x75, 0x70, 0x65, 0x72, 0x61, 0x20, 0x69, 0x20, 0x53, 0x65, 0x72, 0x62, 0x61, 0x74, 0x6F, 0x69, 0x20, 0x64, 0x27, 0x65, 0x6E, 0x65, 0x72, 0x67, 0x69, 0x61, 0x20, 0x73, 0x75, 0x6C, 0x20, 0x74, 0x72, 0x61, 0x63, 0x63, 0x69, 0x61, 0x74, 0x6F, 0x20, 0x70, 0x65, 0x72, 0x20, 0x6F, 0x74, 0x74, 0x65, 0x6E, 0x65, 0x72, 0x65, 0x20, 0x65, 0x6E, 0x65, 0x72, 0x67, 0x69, 0x61};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (2 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4B3D0[66] __attribute__((aligned(8))) = "Recupera i Serbatoi d'energia sul tracciato per ottenere energia!\000";
#endif
/* pal2c:end */

/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4B6A0[4] __attribute__((aligned(8))) = {0x21, 0x00, 0x00, 0x00};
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
__declspec(section ".data") char lbl_1_data_41D6C[56] __attribute__((aligned(4))) = "Avoid Deathborn's attacks while dodging the land mines!";
#pragma explicit_zero_data reset

/* pal2c:begin 4B6DC-4B7C0 */
extern char lbl_1_data_4B6DC[52];
extern char lbl_1_data_4B710[68];
extern char lbl_1_data_4B754[56];
#ifdef __MWERKS__
extern u8 lbl_1_data_4B78C[52];
#else
extern char lbl_1_data_4B78C[55];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B6DC[52] __attribute__((aligned(4))) = "Weiche Deathborns Attacken und den Bodenminen aus!\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B710[68] __attribute__((aligned(8))) = "Evitez les attaques de Deathborn tout en slalomant entre les mines!\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B754[56] __attribute__((aligned(4))) = "\241Evita los ataques de Deathborn y esquiva las minas!\000\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4B78C[52] __attribute__((aligned(4))) = {0x45, 0x76, 0x69, 0x74, 0x61, 0x20, 0x67, 0x6C, 0x69, 0x20, 0x61, 0x74, 0x74, 0x61, 0x63, 0x63, 0x68, 0x69, 0x20, 0x64, 0x69, 0x20, 0x44, 0x65, 0x61, 0x74, 0x68, 0x62, 0x6F, 0x72, 0x6E, 0x20, 0x6D, 0x65, 0x6E, 0x74, 0x72, 0x65, 0x20, 0x73, 0x63, 0x68, 0x69, 0x76, 0x69, 0x20, 0x6C, 0x65, 0x20, 0x6D, 0x69, 0x6E};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (3 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4B78C[55] __attribute__((aligned(4))) = "Evita gli attacchi di Deathborn mentre schivi le mine!\000";
#endif
/* pal2c:end */

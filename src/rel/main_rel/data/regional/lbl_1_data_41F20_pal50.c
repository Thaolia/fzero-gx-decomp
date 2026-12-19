/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4BC10[4] __attribute__((aligned(8))) = {0x00, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_41EC8[12];
extern char lbl_1_data_41ED4[16];
extern char lbl_1_data_41EE4[11];
extern char lbl_1_data_41EF0[16];
extern char lbl_1_data_41F00[3];
extern char lbl_1_data_41F04[8];
extern char lbl_1_data_41F0C[4];
extern char lbl_1_data_41F10[8];
extern char lbl_1_data_41F18[5];
extern char lbl_1_data_41F20[8];
extern char lbl_1_data_41F28[9];
extern char lbl_1_data_41F34[8];
extern char lbl_1_data_41F3C[11];
extern char lbl_1_data_41F48[8];
extern char lbl_1_data_41F50[9];
extern char lbl_1_data_41F5C[12];
extern char lbl_1_data_41F68[7];
extern char lbl_1_data_41F70[8];
extern char lbl_1_data_41F78[9];
extern char lbl_1_data_41F84[20];
extern char lbl_1_data_41F98[8];
extern char lbl_1_data_41FA0[8];
extern char lbl_1_data_41FA8[4];
extern char lbl_1_data_41FAC[6];
extern char lbl_1_data_41FB4[8];
extern char lbl_1_data_41FBC[15];
extern char lbl_1_data_41FCC[12];
extern char lbl_1_data_41FD8[13];
extern char lbl_1_data_41FE8[12];
extern char lbl_1_data_41FF4[3];
extern char lbl_1_data_41FF8[7];
extern char lbl_1_data_42000[11];
extern char lbl_1_data_4200C[11];
extern char lbl_1_data_42018[11];
extern char lbl_1_data_42024[11];
extern char lbl_1_data_42030[12];
extern char lbl_1_data_4203C[9];
extern char lbl_1_data_42048[13];
extern char lbl_1_data_42058[13];
extern char lbl_1_data_42068[13];
extern char lbl_1_data_42078[13];
extern char lbl_1_data_42088[16];
extern char lbl_1_data_42098[7];
extern char lbl_1_data_420A0[11];
extern char lbl_1_data_420AC[11];
extern char lbl_1_data_420B8[11];
extern char lbl_1_data_420C4[11];
extern char lbl_1_data_420D0[16];
extern char lbl_1_data_420E0[7];
extern char lbl_1_data_420E8[11];
extern char lbl_1_data_420F4[11];
extern char lbl_1_data_42100[11];
extern char lbl_1_data_4210C[11];






























#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41F20[8] __attribute__((aligned(4))) = "Without";
#pragma explicit_zero_data reset

/* pal2c:begin 4BC1C-4BC28 */
extern char lbl_1_data_4BC1C[8];
#ifdef __MWERKS__
extern u8 lbl_1_data_4BC24[4];
#else
extern char lbl_1_data_4BC24[5];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4BC1C[8] __attribute__((aligned(4))) = "ohne\000\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4BC24[4] __attribute__((aligned(4))) = {0x53, 0x61, 0x6E, 0x73};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (1 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4BC24[5] __attribute__((aligned(4))) = "Sans\000";
#endif
/* pal2c:end */

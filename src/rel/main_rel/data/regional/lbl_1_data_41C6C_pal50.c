/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4B198[4] __attribute__((aligned(8))) = {0x21, 0x00, 0x00, 0x00};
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
__declspec(section ".data") char lbl_1_data_41C6C[56] __attribute__((aligned(4))) = "Restore your energy by making the rival machines crash!";
#pragma explicit_zero_data reset

/* pal2c:begin 4B1D4-4B2D0 */
extern char lbl_1_data_4B1D4[84];
extern char lbl_1_data_4B228[64];
extern char lbl_1_data_4B268[52];
extern char lbl_1_data_4B29C[52];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B1D4[84] __attribute__((aligned(4))) = "Regeneriere Energie, indem du die gegnerischen Gleiter von der Strecke bef\366rderst!\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B228[64] __attribute__((aligned(8))) = "R\351cup\351rez votre \351nergie en d\351truisant les v\351hicules adverses!\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B268[52] __attribute__((aligned(8))) = "\241Destruye las naves rivales para recuperar energ\355a!\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B29C[52] __attribute__((aligned(4))) = "Recupera energia distruggendo le vetture rivali.\000\000\000\000";
#pragma explicit_zero_data reset
/* pal2c:end */

/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0xBD8..0xF30 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { f32 m0[8]; f64 m1; u8 *m2[52]; f32 m3[4]; } PalRo_lbl_1_rodata_C08;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_C08_size[(sizeof(PalRo_lbl_1_rodata_C08) == 264) ? 1 : -1];
#endif
typedef struct { u8 m0[4]; u32 m1[5]; u8 m2[12]; u32 m3[2]; } PalRo_lbl_1_rodata_D1C;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_D1C_size[(sizeof(PalRo_lbl_1_rodata_D1C) == 44) ? 1 : -1];
#endif
typedef struct { f32 m0; u8 m1[8]; f32 m2[5]; } PalRo_lbl_1_rodata_D48;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_D48_size[(sizeof(PalRo_lbl_1_rodata_D48) == 32) ? 1 : -1];
#endif
typedef struct { u8 m0[20]; u8 *m1[2]; u8 m2[4]; u32 m3[16]; u8 m4[28]; u32 m5[3]; f64 m6; } PalRo_lbl_1_rodata_D68;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_D68_size[(sizeof(PalRo_lbl_1_rodata_D68) == 144) ? 1 : -1];
#endif
typedef struct { u32 m0[2]; u8 m1[8]; } PalRo_lbl_1_rodata_DF8;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_DF8_size[(sizeof(PalRo_lbl_1_rodata_DF8) == 16) ? 1 : -1];
#endif
typedef struct { f32 m0[9]; u32 m1; u8 m2[4]; f32 m3[2]; } PalRo_lbl_1_rodata_E08;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_E08_size[(sizeof(PalRo_lbl_1_rodata_E08) == 52) ? 1 : -1];
#endif
typedef struct { u32 m0[3]; u8 m1[8]; } PalRo_lbl_1_rodata_E40;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_E40_size[(sizeof(PalRo_lbl_1_rodata_E40) == 20) ? 1 : -1];
#endif
typedef struct { u32 m0[3]; u8 m1[8]; u32 m2[5]; } PalRo_lbl_1_rodata_E88;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_E88_size[(sizeof(PalRo_lbl_1_rodata_E88) == 40) ? 1 : -1];
#endif
typedef struct { u8 m0[72]; u8 *m1[2]; u32 m2[3]; u8 m3[8]; u32 m4[2]; u8 m5[4]; u32 m6[3]; } PalRo_lbl_1_rodata_EB4;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_EB4_size[(sizeof(PalRo_lbl_1_rodata_EB4) == 124) ? 1 : -1];
#endif

extern char lbl_1_data_61F4[];
extern char lbl_1_data_622C[];
extern char lbl_1_data_6260[];
extern char lbl_1_data_629C[];
extern char lbl_1_data_62E0[];
extern char lbl_1_data_631C[];
extern char lbl_1_data_6354[];
extern char lbl_1_data_6390[];
extern char lbl_1_data_63D4[];
extern char lbl_1_data_6418[];
extern char lbl_1_data_6454[];
extern char lbl_1_data_6490[];
extern char lbl_1_data_64D0[];
extern char lbl_1_data_6510[];
extern char lbl_1_data_6550[];
extern char lbl_1_data_6590[];
extern char lbl_1_data_65CC[];
extern char lbl_1_data_6604[];
extern char lbl_1_data_6644[];
extern char lbl_1_data_6680[];
extern char lbl_1_data_66B8[];
extern char lbl_1_data_66F8[];
extern char lbl_1_data_673C[];
extern char lbl_1_data_6778[];
extern char lbl_1_data_67B4[];
extern char rgn_lbl_1_data_67F0[];
extern char lbl_1_data_681C[];
extern char lbl_1_data_6848[];
extern char lbl_1_data_6878[];
extern char lbl_1_data_68B0[];
extern char lbl_1_data_68E0[];
extern char lbl_1_data_6914[];
extern char lbl_1_data_6948[];
extern char lbl_1_data_6984[];
extern char lbl_1_data_69C0[];
extern char lbl_1_data_6A00[];
extern char lbl_1_data_6A38[];
extern char lbl_1_data_6A70[];
extern char lbl_1_data_6AA8[];
extern char lbl_1_data_6AE4[];
extern char lbl_1_data_6B1C[];
extern char lbl_1_data_6B5C[];
extern char lbl_1_data_6BA0[];
extern char lbl_1_data_6BDC[];
extern char lbl_1_data_6C1C[];
extern char lbl_1_data_6C64[];
extern char rgn_lbl_1_data_6CA0[];
extern char lbl_1_data_6CE8[];
extern char lbl_1_data_6D2C[];
extern char lbl_1_data_6D68[];
extern char lbl_1_data_6DA8[];
extern char lbl_1_data_6DB4[];
extern char lbl_1_data_6EAC[];
extern char lbl_1_data_6EB0[];
extern const u8 lbl_1_rodata_BD8[4];
extern const f32 lbl_1_rodata_BDC[2];
extern const f32 lbl_1_rodata_BE4[9];
extern const PalRo_lbl_1_rodata_C08 lbl_1_rodata_C08;
extern const f64 lbl_1_rodata_D10;
extern const u32 lbl_1_rodata_D18;
extern const PalRo_lbl_1_rodata_D1C lbl_1_rodata_D1C;
extern const PalRo_lbl_1_rodata_D48 lbl_1_rodata_D48;
extern const PalRo_lbl_1_rodata_D68 lbl_1_rodata_D68;
extern const PalRo_lbl_1_rodata_DF8 lbl_1_rodata_DF8;
extern const PalRo_lbl_1_rodata_E08 lbl_1_rodata_E08;
extern const u32 lbl_1_rodata_E3C;
extern const PalRo_lbl_1_rodata_E40 lbl_1_rodata_E40;
extern const u32 lbl_1_rodata_E54[14];
extern const PalRo_lbl_1_rodata_E88 lbl_1_rodata_E88;
extern const PalRo_lbl_1_rodata_EB4 lbl_1_rodata_EB4;

#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 lbl_1_rodata_BD8[4] __attribute__((aligned(8))) = {0xFF, 0xFF, 0xFF, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_BDC[2] __attribute__((aligned(4))) = {
    0.0f, 15.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_BE4[9] __attribute__((aligned(4))) = {
    1.0f, 10.0f, 1.25f, 0.100000001f,
    0.899999976f, 0.000600000028f, 0.400000006f, 0.75f,
    70.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_C08 lbl_1_rodata_C08 __attribute__((aligned(8))) = {
    {0.5f, 36.0f, 16.0f, 45.0f, 0.00079999998f, 18.0f, 50.0f, 0.0f},
    4503599627370496.0,
    {(u8 *)&lbl_1_data_61F4, (u8 *)&lbl_1_data_622C, (u8 *)&lbl_1_data_6260, (u8 *)&lbl_1_data_629C, (u8 *)&lbl_1_data_62E0, (u8 *)&lbl_1_data_631C, (u8 *)&lbl_1_data_6354, (u8 *)&lbl_1_data_6390, (u8 *)&lbl_1_data_63D4, (u8 *)&lbl_1_data_6418, (u8 *)&lbl_1_data_6454, (u8 *)&lbl_1_data_6490, (u8 *)&lbl_1_data_64D0, (u8 *)&lbl_1_data_6510, (u8 *)&lbl_1_data_6550, (u8 *)&lbl_1_data_6590, (u8 *)&lbl_1_data_65CC, (u8 *)&lbl_1_data_6604, (u8 *)&lbl_1_data_6644, (u8 *)&lbl_1_data_6680, (u8 *)&lbl_1_data_66B8, (u8 *)&lbl_1_data_66F8, (u8 *)&lbl_1_data_673C, (u8 *)&lbl_1_data_6778, (u8 *)&lbl_1_data_67B4, (u8 *)&rgn_lbl_1_data_67F0, (u8 *)&lbl_1_data_681C, (u8 *)&lbl_1_data_6848, (u8 *)&lbl_1_data_6878, (u8 *)&lbl_1_data_68B0, (u8 *)&lbl_1_data_68E0, (u8 *)&lbl_1_data_6914, (u8 *)&lbl_1_data_6948, (u8 *)&lbl_1_data_6984, (u8 *)&lbl_1_data_69C0, (u8 *)&lbl_1_data_6A00, (u8 *)&lbl_1_data_6A38, (u8 *)&lbl_1_data_6A70, (u8 *)&lbl_1_data_6AA8, (u8 *)&lbl_1_data_6AE4, (u8 *)&lbl_1_data_6B1C, (u8 *)&lbl_1_data_6B5C, (u8 *)&lbl_1_data_6BA0, (u8 *)&lbl_1_data_6BDC, (u8 *)&lbl_1_data_6C1C, (u8 *)&lbl_1_data_6C64, (u8 *)&rgn_lbl_1_data_6CA0, (u8 *)&lbl_1_data_6CE8, (u8 *)&lbl_1_data_6D2C, (u8 *)&lbl_1_data_6D68, (u8 *)&lbl_1_data_6DA8, (u8 *)&lbl_1_data_6DB4},
    {0.800000012f, 80.0f, 60.0f, 0.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_D10 __attribute__((aligned(8))) = 4503601774854144.0;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_1_rodata_D18 __attribute__((aligned(8))) = 0x00000000U;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_D1C lbl_1_rodata_D1C __attribute__((aligned(4))) = {
    {0xFF, 0xFF, 0xFF, 0x00},
    {0x43EB0000U, 0x3D800000U, 0x41600000U, 0x42FE0000U, 0x3E800000U},
    {0x03, 0xE8, 0xFE, 0xD4, 0xFE, 0x70, 0xFE, 0x0C, 0xFE, 0x0C, 0xFE, 0x0C},
    {0x461C4000U, 0x466A6000U}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_D48 lbl_1_rodata_D48 __attribute__((aligned(8))) = {
    9999.0f,
    {0xFF, 0xFF, 0xFF, 0x00, 0x80, 0x80, 0x80, 0x00},
    {320.0f, 240.0f, 280.0f, 200.0f, 30.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_D68 lbl_1_rodata_D68 __attribute__((aligned(8))) = {
    {0x80, 0x80, 0x80, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x80, 0x80, 0x80, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00},
    {(u8 *)&lbl_1_data_6EAC, (u8 *)&lbl_1_data_6EB0},
    {0xFF, 0xFF, 0xFF, 0x00},
    {0x3D4CCCCDU, 0x3E19999AU, 0x3DA3D70AU, 0x40000000U, 0x40800000U, 0x437F0000U, 0x3F8CCCCDU, 0x42180000U, 0x41A00000U, 0x43340000U, 0x40400000U, 0x3951B717U, 0x42C80000U, 0x42960000U, 0x39D1B717U, 0x43160000U},
    {0xFF, 0xF2, 0x00, 0xFF, 0xFF, 0xF2, 0x00, 0xFF, 0x80, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xF2, 0x00, 0xFF, 0xFF, 0xF2, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x96},
    {0x3C23D70AU, 0x447A0000U, 0x00000000U},
    20.0
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_DF8 lbl_1_rodata_DF8 __attribute__((aligned(8))) = {
    {0x80000000U, 0x40000000U},
    {0x20, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_E08 lbl_1_rodata_E08 __attribute__((aligned(8))) = {
    {620.0f, 140.0f, 3000.0f, 0.00033333333f, 0.300000012f, 0.699999988f, 0.200000003f, 0.600000024f, 450.0f},
    0x00000001U,
    {0x00, 0x02, 0x00, 0x03},
    {1100.0f, 1900.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_1_rodata_E3C __attribute__((aligned(4))) = 0x00000000U;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_E40 lbl_1_rodata_E40 __attribute__((aligned(8))) = {
    {0x40000000U, 0x40000000U, 0x40000000U},
    {0x20, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_1_rodata_E54[14] __attribute__((aligned(4))) = {
    0x00000000U, 0x00000000U, 0x50000000U, 0x44160000U,
    0xC2700000U, 0xBF800000U, 0x420C0000U, 0xC1300000U,
    0x40600000U, 0xC1200000U, 0x44200000U, 0x43F00000U,
    0x40D00000U, 0x42200000U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_E88 lbl_1_rodata_E88 __attribute__((aligned(4))) = {
    {0x40000000U, 0x40000000U, 0x40000000U},
    {0x20, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00},
    {0x3FE00000U, 0x00000000U, 0x49742400U, 0xBDCCCCCDU, 0xC0000000U}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_EB4 lbl_1_rodata_EB4 __attribute__((aligned(4))) = {
    {0x00, 0xB5, 0x00, 0xB6, 0x00, 0xAD, 0x00, 0xB3, 0x00, 0xB8, 0x00, 0xB2, 0x00, 0xB1, 0x00, 0xAE, 0x00, 0xB4, 0x00, 0xB9, 0x00, 0xB0, 0x00, 0xAF, 0x00, 0xB7, 0xFF, 0xFF, 0xFF, 0xF2, 0x00, 0xFF, 0xFF, 0xF2, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xFF, 0xFF, 0x00},
    {(u8 *)&lbl_1_data_6EAC, (u8 *)&lbl_1_data_6EB0},
    {0x3A83126FU, 0x43B40000U, 0x42B40000U},
    {0xFF, 0xFF, 0xFF, 0x96, 0xFF, 0xFF, 0xFF, 0x00},
    {0x3F6B851FU, 0x00000000U},
    {0x02, 0x80, 0x01, 0xE0},
    {0x00000000U, 0x00000001U, 0x43C80000U}
};
#pragma explicit_zero_data reset

/* pal2c:host-text begin */
#ifndef __MWERKS__
/* PAL text (retail bytes) that no PAL source defines for the host and the pointer tables above name: host only, MWCC links the retail object. */
char lbl_1_data_61F4[55] __attribute__((aligned(4))) = "/bc7fffff/Prologue/bcffffff/   Black Shadow's Disgrace\000";
char lbl_1_data_622C[51] __attribute__((aligned(4))) = "/bc7fffff/Prolog/bcffffff/   Black Shadows Schande\000";
char lbl_1_data_6260[60] __attribute__((aligned(8))) = "/bc7fffff/Prologue/bcffffff/   La disgr\342ce de Black Shadow\000\000";
char lbl_1_data_629C[68] __attribute__((aligned(4))) = "/bc7fffff/Pr\363logo/bcffffff/   La ca\355da en desgracia de Black Shadow\000";
char lbl_1_data_62E0[58] __attribute__((aligned(8))) = "/bc7fffff/Prologo/bcffffff/   La vergogna di Black Shadow\000";
char lbl_1_data_631C[54] __attribute__((aligned(4))) = "/bc7fffff/Chapter 1/bcffffff/   Captain Falcon Trains\000";
char lbl_1_data_6354[57] __attribute__((aligned(4))) = "/bc7fffff/Kapitel 1/bcffffff/   Captain Falcons Training\000";
char lbl_1_data_6390[68] __attribute__((aligned(8))) = "/bc7fffff/Chapitre 1/bcffffff/   L'entra\356nement de Captain Falcon\000\000\000";
char lbl_1_data_63D4[68] __attribute__((aligned(4))) = "/bc7fffff/Cap\355tulo 1/bcffffff/   El entrenamiento de Captain Falcon\000";
char lbl_1_data_6418[58] __attribute__((aligned(8))) = "/bc7fffff/Capitolo 1/bcffffff/   Captain Falcon si allena\000";
char lbl_1_data_6454[60] __attribute__((aligned(4))) = "/bc7fffff/Chapter 2/bcffffff/   Goroh: The Vengeful Samurai\000";
char lbl_1_data_6490[64] __attribute__((aligned(8))) = "/bc7fffff/Kapitel 2/bcffffff/   Goroh: Der rachs\374chtige Samurai\000";
char lbl_1_data_64D0[64] __attribute__((aligned(8))) = "/bc7fffff/Chapitre 2/bcffffff/   Goroh: le samoura\357 vindicatif\000\000";
char lbl_1_data_6510[64] __attribute__((aligned(8))) = "/bc7fffff/Cap\355tulo 2/bcffffff/   Goroh: el samurai rencoroso\000\000\000\000";
char lbl_1_data_6550[63] __attribute__((aligned(8))) = "/bc7fffff/Capitolo 2/bcffffff/   Goroh: il Samurai Vendicativo\000";
char lbl_1_data_6590[57] __attribute__((aligned(8))) = "/bc7fffff/Chapter 3/bcffffff/   High Stakes in Mute City\000";
char lbl_1_data_65CC[56] __attribute__((aligned(4))) = "/bc7fffff/Kapitel 3/bcffffff/   Hohe Ziele in Mute City\000";
char lbl_1_data_6604[64] __attribute__((aligned(4))) = "/bc7fffff/Chapitre 3/bcffffff/   Rien ne va plus \340 Mute City\000\000\000\000";
char lbl_1_data_6644[60] __attribute__((aligned(4))) = "/bc7fffff/Cap\355tulo 3/bcffffff/   Doble o nada en Mute City\000\000";
char lbl_1_data_6680[56] __attribute__((aligned(8))) = "/bc7fffff/Capitolo 3/bcffffff/   Posta alta a Mute City\000";
char lbl_1_data_66B8[62] __attribute__((aligned(8))) = "/bc7fffff/Chapter 4/bcffffff/   Challenge of the Bloody Chain\000";
char lbl_1_data_66F8[65] __attribute__((aligned(8))) = "/bc7fffff/Kapitel 4/bcffffff/   Herausforderung der Bloody Chain\000";
char lbl_1_data_673C[60] __attribute__((aligned(4))) = "/bc7fffff/Chapitre 4/bcffffff/   Le d\351fi de Bloody Chain\000\000\000\000";
char lbl_1_data_6778[60] __attribute__((aligned(8))) = "/bc7fffff/Cap\355tulo 4/bcffffff/   El desaf\355o de Bloody Chain\000";
char lbl_1_data_67B4[59] __attribute__((aligned(4))) = "/bc7fffff/Capitolo 4/bcffffff/   La sfida dei Bloody Chain\000";
char rgn_lbl_1_data_67F0[44] __attribute__((aligned(8))) = "/bc7fffff/Chapter 5/bcffffff/   Save Jody!\000";
char lbl_1_data_681C[44] __attribute__((aligned(4))) = "/bc7fffff/Kapitel 5/bcffffff/   Rette Jody!\000";
char lbl_1_data_6848[46] __attribute__((aligned(8))) = "/bc7fffff/Chapitre 5/bcffffff/   Sauvez Jody!\000";
char lbl_1_data_6878[56] __attribute__((aligned(8))) = "/bc7fffff/Cap\355tulo 5/bcffffff/   Falcon salva a Jody\000\000\000\000";
char lbl_1_data_68B0[45] __attribute__((aligned(8))) = "/bc7fffff/Capitolo 5/bcffffff/   Salva Jody!\000";
char lbl_1_data_68E0[52] __attribute__((aligned(8))) = "/bc7fffff/Chapter 6/bcffffff/   Black Shadow's Trap\000";
char lbl_1_data_6914[52] __attribute__((aligned(4))) = "/bc7fffff/Kapitel 6/bcffffff/   Black Shadows Falle\000";
char lbl_1_data_6948[60] __attribute__((aligned(8))) = "/bc7fffff/Chapitre 6/bcffffff/   Le pi\350ge de Black Shadow\000\000\000";
char lbl_1_data_6984[60] __attribute__((aligned(4))) = "/bc7fffff/Cap\355tulo 6/bcffffff/   La trampa de Black Shadow\000\000";
char lbl_1_data_69C0[61] __attribute__((aligned(8))) = "/bc7fffff/Capitolo 6/bcffffff/   La trappola di Black Shadow\000";
char lbl_1_data_6A00[54] __attribute__((aligned(8))) = "/bc7fffff/Chapter 7/bcffffff/   The F-ZERO Grand Prix\000";
char lbl_1_data_6A38[54] __attribute__((aligned(8))) = "/bc7fffff/Kapitel 7/bcffffff/   Der F-ZERO Grand Prix\000";
char lbl_1_data_6A70[54] __attribute__((aligned(8))) = "/bc7fffff/Chapitre 7/bcffffff/   Le Grand Prix F-ZERO\000";
char lbl_1_data_6AA8[60] __attribute__((aligned(8))) = "/bc7fffff/Cap\355tulo 7/bcffffff/   El Grand Prix de F-ZERO\000\000\000\000";
char lbl_1_data_6AE4[55] __attribute__((aligned(4))) = "/bc7fffff/Capitolo 7/bcffffff/   Il Gran Premio F-ZERO\000";
char lbl_1_data_6B1C[61] __attribute__((aligned(4))) = "/bc7fffff/Chapter 8/bcffffff/   Secrets of the Champion Belt\000";
char lbl_1_data_6B5C[68] __attribute__((aligned(4))) = "/bc7fffff/Kapitel 8/bcffffff/   Die Geheimnisse des Siegerg\374rtels\000\000\000";
char lbl_1_data_6BA0[57] __attribute__((aligned(8))) = "/bc7fffff/Chapitre 8/bcffffff/   Le secret des ceintures\000";
char lbl_1_data_6BDC[64] __attribute__((aligned(4))) = "/bc7fffff/Cap\355tulo 8/bcffffff/   El secreto de los cinturones\000\000\000";
char lbl_1_data_6C1C[70] __attribute__((aligned(4))) = "/bc7fffff/Capitolo 8/bcffffff/   I segreti della cintura del campione\000";
char lbl_1_data_6C64[59] __attribute__((aligned(4))) = "/bc7fffff/Chapter 9/bcffffff/   Finale: Enter the Creators\000";
char rgn_lbl_1_data_6CA0[72] __attribute__((aligned(8))) = "/bc7fffff/Kapitel 9/bcffffff/   Finale: Die Sch\366pfer warten auf dich\000\000\000";
char lbl_1_data_6CE8[68] __attribute__((aligned(8))) = "/bc7fffff/Chapitre 9/bcffffff/   Finale: l'arriv\351e des cr\351ateurs\000\000\000\000";
char lbl_1_data_6D2C[60] __attribute__((aligned(4))) = "/bc7fffff/Cap\355tulo 9/bcffffff/   Desenlace: los Creadores\000\000\000";
char lbl_1_data_6D68[61] __attribute__((aligned(8))) = "/bc7fffff/Capitolo 9/bcffffff/   Finale: arrivano i creatori\000";
char lbl_1_data_6DA8[10] __attribute__((aligned(8))) = "Mute City\000";
char lbl_1_data_6DB4[9] __attribute__((aligned(4))) = "Big Blue\000";
char lbl_1_data_6EAC[4] __attribute__((aligned(4))) = "YES\000";
char lbl_1_data_6EB0[40] __attribute__((aligned(8))) = "NO\000\000F-ZERO GX\000\000\000[ MENU ]\000\000\000\000Is this OK\077\000";
#endif
/* pal2c:host-text end */

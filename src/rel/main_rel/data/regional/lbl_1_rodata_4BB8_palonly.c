/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x4BB8..0x4D50 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { u8 *m0[72]; u8 m1[4]; u32 m2[8]; } PalRo_lbl_1_rodata_4BB8;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_4BB8_size[(sizeof(PalRo_lbl_1_rodata_4BB8) == 324) ? 1 : -1];
#endif
typedef struct { u8 m0[24]; u32 m1[9]; } PalRo_lbl_1_rodata_4D14;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_4D14_size[(sizeof(PalRo_lbl_1_rodata_4D14) == 60) ? 1 : -1];
#endif

extern char lbl_1_data_34ECC[];
extern char lbl_1_data_34EEC[];
extern char lbl_1_data_34F18[];
extern char lbl_1_data_34F38[];
extern char lbl_1_data_34F50[];
extern char lbl_1_data_34F6C[];
extern char lbl_1_data_34F84[];
extern char lbl_1_data_34F9C[];
extern char lbl_1_data_34FBC[];
extern char lbl_1_data_34FD0[];
extern char lbl_1_data_34FE8[];
extern char lbl_1_data_35000[];
extern char lbl_1_data_3501C[];
extern char lbl_1_data_35020[];
extern char lbl_1_data_35024[];
extern char lbl_1_data_35028[];
extern char lbl_1_data_3502C[];
extern char lbl_1_data_35030[];
extern char lbl_1_data_35038[];
extern char lbl_1_data_3503C[];
extern char lbl_1_data_35044[];
extern char lbl_1_data_35048[];
extern char lbl_1_data_35050[];
extern char lbl_1_data_3505C[];
extern char lbl_1_data_35064[];
extern char lbl_1_data_3506C[];
extern char lbl_1_data_35078[];
extern char lbl_1_data_35084[];
extern char lbl_1_data_35088[];
extern char lbl_1_data_350B0[];
extern char lbl_1_data_350D0[];
extern char lbl_1_data_350E8[];
extern char lbl_1_data_35108[];
extern char lbl_1_data_35120[];
extern char lbl_1_data_35138[];
extern char lbl_1_data_35150[];
extern char lbl_1_data_35168[];
extern char lbl_1_data_35190[];
extern char lbl_1_data_351A8[];
extern char lbl_1_data_351C8[];
extern char lbl_1_data_351E4[];
extern char lbl_1_data_35208[];
extern char lbl_1_data_3522C[];
extern char lbl_1_data_35244[];
extern char lbl_1_data_35254[];
extern char lbl_1_data_3526C[];
extern char lbl_1_data_35290[];
extern const PalRo_lbl_1_rodata_4BB8 lbl_1_rodata_4BB8;
extern const f32 lbl_1_rodata_4CFC;
extern const f32 lbl_1_rodata_4D00;
extern const f64 lbl_1_rodata_4D08;
extern const u8 lbl_1_rodata_4D10[4];
extern const PalRo_lbl_1_rodata_4D14 lbl_1_rodata_4D14;

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_4BB8 lbl_1_rodata_4BB8 __attribute__((aligned(8))) = {
    {(u8 *)&lbl_1_data_34ECC, (u8 *)&lbl_1_data_34EEC, (u8 *)&lbl_1_data_34F18, (u8 *)&lbl_1_data_34F38, (u8 *)&lbl_1_data_34F50, (u8 *)&lbl_1_data_34F6C, (u8 *)&lbl_1_data_34F84, (u8 *)&lbl_1_data_34F9C, (u8 *)&lbl_1_data_34FBC, (u8 *)&lbl_1_data_34FD0, (u8 *)&lbl_1_data_34FE8, (u8 *)&lbl_1_data_35000, (u8 *)&lbl_1_data_3501C, (u8 *)&lbl_1_data_35020, (u8 *)&lbl_1_data_35024, (u8 *)&lbl_1_data_35028, (u8 *)&lbl_1_data_3502C, (u8 *)&lbl_1_data_35030, (u8 *)&lbl_1_data_35038, (u8 *)&lbl_1_data_35038, (u8 *)&lbl_1_data_3503C, (u8 *)&lbl_1_data_35044, (u8 *)&lbl_1_data_35038, (u8 *)&lbl_1_data_35048, (u8 *)&lbl_1_data_35050, (u8 *)&lbl_1_data_3505C, (u8 *)&lbl_1_data_35050, (u8 *)&lbl_1_data_3505C, (u8 *)&lbl_1_data_3505C, (u8 *)&lbl_1_data_35064, (u8 *)&lbl_1_data_3505C, (u8 *)&lbl_1_data_3505C, (u8 *)&lbl_1_data_3506C, (u8 *)&lbl_1_data_35050, (u8 *)&lbl_1_data_3505C, (u8 *)&lbl_1_data_35078, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35088, (u8 *)&lbl_1_data_350B0, (u8 *)&lbl_1_data_350D0, (u8 *)&lbl_1_data_350E8, (u8 *)&lbl_1_data_35108, (u8 *)&lbl_1_data_35120, (u8 *)&lbl_1_data_35138, (u8 *)&lbl_1_data_35150, (u8 *)&lbl_1_data_35168, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35190, (u8 *)&lbl_1_data_351A8, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_350B0, (u8 *)&lbl_1_data_351C8, (u8 *)&lbl_1_data_351E4, (u8 *)&lbl_1_data_35208, (u8 *)&lbl_1_data_35120, (u8 *)&lbl_1_data_3522C, (u8 *)&lbl_1_data_35244, (u8 *)&lbl_1_data_35254, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_3526C, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35084, (u8 *)&lbl_1_data_35290},
    {0xFF, 0xFF, 0xFF, 0x00},
    {0x3F000000U, 0x3DCCCCCDU, 0x43A00000U, 0x43380000U, 0x435D0000U, 0x43800000U, 0x43810000U, 0x43C00000U}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_4CFC __attribute__((aligned(4))) = 0.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_4D00 __attribute__((aligned(8))) = 1.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_4D08 __attribute__((aligned(8))) = 4503599627370496.0;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 lbl_1_rodata_4D10[4] __attribute__((aligned(8))) = {0xFF, 0x00, 0x00, 0xFF};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_4D14 lbl_1_rodata_4D14 __attribute__((aligned(4))) = {
    {0xFF, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0xF0, 0xF0, 0x00, 0x00, 0x80, 0x80, 0x80, 0x00, 0xF0, 0xF0, 0x00, 0x00, 0x80, 0x80, 0x80, 0x00},
    {0x43700000U, 0x3F400000U, 0x44160000U, 0x42F00000U, 0x3FA00000U, 0x43200000U, 0x43B40000U, 0x43F00000U, 0x00000000U}
};
#pragma explicit_zero_data reset


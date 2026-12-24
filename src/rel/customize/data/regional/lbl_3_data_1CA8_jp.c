/* GFZJ01 layout of rel/customize/data/lbl_3_data_1CA8.c: the Japanese values and object order differ from USA. */
#include "types.h"
#include "fzgx_endian.h"

extern u8 lbl_3_data_1C98[];
extern u8 lbl_3_data_1A6C[];

/* Japanese name (Shift-JIS, terminated in its own words), then one name per language; the last one is the Japanese text above. */
typedef struct { u32 text[5]; void *label[6]; } PartsName5;
typedef struct { u32 text[8]; void *label[6]; } PartsName8;
typedef struct { u32 text[9]; void *label[6]; } PartsName9;

extern PartsName5 lbl_3_data_1CA8;
extern char lbl_3_data_1CD4[12];
extern PartsName5 lbl_3_data_1710;
extern char lbl_3_data_1D10[24];
extern PartsName8 lbl_3_data_1D24;
extern char lbl_3_data_1D5C[24];
extern PartsName8 lbl_3_data_1D74;
extern char lbl_3_data_1DAC[24];
extern PartsName8 lbl_3_data_1DC4;
extern char lbl_3_data_1DFC[24];
extern PartsName9 lbl_3_data_1E14;
extern char lbl_3_data_1E50[24];
extern PartsName9 lbl_3_data_1E68;
extern char lbl_3_data_1EA4[4];

#pragma explicit_zero_data on
__declspec(section ".data") PartsName5 lbl_3_data_1CA8 __attribute__((aligned(8))) = {{FZGX_BE32_WORD(0x8352834EU), FZGX_BE32_WORD(0x83728362U), FZGX_BE32_WORD(0x83678370U), FZGX_BE32_WORD(0x815B8363U), FZGX_BE32_WORD(0x00000000U)}, {(void *)lbl_3_data_1C98, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)&lbl_3_data_1CA8}}; // fzgx-allow: A1,A2 data words of the retail JP object, not addresses
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_1CD4[12] __attribute__((aligned(4))) = "Boost Parts";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PartsName5 lbl_3_data_1710 __attribute__((aligned(8))) = {{FZGX_BE32_WORD(0x8375815BU), FZGX_BE32_WORD(0x8358835EU), FZGX_BE32_WORD(0x815B8370U), FZGX_BE32_WORD(0x815B8363U), FZGX_BE32_WORD(0x00000000U)}, {(void *)lbl_3_data_1CD4, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)&lbl_3_data_1710}}; // fzgx-allow: A1,A2 data words of the retail JP object, not addresses
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_1D10[24] __attribute__((aligned(4))) = "Fire Stingrey's Body";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PartsName8 lbl_3_data_1D24 __attribute__((aligned(4))) = {{FZGX_BE32_WORD(0x83748340U), FZGX_BE32_WORD(0x83438341U), FZGX_BE32_WORD(0x83588365U), FZGX_BE32_WORD(0x83428393U), FZGX_BE32_WORD(0x834F838CU), FZGX_BE32_WORD(0x834382CCU), FZGX_BE32_WORD(0x837B8366U), FZGX_BE32_WORD(0x83420000U)}, {(void *)lbl_3_data_1D10, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)&lbl_3_data_1D24}}; // fzgx-allow: A2 data words of the retail JP object, not addresses
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_1D5C[24] __attribute__((aligned(4))) = "Fire Stingrey's Parts";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PartsName8 lbl_3_data_1D74 __attribute__((aligned(4))) = {{FZGX_BE32_WORD(0x83748340U), FZGX_BE32_WORD(0x83438341U), FZGX_BE32_WORD(0x83588365U), FZGX_BE32_WORD(0x83428393U), FZGX_BE32_WORD(0x834F838CU), FZGX_BE32_WORD(0x834382CCU), FZGX_BE32_WORD(0x8370815BU), FZGX_BE32_WORD(0x83630000U)}, {(void *)lbl_3_data_1D5C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)&lbl_3_data_1D74}}; // fzgx-allow: A2 data words of the retail JP object, not addresses
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_1DAC[24] __attribute__((aligned(4))) = "Rainbow Phenix's Body";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PartsName8 lbl_3_data_1DC4 __attribute__((aligned(4))) = {{FZGX_BE32_WORD(0x838C8343U), FZGX_BE32_WORD(0x8393837BU), FZGX_BE32_WORD(0x815B8374U), FZGX_BE32_WORD(0x8346836AU), FZGX_BE32_WORD(0x8362834EU), FZGX_BE32_WORD(0x835882CCU), FZGX_BE32_WORD(0x837B8366U), FZGX_BE32_WORD(0x83420000U)}, {(void *)lbl_3_data_1DAC, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)&lbl_3_data_1DC4}}; // fzgx-allow: A1,A2 data words of the retail JP object, not addresses
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_1DFC[24] __attribute__((aligned(4))) = "Rainbow Phenix's Parts1";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PartsName9 lbl_3_data_1E14 __attribute__((aligned(4))) = {{FZGX_BE32_WORD(0x838C8343U), FZGX_BE32_WORD(0x8393837BU), FZGX_BE32_WORD(0x815B8374U), FZGX_BE32_WORD(0x8346836AU), FZGX_BE32_WORD(0x8362834EU), FZGX_BE32_WORD(0x835882CCU), FZGX_BE32_WORD(0x8370815BU), FZGX_BE32_WORD(0x83638250U), FZGX_BE32_WORD(0x00000000U)}, {(void *)lbl_3_data_1DFC, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)&lbl_3_data_1E14}}; // fzgx-allow: A1,A2 data words of the retail JP object, not addresses
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_1E50[24] __attribute__((aligned(8))) = "Rainbow Phenix's Parts2";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PartsName9 lbl_3_data_1E68 __attribute__((aligned(8))) = {{FZGX_BE32_WORD(0x838C8343U), FZGX_BE32_WORD(0x8393837BU), FZGX_BE32_WORD(0x815B8374U), FZGX_BE32_WORD(0x8346836AU), FZGX_BE32_WORD(0x8362834EU), FZGX_BE32_WORD(0x835882CCU), FZGX_BE32_WORD(0x8370815BU), FZGX_BE32_WORD(0x83638251U), FZGX_BE32_WORD(0x00000000U)}, {(void *)lbl_3_data_1E50, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)&lbl_3_data_1E68}}; // fzgx-allow: A1,A2 data words of the retail JP object, not addresses
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_1EA4[4] __attribute__((aligned(4))) = "No";
#pragma explicit_zero_data reset

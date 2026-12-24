/* GFZJ01 layout of rel/customize/data/lbl_3_data_1EB0.c: the Japanese values and object order differ from USA. */
#include "types.h"

extern u8 lbl_3_data_1EA4[];
extern u8 lbl_3_data_1A6C[];
extern u8 lbl_3_data_1EA8[];
extern void fn_3_F984(void);
extern void fn_3_FD30(void);
extern void fn_3_104C4(void);
extern void fn_3_10260(void);
extern void fn_3_106FC(void);
extern void fn_3_10B68(void);
extern void fn_3_10CB8(void);
extern void fn_3_118BC(void);
extern void fn_3_1180C(void);
extern void fn_3_113AC(void);
extern char lbl_3_data_1EB0[4];
extern void *lbl_3_data_1EB4[14];
extern u32 lbl_3_data_1EEC[352];
extern u32 lbl_3_data_246C[600];
extern char lbl_3_data_2DCC[20];
extern char lbl_3_data_2DE0[28];
extern char lbl_3_data_2DFC[40];
extern char lbl_3_data_2E24[48];
extern char lbl_3_data_2E64[28];
extern char lbl_3_data_2E80[16];
extern char lbl_3_data_2E90[28];
extern char lbl_3_data_2EAC[20];
extern char lbl_3_data_2EC0[32];
extern char lbl_3_data_2EE0[20];
extern char lbl_3_data_2EF4[16];
extern char lbl_3_data_2F04[28];
extern char lbl_3_data_2F20[28];
extern char lbl_3_data_2F3C[20];
extern char lbl_3_data_2F50[20];
extern char lbl_3_data_2F64[20];
extern void *lbl_3_data_2F78[60];
extern char lbl_3_data_3068[20];
extern char lbl_3_data_307C[32];
extern char lbl_3_data_309C[16];
extern char lbl_3_data_30AC[28];
extern char lbl_3_data_30C8[12];
extern char lbl_3_data_30D4[12];
extern char lbl_3_data_30E0[12];
extern char lbl_3_data_30EC[16];
extern char lbl_3_data_30FC[36];
extern char lbl_3_data_3120[60];
extern char lbl_3_data_315C[12];
extern char lbl_3_data_3168[12];
extern char lbl_3_data_3174[12];
extern char lbl_3_data_3180[12];
extern void *lbl_3_data_318C[42];
extern void *lbl_3_data_3234[42];
extern char lbl_3_data_32DC[20];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_1EB0[4] __attribute__((aligned(8))) = "Yes";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
#ifdef __MWERKS__   /* r900: the host takes lbl_3_data_1EB0.c (same retail bytes, in the types the USA code reads) */
__declspec(section ".data") void *lbl_3_data_1EB4[14] __attribute__((aligned(4))) = {(void *)0x82CD82A2, 0, (void *)lbl_3_data_1EA4, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1EA8, (void *)lbl_3_data_1EB0, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1EB4}; // fzgx-allow: A2 data words of the retail JP object, not addresses
#endif
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u32 lbl_3_data_1EEC[352] __attribute__((aligned(4))) = {0x3F000000, 0x3ECCCCCD, 0xC0200000, 0xBF800000, 0xC0400000, 0x40200000, 0x40000000, 0x40600000, 0x3F19999A, 0x3ECCCCCD, 0xBFCCCCCD, 0xBF4CCCCD, 0xC02CCCCD, 0x3FCCCCCD, 0x3FCCCCCD, 0x4019999A, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FCCCCCD, 0x402CCCCD, 0x3F000000, 0x3ED70A3D, 0xBFE66666, 0xBF4CCCCD, 0xC0400000, 0x3FE66666, 0x3FCCCCCD, 0x40400000, 0x3F000000, 0x3E800000, 0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666, 0x3FCCCCCD, 0x40400000, 0x3F19999A, 0x3ED70A3D, 0xC0200000, 0xBF4CCCCD, 0xC0266666, 0x40200000, 0x40000000, 0x40266666, 0x3F266666, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666, 0x40000000, 0x40266666, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666, 0x3FCCCCCD, 0x40266666, 0x3F000000, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666, 0x40000000, 0x40266666, 0x3F000000, 0x3F000000, 0xC0000000, 0xBF4CCCCD, 0xC0333333, 0x40000000, 0x400CCCCD, 0x40333333, 0x3F19999A, 0x3ECCCCCD, 0xC0000000, 0xBF4CCCCD, 0xC0333333, 0x40000000, 0x400CCCCD, 0x40333333, 0x3F000000, 0x3EE66666, 0xC0000000, 0xBF4CCCCD, 0xC00CCCCD, 0x40000000, 0x40000000, 0x40333333, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666, 0x40200000, 0x404CCCCD, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666, 0x3FE66666, 0x40333333, 0x3F19999A, 0x3EB33333, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666, 0x3FE66666, 0x40333333, 0x3F19999A, 0x3EB33333, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666, 0x3FCCCCCD, 0x40333333, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FCCCCCD, 0x402CCCCD, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FCCCCCD, 0x40400000, 0x3F000000, 0x3EC28F5C, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x40133333, 0x40400000, 0x3F266666, 0x3EF5C28F, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x400CCCCD, 0x40400000, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x400CCCCD, 0x40400000, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x40000000, 0x40400000, 0x3F000000, 0x3E0F5C29, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FE66666, 0x40400000, 0x3F19999A, 0x3F000000, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x4019999A, 0x40400000, 0x3F000000, 0x3E4CCCCD, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x40000000, 0x40400000, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x40000000, 0x402CCCCD, 0x3F000000, 0x3EB33333, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x40000000, 0x402CCCCD, 0x3F000000, 0x3EB33333, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x40000000, 0x402CCCCD, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x400CCCCD, 0x40400000, 0x3F19999A, 0x3E99999A, 0xC0133333, 0xBF4CCCCD, 0xC0533333, 0x40133333, 0x40333333, 0x40400000, 0x3F19999A, 0x3E99999A, 0xC0133333, 0xBF4CCCCD, 0xC0400000, 0x40133333, 0x40133333, 0x40400000, 0x3F000000, 0x3E19999A, 0xC0133333, 0xBF4CCCCD, 0xC0200000, 0x4019999A, 0x40133333, 0x40333333, 0x3F19999A, 0x3E4CCCCD, 0xBFF33333, 0xBF4CCCCD, 0xC0200000, 0x3FF33333, 0x40333333, 0x40533333, 0x3ECCCCCD, 0x3E19999A, 0xC0200000, 0xBF4CCCCD, 0xC039999A, 0x40200000, 0x40133333, 0x40533333, 0x3F000000, 0x3E4CCCCD, 0xC0200000, 0xBF4CCCCD, 0xC039999A, 0x40200000, 0x40133333, 0x40533333, 0x3F000000, 0x3E19999A, 0xBFCCCCCD, 0xBF4CCCCD, 0xBFE66666, 0x3FCCCCCD, 0x3FE66666, 0x40000000, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC0200000, 0x40000000, 0x40000000, 0x40200000, 0x3F000000, 0x3EB33333, 0xC0000000, 0xBF4CCCCD, 0xC0133333, 0x40000000, 0x400CCCCD, 0x4019999A, 0x3F000000, 0x3F000000, 0xC0000000, 0xBF4CCCCD, 0xC0400000, 0x40000000, 0x400CCCCD, 0x404CCCCD, 0x3F000000, 0x3ECCCCCD, 0xC0000000, 0xBF4CCCCD, 0xC039999A, 0x40000000, 0x40200000, 0x40333333, 0x3F266666, 0x3E99999A, 0xC0200000, 0xBF4CCCCD, 0xC0400000, 0x40200000, 0x400CCCCD, 0x40333333, 0x3F000000, 0x3F000000, 0xBF4CCCCD, 0xBF800000, 0xC0000000, 0x3FF33333, 0x3F4CCCCD, 0x3F800000, 0x3F000000, 0x3F000000, 0xBFF33333, 0xBF800000, 0xC0000000, 0x3F4CCCCD, 0x3F4CCCCD, 0x3F800000, 0x3F000000, 0x3F000000, 0xBF000000, 0xBF4CCCCD, 0xBFE66666, 0x3F000000, 0x3FE66666, 0x3F666666}; // fzgx-allow: A1 data words of the retail JP object, not addresses
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u32 lbl_3_data_246C[600] __attribute__((aligned(4))) = {0x3F000000, 0x3EAE147B, 0xC0133333, 0xBF333333, 0xC0000000, 0x40133333, 0x3FF33333, 0x3FC00000, 0x3F000000, 0x3ECCCCCD, 0xC0266666, 0xBF333333, 0xBFC00000, 0x40266666, 0x3FA66666, 0x40133333, 0x3F000000, 0x3F000000, 0xC0133333, 0xBF800000, 0xC0133333, 0x40133333, 0x40000000, 0x40133333, 0x3F000000, 0x3F000000, 0xBFB33333, 0xBF800000, 0xC0133333, 0x3FB33333, 0x3FC00000, 0x40266666, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC0000000, 0x40000000, 0x3F99999A, 0x40266666, 0x3F000000, 0x3E99999A, 0xC0200000, 0xBF666666, 0xC00CCCCD, 0x40200000, 0x3FE66666, 0x40000000, 0x3F000000, 0x3E99999A, 0xC0066666, 0xBF8CCCCD, 0xBFB33333, 0x40066666, 0x40066666, 0x40200000, 0x3EE66666, 0x3F000000, 0xC0133333, 0xBF800000, 0xC0200000, 0x40133333, 0x40000000, 0x40200000, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC0133333, 0x40000000, 0x3FC00000, 0x402CCCCD, 0x3F000000, 0x3E4CCCCD, 0xC0333333, 0xBF000000, 0xBFE66666, 0x40266666, 0x3FC00000, 0x3FE66666, 0x3F000000, 0x3DCCCCCD, 0xC0333333, 0xBF4CCCCD, 0xBFD9999A, 0x40333333, 0x3FD9999A, 0x40133333, 0x3F000000, 0x3E800000, 0xC0000000, 0xBF4CCCCD, 0xC0200000, 0x40000000, 0x3FC00000, 0x40200000, 0x3F000000, 0x3E4CCCCD, 0xC0000000, 0xBF4CCCCD, 0xBFE66666, 0x3FE66666, 0x3FE66666, 0x40133333, 0x3F000000, 0x3E800000, 0xC0200000, 0xBF333333, 0xC0133333, 0x40200000, 0x40000000, 0x40333333, 0x3F000000, 0x3E800000, 0xC019999A, 0xBF666666, 0xC0333333, 0x4019999A, 0x3FCCCCCD, 0x40333333, 0x3F000000, 0x3E4CCCCD, 0xBFC00000, 0xBF99999A, 0xC019999A, 0x3FC00000, 0x40200000, 0x4019999A, 0x3F000000, 0x3E4CCCCD, 0xBFF33333, 0xBF333333, 0xC0000000, 0x3FF33333, 0x400CCCCD, 0x40800000, 0x3F000000, 0x3E4CCCCD, 0xC0066666, 0xBF333333, 0xC0000000, 0x40066666, 0x3FE66666, 0x40400000, 0x3F000000, 0x3DCCCCCD, 0xBFD9999A, 0xBF000000, 0xC019999A, 0x3FD9999A, 0x40200000, 0x40400000, 0x3F000000, 0x3EB851EC, 0xC0000000, 0xBF4CCCCD, 0xBFC00000, 0x40000000, 0x3FF33333, 0x40333333, 0x3F000000, 0x3E19999A, 0xC0000000, 0xBF4CCCCD, 0xC0200000, 0x40000000, 0x3FF33333, 0x400CCCCD, 0x3F000000, 0x3E4CCCCD, 0xC019999A, 0xBF666666, 0xC019999A, 0x4019999A, 0x40000000, 0x4019999A, 0x3F000000, 0x3E4CCCCD, 0xC00CCCCD, 0xBF800000, 0xBFE66666, 0x400CCCCD, 0x40000000, 0x402CCCCD, 0x3F000000, 0x3E19999A, 0xC0466666, 0xBF333333, 0xC00CCCCD, 0x40466666, 0x40000000, 0x4079999A, 0x3F000000, 0x3E99999A, 0xC0466666, 0xBF19999A, 0xC0000000, 0x40466666, 0x40000000, 0x40266666, 0x3F000000, 0x3ECCCCCD, 0xBFA66666, 0xBF333333, 0xBFB33333, 0x3FA66666, 0x3FC00000, 0x3FB33333, 0x3F4CCCCD, 0x3C23D70A, 0xBFA66666, 0xBF333333, 0xBFC00000, 0x3FA66666, 0x3FA66666, 0x3FC00000, 0x3F000000, 0x3F000000, 0xBFB33333, 0xBF666666, 0xC0000000, 0x3FB33333, 0x3FC00000, 0x40200000, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF800000, 0xBFC00000, 0x3FB33333, 0x3FC00000, 0x3FC00000, 0x3F000000, 0x3E99999A, 0xBFC00000, 0xBF4CCCCD, 0xBFC00000, 0x3FC00000, 0x3FCCCCCD, 0x3FC00000, 0x3F000000, 0x3E99999A, 0xBFA66666, 0xBECCCCCD, 0xBFC00000, 0x3FA66666, 0x3FA66666, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xC0066666, 0xBF4CCCCD, 0xBFA66666, 0x40066666, 0x3F8CCCCD, 0x3FC00000, 0x3F19999A, 0x3ECCCCCD, 0xBFC00000, 0xBF800000, 0xBFCCCCCD, 0x3FC00000, 0x3FC00000, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xC02CCCCD, 0xBF666666, 0xBFE66666, 0x402CCCCD, 0x3FB33333, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xC0000000, 0xBF4CCCCD, 0xBFCCCCCD, 0x40000000, 0x3FC00000, 0x3FCCCCCD, 0x3F000000, 0x3DCCCCCD, 0xC0000000, 0xBF4CCCCD, 0xBFCCCCCD, 0x40000000, 0x40000000, 0x400CCCCD, 0x3F000000, 0x3E800000, 0xC019999A, 0xBF4CCCCD, 0xBFCCCCCD, 0x4019999A, 0x3FB33333, 0x3FCCCCCD, 0x3F000000, 0x3EE66666, 0xBFD9999A, 0xBF666666, 0xBFD9999A, 0x3FD9999A, 0x3FCCCCCD, 0x40400000, 0x3F000000, 0x3E800000, 0xBFD9999A, 0xBF666666, 0xBFCCCCCD, 0x3FCCCCCD, 0x3FB33333, 0x3FCCCCCD, 0x3F000000, 0x3E800000, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3FB33333, 0x40000000, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3F99999A, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3F99999A, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFF33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FF33333, 0x3FB33333, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xBFD9999A, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FD9999A, 0x3FB33333, 0x3FF33333, 0x3F000000, 0x3E800000, 0xBFF33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FF33333, 0x3FCCCCCD, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3FC00000, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x40000000, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3FD9999A, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xBFCCCCCD, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FCCCCCD, 0x3FD9999A, 0x3FCCCCCD, 0x3F000000, 0x3EAE147B, 0xBFC00000, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FC00000, 0x3FD9999A, 0x3FCCCCCD, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF333333, 0xBFC00000, 0x3FE66666, 0x3F4CCCCD, 0x3F666666, 0x3F000000, 0x3EE66666, 0xBFA66666, 0xBF800000, 0xBF4CCCCD, 0x3FA66666, 0x3F99999A, 0x3F4CCCCD, 0x3F000000, 0x3EE66666, 0xBFB33333, 0xBF800000, 0xBFCCCCCD, 0x3FB33333, 0x3FC00000, 0x3F333333, 0x3F000000, 0x3E99999A, 0xBFB33333, 0xBFC00000, 0xBFCCCCCD, 0x3FB33333, 0x3FC00000, 0x3F19999A, 0x3F000000, 0x3ECCCCCD, 0xBF99999A, 0xBF666666, 0xBFC00000, 0x3F99999A, 0x3FC00000, 0x3F666666, 0x3F000000, 0x3E99999A, 0xBFA66666, 0xBF8CCCCD, 0xBFB33333, 0x3FA66666, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xBFC00000, 0xBF4CCCCD, 0xBFA66666, 0x3FC00000, 0x3F8CCCCD, 0x3FC00000, 0x3F19999A, 0x3ECCCCCD, 0xBFB33333, 0xBFA66666, 0xC019999A, 0x3FB33333, 0x3FA66666, 0x3F800000, 0x3F000000, 0x3E4CCCCD, 0xBFCCCCCD, 0xBFB33333, 0xBF4CCCCD, 0x3FCCCCCD, 0x3FCCCCCD, 0x3FC00000, 0x3F000000, 0x3E4CCCCD, 0xBFD9999A, 0xBF99999A, 0xBF99999A, 0x3FD9999A, 0x3F99999A, 0x3F4CCCCD, 0x3F000000, 0x3DCCCCCD, 0xC0066666, 0xBF4CCCCD, 0xC0000000, 0x40066666, 0x3FC00000, 0x3F4CCCCD, 0x3F000000, 0x3E800000, 0xBFE66666, 0xBF8CCCCD, 0xBFE66666, 0x3FE66666, 0x3FE66666, 0x3F666666, 0x3F000000, 0x3E99999A, 0xBFF33333, 0xBF8CCCCD, 0xBFD9999A, 0x3FF33333, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3EE66666, 0xC00CCCCD, 0xBFA66666, 0xBFE66666, 0x400CCCCD, 0x3F8CCCCD, 0x3F333333, 0x3F000000, 0x3E4CCCCD, 0xBF99999A, 0xBF4CCCCD, 0xC0200000, 0x3F99999A, 0x3FCCCCCD, 0x3F666666, 0x3F000000, 0x3E4CCCCD, 0xC00CCCCD, 0xBF99999A, 0xC0000000, 0x400CCCCD, 0x3F800000, 0x3F4CCCCD, 0x3F000000, 0x3E4CCCCD, 0xC00CCCCD, 0xBF99999A, 0xBFCCCCCD, 0x400CCCCD, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xC00CCCCD, 0xBF99999A, 0xBFCCCCCD, 0x400CCCCD, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xBFCCCCCD, 0xBFC00000, 0xC0000000, 0x3FCCCCCD, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E800000, 0xBFCCCCCD, 0xBF8CCCCD, 0xBFF33333, 0x3FCCCCCD, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF8CCCCD, 0xBFC00000, 0x40000000, 0x3FB33333, 0x3F4CCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFC00000, 0xBF99999A, 0xBFC00000, 0x3FC00000, 0x40066666, 0x3F4CCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFCCCCCD, 0xBFB33333, 0xBFC00000, 0x3FCCCCCD, 0x3FA66666, 0x3F4CCCCD, 0x3F000000, 0x3E19999A, 0xBFF33333, 0xBF99999A, 0xC0000000, 0x3FF33333, 0x3F99999A, 0x3F800000, 0x3F000000, 0x3EAE147B, 0xBFF33333, 0xBF800000, 0xBFD9999A, 0x3FF33333, 0x3F800000, 0x3F333333}; // fzgx-allow: A1 data words of the retail JP object, not addresses
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2DCC[20] __attribute__((aligned(4))) = "Loading Emblem...";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2DE0[28] __attribute__((aligned(8))) = "\203G\203\223\203u\203\214\203\200\202\360\203\215\201[\203h\222\206\202\305\202\267\201B\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2DFC[40] __attribute__((aligned(4))) = "Choose a Place to Register the Emblem. ";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2E24[48] __attribute__((aligned(4))) = "\203G\203\223\203u\203\214\203\200\202\360\223o\230^\202\267\202\351\217\352\217\212\202\360\221"
    "I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2E64[28] __attribute__((aligned(4))) = "\203G\203\223\203u\203\214\203\200\202\360\202\315\202\252\202\265\202\334\202\267\202\251\201H"
    "\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2E80[16] __attribute__((aligned(8))) = "Select parts. ";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2E90[28] __attribute__((aligned(8))) = "\203p\201[\203c\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2EAC[20] __attribute__((aligned(4))) = "Choose an Emblem. ";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2EC0[32] __attribute__((aligned(8))) = "\203G\203\223\203u\203\214\203\200\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263"
    "\202\242\201B\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2EE0[20] __attribute__((aligned(8))) = "\217\343\217\221\202\253\212m\224F\222\206\202\305\202\267\201B\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2EF4[16] __attribute__((aligned(4))) = "Apply Emblem. ";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2F04[28] __attribute__((aligned(4))) = "\203G\203\223\203u\203\214\203\200\202\360\223\\\202\350\225t\202\257\202\334\202\267\201B\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2F20[28] __attribute__((aligned(8))) = "Completing processing...";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2F3C[20] __attribute__((aligned(4))) = "\217I\227\271\217\210\227\235\222\206\202\305\202\267\201B\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2F50[20] __attribute__((aligned(8))) = "Confirming save...";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_2F64[20] __attribute__((aligned(4))) = "\203Z\201[\203u\212m\224F\222\206\202\305\202\267\201B\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") void *lbl_3_data_2F78[60] __attribute__((aligned(8))) = {(void *)lbl_3_data_2DCC, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2DE0, (void *)lbl_3_data_2DFC, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2E24, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2E64, (void *)lbl_3_data_2E80, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2E90, (void *)lbl_3_data_2EAC, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2EC0, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2EE0, (void *)lbl_3_data_2EF4, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2F04, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2F20, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2F3C, (void *)lbl_3_data_2F50, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_2F64};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3068[20] __attribute__((aligned(8))) = "\203\255 Rotate Machine\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_307C[32] __attribute__((aligned(4))) = "\203\255 \216\324[\202\255\202\351\202\334]\202\314\211\361[\202\251\202\242]\223][\202\304\202"
    "\361]";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_309C[16] __attribute__((aligned(4))) = "\203\246 Move Camera\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_30AC[28] __attribute__((aligned(4))) = "\203\246 \203J\203\201\203\211\202\314\210\332[\202\242]\223\256[\202\307\202\244]\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_30C8[12] __attribute__((aligned(8))) = "\203\241\203\257 Zoom\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_30D4[12] __attribute__((aligned(4))) = "\203\241\203\257 \203Y\201[\203\200";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_30E0[12] __attribute__((aligned(8))) = "\203\244 Preview\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_30EC[16] __attribute__((aligned(4))) = "\203\244 \203v\203\214\203r\203\205\201[\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_30FC[36] __attribute__((aligned(4))) = "\203\262\203\264 Increase/Reduce Emblem Size\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3120[60] __attribute__((aligned(8))) = "\203\262\203\264 \203G\203\223\203u\203\214\203\200\202\314\212g[\202\251\202\255]\221\345[\202"
    "\276\202\242]\201E\217k[\202\265\202\343\202\255 ]\217\254[ \202\265\202\345\202\244]\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_315C[12] __attribute__((aligned(4))) = "\203\237 Paste\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3168[12] __attribute__((aligned(8))) = "\203\237 \223\\[\202\315]\202\351";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3174[12] __attribute__((aligned(4))) = "\203\237 Peel off";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_3180[12] __attribute__((aligned(8))) = "\203\237 \202\315\202\252\202\267\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") void *lbl_3_data_318C[42] __attribute__((aligned(4))) = {(void *)lbl_3_data_3068, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_307C, (void *)lbl_3_data_309C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_30AC, (void *)lbl_3_data_30C8, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_30D4, (void *)lbl_3_data_30E0, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_30EC, (void *)lbl_3_data_30FC, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_3120, (void *)lbl_3_data_315C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_3168, (void *)lbl_3_data_3174, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_1A6C, (void *)lbl_3_data_3180};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
#ifdef __MWERKS__   /* r900: the host takes lbl_3_data_2EC0.c (same retail bytes, in the types the USA code reads) */
__declspec(section ".data") void *lbl_3_data_3234[42] __attribute__((aligned(4))) = {0, (void *)lbl_3_data_1A6C, (void *)fn_3_F984, (void *)0x00000001, (void *)lbl_3_data_1A6C, (void *)fn_3_FD30, (void *)0x00000002, (void *)lbl_3_data_1A6C, (void *)fn_3_104C4, (void *)0x00000003, (void *)lbl_3_data_1A6C, (void *)fn_3_10260, (void *)0x00000004, (void *)lbl_3_data_1A6C, (void *)fn_3_106FC, (void *)0x00000005, (void *)lbl_3_data_1A6C, (void *)fn_3_10B68, (void *)0x00000006, (void *)lbl_3_data_1A6C, (void *)fn_3_10CB8, (void *)0x00000007, (void *)lbl_3_data_1A6C, (void *)fn_3_118BC, (void *)0x00000008, (void *)lbl_3_data_1A6C, (void *)fn_3_1180C, (void *)0x00000009, (void *)lbl_3_data_1A6C, (void *)fn_3_113AC, (void *)0x25730A00, (void *)0x2F626366, (void *)0x66666666, (void *)0x662F0000, (void *)0x2F626366, (void *)0x66663230, (void *)0x302F0000, (void *)0x25732573, (void *)0x25732020, (void *)0x20202573, (void *)0x25732573, (void *)0x0A000000}; // fzgx-allow: A2 data words of the retail JP object, not addresses
#endif
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_32DC[20] __attribute__((aligned(4))) = "emb_paste_editor.c";
#pragma explicit_zero_data reset

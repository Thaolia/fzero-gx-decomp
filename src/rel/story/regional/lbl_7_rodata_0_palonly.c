/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x0..0x830 of story, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { u32 m0; u8 *m1[5]; u32 m2; u8 *m3; u32 m4[4]; u8 *m5[21]; u8 m6[4]; u8 *m7[32]; u8 m8[4]; u8 *m9[32]; u8 m10[4]; u8 *m11[32]; u8 m12[4]; u8 *m13[32]; u8 m14[4]; u8 *m15[32]; u8 m16[4]; u8 *m17[32]; u8 m18[4]; u8 *m19[32]; u8 m20[4]; u8 *m21[8]; u32 m22; u8 *m23[23]; u8 m24[4]; u8 *m25[32]; } PalRo_lbl_7_rodata_0;
#ifdef __MWERKS__
typedef char PalRo_lbl_7_rodata_0_size[(sizeof(PalRo_lbl_7_rodata_0) == 1320) ? 1 : -1];
#endif
typedef struct { f32 m0; u8 m1[132]; } PalRo_lbl_7_rodata_52C;
#ifdef __MWERKS__
typedef char PalRo_lbl_7_rodata_52C_size[(sizeof(PalRo_lbl_7_rodata_52C) == 136) ? 1 : -1];
#endif
typedef struct { f32 m0; u8 *m1[10]; f32 m2[6]; u32 m3[10]; f32 m4[4]; u8 *m5[5]; f32 m6[6]; u8 *m7[15]; u8 m8[4]; f32 m9[52]; u8 m10[4]; f32 m11[15]; u32 m12[3]; u8 *m13[15]; f32 m14[15]; } PalRo_lbl_7_rodata_5B4;
#ifdef __MWERKS__
typedef char PalRo_lbl_7_rodata_5B4_size[(sizeof(PalRo_lbl_7_rodata_5B4) == 636) ? 1 : -1];
#endif

extern char lbl_7_data_12E34[];
extern char rgn_lbl_7_data_12E6C[];
extern char lbl_7_data_12EA0[];
extern char lbl_7_data_12EDC[];
extern char lbl_7_data_12F20[];
extern char lbl_7_data_12F5C[];
extern char lbl_7_data_12F6C[];
extern char lbl_7_data_12F70[];
extern char lbl_7_data_12F78[];
extern char lbl_7_data_12FFC[];
extern char lbl_7_data_130A4[];
extern char lbl_7_data_13140[];
extern char lbl_7_data_131C8[];
extern char lbl_7_data_1325C[];
extern char lbl_7_data_13294[];
extern char lbl_7_data_132D0[];
extern char lbl_7_data_13314[];
extern char lbl_7_data_13358[];
extern char lbl_7_data_13394[];
extern char lbl_7_data_133A4[];
extern char lbl_7_data_0[];
extern char lbl_7_data_2A0[];
extern char lbl_7_data_2E8[];
extern char lbl_7_data_348[];
extern char lbl_7_data_133B4[];
extern char lbl_7_data_133D0[];
extern char lbl_7_data_13438[];
extern char lbl_7_data_134A0[];
extern char lbl_7_data_13508[];
extern char lbl_7_data_13570[];
extern char lbl_7_data_135DC[];
extern char lbl_7_data_13648[];
extern char lbl_7_data_136C8[];
extern char lbl_7_data_13748[];
extern char lbl_7_data_137B0[];
extern char lbl_7_data_13818[];
extern char lbl_7_data_13870[];
extern char lbl_7_data_138D4[];
extern char lbl_7_data_13938[];
extern char lbl_7_data_1399C[];
extern char lbl_7_data_13A0C[];
extern char lbl_7_data_13A48[];
extern char lbl_7_data_13A88[];
extern char lbl_7_data_13AC8[];
extern char lbl_7_data_13B08[];
extern char lbl_7_data_13B48[];
extern char lbl_7_data_13B58[];
extern char lbl_7_data_A98[];
extern char lbl_7_data_C90[];
extern char lbl_7_data_CF0[];
extern char lbl_7_data_DC8[];
extern char lbl_7_data_13B68[];
extern char lbl_7_data_13B7C[];
extern char lbl_7_data_13BB0[];
extern char lbl_7_data_13BF4[];
extern char lbl_7_data_13C30[];
extern char lbl_7_data_13C5C[];
extern char lbl_7_data_13C88[];
extern char lbl_7_data_13CE0[];
extern char lbl_7_data_13D3C[];
extern char lbl_7_data_13DA8[];
extern char lbl_7_data_13E04[];
extern char lbl_7_data_13E5C[];
extern char lbl_7_data_13E98[];
extern char lbl_7_data_13ED0[];
extern char lbl_7_data_13F10[];
extern char lbl_7_data_13F4C[];
extern char lbl_7_data_13F84[];
extern char lbl_7_data_13F94[];
extern char lbl_7_data_1FF8[];
extern char lbl_7_data_22C8[];
extern char lbl_7_data_2418[];
extern char lbl_7_data_25B0[];
extern char lbl_7_data_13FA4[];
extern char lbl_7_data_13FBC[];
extern char lbl_7_data_13FDC[];
extern char lbl_7_data_13FF8[];
extern char lbl_7_data_1401C[];
extern char lbl_7_data_14040[];
extern char lbl_7_data_140AC[];
extern char lbl_7_data_14128[];
extern char lbl_7_data_141AC[];
extern char lbl_7_data_14220[];
extern char lbl_7_data_14290[];
extern char lbl_7_data_142D0[];
extern char lbl_7_data_14314[];
extern char lbl_7_data_14350[];
extern char lbl_7_data_1438C[];
extern char lbl_7_data_143C8[];
extern char lbl_7_data_143D8[];
extern char lbl_7_data_6618[];
extern char lbl_7_data_6AB0[];
extern char lbl_7_data_6DB0[];
extern char lbl_7_data_6E40[];
extern char lbl_7_data_143E8[];
extern char lbl_7_data_14438[];
extern char lbl_7_data_14494[];
extern char lbl_7_data_144F4[];
extern char lbl_7_data_14554[];
extern char lbl_7_data_145A0[];
extern char lbl_7_data_14608[];
extern char lbl_7_data_14680[];
extern char lbl_7_data_14704[];
extern char lbl_7_data_1476C[];
extern char lbl_7_data_147E4[];
extern char lbl_7_data_14810[];
extern char lbl_7_data_1483C[];
extern char lbl_7_data_1486C[];
extern char lbl_7_data_148A4[];
extern char lbl_7_data_148D4[];
extern char lbl_7_data_148E4[];
extern char lbl_7_data_BBD8[];
extern char lbl_7_data_BE60[];
extern char lbl_7_data_BF38[];
extern char lbl_7_data_BFC8[];
extern char lbl_7_data_148F4[];
extern char lbl_7_data_14944[];
extern char lbl_7_data_14994[];
extern char lbl_7_data_149E4[];
extern char lbl_7_data_14A3C[];
extern char lbl_7_data_14A94[];
extern char lbl_7_data_14AEC[];
extern char lbl_7_data_14B40[];
extern char lbl_7_data_14B94[];
extern char lbl_7_data_14BE8[];
extern char lbl_7_data_14C48[];
extern char lbl_7_data_14CA8[];
extern char lbl_7_data_14D08[];
extern char lbl_7_data_14D60[];
extern char lbl_7_data_14DB8[];
extern char lbl_7_data_14E10[];
extern char lbl_7_data_14E58[];
extern char lbl_7_data_14EA8[];
extern char lbl_7_data_14F1C[];
extern char lbl_7_data_14F68[];
extern char lbl_7_data_14FB4[];
extern char lbl_7_data_14FE8[];
extern char lbl_7_data_1501C[];
extern char lbl_7_data_15058[];
extern char lbl_7_data_15094[];
extern char lbl_7_data_150D4[];
extern char lbl_7_data_150E4[];
extern char lbl_7_data_C910[];
extern char lbl_7_data_CE38[];
extern char lbl_7_data_D408[];
extern char lbl_7_data_D480[];
extern char lbl_7_data_150F4[];
extern char lbl_7_data_15144[];
extern char lbl_7_data_15194[];
extern char lbl_7_data_151E4[];
extern char lbl_7_data_1524C[];
extern char lbl_7_data_152B4[];
extern char lbl_7_data_1531C[];
extern char lbl_7_data_15370[];
extern char lbl_7_data_153C4[];
extern char lbl_7_data_15418[];
extern char lbl_7_data_1546C[];
extern char lbl_7_data_154C0[];
extern char lbl_7_data_15514[];
extern char lbl_7_data_1556C[];
extern char lbl_7_data_155C4[];
extern char lbl_7_data_1561C[];
extern char lbl_7_data_15698[];
extern char lbl_7_data_15720[];
extern char lbl_7_data_157A0[];
extern char lbl_7_data_1581C[];
extern char lbl_7_data_158A8[];
extern char lbl_7_data_158E0[];
extern char lbl_7_data_15918[];
extern char lbl_7_data_15950[];
extern char lbl_7_data_1598C[];
extern char lbl_7_data_159C4[];
extern char lbl_7_data_159D4[];
extern char lbl_7_data_10060[];
extern char lbl_7_data_10558[];
extern char lbl_7_data_10858[];
extern char lbl_7_data_10978[];
extern char lbl_7_data_159E4[];
extern char lbl_7_data_15A04[];
extern char lbl_7_data_15A24[];
extern char lbl_7_data_15A48[];
extern char lbl_7_data_15A74[];
extern char lbl_7_data_15A9C[];
extern char lbl_7_data_15AF4[];
extern char lbl_7_data_15B50[];
extern char lbl_7_data_15BA8[];
extern char lbl_7_data_15C14[];
extern char lbl_7_data_15C70[];
extern char lbl_7_data_15CB0[];
extern char lbl_7_data_15CF4[];
extern char lbl_7_data_15D30[];
extern char lbl_7_data_15D70[];
extern char lbl_7_data_15DB8[];
extern char lbl_7_data_15DC8[];
extern char lbl_7_data_11428[];
extern char lbl_7_data_11698[];
extern char lbl_7_data_11770[];
extern char lbl_7_data_15DD8[];
extern char lbl_7_data_15E28[];
extern char lbl_7_data_15E84[];
extern char lbl_7_data_15EE8[];
extern char lbl_7_data_15F30[];
extern char lbl_7_data_15F80[];
extern char lbl_7_data_15FE8[];
extern char lbl_7_data_1606C[];
extern char lbl_7_data_160DC[];
extern char lbl_7_data_1614C[];
extern char lbl_7_data_161C0[];
extern char lbl_7_data_161FC[];
extern char lbl_7_data_16244[];
extern char lbl_7_data_16288[];
extern char lbl_7_data_162C4[];
extern char lbl_7_data_16304[];
extern char lbl_7_data_16314[];
extern char lbl_7_data_12748[];
extern char lbl_7_data_12910[];
extern char lbl_7_data_12958[];
extern char lbl_7_data_129B8[];
extern char lbl_7_data_16324[];
extern char lbl_7_data_16374[];
extern char lbl_7_data_163C4[];
extern char lbl_7_data_1641C[];
extern char lbl_7_data_16470[];
extern char lbl_7_data_164B8[];
extern char lbl_7_data_16510[];
extern char lbl_7_data_16588[];
extern char lbl_7_data_165F8[];
extern char lbl_7_data_16670[];
extern char lbl_7_data_16BBC[];
extern char lbl_7_data_16BD0[];
extern char lbl_7_data_16BE4[];
extern char lbl_7_data_16C00[];
extern char lbl_7_data_16C14[];
extern char lbl_7_data_16C28[];
extern char lbl_7_data_16C44[];
extern char lbl_7_data_16C64[];
extern char lbl_7_data_16C8C[];
extern char lbl_7_data_16CAC[];
extern char lbl_7_data_16CC4[];
extern char lbl_7_data_16CCC[];
extern char lbl_7_data_16CD4[];
extern char lbl_7_data_16CE0[];
extern char lbl_7_data_16CE8[];
extern char lbl_7_data_16CF0[];
extern char lbl_7_data_16CF8[];
extern char lbl_7_data_16D00[];
extern char lbl_7_data_16D0C[];
extern char lbl_7_data_16D14[];
extern char lbl_7_data_16D1C[];
extern char lbl_7_data_16D28[];
extern char lbl_7_data_16D38[];
extern char lbl_7_data_16D40[];
extern char lbl_7_data_16D4C[];
extern char lbl_7_data_16D54[];
extern const PalRo_lbl_7_rodata_0 lbl_7_rodata_0;
extern const f32 lbl_7_rodata_528;
extern const PalRo_lbl_7_rodata_52C lbl_7_rodata_52C;
extern const PalRo_lbl_7_rodata_5B4 lbl_7_rodata_5B4;

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_7_rodata_0 lbl_7_rodata_0 __attribute__((aligned(8))) = {
    0x00000000U,
    {(u8 *)&lbl_7_data_12E34, (u8 *)&rgn_lbl_7_data_12E6C, (u8 *)&lbl_7_data_12EA0, (u8 *)&lbl_7_data_12EDC, (u8 *)&lbl_7_data_12F20},
    0x00000000U,
    (u8 *)&lbl_7_data_12F5C,
    {0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {(u8 *)&lbl_7_data_12F6C, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F70, (u8 *)&lbl_7_data_12F78, (u8 *)&lbl_7_data_12FFC, (u8 *)&lbl_7_data_130A4, (u8 *)&lbl_7_data_13140, (u8 *)&lbl_7_data_131C8},
    {0x01, 0x25, 0x00, 0x00},
    {(u8 *)&lbl_7_data_1325C, (u8 *)&lbl_7_data_13294, (u8 *)&lbl_7_data_132D0, (u8 *)&lbl_7_data_13314, (u8 *)&lbl_7_data_13358, (u8 *)&lbl_7_data_13394, (u8 *)&lbl_7_data_133A4, (u8 *)&lbl_7_data_0, (u8 *)&lbl_7_data_2A0, (u8 *)&lbl_7_data_2E8, (u8 *)&lbl_7_data_348, (u8 *)&lbl_7_data_133B4, (u8 *)&lbl_7_data_133D0, (u8 *)&lbl_7_data_13438, (u8 *)&lbl_7_data_13438, (u8 *)&lbl_7_data_134A0, (u8 *)&lbl_7_data_13508, (u8 *)&lbl_7_data_13508, (u8 *)&lbl_7_data_13570, (u8 *)&lbl_7_data_135DC, (u8 *)&lbl_7_data_135DC, (u8 *)&lbl_7_data_13648, (u8 *)&lbl_7_data_136C8, (u8 *)&lbl_7_data_136C8, (u8 *)&lbl_7_data_13748, (u8 *)&lbl_7_data_137B0, (u8 *)&lbl_7_data_137B0, (u8 *)&lbl_7_data_13818, (u8 *)&lbl_7_data_13870, (u8 *)&lbl_7_data_138D4, (u8 *)&lbl_7_data_13938, (u8 *)&lbl_7_data_1399C},
    {0x02, 0x26, 0x00, 0x00},
    {(u8 *)&lbl_7_data_13A0C, (u8 *)&lbl_7_data_13A48, (u8 *)&lbl_7_data_13A88, (u8 *)&lbl_7_data_13AC8, (u8 *)&lbl_7_data_13B08, (u8 *)&lbl_7_data_13B48, (u8 *)&lbl_7_data_13B58, (u8 *)&lbl_7_data_A98, (u8 *)&lbl_7_data_C90, (u8 *)&lbl_7_data_CF0, (u8 *)&lbl_7_data_DC8, (u8 *)&lbl_7_data_13B68, (u8 *)&lbl_7_data_13B7C, (u8 *)&lbl_7_data_13B7C, (u8 *)&lbl_7_data_13B7C, (u8 *)&lbl_7_data_13BB0, (u8 *)&lbl_7_data_13BB0, (u8 *)&lbl_7_data_13BB0, (u8 *)&lbl_7_data_13BF4, (u8 *)&lbl_7_data_13BF4, (u8 *)&lbl_7_data_13BF4, (u8 *)&lbl_7_data_13C30, (u8 *)&lbl_7_data_13C30, (u8 *)&lbl_7_data_13C30, (u8 *)&lbl_7_data_13C5C, (u8 *)&lbl_7_data_13C5C, (u8 *)&lbl_7_data_13C5C, (u8 *)&lbl_7_data_13C88, (u8 *)&lbl_7_data_13CE0, (u8 *)&lbl_7_data_13D3C, (u8 *)&lbl_7_data_13DA8, (u8 *)&lbl_7_data_13E04},
    {0x03, 0x27, 0x00, 0x00},
    {(u8 *)&lbl_7_data_13E5C, (u8 *)&lbl_7_data_13E98, (u8 *)&lbl_7_data_13ED0, (u8 *)&lbl_7_data_13F10, (u8 *)&lbl_7_data_13F4C, (u8 *)&lbl_7_data_13F84, (u8 *)&lbl_7_data_13F94, (u8 *)&lbl_7_data_1FF8, (u8 *)&lbl_7_data_22C8, (u8 *)&lbl_7_data_2418, (u8 *)&lbl_7_data_25B0, (u8 *)&lbl_7_data_13B68, (u8 *)&lbl_7_data_13FA4, (u8 *)&lbl_7_data_13FA4, (u8 *)&lbl_7_data_13FA4, (u8 *)&lbl_7_data_13FBC, (u8 *)&lbl_7_data_13FBC, (u8 *)&lbl_7_data_13FBC, (u8 *)&lbl_7_data_13FDC, (u8 *)&lbl_7_data_13FDC, (u8 *)&lbl_7_data_13FDC, (u8 *)&lbl_7_data_13FF8, (u8 *)&lbl_7_data_13FF8, (u8 *)&lbl_7_data_13FF8, (u8 *)&lbl_7_data_1401C, (u8 *)&lbl_7_data_1401C, (u8 *)&lbl_7_data_1401C, (u8 *)&lbl_7_data_14040, (u8 *)&lbl_7_data_140AC, (u8 *)&lbl_7_data_14128, (u8 *)&lbl_7_data_141AC, (u8 *)&lbl_7_data_14220},
    {0x04, 0x28, 0x00, 0x00},
    {(u8 *)&lbl_7_data_14290, (u8 *)&lbl_7_data_142D0, (u8 *)&lbl_7_data_14314, (u8 *)&lbl_7_data_14350, (u8 *)&lbl_7_data_1438C, (u8 *)&lbl_7_data_143C8, (u8 *)&lbl_7_data_143D8, (u8 *)&lbl_7_data_6618, (u8 *)&lbl_7_data_6AB0, (u8 *)&lbl_7_data_6DB0, (u8 *)&lbl_7_data_6E40, (u8 *)&lbl_7_data_13B68, (u8 *)&lbl_7_data_143E8, (u8 *)&lbl_7_data_143E8, (u8 *)&lbl_7_data_143E8, (u8 *)&lbl_7_data_14438, (u8 *)&lbl_7_data_14438, (u8 *)&lbl_7_data_14438, (u8 *)&lbl_7_data_14494, (u8 *)&lbl_7_data_14494, (u8 *)&lbl_7_data_14494, (u8 *)&lbl_7_data_144F4, (u8 *)&lbl_7_data_144F4, (u8 *)&lbl_7_data_144F4, (u8 *)&lbl_7_data_14554, (u8 *)&lbl_7_data_14554, (u8 *)&lbl_7_data_14554, (u8 *)&lbl_7_data_145A0, (u8 *)&lbl_7_data_14608, (u8 *)&lbl_7_data_14680, (u8 *)&lbl_7_data_14704, (u8 *)&lbl_7_data_1476C},
    {0x05, 0x29, 0x00, 0x00},
    {(u8 *)&lbl_7_data_147E4, (u8 *)&lbl_7_data_14810, (u8 *)&lbl_7_data_1483C, (u8 *)&lbl_7_data_1486C, (u8 *)&lbl_7_data_148A4, (u8 *)&lbl_7_data_148D4, (u8 *)&lbl_7_data_148E4, (u8 *)&lbl_7_data_BBD8, (u8 *)&lbl_7_data_BE60, (u8 *)&lbl_7_data_BF38, (u8 *)&lbl_7_data_BFC8, (u8 *)&lbl_7_data_13B68, (u8 *)&lbl_7_data_148F4, (u8 *)&lbl_7_data_14944, (u8 *)&lbl_7_data_14994, (u8 *)&lbl_7_data_149E4, (u8 *)&lbl_7_data_14A3C, (u8 *)&lbl_7_data_14A94, (u8 *)&lbl_7_data_14AEC, (u8 *)&lbl_7_data_14B40, (u8 *)&lbl_7_data_14B94, (u8 *)&lbl_7_data_14BE8, (u8 *)&lbl_7_data_14C48, (u8 *)&lbl_7_data_14CA8, (u8 *)&lbl_7_data_14D08, (u8 *)&lbl_7_data_14D60, (u8 *)&lbl_7_data_14DB8, (u8 *)&lbl_7_data_14E10, (u8 *)&lbl_7_data_14E58, (u8 *)&lbl_7_data_14EA8, (u8 *)&lbl_7_data_14F1C, (u8 *)&lbl_7_data_14F68},
    {0x06, 0x2A, 0x00, 0x00},
    {(u8 *)&lbl_7_data_14FB4, (u8 *)&lbl_7_data_14FE8, (u8 *)&lbl_7_data_1501C, (u8 *)&lbl_7_data_15058, (u8 *)&lbl_7_data_15094, (u8 *)&lbl_7_data_150D4, (u8 *)&lbl_7_data_150E4, (u8 *)&lbl_7_data_C910, (u8 *)&lbl_7_data_CE38, (u8 *)&lbl_7_data_D408, (u8 *)&lbl_7_data_D480, (u8 *)&lbl_7_data_13B68, (u8 *)&lbl_7_data_150F4, (u8 *)&lbl_7_data_15144, (u8 *)&lbl_7_data_15194, (u8 *)&lbl_7_data_151E4, (u8 *)&lbl_7_data_1524C, (u8 *)&lbl_7_data_152B4, (u8 *)&lbl_7_data_1531C, (u8 *)&lbl_7_data_15370, (u8 *)&lbl_7_data_153C4, (u8 *)&lbl_7_data_15418, (u8 *)&lbl_7_data_1546C, (u8 *)&lbl_7_data_154C0, (u8 *)&lbl_7_data_15514, (u8 *)&lbl_7_data_1556C, (u8 *)&lbl_7_data_155C4, (u8 *)&lbl_7_data_1561C, (u8 *)&lbl_7_data_15698, (u8 *)&lbl_7_data_15720, (u8 *)&lbl_7_data_157A0, (u8 *)&lbl_7_data_1581C},
    {0x07, 0x2B, 0x00, 0x00},
    {(u8 *)&lbl_7_data_158A8, (u8 *)&lbl_7_data_158E0, (u8 *)&lbl_7_data_15918, (u8 *)&lbl_7_data_15950, (u8 *)&lbl_7_data_1598C, (u8 *)&lbl_7_data_159C4, (u8 *)&lbl_7_data_159D4, (u8 *)&lbl_7_data_10060, (u8 *)&lbl_7_data_10558, (u8 *)&lbl_7_data_10858, (u8 *)&lbl_7_data_10978, (u8 *)&lbl_7_data_13B68, (u8 *)&lbl_7_data_159E4, (u8 *)&lbl_7_data_159E4, (u8 *)&lbl_7_data_159E4, (u8 *)&lbl_7_data_15A04, (u8 *)&lbl_7_data_15A04, (u8 *)&lbl_7_data_15A04, (u8 *)&lbl_7_data_15A24, (u8 *)&lbl_7_data_15A24, (u8 *)&lbl_7_data_15A24, (u8 *)&lbl_7_data_15A48, (u8 *)&lbl_7_data_15A48, (u8 *)&lbl_7_data_15A48, (u8 *)&lbl_7_data_15A74, (u8 *)&lbl_7_data_15A74, (u8 *)&lbl_7_data_15A74, (u8 *)&lbl_7_data_15A9C, (u8 *)&lbl_7_data_15AF4, (u8 *)&lbl_7_data_15B50, (u8 *)&lbl_7_data_15BA8, (u8 *)&lbl_7_data_15C14},
    {0x08, 0x2C, 0x00, 0x00},
    {(u8 *)&lbl_7_data_15C70, (u8 *)&lbl_7_data_15CB0, (u8 *)&lbl_7_data_15CF4, (u8 *)&lbl_7_data_15D30, (u8 *)&lbl_7_data_15D70, (u8 *)&lbl_7_data_15DB8, (u8 *)&lbl_7_data_15DC8, (u8 *)&lbl_7_data_11428},
    0x00000000U,
    {(u8 *)&lbl_7_data_11698, (u8 *)&lbl_7_data_11770, (u8 *)&lbl_7_data_13B68, (u8 *)&lbl_7_data_15DD8, (u8 *)&lbl_7_data_15DD8, (u8 *)&lbl_7_data_15DD8, (u8 *)&lbl_7_data_15E28, (u8 *)&lbl_7_data_15E28, (u8 *)&lbl_7_data_15E28, (u8 *)&lbl_7_data_15E84, (u8 *)&lbl_7_data_15E84, (u8 *)&lbl_7_data_15E84, (u8 *)&lbl_7_data_15EE8, (u8 *)&lbl_7_data_15EE8, (u8 *)&lbl_7_data_15EE8, (u8 *)&lbl_7_data_15F30, (u8 *)&lbl_7_data_15F30, (u8 *)&lbl_7_data_15F30, (u8 *)&lbl_7_data_15F80, (u8 *)&lbl_7_data_15FE8, (u8 *)&lbl_7_data_1606C, (u8 *)&lbl_7_data_160DC, (u8 *)&lbl_7_data_1614C},
    {0x09, 0x2D, 0x00, 0x00},
    {(u8 *)&lbl_7_data_161C0, (u8 *)&lbl_7_data_161FC, (u8 *)&lbl_7_data_16244, (u8 *)&lbl_7_data_16288, (u8 *)&lbl_7_data_162C4, (u8 *)&lbl_7_data_16304, (u8 *)&lbl_7_data_16314, (u8 *)&lbl_7_data_12748, (u8 *)&lbl_7_data_12910, (u8 *)&lbl_7_data_12958, (u8 *)&lbl_7_data_129B8, (u8 *)&lbl_7_data_13B68, (u8 *)&lbl_7_data_16324, (u8 *)&lbl_7_data_16324, (u8 *)&lbl_7_data_16324, (u8 *)&lbl_7_data_16374, (u8 *)&lbl_7_data_16374, (u8 *)&lbl_7_data_16374, (u8 *)&lbl_7_data_163C4, (u8 *)&lbl_7_data_163C4, (u8 *)&lbl_7_data_163C4, (u8 *)&lbl_7_data_1641C, (u8 *)&lbl_7_data_1641C, (u8 *)&lbl_7_data_1641C, (u8 *)&lbl_7_data_16470, (u8 *)&lbl_7_data_16470, (u8 *)&lbl_7_data_16470, (u8 *)&lbl_7_data_164B8, (u8 *)&lbl_7_data_16510, (u8 *)&lbl_7_data_16588, (u8 *)&lbl_7_data_165F8, (u8 *)&lbl_7_data_16670}
};
#pragma explicit_zero_data reset
#endif

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_7_rodata_528 __attribute__((aligned(8))) = 0.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_7_rodata_52C lbl_7_rodata_52C __attribute__((aligned(4))) = {
    1.0f,
    {0x00, 0x0F, 0x00, 0x19, 0x00, 0x23, 0x00, 0x0F, 0x00, 0x19, 0x00, 0x23, 0x00, 0x0F, 0x00, 0x19, 0x00, 0x23, 0x00, 0x14, 0x00, 0x19, 0x00, 0x23, 0x00, 0x14, 0x00, 0x19, 0x00, 0x23, 0x00, 0x19, 0x00, 0x1E, 0x00, 0x28, 0x00, 0x19, 0x00, 0x1E, 0x00, 0x28, 0x00, 0x1E, 0x00, 0x23, 0x00, 0x2D, 0x00, 0x1E, 0x00, 0x23, 0x00, 0x2D, 0x00, 0x00, 0x00, 0x1F, 0x00, 0x10, 0x00, 0x47, 0x00, 0x1D, 0x00, 0x0A, 0x00, 0x48, 0x00, 0x1E, 0x00, 0x03, 0x00, 0x42, 0x00, 0x23, 0x00, 0x02, 0x00, 0x3B, 0x00, 0x2A, 0x00, 0x07, 0x00, 0x37, 0x00, 0x21, 0x00, 0x15, 0x00, 0x3F, 0x00, 0x1B, 0x00, 0x05, 0x00, 0x33, 0x00, 0x28, 0x00, 0x0F, 0x00, 0x44, 0x00, 0x2B, 0x00, 0x04, 0x00, 0x38, 0x00, 0x00, 0x00, 0x28, 0x00, 0x24, 0x00, 0x27, 0x00, 0x1F, 0x00, 0x20, 0x00, 0x23, 0x00, 0x21, 0x00, 0x25, 0x00, 0x26, 0x00, 0x00}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_7_rodata_5B4 lbl_7_rodata_5B4 __attribute__((aligned(4))) = {
    0.5f,
    {(u8 *)&lbl_7_data_16BBC, (u8 *)&lbl_7_data_16BD0, (u8 *)&lbl_7_data_16BE4, (u8 *)&lbl_7_data_16C00, (u8 *)&lbl_7_data_16C14, (u8 *)&lbl_7_data_16C28, (u8 *)&lbl_7_data_16C44, (u8 *)&lbl_7_data_16C64, (u8 *)&lbl_7_data_16C8C, (u8 *)&lbl_7_data_16CAC},
    {0.0f, 0.0f, -8.5f, 0.0f, 0.0f, 0.0f},
    {0x000000FFU, 0x00000001U, 0x00000002U, 0x00000003U, 0x00000004U, 0x00000005U, 0x00000006U, 0x00000007U, 0x00000008U, 0x00000009U},
    {0.0f, 0.0f, 0.800000012f, 0.0f},
    {(u8 *)&lbl_7_data_16CC4, (u8 *)&lbl_7_data_16CCC, (u8 *)&lbl_7_data_16CD4, (u8 *)&lbl_7_data_16CE0, (u8 *)&lbl_7_data_16CE8},
    {224.0f, 416.0f, 0.0f, 184.0f, 320.0f, 456.0f},
    {(u8 *)&lbl_7_data_16CF0, (u8 *)&lbl_7_data_16CF8, (u8 *)&lbl_7_data_16D00, (u8 *)&lbl_7_data_16CF0, (u8 *)&lbl_7_data_16D0C, (u8 *)&lbl_7_data_16D14, (u8 *)&lbl_7_data_16CF0, (u8 *)&lbl_7_data_16D1C, (u8 *)&lbl_7_data_16D28, (u8 *)&lbl_7_data_16CF0, (u8 *)&lbl_7_data_16D38, (u8 *)&lbl_7_data_16D40, (u8 *)&lbl_7_data_16D4C, (u8 *)&lbl_7_data_16D1C, (u8 *)&lbl_7_data_16D54},
    {0xFF, 0xFF, 0x00, 0x00},
    {167.0f, 38.0f, 90.0f, -8.5f, 0.300000012f, 320.0f, 240.0f, 640.0f, 480.0f, 220.0f, 55.0f, 1.77777779f, 0.100000001f, 90000.0f, 1.33333337f, 0.800000012f, 8.0f, 1.16666663f, 200.0f, 2.0f, 0.75f, 250.0f, 0.25f, 65536.0f, 30.0f, 40.0f, 15.0f, 600.0f, 356.0f, 80.0f, 100.0f, 82.0f, 0.833333313f, 16.0f, 328.0f, 345.0f, 0.00300000003f, 16384.0f, 60.0f, 365.0f, 0.0f, 176.0f, -0.0f, 176.0f, 0.0f, 0.00200000009f, 0.00400000019f, -1.0f, 0.583333313f, 0.0900000036f, 7.0f, 104.0f},
    {0xFF, 0xFF, 0xFF, 0x00},
    {224.0f, 136.0f, 0.00999999978f, 0.0299999993f, 0.0399999991f, 1.16216218f, 197.0f, 58.0f, 372.0f, 9.99999975e-05f, 12.0f, 22.0f, 9.0f, 14.0f, 450.0f},
    {0x0000BA17U, 0x0000BA18U, 0x0000BA19U},
    {(u8 *)&lbl_7_data_16CF0, (u8 *)&lbl_7_data_16CF8, (u8 *)&lbl_7_data_16D00, (u8 *)&lbl_7_data_16CF0, (u8 *)&lbl_7_data_16D0C, (u8 *)&lbl_7_data_16D14, (u8 *)&lbl_7_data_16CF0, (u8 *)&lbl_7_data_16D1C, (u8 *)&lbl_7_data_16D28, (u8 *)&lbl_7_data_16CF0, (u8 *)&lbl_7_data_16D38, (u8 *)&lbl_7_data_16D40, (u8 *)&lbl_7_data_16D4C, (u8 *)&lbl_7_data_16D1C, (u8 *)&lbl_7_data_16D54},
    {10.0f, 9.99999997e-07f, 3.0f, 45.0f, 1.10000002f, 188.0f, 214.0f, 8.99999975e-07f, 390.0f, 0.400000006f, 13.0f, 20.0f, 8.00000009e-07f, 6.99999987e-07f, 27.0f}
};
#pragma explicit_zero_data reset


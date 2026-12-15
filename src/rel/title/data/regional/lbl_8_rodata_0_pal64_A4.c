/* PAL (GFZP01) window fragment of lbl_8_rodata_0.c: PAL .rodata 0xA0-0xC0 (the PAL objects are 4 mod 8 from 0xA4 on, so the window starts and ends 8-aligned).
   USA names keep their USA definitions (five of them sit 4 mod 8 here, USA lbl_8_rodata_B0 is PAL 0xA4); the two PAL-only words at 0xB8 and 0xBC are rgn_ constants.
   Anchor: lbl_8_rodata_A4 (PAL 0xA0). USA does not build this file. */
#include "types.h"

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_8_rodata_A4 __attribute__((aligned(4))) = 180.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_8_rodata_B0 __attribute__((aligned(4))) = 0xFFFFFFFFU;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_8_rodata_B4 __attribute__((aligned(4))) = 500.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_8_rodata_B8 __attribute__((aligned(4))) = 400.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_8_rodata_BC __attribute__((aligned(4))) = 0.0799999982f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_8_rodata_C0 __attribute__((aligned(4))) = 0xFFFFFFFFU;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 rgn_lbl_8_rodata_B8 __attribute__((aligned(4))) = 0x44160000U;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 rgn_lbl_8_rodata_BC __attribute__((aligned(4))) = 0x43AF0000U;
#pragma explicit_zero_data reset

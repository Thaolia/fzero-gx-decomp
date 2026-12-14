#include "types.h"

extern u8 lbl_16_bss_860C0[8];
extern u16 lbl_16_bss_860B8[4];
extern u8 lbl_16_bss_B0B8[503808];
extern u32 lbl_16_bss_B0B4;
extern u16 lbl_16_bss_B0B2;
extern s16 lbl_16_bss_B060[41];
extern u8 lbl_16_bss_220[44608];
extern u32 lbl_16_bss_21C;
extern u8 lbl_16_bss_2B198[4];

/* Storage extent is known; element/field types are not recovered. */
__declspec(section ".data") u8 lbl_16_bss_860C0[8] __attribute__((aligned(4)));

__declspec(section ".data") u16 lbl_16_bss_860B8[4] __attribute__((aligned(4)));

/* Storage extent is known; element/field types are not recovered. */
__declspec(section ".data") u8 lbl_16_bss_B0B8[503808] __attribute__((aligned(4)));

__declspec(section ".data") u32 lbl_16_bss_B0B4 __attribute__((aligned(4)));

__declspec(section ".data") u16 lbl_16_bss_B0B2 __attribute__((aligned(2)));

__declspec(section ".data") s16 lbl_16_bss_B060[41] __attribute__((aligned(4)));

__declspec(section ".data") u8 lbl_16_bss_220[44608] __attribute__((aligned(4)));

__declspec(section ".data") u32 lbl_16_bss_21C __attribute__((aligned(4)));

/* PAL scaffold: the 4 bytes in front of lbl_16_bss_21C, so that the compiled .bss starts at the 8-aligned PAL address 0x2B198 */
__declspec(section ".data") u8 lbl_16_bss_2B198[4] __attribute__((aligned(8)));

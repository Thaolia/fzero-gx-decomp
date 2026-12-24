/* GFZJ01 layout of rel/customize/data/lbl_3_bss_24370.c: the Japanese values and object order differ from USA. */
#include "types.h"
#include "rel/customize/customize_callback.h"

extern u8 lbl_3_bss_243A8[28];

#ifdef __MWERKS__
extern u8 lbl_3_bss_24370[12];
extern u8 lbl_3_bss_2437C[40];
#else
/* The port runs the USA text on these two: it stores a CustomizeCallback (two pointers, 24 bytes on LP64) at
 * lbl_3_bss_24370 and reaches lbl_3_bss_2437C[0x28] (_prolog.c, fn_3_368C), so the host objects take the USA sizes.
 * In the retail JP layout byte 0x28 is the first byte of lbl_3_bss_243A8. */
extern u8 lbl_3_bss_2437C[44];
#endif

__declspec(section ".data") u8 lbl_3_bss_243A8[28] __attribute__((aligned(4)));

#ifdef __MWERKS__
__declspec(section ".data") u8 lbl_3_bss_2437C[40] __attribute__((aligned(4)));

__declspec(section ".data") u8 lbl_3_bss_24370[12] __attribute__((aligned(8)));
#else
u8 lbl_3_bss_2437C[44] __attribute__((aligned(4)));

CustomizeCallback lbl_3_bss_24370 __attribute__((aligned(16)));
#endif

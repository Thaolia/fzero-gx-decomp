#ifndef REL_MAIN_REL_SEL_STATIC_DISP_B_BSS_H
#define REL_MAIN_REL_SEL_STATIC_DISP_B_BSS_H

#include "types.h"

/* Hand-owned: the PAL/JP copies of sel_static_disp_b.c (sel_static_disp_b_regional.c) reach the retail .bss run
 * 0x8E428..0x8E443 as one record off lbl_1_bss_8E428 (sel_static_disp.h: Obj_1_bss_8E428), which is how retail
 * addresses it under MWCC. The USA host (sel_static_disp_b.c) defines the run as a pointer and six separate words,
 * so outside MWCC the copies name the object each access reaches. The aliases are asm labels of the USA names:
 * sel_static_disp.h declares lbl_1_bss_8E428 with another type in the same unit. */
#ifndef __MWERKS__
extern u8 *fzgx_sel_8E428 __asm__("lbl_1_bss_8E428");
extern u32 fzgx_sel_8E42C __asm__("lbl_1_bss_8E42C");
extern u32 fzgx_sel_8E430 __asm__("lbl_1_bss_8E430");
extern u32 fzgx_sel_8E434 __asm__("lbl_1_bss_8E434");
extern u32 fzgx_sel_8E438 __asm__("lbl_1_bss_8E438");
extern u32 fzgx_sel_8E43C __asm__("lbl_1_bss_8E43C");
extern u32 fzgx_sel_8E440 __asm__("lbl_1_bss_8E440");
#endif

#endif

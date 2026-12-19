/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x1000..0x1018 of title, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { u8 *m0[6]; } PalRo_fzgx_tab_8_1000;
#ifdef __MWERKS__
typedef char PalRo_fzgx_tab_8_1000_size[(sizeof(PalRo_fzgx_tab_8_1000) == 24) ? 1 : -1];
#endif

extern char lbl_8_data_13AE8[];
extern char lbl_8_data_13B00[];
extern char lbl_8_data_13B1C[];
extern char lbl_8_data_13B38[];
extern char lbl_8_data_13B50[];
extern char lbl_8_data_A2C8[];
extern const PalRo_fzgx_tab_8_1000 fzgx_tab_8_1000;

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_fzgx_tab_8_1000 fzgx_tab_8_1000 __attribute__((aligned(8))) = {
    {(u8 *)&lbl_8_data_13AE8, (u8 *)&lbl_8_data_13B00, (u8 *)&lbl_8_data_13B1C, (u8 *)&lbl_8_data_13B38, (u8 *)&lbl_8_data_13B50, (u8 *)&lbl_8_data_A2C8}
};
#pragma explicit_zero_data reset


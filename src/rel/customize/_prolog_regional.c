/* Previously matched Japan/PAL units of _prolog.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/main_rel/game_mode.h"
#ifdef __MWERKS__
extern s16 lbl_1_bss_96A;
#endif

/* fzgx:begin fn_3_33A0 */
extern void fn_1_131004(void);
extern uptr fn_1_435C(uptr value);
extern void fn_1_426C(u32 value);
extern void fn_1_47F74(int value);

extern u32 lbl_3_data_BC[2];





void fn_3_33A0(void) {
    fn_1_131004();
    if (*(s32 *)lbl_3_data_BC != -1) {
        fn_1_435C(lbl_3_bss_20850);
        fn_1_426C(lbl_3_data_BC[0]);
        lbl_3_data_BC[0] = (u32)-1;
    }
    if (*(u32 *)(*(u16 (*)[24])&lbl_3_bss_F0) & ((u32)1 << 31)) {
        fn_1_47F74(0x85);
        fn_1_47F74(0xa1);
    }
    *(u32 *)(*(u16 (*)[24])&lbl_3_bss_F0) &= 0x02ffffff;
}
/* fzgx:end fn_3_33A0 */

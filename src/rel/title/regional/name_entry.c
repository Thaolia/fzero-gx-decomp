/* PAL (GFZP01) regional copy of rel/title/name_entry.c: the USA source with the values the PAL retail object carries (assert line numbers,
   masks, data layout). USA does not build this file. */
#include "types.h"
#include "rel/title/globals.h"
#include "rel/title/name_entry.h"
#include "rel/main_rel/game_mode.h"
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern void fn_1_412A0(u32);
extern u32 fn_1_426C(u32);
extern uptr fn_1_435C(uptr);
extern void fn_1_46B4(int, void *, const char *, int);
extern void fn_1_48140(int);
extern u32 fn_1_A8F78(void);
extern u8 lbl_8_bss_554;
extern char *strcpy(char *, const char *);
extern u8 lbl_8_bss_555;

/* fzgx:begin fn_8_FF9C */
struct fn_8_FF9C_lbl_8_bss_550 {
    Obj_8_bss_550_Target *unk_0;
};
struct fn_8_FF9C_lbl_801A6410 {
    u32 unk_0;
};

extern struct fn_8_FF9C_lbl_801A6410 lbl_801A6410;

void fn_8_FF9C(void) {
    u32 v1;
    lbl_8_bss_554 = 1;
    fn_1_435C((*(struct fn_8_FF9C_lbl_8_bss_550 *)&lbl_8_bss_550).unk_0->unk_4);
    fn_1_426C((*(struct fn_8_FF9C_lbl_8_bss_550 *)&lbl_8_bss_550).unk_0->unk_18);
    fn_1_A8F78();
    fn_1_48140(143);
    if (lbl_1_bss_960 != 1) {
    if (lbl_1_bss_960 != 3) {
    v1 = 1;
    fn_1_412A0(v1);
    v1 = 154;
    fn_1_48140(v1);
    }
    v1 = 158;
    fn_1_48140(v1);
    }
    fn_1_435C((*(struct fn_8_FF9C_lbl_8_bss_550 *)&lbl_8_bss_550).unk_0->unk_8);
    fn_1_426C((*(struct fn_8_FF9C_lbl_8_bss_550 *)&lbl_8_bss_550).unk_0->unk_1C);
    fn_1_46B4(lbl_801A6410.unk_0, (void *)(*(struct fn_8_FF9C_lbl_8_bss_550 *)&lbl_8_bss_550).unk_0, (const char *)&lbl_8_data_A288, 1482);
    (*(struct fn_8_FF9C_lbl_8_bss_550 *)&lbl_8_bss_550).unk_0 = 0;
}
/* fzgx:end fn_8_FF9C */

/* fzgx:begin fn_8_10084 */
struct fn_8_10084_lbl_8_bss_550 {
    Obj_8_bss_550_Target *unk_0;
};

void fn_8_10084(char *arg0) {
    strcpy(arg0, (const char *)&(*(struct fn_8_10084_lbl_8_bss_550 *)&lbl_8_bss_550).unk_0->unk_28);
}
/* fzgx:end fn_8_10084 */

/* fzgx:begin fn_8_100B4 */
void fn_8_100B4(void) {
    lbl_8_bss_555 = 1;
}
/* fzgx:end fn_8_100B4 */

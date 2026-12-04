#include "types.h"
/* lbl_1_bss_6C7A4 is the ObjPutState objput.c defines: globals.h's retail-layout view is renamed away */
#define lbl_1_bss_6C7A4 globals_h_lbl_1_bss_6C7A4
#include "rel/main_rel/globals.h"
#include "rel/main_rel/objput.h"
#undef lbl_1_bss_6C7A4
#include "rel/main_rel/objput_node.h"
extern ObjPutState lbl_1_bss_6C7A4;

extern u32 lbl_1_bss_6C79C;
extern void fn_80037D40(u8, u8);

/* the module heap handle is a 32-bit value, not a pointer; the callbacks are fn_1_56664/fn_1_566A0 of objput.c */
extern u32 lbl_801A6410;
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);

/* fzgx:begin fn_1_56664 */
// Register the object-put callback using the shared object table and command ID.
void *fn_1_56664(s32 size) {
    return fn_1_45D0(lbl_801A6410, size, lbl_1_data_1C650, 0x4f9);
}
/* fzgx:end fn_1_56664 */

/* fzgx:begin fn_1_566A0 */
// Register the object with its data label and resource identifier.
void fn_1_566A0(void *arg) {
    fn_1_46B4(lbl_801A6410, arg, lbl_1_data_1C650, 0x501);
}
/* fzgx:end fn_1_566A0 */

/* fzgx:begin fn_1_566DC */
u32 fn_1_566DC(void) {
    return lbl_1_bss_6C79C;
}
/* fzgx:end fn_1_566DC */

/* fzgx:begin fn_1_566EC */
void fn_1_566EC(int arg0, u8 arg1) {
    lbl_1_bss_6C7A4.dstAlphaEnable = arg0;
    lbl_1_bss_6C7A4.dstAlpha = arg1;
    fn_80037D40(arg0, arg1);
}
/* fzgx:end fn_1_566EC */

/* fzgx:begin fn_1_56724 */
// fn_1_56724: returns a constant.
int fn_1_56724(void) {
    return 1;
}
/* fzgx:end fn_1_56724 */

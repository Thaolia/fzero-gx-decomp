/* Previously matched Japan/PAL units of driver.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/rob_object.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/driver.h"
#include "rel/main_rel/prog.h"
#include "psvec.h"
#include "rel/main_rel/driver_model.h"
#include "rel/main_rel/car.h"
#include "dolphin/hw_regs.h"
#include "runtime/va_list.h"

















typedef void (*VIRetraceCallback)(u32 retraceCount);

extern VIRetraceCallback fn_8001A78C(VIRetraceCallback callback);
extern VIRetraceCallback fn_8001A7D0(VIRetraceCallback callback);
extern void fn_1_3920(void);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_A8F40(u8 arg0);
extern void fn_1_A9420(u8 value);
extern s32 fn_8008077C(char *buf, const char *format, __va_list args);
extern int fn_1_A948C(const char *str);
#ifdef __MWERKS__
extern void fn_1_49514(u32 *value);
#endif
extern void fn_1_A943C(u32 arg0, u32 arg1);
extern void fn_1_A9464(u16 arg0, u16 arg1);
extern void fn_1_A942C(u8 value);
extern void fn_1_A96BC(void);

/* fzgx:begin fn_1_A8D4C */
u32 lbl_1_bss_6F640;

void fn_1_A8D4C(u32 retraceCount) {
    lbl_1_bss_6F640 += 1;
}
/* fzgx:end fn_1_A8D4C */

/* fzgx:begin fn_1_A8D64 */
void fn_1_A8D64(u32 retraceCount) {
    fn_1_3920();
}
/* fzgx:end fn_1_A8D64 */

/* fzgx:begin fn_1_A8D84 */
void fn_1_A8D84(void) {
    lbl_1_bss_6F640 = 0;
    fn_8001A78C(fn_1_A8D4C);
    fn_8001A7D0(fn_1_A8D64);
}
/* fzgx:end fn_1_A8D84 */

/* fzgx:begin fn_1_A8DC4 */
// Returns the current driver state handle.
u32 fn_1_A8DC4(void) {
    return lbl_1_bss_6F640;
}
/* fzgx:end fn_1_A8DC4 */

/* fzgx:begin fn_1_A8DD4 */
void fn_1_A8DD4(const char *format, ...) {
    char buffer[0x200];
    __va_list args;

    fn_1_A9420(0);
    fzgx_va_start(args, format);
    fn_8008077C(buffer, format, args);
    fn_1_A948C(buffer);
}
/* fzgx:end fn_1_A8DD4 */

/* fzgx:begin fn_1_A8E78 */
// fn_1_A8E78: Take an argument, call fn_1_A9420(0), then fn_1_A948C with original arg.

void fn_1_A8E78(const char *arg) {
    fn_1_A9420(0);
    fn_1_A948C(arg);
}
/* fzgx:end fn_1_A8E78 */

/* fzgx:begin fn_1_A8EB0 */
void fn_1_A8EB0(int arg0, int arg1) {
    fn_1_A9420(0);
    fn_1_A943C(arg0, arg1);
}
/* fzgx:end fn_1_A8EB0 */

/* fzgx:begin fn_1_A8EF8 */
// Reset the current selection before applying the two provided values.
void fn_1_A8EF8(u16 arg0, u16 arg1) {
    fn_1_A9420(0);
    fn_1_A9464(arg0, arg1);
}
/* fzgx:end fn_1_A8EF8 */

/* fzgx:begin fn_1_A8F40 */
// Reset the mode before forwarding the supplied value.
void fn_1_A8F40(u8 arg0) {
    fn_1_A9420(0);
    fn_1_A942C(arg0);
}
/* fzgx:end fn_1_A8F40 */

/* fzgx:begin fn_1_A8F78 */
void fn_1_A8F78(void) {
    fn_1_A9420(0);
    fn_1_A96BC();
}
/* fzgx:end fn_1_A8F78 */

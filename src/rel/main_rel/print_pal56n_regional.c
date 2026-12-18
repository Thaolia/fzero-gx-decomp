/* PAL (GFZP01) regional fragments of rel/main_rel/print.c: the self-contained USA blocks (their own includes and declarations) of functions whose PAL retail code is the same;
   symbol names are PAL's. USA does not build this file. */

/* fzgx:begin fn_1_A96FC noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/game_mode.h"

#ifndef DRIVER_C_PROLOGUE
typedef struct RelModule {
    void *module;
    void *bss;
} RelModule;
#endif

extern u32 fn_1_451C(void);
extern int sprintf(char *buffer, const char *format, ...);
extern void fn_1_A5AA0(const char *path, RelModule *rel);
extern void fn_1_A5C98(RelModule *rel);

char *lbl_1_data_35A70[18] = {
    "advertise", "sel", "", "option", "test", "customize", "car_colchg", "acsetup", "movie",
    "story", "title", "testmode", "replay", "pilotpoint", "winning", "profile", "interview", "",
};

u32 lbl_1_bss_71670;
RelModule lbl_1_bss_71674;
void (*lbl_1_bss_7167C)(void);
void (*lbl_1_bss_71680)(void);
void (*lbl_1_bss_71684)(void);
void (*lbl_1_bss_71688)(void);
void (*lbl_1_bss_7168C)(void);

// Initialize the driver state and format its startup data.
void fn_1_A96FC(void) {
    char buffer[0x48];

    lbl_1_bss_71670 = fn_1_451C();
    sprintf(buffer, "fzp.%s.rel", lbl_1_data_35A70[lbl_1_bss_960]);
    fn_1_A5AA0(buffer, &lbl_1_bss_71674);
}
/* fzgx:end fn_1_A96FC */

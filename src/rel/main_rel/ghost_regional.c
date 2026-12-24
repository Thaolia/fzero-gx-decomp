/* Previously matched Japan/PAL units of ghost.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ghost_state.h"
#include "rel/main_rel/ghost.h"
#include "game/main_rel/car_types.h"
#ifndef __MWERKS__
/* ghost_state.h: ghost.c's .bss block is one object, lbl_1_bss_7B180 */
#include "rel/main_rel/ghost_state.h"
#include "rel/main_rel/game_mode.h"
#endif

#ifdef __MWERKS__
extern u8 lbl_1_bss_7EA00[56];
#else
#define lbl_1_bss_7EA00 (*(u8 (*)[56])&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7B19C[2];
#else
#define lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern s32 lbl_1_bss_7B198;
#else
#define lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7EA38[159];
#else
#define lbl_1_bss_7EA38 (*(u32 (*)[159])&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C848[2];
#else
#define lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C948;
#else
#define lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7B190[2];
#else
#define lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7ED58[158];
#else
#define lbl_1_bss_7ED58 (*(u32 (*)[158])&GHOST_BSS.unk_3BD8)
#endif

#ifdef __MWERKS__
extern u32 lbl_1_bss_7C914[13];
#else
#define lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif

/* fzgx:begin fn_1_F1B78 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_F1B78(u32 value) {
    lbl_1_bss_7C848[0] = value;
}
#endif
/* fzgx:end fn_1_F1B78 */

/* fzgx:begin fn_1_F1B94 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */


typedef unsigned char u8;
typedef unsigned short u16;


typedef float f32;





extern u8 *fn_1_3F0D8(u32 index, f32 *value, u8 *flag);
u32 fn_1_F1B94(void) {
f32 a;
u8 b;
u8 *base = (u8 *)&lbl_1_bss_7B180;
u8 *rec;
u32 result;
u8 *cur;
u32 t0;
u32 t1;
if (lbl_1_bss_960 == 9) {
if (*(s32 *)(base + GHOST_OFS(unk_16C8)) >= 0) {
rec = fn_1_3F0D8(0, &a, &b);
cur = *(u8 **)(base + GHOST_OFS(unk_16B4));
result = 1;
t0 = rec[LAYOUT_OFFSETOF(CarProgress, unk_1D8.min)] * 60000 + rec[LAYOUT_OFFSETOF(CarProgress, unk_1D8.sec)] * 1000 + *(u16 *)(rec + LAYOUT_OFFSETOF(CarProgress, unk_1D8.ms));
t1 = cur[0x24] * 60000 + cur[0x25] * 1000 + *(u16 *)(cur + 0x26);
if (t0 >= t1) {
result = 3;
}
return result;
}
return 0;
}
return *(base + GHOST_OFS(unk_174C));
}
#endif
/* fzgx:end fn_1_F1B94 */

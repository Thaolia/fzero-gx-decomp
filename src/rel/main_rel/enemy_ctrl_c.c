#include "types.h"
#include "rel/main_rel/game_task.h"
#include "game/main_rel/car_types.h"
#include "fzgx_interior.h"
#include "fzgx_endian.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/globals.h"

#include "rel/main_rel/enemy_ctrl.h"
#include "font.h"
#include "dolphin/hw_regs.h"
#include "lc_mtx.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/data_str_at.h"

#ifndef __MWERKS__
FZGX_OWNER(lbl_1_data_3D928);
FZGX_OWNER(lbl_1_data_3DA2C);
#endif

/* _prologue */
typedef signed short s16;

/* _prologue */
typedef unsigned short u16;

/* _prologue */
typedef unsigned char u8;

/* _prologue */
typedef float f32;

/* _prologue */
typedef struct {
    u32 flags;
    f32 steer;
    f32 unk_8;
    f32 throttle;
    f32 unk_10;
    f32 unk_14;
    f32 target;
    f32 lateral;
    f32 prev_lateral;
    f32 unk_24;
    u8 state;
    u8 next_state;
    u8 rival;
    u8 zone;
    u8 state_timer;
    u8 unk_2D;
    u8 unk_2E;
    u8 timer;
    u8 blink;
    u8 lane;
    u8 pad_32[2];
    u8 unk_34;
    u8 spin_timer;
    u8 zone_type;
    u8 start_delay;
    u8 param;
    u8 cooldown;
    u8 unk_3A;
    u8 pad_3B;
    u32 unk_3C;
    u8 pad_40[4];
    f32 last_pos;
} CpuBlock;

/* _prologue */
#include "fzgx_layout.h"
typedef struct {
    u32 flags;
    s16 id;
    u8 pad_6[0x16];
    f32 unk_1C;
    u8 pad_20[0x5C];
    f32 pos[3];
    u8 pad_88[0x64];
    f32 mtx[3][4];
    u8 pad_11C[0x60];
    f32 unk_17C;
    u8 pad_180[4];
    f32 speed;
    u8 pad_188[2];
    u8 unk_18A;
    u8 pad_18B[0x31];
    f32 unk_1BC[3];
    u8 pad_1C8[0x2BC];
    CpuBlock *ai;
#if FZGX_RETAIL_LAYOUT
    u8 pad_488[0x620 - 0x488];
#else
    u8 pad_490[0x640 - 0x490]; /* CarBody's size when pointers are 8 bytes */
#endif
} Machine;
#if !FZGX_RETAIL_LAYOUT
_Static_assert(sizeof(Machine) == sizeof(CarBody), "Machine view size");
_Static_assert(__builtin_offsetof(Machine, ai) == __builtin_offsetof(CarBody, unk_484), "Machine.ai");
#endif

/* _prologue */
struct Sig_fn_8003432C_fn_8003432C_Arg2 {
    u32 unk_0;
};

/* _prologue */
struct Sig_GXPeekZ_GXPeekZ_Arg2 {
    u32 unk_0;
};

/* _prologue */
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

/* fn_1_C742C */
typedef signed char s8;

/* fn_1_D0E74 */
struct fn_1_D0E74_lbl_1_data_3D648 {
    u8 pad_0[0x4];
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u8 pad_A[0x16];
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
    u8 unk_23;
};

extern void DCInvalidateRange(void *addr, u32 nBytes);
extern u32 GXPeekZ(u32, u32, struct Sig_GXPeekZ_GXPeekZ_Arg2 *);
extern void GXPokeAlphaRead(u32 arg0);
extern void OSReport(const char *msg, ...);
extern s16 fn_1_12C7B8(s16 arg);
extern s16 fn_1_12C930(s16 arg0);
/* The result is an int for its callers: fn_1_CA2A4 and fn_1_CA690 use r3 as it is (no clrlwi), and face.c and
 * accessory.c declare u32 too. Retail's body (lbz, blr) fits both types. game.c still defines it as u8. */
extern u32 fn_1_3F7E0(void);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern s8 fn_1_86690(s8 index);
extern void *fn_1_868C0(s8 index);
extern u16 fn_1_A5DB0(void);
extern void fn_1_A9868(void);
extern void fn_1_A9B70(s16 x, s16 y, s16 w, s16 h, GXColor color);
extern void fn_1_A9FFC(s16 x, s16 y, s16 w, s16 h, GXColor color);
extern void fn_1_AA538(void);
/* The result is signed for its caller: fn_1_C8294 tests it with cmpwi. face.c defines it as u32 (lwz, blr fits both). */
extern s32 fn_1_D2D38(void);
extern void fn_80006E10(const char *path);
extern void fn_8003432C(u16 x, u16 y, u32 *color);
extern void *fn_80071100(void *arg0, void *arg1, void *arg2);
extern int lbl_801A6410;
extern int sprintf(char *s, const char *format, ...);

u32 fn_1_D0D88(void);
u16* fn_1_D0D98(void);
u8* fn_1_D0DA8(void);
u8* fn_1_D0DB8(void);
u8* fn_1_D0DC8(void);
u8* fn_1_D0DD8(void);
u8* fn_1_D0DE8(void);
u16* fn_1_D0DF8(void);
u8* fn_1_D0E08(void);
u16* fn_1_D0E18(void);
Obj_1_data_3D648* fn_1_D0E28(void);
u8* fn_1_D0E34(void);
u8* fn_1_D0E44(void);
u8* fn_1_D0E54(void);
u8* fn_1_D0E64(void);
void fn_1_D0E74(void);
void fn_1_D0F60(void);

Obj_1_data_3D648 lbl_1_data_3D648 = {
    0, 320, 240, 240, {0}, 25, 25, 6, 100, 100, {0}, 0xFF000000, 0, 0, 0, 0, {0}
};

/* fzgx:begin fn_1_D0D88 */
u32 fn_1_D0D88(void) {
    return lbl_1_data_3D648.unk_0;
}
/* fzgx:end fn_1_D0D88 */

/* fzgx:begin fn_1_D0D98 */
u16* fn_1_D0D98(void) {
    return &lbl_1_data_3D648.unk_4;
}
/* fzgx:end fn_1_D0D98 */

/* fzgx:begin fn_1_D0DA8 */
// Return the address of the object's 16-bit field at offset 0x6.

u8* fn_1_D0DA8(void) {
    return (u8*)&lbl_1_data_3D648.unk_6;
}
/* fzgx:end fn_1_D0DA8 */

/* fzgx:begin fn_1_D0DB8 */
// Returns the byte address of the object's field at offset 0x8.

u8* fn_1_D0DB8(void) {
    return (u8*)&lbl_1_data_3D648.unk_8;
}
/* fzgx:end fn_1_D0DB8 */

/* fzgx:begin fn_1_D0DC8 */
u8* fn_1_D0DC8(void) {
    return (u8*)&lbl_1_data_3D648 + 0xc;
}
/* fzgx:end fn_1_D0DC8 */

/* fzgx:begin fn_1_D0DD8 */
// Return the address of the enemy-control value at offset 0x10.

u8* fn_1_D0DD8(void) {
    return (u8*)&lbl_1_data_3D648.unk_10;
}
/* fzgx:end fn_1_D0DD8 */

/* fzgx:begin fn_1_D0DE8 */
// Return the address of the object's field at offset 0x12.

u8* fn_1_D0DE8(void) {
    return (u8*)&lbl_1_data_3D648.unk_12;
}
/* fzgx:end fn_1_D0DE8 */

/* fzgx:begin fn_1_D0DF8 */
// Return the enemy-control field at offset 0x14.

u16* fn_1_D0DF8(void) {
    return &lbl_1_data_3D648.unk_14;
}
/* fzgx:end fn_1_D0DF8 */

/* fzgx:begin fn_1_D0E08 */
// Return the address of the enemy-control field at offset 0x16.

u8* fn_1_D0E08(void) {
    return (u8*)&lbl_1_data_3D648.unk_16;
}
/* fzgx:end fn_1_D0E08 */

/* fzgx:begin fn_1_D0E18 */
// Return the address of the enemy-control field at offset 0x18.

u16* fn_1_D0E18(void) {
    return &lbl_1_data_3D648.unk_18;
}
/* fzgx:end fn_1_D0E18 */

/* fzgx:begin fn_1_D0E28 */
// Return the enemy-control data block.

Obj_1_data_3D648* fn_1_D0E28(void) {
    return &lbl_1_data_3D648;
}
/* fzgx:end fn_1_D0E28 */

/* fzgx:begin fn_1_D0E34 */
// Returns the status-byte array beginning at the shared enemy data block.

u8* fn_1_D0E34(void) {
    return &lbl_1_data_3D648.unk_20;
}
/* fzgx:end fn_1_D0E34 */

/* fzgx:begin fn_1_D0E44 */
// Return the address of the enemy controller's status byte.

u8* fn_1_D0E44(void) {
    return &lbl_1_data_3D648.unk_21;
}
/* fzgx:end fn_1_D0E44 */

/* fzgx:begin fn_1_D0E54 */
// Returns the address of this object's byte flag.

u8* fn_1_D0E54(void) {
    return &lbl_1_data_3D648.unk_22;
}
/* fzgx:end fn_1_D0E54 */

/* fzgx:begin fn_1_D0E64 */
// Returns the address of the enemy-control byte at offset 0x23.

u8* fn_1_D0E64(void) {
    return &lbl_1_data_3D648.unk_23;
}
/* fzgx:end fn_1_D0E64 */

/* fzgx:begin fn_1_D0E74 */
void fn_1_D0E74(void) {
    GXPokeAlphaRead((2U));
    fn_8003432C(((*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_4), ((*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_6), (u32 *)((struct Sig_fn_8003432C_fn_8003432C_Arg2 *)((struct Sig_fn_8003432C_fn_8003432C_Arg2 *) (((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28)))));
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_20 = ((*(u32 *)((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28)) >> 0x18U);
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_21 = ((*(u32 *)((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28)) >> 0x10U);
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_22 = ((*(u32 *)((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28)) >> 8U);
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_23 = (*(u32 *)((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28));
    GXPeekZ(((*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_4), ((*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_6), (struct Sig_GXPeekZ_GXPeekZ_Arg2 *)((struct Sig_GXPeekZ_GXPeekZ_Arg2 *) (((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 12))));
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_8 = ((480.0f * (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_6) / fn_1_A5DB0());
}
/* fzgx:end fn_1_D0E74 */

/* fzgx:begin fn_1_D0F60 */
/* Debug EFB magnifier: reads the (cols+1) x (rows+1) framebuffer pixels around (unk_4, unk_6)
 * with GXPeekARGB (fn_8003432C) and draws each as a cell_w x cell_h square at (x0, y0), outlining
 * the centre cell and the sampled area in white. Off-screen pixels are skipped. */

void fn_1_D0F60(void) {
    s32 cell_w;
    s32 cell_h;
    s32 i;
    s32 j;
    s32 x0;
    s32 y0;
    s32 cols;
    s32 rows;
    s32 hw;
    s32 hh;
    s32 y;
    u32 argb;
    GXColor c;

    cols = lbl_1_data_3D648.unk_10;
    rows = lbl_1_data_3D648.unk_12;
    x0 = lbl_1_data_3D648.unk_16;
    y0 = lbl_1_data_3D648.unk_18;
    cell_w = lbl_1_data_3D648.unk_14;
    cell_h = lbl_1_data_3D648.unk_14;
    hw = cols / 2;
    hh = rows / 2;
    fn_1_A9868();
    for (i = -hw; i <= hw; i++) {
        for (j = -hh; j <= hh; j++) {
            if (((lbl_1_data_3D648.unk_4 + i) > 639.0f ? 0 : (lbl_1_data_3D648.unk_4 + i) >= 0)
                && ((y = lbl_1_data_3D648.unk_6 + j) > fn_1_A5DB0() - 1 ? 0 : y >= 0)) {
                fn_8003432C(lbl_1_data_3D648.unk_4 + i, y, &argb);
                c.a = (argb & 0xFF000000) >> 24;
                c.r = (argb & 0xFF0000) >> 16;
                c.g = (argb & 0xFF00) >> 8;
                c.b = argb & 0xFF;
                fn_1_A9FFC(x0 + i * cell_w + 1, y0 + j * cell_h + 1, cell_w - 1, cell_h - 1, c);
                if (i == 0 && j == 0) {
                    static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                    fn_1_A9B70(x0 - 1, y0 - 1, cell_w + 2, cell_h + 2, white);
                }
            }
        }
    }
    {
        static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
        fn_1_A9B70(lbl_1_data_3D648.unk_4 - hw - 1,
                   480.0f * (lbl_1_data_3D648.unk_6 - hh - 1) / fn_1_A5DB0(),
                   cols + 2,
                   480.0f * (rows + 2) / fn_1_A5DB0(),
                   white);
    }
    fn_1_AA538();
}
/* fzgx:end fn_1_D0F60 */

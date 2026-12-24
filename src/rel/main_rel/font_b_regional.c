/* Retained Japan/PAL compiler inputs pending a verified whole-TU regional build. */
#include "types.h"
#include "dolphin/types.h"
/* sprite.c / font.c define these objects with their real types; globals.h and font.h keep retail-layout views */
#define lbl_1_bss_4C688 globals_h_lbl_1_bss_4C688
#define lbl_1_bss_4B9CC globals_h_lbl_1_bss_4B9CC
#define lbl_1_bss_4BB40 font_h_lbl_1_bss_4BB40
#define lbl_1_data_1C504 font_h_lbl_1_data_1C504
#include "rel/main_rel/globals.h"
#include "rel/main_rel/font.h"
#undef lbl_1_bss_4C688
#undef lbl_1_bss_4B9CC
#undef lbl_1_bss_4BB40
#undef lbl_1_data_1C504
#include "rel/main_rel/font_state.h"
#include "runtime/va_list.h"
#include "font.h"
#include "fzgx_run.h"

extern FontState lbl_1_bss_4B9CC;
extern FontState lbl_1_bss_4BB40;

/* sprite object, .bss 4C688[64] (sprite.c's Sprite) */
typedef struct Sprite {
    s32 active;
    u8 unk_4;
    u16 unk_6;
    FontDrawPacket packet;
    u32 unk_60;
    u32 unk_64;
    u32 unk_68;
    f32 unk_6C;
    f32 unk_70;
    f32 unk_74;
    void (*update)(struct Sprite *);
    void (*draw)(struct Sprite *);
} Sprite;
extern Sprite lbl_1_bss_4C688[64];
extern FontDrawPacket *lbl_1_data_1C504;

typedef struct fn_1_4EB74_FontObject {
    u32 unk_0;
    u8 pad_4[0x2c];
    u32 unk_30;
} fn_1_4EB74_FontObject;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

/* The 2D draw state of the AV system (dol/av/avsystem.c); only the members this TU touches (sprite.c's). */
typedef struct SpriteAvState {
    u8 unk_0[0x98];
    Vec3 origin[4];
    f32 projection[4][4];
    u8 unk_108[0x197 - 0x108];
    u8 perspective;
} SpriteAvState;
extern SpriteAvState *lbl_801A6D00;
extern void fn_1_A71CC(void);
extern void fn_800724C8(void);
extern void lbl_8006D758(void);
extern void fn_80072558(void);
extern void fn_1_A722C(void);
extern void fn_8007245C(u32 value);
extern void fn_80074788(u32 arg0);
extern void fn_80074660(u32 arg0);
extern void fn_80073678(u32 arg0);
extern void fn_80073898(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800720B0(int);
extern void fn_80072864(u32 arg0);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern f32 fn_1_519AC(u32);
extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void fn_80073778(void *obj, s32 index);
extern int fn_1_159588(int arg);
extern void fn_1_4E500(void);
extern void fn_1_4E6F4(void);
extern s32 fn_1_4E724(FontDrawPacket *arg);
extern const f32 lbl_1_rodata_2750;
#ifdef __MWERKS__
extern s32 fn_1_4EC74(FontDrawPacket *);
#else
extern s32 fn_1_4EC74(const FontDrawPacket *); /* the definition's type, whole-file view */
#endif
extern s32 fn_1_4EB74(fn_1_4EB74_FontObject *self);
extern f64 lbl_1_rodata_2778[2];
extern u16 fn_1_48690(u32 unused);
extern u16 fn_1_486C4(u32 value);
extern void fn_80038F10(f32* out);
extern u16 fn_1_A5D88(void);
extern u16 fn_1_A5DB0(void);
extern const f32 lbl_1_rodata_2770;
extern const f32 lbl_1_rodata_276C;
extern const f32 lbl_1_rodata_2754;
extern s32 fn_1_3F164(void);
extern const FontDrawPacket lbl_1_rodata_26F8;
extern f32 fn_1_A6FE8(void);
extern void C_MTXPerspective(f32 *out, f32 a1, f32 a2, f32 a3, f32 a4);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(void *, s32);
extern void fn_1_50190(void *arg0, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern s8 fn_1_A5DC4(void);
extern f32 lbl_1_rodata_2788[6];
extern f32 fn_1_519FC(f32 value);
extern f32 fn_1_51AC0(f32 value);
extern f32 fn_1_51B84(f32 value);
extern f32 fn_1_51BFC(f32 value);
extern const f64 lbl_1_rodata_2758;

/* fzgx:begin fn_1_4DC20 */
void fn_1_4DC20(void) {
    lbl_1_bss_4BB40 = lbl_1_bss_4B9CC;
    lbl_1_bss_4BB3C = 1;
}
/* fzgx:end fn_1_4DC20 */

/* fzgx:begin fn_1_4DC6C */
void fn_1_4DC6C(void) {
    lbl_1_bss_4B9CC = lbl_1_bss_4BB40;
    lbl_1_bss_4BB3C = 0;
}
/* fzgx:end fn_1_4DC6C */

/* fzgx:begin fn_1_4DCB8 */
// Replaces the stored font state value and returns its previous value.
u32 fn_1_4DCB8(u32 value) {
    u32 old_value = lbl_1_bss_4B9CC.unk_58;
    lbl_1_bss_4B9CC.unk_58 = value;
    return old_value;
}
/* fzgx:end fn_1_4DCB8 */

/* fzgx:begin fn_1_4DCD0 */
// Returns the address of the font data embedded in the global object.
f32 *fn_1_4DCD0(void) {
    return &lbl_1_bss_4C688[0].packet.x;
}
/* fzgx:end fn_1_4DCD0 */

/* fzgx:begin fn_1_4DCE0 */
f32 *fn_1_4DCE0(void) {
    return &lbl_1_bss_4C688[0].packet.y;
}
/* fzgx:end fn_1_4DCE0 */

/* fzgx:begin fn_1_4DCF0 */
f32 *fn_1_4DCF0(void) {
    return &lbl_1_bss_4C688[0].packet.z;
}
/* fzgx:end fn_1_4DCF0 */

/* fzgx:begin fn_1_4DD00 */
f32 *fn_1_4DD00(void) {
    return &lbl_1_bss_4C688[0].packet.scale_x;
}
/* fzgx:end fn_1_4DD00 */

/* fzgx:begin fn_1_4DD10 */
f32 *fn_1_4DD10(void) {
    return &lbl_1_bss_4C688[0].packet.scale_y;
}
/* fzgx:end fn_1_4DD10 */

/* fzgx:begin fn_1_4DD20 */
s16 *fn_1_4DD20(void) {
    return &lbl_1_bss_4C688[0].packet.rotation_z;
}
/* fzgx:end fn_1_4DD20 */

/* fzgx:begin fn_1_4DD30 */
f32 *fn_1_4DD30(void) {
    return &lbl_1_bss_4C688[0].packet.alpha;
}
/* fzgx:end fn_1_4DD30 */

/* fzgx:begin fn_1_4DD40 */
u8 *fn_1_4DD40(void) {
    return &lbl_1_bss_4C688[0].packet.color[0];
}
/* fzgx:end fn_1_4DD40 */

/* fzgx:begin fn_1_4DD50 */
u8 *fn_1_4DD50(void) {
    // Return the byte address used by the font data at offset 0x41.
    return &lbl_1_bss_4C688[0].packet.color[1];
}
/* fzgx:end fn_1_4DD50 */

/* fzgx:begin fn_1_4DD60 */
u8 *fn_1_4DD60(void) {
    return &lbl_1_bss_4C688[0].packet.color[2];
}
/* fzgx:end fn_1_4DD60 */

/* fzgx:begin fn_1_4DD70 */
u8 *fn_1_4DD70(void) {
    return &lbl_1_bss_4C688[0].packet.color_add[0];
}
/* fzgx:end fn_1_4DD70 */

/* fzgx:begin fn_1_4DD80 */
u8 *fn_1_4DD80(void) {
    return &lbl_1_bss_4C688[0].packet.color_add[1];
}
/* fzgx:end fn_1_4DD80 */

/* fzgx:begin fn_1_4DD90 */
u8 *fn_1_4DD90(void) {
    return &lbl_1_bss_4C688[0].packet.color_add[2];
}
/* fzgx:end fn_1_4DD90 */

/* fzgx:begin fn_1_4DDA0 */
 // Return the byte address six bytes into the shared font state.
u16 *fn_1_4DDA0(void) {
    return &lbl_1_bss_4C688[0].unk_6;
}
/* fzgx:end fn_1_4DDA0 */

/* fzgx:begin fn_1_4DDB0 */
u32 *fn_1_4DDB0(void) {
    return &lbl_1_bss_4C688[0].unk_60;
}
/* fzgx:end fn_1_4DDB0 */

/* fzgx:begin fn_1_4DDC0 */
#include "rel/main_rel/font.h"

#pragma opt_unroll_loops off
void fn_1_4DDC0(void) {
    Sprite *ptr;
    int count;
    ptr = lbl_1_bss_4C688;
    for (count = 0; count < 64; count++) {
        ptr->active = 0;
        ptr++;
    }
}
/* fzgx:end fn_1_4DDC0 */

/* fzgx:begin fn_1_4DE04 */
#include "rel/main_rel/font.h"

Sprite *fn_1_4DE04(void) {
    Sprite *p = lbl_1_bss_4C688;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        p->active = 0;
    }
    return p;
}
/* fzgx:end fn_1_4DE04 */

/* fzgx:begin fn_1_4DE44 */
// Dispatch callbacks for each active font entry.
void fn_1_4DE44(void) {
    int i;
    Sprite *entry;

    if (fn_1_3F164() == 0) {
        entry = lbl_1_bss_4C688;
        for (i = 0; i < 0x40; i++, entry++) {
            if ((int)entry->active != 0 && entry->update != 0) {
                entry->update(entry);
            }
        }
    }
}
/* fzgx:end fn_1_4DE44 */

/* fzgx:begin fn_1_4DEC0 */
void fn_1_4DEC0(void) {
    FontDrawPacket loc_8;
    void (*temp_r12)(Sprite *);
    s32 var_r31;
    Sprite *var_r30;

    var_r31 = 0;
    var_r30 = lbl_1_bss_4C688;
    do {
        if ((s32) (var_r30->active) != 0) {
            temp_r12 = var_r30->draw;
            if (temp_r12 == NULL) {
                loc_8 = var_r30->packet;
                fn_1_4F734(&loc_8);
            } else {
                temp_r12(var_r30);
            }
        }
        var_r31 += 1;
        var_r30++;
    } while (var_r31 < 0x40);
}
/* fzgx:end fn_1_4DEC0 */

/* fzgx:begin fn_1_4DF60 */
Sprite *fn_1_4DF60(void) {
    int i;
    Sprite *p;

    p = lbl_1_bss_4C688;
    for (i = 0; i < 64; i++, p++) {
        if (p->active == 0) {
            break;
        }
    }

    if (p->active != 0) {
        return 0;
    }

    p->active = 1;
    p->packet = lbl_1_rodata_26F8;
    p->unk_6 = 0;
    p->unk_68 = 0;
    p->unk_64 = 0;
    p->unk_60 = 0;
    p->unk_74 = lbl_1_rodata_2750;
    p->unk_70 = lbl_1_rodata_2750;
    p->unk_6C = lbl_1_rodata_2750;
    p->draw = 0;
    p->update = 0;
    p->unk_4 = 0;
    return p;
}
/* fzgx:end fn_1_4DF60 */

/* fzgx:begin fn_1_4E060 */
#include "rel/main_rel/font.h"

void fn_1_4E060(void) {
    Sprite *p;
    u32 count;
    u32 zero;

    p = lbl_1_bss_4C688;
    zero = 0;
    for (count = 0; count < 64; count++) {
        p->active = zero;
        p++;
    }
}
/* fzgx:end fn_1_4E060 */

/* fzgx:begin fn_1_4E0A4 */
int fn_1_4E0A4(u16 *left, u16 *right) {
    u16 left_index;
    FontDrawPacket *packets;
    u16 right_index;
    f32 left_value;
    f32 right_value;

    left_index = *left;
    packets = lbl_1_data_1C504;
    right_index = *right;

    left_value = packets[left_index].z;
    right_value = packets[right_index].z;
    if (left_value > right_value) {
        return -1;
    }
    if (left_value == right_value) {
        return 0;
    }
    return 1;
}
/* fzgx:end fn_1_4E0A4 */

/* fzgx:begin fn_1_4E0F4 */
void fn_1_4E0F4(void) {
    fn_800724C8();
    fn_8007245C(0x2200);
    fn_80074788(0);
    fn_80074660(1);
    fn_80073678(1);
    fn_80073898(0);
    fn_80073C6C(0);
    fn_800745A4(0, 1, 4, 0x3c, 0, 0x7d);
    fn_800734A8(0, 0, 0, 0xff);
    fn_80072AB0(0, 0, 0);
    fn_80072C24(0, 0xf, 2, 8, 4);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 1, 4, 2);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80074918(1, 7, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_800720B0(0);
    fn_80072864(2);
}
/* fzgx:end fn_1_4E0F4 */

/* fzgx:begin fn_1_4E500 */
void fn_1_4E500(void) {
    fn_1_A71CC();
    fn_800724C8();
    fn_8007245C(0x2200);
    fn_80074788(0);
    fn_80074660(1);
    fn_80073678(1);
    fn_80073898(0);
    fn_80073C6C(0);
    fn_800745A4(0, 1, 4, 0x3c, 0, 0x7d);
    fn_800734A8(0, 0, 0, 0xff);
    fn_80072AB0(0, 0, 0);
    fn_80072C24(0, 0xf, 2, 8, 4);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 1, 4, 2);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80074918(1, 7, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_800720B0(0);
    fn_80072864(2);
    lbl_8006D758();
    fn_80072558();
}
/* fzgx:end fn_1_4E500 */

/* fzgx:begin fn_1_4E638 */
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL has no objects named 2760 / 2764 / 2768: the word USA calls 2760 follows the double of lbl_1_rodata_2758 (retail 0x2A48), the other two floats
 * are lbl_1_rodata_2A4C[0..1] (retail 0x2A4C, 0x2A50); fn_1_4E638 reads them at 0x68 / 0x6C / 0x70 off lbl_1_rodata_26F8 (retail 0x29E0). */
extern const f32 lbl_1_rodata_2A4C[2];
#define lbl_1_rodata_2760 (*(const f32 *)((uptr)&lbl_1_rodata_2758 + 8))
#define lbl_1_rodata_2764 (lbl_1_rodata_2A4C[0])
#define lbl_1_rodata_2768 (lbl_1_rodata_2A4C[1])
#else
extern const f32 lbl_1_rodata_2760;
extern const f32 lbl_1_rodata_2764;
extern const f32 lbl_1_rodata_2768;
#endif

void fn_1_4E638(s32 arg) {
    f32 *values;

    /* the packet is followed by the float objects 2750..2770 in retail rodata; each read names its object */
    values = (f32 *)&lbl_1_rodata_26F8;
    if (arg != 0) {
        C_MTXPerspective(lbl_801A6D00->projection[0],
                    FZGX_RUN(values[26], lbl_1_rodata_2760), fn_1_A6FE8(), FZGX_RUN(values[27], lbl_1_rodata_2764), FZGX_RUN(values[28], lbl_1_rodata_2768));
        fn_800737E4(lbl_801A6D00->projection[0], 0);
    } else {
        C_MTXOrtho(lbl_801A6D00->projection[0],
                    FZGX_RUN(values[22], lbl_1_rodata_2750), FZGX_RUN(values[29], lbl_1_rodata_276C), FZGX_RUN(values[22], lbl_1_rodata_2750), FZGX_RUN(values[30], lbl_1_rodata_2770),
                    FZGX_RUN(values[22], lbl_1_rodata_2750), FZGX_RUN(values[28], lbl_1_rodata_2768));
        fn_800737E4(lbl_801A6D00->projection[0], 1);
    }
}
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
#undef lbl_1_rodata_2760
#undef lbl_1_rodata_2764
#undef lbl_1_rodata_2768
#endif
/* fzgx:end fn_1_4E638 */

/* fzgx:begin fn_1_4E6F4 */
void fn_1_4E6F4(void) {
    fn_1_A722C();
    fn_80074918(1, 3, 1);
}
/* fzgx:end fn_1_4E6F4 */

/* fzgx:begin fn_1_4E724 */
// Initialize the font system and return the selected font resource.
s32 fn_1_4E724(FontDrawPacket *arg) {
    FontDrawPacket local = *arg;
    s32 ret;

    fn_1_A71CC();
    fn_800724C8();
    fn_8007245C(0x2200);
    fn_80074788(0);
    fn_80074660(1);
    fn_80073678(1);
    fn_80073898(0);
    fn_80073C6C(0);
    fn_800745A4(0, 1, 4, 0x3c, 0, 0x7d);
    fn_800734A8(0, 0, 0, 0xff);
    fn_80072AB0(0, 0, 0);
    fn_80072C24(0, 0xf, 2, 8, 4);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 1, 4, 2);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80074918(1, 7, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_800720B0(0);
    fn_80072864(2);
    lbl_8006D758();
    fn_80072558();

    if ((s32)lbl_1_bss_4E6A8 != 0) {
        local.flags |= 0x08000000;
        local.depth = (s32)lbl_1_bss_4E6AC;
    }

    lbl_801A6D00->perspective = 0xff;

    if (local.flags & 0x00800000) {
        ret = fn_1_4EC74(&local);
    } else {
        ret = fn_1_4EB74( (fn_1_4EB74_FontObject *)(&local));
    }

    fn_1_A722C();
    fn_80074918(1, 3, 1);

    return ret;
}
/* fzgx:end fn_1_4E724 */

/* fzgx:begin fn_1_4E92C */

/* not const: with a const source the struct copy takes one more @N than retail (the fragment's pool map) */
s32 fn_1_4E92C(FontDrawPacket *arg0, u32 arg1, s16 arg2, s16 arg3, void *arg4) {
    FontDrawPacket loc_60;
    FontDrawPacket loc_8;
    s32 var_r31;

    loc_60 = *arg0;
    loc_60.format = arg1;
    loc_60.flags |= 0x800000;
    loc_60.width = arg2;
    loc_60.height = arg3;
    loc_60.pixels = arg4;
    loc_8 = loc_60;
    fn_1_A71CC();
    fn_800724C8();
    fn_8007245C((0x2200U));
    fn_80074788((0U));
    fn_80074660((1U));
    fn_80073678((1U));
    fn_80073898((0U));
    fn_80073C6C((0));
    fn_800745A4((0U), (1), (4), (0x3CU), (0U), (0x7DU));
    fn_800734A8((0U), (0U), (0U), (0xFFU));
    fn_80072AB0((0), (0), (0));
    fn_80072C24((0), (0xF), (2), (8), (4));
    fn_80072D64((0U), (0U), (0U), (0U), (1U), (0U));
    fn_80072CC4((0U), (7U), (1U), (4U), (2U));
    fn_80072E20((0), (0), (0), (0), (1U), (0));
    fn_80074918((1U), (7), (0U));
    fn_800728A8((1), (4), (5), (0));
    fn_800720B0((0U));
    fn_80072864((2U));
    lbl_8006D758();
    fn_80072558();
    if ((s32) (lbl_1_bss_4E6A8) != 0) {
        loc_8.flags |= 0x08000000;
        loc_8.depth = (s32)lbl_1_bss_4E6AC;
    }
    lbl_801A6D00->perspective = 0xFF;
    if (loc_8.flags & 0x800000) {
        var_r31 = fn_1_4EC74(&loc_8);
    } else {
        var_r31 = fn_1_4EB74( (fn_1_4EB74_FontObject *)(&loc_8));
    }
    fn_1_A722C();
    fn_80074918((1U), (3), (1U));
    return var_r31;
}
/* fzgx:end fn_1_4E92C */

/* fzgx:begin fn_1_4EB74 */
s32 fn_1_4EB74(fn_1_4EB74_FontObject *self) {
    BitmapResource *table;
    BitmapImages *data;
    u32 value;
    u32 index;
    BitmapImageInfo *info;
    f32 x;
    f32 y;

    if (self->unk_30 & 0x02000000) {
        return 0;
    }

    value = self->unk_0;
    fn_1_159588(value);
    value = self->unk_0;

    index = (value >> 8) & 0xffff;
    table = lbl_1_data_FCD4;
    if (table[index].loaded == 0) {
        return 0;
    }

    data = table[index].images;
    info = &data->info[value & 0xff];
    x = info->width;
    y = info->height;
    fn_80073778(data->textures[value & 0xff], 0);
    fn_1_4EDAC( (FontDrawPacket*)(self), x, y);
    return 1;
}
/* fzgx:end fn_1_4EB74 */

/* fzgx:begin fn_1_4EC74 noprologue */
#include "types.h"
#include "rel/main_rel/font.h"
#include "font.h"

extern f32 fn_1_519AC(u32);
extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void fn_80073778(void *, s32);

/* the const packet lets MWCC (GC/2.x) load packet->flags ahead of the r31 save, as retail does */
s32 fn_1_4EC74(const FontDrawPacket *packet) {
    if (packet->flags & 0x2000000) {
        return 0;
    }
    DCFlushRange(packet->pixels,
                 (packet->height * (packet->width * fn_1_519AC(packet->format))));
    {
        u32 width = packet->width, height = packet->height;
        GXInitTexObj(lbl_1_bss_4E6B0, packet->pixels, width, height, packet->format, 0, 0, 0);
    }
    GXInitTexObjLOD(lbl_1_bss_4E6B0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_80073778(lbl_1_bss_4E6B0, 0);
    fn_1_4EDAC((FontDrawPacket *)packet, packet->width, packet->height);
    return 1;
}
/* fzgx:end fn_1_4EC74 */

/* fzgx:begin fn_1_50164 */
void fn_1_50164(FontDrawPacket *packet, f32 a, f32 b, f32 c, f32 d) {
    fn_1_50190(packet, a, b, c, c, d, d);
}
/* fzgx:end fn_1_50164 */

/* fzgx:begin fn_1_50190 noprologue */
#include "types.h"
#include "font.h"

struct Pkt88 { u32 words[sizeof(FontDrawPacket) / 4]; };

extern const f32 lbl_1_rodata_2750;
extern const f32 lbl_1_rodata_27A4;
extern const f64 lbl_1_rodata_2758;
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern int fn_1_4F734(FontDrawPacket *);

#pragma opt_common_subs off
#pragma opt_lifetimes off
void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    struct Pkt88 loc_8;
    f32 temp_f31;
    f32 var_f30;
    f32 temp_f29;
    f32 temp_f28;
    f32 temp_f27;
    f32 temp_f26;
    f32 temp_f25;
    f32 temp_f28_2;
    f32 temp_f30_2;
    f32 half;
    f32 temp_f24;
    f32 temp_f23;
    f32 var_f22;
    f32 temp_f30;
    u32 temp_r4;
    u32 temp_r0;
    u32 temp_r0_2;

    temp_f23 = fn_1_48690((*(u32 *)(arg0)));
    temp_f24 = (fn_1_486C4((*(u32 *)(arg0))) - farg4) - farg5;
    temp_f25 = (temp_f23 - farg2) - farg3;
    temp_f26 = (farg0 - farg2) - farg3;
    temp_f23 = (farg1 - farg4) - farg5;
    if (farg0 <= lbl_1_rodata_2750 || farg1 <= lbl_1_rodata_2750 || temp_f25 <= lbl_1_rodata_2750 || temp_f24 <= lbl_1_rodata_2750 || temp_f26 <= lbl_1_rodata_2750 || temp_f23 <= lbl_1_rodata_2750 || farg2 < lbl_1_rodata_2750 || farg3 < lbl_1_rodata_2750 || farg4 < lbl_1_rodata_2750 || farg5 < lbl_1_rodata_2750) {
        return;
    }
    {
        temp_r4 = *(u32 *)((u8 *)(arg0) + 48);
        temp_r0 = temp_r4 & 3;
        switch (temp_r0) {
        case 1:
        default:
            var_f22 = *(f32 *)((u8 *)(arg0) + 4);
            break;
        case 2:
            half = farg0 * lbl_1_rodata_27A4;
            var_f22 = (*(f32 *)((u8 *)(arg0) + 4)) - half;
            break;
        case 3:
            var_f22 = (*(f32 *)((u8 *)(arg0) + 4)) - farg0;
            break;
        }
        temp_r0_2 = (temp_r4 >> 2U) & 3;
        switch (temp_r0_2) {
        case 1:
        default:
            var_f30 = *(f32 *)((u8 *)(arg0) + 8);
            break;
        case 2:
            half = farg1 * lbl_1_rodata_27A4;
            var_f30 = (*(f32 *)((u8 *)(arg0) + 8)) - half;
            break;
        case 3:
            var_f30 = (*(f32 *)((u8 *)(arg0) + 8)) - farg1;
            break;
        }
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), (0), (0), farg2, farg4);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = var_f22;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = var_f30;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), farg2, (0), temp_f25, farg4);
        temp_f29 = temp_f26;
        temp_f29 /= temp_f25;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = var_f30;
        temp_f31 = var_f22 + farg2;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f31;
        (*(f32 *)((u8 *)(&loc_8) + 16)) *= temp_f29;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        temp_f27 = farg2;
        temp_f27 += temp_f25;
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), temp_f27, (0), farg3, farg4);
        temp_f26 = temp_f26 + temp_f31;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = var_f30;
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f26;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), (0), farg4, farg2, temp_f24);
        temp_f28 = temp_f23 / temp_f24;
        (*(f32 *)((u8 *)(&loc_8) + 4)) = var_f22;
        temp_f30 = var_f30 + farg4;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30;
        (*(f32 *)((u8 *)(&loc_8) + 20)) *= temp_f28;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), farg2, farg4, temp_f25, temp_f24);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f31;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30;
        (*(f32 *)((u8 *)(&loc_8) + 16)) *= temp_f29;
        (*(f32 *)((u8 *)(&loc_8) + 20)) *= temp_f28;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), temp_f27, farg4, farg3, temp_f24);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f26;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30;
        (*(f32 *)((u8 *)(&loc_8) + 20)) *= temp_f28;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        temp_f28_2 = farg4 + temp_f24;
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), (0), temp_f28_2, farg2, farg5);
        temp_f30_2 = temp_f23 + temp_f30;
        (*(f32 *)((u8 *)(&loc_8) + 4)) = var_f22;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30_2;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), farg2, temp_f28_2, temp_f25, farg5);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f31;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30_2;
        (*(f32 *)((u8 *)(&loc_8) + 16)) *= temp_f29;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), temp_f27, temp_f28_2, farg3, farg5);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f26;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30_2;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
    }
}
#pragma opt_lifetimes reset

#pragma opt_common_subs reset
/* fzgx:end fn_1_50190 */

/* fzgx:begin fn_1_508C4 */
typedef struct fn_1_508C4_FontObject {
    u32 unk0;
    f32 start_x;
    f32 start_y;
    f32 pos_x;
    f32 scale_x;
    f32 scale_y;
    u8 data[sizeof(FontDrawPacket) - 0x18];
} fn_1_508C4_FontObject;


#pragma opt_propagation off
void fn_1_508C4(fn_1_508C4_FontObject *obj, f32 dx, f32 dy) {
    fn_1_508C4_FontObject work;
    s32 x;
    s32 y;
    s32 x_start;
    s32 x_end;
    s32 y_end;
    s32 width;
    s32 height;
    s32 y_start;

    x_start = obj->start_x;
    x_end = (obj->start_x + dx);
    y_start = obj->start_y;
    y_end = (obj->start_y + dy);

    width = (obj->scale_x * fn_1_48690(obj->unk0));
    height = (obj->scale_y * fn_1_486C4(obj->unk0));

    for (y = y_start; y < y_end; y += height) {
        for (x = x_start; x < x_end; x += width) {
            s32 h;
            s32 w;

            work = *obj;
            h = y_end - y;
            h = h < height ? h : height;
            w = x_end - x;
            w = w < width ? w : width;
            fn_1_51678((FontDrawPacket *)&work, obj->unk0, 0, 0, w, h);
            work.start_x = x;
            work.start_y = y;
            fn_1_4F734((FontDrawPacket *)&work);
        }
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_508C4 */

/* fzgx:begin fn_1_50A90 */
struct fn_1_50A90_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; };
struct fn_1_50A90_lbl_1_rodata_2758 { f64 unk_0; };
struct fn_1_50A90_lbl_1_rodata_2778 { f64 unk_0; };


#define PF(o) (*(f32 *)((u8 *)&packet + (o)))
#define FLAGS (*(u32 *)((u8 *)&packet + 48))
#define COPY() (packet = *(struct fn_1_50A90_Copy88 *)arg0)
#define SETUP(a,b,c,d) fn_1_51678((FontDrawPacket *)&packet, *(u32 *)arg0, (s16)(a), (s16)(b), (s16)(c), (s16)(d))
#define DRAW() fn_1_4F734((FontDrawPacket *)&packet)

#pragma opt_lifetimes off
void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 v6;
    u32 v4;
    s32 v0;
    u32 v1;
    u32 v3;
    u32 v2;
    u32 v5;
    f32 texRight;
    f32 rightX;
    f32 bottomY;
    f32 innerX;
    f32 innerY;
    f32 endTex;
    f32 v13;
    f32 ratioY;
    f32 endTexY;
    f32 v8;
    f64 v7;
    u32 v9;
    u32 v10;
    u32 v11;
    f64 v12;
    f32 v14;
    f32 v15;
    f32 v16;
    f32 v17;
    f32 v18;
    f32 y;
    f32 texBottom;
    f32 ratioX;
    f32 remainderY;
    f32 posX;
    f32 posRX;
    f32 posY;
    f32 posRY;
    s16 i;
    s16 count;
    struct fn_1_50A90_Copy88 packet;
    u16 t0;
    u16 t1;
    v0 = ((s32)((-arg1) & ~arg1) >> 31);
    v1 = (arg1 & v0);
    v2 = (v1 << 1);
    v3 = (arg2 & ((s32)((-arg2) & ~arg2) >> 31));
    v4 = v2;
    if ((s32)arg3 > (s32)v2) {
        v4 = arg3;
    }
    v5 = (v3 << 1);
    v6 = v5;
    if ((s32)arg4 > (s32)v5) {
        v6 = arg4;
    }
    t0 = fn_1_48690(*(u32 *)(arg0));
    v7 = ((struct fn_1_50A90_lbl_1_rodata_2758 *)&lbl_1_rodata_2758)->unk_0;
    v8 = (u32)(t0 & 0xFFFF);
    t1 = fn_1_486C4(*(u32 *)(arg0));
    v9 = (t1 & 0xFFFF);
    v10 = *(u32 *)((u8 *)arg0 + 48);
    v11 = (v10 & 0x3);
    v12 = ((struct fn_1_50A90_lbl_1_rodata_2778 *)&lbl_1_rodata_2778)->unk_0;
    v13 = v9;
    v14 = (v8 - (s32)v2);
    v15 = (v13 - (s32)v5);
    v16 = (s32)(v4 - v2);
    v17 = (s32)(v6 - v5);
    switch (v11) {
    case 1:
    default: v18 = *(f32 *)((u8 *)arg0 + 4); break;
    case 2: v18 = *(f32 *)((u8 *)arg0 + 4) - ((s32)v4 / 2); break;
    case 3: v18 = *(f32 *)((u8 *)arg0 + 4) - (s32)v4; break;
    }
    switch ((v10 >> 2) & 3) {
    case 1:
    default: y = *(f32 *)((u8 *)arg0 + 8); break;
    case 2: y = *(f32 *)((u8 *)arg0 + 8) - ((s32)v6 / 2); break;
    case 3: y = *(f32 *)((u8 *)arg0 + 8) - (s32)v6; break;
    }
    COPY();
    SETUP(0, 0, v1, v3);
    PF(4) = v18;
    PF(8) = y;
    FLAGS &= ~15;
    DRAW();

    COPY();
    texRight = v8 - (s32)v1;
    SETUP(texRight, 0, v1, v3);
    innerX = v18 + (s32)v1;
    rightX = v16 + innerX;
    PF(4) = rightX;
    PF(8) = y;
    FLAGS &= ~15;
    DRAW();

    COPY();
    texBottom = v13 - (s32)v3;
    SETUP(0, texBottom, v1, v3);
    innerY = y + (s32)v3;
    bottomY = v17 + innerY;
    PF(4) = v18;
    PF(8) = bottomY;
    FLAGS &= ~15;
    DRAW();

    COPY();
    SETUP(texRight, texBottom, v1, v3);
    PF(4) = rightX;
    PF(8) = bottomY;
    FLAGS &= ~15;
    DRAW();

    COPY();
    SETUP(v1, v3, v14, v15);
    ratioX = v16 / v14;
    ratioY = v17 / v15;
    PF(4) = innerX;
    PF(8) = innerY;
    FLAGS &= ~15;
    PF(16) *= ratioX;
    PF(20) *= ratioY;
    DRAW();

    if ((lbl_1_rodata_2750) != v16) {
        count = ratioX;
        i = 0;
        endTex = (s32)v3 + v15;
        while (i < count) {
            COPY();
            SETUP(v1, 0, v14, v3);
            posX = innerX + (f32)(i * v14);
            PF(4) = posX;
            PF(8) = y;
            FLAGS &= ~15;
            DRAW();
            COPY();
            SETUP(v1, endTex, v14, v3);
            PF(4) = posX;
            PF(8) = bottomY;
            FLAGS &= ~15;
            DRAW();
            i++;
        }
        texRight = v16 - (f32)(v14 * count);
        COPY();
        SETUP(v1, 0, texRight, v3);
        posRX = innerX + (f32)(i * v14);
        PF(4) = posRX;
        PF(8) = y;
        FLAGS &= ~15;
        DRAW();
        COPY();
        SETUP(v1, endTex, texRight, v3);
        PF(4) = posRX;
        PF(8) = bottomY;
        FLAGS &= ~15;
        DRAW();
    }
    if ((lbl_1_rodata_2750) != v17) {
        s16 iY;
        s16 countY;
        countY = ratioY;
        iY = 0;
        endTexY = (s32)v1 + v14;
        while (iY < countY) {
            COPY();
            SETUP(0, v3, v1, v15);
            posY = innerY + (f32)(iY * v15);
            PF(4) = v18;
            PF(8) = posY;
            FLAGS &= ~15;
            DRAW();
            COPY();
            SETUP(endTexY, v3, v1, v15);
            PF(4) = rightX;
            PF(8) = posY;
            FLAGS &= ~15;
            DRAW();
            iY++;
        }
        remainderY = v17 - (f32)(v15 * countY);
        COPY();
        SETUP(0, v3, v1, remainderY);
        posRY = innerY + (f32)(iY * v15);
        PF(4) = v18;
        PF(8) = posRY;
        FLAGS &= ~15;
        DRAW();
        COPY();
        SETUP(endTexY, v3, v1, remainderY);
        PF(4) = rightX;
        PF(8) = posRY;
        FLAGS &= ~15;
        DRAW();
    }
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_50A90 */

/* fzgx:begin fn_1_51564 */
// Update the six halfwords that define the active font state.
/* retail reaches the six halfword objects 646D4..646DE as a run past lbl_1_bss_4C678 */
extern s16 lbl_1_bss_646D4;
extern s16 lbl_1_bss_646D6;
extern s16 lbl_1_bss_646D8;
extern s16 lbl_1_bss_646DA;
extern s16 lbl_1_bss_646DC;
extern s16 lbl_1_bss_646DE;

void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth) {
    FZGX_RUN(((u16 *)&lbl_1_bss_4C678)[0xC02e], lbl_1_bss_646D4) = first;
    FZGX_RUN(((u16 *)&lbl_1_bss_4C678)[0xC02f], lbl_1_bss_646D6) = second;
    FZGX_RUN(((u16 *)&lbl_1_bss_4C678)[0xC030], lbl_1_bss_646D8) = third;
    FZGX_RUN(((u16 *)&lbl_1_bss_4C678)[0xC031], lbl_1_bss_646DA) = fourth;
    FZGX_RUN(((u16 *)&lbl_1_bss_4C678)[0xC032], lbl_1_bss_646DC) = fifth;
    FZGX_RUN(((u16 *)&lbl_1_bss_4C678)[0xC033], lbl_1_bss_646DE) = sixth;
}
/* fzgx:end fn_1_51564 */

/* fzgx:begin fn_1_5158C */
#include "rel/main_rel/font.h"

typedef struct FontDrawPacket FontDrawPacket;

extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);

static inline int in_range(int value, int lower, int upper)
{
    if (value > upper) {
        return 0;
    }
    return value >= lower;
}


void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y)
{
    s16 *state = (s16 *)((u8 *)&lbl_1_bss_4C678 + 0x20000);
    int max_x = FZGX_RUN(state[-0x7f9c / 2], lbl_1_bss_646DC) - 1;
    int max_y;
    int coordinate = x;
    if (!in_range(coordinate, 0, max_x)) {
        if (x < 0) {
            coordinate = 0;
        } else if (coordinate > max_x) {
            coordinate = max_x;
        }
        x = coordinate;
    }
    max_y = FZGX_RUN(state[-0x7f9a / 2], lbl_1_bss_646DE) - 1;
    coordinate = y;
    if (!in_range(coordinate, 0, max_y)) {
        if (y < 0) {
            coordinate = 0;
        } else if (coordinate > max_y) {
            coordinate = max_y;
        }
        y = coordinate;
    }
    fn_1_51678(packet, color, FZGX_RUN(state[-0x7fa4 / 2], lbl_1_bss_646D4) + x * FZGX_RUN(state[-0x7fa0 / 2], lbl_1_bss_646D8),
        FZGX_RUN(state[-0x7fa2 / 2], lbl_1_bss_646D6) + y * FZGX_RUN(state[-0x7f9e / 2], lbl_1_bss_646DA),
        FZGX_RUN(state[-0x7fa0 / 2], lbl_1_bss_646D8), FZGX_RUN(state[-0x7f9e / 2], lbl_1_bss_646DA));
}
/* fzgx:end fn_1_5158C */

/* fzgx:begin fn_1_51678 */
void fn_1_51678(FontDrawPacket *p, u32 image, s16 x, s16 y, s16 width, s16 height) {
    f32 inv_height, inv_width;
    s32 texture_height, texture_width;
    p->image = image;
    texture_height = (s16)fn_1_486C4(image);
    texture_width = (s16)fn_1_48690(image);
    inv_width = 1.0f / texture_width;
    inv_height = 1.0f / texture_height;
    {
        f32 v, u, sy, sx;
        sx = width * inv_width;
        sy = height * inv_height;
        u = x * inv_width;
        v = y * inv_height;
        p->scale_x *= sx;
        p->scale_y *= sy;
        p->u0 = u;
        p->v0 = v;
    }
    p->u1 = inv_width * (x + width);
    p->v1 = inv_height * (y + height);
}
/* fzgx:end fn_1_51678 */

/* fzgx:begin fn_1_517EC */
void fn_1_517EC(FontDrawPacket *p, s16 x, s16 y, s16 width, s16 height, s16 texture_width, s16 texture_height) { f32 inv_height, inv_width;
    inv_width = 1.0f / texture_width;
    inv_height = 1.0f / texture_height;
    p->scale_x *= width * inv_width;
    p->scale_y *= height * inv_height;
    p->u0 = x * inv_width;
    p->v0 = y * inv_height;
    p->u1 = inv_width * (x + width);
    p->v1 = inv_height * (y + height);
}
/* fzgx:end fn_1_517EC */

/* fzgx:begin fn_1_51990 */
// Copy the font state value and enable the corresponding object flag.
void fn_1_51990(void *obj) {
    ((FontDrawPacket *)obj)->secondary = (FontDrawPacket *)lbl_1_bss_4C678;
    ((FontDrawPacket *)obj)->flags |= 0x01000000;
}
/* fzgx:end fn_1_51990 */

/* fzgx:begin fn_1_519FC */
typedef struct {
    f32 width;
    u8 pad0[4];
    f32 height;
    u8 pad1[12];
} FontViewport;

f32 fn_1_519FC(f32 value) {
    FontViewport viewport;
    f32 width;
    f32 height;

    fn_80038F10( (f32*)(&viewport));

    width = viewport.width;
    height = viewport.height;

    return value * height / fn_1_A5D88()
         + lbl_1_rodata_2770 * width / fn_1_A5D88();
}
/* fzgx:end fn_1_519FC */

/* fzgx:begin fn_1_51AC0 */
typedef struct {
    u8 unk0[4];
    f32 value0;
    u8 unk10[4];
    f32 value1;
    u8 tail[8];
} FnData;

f32 fn_1_51AC0(f32 value) {
    f32 input = value;
    f32 value0;
    f32 value1;
    f32 part;
    f32 denom;
    f32 result;
    FnData data;

    fn_80038F10( (f32*)(&data));
    value0 = data.value0;
    value1 = data.value1;
    denom = ((u32)fn_1_A5DB0() & 0xffff);
    part = lbl_1_rodata_276C * value0 / denom;
    denom = ((u32)fn_1_A5DB0() & 0xffff);
    result = input * value1 / denom;
    return result + part;
}
/* fzgx:end fn_1_51AC0 */

/* fzgx:begin fn_1_51B84 */
typedef struct Fn151B84Tmp {
    u8 unk[8];
    f32 value;
    u8 rest[12];
} Fn151B84Tmp;

f32 fn_1_51B84(f32 value) {
    Fn151B84Tmp tmp;
    f32 factor;
    f32 input;
    input = value;
    fn_80038F10( (f32*)(&tmp));
    factor = tmp.value;
    return input * factor / fn_1_A5D88();
}
/* fzgx:end fn_1_51B84 */

/* fzgx:begin fn_1_51BFC */
typedef struct {
    u8 pad[0x0c];
    f32 value;
    u8 tail[8];
} Fn51BFCData;

f32 fn_1_51BFC(f32 value) {
    Fn51BFCData data;
    f32 factor;

    fn_80038F10( (f32*)(&data));
    factor = data.value;
    return value * factor / ((u32)fn_1_A5DB0() & 0xffff);
}
/* fzgx:end fn_1_51BFC */

/* fzgx:begin fn_1_51C74 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    Vec4 value;
    u32 pad[2];
} Temp;


typedef struct {
    u8 pad0[0xc];
    f32 x;
    f32 y;
    u8 pad1[4];
    f32 z;
    f32 w;
} fn_1_51C74_FontData;

void fn_1_51C74(fn_1_51C74_FontData *obj) {
    f32 a0;
    f32 fzgx_live;
    f32 fzgx_live_;
    f32 fzgx_live__;
    Temp t0;
    Temp t1;
    Temp t2;
    f32 a1;
    Temp t3;
    f32 x;
    f32 b1;
    f32 w;
    struct { f32 value; } b0;
    f32 fzgx_live___;
    f32 y;
    f32 b2;
    f32 a2;

    fzgx_live___ = obj->x;
    fzgx_live = fzgx_live___;
    x = fzgx_live;
    fn_80038F10( (f32*)(Vec4 *)(&t0.value));
    fzgx_live__ = t0.value.x;
    fzgx_live_ = fzgx_live__;
    a0 = fzgx_live_;
{
    f32 z;
    b0.value = t0.value.z;
    obj->x = (((x) * b0.value)) / ((u32)fn_1_A5D88() & 0xffff)
        + lbl_1_rodata_2770 * a0 / ((u32)fn_1_A5D88() & 0xffff);

    y = obj->y;
    fn_80038F10( (f32*)(Vec4 *)(&t1.value));
    a1 = t1.value.y;
    b1 = t1.value.w;
    obj->y = ((y) * b1) / ((u32)fn_1_A5DB0() & 0xffff)
        + lbl_1_rodata_276C * a1 / ((u32)fn_1_A5DB0() & 0xffff);

    z = obj->z;
    fn_80038F10( (f32*)(Vec4 *)(&t2.value));
    a2 = t2.value.z;
    obj->z = z * a2 / ((u32)fn_1_A5D88() & 0xffff);
}

    w = obj->w;
    fn_80038F10( (f32*)(Vec4 *)(&t3.value));
    b2 = t3.value.w;
    obj->w = w * b2 / ((u32)fn_1_A5DB0() & 0xffff);
}
/* fzgx:end fn_1_51C74 */

/* fzgx:begin fn_1_51E60 */

extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void C_MTXPerspective(f32 *out, f32 a1, f32 a2, f32 a3, f32 a4);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);



static inline f32 fn_1_51E60_x(f32 x) {
    f32 viewport[6];
    f32 left;
    f32 width;

    fn_80038F10(viewport);
    left = viewport[0];
    width = viewport[2];
    return x * width / fn_1_A5D88() + 640.0f * left / fn_1_A5D88();
}

static inline f32 fn_1_51E60_y(f32 y) {
    f32 viewport[6];
    f32 top;
    f32 height;

    fn_80038F10(viewport);
    top = viewport[1];
    height = viewport[3];
    return y * height / fn_1_A5DB0() + 480.0f * top / fn_1_A5DB0();
}

static inline f32 fn_1_51E60_w(f32 w) {
    f32 viewport[6];
    f32 width;

    fn_80038F10(viewport);
    width = viewport[2];
    return w * width / fn_1_A5D88();
}

static inline f32 fn_1_51E60_h(f32 h) {
    f32 viewport[6];
    f32 height;

    fn_80038F10(viewport);
    height = viewport[3];
    return h * height / fn_1_A5DB0();
}

void fn_1_51E60(FontDrawPacket *src) {
    FontDrawPacket packet;

    packet = *src;
    packet.x = fn_1_51E60_x(packet.x);
    packet.y = fn_1_51E60_y(packet.y);
    packet.scale_x = fn_1_51E60_w(packet.scale_x);
    packet.scale_y = fn_1_51E60_h(packet.scale_y);
    fn_1_4F734(&packet);
}
/* fzgx:end fn_1_51E60 */

/* fzgx:begin fn_1_52070 */
void fn_1_52070(u32 value) {
    lbl_1_bss_4E6A8 = 1;
    lbl_1_bss_4E6AC = value;
}
/* fzgx:end fn_1_52070 */

/* fzgx:begin fn_1_52088 */
void fn_1_52088(void) {
    lbl_1_bss_4E6A8 = 0;
    lbl_1_bss_4E6AC = 0;
}
/* fzgx:end fn_1_52088 */

/* fzgx:begin fn_1_520A0 */
void fn_1_520A0(void) {
    u32 value_a;
    u32 value_b;

    value_a = lbl_1_bss_4E6A8;
    value_b = lbl_1_bss_4E6AC;
    lbl_1_bss_646E0 = value_a;
    lbl_1_bss_646E4 = value_b;
}
/* fzgx:end fn_1_520A0 */

/* fzgx:begin fn_1_520CC */
void fn_1_520CC(void) {
    u32 value_a;
    u32 value_b;

    value_a = lbl_1_bss_646E0;
    value_b = lbl_1_bss_646E4;
    lbl_1_bss_4E6A8 = value_a;
    lbl_1_bss_4E6AC = value_b;
}
/* fzgx:end fn_1_520CC */

/* fzgx:begin fn_1_520F8 */
f32 fn_1_520F8(s32 value) {
    s32 base;
    f32 scaled;

    if ((s8)fn_1_A5DC4() && (*(s32 *)&lbl_1_bss_4E6A8) != 0) {
        base = lbl_1_bss_4E6AC;
        scaled = (value - base) * lbl_1_rodata_2788[0];
        return base + scaled;
    }
    return value;
}
/* fzgx:end fn_1_520F8 */

/* fzgx:begin fn_1_521B8 */
// Convert a font value to its scaled coordinate when the font system is active.
f32 fn_1_521B8(s32 value) {
    if ((s8)fn_1_A5DC4() && (s32)lbl_1_bss_4E6A8 != 0) {
        return lbl_1_rodata_2788[0] * value;
    }

    return value;
}
/* fzgx:end fn_1_521B8 */

/* fzgx:begin fn_1_52250 */
#include "layout_check.h"
struct fn_1_52250_Arg0 {
    u8 pad_0[0x48];
    void *pad_48[3];
    f32 unk_54;
};

struct fn_1_52250_Arg1 {
    f32 unk_0;
    u8 pad_4[0x8];
    f32 unk_C;
};

void fn_1_52250(struct fn_1_52250_Arg0 *arg0, struct fn_1_52250_Arg1 *arg1) {
    f32 addend;
    f32 current;

    current = arg1->unk_0;
    addend = arg0->unk_54;
    current = current + addend;
    arg1->unk_0 = current;
    current = arg1->unk_C;
    current = current + addend;
    arg1->unk_C = current;
}
/* fzgx:end fn_1_52250 */

/* fzgx:begin fn_1_52270 */
extern void fn_800371F8(s32 id, FontColor color);

/* __restrict lets MWCC load the packet fields before the LR save, as retail does */
void fn_1_52270(FontDrawPacket * __restrict packet) {
    FontColor add;
    FontColor color;

    color.r = packet->color[0];
    color.g = packet->color[1];
    color.b = packet->color[2];
    color.a = 255.0f * packet->alpha;
    add.r = packet->color_add[0];
    add.g = packet->color_add[1];
    add.b = packet->color_add[2];
    add.a = 0;
    fn_800371F8(1, color);
    fn_800371F8(2, add);
    fn_80072C24(0, 4, 2, 8, 15);
    fn_80072CC4(0, 7, 7, 7, 1);
}
/* fzgx:end fn_1_52270 */

/* fzgx:begin fn_1_5233C */
#include "dolphin/gx_wgpipe.h"

extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void C_MTXPerspective(f32 *out, f32 a1, f32 a2, f32 a3, f32 a4);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);


struct fn_1_5233C_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; };
struct ShadowEntry { FontColor color; f32 x, y; };
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's table is lbl_1_rodata_2A98 (retail 0x2A98, 136 bytes: ten entries then four function pointers); PAL's fn_1_5233C copies 0x78 bytes of it
 * (li r0,15 and 15 words of 8) where USA copies 0x6C, and PAL has no lbl_1_rodata_27B0. */
struct ShadowTable { struct ShadowEntry e[10]; };
extern struct ShadowTable lbl_1_rodata_2A98;
#else
struct ShadowTable { struct ShadowEntry e[9]; };
extern struct ShadowTable lbl_1_rodata_27B0;
#endif
#ifdef __MWERKS__
extern f32 lbl_1_rodata_2764[2];
#endif
#ifdef __MWERKS__
/* The PAL/JP objects pass the address of the colour (original text); the host needs the by-value call the
 * callee takes, which changes this fragment's object under MWCC (regcheck: DIFF), so it stays host-only. */
extern u32 fn_800371F8(u32, void *);
#define SET_TEV_COLOR(c) fn_800371F8(2, &(c))
#else
extern void fn_800371F8(s32, FontColor);
#define SET_TEV_COLOR(c) fn_800371F8(2, (c))
#endif
extern void fn_8003462C(u32, u32, u32);
static inline void pos(f32 x, f32 y, f32 z) { GX_FIFO_LITERAL_F32(x); GX_FIFO_LITERAL_F32(y); GX_FIFO_LITERAL_F32(z); }
static inline f32 xy(f32 x, f32 y, f32 bias) { GX_FIFO_LITERAL_F32(x); GX_FIFO_LITERAL_F32(y); return bias; }
#define VERT(X,Y,U,V) pos((X),(Y),z); GX_FIFO_LITERAL_F32((U)); GX_FIFO_LITERAL_F32((V))
void fn_1_5233C(void *arg0, void *arg1) {
    struct ShadowTable table;
    struct fn_1_5233C_Copy88 copy;
    FontColor color;
    FontColor c0;
    FontColor c1;
    struct ShadowEntry *entry;
    f32 dx,dy,z,v0,u1,u0,v1;
    f32 bias;
    f32 *p = arg1;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    table = lbl_1_rodata_2A98;
#else
    table = lbl_1_rodata_27B0;
#endif
    entry = &table.e[(u32)*(f32 *)((u8 *)arg0+(uptr)&((struct FontDrawPacket *)0)->unk_54)];
    if (!(*(u32 *)((u8 *)arg0+0x30) & 0x10000000)) {
        copy = *(struct fn_1_5233C_Copy88 *)arg0;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
        {
            /* PAL: flag 0x80000 mirrors the image horizontally (u0 <-> u1), 0x100000 vertically (v0 <-> v1) */
            u32 flags = *(u32 *)((u8 *)arg0+0x30), swap;
            if (flags & 0x80000) { swap = copy.a[6]; copy.a[6] = copy.a[8]; copy.a[8] = swap; }
            if (flags & 0x100000) { swap = copy.a[7]; copy.a[7] = copy.a[9]; copy.a[9] = swap; }
        }
#endif
        c0 = entry->color;
        dx = entry->x;
        dy = entry->y;
        SET_TEV_COLOR(c0);
        fn_8003462C(0x80,7,16);
        xy(p[0],p[1]-dy,0.0f);
        z = -(0.1f+*(f32 *)((u8 *)&copy+0xc)); GX_FIFO_LITERAL_F32(z);
        u0=*(f32 *)((u8 *)&copy+0x18); GX_FIFO_LITERAL_F32(u0);
        v0=*(f32 *)((u8 *)&copy+0x1c); GX_FIFO_LITERAL_F32(v0);
        pos(p[3],p[4]-dy,z);
        u1=*(f32 *)((u8 *)&copy+0x20); GX_FIFO_LITERAL_F32(u1); GX_FIFO_LITERAL_F32(v0);
        pos(p[9],p[10]-dy,z); GX_FIFO_LITERAL_F32(u1);
        v1=*(f32 *)((u8 *)&copy+0x24); GX_FIFO_LITERAL_F32(v1);
        VERT(p[6],p[7]-dy,u0,v1);
        VERT(p[0],p[1]+dy,u0,v0);
        VERT(p[3],p[4]+dy,u1,v0);
        VERT(p[9],p[10]+dy,u1,v1);
        VERT(p[6],p[7]+dy,u0,v1);
        color.a=0;
        VERT(p[0]-dx,p[1],u0,v0);
        VERT(p[3]-dx,p[4],u1,v0);
        VERT(p[9]-dx,p[10],u1,v1);
        VERT(p[6]-dx,p[7],u0,v1);
        VERT(p[0]+dx,p[1],u0,v0);
        VERT(p[3]+dx,p[4],u1,v0);
        VERT(p[9]+dx,p[10],u1,v1);
        VERT(p[6]+dx,p[7],u0,v1);
        color.r=*((u8 *)&copy+0x38);
        color.g=*((u8 *)&copy+0x39);
        color.b=*((u8 *)&copy+0x3a);
        c1=color;
        SET_TEV_COLOR(c1);
    }
}
/* fzgx:end fn_1_5233C */

/* fzgx:begin fn_1_52690 */
extern u8 lbl_1_bss_646E8[0x20];  /* a GXTexObj (0x20 bytes, no pointers) */
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);

/* __restrict lets MWCC load the packet fields before the LR save, as retail does */
void fn_1_52690(FontDrawPacket * __restrict packet) {
    u32 width = packet->width, height = packet->height;

    GXInitTexObj(lbl_1_bss_646E8, packet->pixels, width, height, packet->format, 0, 0, 0);
    GXInitTexObjLOD(lbl_1_bss_646E8, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_80073778(lbl_1_bss_646E8, 0);
}
/* fzgx:end fn_1_52690 */

/* fzgx:begin fn_1_539CC */
#pragma fp_contract off
FontColor fn_1_539CC(const FontColor *a, const FontColor *b, f32 t) {
    FontColor color;
    color.r = a->r * t + b->r * ((lbl_1_rodata_2754) - t);
    color.g = a->g * t + b->g * ((lbl_1_rodata_2754) - t);
    color.b = a->b * t + b->b * ((lbl_1_rodata_2754) - t);
    color.a = a->a * t + b->a * ((lbl_1_rodata_2754) - t);
    return color;
}
/* fzgx:end fn_1_539CC */

/* fzgx:begin fn_1_53B14 noprologue */
#include "types.h"
#include "font.h"

#ifndef __MWERKS__
/* every block defines its own fzgx_pool_* objects; one file keeps them apart */
#define fzgx_pool_keep2 fzgx_pool_keep2_fn_1_53B14
#define fzgx_pool_keep3 fzgx_pool_keep3_fn_1_53B14
#define fzgx_pool_prime1 fzgx_pool_prime1_fn_1_53B14
#define fzgx_pool_prime2 fzgx_pool_prime2_fn_1_53B14
#define fzgx_pool_prime3 fzgx_pool_prime3_fn_1_53B14
#define fzgx_pool_table1 fzgx_pool_table1_fn_1_53B14
#define fzgx_pool_table2 fzgx_pool_table2_fn_1_53B14
#define fzgx_pool_table3 fzgx_pool_table3_fn_1_53B14
#endif
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);

/* 0x58-byte settings record copied from the constant table. */
typedef struct {
    u32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[7];
    f32 unk2C;
    s32 unk30;
    s32 unk34;
    u32 unk38;
    s32 unk3C[3];
    void *unk48[3];
    s32 unk54;
} Fn53B14Params;

/* retail .rodata block [lbl_1_rodata_26F8, +0x15C): the function copies the 0x58-byte
   record through the pool base and reads its constants at fixed displacements. The host copy is
   a FontDrawPacket (wider pointers): the words after the retail 22 stay zero. */
static const u32 fzgx_pool_table1[22 + (sizeof(FontDrawPacket) - 0x58) / 4] = {
	0x00000000, 0x00000000, 0x00000000, 0x3DCCCCCD, 0x3F800000, 0x3F800000,
	0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x3F800000,
	0x00000005, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
};  /* fzgx-allow: A1 retail pool bytes */

#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table2[2] = {
	0x00000000, 0x3F800000,
};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
	volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
	d = 4503599627370496.0;
}
static const u32 fzgx_pool_table3[58] = {
	0x425C0000, 0x3DCCCCCD, 0x47AFC800, 0x43F00000, 0x44200000, 0x00000000,
	0x43300000, 0x80000000, 0x3FE00000, 0x00000000, 0x3F400000, 0x00000000,
	0x3F63B4F6, 0x9FE2918E, 0x43A00000, 0x43700000, 0x437F0000, 0x3F000000,
	0x40000000, 0x40800000, 0x00000000, 0x40000000, 0x40000000, 0x00000000,
	0x3F800000, 0x3F800000, 0x9B000000, 0x40000000, 0x40000000, 0x9B000000,
	0x3F800000, 0x3F800000, 0x0000FF00, 0x40000000, 0x40000000, 0x0000FF00,
	0x3F800000, 0x3F800000, 0xFFF20000, 0x3F800000, 0x3F800000, 0xFF800000,
	0x3F800000, 0x3F800000, 0x00008000, 0x40000000, 0x40000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x3E000000, 0xFFFFFF00, 0x00000000,
	0x47800000, 0x42A00000, 0x42700000, 0x00000000,
};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
	volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
	d = 255.0;
}
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
	volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
	s = 8.0f;
}
#pragma section code_type ".text"

void fn_1_53B14(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e)
{
    Fn53B14Params params = *(const Fn53B14Params *)fzgx_pool_table1;

    params.unk0 = 12;
    params.unk4 = a;
    params.unk8 = b;
    params.unkC = e;
    if (color != NULL) {
        params.unk2C = color[3] / 255.0;
        params.unk38 = *(u32 *)color;
    }
    params.unk30 = 10;
    fn_1_50190(&params, c, d, 8.0f, 8.0f, 8.0f, 8.0f);
}
#ifndef __MWERKS__
#undef fzgx_pool_keep2
#undef fzgx_pool_keep3
#undef fzgx_pool_prime1
#undef fzgx_pool_prime2
#undef fzgx_pool_prime3
#undef fzgx_pool_table1
#undef fzgx_pool_table2
#undef fzgx_pool_table3
#endif
/* fzgx:end fn_1_53B14 */

/* fzgx:begin fn_1_53BD8 noprologue */
#include "types.h"
#include "font.h"

#ifndef __MWERKS__
/* every block defines its own fzgx_pool_* objects; one file keeps them apart */
#define fzgx_pool_keep2 fzgx_pool_keep2_fn_1_53BD8
#define fzgx_pool_keep3 fzgx_pool_keep3_fn_1_53BD8
#define fzgx_pool_keep4 fzgx_pool_keep4_fn_1_53BD8
#define fzgx_pool_prime1 fzgx_pool_prime1_fn_1_53BD8
#define fzgx_pool_prime2 fzgx_pool_prime2_fn_1_53BD8
#define fzgx_pool_prime3 fzgx_pool_prime3_fn_1_53BD8
#define fzgx_pool_prime4 fzgx_pool_prime4_fn_1_53BD8
#define fzgx_pool_table1 fzgx_pool_table1_fn_1_53BD8
#define fzgx_pool_table2 fzgx_pool_table2_fn_1_53BD8
#define fzgx_pool_table3 fzgx_pool_table3_fn_1_53BD8
#define fzgx_pool_table4 fzgx_pool_table4_fn_1_53BD8
#endif
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);

/* 0x58-byte settings record copied from the constant table. */
typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[7];
    f32 unk2C;
    s32 unk30;
    s32 unk34;
    u32 unk38;
    s32 unk3C[3];
    void *unk48[3];
    s32 unk54;
} Fn53BD8Params;

/* retail .rodata block [lbl_1_rodata_26F8, +0x164): the function copies the 0x58-byte
   record through the pool base and reads its constants at fixed displacements. The host copy is
   a FontDrawPacket (wider pointers): the words after the retail 22 stay zero. */
static const u32 fzgx_pool_table1[22 + (sizeof(FontDrawPacket) - 0x58) / 4] = {
	0x00000000, 0x00000000, 0x00000000, 0x3DCCCCCD, 0x3F800000, 0x3F800000,
	0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x3F800000,
	0x00000005, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
};  /* fzgx-allow: A1 retail pool bytes */

#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table2[2] = {
	0x00000000, 0x3F800000,
};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
	volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
	d = 4503599627370496.0;
}
static const u32 fzgx_pool_table3[58] = {
	0x425C0000, 0x3DCCCCCD, 0x47AFC800, 0x43F00000, 0x44200000, 0x00000000,
	0x43300000, 0x80000000, 0x3FE00000, 0x00000000, 0x3F400000, 0x00000000,
	0x3F63B4F6, 0x9FE2918E, 0x43A00000, 0x43700000, 0x437F0000, 0x3F000000,
	0x40000000, 0x40800000, 0x00000000, 0x40000000, 0x40000000, 0x00000000,
	0x3F800000, 0x3F800000, 0x9B000000, 0x40000000, 0x40000000, 0x9B000000,
	0x3F800000, 0x3F800000, 0x0000FF00, 0x40000000, 0x40000000, 0x0000FF00,
	0x3F800000, 0x3F800000, 0xFFF20000, 0x3F800000, 0x3F800000, 0xFF800000,
	0x3F800000, 0x3F800000, 0x00008000, 0x40000000, 0x40000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x3E000000, 0xFFFFFF00, 0x00000000,
	0x47800000, 0x42A00000, 0x42700000, 0x00000000,
};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
	volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
	d = 255.0;
}
static const u32 fzgx_pool_table4[1] = {
	0x41000000,
};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
	volatile f32 s;  /* fzgx-allow: S2 pool primer sinks */
	s = 13.0f;
}
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
	volatile f32 s;  /* fzgx-allow: S2 pool primer sinks */
	s = 26.0f;
}
#pragma section code_type ".text"

void fn_1_53BD8(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e)
{
	Fn53BD8Params params = *(const Fn53BD8Params *)fzgx_pool_table1;

	params.unk0 = 2;
	params.unk4 = a;
	params.unk8 = b;
	params.unkC = e;
	if (color != NULL) {
		params.unk2C = ((f64)*(color + 3) / 255.0);
		params.unk38 = *(u32 *)color;
	}
	params.unk30 = 10;
	fn_1_50190(&params, c, d, 13.0f, 13.0f, 26.0f, 26.0f);
}
#ifndef __MWERKS__
#undef fzgx_pool_keep2
#undef fzgx_pool_keep3
#undef fzgx_pool_keep4
#undef fzgx_pool_prime1
#undef fzgx_pool_prime2
#undef fzgx_pool_prime3
#undef fzgx_pool_prime4
#undef fzgx_pool_table1
#undef fzgx_pool_table2
#undef fzgx_pool_table3
#undef fzgx_pool_table4
#endif
/* fzgx:end fn_1_53BD8 */

/* fzgx:begin fn_1_53C9C noprologue */
#include "dolphin/types.h"
#include "font.h"

#ifndef __MWERKS__
/* every block defines its own fzgx_pool_* objects; one file keeps them apart */
#define fzgx_pool_keep2 fzgx_pool_keep2_fn_1_53C9C
#define fzgx_pool_keep4 fzgx_pool_keep4_fn_1_53C9C
#define fzgx_pool_keep6 fzgx_pool_keep6_fn_1_53C9C
#define fzgx_pool_keep8 fzgx_pool_keep8_fn_1_53C9C
#define fzgx_pool_keep10 fzgx_pool_keep10_fn_1_53C9C
#define fzgx_pool_keep12 fzgx_pool_keep12_fn_1_53C9C
#define fzgx_pool_keep14 fzgx_pool_keep14_fn_1_53C9C
#define fzgx_pool_prime3 fzgx_pool_prime3_fn_1_53C9C
#define fzgx_pool_prime5 fzgx_pool_prime5_fn_1_53C9C
#define fzgx_pool_prime7 fzgx_pool_prime7_fn_1_53C9C
#define fzgx_pool_prime9 fzgx_pool_prime9_fn_1_53C9C
#define fzgx_pool_prime11 fzgx_pool_prime11_fn_1_53C9C
#define fzgx_pool_prime13 fzgx_pool_prime13_fn_1_53C9C
#define fzgx_pool_prime15 fzgx_pool_prime15_fn_1_53C9C
#define fzgx_pool_table2 fzgx_pool_table2_fn_1_53C9C
#define fzgx_pool_table4 fzgx_pool_table4_fn_1_53C9C
#define fzgx_pool_table6 fzgx_pool_table6_fn_1_53C9C
#define fzgx_pool_table8 fzgx_pool_table8_fn_1_53C9C
#define fzgx_pool_table10 fzgx_pool_table10_fn_1_53C9C
#define fzgx_pool_table12 fzgx_pool_table12_fn_1_53C9C
#define fzgx_pool_table14 fzgx_pool_table14_fn_1_53C9C
#endif
#pragma pool_data on
#pragma section code_type ".fzgxpool"
/* the host copy is a FontDrawPacket (wider pointers): the words after the retail 24 stay zero */
static const u32 fzgx_pool_table2[24 + (sizeof(FontDrawPacket) - 0x58) / 4] = {0x00000000, 0x00000000, 0x00000000, 0x3DCCCCCD, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000005, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
    s = 55.0f;
}
static const unsigned long fzgx_pool_table4[1] = {0x3DCCCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 90000.0f;
    s = 480.0f;
    s = 640.0f;
}
static const unsigned long fzgx_pool_table6[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
    d = 0.5;
    s = 0.75f;
}
static const unsigned long fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.002405626;
    s = 320.0f;
    s = 240.0f;
    s = 255.0f;
    s = 0.5f;
    s = 2.0f;
    s = 4.0f;
}
static const unsigned long fzgx_pool_table10[31] = {0x00000000, 0x40000000, 0x40000000, 0x00000000, 0x3F800000, 0x3F800000, 0x9B000000, 0x40000000, 0x40000000, 0x9B000000, 0x3F800000, 0x3F800000, 0x0000FF00, 0x40000000, 0x40000000, 0x0000FF00, 0x3F800000, 0x3F800000, 0xFFF20000, 0x3F800000, 0x3F800000, 0xFF800000, 0x3F800000, 0x3F800000, 0x00008000, 0x40000000, 0x40000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.125f;
}
static const unsigned long fzgx_pool_table12[2] = {0xFFFFFF00, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 65536.0f;
    s = 80.0f;
    s = 60.0f;
}
static const unsigned long fzgx_pool_table14[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 255.0;
    s = 8.0f;
    s = 13.0f;
    s = 26.0f;
    s = 0.009999999776482582f;
    d = 0.0005;
}
#pragma section code_type ".text"
typedef struct Pk {
    s32 a;
    f32 x, y, z;
    s32 pad1[7];
    f32 al;
    s32 b;
    s32 pad2;
    s32 col;
    s32 pad3[3];
    void *pad48[3];
    s32 pad54;
} Pk;

extern const FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495C8(u8);
extern void fn_1_4A0D8(const char *);
extern f32 fn_1_4B068(const char *);
extern f32 fn_1_4B090(const char *);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);

void fn_1_53C9C(u8 *color, const char *id, f32 x, f32 y, f32 z, f32 s, f32 t)
{
    f32 s_local = s;
    Pk p;
    f32 tmp_call5;
    f32 a, b;
    if (z < 0.01f) {
        z = 0.01f;
    }
    fn_1_496FC(x, y);
    fn_1_4954C(z - 0.0005);
    fn_1_4955C(t, t);
    fn_1_495C8(9);
    fn_1_4A0D8(id);
    tmp_call5 = fn_1_4B068(id);
    a = tmp_call5;
    s_local = s_local * t;
    a = s_local + a;
    b = s_local + fn_1_4B090(id);
    p = *(const Pk *)fzgx_pool_table2;
    p.a = 12;
    p.x = x;
    p.y = y;
    p.z = z;
    if (color != 0) {
        p.al = color[3] / 255.0;
        p.col = *(s32 *)color;
    }
    p.b = 10;
    fn_1_50190(&p, a, b, 8.0f, 8.0f, 8.0f, 8.0f);
}
#ifndef __MWERKS__
#undef fzgx_pool_keep2
#undef fzgx_pool_keep4
#undef fzgx_pool_keep6
#undef fzgx_pool_keep8
#undef fzgx_pool_keep10
#undef fzgx_pool_keep12
#undef fzgx_pool_keep14
#undef fzgx_pool_prime3
#undef fzgx_pool_prime5
#undef fzgx_pool_prime7
#undef fzgx_pool_prime9
#undef fzgx_pool_prime11
#undef fzgx_pool_prime13
#undef fzgx_pool_prime15
#undef fzgx_pool_table2
#undef fzgx_pool_table4
#undef fzgx_pool_table6
#undef fzgx_pool_table8
#undef fzgx_pool_table10
#undef fzgx_pool_table12
#undef fzgx_pool_table14
#endif
/* fzgx:end fn_1_53C9C */

/* fzgx:begin fn_1_53E40 noprologue */
#include "types.h"
#include "font.h"

#ifndef __MWERKS__
/* every block defines its own fzgx_pool_* objects; one file keeps them apart */
#define fzgx_pool_keep2 fzgx_pool_keep2_fn_1_53E40
#define fzgx_pool_keep3 fzgx_pool_keep3_fn_1_53E40
#define fzgx_pool_keep4 fzgx_pool_keep4_fn_1_53E40
#define fzgx_pool_prime1 fzgx_pool_prime1_fn_1_53E40
#define fzgx_pool_prime2 fzgx_pool_prime2_fn_1_53E40
#define fzgx_pool_prime3 fzgx_pool_prime3_fn_1_53E40
#define fzgx_pool_prime4 fzgx_pool_prime4_fn_1_53E40
#define fzgx_pool_table1 fzgx_pool_table1_fn_1_53E40
#define fzgx_pool_table2 fzgx_pool_table2_fn_1_53E40
#define fzgx_pool_table3 fzgx_pool_table3_fn_1_53E40
#define fzgx_pool_table4 fzgx_pool_table4_fn_1_53E40
#endif
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495C8(u8);
extern void fn_1_4A0D8(const char *);
extern f32 fn_1_4B068(const char *);
extern f32 fn_1_4B090(const char *);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);

/* 0x58-byte settings record copied from the constant table. */
typedef struct {
	u32 field_0;
	f32 field_4;
	f32 field_8;
	f32 field_c;
	u8 pad_10[0x1c];
	f32 field_2c;
	u32 field_30;
	u8 pad_34[4];
	u32 field_38;
	u8 pad_3c[0xc];
	void *pad_48[3];
	u8 pad_54[4];
} Record;

/* retail .rodata block [lbl_1_rodata_26F8, +0x170): the function reads the 0x58-byte
   record through the pool base, the share of the TU pool after it is baked below. The host copy is
   a FontDrawPacket (wider pointers): the words after the retail 22 stay zero. */
static const u32 fzgx_pool_table1[22 + (sizeof(FontDrawPacket) - 0x58) / 4] = {
	0x00000000, 0x00000000, 0x00000000, 0x3DCCCCCD, 0x3F800000, 0x3F800000,
	0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x3F800000,
	0x00000005, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
};  /* fzgx-allow: A1 retail pool bytes */

#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table2[2] = {
	0x00000000, 0x3F800000,
};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
	volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
	d = 4503599627370496.0;
}
static const u32 fzgx_pool_table3[58] = {
	0x425C0000, 0x3DCCCCCD, 0x47AFC800, 0x43F00000, 0x44200000, 0x00000000,
	0x43300000, 0x80000000, 0x3FE00000, 0x00000000, 0x3F400000, 0x00000000,
	0x3F63B4F6, 0x9FE2918E, 0x43A00000, 0x43700000, 0x437F0000, 0x3F000000,
	0x40000000, 0x40800000, 0x00000000, 0x40000000, 0x40000000, 0x00000000,
	0x3F800000, 0x3F800000, 0x9B000000, 0x40000000, 0x40000000, 0x9B000000,
	0x3F800000, 0x3F800000, 0x0000FF00, 0x40000000, 0x40000000, 0x0000FF00,
	0x3F800000, 0x3F800000, 0xFFF20000, 0x3F800000, 0x3F800000, 0xFF800000,
	0x3F800000, 0x3F800000, 0x00008000, 0x40000000, 0x40000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x3E000000, 0xFFFFFF00, 0x00000000,
	0x47800000, 0x42A00000, 0x42700000, 0x00000000,
};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
	volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
	d = 255.0;
}
static const u32 fzgx_pool_table4[1] = {
	0x41000000,
};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
	volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
	s = 13.0f;
	s = 26.0f;
}
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
	volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
	s = 0.009999999776482582f;
	d = 0.0005;
}
#pragma section code_type ".text"

void fn_1_53E40(u8 *color, const char *name, f32 x, f32 y, f32 z, f32 w, f32 h)
{
	f32 total;
	f32 delta;

	if (z < 0.01f) {
		z = 0.01f;
	}
	fn_1_496FC(x, y);
	fn_1_4954C((z - 0.0005));
	fn_1_4955C(h, h);
	fn_1_495C8(9);
	fn_1_4A0D8(name);
	total = w * h + fn_1_4B068(name);
	delta = w * h + fn_1_4B090(name);

	{
		Record rec = *(const Record *)fzgx_pool_table1;

		rec.field_0 = 2;
		rec.field_4 = x;
		rec.field_8 = y;
		rec.field_c = z;
		if (color != 0) {
			rec.field_2c = (color[3] / 255.0);
			rec.field_38 = *(u32 *)color;
		}
		rec.field_30 = 10;

		fn_1_50190(&rec, total, delta, 13.0f, 13.0f, 26.0f, 26.0f);
	}
}
#ifndef __MWERKS__
#undef fzgx_pool_keep2
#undef fzgx_pool_keep3
#undef fzgx_pool_keep4
#undef fzgx_pool_prime1
#undef fzgx_pool_prime2
#undef fzgx_pool_prime3
#undef fzgx_pool_prime4
#undef fzgx_pool_table1
#undef fzgx_pool_table2
#undef fzgx_pool_table3
#undef fzgx_pool_table4
#endif
/* fzgx:end fn_1_53E40 */

/* fzgx:begin fn_1_53FE4 noprologue */
#include "font.h"

#ifndef __MWERKS__
/* the prologue declares lbl_1_rodata_2754 as an f32; this block's struct view is the same object */
#define lbl_1_rodata_2754 lbl_1_rodata_2754_53FE4_decl
#endif
extern const struct fn_1_53FE4_lbl_1_rodata_2754_pool {
    f32 unk_0;
} lbl_1_rodata_2754;
#ifndef __MWERKS__
#undef lbl_1_rodata_2754
extern const f32 lbl_1_rodata_2754;
#define lbl_1_rodata_2754 (*(const struct fn_1_53FE4_lbl_1_rodata_2754_pool *)&lbl_1_rodata_2754)
#endif

extern const struct fn_1_53FE4_lbl_1_rodata_2868_pool {
    f32 unk_0;
} lbl_1_rodata_2868;
extern u16 fn_1_486C4(u32);
extern u16 fn_1_48690(u32);
extern int fn_1_4F734(FontDrawPacket *);

typedef struct {
    u32 p;
    u8 pad[0xC];
    f32 f10, f14, f18, f1c, f20, f24;
} Fn53Obj;

#pragma opt_propagation off
void fn_1_53FE4(Fn53Obj *arg, u8 idx) {
    u32 p;
    s16 h;
    s16 w;
    f32 iw;
    f32 ih;
    s16 x;
    s16 y;
    Fn53Obj *obj;
    obj = arg;
    p = obj->p;
    x = (idx % 10) * 20;
    y = (idx / 10) * 20;
    w = fn_1_486C4(p);
    h = fn_1_48690(p);
    ih = lbl_1_rodata_2754.unk_0 / h;
    iw = lbl_1_rodata_2754.unk_0 / w;
    obj->f10 = obj->f10 * (lbl_1_rodata_2868.unk_0 * ih);
    obj->f14 = obj->f14 * (lbl_1_rodata_2868.unk_0 * iw);
    obj->f18 = x * ih;
    obj->f1c = y * iw;
    obj->f20 = ih * (x + 20);
    obj->f24 = iw * (y + 20);
    fn_1_4F734((FontDrawPacket *)obj);
}
#pragma opt_propagation reset
#ifndef __MWERKS__
#undef lbl_1_rodata_2754
#endif
/* fzgx:end fn_1_53FE4 */

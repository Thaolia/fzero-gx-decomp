/* Previously matched Japan/PAL units of screen_effect_b.c, retained until that TU matches those releases as one unit. */
#include "version.h"
#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/rob_object.h"
#include "mmu_addr.h"
#include "fzgx_endian.h"
#include "gcmf_be.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"
#include "rel/main_rel/car.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "fzgx_ppcfp.h"
#include "font.h"
#include "fpscr.h"
#include "fzgx_interior.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/screen_fade.h"
#include "game/vec3.h"
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/burner_fx_entry.h"

/* noprologue blocks are also compiled alone; compiled with this prologue they use its declarations */
#define SCREEN_EFFECT_B_C_PROLOGUE

typedef struct {
u32 flags;
s32 count;
void *entries;
} Sig_fn_1_7A67C_EffectTable;

struct fn_1_7A240_lbl_1_rodata_3278 {
u8 pad_0[0x54];
f32 unk_54;
u8 pad_58[0x18];
f32 unk_70;
u8 pad_74[0xC];
f32 unk_80;
u8 pad_84[0x28];
f32 unk_AC;
f32 unk_B0;
};

typedef struct {
u8 pad_0[0x8];
u8 unk_8[0xC];
f32 unk_14;
} EffectObj;

typedef struct {
u8 pad_0[0x2C];
f32 unk_2C;
} CameraLike;

typedef struct {
f32 x;
f32 y;
f32 z;
} Fn183D28Vec3;

typedef struct {
    u32 flags;
    s32 count;
    void *nodes;
} EffectManager;

typedef struct Sig_fn_80036070_Fn80036070Data {
    u32 flags;
    u8 pad_04[4];
    u32 dimensions;
    u32 scaled_value;
    u8 pad_10[4];
    u32 value_14;
    u8 pad_18[7];
    u8 enabled;
} Sig_fn_80036070_Fn80036070Data;

typedef struct {
    u8 unk00[0x2c];
    f32 value;
} GlobalData;

typedef struct {
    u32 flags;
    s32 count;
    void *entries;
} EffectTable;
extern void fn_1_4E638(s32 arg);
extern s32 fn_8006FDEC(void);
extern void fn_1_79810(void);
extern void fn_1_79948(void);
extern void fn_1_791B0(void);
extern void fn_1_9A1E8(void);
extern void fn_1_9A864(void);
extern u8 fn_1_7B074(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_14CB4(void);
extern void fn_1_FA84(void);
extern void lbl_8006E1B0(void *arg0, void *arg1);
extern FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51990(void *obj);
extern void fn_1_D07E0(f32 arg0, f32 arg1, f32 arg2);
extern void fn_80038EEC(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z);
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80036070(const Sig_fn_80036070_Fn80036070Data *, u32 *, u16 *, u16 *, u32 *, u32 *, u32 *, u8 *);
extern void fn_8006F120(Vec3 *arg0, Vec3 *arg1);
extern f32 fn_8006F774(f32 arg0, f32 arg1);
extern CameraLike *lbl_801A6D00;

#ifdef __MWERKS__
extern ScreenFx lbl_1_bss_6D758;
#else
#define lbl_1_bss_6D758 (screen_fade.idle)
#endif

#if !defined(__MWERKS__) && defined(VERSION_GFZP01)
/* PAL .rodata 0x3568: the base of the TU's pool. The functions below read five floats of it (0x54, 0x70, 0x80,
 * 0xAC, 0xB0) that retail keeps in neighbouring objects (lbl_1_rodata_32CC, lbl_1_rodata_35D0), so the host
 * defines the whole 0xB4-byte extent as this one object; the bytes before 0x54 (the five-entry table, the
 * pool constants) are never read by this file and stay zero. Not const: the usage spots assign its address to
 * a plain pointer. The Japanese release keeps the extern. */
static struct fn_1_7A240_lbl_1_rodata_3278 lbl_1_rodata_3278 = {
    .unk_54 = 1.0f,
    .unk_70 = 0.0f,
    .unk_80 = 240.0f,
    .unk_AC = 0x1p-23f, /* 1.1920929e-7 */
    .unk_B0 = 2.0f,
};
#else
extern struct fn_1_7A240_lbl_1_rodata_3278 lbl_1_rodata_3278;
#endif
extern f32 fn_1_A71AC(void);
extern void *fn_1_7A67C(EffectTable *table);

/* fzgx:begin fn_1_789AC noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"

extern void fn_1_79810(void);
extern void fn_1_79948(void);
extern void fn_1_791B0(void);
extern void fn_1_9A1E8(void);

void fn_1_789AC(void) {
    fn_1_79810();
    fn_1_79948();
    fn_1_791B0();
    fn_1_9A1E8();
    lbl_1_data_1DFA4.unk_4 = 0;
}
/* fzgx:end fn_1_789AC */

/* fzgx:begin fn_1_79100 */
// Release the active screen-effect resources and reset the effect state.
void fn_1_79100(void) {
    fn_1_9A864();

    if (!fn_1_7B074()) {
        if (lbl_1_bss_6D770 != 0 || lbl_1_bss_6D774 != 0) {
            fn_8006FDEC();
        }

        if (lbl_1_bss_6D770 != 0) {
            fn_80071718((void *)lbl_1_bss_6D770);
            lbl_1_bss_6D770 = 0;
        }

        if (lbl_1_bss_6D774 != 0) {
            fn_800711A8((void *)lbl_1_bss_6D774);
            lbl_1_bss_6D774 = 0;
        }
    }

    fn_1_14CB4();
    fn_1_FA84();
    lbl_1_data_1DFA4.unk_8 = -1;
}
/* fzgx:end fn_1_79100 */

/* fzgx:begin fn_1_791B0 */
/* a model table entry (fn_80078DA8): two 32-bit handles, the model and its name */
typedef struct {
    u32 unk_0;
    u32 unk_4;
} ScreenEffectEntry;
#define SCREEN_EFFECT_ENTRY_NAME(e) ((const u8 *)FZGX_MMU_ADDR((e).unk_4))

typedef struct {
    s32 count;
    u8 pad_4[0x4];
    ScreenEffectEntry *entries;
} ScreenEffectTable;

#pragma opt_common_subs off
void fn_1_791B0(void) {
    struct { s32 value; } i;
    ScreenEffectTable *table;

    lbl_1_bss_6D778 = 0;
    if (lbl_1_data_1DFA4.unk_8 < 0) {
        return;
    }

    table = (ScreenEffectTable *)lbl_1_bss_6D774;
    if (table == 0) {
        return;
    }

    for (i.value = 0; i.value < table->count; i.value++) {
        if (SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[0] == 'C' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[3] == '_' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[4] == 'M' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[5] == 'A' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[6] == 'P' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[7] == '\0') {
            lbl_1_bss_6D778 = (void *)FZGX_MMU_ADDR(((ScreenEffectEntry *)(table->entries))[i.value].unk_0);
            return;
        }
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_791B0 */

/* fzgx:begin fn_1_7926C */
#pragma section code_type ".fzgxpool"
static const u32 fn_1_7926C_fzgx_pool_table1[1] = {0x04050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_1_7926C_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -200.0f;
    s = 1000.0f;
}
static const u32 fn_1_7926C_fzgx_pool_table3[3] = {0x006E9600, 0x08050000, 0xC3480000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_1_7926C_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 2000.0f;
}
static const u32 fn_1_7926C_fzgx_pool_table5[3] = {0x0A0A2800, 0x07040000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_1_7926C_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3000.0f;
}
static const u32 fn_1_7926C_fzgx_pool_table7[3] = {0x171A1D00, 0x0C020000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_1_7926C_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 820.0f;
}
static const u32 fn_1_7926C_fzgx_pool_table9[3] = {0x6E787900, 0xFF040000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_1_7926C_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 100.0f;
}
static const u32 fn_1_7926C_fzgx_pool_table11[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_1_7926C_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.03125f;
    s = 1.0f;
    d = 4503601774854144.0;
    d = 4503599627370496.0;
    s = 0.01666666753590107f;
}
static const u32 fn_1_7926C_fzgx_pool_table13[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fn_1_7926C_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_7926C_fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 640.0f;
    s = 480.0f;
    s = 320.0f;
    s = 240.0f;
    s = 0.029999999329447746f;
    s = 0.75f;
    s = 0.019999999552965164f;
    s = 1.5f;
    s = 360.0f;
    s = 128.0f;
    s = 0.5f;
    s = 8.0f;
    s = 408.0f;
}
#pragma section code_type ".text"

typedef struct fn_1_7926C_Entry {
    f32 unk_0;
    f32 unk_4[3];
    f32 unk_10[3];
} fn_1_7926C_Entry;

#define fn_1_7926C_color fn_1_7926C_fzgx_pool_table13
/* the map model is loaded file data: its texture count (+0x18) is big-endian and its texture object array (+0x24) is a
   32-bit handle written by fn_80078F0C */
#define fn_1_7926C_tex_count() FZGX_BE16_LOAD((u8 *)lbl_1_bss_6D778 + 0x18)
#define fn_1_7926C_tex_base() ((u8 *)FZGX_MMU_ADDR(*(u32 *)((u8 *)lbl_1_bss_6D778 + 0x24)))

void fn_1_7926C(s32 arg0) {
    f32 fzgx_live;
    FontDrawPacket packet;
    FontDrawPacket packet2;
    u32 texture;
    u32 texture2;
    u32 format;
    u32 unused14;
    u32 unused10;
    u16 width;
    u16 height;
    u8 flag;
    fn_1_7926C_Entry *entry;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 dx;
    f32 dy;
    s32 idx;

    fn_80038EEC(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    fn_80074188(0, 0, 640, 480);
    fn_1_4E638(0);

    if (arg0 != 0) {
        packet = lbl_1_rodata_26F8;
        packet.image = VERSION_SELECT(0x9458, 0x9458, 0x9457);
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z += 0.03f;
        packet.alpha = 0.75f;
        fn_1_4F734(&packet);
    }

    if (fn_1_7926C_tex_count() > 1) {
        fn_80036070((const Sig_fn_80036070_Fn80036070Data *)(fn_1_7926C_tex_base() + 0x20),
                    &texture2, &width, &height, &format, &unused14, &unused10, &flag);
        texture2 += 0x80000000;
        packet2 = lbl_1_rodata_26F8;
        packet2.x = 0.0f;
        packet2.y = 0.0f;
        packet2.z += 0.02f;
        packet2.flags |= 0x800000;
        packet2.format = format;
        packet2.width = width;
        packet2.height = height;
        packet2.pixels = (void *)FZGX_MMU_ADDR(texture2);
    }

    fn_80036070((const Sig_fn_80036070_Fn80036070Data *)fn_1_7926C_tex_base(),
                &texture, &width, &height, &format, &unused14, &unused10, &flag);
    texture += 0x80000000;
    packet = lbl_1_rodata_26F8;

    if (arg0 != 0) {
        packet.scale_x = 1.5f;
        packet.scale_y = 1.5f;
        x = 480.0f;
        y = 360.0f + (128.0f * (0.5f * packet.scale_x));
    } else {
        packet.scale_x = 1.0f;
        packet.scale_y = 1.0f;
        x = (640.0f - (128.0f * (0.5f * packet.scale_x))) - 8.0f;
        y = 408.0f;
    }

    w = width;
    h = height;
    dx = (0.5f * w) * packet.scale_x;
    dy = h * packet.scale_y;
    x -= dx;
    y -= dy;
    packet.x = x;
    packet.y = y;
    packet.z += 0.02f;
    packet.flags |= 0x800000;
    packet.format = format;
    packet.width = width;
    packet.height = height;
    packet.pixels = (void *)FZGX_MMU_ADDR(texture);
    *(u32 *)packet.color = fn_1_7926C_color[0];

    if (fn_1_7926C_tex_count() > 1) {
        fn_1_51914(&packet2);
        fn_1_51990(&packet);
    }
    fn_1_4F734(&packet);

    idx = lbl_1_data_1DFA4.unk_8;
    idx = ((u32)idx < 46) ? idx : 0;
    entry = &((fn_1_7926C_Entry *)&lbl_1_data_1DFB0)[idx];
    fn_8006F120((Vec3 *)entry->unk_4, (Vec3 *)entry->unk_10);
    fn_8006F774(width * packet.scale_x, height * packet.scale_y);
    fzgx_live = entry->unk_0;
    fn_1_D07E0(fzgx_live, x, y);
    fn_8006F774(640.0f, 480.0f);
}
#undef fn_1_7926C_color
#undef fn_1_7926C_tex_count
#undef fn_1_7926C_tex_base
/* fzgx:end fn_1_7926C */

/* fzgx:begin fn_1_79C88 */
typedef struct {
    u32 type;
    BurnerFxName unk04;
    void *resource;
    f32 threshold;
} EffectNode;

typedef struct {
    u8 unk00[0x14];
    f32 scale;
} EffectData;

typedef struct {
    u8 unk00[0x8];
    f32 angle;
} EffectResult;

static inline f32 fn_1_79C88_operand(f32 left, f32 right) { return left * right; }
sptr fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value) {
    void * fzgx_live;
    EffectData *data;
    f32 *rodata = (((f32 *)&lbl_1_rodata_3278));
    EffectNode *node;
    EffectResult result;
    f32 phase;
    f32 limit;
    f32 inv;
    f32 factor;
    f32 tmp;
    s32 index;
    s32 i;

#ifndef __MWERKS__
    if (manager == NULL) {
        return 0; /* a model entry with offset 0: NULL on the host, the file header on retail */
    }
#endif
    node = (EffectNode *)manager->nodes;
    data = (EffectData *)node->resource;
    if (((0) == data)) {
        return 0;
    }

    lbl_8006E1B0(GCMF_CENTER((u8 *)data), &result);
    phase = -result.angle;
    limit = -((GlobalData *)lbl_801A6D00)->value;
    if ((manager->flags & 2) != 0) {
        if (limit < rodata[43]) {
            index = 0;
        } else {
            index = 0;
            while (index < manager->count) {
                if (limit < node->threshold) {
                    break;
                }
                index++;
                node++;
            }
        }
    } else {
        if (phase < rodata[43]) {
            index = 0;
        } else {
            tmp = rodata[44] * GCMF_RADIUS((u8 *)data);
            value = tmp * value;
            factor = phase * fn_1_A71AC();
            inv = rodata[32];
            index = 0;
            while (index < manager->count) {
                if (value > fn_1_79C88_operand((node->threshold / inv), factor)) {
                    break;
                }
                index++;
                node++;
            }
        }
    }

    if (node->resource != 0 && index < manager->count) {
        if (reverse != 0) {
            for (i = index; i < manager->count; i++) {
                if (node->resource == 0) {
                    break;
                }
                node++;
            }
            node--;
        }
        if (out != 0) {
            *out = node->type;
        }
        fzgx_live = node->resource;
        return (sptr)fzgx_live;
    }
    if (out != 0) {
        *out = 0;
    }
    return 0;
}
/* fzgx:end fn_1_79C88 */

/* fzgx:begin fn_1_79E54 */
typedef BurnerFxFrame fn_1_79E54_EffectEntry;
static inline f32 fn_1_79E54_effect_clamp_final(f32 low, f32 high, f32 value)
{
if (value < low) {
return low;
} else {
return value > high ? high : value;
}
}
void *fn_1_79E54(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, s32 advance, f32 scale) { s32 n31;
s32 n30;
struct fn_1_7A240_lbl_1_rodata_3278 *c;
Sig_fn_1_7A67C_EffectTable *tbl;
EffectObj *obj;
fn_1_79E54_EffectEntry *e;
s32 i;
s32 has1;
s32 has40;
s32 count;
f32 result;
f32 depth;
f32 dist;
f32 blend;
f32 factor;
f32 t;
f32 k;
f32 prevTime;
fn_1_79E54_EffectEntry *p;
Fn183D28Vec3 pos;
blend = scale;
c = &lbl_1_rodata_3278;
*outF = c->unk_54;
e = (fn_1_79E54_EffectEntry *)arg0->entries;
obj = (EffectObj *)e->unk_8;
if (obj == ((void *)0) ) {
return ((void *)0) ;
}
tbl = arg0;
count = tbl->count;
has40 = tbl->flags & 0x40;
has1 = tbl->flags & 1;
n30 = has40 ? count - 2 : count;
n31 = has1 ? n30 - 1 : n30;
if (tbl->flags & 0x80) {
result = c->unk_70;
} else {
result = lbl_1_data_4;
}
lbl_8006E1B0((Fn183D28Vec3 *)GCMF_CENTER((u8 *)obj), &pos);
depth = -pos.z;
dist = -lbl_801A6D00->unk_2C;
if (tbl->flags & 2) {
if (dist < c->unk_AC) {
i = 0;
} else {
for (i = 0; i < tbl->count; i++, e++) {
if (dist < e->time) {
if (has1) {
result = dist;
p = (fn_1_79E54_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
t = (dist - prevTime) / (p->time - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (!(tbl->flags & 0x80)) {
factor = c->unk_B0 * GCMF_RADIUS((u8 *)obj);
blend = factor * blend;
result = c->unk_80 * blend / (depth * fn_1_A71AC());
} else if (!has1) {
result = dist;
}
}
break;
}
}
}
} else {
if (depth < c->unk_AC) {
i = 0;
} else {
f32 factorB = c->unk_B0 * GCMF_RADIUS((u8 *)obj);
blend = factorB * blend;
k = depth * fn_1_A71AC();
for (i = 0; i < n31; i++, e++) {
t = e->time / c->unk_80;
if (blend > t * k) {
if (has1) {
result = c->unk_80 * blend / k;
p = (fn_1_79E54_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
t = (result - prevTime) / (p->time - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (tbl->flags & 0x80) {
result = dist;
} else if (!has1) {
result = c->unk_80 * blend / k;
}
}
break;
}
}
}
}
if (e->unk_8 != ((void *)0) && i < n31) {
if (advance && i != n31 - 1) {
    s32 j;
    for (j = i; j < n31 - 1; j++) {
        e++;
        if (!e->unk_8) {
            e--;
            break;
        }
    }
}
if (has40) {
struct { f32 low; f32 high; } bounds;
f32 endTime;
if (*outF >= (bounds.high = c->unk_54)) {
p = (fn_1_79E54_EffectEntry *)tbl->entries + count - 1;
endTime = p->time;
t = (endTime - result) / (endTime - p[-1].time);
bounds.low = c->unk_70;
*outF = fn_1_79E54_effect_clamp_final(bounds.low, bounds.high, t);
}
}
if (*outF > c->unk_70) {
if (outId != ((void *)0) ) {
*outId = e->id;
}
return e->unk_8;
}
}
if (outId != ((void *)0) ) {
*outId = 0;
}
return ((void *)0) ;
}
/* fzgx:end fn_1_79E54 */

/* fzgx:begin fn_1_7A240 */
typedef BurnerFxFrame fn_1_7A240_EffectEntry;
#if !FZGX_RETAIL_LAYOUT
/* The table the caller passes as arg3 is one of the data units' (BurnerFxEntry, narrow third word):
   read it as stage frames through a copy (its tables hold one or two elements). */
static Sig_fn_1_7A67C_EffectTable *fn_1_7A240_data_table(const Sig_fn_1_7A67C_EffectTable *src, Sig_fn_1_7A67C_EffectTable *dst, BurnerFxFrame *frames) {
    const BurnerFxEntry *in = (const BurnerFxEntry *)src->entries;
    s32 n = src->count < 8 ? src->count : 8;
    s32 k;
    for (k = 0; k < n; k++) {
        frames[k].id = in[k].id;
        frames[k].unk_4 = in[k].unk_4;
        frames[k].unk_8 = BURNER_FX_SLOT_PTR(in[k].unk_8);
        frames[k].time = in[k].time;
    }
    dst->flags = src->flags;
    dst->count = n;
    dst->entries = frames;
    return dst;
}
#endif
static inline f32 fn_1_7A240_effect_clamp_final(f32 low, f32 high, f32 value)
{
if (value < low) {
return low;
} else {
return value > high ? high : value;
}
}
void *fn_1_7A240(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, Sig_fn_1_7A67C_EffectTable *arg3, f32 scale) { s32 n31;
s32 n30;
struct fn_1_7A240_lbl_1_rodata_3278 *c;
Sig_fn_1_7A67C_EffectTable *tbl;
EffectObj *obj;
fn_1_7A240_EffectEntry *e;
s32 i;
s32 has1;
s32 has40;
s32 count;
f32 result;
f32 depth;
f32 dist;
f32 factor;
f32 t;
f32 k;
f32 prevTime;
fn_1_7A240_EffectEntry *p;
Fn183D28Vec3 pos;
#if !FZGX_RETAIL_LAYOUT
Sig_fn_1_7A67C_EffectTable hostTable;
BurnerFxFrame hostFrames[8];
#endif
c = &lbl_1_rodata_3278;
*outF = c->unk_54;
obj = (EffectObj *)((fn_1_7A240_EffectEntry *)arg0->entries)->unk_8;
if (obj == ((void *)0) ) {
return ((void *)0) ;
}
if (arg3 != ((void *)0) ) {
tbl = arg3;
} else {
tbl = arg0;
}
#if !FZGX_RETAIL_LAYOUT
if (arg3 != ((void *)0) ) tbl = fn_1_7A240_data_table(arg3, &hostTable, hostFrames);
#endif
count = tbl->count;
has40 = tbl->flags & 0x40;
e = (fn_1_7A240_EffectEntry *)tbl->entries;
has1 = tbl->flags & 1;
n30 = has40 ? count - 2 : count;
n31 = has1 ? n30 - 1 : n30;
if (tbl->flags & 0x80) {
result = c->unk_70;
} else {
result = lbl_1_data_4;
}
lbl_8006E1B0((Fn183D28Vec3 *)GCMF_CENTER((u8 *)obj), &pos);
depth = -pos.z;
if (arg0->flags & 2) {
dist = -lbl_801A6D00->unk_2C;
} else {
dist = depth;
}
if (arg3 != ((void *)0) ) {
dist -= GCMF_RADIUS((u8 *)obj);
}
if (tbl->flags & 2) {
if (dist < c->unk_AC) {
i = 0;
} else {
for (i = 0; i < tbl->count; i++, e++) {
if (dist < e->time) {
if (has1) {
result = dist;
p = (fn_1_7A240_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
t = (dist - prevTime) / (p->time - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (!(tbl->flags & 0x80)) {
factor = c->unk_B0 * GCMF_RADIUS((u8 *)obj);
scale = factor * scale;
result = c->unk_80 * scale / (depth * fn_1_A71AC());
} else if (!has1) {
result = dist;
}
}
break;
}
}
}
} else {
if (depth < c->unk_AC) {
i = 0;
} else {
f32 factorB = c->unk_B0 * GCMF_RADIUS((u8 *)obj);
f32 scaled = factorB * scale;
k = depth * fn_1_A71AC();
for (i = 0; i < n31; i++, e++) {
t = e->time / c->unk_80;
if (scaled > t * k) {
if (has1) {
result = c->unk_80 * scaled / k;
p = (fn_1_7A240_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
t = (result - prevTime) / (p->time - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (tbl->flags & 0x80) {
result = dist;
} else if (!has1) {
result = c->unk_80 * scaled / k;
}
}
break;
}
}
}
}
if (e->unk_8 != ((void *)0) && i < n31) {
if (arg3 != ((void *)0) ) {
obj = fn_1_7A67C( (EffectTable *)(Sig_fn_1_7A67C_EffectTable *)(arg0));
}
if (has40) {
struct { f32 low; f32 high; } bounds;
f32 endTime;
if (*outF >= (bounds.high = c->unk_54)) {
p = (fn_1_7A240_EffectEntry *)tbl->entries + count - 1;
endTime = p->time;
t = (endTime - result) / (endTime - p[-1].time);
bounds.low = c->unk_70;
*outF = fn_1_7A240_effect_clamp_final(bounds.low, bounds.high, t);
}
}
if (*outF > c->unk_70 && obj != ((void *)0) ) {
if (outId != ((void *)0) ) {
*outId = e->id;
}
return obj;
}
}
if (outId != ((void *)0) ) {
*outId = 0;
}
return ((void *)0) ;
}
/* fzgx:end fn_1_7A240 */

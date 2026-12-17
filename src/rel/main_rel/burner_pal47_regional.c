/* PAL (GFZP01) code-only regional fragments of rel/main_rel/burner.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "fzgx_ppcfp_expr.h"
#include "fzgx_rgba8.h"
#include "game/main_rel/car_types.h"
#include "mmu_addr.h"
#include "rel/main_rel/globals.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSFastCast.h"
#include "lc_mtx.h"
#include "mathutil_mtxA_set_translate.h"
#include "rel/main_rel/burner_obj.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#include "rel/main_rel/game_mode.h"
#endif
extern int lbl_801A6410;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_800794F0(void *dst, void *src, s32 size);
extern void lbl_8006D7B0(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void *memset(void *dest, int value, size_t size);
extern u32 fn_1_584AC(void);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006DB74(void *);
typedef struct {
    BurnerObj *prev;
    BurnerObj *next;
    s8 used[120];
    BurnerObj objs[120];
} BurnerPool;
void fn_1_9885C(BurnerObj *arg0);
void fn_1_988D8(BurnerObj *obj, BurnerType *type);
void fn_1_988DC(BurnerObj *arg0, BurnerType *type);
void fn_1_98E18(BurnerObj *b, BurnerType *type);
void fn_1_9A0A4(void);
void *fn_1_986A4(void);
void fn_1_987D0(BurnerObj *obj);
void fn_1_98804(BurnerObj *obj);
void fn_1_98840(BurnerObj *obj);
void fn_1_98640(BurnerObj *src);
extern BurnerType lbl_1_data_27DE0[2];
extern f32 lbl_1_bss_6EA00;
extern BurnerPool *lbl_1_bss_6EA04;
extern u32 lbl_1_bss_6EA08;
extern s32 lbl_1_bss_6EA0C;


void fn_1_98230(void);

void fn_1_9835C(void);
typedef Vec3 Fn1983CCVec3;
typedef struct {
    u8 unk_00[0x03];
    s8 unk_03;
    u8 unk_04[0x3C];
    s8 unk_40;
    u8 unk_41[0x03];
    Fn1983CCVec3 unk_44;
    Fn1983CCVec3 unk_50;
    f32 unk_5C;
    f32 unk_60;
    f32 unk_64;
    f32 unk_68;
    f32 unk_6C;
    f32 unk_70;
    f32 unk_74;
} Fn1983CCEntry;
void fn_1_983CC(void *arg0, Fn1983CCEntry *entries);
void fn_1_984F0(void *object);
void fn_1_98590(void);
#ifdef __MWERKS__
#define FN_1_985EC_KEY_T u32
#define FN_1_985EC_KEY(k) (k)
#else
#define FN_1_985EC_KEY_T void *
#define FN_1_985EC_KEY(k) ((uptr)(k))
#endif
void fn_1_985EC(FN_1_985EC_KEY_T key);
void fn_1_98634(f32 value);
void fn_1_98640(BurnerObj *src);
void *fn_1_986A4(void);
void fn_1_987D0(BurnerObj *obj);
void fn_1_98804(BurnerObj *obj);
void fn_1_98840(BurnerObj *obj);
void fn_1_9885C(BurnerObj *arg0);
void fn_1_988D8(BurnerObj *obj, BurnerType *type);
extern s16 camera_get_mode(void);
extern u32 fn_1_58C4(void);
extern void fn_1_8645C(s32 index, void *arg);
extern void lbl_8006E1B0(void *mtx, void *dst);
extern void fn_1_58E3C(void *entry);
extern void lbl_8006DBAC(void *arg0);
extern void lbl_8006E0A4(void *arg0);
extern void *fn_1_868C0(s8 arg0);
extern void *fn_1_14DDF4(void *arg0);
extern void lbl_8006E1C0(void *mtx, void *dst);
extern void lbl_8006D668(void *dst);
extern u32 fn_1_584AC(void);
extern void lbl_8006DB74(void *arg0);
extern void lbl_8006DD14(void *arg0, void *arg1);
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern uptr lbl_801A6D00;
typedef struct BurnerFxEntry {
    u8 pad_00[0x0c];
    u16 unk_0c;
    u8 pad_0e[0x0a];
    s16 unk_18;
    f32 unk_1c;
    f32 unk_20;
    f32 unk_24;
    u8 pad_28[0x6c];
    Vec3 unk_94;
    u8 pad_a0[0x48];
} BurnerFxEntry;
void fn_1_988DC(BurnerObj *arg0, BurnerType *type);
#ifndef GAME_MAIN_REL_BURNER_TYPES_H
#define GAME_MAIN_REL_BURNER_TYPES_H
typedef struct Node_98E18 {
    struct Node_98E18 *prev;
    struct Node_98E18 *next;
} Node_98E18;
typedef struct {
    u8 pad[0x60];
} fn_1_9CD6C_GlobalState;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CCE8_Vec3;
typedef struct {
    u8 pad[0x1e];
    u8 count;
} Burner;
struct FormatTable {
    const char *fmt[44][6];
};
struct FormatEntry {
    s16 f[5];
};
struct EntryTable {
    struct FormatEntry e[44];
};
struct fn_1_98804_Arg0_98E18 {
    u32 unk_0;
    u32 unk_4;
};
typedef struct {
    u8 pad[8];
    u8 *entries;
} fn_1_9D360_BurnerTable;
extern void *fn_1_5448C(Vec3 *pos);
extern void fn_8006E294(fn_1_9CCE8_Vec3 *);
extern void fn_80077F8C(Burner *);
extern const struct FormatTable lbl_1_rodata_7050;
extern const struct EntryTable lbl_1_rodata_6E38;
#endif  // GAME_MAIN_REL_BURNER_TYPES_H
extern s16 camera_get_mode(void);
extern u32 fn_1_58C4(void);
extern void *memset(void *dest, int value, size_t size);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006DBAC(void *arg0);
extern void lbl_8006E0A4(void *arg0);
extern void *fn_1_868C0(s8 index);
extern void *fn_1_14DDF4(void *arg0);
extern void lbl_8006E1C0(void *mtx, void *dst);
extern void lbl_8006D668(void *dst);
extern u32 fn_1_584AC(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DD14(void *arg0, void *arg1);
extern uptr lbl_801A6D00;
extern void lbl_8006DCA4(void);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern void * fn_1_548AC(u32 amount);
void fn_1_98F28(BurnerEvent *event);
extern void fn_1_5489C(void **arg0, void **arg1);
extern int lbl_801A6410;
extern void lbl_8006D7B0(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DFC4(void *);
void fn_1_98E18(BurnerObj *b, BurnerType *type);
typedef Vec3 fn_1_98F28_Vec;
typedef struct {
    u8 r, g, b, a;
} fn_1_98F28_Color;
typedef struct {
    fn_1_98F28_Vec pos;
    f32 size;
    s16 rot;
    u16 flags;
    fn_1_98F28_Color color;
} fn_1_98F28_Sprite;
typedef struct {
    u8 pad_0[0x8];
    fn_1_98F28_Vec pos;
    u8 pad_14[0x10];
    u32 tex;
} fn_1_98F28_Emitter;
extern f32 fn_1_9A0A8(CarBody *p);
extern f32 fn_1_A71AC(void);
extern f32 fn_800728A8(s32, s32, s32, s32);
extern f32 lbl_8006D534(void *, void *);
extern s16 camera_get_mode(void);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern u32 fn_1_584AC(void);
extern int fn_1_6EC0(u8);
extern u32 fn_1_5910(void);
extern u32 fn_1_58C4(void);
extern void fn_1_9E608(s32, fn_1_98F28_Sprite *);
extern void fn_1_9EA94(fn_1_98F28_Sprite *);
extern void fn_1_6A0C(u8 value, void *output);
extern u32 fn_800720B0(u32);
extern s32 lbl_8006D9D8(void *);
extern void lbl_8006D7B0(void);
extern void lbl_8006DCA4(void);
extern void *memset(void *dest, int value, size_t size);
extern void fn_80072864(u32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072CC4(s32, s32, s32, s32, s32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_800735C8(s32, s32);
extern void fn_80073620(s32, s32);
extern void fn_80073678(u32);
extern void fn_80073778(void *, s32);
extern void fn_80073898(u32);
extern void fn_80073C6C(s32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_80074918(u8, s32, u8);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DF44(void);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E0A4(void *arg0);
extern void lbl_8006E14C(f32);
extern void lbl_8006E15C(f32, f32, f32);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006E1C0(void *mtx, void *dst);
extern uptr lbl_801A6D00;
#define LC_MTX ((f32 *)LC_BASE)
#include "fzgx_endian.h"
#ifdef __MWERKS__
#define BURNER_MODEL_POS(m) (&(m)->pos)
#else
extern fn_1_98F28_Vec burner_model_pos_copy;
static inline void *burner_model_pos(fn_1_98F28_Emitter *model);
#define BURNER_MODEL_POS(m) burner_model_pos(m)
#endif
static inline void fn_1_98F28_near_clip(f32 z, f32 depth);
static inline void fn_1_98F28_min(f32 *v, f32 hi);
static inline f32 fn_1_98F28_clamp(f32 v, f32 lo, f32 hi);
void fn_1_98F28(BurnerEvent *event);
void fn_1_9A0A4(void);
extern int fn_1_6EC0(u8);
extern u32 fn_1_5910(void);
extern void fn_1_681C(u32, f32 *);
static inline f32 clampz(f32 t);
f32 fn_1_9A0A8(CarBody *p);
extern u8 lbl_1_data_27E14[12];
#pragma explicit_zero_data on
#pragma explicit_zero_data reset
#pragma explicit_zero_data on
extern u8 lbl_1_data_27E14[12];
#pragma explicit_zero_data reset
#undef LC_MTX

/* fzgx:begin fn_1_98230 */
void fn_1_98230(void) {
    BurnerObj *node = lbl_1_bss_6EA04->next;

    while (node != 0) {
        BurnerObj *next = node->next;
        BurnerType *entry = &lbl_1_data_27DE0[node->type];

        entry->f8(node, entry);
        node = next;
    }

    lbl_1_bss_6EA08 += 1;
    if ((s32)lbl_1_bss_6EA08 >= 4) {
        lbl_1_bss_6EA08 = 0;
    }
}
/* fzgx:end fn_1_98230 */

/* fzgx:begin fn_1_9835C */
void fn_1_9835C(void) {
    BurnerObj *node = lbl_1_bss_6EA04->next;

    while (node != 0) {
        BurnerObj *next = node->next;
        BurnerType *entry = &lbl_1_data_27DE0[node->type];
        entry->draw(node, entry);
        node = next;
    }
}
/* fzgx:end fn_1_9835C */

/* fzgx:begin fn_1_983CC */
void fn_1_983CC(void *arg0, Fn1983CCEntry *entries) {
    BurnerObj work;
    Fn1983CCEntry *entry;
    s32 i;

    memset(&work, 0, sizeof(BurnerObj));
    work.owner = arg0;
    entry = entries;
    for (i = 0; i < entries->unk_03; i++) {
        work.type = entry->unk_40;
        work.unk_18 = entry->unk_50;
        work.unk_0C = entry->unk_44;
        work.unk_24 = entry->unk_5C / 14.0f;
        work.unk_28.x = entry->unk_60;
        work.unk_28.y = entry->unk_64;
        work.unk_28.z = entry->unk_68;
        work.unk_34.x = entry->unk_6C;
        work.unk_34.y = entry->unk_70;
        work.unk_34.z = entry->unk_74;
        work.unk_4A4 = lbl_1_bss_6EA00;
        fn_1_98640(&work);
        entry = (Fn1983CCEntry *)((u8 *)entry + 0x38);
    }
}
/* fzgx:end fn_1_983CC */

/* fzgx:begin fn_1_984F0 */
void fn_1_984F0(void *object) {
    BurnerObj *node = lbl_1_bss_6EA04->next;
    BurnerType *table = lbl_1_data_27DE0;

    while (node != 0) {
        BurnerObj *next = node->next;

        if ((uptr)node->owner == (uptr)object) {
            table[node->type].remove(node, &table[node->type]);
            fn_1_98840(node);
            fn_1_987D0(node);
        }

        node = next;
    }
}
/* fzgx:end fn_1_984F0 */

/* fzgx:begin fn_1_98590 */
void fn_1_98590(void) {
    BurnerObj *node = lbl_1_bss_6EA04->next;
    f32 value = 0.0f;

    while (node != 0) {
        BurnerObj *next = node->next;

        node->unk_74 = value;
        node->unk_4A4 = value;
        node = next;
    }

    lbl_1_bss_6EA08 += 1;
    if ((s32)lbl_1_bss_6EA08 >= 4) {
        lbl_1_bss_6EA08 = 0;
    }
}
/* fzgx:end fn_1_98590 */

/* fzgx:begin fn_1_98634 */
void fn_1_98634(f32 value) {
    lbl_1_bss_6EA00 = value;
}
/* fzgx:end fn_1_98634 */

/* fzgx:begin fn_1_98640 */
void fn_1_98640(BurnerObj *src) {
    BurnerObj *obj = fn_1_986A4();

#ifndef __MWERKS__
    if (obj == NULL) {  /* the 120-object pool is full; retail copies into low memory */
        return;
    }
#endif
    fn_800794F0(obj, src, sizeof(BurnerObj));
    fn_1_98804(obj);
    lbl_1_data_27DE0[obj->type].init(obj);
}
/* fzgx:end fn_1_98640 */

/* fzgx:begin fn_1_986A4 */
void *fn_1_986A4(void) {
    BurnerObj *obj;
    s8 *used = lbl_1_bss_6EA04->used;
    s32 n;

    for (n = 120; n != 0; n--, used++) {
        if (*used == 0) {
            break;
        }
    }
    if (n == 0) {
        return NULL;
    }
    *used = 1;
    obj = &lbl_1_bss_6EA04->objs[120 - n];
    obj->prev = NULL;
    obj->next = NULL;
    return obj;
}
/* fzgx:end fn_1_986A4 */

/* fzgx:begin fn_1_987D0 */
void fn_1_987D0(BurnerObj *obj) {
    lbl_1_bss_6EA04->used[((uptr)obj - (uptr)lbl_1_bss_6EA04->objs) / sizeof(BurnerObj)] = 0;
}
/* fzgx:end fn_1_987D0 */

/* fzgx:begin fn_1_98804 */
void fn_1_98804(BurnerObj *obj) {
    BurnerObj *next = lbl_1_bss_6EA04->next;

    obj->next = next;
    obj->prev = (BurnerObj *)lbl_1_bss_6EA04;
    if (next != NULL) {
        next->prev = obj;
    }
    lbl_1_bss_6EA04->next = obj;
}
/* fzgx:end fn_1_98804 */

/* fzgx:begin fn_1_98840 */
void fn_1_98840(BurnerObj *obj) {
    BurnerObj *next = obj->next;
    BurnerObj *prev = obj->prev;

#ifndef __MWERKS__
    if (prev == NULL) {  /* host only: fn_1_986A4 gives prev NULL until fn_1_98804 links the object */
        return;
    }
#endif
    prev->next = next;
    if (next != NULL) {
        next->prev = prev;
    }
}
/* fzgx:end fn_1_98840 */

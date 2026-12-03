#include "types.h"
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

extern u8 lbl_1_rodata_EB4[124];
extern int lbl_801A6410;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_800794F0(void *dst, void *src, s32 size);
extern void fn_1_9AF80(void *arg0, u32 arg1, u32 arg2);
extern u32 lbl_1_rodata_4210;
extern void fn_80007AB4(FzgxRgba8);
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern void lbl_8006D7B0(void);
extern s32 lbl_8006D24C(f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern s32 strlen(const char *);
extern s32 fn_8006FC5C(const char *, const char *, s32);
extern s32 fn_8006FC1C(const char *, const char *);
extern u32 fn_1_9D260(void);
extern s32 fn_1_3F0C8(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
extern u8 fn_1_7B074(void);
extern void fn_8006FDEC(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);
extern void *fn_1_12F118(void);
extern void *fn_1_36AD0(void);
extern void *fn_1_14F6F8(s16 arg0, s16 arg1, s16 arg2, void *out);
extern void fn_80008BA8(void *arg0, const void *arg1, int arg2);

extern Obj_1_data_2A7E0_At3C * lbl_801A66CC;
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void *memset(void *dest, int value, size_t size);
extern u32 fn_1_584AC(void);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(void *, void *);
extern void fn_1_862D4(u32 arg0, void *arg1);
extern u32 fn_1_1FB80(void *arg0, s32 arg1);
extern void fn_1_4270C(void *arg0, void *arg1, u32 arg2);
extern f32 lbl_1_rodata_4260[16];
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006D848(f32);
extern f32 lbl_1_rodata_26F8[22];
extern u32 lbl_1_rodata_9194[10];
extern u32 lbl_1_rodata_85AC[15];
extern const f32 lbl_1_rodata_8658;
extern const f32 lbl_1_rodata_8BA8;
extern const f32 lbl_1_rodata_8A4C;
extern s8 fn_1_A5DC4(void);
extern const f32 lbl_1_rodata_91BC;
extern void fn_1_4E724(void *);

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

/* WARNING: compiler-diff device, not original code. The "burner.c" string stays in its data unit, which also
   holds the .data padding before the next unit. */
extern char lbl_1_data_27E08[];

BurnerType lbl_1_data_27DE0[2] = {
    {fn_1_9885C, fn_1_988D8, fn_1_988DC, fn_1_98E18, fn_1_9A0A4},
};

f32 lbl_1_bss_6EA00 = 0.0f;
BurnerPool *lbl_1_bss_6EA04;
u32 lbl_1_bss_6EA08;
s32 lbl_1_bss_6EA0C;

/* fzgx:begin fn_1_981C4 */
void fn_1_981C4(void) {
    lbl_1_bss_6EA04 = fn_1_4630(lbl_801A6410, sizeof(BurnerPool), lbl_1_data_27E08, 378);
    lbl_1_bss_6EA04->next = NULL;
    lbl_1_bss_6EA04->prev = NULL;
    lbl_1_bss_6EA08 = 0;
    lbl_1_bss_6EA0C = 0;
}
/* fzgx:end fn_1_981C4 */

/* fzgx:begin fn_1_98230 */
/* Dispatchs each queued burner callback, then advances the burner frame. */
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

/* fzgx:begin fn_1_982C4 */
void fn_1_982C4(void) {
    BurnerObj *node = lbl_1_bss_6EA04->next;

    while (node != 0) {
        BurnerObj *next = node->next;
        BurnerType *entry = lbl_1_data_27DE0;
        entry = entry + node->type;
        /* retail passes the node only */
        ((void (*)(BurnerObj *))entry->remove)(node);
        node = next;
    }

    fn_1_46B4(lbl_801A6410, lbl_1_bss_6EA04, lbl_1_data_27E08, 0x1d0);
}
/* fzgx:end fn_1_982C4 */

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
// Reset each linked burner's timing values and advance the shared update slot.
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

/* fzgx:begin fn_1_985EC */
// Reset matching burner entries while walking the global entry list.
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: the pointer-to-integer cast renumbers MWCC's @N literals */
#define FN_1_985EC_KEY_T u32
#define FN_1_985EC_KEY(k) (k)
#else
#define FN_1_985EC_KEY_T void *
#define FN_1_985EC_KEY(k) ((uptr)(k))
#endif
void fn_1_985EC(FN_1_985EC_KEY_T key) {
    BurnerObj *node = lbl_1_bss_6EA04->next;
    f32 value = 0.0f;
    s32 zero = 0;

    while (node != 0) {
        BurnerObj *next = node->next;
        if ((uptr)node->owner == FN_1_985EC_KEY(key)) {
            node->unk_74 = value;
            node->unk_4A8 = zero;
        }
        node = next;
    }
}
/* fzgx:end fn_1_985EC */

/* fzgx:begin fn_1_98634 */
void fn_1_98634(f32 value) {
    lbl_1_bss_6EA00 = value;
}
/* fzgx:end fn_1_98634 */

/* fzgx:begin fn_1_98640 */
void fn_1_98640(BurnerObj *src) {
    BurnerObj *obj = fn_1_986A4();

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

    prev->next = next;
    if (next != NULL) {
        next->prev = prev;
    }
}
/* fzgx:end fn_1_98840 */

/* fzgx:begin fn_1_9885C */
void fn_1_9885C(BurnerObj *arg0) {
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code: the integer casts keep MWCC's @N literal numbering */
    uptr v0 = (uptr)arg0->owner;
#endif
    arg0->unk_40 = 0;
    arg0->unk_468 = arg0->unk_28;
    arg0->unk_44 = fn_1_584AC() & 1;
#ifdef __MWERKS__
    lbl_8006D7DC((void *)(v0 + 124));
    lbl_8006DFC4((void *)(v0 + 236));
    lbl_8006E1B0((void *)((uptr)arg0 + 12), (void *)((uptr)arg0 + 88));
#else
    lbl_8006D7DC(&arg0->owner->pos);
    lbl_8006DFC4(arg0->owner->unk_EC);
    lbl_8006E1B0(&arg0->unk_0C, &arg0->unk_58);
#endif
}
/* fzgx:end fn_1_9885C */

/* fzgx:begin fn_1_988D8 */
// fn_1_988D8: empty in retail (single blr).
void fn_1_988D8(BurnerObj *obj, BurnerType *type) {
}
/* fzgx:end fn_1_988D8 */

/* fzgx:begin fn_1_988DC */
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

/* WARNING: compiler-diff device, not original code. */
#pragma opt_common_subs off
void fn_1_988DC(BurnerObj *arg0, BurnerType *type) {
    BurnerFxEntry entry;
    Vec3 newPos;
    Vec3 delta;
    Vec3 prevPos;
    Vec3 mtx;
    Vec3 tgt;
    CarBody *p;
    f64 scale;
    f64 var_f0;
    f32 ratio;
    s32 cnt;
    s32 cur;
    s32 prev;
    s32 tmp;
    u32 flags;
    s32 c8;
    s32 c100;
    s32 c20;
    s32 i;
    void *obj;
    void *obj2;
    s16 id;
    f32 old;
    f32 v;

    p = arg0->owner;
    i = 0;
    flags = p->unk_0;
    c8 = flags & 0x80000;
    tmp = *(s32 *)&arg0->unk_58.x;
    c20 = flags & 0x20;
    c100 = flags & 0x100000;
    *(s32 *)&prevPos.x = tmp;
    tmp = *(s32 *)&arg0->unk_58.y;
    *(s32 *)&prevPos.y = tmp;
    tmp = *(s32 *)&arg0->unk_58.z;
    *(s32 *)&prevPos.z = tmp;
    if (c8 != 0) {
        arg0->unk_4A8 = 0x1e;
    }
    if (c100 != 0) {
        arg0->unk_4A8 = 0x3c;
    }
    prev = arg0->unk_4A8;
    if (prev != 0) {
        i = 1;
        arg0->unk_4A8 = prev - 1;
    }
    cnt = arg0->unk_4A8;
    cnt = cnt * cnt;
    tmp = arg0->unk_44;
    arg0->unk_44 = tmp + 1;
    cur = arg0->unk_40;
    ratio = cnt / 900.0f;
    switch (cur) {
    case 0:
        if (c20 != 0) {
            arg0->unk_40 = 1;
            arg0->unk_74 *= 2.0f;
            if (arg0->unk_74 > 10.0f) {
                arg0->unk_74 = 10.0f;
            }
        }
        if (c100 != 0) {
            arg0->unk_40 = 2;
        }
        if (i == 0) {
            break;
        }
        if ((u32)arg0->unk_40 == 2) {
            scale = 0.8 * ratio;
            old = arg0->unk_74;
            v = (old * (1.0 + scale));
            arg0->unk_74 = v;
        } else {
            scale = 0.1 * ratio;
            old = arg0->unk_74;
            v = (old * (1.0 + scale));
            arg0->unk_74 = v;
        }
        v = arg0->unk_74;
        if (v > 10.0f) {
            arg0->unk_74 = 10.0f;
        }
        if ((c8 | c100) == 0) {
            break;
        }
        if (p->index != camera_get_mode()) {
            break;
        }
        if (fn_1_58C4() != 1) {
            break;
        }
        memset(&entry, 0, 0xe8);
        entry.unk_0c = 6;
        id = p->index;
        entry.unk_18 = id;
        fn_1_8645C(id, (void *)lbl_801A6D00);
        lbl_8006E1B0(&arg0->unk_0C, (u8 *)&entry + 0x3c);
        entry.unk_94 = arg0->unk_0C;
        entry.unk_1c = 0.003921568859368563f * arg0->unk_28.x;
        entry.unk_20 = 0.003921568859368563f * arg0->unk_28.y;
        entry.unk_24 = 0.003921568859368563f * arg0->unk_28.z;
        fn_1_58E3C(&entry);
        break;
    case 2:
        if (i == 0) {
            arg0->unk_40 = 0;
        }
        break;
    case 1:
        if (c20 == 0) {
            arg0->unk_40 = 0;
        }
        break;
    }
    lbl_8006DBAC(p->mtx);
    if (p->unk_6 > 0x28) {
        obj = fn_1_868C0((s8)p->index);
        if (obj != NULL) {
            if (((Car *)obj)->unk_3A0 != 0) {
                lbl_8006E0A4(fn_1_14DDF4(((Car *)obj)->unk_3A0));
            }
        }
    }
    lbl_8006E1B0(&arg0->unk_0C, &newPos);
    delta.x = newPos.x - prevPos.x;
    delta.y = newPos.y - prevPos.y;
    delta.z = newPos.z - prevPos.z;
    lbl_8006E1C0(&arg0->unk_18, &mtx);
    lbl_8006D668(&mtx);
{
    f32 var_f4;
    var_f4 = p->unk_224;
    if (lbl_1_bss_960 != 0xe) {
        v = p->unk_200;
        var_f0 = v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v);
        var_f4 = (var_f4 * var_f0);
    }
    if (p->unk_214 != 0) {
        var_f4 *= 0.0f;
    }
    if (c20 != 0) {
        var_f4 *= 2.0f;
    }
    if (i != 0) {
        if ((u32)arg0->unk_40 == 2) {
            scale = 0.8 * ratio;
            var_f4 = (var_f4 * (1.0 + scale));
        } else {
            scale = 0.1 * ratio;
            var_f4 = (var_f4 * (1.0 + scale));
        }
    }
    old = arg0->unk_74;
    v = 0.15f * (var_f4 - old);
}
    arg0->unk_74 = old + v;
    v = arg0->unk_74;
    if (v > 10.0f) {
        arg0->unk_74 = 10.0f;
    }
    arg0->unk_70 = (u16)fn_1_584AC() - 0x8000;
    if ((c20 != 0) || (i != 0)) {
        tgt = arg0->unk_34;
    } else {
        tgt = arg0->unk_28;
    }
    old = arg0->unk_468.x;
    v = 0.1f * (tgt.x - old);
    arg0->unk_468.x = old + v;
    old = arg0->unk_468.y;
    v = 0.11f * (tgt.y - old);
    arg0->unk_468.y = old + v;
    old = arg0->unk_468.z;
    v = 0.12f * (tgt.z - old);
    arg0->unk_468.z = old + v;
    arg0->unk_58 = newPos;
    arg0->unk_64 = delta;
    arg0->unk_4C = mtx;
    if (p->unk_6 > 0x28) {
        obj2 = fn_1_868C0((s8)p->index);
        if ((obj2 != NULL) && (((Car *)obj2)->unk_3A0 != 0)) {
            lbl_8006DBAC(p->mtx);
            lbl_8006E0A4(fn_1_14DDF4(((Car *)obj2)->unk_3A0));
            lbl_8006DB74(arg0->unk_474);
        }
    } else {
        lbl_8006DD14(p->mtx, arg0->unk_474);
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_988DC */

/* fzgx:begin fn_1_98E18 */
/* begin game/main_rel/burner_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_BURNER_TYPES_H
#define GAME_MAIN_REL_BURNER_TYPES_H

// Types (and the externs that name them) of burner.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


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

/* end game/main_rel/burner_types.h */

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
extern int sprintf(char *s, const char *format, ...);
extern s32 fn_1_46DC4(sptr value);
extern char *strcpy(char *, const char *);
extern u8 lbl_1_rodata_EB4[124];
extern int lbl_801A6410;
extern void fn_1_9AF80(void *arg0, u32 arg1, u32 arg2);
extern u32 lbl_1_rodata_4210;
extern void fn_80007AB4(FzgxRgba8);
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern void lbl_8006D7B0(void);
extern s32 lbl_8006D24C(f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern s32 fn_8006FC5C(const char *, const char *, s32);
extern s32 fn_8006FC1C(const char *, const char *);
extern u32 fn_1_9D260(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
extern u8 fn_1_7B074(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);
extern void * fn_1_12F118(void);
extern void *fn_1_14F6F8(s16 arg0, s16 arg1, s16 arg2, void *out);
extern Obj_1_data_2A7E0_At3C * lbl_801A66CC;
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DFC4(void *);
extern void fn_1_862D4(u32 arg0, void *arg1);
extern u32 fn_1_1FB80(void *arg0, s32 arg1);
extern void fn_1_4270C(void *arg0, void *arg1, u32 arg2);
extern f32 lbl_1_rodata_4260[16];
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006D848(f32);
extern f32 lbl_1_rodata_26F8[22];
extern u32 lbl_1_rodata_9194[10];
extern u32 lbl_1_rodata_85AC[15];
extern const f32 lbl_1_rodata_8658;
extern const f32 lbl_1_rodata_8BA8;
extern const f32 lbl_1_rodata_8A4C;
extern const f32 lbl_1_rodata_91BC;
extern void fn_1_4E724(void *);
extern void fn_1_103054(void);
extern void fn_1_9D2EC(void);






void fn_1_98E18(BurnerObj *b, BurnerType *type) {
    Vec3 p;
    void *data;
    BurnerEvent *event;
    f32 r;

    p = b->unk_58;
    r = 0.5f * (10.0f * (b->unk_74 / 0.5f));
    p.x = p.x + (f32)(b->unk_4C.x * r);
    p.y = p.y + (f32)(b->unk_4C.y * r);
    p.z = p.z + (f32)(b->unk_4C.z * r);
    r += 1.7f;

    lbl_8006DCA4();
    if (fn_1_54E34(&p, r)) {
        lbl_8006DCA4();
        data = fn_1_5448C(&b->unk_58);
        event = (BurnerEvent *)fn_1_548AC(sizeof(BurnerEvent));
        if (event != 0) {
            event->callback = fn_1_98F28;
            event->entry = b;
            fn_1_5489C( (void **)(data), (void **)(event));
        }
    }
}
/* fzgx:end fn_1_98E18 */

/* fzgx:begin fn_1_98F28 */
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

/* The emitters are GCMF models, big-endian in memory (their texture handle at +0x24 is runtime data):
 * the sphere centre is read through these. The host centre is a scratch copy, consumed by the callee
 * before the next call. */
#include "fzgx_endian.h"
#ifdef __MWERKS__
#define BURNER_MODEL_POS(m) (&(m)->pos)
#else
static fn_1_98F28_Vec burner_model_pos_copy;
static inline void *burner_model_pos(fn_1_98F28_Emitter *model) {
    FZGX_BE_VEC3_LOAD(&burner_model_pos_copy, &model->pos);
    return &burner_model_pos_copy;
}
#define BURNER_MODEL_POS(m) burner_model_pos(m)
#endif

static inline void fn_1_98F28_near_clip(f32 z, f32 depth) {
    if (z < -(depth + 0.1f)) {
        lbl_8006DB74((void *)(lbl_801A6D00 + 0x60));
        lbl_8006D758();
        lbl_8006E14C((depth + z) / z);
        lbl_8006DFC4((void *)(lbl_801A6D00 + 0x60));
    }
}

static inline void fn_1_98F28_min(f32 *v, f32 hi) {
    if (*v > hi) {
        *v = hi;
    }
}

static inline f32 fn_1_98F28_clamp(f32 v, f32 lo, f32 hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void fn_1_98F28(BurnerEvent *event) {
    BurnerObj *b = event->entry;
    s16 ang;
    fn_1_98F28_Emitter *em;
    CarBody *owner = b->owner;
    s32 i;
    fn_1_98F28_Vec pos;
    fn_1_98F28_Vec dir;
    fn_1_98F28_Vec fwd;
    fn_1_98F28_Vec color;
    f32 size;
    f32 bright;
    f32 speed;
    f32 sz;
    f32 t;
    f32 fade;
    f32 dist;
    f32 z;
    fn_1_98F28_Emitter *emit;

    color = b->unk_468;
    bright = fn_1_9A0A8(owner);
    if (1.0f == bright) {
        if (b->unk_4A4 > 0.0f) {
            bright = b->unk_4A4;
        }
    }
    size = b->unk_24;
    if (b->unk_74 > 1.0) {
        size *= 1.0f + (b->unk_74 - 1.0f) / 40.0f;
    }
    if (b->unk_4A8) {
        size *= 1.0f + (b->unk_4A8 * b->unk_4A8) / 900.0f / 5.0f;
    }
    fade = 1.0f - (f32)(0.05f * (b->unk_44 & 1));
    dist = fn_1_A71AC();
    dir = b->unk_4C;
    lbl_8006DCA4();
    lbl_8006E1C0(&dir, &fwd);
    fn_80074788(0);
    fn_80072864(0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 255);
    fn_80072AB0(0, 0, 0);
    fn_800735C8(0, 12);
    fn_80073620(0, 28);
    fn_80073C6C(0);
    fn_80072C24(0, 15, 14, 12, 15);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 6, 4, 7);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80073678(1);
    fn_80074660(1);
    fn_80073898(0);
    fn_80073C6C(0);
    fn_80074918(1, 3, 0);
    fn_800720B0(0);
    fn_800728A8(1, 4, 1, 0);
    if (fn_1_6EC0(fn_1_5910())) {
        if (owner->index == camera_get_mode()) {
            fn_80074918(1, 7, 0);
        }
    }

    emit = (fn_1_98F28_Emitter *)FZGX_MMU_ADDR(*(u32 *)(lbl_1_bss_38458->unk_8 + 0x88));
    if (b->unk_74 > 1.0f) {
        lbl_8006DCA4();
        lbl_8006DFC4(b->unk_474);
        lbl_8006E0A4(&b->unk_0C);
        sz = size * ((0.8f + 1.6000001f / b->unk_74) * fade);
        if (owner->unk_6 == 4) {
            sz *= 0.6f;
        }
        if (fn_1_54E34(BURNER_MODEL_POS(emit), sz)) {
            fn_1_98F28_Sprite p;
            fn_1_98F28_Vec c;
            fn_80073778((void *)FZGX_MMU_ADDR(emit->tex), 0);
            p.flags = 0;
            FZGX_BE_VEC3_LOAD(&p.pos, &emit->pos);
            p.size = 0.70710677f * sz;
            p.rot = b->unk_70;
            t = b->unk_74 - 1.0f;
            fn_1_98F28_min(&t, 1.0f);
            c.x = bright * (color.x * t);
            c.y = bright * (color.y * t);
            c.z = bright * (color.z * t);
            p.color.r = __OSf32tou8(c.x);
            p.color.g = __OSf32tou8(c.y);
            p.color.b = __OSf32tou8(c.z);
            p.color.a = 255;
            fn_1_9EA94(&p);
        }
    }

    if ((1.0f + fwd.z) * b->unk_74 > 0.0f) {
        emit = (fn_1_98F28_Emitter *)FZGX_MMU_ADDR(*(u32 *)(lbl_1_bss_38458->unk_8 + 0x70));
        lbl_8006D9D8(&b->unk_58);
        lbl_8006D7B0();
        sz = (1.7f * fade) * size;
        if (owner->unk_6 == 4) {
            sz *= 0.6f;
        }
        if (fn_1_54E34(BURNER_MODEL_POS(emit), sz)) {
            fn_1_98F28_Sprite p;
            fn_1_98F28_Vec c;
            z = LC_MTX[11];
            psvec_set(&pos, z, LC_MTX[7], LC_MTX[3]);
            fn_1_98F28_near_clip(z, 1.7f);
            fn_80073778((void *)FZGX_MMU_ADDR(emit->tex), 0);
            p.flags = 0;
            FZGX_BE_VEC3_LOAD(&p.pos, &emit->pos);
            p.size = 0.70710677f * sz;
            p.rot = 0;
            t = b->unk_74;
            fn_1_98F28_min(&t, 1.0f);
            t = t * (0.5f * (1.0f + fwd.z));
            c.x = bright * (color.x * t);
            c.y = bright * (color.y * t);
            c.z = bright * (color.z * t);
            p.color.r = __OSf32tou8(c.x);
            p.color.g = __OSf32tou8(c.y);
            p.color.b = __OSf32tou8(c.z);
            p.color.a = 255;
            fn_1_9EA94(&p);
        }
    }

    if (fwd.z > 0.0f) {
        speed = b->unk_74;
        if (speed > 1.2f) {
            f32 ex = speed - 1.2f;
            emit = (fn_1_98F28_Emitter *)FZGX_MMU_ADDR(*(u32 *)(lbl_1_bss_38458->unk_8 + 0xb8));
            lbl_8006D9D8(&b->unk_58);
            lbl_8006D7B0();
            sz = 0.24f + (f32)(0.64f * fwd.z);
            psvec_set(&pos, LC_MTX[11], LC_MTX[7], LC_MTX[3]);
            if (pos.z < 0.0f) {
                sz = dist * (sz * (-0.2f * pos.z));
                if (fn_1_54E34(BURNER_MODEL_POS(emit), sz)) {
                    fn_1_98F28_Sprite p;
                    fn_1_98F28_Vec c;
                    z = pos.z;
                    fn_1_98F28_near_clip(z, 2.0f);
                    fn_80073778((void *)FZGX_MMU_ADDR(emit->tex), 0);
                    p.flags = 0;
                    FZGX_BE_VEC3_LOAD(&p.pos, &emit->pos);
                    p.size = 0.70710677f * sz;
                    t = (2.0f * ex) / (-0.2f * pos.z);
                    fn_1_98F28_min(&t, 0.5f);
                    t = t * fwd.z;
                    t = t * (0.5f + (f32)(0.5f * (b->unk_44 & 1)));
                    c.x = bright * (color.x * t);
                    c.y = bright * (color.y * t);
                    c.z = bright * (color.z * t);
                    p.color.r = __OSf32tou8(c.x);
                    p.color.g = __OSf32tou8(c.y);
                    p.color.b = __OSf32tou8(c.z);
                    p.color.a = 255;
                    lbl_8006E15C(1.0f, 0.6f, 1.0f);
                    psvec_set(&pos, LC_MTX[11], LC_MTX[7], LC_MTX[3]);
                    p.rot = ((f32)(32768.0f * pos.x) + (f32)(24576.0f * pos.y)) / pos.z;
                    fn_1_9EA94(&p);
                    p.rot = (s16)(((f32)(53248.0f * pos.x) + (f32)(40960.0f * pos.y)) / pos.z) + 0x6000;
                    p.size *= 0.75f;
                    fn_1_9EA94(&p);
                }
            }
        }
    }

    {
        fn_1_98F28_Sprite buf[21];
        f32 fa;
        f32 edge;
        f32 g;

        memset(buf, 0, 0x1e1);
        lbl_8006DCA4();
        lbl_8006E1B0(&b->unk_58, &pos);
        edge = (1.0 - __fabs(lbl_8006D534(&pos, &fwd)));
        fa = 0.11313709f * (10.0f + (f32)(80.0f * edge));
        fa = -(fa * size / (pos.z * dist));
        if (fa > 0.05f) {
            fn_1_98F28_Color col;
            fn_1_98F28_Vec c;
            s32 n;
            fn_1_98F28_Sprite *pp;
            f32 rem;
            f32 cy;
            f32 cz;
            f32 sz;

            if (fa > 0.15f) {
                g = 1.0f;
            } else {
                g = 9.999999f * (fa - 0.05f);
            }
            rem = b->unk_74;
            cy = color.y;
            cz = color.z;
            sz = 0.11313709f * (1.0f + (f32)(0.9f * rem));
            sz *= size;
            em = (fn_1_98F28_Emitter *)FZGX_MMU_ADDR(*(u32 *)(lbl_1_bss_38458->unk_8 + 0x168));
            c.x = bright * (color.x * g);
            c.y = bright * (cy * g);
            c.z = bright * (cz * g);
            col.r = __OSf32tou8(c.x);
            col.g = __OSf32tou8(c.y);
            col.b = __OSf32tou8(c.z);
            col.a = 255;
            ang = b->unk_70;
            pp = buf;
            n = 0;
            pos = b->unk_58;
            fn_1_6A0C(fn_1_5910(), (void *)lbl_801A6D00);
            mathutil_mtxA_set_translate(&b->unk_58);
            lbl_8006DF44();
            while (rem > 0.0f) {
                lbl_8006E1B0(&pos, &b->unk_78[lbl_1_bss_6EA08][n]);
                pp->pos = pos;
                pp->pos.x += (f32)(0.2f * ((u16)fn_1_584AC() / 32767.0f - 0.5f));
                pp->pos.y += (f32)(0.2f * ((u16)fn_1_584AC() / 32767.0f - 0.5f));
                pp->pos.z += (f32)(0.2f * ((u16)fn_1_584AC() / 32767.0f - 0.5f));
                pp->size = 0.70710677f * sz;
                pp->rot = ang;
                if (rem < 4.0f) {
                                        c.x = bright * (g * (color.x * (rem / 4.0f)));
                    c.y = bright * (g * (cy * (rem / 4.0f)));
                    c.z = bright * (g * (cz * (rem / 4.0f)));
                    pp->color.r = __OSf32tou8(c.x);
                    pp->color.g = __OSf32tou8(c.y);
                    pp->color.b = __OSf32tou8(c.z);
                    pp->color.a = 255;
                } else {
                    pp->color = col;
                }
                rem -= 0.5f;
                pp++;
                pos.x += (f32)(0.4f * (dir.x * sz));
                pos.y += (f32)(0.4f * (dir.y * sz));
                pos.z += (f32)(0.4f * (dir.z * sz));
                n++;
                ang += 0x2345;
                sz *= 0.95f;
            }
            fn_80073778((void *)FZGX_MMU_ADDR(em->tex), 0);
            lbl_8006DCA4();
            if (n > 0) {
                fn_1_9E608(n, buf);
            }
        }
    }

    if (fn_1_58C4() < 2) {
        if (owner->index == camera_get_mode()) {
            if (fn_1_6EC0(fn_1_5910())) {
                if (lbl_1_bss_6EA0C == 0 && (s32)lbl_1_bss_6EA08 >= 3) {
                    lbl_1_bss_6EA0C = 1;
                }
                if (lbl_1_bss_6EA0C != 0) {
                    f32 g;
                    f32 rem;
                    f32 cy = color.y;
                    f32 cz = color.z;

                    for (i = 0; i < 4; i++) {
                        fn_1_98F28_Sprite buf2[21];
                        fn_1_98F28_Color col;
                        fn_1_98F28_Vec c;
                        s32 n;
                        fn_1_98F28_Sprite *pp;
                        s32 j;
                        s32 age;
                        f32 sz;

                        memset(buf2, 0, 0x1e1);
                        lbl_8006DCA4();
                        lbl_8006E1B0(&b->unk_58, &pos);
                        rem = b->unk_74;
                        g = 1.0f;
                        em = (fn_1_98F28_Emitter *)FZGX_MMU_ADDR(*(u32 *)(lbl_1_bss_38458->unk_8 + 0x168));
                        sz = 0.11313709f * (1.0f + (f32)(0.9f * rem));
            sz *= size;
                        if (i < (s32)lbl_1_bss_6EA08) {
                            age = i + 4;
                            age -= lbl_1_bss_6EA08;
                        } else {
                            age = i - lbl_1_bss_6EA08;
                        }
                        g = g * (0.25f * age);
                        c.x = bright * (color.x * g);
                        c.y = bright * (cy * g);
                        c.z = bright * (cz * g);
                        col.r = __OSf32tou8(c.x);
                        col.g = __OSf32tou8(c.y);
                        col.b = __OSf32tou8(c.z);
                        col.a = 255;
                        ang = b->unk_70;
                        pp = buf2;
                        n = 0;
                        pos = b->unk_58;
                        fn_1_6A0C(fn_1_5910(), (void *)lbl_801A6D00);
                        mathutil_mtxA_set_translate(&b->unk_58);
                        for (j = 0; rem > 0.0f; rem -= 0.5f, j++) {
                            fn_1_98F28_Vec *prev = &b->unk_78[lbl_1_bss_6EA08][j];
                            fn_1_98F28_Vec *cur = &b->unk_78[i][j];
                            f32 dz;
                            f32 dy;
                            f32 dx;
                            f32 d2;
                            dx = cur->x;
                            dy = cur->y;
                            dz = cur->z;
                            dx -= prev->x;
                            dy -= prev->y;
                            dz -= prev->z;
                            d2 = dx * dx;
                            d2 += dy * dy;
                            d2 += dz * dz;
                            if (d2 < 0.05) {
                                continue;
                            }
                            {
                                lbl_8006E1B0(cur, pp);
                                pp->pos.x += (f32)(0.15f * ((u16)fn_1_584AC() / 32767.0f - 0.5f));
                                pp->pos.y += (f32)(0.15f * ((u16)fn_1_584AC() / 32767.0f - 0.5f));
                                pp->pos.z += (f32)(0.15f * ((u16)fn_1_584AC() / 32767.0f - 0.5f));
                                pp->size = 0.70710677f * sz * fn_1_98F28_clamp(2.0f * d2, 0.1f, 1.0f);
                                pp->rot = ang;
                                if (rem < 4.0f) {
                                                                        c.x = bright * (g * (color.x * (rem / 4.0f)));
                                    c.y = bright * (g * (cy * (rem / 4.0f)));
                                    c.z = bright * (g * (cz * (rem / 4.0f)));
                                    pp->color.r = __OSf32tou8(c.x);
                                    pp->color.g = __OSf32tou8(c.y);
                                    pp->color.b = __OSf32tou8(c.z);
                                    pp->color.a = 255;
                                } else {
                                    pp->color = col;
                                }
                                ang += 0x2345;
                                n++;
                                pos.x += (f32)(0.4f * (dir.x * sz));
                                pos.y += (f32)(0.4f * (dir.y * sz));
                                pos.z += (f32)(0.4f * (dir.z * sz));
                                pp++;
                                sz *= 0.95f;
                            }
                        }
                        fn_80073778((void *)FZGX_MMU_ADDR(em->tex), 0);
                        lbl_8006DCA4();
                        if (n > 0) {
                            fn_1_9E608(n, buf2);
                        }
                    }
                }
            }
        }
    }
}
/* fzgx:end fn_1_98F28 */

/* fzgx:begin fn_1_9A0A4 */
// fn_1_9A0A4: empty in retail (single blr).
void fn_1_9A0A4(void) {
}
/* fzgx:end fn_1_9A0A4 */

/* fzgx:begin fn_1_9A0A8 */
extern int fn_1_6EC0(u8);
extern u32 fn_1_5910(void);
extern void fn_1_681C(u32, f32 *);

static inline f32 clampz(f32 t)
{
    if (t > 0.0f) {
        return t;
    }
    return 0.0f;
}

/* WARNING: compiler-diff device, not original code. */
#pragma opt_propagation off
f32 fn_1_9A0A8(CarBody *p)
{
    f32 v[3];
    f32 r = 1.0f;
    f32 a, c, b, d;
    u8 id;
    id = p->unk_475;
    if (fn_1_6EC0(id)) {
        if ((s8)p->unk_475 == fn_1_5910()) {
            fn_1_681C(p->unk_475, v);
            a = v[0] - p->pos.x;
            b = v[1];
            b = b - p->pos.y;
            c = v[2];
            c = c - p->pos.z;
            d = a * a;
            d = d + b * b;
            d = d + c * c;
            if (clampz(d - 15.0f) / 35.0f < 0.0f) {
                r = 0.0f;
            } else if (clampz(d - 15.0f) / 35.0f > 1.0f) {
                r = 1.0f;
            } else {
                r = clampz(d - 15.0f) / 35.0f;
            }
        }
    }
    return r;
}
#pragma opt_propagation reset

extern char lbl_1_data_27E08[9];
extern u8 lbl_1_data_27E14[12];



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_27E08[9] __attribute__((aligned(8))) = "burner.c";
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_27E14[12] __attribute__((aligned(4))) = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset
#undef LC_MTX
/* fzgx:end fn_1_9A0A8 */

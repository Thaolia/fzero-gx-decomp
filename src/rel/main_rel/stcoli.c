#include "types.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/coli_course.h"
#include "fzgx_layout.h"
#include "fzgx_endian.h"
#include "mmu_addr.h"
#include "layout_check.h"
#include "rel/main_rel/burner_fx_entry.h"

/* fn_1_79C88/fn_1_7A240 read the frames of a model entry as BurnerFxFrame / EffectNode records */
#if !FZGX_RETAIL_LAYOUT
_Static_assert(sizeof(BurnerFxFrame) == sizeof(ColiModelFrame) && __builtin_offsetof(BurnerFxFrame, unk_4) == __builtin_offsetof(ColiModelFrame, name) && __builtin_offsetof(BurnerFxFrame, unk_8) == __builtin_offsetof(ColiModelFrame, object) && __builtin_offsetof(BurnerFxFrame, time) == __builtin_offsetof(ColiModelFrame, unk_C), "BurnerFxFrame is ColiModelFrame");
#endif

typedef struct Fn1_1384C_Found Fn1_1384C_Found;

struct Fn1_1384C_Found {
    u8 pad_00[0x1A];
    u16 unk_1A;
    u16 unk_1C;
    u32 unk_20;
    u8 pad_24[0x1C];
};

typedef struct {
    u32 unk_0;
    u8 pad_4[0x1C];
} Fn1_1384C_Bit;

/* A model list entry (mdlload.c's MdlEntry): the model and its name as 32-bit handles. */
typedef struct {
    u32 unk_0;
    u32 unk_4;
} Fn1_1384C_Ent;

typedef struct {
    s32 unk_0;
    u32 unk_4;
    Fn1_1384C_Ent *unk_8;
} Fn1_1384C_Sub;

typedef struct {
    Fn1_1384C_Sub *unk_0;
    u32 unk_4;
} Fn1_1384C_List;

typedef struct Fn1_13A28 Fn1_13A28;

struct Fn1_13A28 {
    u8 unk_00[4];
    Fn1_13A28 *unk_04;
    Fn1_13A28 *unk_08;
    s32 unk_0c;
    Fn1_13A28 *unk_10;
    u8 unk_14[0x10];
    Fn1_13A28 *unk_24;
    Fn1_13A28 *unk_28;
    Fn1_13A28 *unk_2c;
    Fn1_13A28 *unk_30;
    Fn1_13A28 *unk_34;
    Fn1_13A28 *unk_38;
    Fn1_13A28 *unk_3c;
    Fn1_13A28 *unk_40;
    Fn1_13A28 *unk_44;
    u8 unk_48[8];
};


extern int sprintf(char *s, const char *format, ...);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern int strcmp(const u8 *, const u8 *);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_800793D4(void *, int, u32);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006E0C8(void *);
extern u32 fn_1_12860(void *, void *);
extern void *fn_1_45D0(u32 heap, u32 size, char *file, s32 line);
extern void fn_1_465D0(char *, int);
extern void fn_1_46B4(u32 heap, void *ptr, const char *file, int line);
extern void fn_1_9D420(void *, s32);
extern void fn_1_9D77C(void *, s32);
extern u32 lbl_801A6410;
extern u8 lbl_1_bss_3BC0[32];
extern f32 lbl_1_bss_7AC88;
extern f32 lbl_1_bss_7AC9C;

void fn_1_13A28(Fn1_13A28 *arg0, sptr arg1);
void fn_1_14DE8(u32 index);

ColiHeader *lbl_1_bss_3BE0;
ColiRuntime *lbl_1_bss_3BE4;

static s8 stcoli_debug_course = -1;

/* fzgx:begin fn_1_1384C */
/* ColiGroup and ColiModelEntry are the same 0x10-byte record (flags, count, elems/frames, model), as
 * ColiElem and ColiModelFrame are: a placed object's ColiSub54.unk_8 points at a group record, so
 * this is the writer of every ColiModelFrame.object (the model each frame draws, found by its
 * name in the loaded model lists) and of the 8/0x10 flags. Retail has one record; the host build
 * keeps a ColiModelEntry twin per group and mirrors each element into it. */
#if !FZGX_RETAIL_LAYOUT
static void coli_group_twin_sync(s32 group, s32 elem, const ColiElem *e);
static void coli_effects_resolve(Fn1_1384C_List **list);
#endif

static inline Fn1_1384C_Found *fn_1_1384C_find(ColiElem *elem, Fn1_1384C_List **list) {
    u32 boff;
    u8 *str;
    Fn1_1384C_List **tab;
    u8 *name;
    s32 k;
    s32 isMV;
    str = elem->unk_4;
    for (tab = list; tab[0] != 0; tab++) {
        if (tab[0]->unk_0 == 0) {
            continue;
        }
        k = 0;
        boff = 0;
        for (; k < tab[0]->unk_0->unk_0; boff += 8, k++) {
            name = (u8 *)FZGX_MMU_ADDR(*(u32 *)((u8 *)tab[0]->unk_0->unk_8 + boff + 4));
            isMV = 0;
            if (name[0] == 'M' && name[1] == 'V' && name[2] == '_') {
                isMV = 1;
            }
            if ((isMV && strcmp(name + 3, str) == 0) || (!isMV && strcmp(name, str) == 0)) {
                return (Fn1_1384C_Found *)FZGX_MMU_ADDR(tab[0]->unk_0->unk_8[k].unk_0);
            }
        }
    }
    return 0;
}

void fn_1_1384C(Fn1_1384C_List **arg0) {
    Fn1_1384C_Bit *bits;
    u16 *idx;
    u8 *hdr;
    s32 n;
    s32 i;
    Fn1_1384C_Found *found;
    ColiGroup *g;
    ColiElem *e;
    s32 j;
    g = lbl_1_bss_3BE0->groups;
    for (i = 0; i < lbl_1_bss_3BE0->groupCount; i++, g++) {
        e = g->elems;
        for (j = 0; j < g->count; j++, e++) {
            e->unk_8 = found = fn_1_1384C_find(e, arg0);
            if (found != 0 && FZGX_BE16_FIELD(found->unk_1A) == 1 && FZGX_BE16_FIELD(found->unk_1C) == 0) {
                bits = (Fn1_1384C_Bit *)((u8 *)found + 0x40);
                hdr = (u8 *)found + FZGX_BE32_FIELD(found->unk_20);
                n = hdr[0x12];
                idx = (u16 *)(hdr + 0x16);
                for (; n > 0; n--) {
                    if (FZGX_BE32_FIELD(bits[FZGX_BE16_LOAD(idx)].unk_0) & 1) {
                        e->unk_0 |= 0x10;
                    } else {
                        e->unk_0 |= 8;
                    }
                    idx++;
                }
            }
#if !FZGX_RETAIL_LAYOUT
            coli_group_twin_sync(i, j, e);
#endif
        }
    }
#if !FZGX_RETAIL_LAYOUT
    coli_effects_resolve(arg0);
#endif
}
/* fzgx:end fn_1_1384C */

/* fzgx:begin fn_1_13A28 */
/* Retail relocates a segment's collider tree in place: each node's pointers at +4, +8 and +0x10, and
 * the nine key-table pointers (+0x24..+0x44) of the record at +4 (ColiNode, ColiNodeCfg). Pointer
 * slots of that size do not exist outside MWCC; the host path (coli_build_node) rebuilds the tree
 * instead and never calls this. */
void fn_1_13A28(Fn1_13A28 *arg0, sptr arg1) {
    Fn1_13A28 *child;

    if (arg0->unk_04 != 0) {
        arg0->unk_04 = (Fn1_13A28 *)((u8 *)arg0->unk_04 + arg1);
    }
    if (arg0->unk_08 != 0) {
        arg0->unk_08 = (Fn1_13A28 *)((u8 *)arg0->unk_08 + arg1);
    }
    if (arg0->unk_10 != 0) {
        arg0->unk_10 = (Fn1_13A28 *)((u8 *)arg0->unk_10 + arg1);
    }

    child = arg0->unk_04;
    if (child->unk_24 != 0) {
        child->unk_24 = (Fn1_13A28 *)((u8 *)child->unk_24 + arg1);
    }
    if (child->unk_28 != 0) {
        child->unk_28 = (Fn1_13A28 *)((u8 *)child->unk_28 + arg1);
    }
    if (child->unk_2c != 0) {
        child->unk_2c = (Fn1_13A28 *)((u8 *)child->unk_2c + arg1);
    }
    if (child->unk_30 != 0) {
        child->unk_30 = (Fn1_13A28 *)((u8 *)child->unk_30 + arg1);
    }
    if (child->unk_34 != 0) {
        child->unk_34 = (Fn1_13A28 *)((u8 *)child->unk_34 + arg1);
    }
    if (child->unk_38 != 0) {
        child->unk_38 = (Fn1_13A28 *)((u8 *)child->unk_38 + arg1);
    }
    if (child->unk_3c != 0) {
        child->unk_3c = (Fn1_13A28 *)((u8 *)child->unk_3c + arg1);
    }
    if (child->unk_40 != 0) {
        child->unk_40 = (Fn1_13A28 *)((u8 *)child->unk_40 + arg1);
    }
    if (child->unk_44 != 0) {
        child->unk_44 = (Fn1_13A28 *)((u8 *)child->unk_44 + arg1);
    }

    if (arg0->unk_0c > 0) {
        s32 i;
        Fn1_13A28 *entry = arg0->unk_10;
        for (i = 0; i < arg0->unk_0c; entry += 1) {
            fn_1_13A28(entry, arg1);
            i++;
        }
    }
}
/* fzgx:end fn_1_13A28 */

/* fzgx:begin fn_1_13B98 */
/* On-disc layout of the course collision file (big-endian, 32-bit offsets from the start of the
 * file). Retail relocates them in place; a host with wider pointers builds real-pointer records. */
typedef struct ColiDiscAnim {
    struct {
        s32 count;
        u32 keys;
    } tracks[6];
} ColiDiscAnim;

typedef struct ColiDiscModelRef {
    s32 count;
    u32 base;
    u32 unk_8;
} ColiDiscModelRef;

typedef struct ColiDiscObject {
    u32 x, y, z;
    u16 rx, ry, rz;
    u16 animFlags;
    u32 anim;
    u32 ox, oy, oz;
    u32 unk_24;
    u32 banks0[14];
    u32 x0, z0, sx, sz;
    s32 columns;
    s32 rows;
    u32 unk_78;
    u32 banks1[14];
    u8 pad_B4[4];
    u32 unk_B8;
    u8 pad_BC[4];
    u32 unk_C0;
    u8 pad_C4[4];
    u32 unk_C8;
    u8 pad_CC[4];
    u32 unk_D0;
    u32 count_D8;
    u32 unk_D8;
    u32 count_E0;
    u32 unk_E0;
    u8 pad_E4[4];
    u32 unk_E8;
    u8 pad_EC[8];
    u32 extra;
    u8 pad_F8[0xC];
    u32 flags;
    u32 unk_108;
    u32 unk_10C;
    u32 unk_110[4];
    u8 pad_120[0x4B0 - 0x120];
} ColiDiscObject;

typedef struct ColiDiscSub54Anim {
    u32 start;
    u32 end;
    s32 frame[4];
    u32 mask;
    u8 pad_1C[0x10];
    struct {
        s32 count;
        u32 keys;
        u8 pad_8[0x10];
    } tracks[10];
    s32 count_last;
    u32 keys_last;
} ColiDiscSub54Anim;

typedef struct ColiDiscSub54 {
    u32 flags;
    u32 unk_4;
    u32 unk_8;
    u32 pos[3];
    u16 rx, ry, rz, mask;
    u32 scale[3];
    u32 alpha;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3C;
} ColiDiscSub54;

typedef struct ColiDiscXform {
    u32 ptrs[4];
    u32 pos[3];
    u16 rx, ry, rz, pad_22;
    u32 scale[3];
} ColiDiscXform;

typedef struct ColiDiscNode {
    u32 flags;
    u32 cfg;
    u32 unk_8;
    s32 count;
    u32 entries;
    u32 pad_14[7];
    u32 unk_30;
    u32 pad_34[2];
    u32 unk_3C;
    u32 unk_40;
    u32 pad_44[2];
    s32 unk_4C;
} ColiDiscNode;

typedef struct ColiDiscElem {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
} ColiDiscElem;

typedef struct ColiDiscGroup {
    u32 unk_0;
    s32 count;
    u32 elems;
    u32 unk_C;
} ColiDiscGroup;

typedef struct ColiDiscRec70 {
    u32 unk_0;
    u8 pad_4[0x20];
    u32 unk_24;
    u8 pad_28[4];
    u32 unk_2C;
    u8 pad_30[4];
    u32 unk_34;
    u8 pad_38[4];
    u32 unk_3C;
    u8 pad_40[4];
    u32 unk_44;
    u8 pad_48[4];
    u32 unk_4C;
    u8 pad_50[4];
    u32 unk_54;
    u8 pad_58[4];
    u32 unk_5C;
    u8 pad_60[0x10];
} ColiDiscRec70;

typedef struct ColiDiscRecA0 {
    u8 pad_0[0xC];
    u32 unk_C;
    u8 pad_10[4];
    u32 unk_14;
    u8 pad_18[4];
    u32 unk_1C;
    u8 pad_20[0x80];
} ColiDiscRecA0;

typedef struct ColiDiscRec38 {
    u8 pad_0[2];
    u8 unk_2;
    u8 unk_3;
    u32 unk_4[3];
    u32 anim;
    u32 unk_14[3];
    u32 unk_20[3];
    u32 unk_2C[3];
} ColiDiscRec38;

typedef struct ColiDiscHeader {
    u32 unk_0;
    u32 unk_4;
    s32 modelCount;
    u32 models;
    u8 pad_10[4];
    u32 unk_14;
    s32 objectCount;
    u32 objects;
    u32 unk_20;
    u32 unk_24;
    u8 pad_28[4];
    u32 unk_2C;
    u8 pad_30[0xC];
    u32 unk_3C;
    u8 pad_40[4];
    u32 unk_44;
    s32 sub54Count;
    s32 unk_4C;
    s32 unk_50;
    u32 sub54;
    u8 pad_58[4];
    s32 rec24Count;
    u32 rec24;
    s32 groupCount;
    u32 groups;
    s32 wordCount;
    u32 words;
    s32 rec70Count;
    u32 rec70;
    u8 pad_7C;
    u8 unk_7D;
    u8 pad_7E[2];
    u32 unk_80;
    u32 unk_84;
    s32 recA0Count;
    u32 recA0;
    u32 unk_90;
    u32 unk_94;
    u32 unk_98;
    u32 unk_9C;
    u32 unk_A0;
    u32 unk_A4;
    u32 unk_A8;
    u32 unk_AC;
    u32 unk_B0;
    s32 rec38Count;
    u32 rec38;
    u32 grid;
    u32 unk_C0;
    u32 unk_C4;
    u32 unk_C8;
    u32 unk_CC;
    s32 gridColumns;
    s32 gridRows;
} ColiDiscHeader;

CHECK_SIZE_FIXED(ColiDiscAnim, 0x30);
CHECK_SIZE_FIXED(ColiDiscModelRef, 0xC);
CHECK_SIZE_FIXED(ColiDiscObject, 0x4B0);
CHECK_SIZE_FIXED(ColiDiscSub54Anim, 0x124);
CHECK_SIZE_FIXED(ColiDiscSub54, 0x40);
CHECK_SIZE_FIXED(ColiDiscXform, 0x30);
CHECK_SIZE_FIXED(ColiDiscNode, 0x50);
CHECK_SIZE_FIXED(ColiDiscElem, 0x10);
CHECK_SIZE_FIXED(ColiDiscGroup, 0x10);
CHECK_SIZE_FIXED(ColiDiscRec70, 0x70);
CHECK_SIZE_FIXED(ColiDiscRecA0, 0xA0);
CHECK_SIZE_FIXED(ColiDiscRec38, 0x38);
CHECK_SIZE_FIXED(ColiDiscHeader, 0xD8);

#if !FZGX_RETAIL_LAYOUT
/* Host copy of the file: records are rebuilt with real pointers, so nothing is relocated in place.
 * The data blobs the records point to stay in the loaded buffer and are converted to native byte
 * order in place, once each (coli_take: the file is full of shared and nested blobs). Fields whose
 * type the retail readers do not show are left as they are and are named in coli_course.h. */
typedef struct ColiHostBlock {
    struct ColiHostBlock *next;
    u32 pad[2];
} ColiHostBlock;

static ColiHostBlock *stcoli_blocks;
static u8 *stcoli_disc;
static u32 stcoli_size;
/* One bit per 16-bit unit of the file: set once that unit holds a native value. */
static u8 *stcoli_done;
/* The ColiModelEntry twin of each ColiGroup record (see fn_1_1384C), NULL when the file has none. */
static ColiModelEntry **stcoli_group_twin;

static void *coli_host_alloc(s32 count, u32 size) {
    /* count and size are both read as 32 bits, so the product is 64 bits: a count from a damaged file (0x20000000 pointers) must
       not wrap to a few bytes that the caller's loop then overruns. fn_1_45D0 takes a u32, so a request that does not fit is
       refused the way a full heap is (the callers never test for NULL). A valid file keeps every call under twice its size
       (retail reads the records in place), and the file lies in the race heap of at most 0xC00000 bytes. */
    u64 bytes = (u64)(count > 0 ? (u32)count : 0) * size;
    ColiHostBlock *block;

    if (bytes > 0xFFFFFFFFu - sizeof(ColiHostBlock)) {
        OSPanic("stcoli.c", __LINE__, "collision record request does not fit the allocator (count %d, size %u)", (int)count, size);
    }
    block = fn_1_45D0(lbl_801A6410, (u32)bytes + sizeof(ColiHostBlock), "stcoli.c", 0x1FF);

    /* The only allocation of this unit that retail does not have: fn_1_45D0 has logged a full heap and returned NULL, and
       the memset below would fault at 0 far from the cause (M-105). */
    if (block == NULL) {
        OSPanic("stcoli.c", __LINE__, "heap allocation failed (see the line above)");
    }
    fn_800793D4(block, 0, (u32)bytes + sizeof(ColiHostBlock));
    block->next = stcoli_blocks;
    stcoli_blocks = block;
    return block + 1;
}

#define COLI_NEW(count, type) ((type *)coli_host_alloc((count), sizeof(type)))
#define DU(field) FZGX_BE32_LOAD(&(field))
#define DS(field) ((s32)FZGX_BE32_LOAD(&(field)))
#define DF(field) FZGX_BE_F32_LOAD(&(field))
#define DH(field) FZGX_BE16_LOAD(&(field))
/* An offset from the start of the file: COLI_P always adds it (retail did so unconditionally for
 * some fields), COLI_RP keeps a zero offset as NULL. */
#define COLI_P(off) ((void *)(stcoli_disc + (off)))
#define COLI_RP(off) ((off) != 0 ? COLI_P(off) : NULL)

/* Is [p, p + bytes) inside the loaded file? bytes is 64 bits: callers pass `count * size` of a count read from the file, which a
   32-bit product would wrap to a few bytes that "fit" (the loop that follows then runs the real count). */
static s32 coli_inside(const void *p, u64 bytes) {
    uptr off = (uptr)p - (uptr)stcoli_disc;

    return (uptr)p >= (uptr)stcoli_disc && off <= stcoli_size && bytes <= stcoli_size - off;
}

static s32 coli_is_done(const void *p) {
    u32 unit = (u32)((const u8 *)p - stcoli_disc) >> 1;

    return (stcoli_done[unit >> 3] >> (unit & 7)) & 1;
}

/* Claims the 16-bit unit (or the word) at p for conversion: 1 the first time, 0 when it was
 * converted before or lies outside the file. */
static s32 coli_take(const void *p, u32 bytes) {
    u32 unit;

    if (!coli_inside(p, bytes) || coli_is_done(p)) {
        return 0;
    }
    unit = (u32)((const u8 *)p - stcoli_disc) >> 1;
    stcoli_done[unit >> 3] |= (u8)(1 << (unit & 7));
    if (bytes == 4) {
        unit++;
        stcoli_done[unit >> 3] |= (u8)(1 << (unit & 7));
    }
    return 1;
}

static void coli_put32(void *p, u32 v) {
    const u8 *s = (const u8 *)&v;
    u8 *d = (u8 *)p;

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static void coli_put16(void *p, u16 v) {
    const u8 *s = (const u8 *)&v;
    u8 *d = (u8 *)p;

    d[0] = s[0];
    d[1] = s[1];
}

/* A big-endian halfword of the file as it is now (converted or not). */
static u16 coli_rd16(const void *p) {
    u16 v;
    const u8 *s = (const u8 *)p;

    if (!coli_is_done(p)) {
        return FZGX_BE16_LOAD(p);
    }
    ((u8 *)&v)[0] = s[0];
    ((u8 *)&v)[1] = s[1];
    return v;
}

/* Converts one 32-bit value (s32, u32 or f32: the same byte swap) to native order. */
static void coli_w32(void *p) {
    if (coli_take(p, 4)) {
        coli_put32(p, FZGX_BE32_LOAD(p));
    }
}

static void coli_w16(void *p) {
    if (coli_take(p, 2)) {
        coli_put16(p, FZGX_BE16_LOAD(p));
    }
}

static void coli_words(void *p, u32 count) {
    u32 k;

    for (k = 0; k < count; k++) {
        coli_w32((u32 *)p + k);
    }
}

static void coli_keys(ColiKey *keys, s32 count) {
    if (keys != NULL && count > 0) {
        coli_words(keys, (u32)count * (sizeof(ColiKey) / 4));
    }
}

/* The line records of ColiHeader.unk_14, up to and including the one with unk_4 <= -1. */
static void coli_lines(ColiLineEntry *e) {
    while (e != NULL && coli_inside(e, sizeof(ColiLineEntry))) {
        coli_words(e, 4);
        if (e->unk_4 <= -1.0f) {
            break;
        }
        e++;
    }
}

/* A run of s16 indices ended by a negative one: converts it and returns its largest index. */
static s32 coli_list(void *list) {
    u16 *h = list;
    s32 largest = -1;
    u32 k;

    for (k = 0; coli_inside(&h[k], 2); k++) {
        s16 v = (s16)coli_rd16(&h[k]);

        coli_w16(&h[k]);
        if (v < 0) {
            break;
        }
        if (v > largest) {
            largest = v;
        }
    }
    return largest;
}

/* The cells' list tables and, once their largest index is known, the polygons they index. */
static void coli_build_lists(s16 **dst[14], const u32 *src, s32 cells, void *polys, u32 polyWords) {
    s32 largest = -1;
    s32 j;
    s32 k;
    s32 n;

    for (j = 0; j < 14; j++) {
        u32 off = FZGX_BE32_LOAD(&src[j]);
        const u32 *srcList;

        if (off == 0) {
            continue;
        }
        srcList = COLI_P(off);
        dst[j] = COLI_NEW(cells, s16 *);
        for (k = 0; k < cells; k++) {
            u32 lo = FZGX_BE32_LOAD(&srcList[k]);

            if (lo != 0) {
                dst[j][k] = COLI_P(lo);
                n = coli_list(dst[j][k]);
                if (n > largest) {
                    largest = n;
                }
            }
        }
    }
    if (polys != NULL) {
        coli_words(polys, (u32)(largest + 1) * polyWords);
    }
}

static ColiAnim *coli_build_anim(u32 off, s32 always) {
    const ColiDiscAnim *src = COLI_P(off);
    ColiAnim *dst = COLI_NEW(1, ColiAnim);
    s32 t;

    for (t = 0; t < 6; t++) {
        u32 keys = DU(src->tracks[t].keys);

        dst->tracks[t].count = DS(src->tracks[t].count);
        dst->tracks[t].keys = always ? COLI_P(keys) : COLI_RP(keys);
        coli_keys(dst->tracks[t].keys, dst->tracks[t].count);
    }
    return dst;
}

static void coli_load_vec3(Vec3 *dst, const u32 *src) {
    dst->x = FZGX_BE_F32_LOAD(&src[0]);
    dst->y = FZGX_BE_F32_LOAD(&src[1]);
    dst->z = FZGX_BE_F32_LOAD(&src[2]);
}

static void **coli_build_ptr_array(u32 off, s32 count) {
    const u32 *src = COLI_P(off);
    void **dst = COLI_NEW(count, void *);
    s32 k;

    for (k = 0; k < count; k++) {
        dst[k] = COLI_RP(FZGX_BE32_LOAD(&src[k]));
    }
    return dst;
}

static void coli_build_object(ColiObject *dst, const ColiDiscObject *src) {
    s32 j;
    /* columns * rows in 64 bits: the s32 product wrapped to a small (or negative, so empty) table for a 64k x 64k grid, while
       columns and rows kept their real values for the readers of the cell lists (coli.c). Beyond s32 nothing can be allocated. */
    s64 wide = (s64)DS(src->columns) * DS(src->rows);
    s32 cells;

    if (wide > 0x7FFFFFFF) {
        OSPanic("stcoli.c", __LINE__, "collision object grid does not fit (%d x %d cells)", (int)DS(src->columns), (int)DS(src->rows));
    }
    cells = wide < 0 ? 0 : (s32)wide;
    dst->x = DF(src->x);
    dst->y = DF(src->y);
    dst->z = DF(src->z);
    dst->rx = (s16)DH(src->rx);
    dst->ry = (s16)DH(src->ry);
    dst->rz = (s16)DH(src->rz);
    dst->animFlags = DH(src->animFlags);
    dst->ox = DF(src->ox);
    dst->oy = DF(src->oy);
    dst->oz = DF(src->oz);
    dst->x0 = DF(src->x0);
    dst->z0 = DF(src->z0);
    dst->sx = DF(src->sx);
    dst->sz = DF(src->sz);
    dst->columns = DS(src->columns);
    dst->rows = DS(src->rows);
    dst->flags = DU(src->flags);
    dst->unk_108 = DF(src->unk_108);
    dst->unk_10C = DF(src->unk_10C);
    if (DU(src->anim) != 0) {
        dst->anim = coli_build_anim(DU(src->anim), 0);
    }
    dst->polys58 = COLI_RP(DU(src->unk_24));
    coli_build_lists(dst->lists58, src->banks0, cells, dst->polys58, sizeof(ColiPoly3) / 4);
    dst->polys70 = COLI_RP(DU(src->unk_78));
    coli_build_lists(dst->lists70, src->banks1, cells, dst->polys70, sizeof(ColiPoly4) / 4);
    dst->unk_B8 = COLI_RP(DU(src->unk_B8));
    dst->unk_C0 = COLI_RP(DU(src->unk_C0));
    dst->unk_C8 = COLI_RP(DU(src->unk_C8));
    dst->unk_D0 = COLI_RP(DU(src->unk_D0));
    dst->count_D8 = DS(src->count_D8);
    dst->count_E0 = DS(src->count_E0);
    if (DU(src->extra) != 0) {
        const u32 *extra = COLI_P(DU(src->extra));

        dst->extra = COLI_NEW(1, ColiExtra);
        coli_load_vec3(&dst->extra->pos, extra);
        dst->extra->unk_C = FZGX_BE_F32_LOAD(&extra[3]);
    }
    dst->unk_E8 = COLI_RP(DU(src->unk_E8));
    for (j = 0; j < 2; j++) {
        dst->unk_110[j].first = COLI_RP(DU(src->unk_110[j * 2]));
        dst->unk_110[j].second = COLI_RP(DU(src->unk_110[j * 2 + 1]));
        if (dst->unk_110[j].first != NULL && coli_inside(dst->unk_110[j].first, 8)) {
            coli_words(dst->unk_110[j].first, 2);
        }
        if (dst->unk_110[j].second != NULL && coli_inside(dst->unk_110[j].second, 8)) {
            coli_words(dst->unk_110[j].second, 2);
        }
    }
}

/* Records of the model chain (ColiSub54.unk_8) are shared by many placed objects, and retail
 * shares them: one host record per file offset. Open addressing, key 0 = free. */
typedef struct ColiShare {
    u32 key;
    void *val;
} ColiShare;

static ColiShare *stcoli_share;
static u32 stcoli_share_mask;

static ColiShare *coli_share_slot(u32 off) {
    u32 h = (off >> 2) * 2654435761u;

    for (;;) {
        h &= stcoli_share_mask;
        if (stcoli_share[h].key == 0 || stcoli_share[h].key == off) {
            return &stcoli_share[h];
        }
        h++;
    }
}

static u32 coli_word(const void *p, u32 index) {
    return FZGX_BE32_LOAD((const u32 *)p + index);
}

/* A polygon run [off, off + count * bytes): converted once and kept in the file. */
static void *coli_build_polys(s32 *count, u32 off, u32 bytes) {
    void *polys;

    if (*count <= 0 || off == 0 || !coli_inside(COLI_P(off), (u64)(u32)*count * bytes)) {
        *count = 0;
        return NULL;
    }
    polys = COLI_P(off);
    coli_words(polys, (u32)*count * (bytes / 4));
    return polys;
}

static ColiCollModel *coli_build_coll_model(u32 off) {
    const void *src;
    ColiShare *slot;
    ColiCollModel *m;

    if (off == 0 || !coli_inside(COLI_P(off), 0x24)) {
        return NULL;
    }
    slot = coli_share_slot(off);
    if (slot->val != NULL) {
        return slot->val;
    }
    src = COLI_P(off);
    m = COLI_NEW(1, ColiCollModel);
    slot->key = off;
    slot->val = m;
    m->flags = coli_word(src, 0);
    m->center.x = FZGX_BE_F32_LOAD((const u32 *)src + 1);
    m->center.y = FZGX_BE_F32_LOAD((const u32 *)src + 2);
    m->center.z = FZGX_BE_F32_LOAD((const u32 *)src + 3);
    m->radius = FZGX_BE_F32_LOAD((const u32 *)src + 4);
    m->n58 = (s32)coli_word(src, 5);
    m->n70 = (s32)coli_word(src, 6);
    m->polys58 = coli_build_polys(&m->n58, coli_word(src, 7), sizeof(ColiPoly3));
    m->polys70 = coli_build_polys(&m->n70, coli_word(src, 8), sizeof(ColiPoly4));
    return m;
}

static ColiModelFrame *coli_build_frames(u32 off, s32 count) {
    ColiShare *slot;
    ColiModelFrame *f;
    s32 k;

    if (off == 0 || count <= 0 || !coli_inside(COLI_P(off), (u64)(u32)count * 0x10)) {
        return NULL;
    }
    slot = coli_share_slot(off);
    if (slot->val != NULL) {
        return slot->val;
    }
    f = COLI_NEW(count, ColiModelFrame);
    slot->key = off;
    slot->val = f;
    for (k = 0; k < count; k++) {
        const u32 *w = (const u32 *)COLI_P(off) + k * 4;
        u32 name = FZGX_BE32_LOAD(&w[1]);

        f[k].flags = FZGX_BE32_LOAD(&w[0]);
        f[k].name = name != 0 && coli_inside(COLI_P(name), 1) ? COLI_P(name) : NULL;
        f[k].unk_C = FZGX_BE_F32_LOAD(&w[3]);
    }
    return f;
}

static ColiModelEntry *coli_build_model_entry(u32 off) {
    const u32 *w;
    ColiShare *slot;
    ColiModelEntry *e;

    if (off == 0 || !coli_inside(COLI_P(off), 0x10)) {
        return NULL;
    }
    slot = coli_share_slot(off);
    if (slot->val != NULL) {
        return slot->val;
    }
    w = COLI_P(off);
    e = COLI_NEW(1, ColiModelEntry);
    slot->key = off;
    slot->val = e;
    e->flags = FZGX_BE32_LOAD(&w[0]);
    e->count = (s32)FZGX_BE32_LOAD(&w[1]);
    e->frames = coli_build_frames(FZGX_BE32_LOAD(&w[2]), e->count);
    e->model = coli_build_coll_model(FZGX_BE32_LOAD(&w[3]));
    return e;
}

/* A record count read from the file, kept only when `count` records of `bytes` fit at `off`. */
static s32 coli_record_count(s32 count, u32 off, u32 bytes) {
    if (count <= 0 || off == 0 || (u32)count > stcoli_size / bytes || !coli_inside(COLI_P(off), (u64)(u32)count * bytes)) {
        return 0;
    }
    return count;
}

/* ColiObject.unk_D8 (records of 9 words: model entry offset, position, angles, scale) and unk_E0 (an
 * array of model entry offsets). Retail's loader leaves their offsets as loaded (not relocated in
 * fn_1_13B98), so they are taken as file offsets like every other chain of the file. */
static void coli_build_object_effects(ColiObject *dst, const ColiDiscObject *src) {
    s32 k;

    dst->count_D8 = coli_record_count(dst->count_D8, DU(src->unk_D8), 0x24);
    dst->count_E0 = coli_record_count(dst->count_E0, DU(src->unk_E0), 4);
    if (dst->count_D8 > 0) {
        const u32 *w = COLI_P(DU(src->unk_D8));

        dst->unk_D8 = COLI_NEW(dst->count_D8, ColiEffectPlace);
        for (k = 0; k < dst->count_D8; k++, w += 9) {
            ColiEffectPlace *e = &dst->unk_D8[k];

            e->effect = coli_build_model_entry(FZGX_BE32_LOAD(&w[0]));
            e->pos.x = FZGX_BE_F32_LOAD(&w[1]);
            e->pos.y = FZGX_BE_F32_LOAD(&w[2]);
            e->pos.z = FZGX_BE_F32_LOAD(&w[3]);
            e->rx = (s16)FZGX_BE16_LOAD((const u8 *)w + 16);
            e->ry = (s16)FZGX_BE16_LOAD((const u8 *)w + 18);
            e->rz = (s16)FZGX_BE16_LOAD((const u8 *)w + 20);
            e->scale.x = FZGX_BE_F32_LOAD(&w[6]);
            e->scale.y = FZGX_BE_F32_LOAD(&w[7]);
            e->scale.z = FZGX_BE_F32_LOAD(&w[8]);
        }
    }
    if (dst->count_E0 > 0) {
        const u32 *w = COLI_P(DU(src->unk_E0));

        dst->unk_E0 = COLI_NEW(dst->count_E0, ColiModelEntry *);
        for (k = 0; k < dst->count_E0; k++) {
            dst->unk_E0[k] = coli_build_model_entry(FZGX_BE32_LOAD(&w[k]));
        }
    }
}

/* What a ColiSub54Ptrs pointer names: a pair of words (a light's timing). bg_aur.c's fn_1_15176C reads
 * the one at +4 of the first three as a float, bg_common.c's fn_1_10576C stores two floats into the
 * second one. The host record owns a native copy; an empty offset stays NULL. */
static u32 *coli_build_pair(u32 off) {
    const u32 *w;
    u32 *pair;

    if (off == 0 || !coli_inside(COLI_P(off), 8)) {
        return NULL;
    }
    w = COLI_P(off);
    pair = COLI_NEW(2, u32);
    pair[0] = FZGX_BE32_LOAD(&w[0]);
    pair[1] = FZGX_BE32_LOAD(&w[1]);
    return pair;
}

/* What a placed object gets when the file leaves its model record or the record's frames unreadable: retail would read low
 * memory there. No frames, no collision model and an unnamed, object-less frame, so every consumer sees "nothing to draw or
 * collide with" (coli.c stops at a NULL model, the name scans match nothing, `frames->object` is NULL). */
static char stcoli_empty_name[1];
static ColiModelFrame stcoli_empty_frame = {0, stcoli_empty_name, NULL, 0.0f};
static ColiModelEntry stcoli_empty_entry = {0, 0, &stcoli_empty_frame, NULL};

static void coli_build_sub54(ColiSub54 *dst, const ColiDiscSub54 *src) {
    dst->flags = DU(src->flags);
    dst->unk_4 = DU(src->unk_4);
    dst->unk_8 = coli_build_model_entry(DU(src->unk_8));
    if (dst->unk_8 == NULL) {
        dst->unk_8 = &stcoli_empty_entry;
    } else if (dst->unk_8->frames == NULL) {
        /* the entry may be shared with an effect or group twin: they test `frames` / walk `count`, which an empty list leaves as it was */
        dst->unk_8->frames = &stcoli_empty_frame;
        dst->unk_8->count = 0;
    }
    dst->pos.x = FZGX_BE_F32_LOAD(&src->pos[0]);
    dst->pos.y = FZGX_BE_F32_LOAD(&src->pos[1]);
    dst->pos.z = FZGX_BE_F32_LOAD(&src->pos[2]);
    dst->rx = (s16)DH(src->rx);
    dst->ry = (s16)DH(src->ry);
    dst->rz = (s16)DH(src->rz);
    dst->mask = DH(src->mask);
    dst->scale.x = FZGX_BE_F32_LOAD(&src->scale[0]);
    dst->scale.y = FZGX_BE_F32_LOAD(&src->scale[1]);
    dst->scale.z = FZGX_BE_F32_LOAD(&src->scale[2]);
    *(f32 *)dst->pad_2C = FZGX_BE_F32_LOAD(&src->alpha);
    if (DU(src->unk_30) != 0) {
        const ColiDiscSub54Anim *a = COLI_P(DU(src->unk_30));
        ColiSub54Anim *h = COLI_NEW(1, ColiSub54Anim);

        s32 t;

        h->start = FZGX_BE_F32_LOAD(&a->start);
        h->end = FZGX_BE_F32_LOAD(&a->end);
        for (t = 0; t < 4; t++) {
            h->frame[t] = DS(a->frame[t]);
        }
        h->mask = DU(a->mask);
        for (t = 0; t < 10; t++) {
            h->tracks[t].count = DS(a->tracks[t].count);
            h->tracks[t].keys = COLI_RP(DU(a->tracks[t].keys));
        }
        h->tracks[10].count = DS(a->count_last);
        h->tracks[10].keys = COLI_RP(DU(a->keys_last));
        /* fn_1_9AF80 (background.c) evaluates every track: scale, rotation, position, visibility, alpha */
        for (t = 0; t < 11; t++) {
            coli_keys(h->tracks[t].keys, h->tracks[t].count);
        }
        dst->unk_30 = h;
    }
    if (DU(src->unk_34) != 0) {
        const ColiDiscXform *x = COLI_P(DU(src->unk_34));
        ColiSub54Ptrs *h = COLI_NEW(1, ColiSub54Ptrs);

        h->unk_0 = coli_build_pair(DU(x->ptrs[0]));
        h->unk_4 = coli_build_pair(DU(x->ptrs[1]));
        h->unk_8 = coli_build_pair(DU(x->ptrs[2]));
        h->unk_C = coli_build_pair(DU(x->ptrs[3]));
        h->pos.x = FZGX_BE_F32_LOAD(&x->pos[0]);
        h->pos.y = FZGX_BE_F32_LOAD(&x->pos[1]);
        h->pos.z = FZGX_BE_F32_LOAD(&x->pos[2]);
        h->rx = (s16)DH(x->rx);
        h->ry = (s16)DH(x->ry);
        h->rz = (s16)DH(x->rz);
        h->scale.x = FZGX_BE_F32_LOAD(&x->scale[0]);
        h->scale.y = FZGX_BE_F32_LOAD(&x->scale[1]);
        h->scale.z = FZGX_BE_F32_LOAD(&x->scale[2]);
        dst->unk_34 = h;
    }
    if (DU(src->unk_38) != 0) {
        const u32 *w = COLI_P(DU(src->unk_38));
        ColiSub54C *h = COLI_NEW(1, ColiSub54C);

        h->unk_0 = FZGX_BE32_LOAD(&w[0]);
        h->unk_8 = FZGX_BE32_LOAD(&w[2]);
        h->unk_C = COLI_RP(FZGX_BE32_LOAD(&w[3]));
        /* the 0x1C-byte entries fn_1_9AF80 walks (fn_1_9AF80_Entry): lo, hi, four bytes, four frames */
        if (h->unk_C != NULL) {
            u32 *e = (u32 *)h->unk_C;
            s32 k;

            for (k = 0; k < (s32)h->unk_8 && coli_inside(e, 0x1C); k++, e += 7) {
                coli_w32(&e[0]);
                coli_w32(&e[1]);
                coli_w32(&e[3]);
                coli_w32(&e[4]);
                coli_w32(&e[5]);
                coli_w32(&e[6]);
            }
        }
        dst->unk_38 = h;
    }
    dst->unk_3C = COLI_RP(DU(src->unk_3C));
    coli_words(dst->unk_3C, dst->unk_3C != NULL ? 12 : 0);
}

/* The 0x50-byte nodes of a segment's collider tree (retail: fn_1_13A28 relocates their pointers in
 * place). Each node's `cfg` is rebuilt with its key tables converted; the record at `unk_8` (a matrix
 * and a scale) is converted in place. */
static void coli_build_node(ColiNode *dst, const ColiDiscNode *src, s32 depth) {
    s32 count = DS(src->count);
    u32 k;

    dst->flags = DU(src->flags);
    dst->count = count;
    dst->fx = FZGX_BE_F32_LOAD(&src->pad_14[0]);
    dst->fy = FZGX_BE_F32_LOAD(&src->pad_14[1]);
    dst->fz = FZGX_BE_F32_LOAD(&src->pad_14[2]);
    dst->rxv = FZGX_BE_F32_LOAD(&src->pad_14[3]);
    dst->ryv = FZGX_BE_F32_LOAD(&src->pad_14[4]);
    dst->rzv = FZGX_BE_F32_LOAD(&src->pad_14[5]);
    dst->sxv = FZGX_BE_F32_LOAD(&src->pad_14[6]);
    dst->syv = DF(src->unk_30);
    dst->szv = FZGX_BE_F32_LOAD(&src->pad_34[0]);
    coli_put32(dst->pad_38, FZGX_BE32_LOAD(&src->pad_34[1]));
    dst->unk_3C = DF(src->unk_3C);
    dst->unk_40 = DF(src->unk_40);
    coli_put32(dst->pad_44, FZGX_BE32_LOAD(&src->pad_44[0]));
    coli_put32(dst->pad_44 + 4, FZGX_BE32_LOAD(&src->pad_44[1]));
    dst->unk_4C = DS(src->unk_4C);
    dst->unk_8 = COLI_RP(DU(src->unk_8));
    if (dst->unk_8 != NULL) {
        coli_words(dst->unk_8, sizeof(ColiNodeInfo) / 4);
    }
    if (DU(src->cfg) != 0) {
        const u32 *c = COLI_P(DU(src->cfg));
        ColiNodeCfg *cfg = COLI_NEW(1, ColiNodeCfg);

        if (coli_inside(c, 9 * 8)) {
            for (k = 0; k < 9; k++) {
                cfg->counts[k] = (s32)FZGX_BE32_LOAD(&c[k]);
                cfg->keys[k] = COLI_RP(FZGX_BE32_LOAD(&c[9 + k]));
                coli_keys(cfg->keys[k], cfg->counts[k]);
            }
        }
        dst->cfg = cfg;
    }
    if (DU(src->entries) != 0 && count > 0 && depth < 32) {
        const ColiDiscNode *e = COLI_P(DU(src->entries));
        s32 i;

        if (coli_inside(e, (u64)(u32)count * sizeof(ColiDiscNode))) {
            dst->entries = COLI_NEW(count, ColiNode);
            for (i = 0; i < count; i++) {
                coli_build_node(&dst->entries[i], &e[i], depth + 1);
            }
        }
    }
}

static void coli_build_host(void *disc, u32 size) {
    const ColiDiscHeader *src = disc;
    ColiHeader *dst;
    s32 i;
    u64 effectRefs = 0; /* a sum over the objects, each run may be shared: not bounded by the file */

    stcoli_disc = disc;
    stcoli_size = size;
    stcoli_done = coli_host_alloc((s32)(size / 16 + 1), 1);
    dst = COLI_NEW(1, ColiHeader);
    lbl_1_bss_3BE0 = dst;
    dst->unk_0 = DF(src->unk_0);
    dst->unk_4 = DF(src->unk_4);
    dst->modelCount = DS(src->modelCount);
    dst->objectCount = DS(src->objectCount);
    dst->sub54Count = DS(src->sub54Count);
    dst->unk_4C = DS(src->unk_4C);
    dst->unk_50 = DS(src->unk_50);
    dst->rec24Count = DS(src->rec24Count);
    dst->groupCount = DS(src->groupCount);
    dst->wordCount = DS(src->wordCount);
    dst->rec70Count = DS(src->rec70Count);
    dst->unk_7D = src->unk_7D;
    dst->recA0Count = DS(src->recA0Count);
    dst->unk_94 = DU(src->unk_94);
    dst->unk_9C = DU(src->unk_9C);
    dst->unk_A4 = DU(src->unk_A4);
    dst->unk_AC = DU(src->unk_AC);
    dst->rec38Count = DS(src->rec38Count);
    dst->unk_C0 = DF(src->unk_C0);
    dst->unk_C4 = DF(src->unk_C4);
    dst->unk_C8 = DF(src->unk_C8);
    dst->unk_CC = DF(src->unk_CC);
    dst->gridColumns = DS(src->gridColumns);
    dst->gridRows = DS(src->gridRows);

    if (DU(src->models) != 0) {
        const ColiDiscModelRef *m = COLI_P(DU(src->models));
        u32 prevTree = 0;
        ColiNode *prev = NULL;

        dst->models = COLI_NEW(dst->modelCount, ColiModelRef);
        for (i = 0; i < dst->modelCount; i++) {
            u32 tree = DU(m[i].unk_8);
            s32 k;

            dst->models[i].count = DS(m[i].count);
            dst->models[i].base = COLI_RP(DU(m[i].base));
            if (dst->models[i].base != NULL) {
                for (k = 0; k < dst->models[i].count; k++) {
                    coli_words(&dst->models[i].base[k], 0x4C / 4);
                }
            }
            /* Retail relocates a tree once per run of equal roots. */
            if (tree != 0 && (tree != prevTree || prev == NULL)) {
                const ColiDiscNode *root = COLI_P(tree);

                prev = NULL;
                if (coli_inside(root, sizeof(ColiDiscNode))) {
                    prev = COLI_NEW(1, ColiNode);
                    coli_build_node(prev, root, 0);
                }
            }
            prevTree = tree;
            dst->models[i].unk_8 = tree != 0 ? prev : NULL;
        }
    } else {
        dst->modelCount = 0; /* no segment table: the consumers walk modelCount entries of `models` */
    }
    dst->unk_14 = COLI_RP(DU(src->unk_14));
    coli_lines(dst->unk_14);
    dst->objects = COLI_NEW(dst->objectCount, ColiObject);
    for (i = 0; i < dst->objectCount; i++) {
        const ColiDiscObject *o = (const ColiDiscObject *)COLI_P(DU(src->objects)) + i;

        coli_build_object(&dst->objects[i], o);
        effectRefs += (u32)coli_record_count(dst->objects[i].count_D8, DU(o->unk_D8), 0x24);
        effectRefs += (u32)coli_record_count(dst->objects[i].count_E0, DU(o->unk_E0), 4);
        if (0.0f == dst->objects[i].unk_108 && 0.0f == dst->objects[i].unk_10C) {
            dst->objects[i].unk_108 = dst->unk_0;
            dst->objects[i].unk_10C = dst->unk_4;
        }
    }
    dst->unk_20 = COLI_RP(DU(src->unk_20));
    dst->unk_24 = COLI_RP(DU(src->unk_24));
    if (dst->unk_24 != NULL) {
        coli_w32(dst->unk_24);
    }
    dst->unk_2C = COLI_RP(DU(src->unk_2C));
    dst->unk_3C = COLI_RP(DU(src->unk_3C));
    dst->unk_44 = COLI_RP(DU(src->unk_44));
    if (DU(src->rec24) != 0) {
        const u8 *r = COLI_P(DU(src->rec24));

        dst->rec24 = COLI_NEW(dst->rec24Count, ColiRec24);
        for (i = 0; i < dst->rec24Count; i++) {
            dst->rec24[i].unk_0 = COLI_P(FZGX_BE32_LOAD(r + (uptr)i * 0x24));
        }
    }
    if (DU(src->words) != 0) {
        const u32 *w = COLI_P(DU(src->words));

        dst->words = COLI_NEW(dst->wordCount, void *);
        for (i = 0; i < dst->wordCount; i++) {
            dst->words[i] = COLI_P(FZGX_BE32_LOAD(&w[i]));
        }
    }
    if (DU(src->unk_80) != 0) {
        dst->unk_80 = coli_build_anim(DU(src->unk_80), 1);
    }
    dst->unk_84 = COLI_RP(DU(src->unk_84));
    if (DU(src->recA0) != 0) {
        const ColiDiscRecA0 *r = COLI_P(DU(src->recA0));

        dst->recA0 = COLI_NEW(dst->recA0Count, ColiRecA0);
        for (i = 0; i < dst->recA0Count; i++) {
            dst->recA0[i].unk_C = COLI_RP(DU(r[i].unk_C));
            dst->recA0[i].unk_14 = COLI_RP(DU(r[i].unk_14));
            dst->recA0[i].unk_1C = COLI_RP(DU(r[i].unk_1C));
        }
    }
    if (DU(src->rec70) != 0) {
        const ColiDiscRec70 *r = COLI_P(DU(src->rec70));

        dst->rec70 = COLI_NEW(dst->rec70Count, ColiRec70);
        for (i = 0; i < dst->rec70Count; i++) {
            dst->rec70[i].unk_0 = COLI_P(DU(r[i].unk_0));
            dst->rec70[i].unk_24 = COLI_RP(DU(r[i].unk_24));
            dst->rec70[i].unk_2C = COLI_RP(DU(r[i].unk_2C));
            dst->rec70[i].unk_34 = COLI_RP(DU(r[i].unk_34));
            dst->rec70[i].unk_3C = COLI_RP(DU(r[i].unk_3C));
            dst->rec70[i].unk_44 = COLI_RP(DU(r[i].unk_44));
            dst->rec70[i].unk_4C = COLI_RP(DU(r[i].unk_4C));
            dst->rec70[i].unk_54 = COLI_RP(DU(r[i].unk_54));
            if (dst->rec70[i].unk_4C != NULL) {
                dst->rec70[i].unk_5C = COLI_P(DU(r[i].unk_5C));
            }
        }
    }
    dst->unk_90 = COLI_RP(DU(src->unk_90));
    if (dst->unk_90 != NULL) {
        coli_w32(dst->unk_90);
    }
    dst->unk_98 = COLI_RP(DU(src->unk_98));
    dst->unk_A0 = COLI_RP(DU(src->unk_A0));
    dst->unk_A8 = COLI_RP(DU(src->unk_A8));
    dst->unk_B0 = COLI_RP(DU(src->unk_B0));
    /* Volumes and gates: a position, three halfword angles, then words (see ColiTriggerVolume/ColiGate). */
    for (i = 0; i < 3; i++) {
        u8 *rec = i == 0 ? (u8 *)dst->unk_98 : i == 1 ? (u8 *)dst->unk_A0 : (u8 *)dst->unk_B0;
        u32 n = i == 0 ? dst->unk_94 : i == 1 ? dst->unk_9C : dst->unk_AC;
        u32 k;

        for (k = 0; rec != NULL && k < n; k++, rec += sizeof(ColiTriggerVolume)) {
            coli_words(rec, 3);
            coli_w16(rec + 0xC);
            coli_w16(rec + 0xE);
            coli_w16(rec + 0x10);
            coli_w16(rec + 0x12);
            coli_words(rec + 0x14, 4);
        }
    }
    {
        ColiEmitter *em = dst->unk_A8;
        u32 k;

        for (k = 0; em != NULL && k < dst->unk_A4; k++, em++) {
            coli_words(&em->from, 3);
            coli_w16(&em->unk_C);
            coli_w16(&em->unk_E);
            coli_w16(&em->unk_10);
            coli_words(&em->to, 3);
            coli_w32(&em->flags);
        }
    }
    if (DU(src->rec38) != 0) {
        const ColiDiscRec38 *r = COLI_P(DU(src->rec38));

        dst->rec38 = COLI_NEW(dst->rec38Count, ColiRec38);
        for (i = 0; i < dst->rec38Count; i++) {
            dst->rec38[i].unk_2 = r[i].unk_2;
            dst->rec38[i].unk_3 = r[i].unk_3;
            coli_load_vec3(&dst->rec38[i].unk_4, r[i].unk_4);
            coli_load_vec3(&dst->rec38[i].unk_14, r[i].unk_14);
            coli_load_vec3(&dst->rec38[i].unk_20, r[i].unk_20);
            coli_load_vec3(&dst->rec38[i].unk_2C, r[i].unk_2C);
            if (DU(r[i].anim) != 0) {
                dst->rec38[i].anim = coli_build_anim(DU(r[i].anim), 0);
            }
        }
    }
    if (DU(src->grid) != 0) {
        s64 wide = (s64)dst->gridColumns * dst->gridRows; /* 64 bits for the reason given in coli_build_object */
        s32 cells;
        s32 k;

        if (wide > 0x7FFFFFFF) {
            OSPanic("stcoli.c", __LINE__, "collision course grid does not fit (%d x %d cells)", (int)dst->gridColumns, (int)dst->gridRows);
        }
        cells = wide < 0 ? 0 : (s32)wide;

        dst->grid = (s16 **)coli_build_ptr_array(DU(src->grid), cells);
        for (k = 0; k < cells; k++) {
            if (dst->grid[k] != NULL) {
                coli_list(dst->grid[k]);
            }
        }
    }
    if (DU(src->sub54) != 0 || effectRefs != 0) {
        u32 cap = 16;
        /* One entry per sub54 record, group and effect reference, 8 slots each. 64 bits: the u32 terms wrapped, a negative sub54Count
           read as 4G, and cap <<= 1 reached 0 (never below the bound) or 0x80000000 (a negative count for COLI_NEW). A ColiShare is
           16 bytes here and the allocator takes at most 0xFFFFFFFF - sizeof(ColiHostBlock), so 2^27 slots is the last table that fits. */
        u64 want = ((DU(src->sub54) != 0 && dst->sub54Count > 0 ? (u64)dst->sub54Count : 0) + (dst->groupCount > 0 ? (u64)dst->groupCount : 0) + effectRefs) * 8;

        if (want > 0x8000000) {
            OSPanic("stcoli.c", __LINE__, "collision share table does not fit the allocator (%d sub54, %d groups)", (int)dst->sub54Count, (int)dst->groupCount);
        }
        while (cap < want) {
            cap <<= 1;
        }
        stcoli_share = COLI_NEW(cap, ColiShare);
        stcoli_share_mask = cap - 1;
    }
    if (DU(src->sub54) != 0) {
        const ColiDiscSub54 *r = COLI_P(DU(src->sub54));

        dst->sub54 = COLI_NEW(dst->sub54Count, ColiSub54);
        for (i = 0; i < dst->sub54Count; i++) {
            coli_build_sub54(&dst->sub54[i], &r[i]);
        }
    } else {
        dst->sub54Count = 0; /* no placed objects: the consumers walk sub54Count entries of `sub54` */
    }
    for (i = 0; i < dst->objectCount; i++) {
        coli_build_object_effects(&dst->objects[i], (const ColiDiscObject *)COLI_P(DU(src->objects)) + i);
    }
    if (dst->groupCount > 0) {
        const ColiDiscGroup *g = COLI_P(DU(src->groups));

        dst->groups = COLI_NEW(dst->groupCount, ColiGroup);
        for (i = 0; i < dst->groupCount; i++) {
            const ColiDiscElem *e = COLI_P(DU(g[i].elems));
            s32 j;

            dst->groups[i].unk_0 = DU(g[i].unk_0);
            dst->groups[i].count = DS(g[i].count);
            dst->groups[i].elems = COLI_NEW(dst->groups[i].count, ColiElem);
            for (j = 0; j < dst->groups[i].count; j++) {
                dst->groups[i].elems[j].unk_0 = DU(e[j].unk_0);
                dst->groups[i].elems[j].unk_4 = COLI_P(DU(e[j].unk_4));
                dst->groups[i].elems[j].unk_C = DU(e[j].unk_C);
            }
            if (DU(g[i].unk_C) != 0) {
                const u32 *c = COLI_P(DU(g[i].unk_C));
                ColiGroupC *h = COLI_NEW(1, ColiGroupC);

                h->unk_1C = COLI_RP(FZGX_BE32_LOAD(&c[0x1C / 4]));
                h->unk_20 = COLI_RP(FZGX_BE32_LOAD(&c[0x20 / 4]));
                dst->groups[i].unk_C = h;
            }
        }
        if (stcoli_share != NULL) {
            stcoli_group_twin = COLI_NEW(dst->groupCount, ColiModelEntry *);
            for (i = 0; i < dst->groupCount; i++) {
                stcoli_group_twin[i] = coli_build_model_entry(DU(src->groups) + (u32)i * sizeof(ColiDiscGroup));
            }
        }
    }
}

static void coli_group_twin_sync(s32 group, s32 elem, const ColiElem *e) {
    ColiModelEntry *twin;

    if (stcoli_group_twin == NULL) {
        return;
    }
    twin = stcoli_group_twin[group];
    if (twin != NULL && twin->frames != NULL && elem < twin->count) {
        twin->frames[elem].flags = e->unk_0;
        twin->frames[elem].object = e->unk_8;
    }
}

/* The effect model entries of ColiObject.unk_D8 / unk_E0 are ColiModelEntry records like the sub54
 * ones; the ones that are not group records (no twin synced them) get their frames resolved here
 * by the same name lookup and the same 8/0x10 flag rule as the group elements above. */
static void coli_effect_entry_resolve(ColiModelEntry *entry, Fn1_1384C_List **list) {
    s32 k;

    if (entry == NULL || entry->frames == NULL) {
        return;
    }
    for (k = 0; k < entry->count; k++) {
        ColiModelFrame *f = &entry->frames[k];
        ColiElem probe;
        Fn1_1384C_Found *found;

        if (f->object != NULL || f->name == NULL) {
            continue;
        }
        probe.unk_4 = (u8 *)f->name;
        found = fn_1_1384C_find(&probe, list);
        f->object = found;
        if (found != NULL && FZGX_BE16_FIELD(found->unk_1A) == 1 && FZGX_BE16_FIELD(found->unk_1C) == 0) {
            const Fn1_1384C_Bit *bits = (const Fn1_1384C_Bit *)((u8 *)found + 0x40);
            const u8 *hdr = (const u8 *)found + FZGX_BE32_FIELD(found->unk_20);
            const u16 *idx = (const u16 *)(hdr + 0x16);
            s32 n = hdr[0x12];

            for (; n > 0; n--, idx++) {
                f->flags |= (FZGX_BE32_FIELD(bits[FZGX_BE16_LOAD(idx)].unk_0) & 1) ? 0x10 : 8;
            }
        }
    }
}

static void coli_effects_resolve(Fn1_1384C_List **list) {
    s32 i;
    s32 k;

    for (i = 0; i < lbl_1_bss_3BE0->objectCount; i++) {
        const ColiObject *obj = &lbl_1_bss_3BE0->objects[i];

        for (k = 0; k < obj->count_D8; k++) {
            coli_effect_entry_resolve(obj->unk_D8[k].effect, list);
        }
        for (k = 0; k < obj->count_E0; k++) {
            coli_effect_entry_resolve(obj->unk_E0[k], list);
        }
    }
}

static void coli_host_free(void) {
    while (stcoli_blocks != NULL) {
        ColiHostBlock *next = stcoli_blocks->next;

        fn_1_46B4(lbl_801A6410, stcoli_blocks, "stcoli.c", 0x2cb);
        stcoli_blocks = next;
    }
    fn_1_46B4(lbl_801A6410, stcoli_disc, "stcoli.c", 0x2cb);
    stcoli_disc = NULL;
    stcoli_done = NULL;
    stcoli_group_twin = NULL;
    stcoli_share = NULL;
    lbl_1_bss_3BE0 = NULL;
}

#undef COLI_P
#undef COLI_RP
#undef DU
#undef DS
#undef DF
#undef DH
#undef COLI_NEW
#endif

#define OFFSET_TO_PTR(base, offset) (void *)((uptr)(offset) + (uptr)(base))

static inline void adjust_anim_ptrs(ColiAnim **pAnim, ColiHeader *base) {
    *pAnim = OFFSET_TO_PTR(base, *pAnim);
    if ((*pAnim)->tracks[0].keys != NULL)
        (*pAnim)->tracks[0].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[0].keys);
    if ((*pAnim)->tracks[1].keys != NULL)
        (*pAnim)->tracks[1].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[1].keys);
    if ((*pAnim)->tracks[2].keys != NULL)
        (*pAnim)->tracks[2].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[2].keys);
    if ((*pAnim)->tracks[3].keys != NULL)
        (*pAnim)->tracks[3].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[3].keys);
    if ((*pAnim)->tracks[4].keys != NULL)
        (*pAnim)->tracks[4].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[4].keys);
    if ((*pAnim)->tracks[5].keys != NULL)
        (*pAnim)->tracks[5].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[5].keys);
}

static inline void adjust_sub54_anim(ColiSub54Anim **pAnim, ColiHeader *base) {
    *pAnim = OFFSET_TO_PTR(base, *pAnim);
    if ((*pAnim)->tracks[0].keys != NULL) (*pAnim)->tracks[0].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[0].keys);
    if ((*pAnim)->tracks[1].keys != NULL) (*pAnim)->tracks[1].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[1].keys);
    if ((*pAnim)->tracks[2].keys != NULL) (*pAnim)->tracks[2].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[2].keys);
    if ((*pAnim)->tracks[3].keys != NULL) (*pAnim)->tracks[3].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[3].keys);
    if ((*pAnim)->tracks[4].keys != NULL) (*pAnim)->tracks[4].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[4].keys);
    if ((*pAnim)->tracks[5].keys != NULL) (*pAnim)->tracks[5].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[5].keys);
    if ((*pAnim)->tracks[6].keys != NULL) (*pAnim)->tracks[6].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[6].keys);
    if ((*pAnim)->tracks[7].keys != NULL) (*pAnim)->tracks[7].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[7].keys);
    if ((*pAnim)->tracks[8].keys != NULL) (*pAnim)->tracks[8].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[8].keys);
    if ((*pAnim)->tracks[9].keys != NULL) (*pAnim)->tracks[9].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[9].keys);
    if ((*pAnim)->tracks[10].keys != NULL) (*pAnim)->tracks[10].keys = OFFSET_TO_PTR(base, (*pAnim)->tracks[10].keys);
}

static inline void adjust_sub54_ptrs(ColiSub54Ptrs **pPtrs, ColiHeader *base) {
    *pPtrs = OFFSET_TO_PTR(base, *pPtrs);
    if ((*pPtrs)->unk_0 != NULL) (*pPtrs)->unk_0 = (void *)((uptr)base + (uptr)(*pPtrs)->unk_0);
    if ((*pPtrs)->unk_4 != NULL) (*pPtrs)->unk_4 = (void *)((uptr)base + (uptr)(*pPtrs)->unk_4);
    if ((*pPtrs)->unk_8 != NULL) (*pPtrs)->unk_8 = (void *)((uptr)base + (uptr)(*pPtrs)->unk_8);
    if ((*pPtrs)->unk_C != NULL) (*pPtrs)->unk_C = (void *)((uptr)base + (uptr)(*pPtrs)->unk_C);
}

static inline void adjust_sub54_c(ColiSub54C **pC, ColiHeader *base) {
    *pC = OFFSET_TO_PTR(base, *pC);
    if ((*pC)->unk_C != NULL) (*pC)->unk_C = OFFSET_TO_PTR(base, (*pC)->unk_C);
}

#define RELOC(field) if ((field) != NULL) (field) = OFFSET_TO_PTR(lbl_1_bss_3BE0, (field))

static inline void init_runtimes(void) {
    u32 saved;
    ColiRuntime *rt = lbl_1_bss_3BE4;
    ColiObject *obj;
    s32 i;

        for (i = 0, obj = lbl_1_bss_3BE0->objects; i < lbl_1_bss_3BE0->objectCount; i++, obj++, rt++) {
            saved = rt->unk_9C;
            fn_80008BEC(rt, 0, sizeof(ColiRuntime));
            rt->unk_9C = saved;
            rt->x = obj->x;
            rt->y = obj->y;
            rt->z = obj->z;
            rt->dx = obj->x - obj->ox;
            rt->dy = obj->y - obj->oy;
            rt->dz = obj->z - obj->oz;
            rt->rx = obj->rx;
            rt->ry = obj->ry;
            rt->rz = obj->rz;
            rt->rx2 = obj->rx;
            rt->ry2 = obj->ry;
            rt->rz2 = obj->rz;
            lbl_8006D758();
            lbl_8006DB74(rt->mtx_2C);
            lbl_8006E0C8(&obj->ox);
            lbl_8006DB74(rt->mtx_5C);
            if (obj->extra != NULL) {
                rt->unk_98 = obj->extra->unk_C;
            }
            rt->flags |= obj->flags;
        }
}

void fn_1_13B98(s32 course, s32 initModels) {
    char path[32];
    LoadFile file;
    u32 compSize;
    u32 uncompSize;
    void *compData;
    void *uncompData;
    s32 i;

    if (stcoli_debug_course != -1) {
        course = stcoli_debug_course;
        stcoli_debug_course = -1;
    }
    sprintf((void *)path, (void *)("stage/COLI_COURSE%02d.lz"), course);
    if (fn_1_45730(path, &file) == 0) {
        fn_1_45730("stage/COLI_COURSE01.lz", &file);
    }
    fn_1_458A0(&file, lbl_1_bss_3BC0, 0x20, 0);
    compSize = (__lwbrx(lbl_1_bss_3BC0, 0) + 0x27) & ~0x1F;
    uncompSize = (__lwbrx(lbl_1_bss_3BC0, 4) + 0x1F) & ~0x1F;
    uncompData = fn_1_45D0(lbl_801A6410, uncompSize, "stcoli.c", 0x181);
    compData = fn_1_45D0(lbl_801A6410, compSize, "stcoli.c", 0x182);
    if (fn_1_458A0(&file, compData, compSize, 0) < 0) {
        OSPanic((void *)("stcoli.c"), 0x184, (void *)("cannot Read"));
    }
    if (fn_1_45850(&file) == 0) {
        OSPanic((void *)("stcoli.c"), 0x185, (void *)("cannot Close"));
    }
    fn_1_12860(compData, uncompData);
    fn_1_46B4(lbl_801A6410, compData, "stcoli.c", 0x189);

#if FZGX_RETAIL_LAYOUT
    lbl_1_bss_3BE0 = uncompData;
    if (lbl_1_bss_3BE0->models != NULL) {
        ColiModelRef *model;
        void *prev = NULL;

        RELOC(lbl_1_bss_3BE0->models);
        for (i = 0, model = lbl_1_bss_3BE0->models; i < lbl_1_bss_3BE0->modelCount; i++, model++) {
            RELOC(model->base);
            RELOC(model->unk_8);
            if (prev != model->unk_8) {
                fn_1_13A28((struct Fn1_13A28 *)model->unk_8, (sptr)lbl_1_bss_3BE0);
            }
            prev = model->unk_8;
        }
    }
    RELOC(lbl_1_bss_3BE0->unk_14);
    lbl_1_bss_3BE0->objects = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->objects);
    {
        ColiObject *obj;

        for (i = 0, obj = lbl_1_bss_3BE0->objects; i < lbl_1_bss_3BE0->objectCount; i++, obj++) {
            s32 j;

            if (0.0f == obj->unk_108 && 0.0f == obj->unk_10C) {
                obj->unk_108 = lbl_1_bss_3BE0->unk_0;
                obj->unk_10C = lbl_1_bss_3BE0->unk_4;
            }
            if (obj->anim != NULL) {
                adjust_anim_ptrs(&obj->anim, lbl_1_bss_3BE0);
            }
            RELOC(obj->polys58);
            for (j = 0; j < 14; j++) {
                if (obj->lists58[j] != NULL) {
                    s32 k;
                    s16 **q;

                    obj->lists58[j] = OFFSET_TO_PTR(lbl_1_bss_3BE0, obj->lists58[j]);
                    for (k = 0, q = obj->lists58[j]; k < obj->columns * obj->rows; k++, q++) {
                        RELOC(*q);
                    }
                }
            }
            RELOC(obj->polys70);
            for (j = 0; j < 14; j++) {
                if (obj->lists70[j] != NULL) {
                    s32 k;
                    s16 **q;

                    obj->lists70[j] = OFFSET_TO_PTR(lbl_1_bss_3BE0, obj->lists70[j]);
                    for (k = 0, q = obj->lists70[j]; k < obj->columns * obj->rows; k++, q++) {
                        RELOC(*q);
                    }
                }
            }
            RELOC(obj->unk_B8);
            RELOC(obj->unk_C0);
            RELOC(obj->unk_C8);
            RELOC(obj->unk_D0);
            RELOC(obj->unk_D8);
            RELOC(obj->unk_E0);
            RELOC(obj->extra);
            RELOC(obj->unk_E8);
            for (j = 0; j < 2; j++) {
                RELOC(obj->unk_110[j].first);
                RELOC(obj->unk_110[j].second);
            }
        }
    }
    RELOC(lbl_1_bss_3BE0->unk_20);
    RELOC(lbl_1_bss_3BE0->unk_24);
    RELOC(lbl_1_bss_3BE0->unk_2C);
    RELOC(lbl_1_bss_3BE0->unk_3C);
    RELOC(lbl_1_bss_3BE0->unk_44);
    RELOC(lbl_1_bss_3BE0->rec24);
    for (i = 0; i < lbl_1_bss_3BE0->rec24Count; i++) {
        lbl_1_bss_3BE0->rec24[i].unk_0 = (void *)((uptr)lbl_1_bss_3BE0 + (uptr)lbl_1_bss_3BE0->rec24[i].unk_0);
    }
    RELOC(lbl_1_bss_3BE0->words);
    for (i = 0; i < lbl_1_bss_3BE0->wordCount; i++) {
        lbl_1_bss_3BE0->words[i] = (void *)((uptr)lbl_1_bss_3BE0 + (uptr)lbl_1_bss_3BE0->words[i]);
    }
    if (lbl_1_bss_3BE0->unk_80 != NULL) {
        ColiAnim *anim;

        lbl_1_bss_3BE0->unk_80 = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->unk_80);
        anim = lbl_1_bss_3BE0->unk_80;
        anim->tracks[0].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim->tracks[0].keys);
        anim->tracks[1].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim->tracks[1].keys);
        anim->tracks[2].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim->tracks[2].keys);
        anim->tracks[3].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim->tracks[3].keys);
        anim->tracks[4].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim->tracks[4].keys);
        anim->tracks[5].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim->tracks[5].keys);
    }
    RELOC(lbl_1_bss_3BE0->unk_84);
    RELOC(lbl_1_bss_3BE0->recA0);
    for (i = 0; i < lbl_1_bss_3BE0->recA0Count; i++) {
        ColiRecA0 *rec = &lbl_1_bss_3BE0->recA0[i];

        RELOC(rec->unk_C);
        RELOC(rec->unk_14);
        RELOC(rec->unk_1C);
    }
    RELOC(lbl_1_bss_3BE0->rec70);
    for (i = 0; i < lbl_1_bss_3BE0->rec70Count; i++) {
        ColiRec70 *rec = &lbl_1_bss_3BE0->rec70[i];

        rec->unk_0 = OFFSET_TO_PTR(lbl_1_bss_3BE0, rec->unk_0);
        RELOC(rec->unk_24);
        RELOC(rec->unk_2C);
        RELOC(rec->unk_34);
        RELOC(rec->unk_3C);
        RELOC(rec->unk_44);
        RELOC(rec->unk_4C);
        RELOC(rec->unk_54);
        if (rec->unk_4C != NULL) {
            rec->unk_5C = OFFSET_TO_PTR(lbl_1_bss_3BE0, rec->unk_5C);
        }
    }
    RELOC(lbl_1_bss_3BE0->unk_90);
    RELOC(lbl_1_bss_3BE0->unk_98);
    RELOC(lbl_1_bss_3BE0->unk_A0);
    RELOC(lbl_1_bss_3BE0->unk_A8);
    RELOC(lbl_1_bss_3BE0->unk_B0);
    if (lbl_1_bss_3BE0->rec38 != NULL) {
        ColiRec38 *rec;

        lbl_1_bss_3BE0->rec38 = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->rec38);
        for (i = 0, rec = lbl_1_bss_3BE0->rec38; i < lbl_1_bss_3BE0->rec38Count; i++, rec++) {
            if (rec->anim != NULL) {
                adjust_anim_ptrs(&rec->anim, lbl_1_bss_3BE0);
            }
        }
    }
    if (lbl_1_bss_3BE0->grid != NULL) {
        s16 **cell;

        lbl_1_bss_3BE0->grid = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->grid);
        for (i = 0, cell = lbl_1_bss_3BE0->grid; i < lbl_1_bss_3BE0->gridColumns * lbl_1_bss_3BE0->gridRows; i++, cell++) {
            RELOC(*cell);
        }
    }
    if (lbl_1_bss_3BE0->sub54 != NULL) {
        ColiSub54 *sub;

        lbl_1_bss_3BE0->sub54 = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->sub54);
        for (i = 0, sub = lbl_1_bss_3BE0->sub54; i < lbl_1_bss_3BE0->sub54Count; i++, sub++) {
            if (sub->unk_30 != NULL) {
                adjust_sub54_anim(&sub->unk_30, lbl_1_bss_3BE0);
            }
            if (sub->unk_34 != NULL) {
                adjust_sub54_ptrs(&sub->unk_34, lbl_1_bss_3BE0);
            }
            if (sub->unk_38 != NULL) {
                adjust_sub54_c(&sub->unk_38, lbl_1_bss_3BE0);
            }
            RELOC(sub->unk_3C);
            sub->unk_8 = OFFSET_TO_PTR(lbl_1_bss_3BE0, sub->unk_8);
        }
    }
    if (lbl_1_bss_3BE0->groupCount > 0) {
        ColiGroup *group;

        lbl_1_bss_3BE0->groups = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->groups);
        for (i = 0, group = lbl_1_bss_3BE0->groups; i < lbl_1_bss_3BE0->groupCount; i++, group++) {
            ColiElem *elem;
            s32 j;

            group->elems = OFFSET_TO_PTR(lbl_1_bss_3BE0, group->elems);
            for (j = 0, elem = group->elems; j < group->count; j++, elem++) {
                elem->unk_4 = OFFSET_TO_PTR(lbl_1_bss_3BE0, elem->unk_4);
            }
            if (group->unk_C != NULL) {
                ColiGroupC *c;

                group->unk_C = OFFSET_TO_PTR(lbl_1_bss_3BE0, group->unk_C);
                c = group->unk_C;
                RELOC(c->unk_1C);
                RELOC(c->unk_20);
            }
        }
    }
#else
    coli_build_host(uncompData, uncompSize);
#endif

    lbl_1_bss_3BE4 = fn_1_45D0(lbl_801A6410, lbl_1_bss_3BE0->objectCount * sizeof(ColiRuntime), "stcoli.c", 0x2A7);
    fn_800793D4(lbl_1_bss_3BE4, 0, lbl_1_bss_3BE0->objectCount * sizeof(ColiRuntime));
    init_runtimes();
    if (initModels != 0 && lbl_1_bss_3BE0->sub54 != NULL) {
        fn_1_9D420(lbl_1_bss_3BE0->sub54, lbl_1_bss_3BE0->sub54Count);
    }
    lbl_1_bss_7AC88 = *lbl_1_bss_3BE0->unk_90 / 512.0f;
    lbl_1_bss_7AC9C = 512.0f / *lbl_1_bss_3BE0->unk_90;
    if (lbl_1_bss_3BE0->models != NULL) {
        fn_1_14DE8(course);
    }
}
#undef OFFSET_TO_PTR
#undef RELOC
/* fzgx:end fn_1_13B98 */

/* fzgx:begin fn_1_14CB4 */
void fn_1_14CB4(void) {
    if (lbl_1_bss_3BE0 != NULL) {
        if (lbl_1_bss_3BE0->sub54 != NULL) {
            fn_1_9D77C(lbl_1_bss_3BE0->sub54, lbl_1_bss_3BE0->sub54Count);
        }

        fn_1_46B4(lbl_801A6410, lbl_1_bss_3BE4, "stcoli.c", 0x2c9);
        lbl_1_bss_3BE4 = NULL;
#if FZGX_RETAIL_LAYOUT
        fn_1_46B4(lbl_801A6410, lbl_1_bss_3BE0, "stcoli.c", 0x2cb);
        lbl_1_bss_3BE0 = NULL;
#else
        coli_host_free();
#endif
    }
}
/* fzgx:end fn_1_14CB4 */

/* fzgx:begin fn_1_14D5C */
void fn_1_14D5C(int arg0, int arg1) {
    char buffer[32];

    sprintf(buffer, "stage/COLI_COURSE%02d.lz", arg0);
    if (arg1 != 0) {
        fn_1_465D0(buffer, 2);
    } else {
        fn_1_465D0(buffer, 1);
    }
}
/* fzgx:end fn_1_14D5C */

/* fzgx:begin fn_1_14DC4 */
uptr fn_1_14DC4(void) {
    if (lbl_1_bss_3BE0 != 0) {
        return (uptr)lbl_1_bss_3BE0->unk_14;
    }
    return 0;
}
/* fzgx:end fn_1_14DC4 */

/* fzgx:begin fn_1_14DE8 */
typedef struct StcoliEntry {
    s32 unk_0;
    s32 unk_4;
    s8 unk_8;
    s8 unk_9;
} StcoliEntry;

StcoliEntry lbl_1_data_51F0[] = { {0x8B, 0, 0, 1}, {0x8C, 0, 1, 0}, {-1, 0, 0, 0} };
StcoliEntry lbl_1_data_5214[] = {
    {0x20, 0, 1, 0}, {0x21, 0, 1, 0}, {0x22, 0, 1, 0}, {0x23, 0, 1, 0}, {0x24, 0, 1, 0}, {0x25, 0, 1, 0},
    {0x26, 0, 1, 0}, {0x27, 0, 1, 0}, {0x28, 0, 1, 0}, {0x29, 0, 1, 0}, {0x2A, 0, 1, 0}, {-1, 0, 0, 0},
};
StcoliEntry lbl_1_data_52A4[] = {
    {0x5E, 0, 0, 1}, {0x5F, 0, 1, 0}, {0x5F, 1, 1, 0}, {0x5F, 2, 1, 0}, {0x79, 0, 0, 1}, {0x79, 1, 0, 1},
    {0x79, 2, 0, 1}, {0x7A, 0, 1, 0}, {-1, 0, 0, 0},
};
StcoliEntry lbl_1_data_5310[] = {
    {0x43, 0, 0, 1}, {0x44, 0, 1, 0}, {0x4F, 0, 0, 1}, {0x50, 0, 1, 0}, {0x5B, 0, 0, 1}, {0x5C, 0, 1, 0},
    {-1, 0, 0, 0},
};
StcoliEntry lbl_1_data_5364[] = {
    {0xA, 0, 0, 1}, {0xB, 1, 1, 0}, {0xB, 0, 1, 0}, {0x14, 0, 0, 1}, {0x15, 0, 1, 0}, {-1, 0, 0, 0},
};
StcoliEntry lbl_1_data_53AC[] = {
    {0x73, 0, 0, 1}, {0x74, 0, 1, 0}, {0x74, 1, 1, 0}, {0x74, 2, 1, 0}, {0x90, 0, 0, 1}, {0x90, 1, 0, 1},
    {0x90, 2, 0, 1}, {0x91, 0, 1, 0}, {0xA7, 0, 0, 1}, {0xA8, 0, 1, 0}, {0xA8, 1, 1, 0}, {0xA8, 2, 1, 0},
    {0xC6, 0, 0, 1}, {0xC6, 1, 0, 1}, {0xC6, 2, 0, 1}, {0xC7, 0, 1, 0}, {-1, 0, 0, 0},
};
/* No entry of lbl_1_data_54B4 points to this table. */
StcoliEntry lbl_1_data_5478[] = { {0x9, 0, 0, 1}, {0xA, 0, 1, 0}, {0x13, 0, 0, 1}, {0x14, 0, 1, 0}, {-1, 0, 0, 0} };

StcoliEntry *lbl_1_data_54B4[36] = {
    NULL, NULL, NULL, lbl_1_data_51F0, NULL, NULL, NULL, lbl_1_data_5214, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, lbl_1_data_52A4, NULL, NULL, NULL, NULL, lbl_1_data_5310, NULL, NULL,
    NULL, NULL, NULL, lbl_1_data_5364, lbl_1_data_53AC, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
};

/* WARNING: compiler-diff device, not original code */
#pragma opt_loop_invariants off
/* WARNING: compiler-diff device, not original code */
#pragma opt_propagation off

void fn_1_14DE8(u32 index) {
    StcoliEntry *entry;
    ColiModelRef *record;
    ColiSegment *part;
    f32 zero;
    f32 value;

    if (lbl_1_bss_3BE0 == NULL) {
        return;
    }
    if (index >= 0x24) {
        return;
    }
    entry = lbl_1_data_54B4[index];
    if (entry == NULL) {
        return;
    }
    while (entry->unk_0 >= 0) {
        record = lbl_1_bss_3BE0->models + entry->unk_0;
        if (entry->unk_4 >= record->count) {
            return;
        }
        part = record->base + entry->unk_4;
        if (entry->unk_8) {
            if ((s32)index == 7) {
                zero = 0.0f;
                value = 1.0f;
                part->n0.x = zero;
                part->n0.y = zero;
                part->n0.z = value;
                part->d0 = -part->a.z;
            } else if (!part->enabledA) {
                part->enabledA = 1;
            }
        }
        if (entry->unk_9) {
            if ((s32)index == 7) {
                zero = 0.0f;
                value = -1.0f;
                part->n1.x = zero;
                part->n1.y = zero;
                part->n1.z = value;
                part->d1 = part->b.z;
            } else if (!part->enabledB) {
                part->enabledB = 1;
            }
        }
        entry++;
    }
}
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
/* fzgx:end fn_1_14DE8 */

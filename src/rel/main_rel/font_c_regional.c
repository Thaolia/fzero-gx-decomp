/* Retained Japan/PAL compiler inputs pending a verified whole-TU regional build. */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/font.h"
#include "runtime/va_list.h"
#include "font.h"
#include "rel/main_rel/ord_tbl_work.h"

#include "game/vec3.h"

extern OrdTblWork *lbl_801A66CC;
#if !FZGX_RETAIL_LAYOUT
/* ord_tbl.c: the node pool is sized in PowerPC bytes (0x18000) and holds a half to three quarters of the nodes here;
 * the host keeps its own, twice as large pool and reports the first refusal */
extern void OSReport(const char *, ...);
/* The two objects of the USA ord_tbl.c that this PAL/JP unit's callers use: sprite's draw order list (kept out of the shared cache
 * block, ord_tbl_work.h) and the table _prolog.c hands to fn_1_542C4. Without them here the host link has to pull the USA ord_tbl.o
 * for them, which brings a second copy of every function of this unit (M-168). */
u16 fzgx_ord_tbl_order[0x400];
OrdTblNode lbl_1_bss_64710[0x1000] __attribute__((aligned(16)));
static u8 fzgx_ord_tbl_pool[0x30000] __attribute__((aligned(16)));
static u32 fzgx_ord_tbl_full;

static void fzgx_ord_tbl_report_full(u32 size) {
    /* first failure, then every 1024th: a full pool is a lost draw, not an error to stop on */
    if ((fzgx_ord_tbl_full++ & 0x3FF) == 0) {
        OSReport("ord_tbl: node pool full, %u allocation(s) refused (last one %u bytes, %u of %u bytes free)\n",
                 fzgx_ord_tbl_full, size, lbl_801A66CC->currSize, lbl_801A66CC->initSize);
    }
}
#endif

extern u32 fn_1_54298(void);
extern u32 fn_1_542A8(void);
extern f32 fn_1_542B8(void);
extern OrdTblWork *lbl_801A66CC;
extern const f32 lbl_1_rodata_2870;
extern void lbl_8006E1B0(const void *src, void *dst);
extern f32 lbl_8006D0B4(f32 value);
extern OrdTblNode *fn_1_54448(s32 arg0);
extern void * fn_1_548AC(u32 amount);
extern void fn_1_5489C(OrdTblNode *tblEntry, OrdTblNode *newNode);
extern void fn_1_54320(void);
extern void fn_1_54668(OrdTblNode *ordTbl, s32 count, u32 order);
extern void fn_1_547F8(OrdTblNode *node);
extern OrdTblNode *fn_1_5448C();
#ifdef __MWERKS__
extern void *fn_1_541A8(void *arg, s32 column);
#else
/* the number is a plain value and the suffix table (sprite.c) holds pointers */
extern char *fn_1_541A8(u32 number, s32 column);
extern char *font_ordinal_suffix[4][6];
#endif
extern u32 lbl_801A66B4;
extern void fn_1_9FA18(void);
extern void fn_1_58248(void);
extern void fn_1_54848(void);

/* fzgx:begin fn_1_5415C */
#ifdef __MWERKS__
void fn_1_5415C(void *arg, s32 value) {
    fn_1_541A8(arg, value);
}
#else
char *fn_1_5415C(u32 number, s32 column) {
    return fn_1_541A8(number, column);
}
#endif
/* fzgx:end fn_1_5415C */

/* fzgx:begin fn_1_5417C */
#ifdef __MWERKS__
void fn_1_5417C(void *arg) {
    fn_1_541A8(arg, lbl_801A66B4);
}
#else
char *fn_1_5417C(u32 number) {
    return fn_1_541A8(number, lbl_801A66B4);
}
#endif
/* fzgx:end fn_1_5417C */

/* fzgx:begin fn_1_541A8 */
// Select the localized form for a number and column, including the special 10–20 range.
#ifndef __MWERKS__
char *fn_1_541A8(u32 number, s32 column) {
    s32 is_special;
    u32 remainder;
    s32 row_index;
    char **row;

    if (number == 0) {
        return "";
    }

    remainder = number - (number / 100) * 100;
    is_special = 0;
    if (remainder >= 10 && remainder <= 20) {
        is_special = 1;
    }

    if (is_special != 0) {
        row_index = 3;
    } else {
        number = remainder - (remainder / 10) * 10;
        is_special = 0;
        if (number >= 4 || number == 0) {
            is_special = 1;
        }
        row_index = 3;
        if (is_special == 0) {
            row_index = number - 1;
        }
    }

    row = font_ordinal_suffix[row_index];
    return row[column < 0 ? 0 : (column > 5 ? 5 : column)];
}
#else
void *fn_1_541A8(void *arg, s32 column) {
    s32 is_special;
    u32 remainder;
    s32 row_index;
    u32 *row;
    u32 number = (u32)arg;

    if (number == 0) {
        return &lbl_1_data_1C5DC;
    }

    remainder = number - (number / 100) * 100;
    is_special = 0;
    if (remainder >= 10 && remainder <= 20) {
        is_special = 1;
    }

    if (is_special != 0) {
        row_index = 3;
    } else {
        number = remainder - (remainder / 10) * 10;
        is_special = 0;
        if (number >= 4 || number == 0) {
            is_special = 1;
        }
        row_index = 3;
        if (is_special == 0) {
            row_index = number - 1;
        }
    }

    row = (u32 *)(lbl_1_data_1C5EC + row_index * 24);
    return (void *)row[column < 0 ? 0 : (column > 5 ? 5 : column)];
}
#endif
/* fzgx:end fn_1_541A8 */

/* fzgx:begin fn_1_54278 */
void fn_1_54278(u32 arg0, u32 arg1) {
    lbl_1_bss_4C680 = arg0;
    lbl_1_bss_4C684 = arg1;
}
/* fzgx:end fn_1_54278 */

/* fzgx:begin fn_1_5428C */
void fn_1_5428C(f32 value) {
    lbl_1_data_1C508.unk_0 = value;
}
/* fzgx:end fn_1_5428C */

/* fzgx:begin fn_1_54298 */
u32 fn_1_54298(void) {
    return lbl_1_bss_4C680;
}
/* fzgx:end fn_1_54298 */

/* fzgx:begin fn_1_542A8 */
u32 fn_1_542A8(void) {
    return lbl_1_bss_4C684;
}
/* fzgx:end fn_1_542A8 */

/* fzgx:begin fn_1_542B8 */
f32 fn_1_542B8(void) {
    return lbl_1_data_1C508.unk_0;
}
/* fzgx:end fn_1_542B8 */

/* fzgx:begin fn_1_542C4 */
// Store the current font parameters and notify the font system.
void fn_1_542C4(OrdTblNode *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    lbl_801A66CC->entries = arg0;
    lbl_801A66CC->maxEntries = arg1;
    lbl_801A66CC->depthOffset = arg2;
    lbl_801A66CC->minDepth = arg3;
    lbl_801A66CC->maxDepth = arg4;
    lbl_801A66CC->depthRange = arg4 - arg3;
    fn_1_54320();
}
/* fzgx:end fn_1_542C4 */

/* fzgx:begin fn_1_54320 */
/* Members of the shared work block reached by offset from its address: written as `->` accesses MWCC
 * numbers more @N temporaries than retail has (the fragment's pool map keys on them). The offsets are
 * retail's under the retail layout and the host type's elsewhere. */
#if FZGX_RETAIL_LAYOUT
#define ORD_OFFSET(field, retail) (retail)
#else
#define ORD_OFFSET(field, retail) LAYOUT_OFFSETOF(OrdTblWork, field)
#endif
#define ORD_UPTR(base, field, retail) (*(uptr *)((base) + ORD_OFFSET(field, retail)))
#define ORD_S32(base, field, retail) (*(s32 *)((base) + ORD_OFFSET(field, retail)))

void fn_1_54320(void) {
    uptr v0;
    uptr v1;
    uptr v2;
    v0 = (uptr)lbl_801A66CC;
    fn_1_54668((OrdTblNode *)ORD_UPTR(v0, entries, 0x30), ORD_S32(v0, maxEntries, 0x34), 1);
    v1 = (uptr)lbl_801A66CC;
    ORD_UPTR(v1, lastEntry, 0x44) = ORD_UPTR(v1, entries, 0x30) + (ORD_S32(v1, maxEntries, 0x34) - 1) * sizeof(OrdTblNode);
    v2 = (uptr)lbl_801A66CC;
    ORD_UPTR(v2, firstEntry, 0x48) = ORD_UPTR(v2, entries, 0x30);
}
/* fzgx:end fn_1_54320 */

/* fzgx:begin fn_1_54384 */
OrdTblNode *fn_1_54384(f32 value) {
    OrdTblWork *state = (*(OrdTblWork **)&lbl_801A66CC);
    f32 pos = -value + state->depthOffset;
    f32 adjusted = pos - state->minDepth;
    s32 index;
    s32 count;
    OrdTblNode *entry;

    if (adjusted < lbl_1_rodata_2870) {
        index = 0;
    } else {
        count = state->maxEntries;
        index = (count * adjusted /
                      (adjusted + state->depthRange));
        if (index >= count) {
            index = count - 1;
        }
    }

    entry = state->entries + index;
    if (state->lastEntry > entry) {
        state->lastEntry = entry;
    }
    if (lbl_801A66CC->firstEntry < entry) {
        lbl_801A66CC->firstEntry = entry;
    }
    return entry;
}
/* fzgx:end fn_1_54384 */

/* fzgx:begin fn_1_54448 */
OrdTblNode *fn_1_54448(s32 arg0) {
    OrdTblNode *temp_r3;

    temp_r3 = lbl_801A66CC->entries + arg0;
    if (lbl_801A66CC->lastEntry > temp_r3) {
        lbl_801A66CC->lastEntry = temp_r3;
    }
    if (lbl_801A66CC->firstEntry < temp_r3) {
        lbl_801A66CC->firstEntry = temp_r3;
        return temp_r3;
    }
    return temp_r3;
}
/* fzgx:end fn_1_54448 */

/* fzgx:begin fn_1_5448C */
static inline f32 fn_1_5448C_read_pointer(OrdTblWork * owner) { return owner->depthRange; }
OrdTblNode *fn_1_5448C(arg, lab_unused0, lab_unused1, lab_unused2)
void *arg;
u32 lab_unused0;
u32 lab_unused1;
u32 lab_unused2;
{
    f32 fzgx_live_;
    f32 fzgx_live;
    Vec3 vec;
    f32 clamp;
    f32 sum;
    f32 distance;
    s32 index;
    OrdTblNode *entry;
    OrdTblWork *state;

    lbl_8006E1B0(arg, &vec);
    state = lbl_801A66CC;
    clamp = state->minDepth;
    fzgx_live = vec.z;
    vec.z = -fzgx_live;
    if (vec.z < clamp) {
        vec.z = clamp;
    }

    sum = vec.x * vec.x;
    fzgx_live_ = vec.y;
    sum += fzgx_live_ * fzgx_live_;
    fzgx_live = vec.z;
    sum += fzgx_live * fzgx_live;
    distance = lbl_8006D0B4(sum);
    state = lbl_801A66CC;
    distance = state->depthOffset + distance - clamp;

    if (distance < (0.0f)) {
        index = 0;
    } else {
        index = (state->maxEntries * distance / (distance + fn_1_5448C_read_pointer(state)));
        if (index >= state->maxEntries) {
            index = state->maxEntries - 1;
        }
    }

    entry = state->entries + index;
    /* the (no-op) casts keep MWCC's @N temporary count at retail's (the fragment's pool map keys on it) */
    if (((OrdTblWork *)state)->lastEntry > entry) {
        ((OrdTblWork *)state)->lastEntry = entry;
    }
    if (lbl_801A66CC->firstEntry < entry) {
        lbl_801A66CC->firstEntry = entry;
    }
    return entry;
}
/* fzgx:end fn_1_5448C */

/* fzgx:begin fn_1_545B8 */
// Reset the font manager's node list and process any completed nodes.
void fn_1_545B8(void) {
    if (lbl_801A66CC->firstEntry >=
        lbl_801A66CC->lastEntry) {
        if (lbl_801A66CC->lastEntry >
            lbl_801A66CC->entries) {
            lbl_801A66CC->lastEntry[-1].next = 0;
        }
        fn_1_547F8(lbl_801A66CC->firstEntry);
    }

    fn_1_54668(lbl_801A66CC->entries,
                lbl_801A66CC->maxEntries, 1);
    lbl_801A66CC->lastEntry =
        lbl_801A66CC->entries +
                (lbl_801A66CC->maxEntries - 1);
    lbl_801A66CC->firstEntry =
        lbl_801A66CC->entries;
    fn_1_9FA18();
    fn_1_58248();
}
/* fzgx:end fn_1_545B8 */

/* fzgx:begin fn_1_54668 */
// Initialize a forward- or reverse-linked list and notify the allocator.
void fn_1_54668(OrdTblNode *node, s32 count, u32 reverse) {
    s32 i;

    if (reverse == 0) {
        i = count - 1;
        for (; i > 0; i--) {
            node->next = node + 1;
            node->drawFunc = 0;
            node++;
        }
        node->next = 0;
        node->drawFunc = 0;
    } else {
        i = count - 1;
        node += i;
        for (; i > 0; i--) {
            node->next = node - 1;
            node->drawFunc = 0;
            node--;
        }
        node->next = 0;
        node->drawFunc = 0;
    }
    fn_1_54848();
}
/* fzgx:end fn_1_54668 */

/* fzgx:begin fn_1_547F8 */
// Invoke each node callback while walking the linked list.
void fn_1_547F8(OrdTblNode *node) {
    while (node != 0) {
        if (node->drawFunc != 0) {
            node->drawFunc(node);
        }
        node = node->next;
    }
}
/* fzgx:end fn_1_547F8 */

/* fzgx:begin fn_1_54848 */
// Synchronize the current and previous font-state values for the next update.
void fn_1_54848(void) {
    lbl_801A66CC->currPtr =
        lbl_801A66CC->initPtr;
    lbl_801A66CC->currSize =
        lbl_801A66CC->initSize;
}
/* fzgx:end fn_1_54848 */

/* fzgx:begin fn_1_54868 */
// Copies the current font state's two counter values into its active fields.
void fn_1_54868(void *arg0, u32 arg1) {
#if !FZGX_RETAIL_LAYOUT
    arg0 = fzgx_ord_tbl_pool;
    arg1 = sizeof(fzgx_ord_tbl_pool);
#endif
    // Volatile access preserves the first retail global-pointer load.
    lbl_801A66CC->initPtr = arg0;
    // Volatile access preserves the second retail global-pointer load.
    lbl_801A66CC->initSize = arg1;
    // Volatile access preserves the third retail global-pointer load.
    lbl_801A66CC->currPtr = lbl_801A66CC->initPtr;
    // Volatile access preserves the fourth retail global-pointer load.
    lbl_801A66CC->currSize = lbl_801A66CC->initSize;
}
/* fzgx:end fn_1_54868 */

/* fzgx:begin fn_1_5489C */
void fn_1_5489C(OrdTblNode *arg0, OrdTblNode *arg1) {
    OrdTblNode *value = arg0->next;
    arg1->next = value;
    arg0->next = arg1;
}
/* fzgx:end fn_1_5489C */

/* fzgx:begin fn_1_548AC */
// Advances the font counter when enough capacity remains and returns its prior value.
void * fn_1_548AC(u32 amount) {
    OrdTblWork *state;
    u8 *previous;

#if !FZGX_RETAIL_LAYOUT
    /* nodes hold 8-byte pointers: keep every allocation 8-aligned */
    amount = (amount + 7) & ~7u;
#endif
    state = lbl_801A66CC;
    if (state->currSize < amount) {
#if !FZGX_RETAIL_LAYOUT
        fzgx_ord_tbl_report_full(amount);
#endif
        return (0);
    }

    previous = state->currPtr;
    state->currPtr = previous + amount;
    state = lbl_801A66CC;
    state->currSize -= amount;
#if !FZGX_RETAIL_LAYOUT
    /* the pool is rewound every frame and keeps old pointers in node padding, which differ between machines (M-166, ord_tbl.c) */
    __builtin_memset(previous, 0, amount);
#endif
    return (void *)(previous);
}
/* fzgx:end fn_1_548AC */

/* fzgx:begin fn_1_548EC */
s32 fn_1_548EC(void *arg0) {
    OrdTblNode *base;
    OrdTblWork *fs;
    s32 offset;
    s32 i;

    i = 0;
    offset = 0;
    fs = lbl_801A66CC;
    while (i < 0x1000) {
        base = fs->entries;
        if (arg0 == (u8 *)base + offset) {
            return i;
        }
        offset += sizeof(OrdTblNode);
        i++;
    }
    return -1;
}
/* fzgx:end fn_1_548EC */

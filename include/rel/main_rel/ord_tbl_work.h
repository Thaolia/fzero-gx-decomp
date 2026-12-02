#ifndef REL_MAIN_REL_ORD_TBL_WORK_H
#define REL_MAIN_REL_ORD_TBL_WORK_H

#include "types.h"
#include "dolphin/types.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* Hand-owned: the depth ordering table's part of the game's shared work block (lbl_801A66CC points
 * at it). ord_tbl.c owns the table; sprite.c keeps its draw order list at 0x8B8. The three pointers
 * widen outside retail, so the fillers shrink to keep every later member at retail's offset. */

typedef struct OrdTblNode {
    struct OrdTblNode *next;
    void (*drawFunc)(struct OrdTblNode *);
} OrdTblNode;

/* The common shape of the nodes callers queue: the list link and draw callback, then one context
 * word (12 bytes in retail). Callers allocate sizeof of it from fn_1_548AC. */
typedef struct OrdTblCtxNode {
    OrdTblNode node;
    void *context;
} OrdTblCtxNode;

CHECK_SIZE(OrdTblCtxNode, 12);
CHECK_OFFSET(OrdTblCtxNode, context, 8);

#if FZGX_RETAIL_LAYOUT
typedef struct OrdTblWork {
    u8 unk_0[0x30];
    OrdTblNode *entries;
    s32 maxEntries;
    f32 depthOffset;
    f32 minDepth;
    f32 maxDepth;
    OrdTblNode *lastEntry;
    OrdTblNode *firstEntry;
    f32 depthRange;
    u8 unk_50[0x1A0 - 0x50];
    u8 *currPtr;
    u8 *initPtr;
    u32 initSize;
    u32 currSize;
    u8 unk_1B0[0x8B8 - 0x1B0];
    u16 order[0x400]; /* draw order of sprite.c's packets, sorted by fn_1_4FD64 */
} OrdTblWork;
#else
/* The block is shared (lbl_801A66CC): the frustum lives at 0x50, the collision work's delta at 0xD4,
 * objput's lights at 0xE0, ColiWork's area from 0x1B0 (coli_work.h). Retail fits the table's five
 * pointers between them; 8-byte pointers do not, and ColiWork itself ends past retail's 0x8B8. So the
 * scalars keep retail's offsets, the pointers and the sprite order list move past ColiWork's host end,
 * and no member overlaps another view's (the M-098 class: initSize/currSize on ColiWork.radius, the
 * order list on ColiWork's probes, volumes and ctx). */
#include "rel/main_rel/coli_work.h"
typedef struct OrdTblWork {
    u8 unk_0[0x34];
    s32 maxEntries;
    f32 depthOffset;
    f32 minDepth;
    f32 maxDepth;
    u8 pad_44[0x4C - 0x44];
    f32 depthRange;
    u8 unk_50[0x1A8 - 0x50];
    u32 initSize;
    u32 currSize;
    u8 unk_1B0[(sizeof(ColiWork) + 7) / 8 * 8 - 0x1B0];
    OrdTblNode *entries;
    OrdTblNode *lastEntry;
    OrdTblNode *firstEntry;
    u8 *currPtr;
    u8 *initPtr;
} OrdTblWork;
_Static_assert(__builtin_offsetof(OrdTblWork, currSize) + 4 <= __builtin_offsetof(ColiWork, radius), "ord_tbl sizes overlap ColiWork");
_Static_assert(__builtin_offsetof(OrdTblWork, entries) >= sizeof(ColiWork), "ord_tbl pointers overlap ColiWork");
/* The block is three 0x400-byte locked-cache blocks (fn_800702E4(3) in game_main.c); retail already
 * lets the order list run past them, and on the host it would start 0xA0 later, over the next block
 * (avdisp's buffer). The host keeps the order list in its own storage (ord_tbl.c). */
_Static_assert(sizeof(OrdTblWork) <= 0xC00, "ord_tbl work exceeds its three cache blocks");
extern u16 fzgx_ord_tbl_order[0x400];
#endif

/* sprite.c's draw order list (u16[0x400]) */
#if FZGX_RETAIL_LAYOUT
#define ORD_TBL_ORDER(work) ((work)->order)
#else
#define ORD_TBL_ORDER(work) ((void)(work), fzgx_ord_tbl_order)
#endif

CHECK_OFFSET(OrdTblWork, entries, 0x30);
CHECK_OFFSET(OrdTblWork, depthRange, 0x4C);
CHECK_OFFSET(OrdTblWork, currPtr, 0x1A0);
CHECK_OFFSET(OrdTblWork, order, 0x8B8);

#endif  // REL_MAIN_REL_ORD_TBL_WORK_H

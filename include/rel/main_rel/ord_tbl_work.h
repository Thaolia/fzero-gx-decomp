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
#define ORD_TBL_WORK_FILL_50 (0x1A0 - 0x50)
#define ORD_TBL_WORK_FILL_END (0x8B8 - 0x1B0)
#else
#define ORD_TBL_WORK_FILL_50 (0x1A0 - 0x5C)
#define ORD_TBL_WORK_FILL_END (0x8B8 - 0x1B8)
#endif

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
    u8 unk_50[ORD_TBL_WORK_FILL_50];
    u8 *currPtr;
    u8 *initPtr;
    u32 initSize;
    u32 currSize;
    u8 unk_1B0[ORD_TBL_WORK_FILL_END];
    u16 order[0x400]; /* draw order of sprite.c's packets, sorted by fn_1_4FD64 */
} OrdTblWork;

CHECK_OFFSET(OrdTblWork, entries, 0x30);
CHECK_OFFSET(OrdTblWork, depthRange, 0x4C);
CHECK_OFFSET(OrdTblWork, currPtr, 0x1A0);
CHECK_OFFSET(OrdTblWork, order, 0x8B8);

#endif  // REL_MAIN_REL_ORD_TBL_WORK_H

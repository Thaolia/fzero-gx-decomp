#ifndef REL_MAIN_REL_TASK_POOL_H
#define REL_MAIN_REL_TASK_POOL_H

#include "types.h"

/* Hand-owned: the task-node pool fn_1_3CF0 (_prolog_b.c) builds in a caller's buffer: a manager,
 * 32 slot pointers and 32 fixed nodes, then `count` more nodes. Its size differs between PowerPC
 * and LP64, so callers size the buffer with TASK_POOL_SIZE. */

typedef struct fn_1_3CF0_Node fn_1_3CF0_Node;

struct fn_1_3CF0_Node {
    void (*func)(void);
    void *unk_4;
    struct fn_1_3CF0_Node *next;
    struct fn_1_3CF0_Node *prev;
    u32 id;
    u32 unk_14;
    void *unk_18;
    u32 unk_1C;
    void *data;
};

struct fn_1_3CF0_Mgr {
    struct fn_1_3CF0_Node *free_list;
    struct fn_1_3CF0_Node *fixed;
    struct fn_1_3CF0_Node *unk_8;
    u32 count;
    u32 unk_10;
    u32 unk_14;
    struct fn_1_3CF0_Node *slots[32];
    struct fn_1_3CF0_Node nodes[32];
};

/* Retail allocates one node more than 32 + count: 0x173C for 0x80 nodes on PowerPC. */
#ifdef __MWERKS__
#define TASK_POOL_NODES_OFFSET ((u32)&((struct fn_1_3CF0_Mgr *)0)->nodes)
#else
#define TASK_POOL_NODES_OFFSET __builtin_offsetof(struct fn_1_3CF0_Mgr, nodes)
#endif
#define TASK_POOL_SIZE(count) (TASK_POOL_NODES_OFFSET + (33 + (count)) * sizeof(struct fn_1_3CF0_Node))

#endif  // REL_MAIN_REL_TASK_POOL_H

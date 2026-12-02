#include "types.h"
#include "dolphin/ax.h"

/* The allocator's view of a voice of the table at lbl_80164D60+0x8B00: next/prev chain the
   allocation lists, next1 the free list, priority the list index. */
typedef AXVPB AXVPBNode;

struct AXAllocBlock {
    AXVPBNode *unk_0;
    AXVPBNode *unk_4;
    AXVPBNode *unk_8;
    AXVPBNode *unk_C;
    AXVPBNode *unk_10;
    AXVPBNode *unk_14;
    AXVPBNode *unk_18;
    AXVPBNode *unk_1C;
    AXVPBNode *unk_20;
    AXVPBNode *unk_24;
    AXVPBNode *unk_28;
    AXVPBNode *unk_2C;
    AXVPBNode *unk_30;
    AXVPBNode *unk_34;
    AXVPBNode *unk_38;
    AXVPBNode *unk_3C;
};

struct AXAllocStack {
    AXVPBNode *head[32];
    AXVPBNode *tail[32];
};

#ifdef __MWERKS__
extern AXVPBNode *lbl_8015D100[32];
extern AXVPBNode *lbl_8015D180[32];
#else
/* The head stack and the tail stack after it are one object (data/lbl_8015CF68.c): fn_80020B3C
   reaches the tail stack through a view of the head stack. */
extern AXVPBNode *lbl_8015D100[64];
#define lbl_8015D180 (&lbl_8015D100[32])
#endif
extern AXVPBNode *lbl_801A6AB8[2];
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL);
extern void fn_80022E68(AXVPBNode *);

void fn_80020874(void) {
    struct AXAllocBlock *tail = (struct AXAllocBlock *)lbl_8015D180;
    struct AXAllocBlock *head = (struct AXAllocBlock *)lbl_8015D100;
    u32 i;

    lbl_801A6AB8[0] = 0;
    for (i = 0; i < 2; i++) {
        tail[i].unk_0 = 0;
        head[i].unk_0 = 0;
        tail[i].unk_4 = 0;
        head[i].unk_4 = 0;
        tail[i].unk_8 = 0;
        head[i].unk_8 = 0;
        tail[i].unk_C = 0;
        head[i].unk_C = 0;
        tail[i].unk_10 = 0;
        head[i].unk_10 = 0;
        tail[i].unk_14 = 0;
        head[i].unk_14 = 0;
        tail[i].unk_18 = 0;
        head[i].unk_18 = 0;
        tail[i].unk_1C = 0;
        head[i].unk_1C = 0;
        tail[i].unk_20 = 0;
        head[i].unk_20 = 0;
        tail[i].unk_24 = 0;
        head[i].unk_24 = 0;
        tail[i].unk_28 = 0;
        head[i].unk_28 = 0;
        tail[i].unk_2C = 0;
        head[i].unk_2C = 0;
        tail[i].unk_30 = 0;
        head[i].unk_30 = 0;
        tail[i].unk_34 = 0;
        head[i].unk_34 = 0;
        tail[i].unk_38 = 0;
        head[i].unk_38 = 0;
        tail[i].unk_3C = 0;
        head[i].unk_3C = 0;
    }
}

void fn_80020928(void) {
    struct AXAllocBlock *tail = (struct AXAllocBlock *)lbl_8015D180;
    struct AXAllocBlock *head = (struct AXAllocBlock *)lbl_8015D100;
    u32 i;

    lbl_801A6AB8[0] = 0;
    for (i = 0; i < 2; i++) {
        tail[i].unk_0 = 0;
        head[i].unk_0 = 0;
        tail[i].unk_4 = 0;
        head[i].unk_4 = 0;
        tail[i].unk_8 = 0;
        head[i].unk_8 = 0;
        tail[i].unk_C = 0;
        head[i].unk_C = 0;
        tail[i].unk_10 = 0;
        head[i].unk_10 = 0;
        tail[i].unk_14 = 0;
        head[i].unk_14 = 0;
        tail[i].unk_18 = 0;
        head[i].unk_18 = 0;
        tail[i].unk_1C = 0;
        head[i].unk_1C = 0;
        tail[i].unk_20 = 0;
        head[i].unk_20 = 0;
        tail[i].unk_24 = 0;
        head[i].unk_24 = 0;
        tail[i].unk_28 = 0;
        head[i].unk_28 = 0;
        tail[i].unk_2C = 0;
        head[i].unk_2C = 0;
        tail[i].unk_30 = 0;
        head[i].unk_30 = 0;
        tail[i].unk_34 = 0;
        head[i].unk_34 = 0;
        tail[i].unk_38 = 0;
        head[i].unk_38 = 0;
        tail[i].unk_3C = 0;
        head[i].unk_3C = 0;
    }
}

void fn_800209DC(AXVPBNode *arg0) {
    AXVPB_LINK_SET(arg0->next, lbl_8015D100[0]);
    lbl_8015D100[0] = arg0;
    arg0->priority = 0;
}

void fn_800209FC(AXVPBNode *arg0) {
    AXVPB_LINK_SET(arg0->next1, lbl_801A6AB8[0]);
    lbl_801A6AB8[0] = arg0;
}

AXVPBNode *fn_80020A0C(void) {
    AXVPBNode *node;

    node = lbl_801A6AB8[0];
    if (node == 0) {
        return node;
    }
    lbl_801A6AB8[0] = AXVPB_LINK(node->next1);
    return node;
}

AXVPBNode *fn_80020A28(AXVPBNode *arg0) {
    u32 index;
    AXVPBNode *head;
    AXVPBNode *tail;
    AXVPBNode *prev;

    index = arg0->priority;
    head = lbl_8015D100[index];
    tail = lbl_8015D180[index];
    if (head == tail) {
        lbl_8015D180[index] = 0;
        lbl_8015D100[index] = 0;
        return arg0;
    }
    if (arg0 == head) {
        lbl_8015D100[index] = AXVPB_LINK(arg0->next);
        head = lbl_8015D100[index];
        head->prev = 0;
        return head;
    }
    if (arg0 == tail) {
        lbl_8015D180[index] = AXVPB_LINK(arg0->prev);
        tail = lbl_8015D180[index];
        tail->next = 0;
        return tail;
    }
    prev = AXVPB_LINK(arg0->prev);
    arg0 = AXVPB_LINK(arg0->next);
    AXVPB_LINK_SET(prev->next, arg0);
    AXVPB_LINK_SET(arg0->prev, prev);
    return arg0;
}

void fn_80020ABC(AXVPBNode *arg0) {
    BOOL v0;
    AXVPBNode *v1;
    v0 = OSDisableInterrupts();
    fn_80020A28(arg0);
    if (arg0->pb.state == 1) {
        arg0->depop = 1;
    }
    fn_80022E68(arg0);
    v1 = lbl_8015D100[0];
    AXVPB_LINK_SET(arg0->next, v1);
    lbl_8015D100[0] = arg0;
    arg0->priority = 0;
    OSRestoreInterrupts(v0);
}

static inline AXVPBNode **fn_80020B3C_array_read(AXVPBNode **array) { return array; }
#pragma opt_common_subs off
AXVPBNode *fn_80020B3C(u32 arg0, void (*arg1)(void *vpb), u32 arg2) {
    AXVPBNode *node;
    struct AXAllocStack *p;
    AXVPBNode *a;
    AXVPBNode *r;
    AXVPBNode **hp;
    AXVPBNode **tp;
    AXVPBNode *b;
    AXVPBNode **slot;
    u32 idx;
    u32 i;
    BOOL irq;

    idx = arg0;
    p = (struct AXAllocStack *)lbl_8015D100;
    irq = OSDisableInterrupts();
    r = fn_80020B3C_array_read(p->head)[0];
    if (r != 0) {
        p->head[0] = AXVPB_LINK(r->next);
    }
    node = r;
    if (node == 0) {
        hp = &p->head[1];
        tp = &p->tail[1];
        for (i = 1; i < idx; i++) {
            a = *hp;
            r = 0;
            if (a != 0) {
                b = *tp;
                if (a == b) {
                    r = a;
                    *tp = 0;
                    *hp = 0;
                } else if (b != 0) {
                    r = b;
                    *tp = AXVPB_LINK(b->prev);
                    (*tp)->next = 0;
                }
            }
            node = r;
            if (r != 0) {
                if (r->pb.state == 1) {
                    r->depop = 1;
                }
                if (r->callback != 0) {
                    AXVPB_CALLBACK(r->callback)(node);
                }
                break;
            }
            hp++;
            tp++;
        }
    }
    if (node != 0) {
        slot = &p->head[idx];
        (void) slot;  /* fzgx: keeps the web at its definition */
        AXVPB_LINK_SET(node->next, *slot);
        node->prev = 0;
        if (node->next != 0) {
            AXVPB_LINK_SET((*slot)->prev, node);
            *slot = node;
        } else {
            p->tail[idx] = node;
            *slot = node;
        }
        node->priority = idx;
        AXVPB_CALLBACK_SET(node->callback, arg1);
        node->userContext = arg2;
        fn_80022E68(node);
    }
    OSRestoreInterrupts(irq);
    return node;
}
#pragma opt_common_subs reset

void fn_80020CB0(AXVPBNode *arg0, u32 arg1) {
    BOOL v0;
    AXVPBNode **slot;

    v0 = OSDisableInterrupts();
    fn_80020A28(arg0);
    slot = &lbl_8015D100[arg1];
    AXVPB_LINK_SET(arg0->next, *slot);
    arg0->prev = 0;
    if (arg0->next != 0) {
        AXVPB_LINK_SET((*slot)->prev, arg0);
        *slot = arg0;
    } else {
        lbl_8015D180[arg1] = arg0;
        *slot = arg0;
    }
    arg0->priority = arg1;
    OSRestoreInterrupts(v0);
}

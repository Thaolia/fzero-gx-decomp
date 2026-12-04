#include <types.h>
#include <dolphin/os/OSInterrupt.h>
#include "types.h"
#include <dolphin/ar.h>
#include <dolphin/arq.h>
#include "dol/data/lbl_801A64E8.h"


/* --- dol/ARQPostRequest.c --- */


extern ARQRequest *lbl_801A6A00;

extern ARQRequest *lbl_801A6A04;

extern ARQRequest *lbl_801A6A08;

extern ARQRequest *lbl_801A6A0C;

extern ARQRequest *lbl_801A6A10;

extern ARQRequest *lbl_801A6A14;

extern ARQCallback lbl_801A6A18;

void __ARQServiceQueueLo(void);

void fn_80020460(void);

static inline void __ARQPopTaskQueueHi(void) {
    if (lbl_801A6A00) {
        if (lbl_801A6A00->type == 0x00) {
            ARStartDMA(lbl_801A6A00->type, lbl_801A6A00->source, (u32)lbl_801A6A00->dest,
                       lbl_801A6A00->length);
        } else {
            ARStartDMA(lbl_801A6A00->type, lbl_801A6A00->dest, (u32)lbl_801A6A00->source,
                       lbl_801A6A00->length);
        }
        lbl_801A6A18 = lbl_801A6A00->callback;
        lbl_801A6A10 = lbl_801A6A00;
        lbl_801A6A00 = lbl_801A6A00->next;
    }
}


/* --- dol/fn_800206FC.c --- */
/* --- dol/fn_800206FC.c --- */
extern u32 lbl_801A6A20;

u32 fn_800206FC(u32 arg0) {
    u32 v0;
    if ((arg0 & 0x1F) != 0) {
    v0 = (arg0 + (32 - (arg0 & 0x1F)));
    lbl_801A6A20 = v0;
    return arg0;
    }
    lbl_801A6A20 = arg0;
    /* retail leaves its argument in r3 for the caller */
    return arg0;
}

/* --- dol/fn_8002071C.c --- */
/* --- dol/fn_8002071C.c --- */

u32 fn_8002071C(void) {
    return lbl_801A6A20;
}

/* --- dol/fn_80020724.c --- */
extern u8 lbl_801A6AB0[8];
extern u8 lbl_801A6AA8[8];
extern u8 lbl_801A6AA0[8];
extern u8 lbl_801A6A98[8];
extern u8 lbl_801A6A90[8];
extern u8 lbl_801A6A88[8];
extern u8 lbl_801A6A80[8];
extern u8 lbl_801A6A78[8];
extern u8 lbl_801A6A70[8];
extern u8 lbl_801A6A68[8];
extern u8 lbl_801A6A60[8];
extern u8 lbl_801A6A58[8];
extern u8 lbl_801A6A50[8];
extern u8 lbl_801A6A48[8];
extern u8 lbl_801A6A40[8];
extern u8 lbl_801A6A38[8];
extern u8 lbl_801A6A30[8];
extern u8 lbl_801A6A28[8];

void fn_80020724(void) {
    lbl_801A6AB0[0] = 0;
    lbl_801A6AB0[0] = 0;
    lbl_801A6AA8[0] = 0;
    lbl_801A6AA0[0] = 0;
    lbl_801A6A98[0] = 0;
    lbl_801A6A90[0] = 0;
    lbl_801A6A88[0] = 0;
    lbl_801A6A80[0] = 0;
    lbl_801A6A78[0] = 0;
    lbl_801A6A70[0] = 0;
    lbl_801A6A68[0] = 0;
    lbl_801A6A60[0] = 0;
    lbl_801A6A58[0] = 0;
    lbl_801A6A50[0] = 0;
    lbl_801A6A48[0] = 0;
    lbl_801A6A40[0] = 0;
    lbl_801A6A38[0] = 0;
    lbl_801A6A30[0] = 0;
    lbl_801A6A28[0] = 0;
}

/* --- dol/fn_80020778.c --- */
extern void OSRegisterVersion(const char *);
extern void fn_80020874(void);
extern void fn_80020D58(void);
extern void fn_800218EC(void);
extern void fn_80021C7C(void);
extern void fn_80022420(void);
extern void fn_80022EA4(void);

void fn_80020778(void) {
    OSRegisterVersion((const char *)lbl_801A64E8.at_0);
    fn_80020874();
    fn_80022EA4();
    fn_80022420();
    fn_80020D58();
    fn_800218EC();
    fn_80021C7C();
}

/* --- dol/fn_800207B4.c --- */
extern void fn_80020928(void);
extern void fn_800230A0(void);
extern void fn_8002244C(void);
extern void fn_80020E3C(void);
extern void fn_80021910(void);
extern void fn_80021FBC(void);

void fn_800207B4(void) {
    fn_80020928();
    fn_800230A0();
    fn_8002244C();
    fn_80020E3C();
    fn_80021910();
    fn_80021FBC();
}

/* --- dol/fn_800207E8.c --- */
extern void *lbl_8015D100[32];

uptr fn_800207E8(u32 index) {
    return (uptr)lbl_8015D100[index];
}

/* --- dol/fn_80020800.c --- */
#include "dolphin/ax.h"
/* the allocator's voice (src/dol/ax/AXAlloc.c): priority at 0xC, callback at 0x10 */
typedef AXVPB Node;

extern Node *fn_80020A0C(void);
extern Node *fn_80020A28(Node *);
extern void fn_800209DC(Node *);

void fn_80020800(void) {
    Node *node;

    node = fn_80020A0C();
    while (node != 0) {
        if (node->priority != 0) {
            if (node->callback != 0) {
                AXVPB_CALLBACK(node->callback)(node);
            }
            fn_80020A28(node);
            fn_800209DC(node);
        }
        node = fn_80020A0C();
    }
}

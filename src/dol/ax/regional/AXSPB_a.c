/* PAL (GFZP01) regional piece of dol/ax/AXSPB.c: the USA source of fn_80021FBC; the other functions of the USA unit sit in another PAL range or are PAL-specific. USA does not build this file. */
#include "types.h"
#include "dolphin/ax.h"
#pragma pack(1)
struct Entry { s32 unk_0; s16 unk_4; };
#pragma pack()
extern struct Entry lbl_80164D20[9];
extern s32 lbl_801A6B38, lbl_801A6B3C, lbl_801A6B40, lbl_801A6B44, lbl_801A6B48, lbl_801A6B4C, lbl_801A6B50, lbl_801A6B54, lbl_801A6B58;



/* --- dol/fn_80021FBC.c --- */
extern u32 AIStopDMA(void);
extern u32 OSDisableInterrupts(void);
extern u32 OSRestoreInterrupts(u32);
extern void OSSleepThread(void *);
extern void *fn_80028E48(void *);
extern u32 lbl_80160C80[];
extern AXCallback lbl_801A6B20;
extern u32 lbl_801A6B30;

void fn_80021FBC(void) {
    u32 v0;
    u32 t0;
    t0 = OSDisableInterrupts();
    lbl_801A6B20 = 0;
    v0 = t0;
    fn_80028E48(&lbl_80160C80);
    OSSleepThread(&lbl_801A6B30);
    AIStopDMA();
    OSRestoreInterrupts(v0);
}

/* --- dol/fn_80022014.c --- */
/* --- dol/fn_80022014.c --- */

void fn_80022014(AXCallback arg0);

/* --- dol/fn_8002201C.c --- */

u32 fn_8002201C(void);



extern void DCFlushRange(void *, u32);

static inline void update(struct Entry *e, s32 *src) {
    s32 v;
    v = *src / 160;
    if (v != 0) {
        s16 nv;
        if (v > 20) {
            v = 20;
        }
        if (v < -20) {
            v = -20;
        }
        e->unk_0 = *src;
        nv = (-v);
        *src = *src - v * 160;
        e->unk_4 = nv;
    } else {
        *src = 0;
        e->unk_0 = 0;
        e->unk_4 = 0;
    }
}

void fn_80022028(void);



/* --- dol/fn_80022420.c --- */
/* --- dol/fn_80022420.c --- */

void fn_80022420(void);

/* --- dol/fn_8002244C.c --- */
// fn_8002244C: empty in retail (single blr).
void fn_8002244C(void);

/* --- dol/fn_80022450.c --- */
struct fn_80022450_Arg0 {
    u8 pad_0[0x52];
    s16 unk_52;
    s16 unk_54;
    s16 unk_56;
    s16 unk_58;
    s16 unk_5A;
    s16 unk_5C;
    s16 unk_5E;
    s16 unk_60;
    s16 unk_62;
};

void fn_80022450(struct fn_80022450_Arg0 *arg0);

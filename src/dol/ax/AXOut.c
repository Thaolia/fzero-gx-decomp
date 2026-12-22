#include "mmu_addr.h"
#include "types.h"
#include "dolphin/os/OSTime.h"

#include "dolphin/ax_out.h"

typedef u32 (*fn_80021930_Fn0)(void);

typedef struct fn_80021930_State {
#ifdef __MWERKS__
    u8 pad_0[0x47D0];
#endif
    OSTime unk_47D0;
    OSTime unk_47D8;
    OSTime unk_47E0;
    OSTime unk_47E8;
    OSTime unk_47F0;
    OSTime unk_47F8;
    u32 unk_4800;
} fn_80021930_State;

/* Retail addresses the profile in lbl_80160C80 and the DSP task off the output buffers' base;
   outside MWCC they are lbl_80160C80's own members (dolphin/ax_out.h). */
#ifdef __MWERKS__
#define AXOUT_PROFILE(p) (p)
#define AXOUT_STATE ((State *)lbl_80160500)
#define AXOUT_DRAM_IMAGE ((uptr)(lbl_80160500 + 0x1f4))
#else
#define AXOUT_PROFILE(p) ((fn_80021930_State *)&lbl_80160C80.profile)
#define AXOUT_STATE ((State *)&lbl_80160C80.task)
#define AXOUT_DRAM_IMAGE ((uptr)lbl_80160C80.dram_image)
#endif

typedef struct {
#ifdef __MWERKS__
    u8 unk0[0x780];
#endif
    u32 unk780;
    u32 unk784;
    u32 unk788;
    uptr unk78c;
    u32 unk790;
    u32 unk794;
    uptr unk798;
    u32 unk79c;
    u32 unk7a0;
    u16 unk7a4;
    u16 unk7a6;
    uptr unk7a8;
    uptr unk7ac;
    uptr unk7b0;
    uptr unk7b4;
} State;

extern u32 lbl_8015FF00[];
extern u8 lbl_80126240[7968];
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's DSP microcode image (7,872 bytes against USA's 7,968): dol/data/regional/lbl_80128B00_palonly.c. */
extern u8 lbl_80128B00[7872];
#endif
extern u32 lbl_80160500[480];
#ifdef __MWERKS__
extern u8 lbl_80160C80[16544];
#else
extern AXOutTask lbl_80160C80;
#endif
extern u16 lbl_801A64F0[4];
extern u32 lbl_801A6AF8;
extern uptr lbl_801A6AFC;
extern u32 lbl_801A6B04;
extern u32 lbl_801A6B08;
/* AI/DSP interrupt callbacks read and update this AXOut state variable asynchronously. */
extern volatile u32 lbl_801A6B10;
/* AI/DSP interrupt callbacks read and update this AXOut state variable asynchronously. */
extern volatile u32 lbl_801A6B14;
/* AI/DSP interrupt callbacks read and update this AXOut state variable asynchronously. */
extern volatile OSTime lbl_801A6B18;
extern uptr lbl_801A6B20;
/* The DSP callback updates this flag asynchronously while the wait spins. */
extern volatile s32 lbl_801A6B24;
extern u32 lbl_801A6B28;
/* AI/DSP interrupt callbacks update this AXOut state variable asynchronously. */
extern volatile u32 lbl_801A6B2C;
extern u8 lbl_801A6B30[2 * sizeof(void *)];

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL keeps three 0x280-byte output buffers before the extra block (USA two). The retail object lbl_80162F00 (0x4A00 bytes) starts with them and goes on with the two 0x2000-byte DSP images, which the host holds in lbl_80160C80 (AXOutTask). */
u32 lbl_80162F00[0xA00 / sizeof(u32)] __attribute__((aligned(32)));
/* PAL-only .sbss words: the second DMA buffer index (lbl_801A6B10, PAL lbl_801A9FD0, is the first) and the buffer mode that fn_80021C7C stores (1 selects three buffers). */
volatile u32 lbl_801A9FD4;
u32 lbl_801AA000;
#define AXOUT_BUFFERS lbl_80162F00
#define AXOUT_EXTRA_BLOCK 0x780
#else
#define AXOUT_BUFFERS lbl_80160500
#define AXOUT_EXTRA_BLOCK 0x500
#endif

extern OSTime OSGetTime(void);
extern u32 DSPCheckMailToDSP(void);
extern void DSPSendMailToDSP(u32);
extern void AIInitDMA(u32, u32);
extern void AIStartDMA(void);
extern u32 fn_80022BF4(u32);
extern u32 fn_80022028(void);
extern u8 *fn_80021200(void);
extern void fn_80020800(void);
extern u32 fn_80020FA4(void);
extern void fn_8002123C(void *, void *);
extern u32 fn_800224E4(void);
extern uptr fn_800235D4(void);
extern void fn_80028E88(void *);
extern void OSWakeupThread(void *);
extern void OSInitThreadQueue(void *);
extern s32 fn_80028DD0(void);
extern void DSPInit(void);
extern void DSPAddTask(void *);
extern void DCFlushRange(void *, u32);
extern void *fn_8001DF00(void (*)(void));

void fn_800218EC(void) {
    lbl_801A6B08 = 0;
    lbl_801A6AF8 = 0;
    lbl_801A6AFC = (uptr)&lbl_8015FF00;
    lbl_801A6B04 = 1;
}

// fn_80021910: empty in retail (single blr).
void fn_80021910(void) {
}

void fn_80021914(u32 arg0) {
    if (lbl_801A6B08 == arg0) {
        return;
    }
    lbl_801A6B08 = arg0;
}

u32 fn_80021928(void) {
    return lbl_801A6B08;
}

void fn_80021930(u32 arg0) {
    fn_80021930_State *p;
    u8 *ptr;
    u8 *dst;
    u32 v;
    u32 i;

    p = (fn_80021930_State *)AXOUT_BUFFERS;
    AXOUT_PROFILE(p)->unk_47D0 = OSGetTime();
    fn_80022BF4(arg0);
    fn_80022028();
    ptr = fn_80021200();
    DSPSendMailToDSP(0xBABE0180);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(FZGX_MMU_HANDLE(ptr));
    while (DSPCheckMailToDSP())
        ;
    fn_80020800();
    AXOUT_PROFILE(p)->unk_47D8 = OSGetTime();
    fn_80020FA4();
    AXOUT_PROFILE(p)->unk_47E0 = OSGetTime();
    AXOUT_PROFILE(p)->unk_47E8 = OSGetTime();
    if (lbl_801A6B20 != 0) {
        ((fn_80021930_Fn0)lbl_801A6B20)();
    }
    AXOUT_PROFILE(p)->unk_47F0 = OSGetTime();
    fn_8002123C((u8 *)p + AXOUT_EXTRA_BLOCK, (u8 *)p + lbl_801A6B10 * 640);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    /* PAL: with three buffers the index wraps modulo 3 and the DMA is started by the callback (fn_80021AB8) */
    v = lbl_801A6B10;
    lbl_801A6B10 = v + 1;
    if (lbl_801AA000 == 1) {
        lbl_801A6B10 = lbl_801A6B10 % 3;
    } else {
        lbl_801A6B10 &= 1;
        AIInitDMA(FZGX_MMU_HANDLE((u8 *)p + lbl_801A6B10 * 640), 640);
    }
#else
    v = lbl_801A6B10;
    lbl_801A6B10 = v + 1;
    lbl_801A6B10 &= 1;
    AIInitDMA(FZGX_MMU_HANDLE((u8 *)p + lbl_801A6B10 * 640), 640);
#endif
    AXOUT_PROFILE(p)->unk_47F8 = OSGetTime();
    AXOUT_PROFILE(p)->unk_4800 = fn_800224E4();
    dst = (u8 *)fn_800235D4();
    if (dst != 0) {
        u8 *s = (u8 *)&AXOUT_PROFILE(p)->unk_47D0;
        for (i = 0; i < 56; i++) {
            *dst++ = *s++;
        }
    }
}

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL (retail fn_800225E4): with three buffers the callback also starts the DMA of the next one */
void fn_80021AB8(void) {
    if (lbl_801A6B14 == 0) {
        lbl_801A6B18 = OSGetTime();
    }

    if (lbl_801A6B14 == 1) {
        lbl_801A6B14 = 0;
        fn_80021930(0);
    } else {
        lbl_801A6B14 = 2;
        fn_80028E88(&lbl_80160C80);
    }
    if (lbl_801AA000 == 1) {
        AIInitDMA(FZGX_MMU_HANDLE((u8 *)AXOUT_BUFFERS + lbl_801A9FD4 * 640), 640);
        lbl_801A9FD4 = lbl_801A9FD4 + 1;
        lbl_801A9FD4 = lbl_801A9FD4 % 3;
    }
}
#else
void fn_80021AB8(void) {
    if (lbl_801A6B14 == 0) {
        lbl_801A6B18 = OSGetTime();
    }

    if (lbl_801A6B14 == 1) {
        lbl_801A6B14 = 0;
        fn_80021930(0);
    } else {
        lbl_801A6B14 = 2;
        fn_80028E88(&lbl_80160C80);
    }
}
#endif

void fn_80021B20(void) {
    lbl_801A6B24 = 1;
}

void fn_80021B2C(DSPTaskInfo *task) {
    if (lbl_801A6B14 == 2) {
        lbl_801A6B14 = 0;
        fn_80021930((u32)(OSGetTime() - lbl_801A6B18) / 4);
        return;
    }
    lbl_801A6B14 = 1;
}

void cbForCancelAllSync(void) {
    lbl_801A6B28 = 1;
    OSWakeupThread(&lbl_801A6B30);
}

void fn_80021BB0(void) {
    State *state = AXOUT_STATE;

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    state->unk78c = (uptr)lbl_80128B00;
#else
    state->unk78c = (uptr)lbl_80126240;
#endif
    state->unk790 = lbl_801A64F0[0];
    state->unk794 = 0;
    state->unk798 = AXOUT_DRAM_IMAGE;
    state->unk79c = 0x2000;
    state->unk7a0 = 0;
    state->unk7a4 = 0x10;
    state->unk7a6 = 0x30;
    state->unk7a8 = (uptr)fn_80021B20;
    state->unk7ac = (uptr)fn_80021B2C;
    state->unk7b0 = (uptr)cbForCancelAllSync;
    state->unk7b4 = 0;
    state->unk784 = 0;

    lbl_801A6B24 = 0;
    lbl_801A6B28 = 0;
    OSInitThreadQueue(lbl_801A6B30);
    if (!fn_80028DD0()) {
        DSPInit();
    }
    DSPAddTask(&state->unk780);
    while (!lbl_801A6B24) {
    }
}

#ifdef __MWERKS__
u32 fzgx_obj_lbl_80160500[2][160];
u32 lbl_80160500__fzgx_offset_500[160];
#else
#define fzgx_obj_lbl_80160500 (*(u32 (*)[2][160])lbl_80160500)
#define lbl_80160500__fzgx_offset_500 (*(u32 (*)[160])&lbl_80160500[320])
#endif

/* WARNING: compiler-diff device, not original code: this unit builds with -opt nodeadstore (config/GFZE01/units.json) and this pragma turns dead-store elimination back on for fn_80021C7C only. Without the pragma fn_80021C7C frame 32 -> 16 (10 diff lines); without both the flag and the pragma fn_80021930 frame 24 -> 32 (14 diff lines; ++ on the frame counter instead of the v copy is the same) */
#pragma opt_dead_assignments on
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL (retail fn_800227FC) takes the buffer mode as its argument; its only caller chain (fn_80021240 -> fn_80021264) passes 0, so the host keeps the void prototype of the callers and the three-buffer branches stay unreachable. */
void fn_80021C7C(void) {
    u32 i;
    u32 *p;
    u32 mode = 0;

    lbl_801A6B10 = 0;
    lbl_801A9FD4 = 0;
    lbl_801AA000 = mode;
    lbl_801A6B2C = 0;
    p = (u32 *)AXOUT_BUFFERS;
    for (i = 0; i < 480; i++) {
        *p = 0;
        p++;
    }
    DCFlushRange(AXOUT_BUFFERS, 0x780);
    p = (u32 *)((u8 *)AXOUT_BUFFERS + AXOUT_EXTRA_BLOCK);
    for (i = 0; i < 160; i++) {
        *p = 0;
        p++;
    }
    DCFlushRange((u8 *)AXOUT_BUFFERS + AXOUT_EXTRA_BLOCK, 0x280);
    fn_80021BB0();
    fn_8001DF00(fn_80021AB8);
    if (lbl_801AA000 == 1) {
        fn_8002123C((u8 *)AXOUT_BUFFERS + AXOUT_EXTRA_BLOCK, (u8 *)AXOUT_BUFFERS + 0x500);
    } else {
        fn_8002123C((u8 *)AXOUT_BUFFERS + AXOUT_EXTRA_BLOCK, (u8 *)AXOUT_BUFFERS + 0x280);
    }
    lbl_801A6B14 = 1;
    lbl_801A6B20 = 0;
    if (lbl_801AA000 == 1) {
        AIInitDMA(FZGX_MMU_HANDLE((u8 *)AXOUT_BUFFERS + lbl_801A9FD4 * 640), 640);
        lbl_801A9FD4 = lbl_801A9FD4 + 1;
        lbl_801A9FD4 = lbl_801A9FD4 & 1;
    } else {
        AIInitDMA(FZGX_MMU_HANDLE((u8 *)AXOUT_BUFFERS + lbl_801A6B10 * 640), 640);
    }
    AIStartDMA();
}
#else
void fn_80021C7C(void) {
    u32 i;
    u32 *p;

    lbl_801A6B10 = 0;
    lbl_801A6B2C = 0;
    p = (u32 *)fzgx_obj_lbl_80160500;
    for (i = 0; i < 320; i++) {
        *p = 0;
        p++;
    }
    DCFlushRange(fzgx_obj_lbl_80160500, sizeof(fzgx_obj_lbl_80160500));
    p = lbl_80160500__fzgx_offset_500;
    for (i = 0; i < 160; i++) {
        *p = 0;
        p++;
    }
    DCFlushRange(lbl_80160500__fzgx_offset_500, sizeof(lbl_80160500__fzgx_offset_500));
    fn_80021BB0();
    fn_8001DF00(fn_80021AB8);
    fn_8002123C(lbl_80160500__fzgx_offset_500, &fzgx_obj_lbl_80160500[1][0]);
    lbl_801A6B14 = 1;
    lbl_801A6B20 = 0;
    AIInitDMA(FZGX_MMU_HANDLE(&fzgx_obj_lbl_80160500[lbl_801A6B10][0]), sizeof(fzgx_obj_lbl_80160500[0]));
    AIStartDMA();
}
#endif
#pragma opt_dead_assignments reset

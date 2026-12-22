/* PAL (GFZP01) sub-range fragment of dol/ax/AXOut.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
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
#define AXOUT_DRAM_IMAGE ((uptr)(lbl_80160500 + 0x280))
#else
#define AXOUT_PROFILE(p) ((fn_80021930_State *)&lbl_80160C80.profile)
#define AXOUT_STATE ((State *)&lbl_80160C80.task)
#define AXOUT_DRAM_IMAGE ((uptr)lbl_80160C80.dram_image)
#endif

typedef struct {
#ifdef __MWERKS__
    u8 unk0[0x4A00];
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

void fn_800218EC(void);

// fn_80021910: empty in retail (single blr).
void fn_80021910(void);

void fn_80021914(u32 arg0);

u32 fn_80021928(void);

void fn_80021930(u32 arg0);

void fn_80021AB8(void);

void fn_80021B20(void);

void fn_80021B2C(DSPTaskInfo *task);

void cbForCancelAllSync(void);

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

#pragma opt_dead_assignments on
void fn_80021C7C(void);
#pragma opt_dead_assignments reset

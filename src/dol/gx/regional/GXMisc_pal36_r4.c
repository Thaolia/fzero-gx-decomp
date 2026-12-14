/* PAL (GFZP01) sub-range fragment of dol/gx/GXMisc.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include "types.h"
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include <dolphin/os/OSInterrupt.h>
#include <types.h>
#include <dolphin/types.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os.h>
#include <dolphin/gx/GXMisc.h>
#define SET_REG_FIELD_RL(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

extern GXDrawSyncCallback lbl_801A6C10;
extern GXDrawDoneCallback lbl_801A6C14;
extern GXBool lbl_801A6C18;
extern OSThreadQueue lbl_801A6C1C;

void OSSleepThread(OSThreadQueue *queue);
void OSWakeupThread(OSThreadQueue *queue);
void OSInitThreadQueue(OSThreadQueue *queue);
void *__OSSetInterruptHandler(s16 interrupt, void (*handler)(s16, OSContext *));
void GXTokenInterruptHandler(s16 interrupt, OSContext *context);
void GXFinishInterruptHandler(s16 interrupt, OSContext *context);
void GXFlush(void);


void GXSetMisc(u32 arg0, u32 arg1);

extern u32 PPCSync(void);
extern u32 fn_8003458C(void);

void GXFlush(void);

extern u32 PPCMfwpar(void);
extern void PPCMtwpar(u32);

void fn_80033E7C(void);

typedef signed long long OSTime;

void fn_80033EB0(void);

GXFifoObj *fn_80032368(void);

OSTime OSGetTime(void);

extern void *__memReg;

static inline u32 __GXReadMEMCounterU32(u32 low, u32 high) {
// Hardware or OS state can change asynchronously.
    u32 high0 = (*(volatile u16 *)((volatile u16 *)__memReg + (high)));
    u32 high1;
    u32 lowValue;
    do {
        high1 = high0;
// Hardware or OS state can change asynchronously.
        lowValue = (*(volatile u16 *)((volatile u16 *)__memReg + (low)));
// Hardware or OS state can change asynchronously.
        high0 = (*(volatile u16 *)((volatile u16 *)__memReg + (high)));
    } while (high0 != high1);
    return (high0 << 16) | lowValue;
}

#ifdef __MWERKS__
// Hardware or OS state can change asynchronously.
volatile u32 __PIRegs[] : FZGX_ADDR___PIRegs;
#else
extern vu32 __PIRegs[];
#endif

static inline void __GXAbortWait(u32 clocks) {
    OSTime time0;
    OSTime time1;
    time0 = OSGetTime();
    do {
        time1 = OSGetTime();
    } while (time1 - time0 <= (clocks / 4));
}

static inline void __GXAbortWaitPECopyDone(void) {
    u32 peCnt0;
    u32 peCnt1;
    peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    do {
        peCnt1 = peCnt0;
        __GXAbortWait(32);
        peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    } while (peCnt0 != peCnt1);
}

void fn_80033EB0(void);

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))
#define GET_REG_FIELD(reg, size, shift) (((reg) >> (shift)) & ((1 << (size)) - 1))

void fn_8003401C(u16 token);


void GXSetDrawDone(void);


static inline void GXWaitDrawDone(void) {
    BOOL enabled = OSDisableInterrupts();

    while (lbl_801A6C18 == 0) {
        OSSleepThread(&lbl_801A6C1C);
    }
    OSRestoreInterrupts(enabled);
}

void GXDrawDone(void);

// Hardware register block pointer; accesses must not be cached.
extern volatile u16 *__peReg;

void GXPokeAlphaMode(u32 arg0, u32 arg1);

void GXPokeAlphaRead(u32 mode);

// Hardware register pointer; accesses must not be cached.

void GXPokeAlphaUpdate(u8 value);

typedef enum _GXBlendMode {
    GX_BM_NONE,
    GX_BM_BLEND,
    GX_BM_LOGIC,
    GX_BM_SUBTRACT,
    GX_MAX_BLENDMODE,
} GXBlendMode;

typedef enum _GXBlendFactor {
    GX_BL_ZERO,
    GX_BL_ONE,
    GX_BL_SRC_COLOR,
    GX_BL_DST_COLOR = 2,
    GX_BL_INV_SRC_COLOR,
    GX_BL_INV_DST_COLOR = 3,
    GX_BL_SRC_ALPHA,
    GX_BL_INV_SRC_ALPHA,
    GX_BL_DST_ALPHA,
    GX_BL_INV_DST_ALPHA,
} GXBlendFactor;

typedef enum _GXLogicOp {
    GX_LO_CLEAR,
    GX_LO_AND,
    GX_LO_REV_AND,
    GX_LO_COPY,
    GX_LO_INV_AND,
    GX_LO_NOOP,
    GX_LO_XOR,
    GX_LO_OR,
    GX_LO_NOR,
    GX_LO_EQUIV,
    GX_LO_INV,
    GX_LO_REV_OR,
    GX_LO_INV_COPY,
    GX_LO_INV_OR,
    GX_LO_NAND,
    GX_LO_SET,
} GXLogicOp;

void GXPokeBlendMode(GXBlendMode mode, GXBlendFactor srcFactor, GXBlendFactor destFactor,
                 GXLogicOp op);

// The PE register is memory-mapped hardware and must not be cached.

void GXPokeColorUpdate(u8 value);

void GXPokeDstAlpha(GXBool enable, u8 alpha);

// The PE register is memory-mapped hardware and must not be cached.

void GXPokeDither(u8 value);

// The PE register is memory-mapped hardware and must not be cached.

void GXPokeZMode(u32 arg0, u32 arg1, u32 arg2);

struct fn_8003432C_Arg2 {
    u32 unk_0;
};

u32 fn_8003432C(u16 arg0, u16 arg1, struct fn_8003432C_Arg2 *arg2);

struct GXPeekZ_Arg2 {
    u32 unk_0;
};

u32 GXPeekZ(u16 arg0, u16 arg1, struct GXPeekZ_Arg2 *arg2);


GXDrawSyncCallback fn_80034378(GXDrawSyncCallback callback);

// The PE register is memory-mapped hardware and must not be cached.

void GXTokenInterruptHandler(s16 interrupt, OSContext *context) {
    u16 current;
    OSContext exceptionContext;

    current = __peReg[7];
    if (lbl_801A6C10 != 0) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        lbl_801A6C10(current);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    {
        u32 reg = __peReg[5];
        reg = __rlwimi(reg, 1, 2, 29, 29);
        __peReg[5] = (u16)reg;
    }
}


GXDrawDoneCallback fn_80034444(GXDrawDoneCallback callback);

// The PE register is memory-mapped hardware and must not be cached.

void GXFinishInterruptHandler(s16 interrupt, OSContext *context);

// PE register block is memory-mapped hardware and must be accessed volatile.

void __GXPEInit(void);

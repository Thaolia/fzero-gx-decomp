/* PAL (GFZP01) regional piece of dol/ar/ar.c: the USA source of ARGetDMAStatus, ARStartDMA, ARAlloc, ARFree, ARInit, __ARHandler; the other functions of the USA unit sit in another PAL range or are PAL-specific. USA does not build this file. */
#include <types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/types.h>
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include "types.h"
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/ar.h>
#include <dolphin/base/PPCArch.h>

#ifdef __MWERKS__
vu16 __DSPRegs[32] : FZGX_ADDR___DSPRegs;
#else
extern vu16 __DSPRegs[32];
#endif

u32 ARGetDMAStatus(void) {
    u32 v0;
    u32 t0;
    t0 = OSDisableInterrupts();
    v0 = (HW_REG_LITERAL(u16, __DSPRegs, 5) & 0x200);
    OSRestoreInterrupts(t0);
    return v0;
}

void ARStartDMA(u32 type, uptr mainmem_addr, u32 aram_addr, u32 length) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    __DSPRegs[16] = (u16)(__DSPRegs[16] & ~0x3ff) | (u16)(mainmem_addr >> 16);
    __DSPRegs[17] = (u16)(__DSPRegs[17] & ~0xffe0) | (u16)(mainmem_addr & 0xffff);
    __DSPRegs[18] = (u16)(__DSPRegs[18] & ~0x3ff) | (u16)(aram_addr >> 16);
    __DSPRegs[19] = (u16)(__DSPRegs[19] & ~0xffe0) | (u16)(aram_addr & 0xffff);
    __DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x8000) | (type << 15));
    __DSPRegs[20] = (u16)(__DSPRegs[20] & ~0x3ff) | (u16)(length >> 16);
    __DSPRegs[21] = (u16)(__DSPRegs[21] & ~0xffe0) | (u16)(length & 0xffff);
    OSRestoreInterrupts(enabled);
}

extern u32 lbl_801A69F0;
extern u32 *lbl_801A69F8;
extern u32 lbl_801A69F4;

u32 ARAlloc(u32 value) {
    register u32 previous;
    u32 state;

    state = OSDisableInterrupts();
    previous = lbl_801A69F0;
    lbl_801A69F0 += value;
    *lbl_801A69F8 = value;
    lbl_801A69F8 = (u32 *)((u8 *)lbl_801A69F8 + 4);
    lbl_801A69F4 = lbl_801A69F4 - 1;
    OSRestoreInterrupts(state);
    return previous;
}

u32 ARFree(u32 *arg0) {
    u32 state = OSDisableInterrupts();
    lbl_801A69F8 = (u32 *)((u8 *)lbl_801A69F8 - 4);
    if (arg0 != 0) {
        *arg0 = *lbl_801A69F8;
    }
    {
        u32 value = *lbl_801A69F8;
        lbl_801A69F0 = lbl_801A69F0 - value;
        lbl_801A69F4 = lbl_801A69F4 + 1;
    }
    OSRestoreInterrupts(state);
    return lbl_801A69F0;
}

typedef void (*ARCallback)(void);

void OSRegisterVersion(const char *id);

__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);

extern const char *lbl_801A64D8;

extern ARCallback lbl_801A69E0;

// Hardware or OS state can change asynchronously.
extern volatile BOOL lbl_801A69FC; // fzgx-allow: S2 SDK asynchronous state

void __ARHandler(__OSInterrupt interrupt, OSContext *context);

void __ARChecksize(void);

u32 ARInit(u32 *stack_index_addr, u32 num_entries) {
    BOOL old;
    u16 refresh;
    if (lbl_801A69FC == 1) {
        return 0x4000;
    }
    OSRegisterVersion(lbl_801A64D8);
    old = OSDisableInterrupts();
    lbl_801A69E0 = 0;
    __OSSetInterruptHandler(6, __ARHandler);
    __OSUnmaskInterrupts((0x80000000u >> (6)));
    lbl_801A69F0 = 0x4000;
    lbl_801A69F4 = num_entries;
    lbl_801A69F8 = stack_index_addr;
    refresh = (u16)(__DSPRegs[13] & 0x000000ff);
    __DSPRegs[13] = (u16)((__DSPRegs[13] & ~0x000000ff) | (refresh & 0x000000ff));
    __ARChecksize();
    lbl_801A69FC = 1;
    OSRestoreInterrupts(old);
    return lbl_801A69F0;
}

void __ARHandler(__OSInterrupt interrupt, OSContext *context) {
    OSContext exceptionContext;
    u16 tmp;
    tmp = __DSPRegs[5];
    tmp = (u16)((tmp & ~0x00000088) | 0x20);
    __DSPRegs[5] = tmp;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (lbl_801A69E0) {
        (*lbl_801A69E0)();
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

void *memset(void *dest, int value, size_t n);


extern u32 lbl_801A69E4;

extern u32 lbl_801A69E8;

extern u32 lbl_801A69EC;

static inline void __ARClearInterrupt(void) {
    u16 tmp;
    tmp = __DSPRegs[5];
    tmp = (u16)((tmp & ~(0x00000080 | 0x00000008)) | 0x00000020);
    __DSPRegs[5] = tmp;
}

static inline void __ARWaitForDMA(void) {
    while (__DSPRegs[5] & 0x0200) {
    }
}

static inline void __ARWriteDMA(uptr mmem_addr, u32 aram_addr, u32 length) {
    __DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x03ff) | (u16)(mmem_addr >> 16));
    __DSPRegs[16 + 1] = (u16)((__DSPRegs[16 + 1] & ~0xffe0) | (u16)(mmem_addr & 0xffff));
    __DSPRegs[18] = (u16)((__DSPRegs[18] & ~0x03ff) | (u16)(aram_addr >> 16));
    __DSPRegs[18 + 1] = (u16)((__DSPRegs[18 + 1] & ~0xffe0) | (u16)(aram_addr & 0xffff));
    __DSPRegs[20] = (u16)(__DSPRegs[20] & ~0x8000);
    __DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x03ff) | (u16)(length >> 16));
    __DSPRegs[20 + 1] = (u16)((__DSPRegs[20 + 1] & ~0xffe0) | (u16)(length & 0xffff));
    __ARWaitForDMA();
    __ARClearInterrupt();
}

static inline void __ARReadDMA(uptr mmem_addr, u32 aram_addr, u32 length) {
    __DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x03ff) | (u16)(mmem_addr >> 16));
    __DSPRegs[16 + 1] = (u16)((__DSPRegs[16 + 1] & ~0xffe0) | (u16)(mmem_addr & 0xffff));
    __DSPRegs[18] = (u16)((__DSPRegs[18] & ~0x03ff) | (u16)(aram_addr >> 16));
    __DSPRegs[18 + 1] = (u16)((__DSPRegs[18 + 1] & ~0xffe0) | (u16)(aram_addr & 0xffff));
    __DSPRegs[20] = (u16)(__DSPRegs[20] | 0x8000);
    __DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x03ff) | (u16)(length >> 16));
    __DSPRegs[20 + 1] = (u16)((__DSPRegs[20 + 1] & ~0xffe0) | (u16)(length & 0xffff));
    __ARWaitForDMA();
    __ARClearInterrupt();
}

void __ARChecksize(void);

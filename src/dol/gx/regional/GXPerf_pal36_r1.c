/* PAL (GFZP01) sub-range fragment of dol/gx/GXPerf.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"
#include <types.h>
#include <dolphin/types.h>

void GXSetGPMetric(GXPerf0 perf0, GXPerf1 perf1);

// The CP registers are memory-mapped hardware and must not be cached.
extern volatile u16 *__cpReg;

void GXSetGPMetric(GXPerf0 perf0, GXPerf1 perf1);

#pragma scheduling off

/* GXReadGPMetric: reads the four CP performance counters. */

/* volatile: each hardware counter read must reach the CP registers. */
#define GX_GET_CP_REG(reg) (*(volatile u16 *)((u8 *)__cpReg + (reg) * 2))

static inline u32 __GXReadCPCounterU32(u32 regAddrL, u32 regAddrH) {
    u32 ctrH0;
    u32 ctrH1;
    u32 ctrL;

    ctrH0 = GX_GET_CP_REG(regAddrH);
    do {
        ctrH1 = ctrH0;
        ctrL = GX_GET_CP_REG(regAddrL);
        ctrH0 = GX_GET_CP_REG(regAddrH);
    } while (ctrH0 != ctrH1);
    return (ctrH0 << 16) | ctrL;
}

void fn_80039954(u32 *cnt0, u32 *cnt1);

#pragma scheduling reset
void GXClearGPMetric(void) {
    __cpReg[2] = 4;
}

u32 fn_80039B0C(void) {
    u32 loc_C;
    u32 loc_8;
    /* frame */
    fn_80039954(&loc_C, &loc_8);
    return loc_8;
}

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

void fn_80039B38(void) {
    GX_WRITE_RAS_REG(0x2402c022);
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0x1006);
    GX_WRITE_U32(0x31000);
    gx->bpSentNot = 1;
}

#pragma scheduling off

void GXReadXfRasMetric(u32 *xf_wait_in, u32 *xf_wait_out, u32 *ras_busy, u32 *clocks) {
    *ras_busy = __GXReadCPCounterU32(32, 33);
    *clocks = __GXReadCPCounterU32(34, 35);
    *xf_wait_in = __GXReadCPCounterU32(36, 37);
    *xf_wait_out = __GXReadCPCounterU32(38, 39);
}

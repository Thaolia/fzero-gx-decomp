/* PAL (GFZP01) sub-range fragment of dol/gx/GXFifo.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#include <types.h>
#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/gx/GXPriv.h>
#include "dolphin/gx_platform.h"

extern vu16 *__cpReg;
extern vu32 *__piReg;

/* FIFO pointers go to the CP / PI registers as GX addresses; the readers map them back with FZGX_GX_CPU_POINTER. Retail masks the
   cached pointer; outside MWCC the port's address map does (the low 30 bits of an LP64 pointer are no GX address). */
#ifdef __MWERKS__
#define FIFO_ADDR(p) ((uptr)(p) & 0x3FFFFFFF)
#define FIFO_WRPTR(p) ((sptr)(p) & 0x3FFFFFE0 & 0xFBFFFFFF)
#define FIFO_LO16(p) ((u16)(uptr)(p))
#define FIFO_PTR32(p) ((u32)(p))
#else
#define FIFO_ADDR(p) FZGX_GX_ADDRESS(p)
#define FIFO_WRPTR(p) (FZGX_GX_ADDRESS(p) & 0x3FFFFFE0 & 0xFBFFFFFF)
#define FIFO_LO16(p) ((u16)FZGX_GX_ADDRESS(p))
#define FIFO_PTR32(p) FZGX_GX_ADDRESS(p)
#endif

extern GXFifoObj *lbl_801A6BF0; /* current CPU FIFO */
extern GXFifoObj *lbl_801A6BF4; /* current GP FIFO */
extern OSThread *lbl_801A6BF8;  /* thread suspended on FIFO overflow */
extern GXBool lbl_801A6BFC;     /* CPU and GP share one FIFO */
extern u32 lbl_801A6C00;
extern GXBreakPtCallback lbl_801A6C04;
extern u32 lbl_801A6C08;

s32 OSResumeThread(OSThread *thread);
s32 OSSuspendThread(OSThread *thread);
void PPCSync(void);
void GXFlush(void);
void __GXFifoReadEnable(void);
void __GXFifoReadDisable(void);
void __GXFifoLink(u8 en);
void __GXWriteFifoIntEnable(u8 hiWatermarkEn, u8 loWatermarkEn);
void __GXWriteFifoIntReset(u8 hiWatermarkClr, u8 loWatermarkClr);
void GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr);
void fn_80031D60(GXFifoObj *fifo, u32 hiWatermark, u32 loWatermark);
void __GXSaveCPUFifoAux(GXFifoObj *fifo);
OSThread *fn_800102AC(void);
void *__OSSetInterruptHandler(s16 interrupt, void (*handler)(s16, OSContext *));

__declspec(section ".fzgxpool")
static inline void GXOverflowHandler(void) {
    lbl_801A6C08 += 1;
    __GXWriteFifoIntEnable(0, 1);
    __GXWriteFifoIntReset(1, 0);
    lbl_801A6C00 = 1;
    OSSuspendThread(lbl_801A6BF8);
}

__declspec(section ".fzgxpool")
static inline void GXUnderflowHandler(void) {
    OSResumeThread(lbl_801A6BF8);
    lbl_801A6C00 = 0;
    __GXWriteFifoIntReset(1, 1);
    __GXWriteFifoIntEnable(1, 0);
}

__declspec(section ".fzgxpool")
static inline void GXBreakPointHandler(OSContext *context) {
    OSContext bpContext;

    gx->cpEnable = __rlwimi(gx->cpEnable, 0, 5, 26, 26);
    __cpReg[1] = gx->cpEnable;
    if (lbl_801A6C04) {
        OSClearContext(&bpContext);
        OSSetCurrentContext(&bpContext);
        lbl_801A6C04();
        OSClearContext(&bpContext);
        OSSetCurrentContext(context);
    }
}

void GXCPInterruptHandler(s16 interrupt, OSContext *context) {
    gx->cpStatus = __cpReg[0];
    if ((gx->cpEnable >> 3 & 1) && (gx->cpStatus >> 1 & 1)) {
        GXUnderflowHandler();
    }
    if ((gx->cpEnable >> 2 & 1) && (gx->cpStatus >> 0 & 1)) {
        GXOverflowHandler();
    }
    if ((gx->cpEnable >> 5 & 1) && (gx->cpStatus >> 4 & 1)) {
        GXBreakPointHandler(context);
    }
}

__declspec(section ".fzgxpool")
void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size) {
    fifo->base = base;
    fifo->end = (void *)((uptr)base + size - 4);
    fifo->size = size;
    fifo->rw_dst = 0;
    fn_80031D60(fifo, size - 0x4000, (size >> 1) & ~0x1F);
    GXInitFifoPtrs(fifo, base, base);
}

__declspec(section ".fzgxpool")
void GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr) {
    BOOL enabled = OSDisableInterrupts();

    fifo->read_ptr = readPtr;
    fifo->write_ptr = writePtr;
    fifo->rw_dst = (u8 *)writePtr - (u8 *)readPtr;
    if (fifo->rw_dst < 0) {
        fifo->rw_dst += fifo->size;
    }
    OSRestoreInterrupts(enabled);
}

__declspec(section ".fzgxpool")
void fn_80031D60(GXFifoObj *fifo, u32 hiWatermark, u32 loWatermark) {
    fifo->high_wtrmark = hiWatermark;
    fifo->low_wtrmark = loWatermark;
}

__declspec(section ".fzgxpool")
void GXSetCPUFifo(GXFifoObj *fifo) {
    BOOL enabled = OSDisableInterrupts();

    lbl_801A6BF0 = fifo;
    if (fifo == lbl_801A6BF4) {
        __piReg[3] = FIFO_ADDR(fifo->base);
        __piReg[4] = FIFO_ADDR(fifo->end);
        {
            u32 reg = 0;
            reg = __rlwimi(reg, FIFO_PTR32(fifo->write_ptr), 0, 6, 26);
            reg = __rlwimi(reg, 0, 26, 5, 5);
            __piReg[5] = reg;
        }
        lbl_801A6BFC = 1;
        __GXWriteFifoIntReset(1, 1);
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        if (lbl_801A6BFC) {
            __GXFifoLink(0);
            lbl_801A6BFC = 0;
        }
        __GXWriteFifoIntEnable(0, 0);
        __piReg[3] = FIFO_ADDR(fifo->base);
        __piReg[4] = FIFO_ADDR(fifo->end);
        {
            u32 reg = 0;
            reg = __rlwimi(reg, FIFO_PTR32(fifo->write_ptr), 0, 6, 26);
            reg = __rlwimi(reg, 0, 26, 5, 5);
            __piReg[5] = reg;
        }
    }
    PPCSync();
    OSRestoreInterrupts(enabled);
}

__declspec(section ".fzgxpool")
void GXSetGPFifo(GXFifoObj *fifo) {
    int interrupts = OSDisableInterrupts();
    u32 reg;

    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(0, 0);
    lbl_801A6BF4 = fifo;
    __cpReg[16] = FIFO_LO16(fifo->base);
    __cpReg[18] = FIFO_LO16(fifo->end);
    __cpReg[24] = (u16)(uptr)fifo->rw_dst;
    __cpReg[26] = FIFO_LO16(fifo->write_ptr);
    __cpReg[28] = FIFO_LO16(fifo->read_ptr);
    __cpReg[20] = (u16)fifo->high_wtrmark;
    __cpReg[22] = (u16)fifo->low_wtrmark;
    __cpReg[17] = FIFO_ADDR(fifo->base) >> 16;
    __cpReg[19] = FIFO_ADDR(fifo->end) >> 16;
    __cpReg[25] = fifo->rw_dst >> 16;
    __cpReg[27] = FIFO_ADDR(fifo->write_ptr) >> 16;
    __cpReg[29] = FIFO_ADDR(fifo->read_ptr) >> 16;
    __cpReg[21] = fifo->high_wtrmark >> 16;
    __cpReg[23] = fifo->low_wtrmark >> 16;
    PPCSync();
    if (lbl_801A6BF0 == lbl_801A6BF4) {
        lbl_801A6BFC = 1;
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        lbl_801A6BFC = 0;
        __GXWriteFifoIntEnable(0, 0);
        __GXFifoLink(0);
    }
    reg = gx->cpEnable;
    __GXWriteFifoIntReset(1, 1);
    __GXFifoReadEnable();
    OSRestoreInterrupts(interrupts);
}

__declspec(section ".fzgxpool")
void fn_80031FF4(GXFifoObj *fifo) {
    __GXSaveCPUFifoAux(fifo);
}

__declspec(section ".fzgxpool")
void __GXSaveCPUFifoAux(GXFifoObj *fifo) {
    int interrupts = OSDisableInterrupts();

    GXFlush();
    fifo->base = FZGX_GX_CPU_POINTER(__piReg[3]);
    fifo->end = FZGX_GX_CPU_POINTER(__piReg[4]);
    fifo->write_ptr = FZGX_GX_CPU_POINTER(__piReg[5] & ~0x4000000);
    if (lbl_801A6BFC != 0) {
        do {
            uptr temp = __cpReg[29] << 16;
            temp |= __cpReg[28];
            fifo->read_ptr = FZGX_GX_CPU_POINTER(temp);
        } while (0);
        do {
            u32 temp = __cpReg[25] << 16;
            temp |= __cpReg[24];
            fifo->rw_dst = temp;
        } while (0);
    } else {
        fifo->rw_dst = (uptr)fifo->write_ptr - (uptr)fifo->read_ptr;
        if (fifo->rw_dst < 0) {
            fifo->rw_dst += fifo->size;
        }
    }
    OSRestoreInterrupts(interrupts);
}

__declspec(section ".fzgxpool")
void GXGetGPStatus(GXBool *overhi, GXBool *underlow, GXBool *readIdle, GXBool *cmdIdle,
                   GXBool *brkpt) {
    gx->cpStatus = __cpReg[0];
    *overhi = gx->cpStatus & 1;
    *underlow = (gx->cpStatus >> 1) & 1;
    *readIdle = (gx->cpStatus >> 2) & 1;
    *cmdIdle = (gx->cpStatus >> 3) & 1;
    *brkpt = (gx->cpStatus >> 4) & 1;
}

__declspec(section ".fzgxpool")
void GXGetFifoPtrs(GXFifoObj *fifo, void **readPtr, void **writePtr) {
    if (fifo == lbl_801A6BF0) {
        fifo->write_ptr = FZGX_GX_CPU_POINTER((__piReg[5] & 0xFBFFFFFF));
    }
    if (fifo == lbl_801A6BF4) {
        do {
            u32 temp = __cpReg[29] << 16;
            temp |= __cpReg[28];
            fifo->read_ptr = FZGX_GX_CPU_POINTER(temp);
        } while (0);
        do {
            u32 temp = __cpReg[25] << 16;
            temp |= __cpReg[24];
            fifo->rw_dst = temp;
        } while (0);
    } else {
        fifo->rw_dst = (u8 *)fifo->write_ptr - (u8 *)fifo->read_ptr;
        if (fifo->rw_dst < 0) {
            fifo->rw_dst += fifo->size;
        }
    }
    *readPtr = fifo->read_ptr;
    *writePtr = fifo->write_ptr;
}

__declspec(section ".fzgxpool")
GXBreakPtCallback fn_800321D8(GXBreakPtCallback callback) {
    GXBreakPtCallback old = lbl_801A6C04;
    BOOL enabled = OSDisableInterrupts();

    lbl_801A6C04 = callback;
    OSRestoreInterrupts(enabled);
    return old;
}

__declspec(section ".fzgxpool")
void __GXFifoInit(void) {
    __OSSetInterruptHandler(17, GXCPInterruptHandler);
    __OSUnmaskInterrupts(0x4000);
    lbl_801A6BF8 = fn_800102AC();
    lbl_801A6C00 = 0;
    lbl_801A6BF0 = 0;
    lbl_801A6BF4 = 0;
}

__declspec(section ".fzgxpool")
void __GXFifoReadEnable(void) {
    gx->cpEnable = (gx->cpEnable & ~1) | 1;
    __cpReg[1] = gx->cpEnable;
}

__declspec(section ".fzgxpool")
void __GXFifoReadDisable(void) {
    gx->cpEnable = gx->cpEnable & ~1;
    __cpReg[1] = gx->cpEnable;
}

__declspec(section ".fzgxpool")
void __GXFifoLink(u8 en) {
    gx->cpEnable = (gx->cpEnable & ~(1 << 4)) | ((en ? 1 : 0) << 4);
    __cpReg[1] = gx->cpEnable;
}

__declspec(section ".fzgxpool")
void __GXWriteFifoIntEnable(u8 hiWatermarkEn, u8 loWatermarkEn) {
    gx->cpEnable = (gx->cpEnable & ~4) | (hiWatermarkEn << 2);
    gx->cpEnable = (gx->cpEnable & ~8) | (loWatermarkEn << 3);
    __cpReg[1] = gx->cpEnable;
}

__declspec(section ".fzgxpool")
void __GXWriteFifoIntReset(u8 hiWatermarkClr, u8 loWatermarkClr) {
    gx->cpClr = (gx->cpClr & ~1) | hiWatermarkClr;
    gx->cpClr = (gx->cpClr & ~2) | (loWatermarkClr << 1);
    __cpReg[2] = gx->cpClr;
}

__declspec(section ".fzgxpool")
GXFifoObj *fn_80032360(void) {
    return lbl_801A6BF0;
}

__declspec(section ".fzgxpool")
GXFifoObj *fn_80032368(void) {
    return lbl_801A6BF4;
}

/* PAL (GFZP01) sub-range fragment of dol/gx/GXFifo.c: the USA source without the functions PAL compiles differently or that need a device (GXCPInterruptHandler, GXInitFifoBase, GXInitFifoPtrs, fn_80031D60, GXSetCPUFifo, __GXFifoReadEnable, __GXFifoReadDisable, __GXFifoLink, __GXWriteFifoIntEnable, __GXWriteFifoIntReset, fn_80032360, fn_80032368). USA does not build this file. */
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

static inline void GXOverflowHandler(void) {
    lbl_801A6C08 += 1;
    __GXWriteFifoIntEnable(0, 1);
    __GXWriteFifoIntReset(1, 0);
    lbl_801A6C00 = 1;
    OSSuspendThread(lbl_801A6BF8);
}

static inline void GXUnderflowHandler(void) {
    OSResumeThread(lbl_801A6BF8);
    lbl_801A6C00 = 0;
    __GXWriteFifoIntReset(1, 1);
    __GXWriteFifoIntEnable(1, 0);
}

static inline void GXBreakPointHandler(OSContext *context) {
    OSContext bpContext;

    gx->cpEnable = (gx->cpEnable & ~(1 << 5)) | (0 << 5);
    __cpReg[1] = gx->cpEnable;
    if (lbl_801A6C04) {
        OSClearContext(&bpContext);
        OSSetCurrentContext(&bpContext);
        lbl_801A6C04();
        OSClearContext(&bpContext);
        OSSetCurrentContext(context);
    }
}

void GXCPInterruptHandler(s16 interrupt, OSContext *context);

void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size);

void GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr);

void fn_80031D60(GXFifoObj *fifo, u32 hiWatermark, u32 loWatermark);

void GXSetCPUFifo(GXFifoObj *fifo);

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

void fn_80031FF4(GXFifoObj *fifo) {
    __GXSaveCPUFifoAux(fifo);
}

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

void GXGetGPStatus(GXBool *overhi, GXBool *underlow, GXBool *readIdle, GXBool *cmdIdle,
                   GXBool *brkpt) {
    gx->cpStatus = __cpReg[0];
    *overhi = gx->cpStatus & 1;
    *underlow = (gx->cpStatus >> 1) & 1;
    *readIdle = (gx->cpStatus >> 2) & 1;
    *cmdIdle = (gx->cpStatus >> 3) & 1;
    *brkpt = (gx->cpStatus >> 4) & 1;
}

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

GXBreakPtCallback fn_800321D8(GXBreakPtCallback callback) {
    GXBreakPtCallback old = lbl_801A6C04;
    BOOL enabled = OSDisableInterrupts();

    lbl_801A6C04 = callback;
    OSRestoreInterrupts(enabled);
    return old;
}

void __GXFifoInit(void) {
    __OSSetInterruptHandler(17, GXCPInterruptHandler);
    __OSUnmaskInterrupts(0x4000);
    lbl_801A6BF8 = fn_800102AC();
    lbl_801A6C00 = 0;
    lbl_801A6BF0 = 0;
    lbl_801A6BF4 = 0;
}

void __GXFifoReadEnable(void);

void __GXFifoReadDisable(void);

void __GXFifoLink(u8 en);

void __GXWriteFifoIntEnable(u8 hiWatermarkEn, u8 loWatermarkEn);

void __GXWriteFifoIntReset(u8 hiWatermarkClr, u8 loWatermarkClr);

GXFifoObj *fn_80032360(void);

GXFifoObj *fn_80032368(void);

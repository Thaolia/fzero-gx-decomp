/* PAL (GFZP01) sub-range fragment of dol/gx/GXFifo.c: the USA source without the functions PAL compiles differently or that need a device (GXCPInterruptHandler, GXSetCPUFifo, GXSetGPFifo, fn_80031FF4, __GXSaveCPUFifoAux, GXGetGPStatus, GXGetFifoPtrs, fn_800321D8, __GXFifoInit, __GXFifoReadEnable, __GXFifoReadDisable, __GXFifoLink, __GXWriteFifoIntEnable, __GXWriteFifoIntReset, fn_80032360, fn_80032368). USA does not build this file. */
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

void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size) {
    fifo->base = base;
    fifo->end = (void *)((uptr)base + size - 4);
    fifo->size = size;
    fifo->rw_dst = 0;
    fn_80031D60(fifo, size - 0x4000, (size >> 1) & ~0x1F);
    GXInitFifoPtrs(fifo, base, base);
}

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

void fn_80031D60(GXFifoObj *fifo, u32 hiWatermark, u32 loWatermark) {
    fifo->high_wtrmark = hiWatermark;
    fifo->low_wtrmark = loWatermark;
}

void GXSetCPUFifo(GXFifoObj *fifo);

void GXSetGPFifo(GXFifoObj *fifo);

void fn_80031FF4(GXFifoObj *fifo);

void __GXSaveCPUFifoAux(GXFifoObj *fifo);

void GXGetGPStatus(GXBool *overhi, GXBool *underlow, GXBool *readIdle, GXBool *cmdIdle,
                   GXBool *brkpt);

void GXGetFifoPtrs(GXFifoObj *fifo, void **readPtr, void **writePtr);

GXBreakPtCallback fn_800321D8(GXBreakPtCallback callback);

void __GXFifoInit(void);

void __GXFifoReadEnable(void);

void __GXFifoReadDisable(void);

void __GXFifoLink(u8 en);

void __GXWriteFifoIntEnable(u8 hiWatermarkEn, u8 loWatermarkEn);

void __GXWriteFifoIntReset(u8 hiWatermarkClr, u8 loWatermarkClr);

GXFifoObj *fn_80032360(void);

GXFifoObj *fn_80032368(void);

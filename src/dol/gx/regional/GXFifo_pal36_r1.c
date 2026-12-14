/* PAL (GFZP01) sub-range fragment of dol/gx/GXFifo.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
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

void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size);

void GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr);

void fn_80031D60(GXFifoObj *fifo, u32 hiWatermark, u32 loWatermark);

void GXSetCPUFifo(GXFifoObj *fifo);

void GXSetGPFifo(GXFifoObj *fifo);

void fn_80031FF4(GXFifoObj *fifo);

void __GXSaveCPUFifoAux(GXFifoObj *fifo);

void GXGetGPStatus(GXBool *overhi, GXBool *underlow, GXBool *readIdle, GXBool *cmdIdle,
                   GXBool *brkpt);

void GXGetFifoPtrs(GXFifoObj *fifo, void **readPtr, void **writePtr);

GXBreakPtCallback fn_800321D8(GXBreakPtCallback callback);

void __GXFifoInit(void);

void __GXFifoReadEnable(void) {
    gx->cpEnable = __rlwimi(gx->cpEnable, 1, 0, 31, 31);
    __cpReg[1] = gx->cpEnable;
}

void __GXFifoReadDisable(void) {
    gx->cpEnable = __rlwimi(gx->cpEnable, 0, 0, 31, 31);
    __cpReg[1] = gx->cpEnable;
}

void __GXFifoLink(u8 en) {
    gx->cpEnable = __rlwimi(gx->cpEnable, (en ? 1 : 0), 4, 27, 27);
    __cpReg[1] = gx->cpEnable;
}

void __GXWriteFifoIntEnable(u8 hiWatermarkEn, u8 loWatermarkEn) {
    gx->cpEnable = __rlwimi(gx->cpEnable, hiWatermarkEn, 2, 29, 29);
    gx->cpEnable = __rlwimi(gx->cpEnable, loWatermarkEn, 3, 28, 28);
    __cpReg[1] = gx->cpEnable;
}

void __GXWriteFifoIntReset(u8 hiWatermarkClr, u8 loWatermarkClr) {
    gx->cpClr = __rlwimi(gx->cpClr, hiWatermarkClr, 0, 31, 31);
    gx->cpClr = __rlwimi(gx->cpClr, loWatermarkClr, 1, 30, 30);
    __cpReg[2] = gx->cpClr;
}

GXFifoObj *fn_80032360(void);

GXFifoObj *fn_80032368(void);

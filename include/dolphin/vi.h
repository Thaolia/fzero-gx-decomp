#ifndef DOLPHIN_VI_H
#define DOLPHIN_VI_H

#include "types.h"

struct _GXRenderModeObj;

typedef void (*VIRetraceCallback)(u32 retraceCount);

void VIInit(void);
void VIConfigure(const struct _GXRenderModeObj *rm);
void VIFlush(void);
void VIWaitForRetrace(void);
void VISetNextFrameBuffer(void *fb);
void VISetBlack(BOOL black);
u32 VIGetTvFormat(void);
u32 VIGetNextField(void);
u32 VIGetDTVStatus(void);
u32 VIGetCurrentLine(void);

#endif

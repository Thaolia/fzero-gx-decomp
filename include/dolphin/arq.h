#ifndef DOLPHIN_ARQ_H
#define DOLPHIN_ARQ_H

/* ARAM DMA request queue (ARQ), Dolphin SDK names. */

#include "types.h"
#include "layout_check.h"

/* The argument is the address of the completed ARQRequest. */
typedef void (*ARQCallback)(uptr pointerToARQRequest);

/* source/dest hold a main-memory address on one side and an ARAM offset on the other,
 * depending on type (0: main memory to ARAM, 1: ARAM to main memory). */
typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    uptr source;
    uptr dest;
    u32 length;
    ARQCallback callback;
} ARQRequest;

CHECK_OFFSET(ARQRequest, owner, 0x4);
CHECK_OFFSET(ARQRequest, source, 0x10);
CHECK_OFFSET(ARQRequest, dest, 0x14);
CHECK_OFFSET(ARQRequest, length, 0x18);
CHECK_OFFSET(ARQRequest, callback, 0x1C);
CHECK_SIZE(ARQRequest, 0x20);

#define ARQ_TYPE_MRAM_TO_ARAM 0
#define ARQ_TYPE_ARAM_TO_MRAM 1
#define ARQ_PRIORITY_LOW 0
#define ARQ_PRIORITY_HIGH 1

void ARQInit(void);
void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, uptr source,
                    uptr dest, u32 length, ARQCallback callback);

/* Retail symbols of ARQSetChunkSize/ARQGetChunkSize. */
u32 fn_800206FC(u32 size);
u32 fn_8002071C(void);
#define ARQSetChunkSize fn_800206FC
#define ARQGetChunkSize fn_8002071C

#endif

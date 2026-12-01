#ifndef DOL_OS_THREAD_STATICS_H
#define DOL_OS_THREAD_STATICS_H

#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSThread.h>

/* OSThread.c's file-scope run queues (one per priority), threads and idle context: one block
 * that code reaches only through RunQueue's base (__OSThreadInit, SelectThread). The member
 * names are the SDK's. */
struct SDK_OSThread____bss_0 {
    OSThreadQueue sdk_RunQueue[32];
    OSThread sdk_IdleThread;    /* 0x318 bytes on PowerPC */
    OSThread sdk_DefaultThread; /* 0x318 bytes on PowerPC */
    OSContext sdk_IdleContext;  /* 0x2C8 bytes on PowerPC */
};

extern struct SDK_OSThread____bss_0 RunQueue;

#endif

/* PAL (GFZP01) sub-range fragment of dol/os/OSReset.c: the USA source without the functions PAL compiles differently or that need a device (Reset, __OSDoHotReset, OSResetSystem, OSGetResetCode). USA does not build this file. */
#include "types.h"
#include "dolphin/hw_regs.h"
#include <dolphin/os.h>
#include "dolphin/os/OSReset.h"
#include "dolphin/os/OSRtc.h"
#include "dolphin/os/OSThread.h"
#include "sdk_addresses.h"
#ifndef __MWERKS__
#include <dolphin/base/PPCArch.h>
#include <dolphin/os/OSTime.h>
#include "platform/os_hooks.h"
#endif

typedef struct OSResetQueue {
    OSResetFunctionInfo *first;
    OSResetFunctionInfo *last;
} OSResetQueue;

extern OSResetQueue ResetFunctionQueue;

void OSRegisterResetFunction(OSResetFunctionInfo *func) {
    OSResetFunctionInfo *tmp;
    OSResetFunctionInfo *iter;
    for (iter = ResetFunctionQueue.first; iter && iter->priority <= func->priority;
         iter = iter->next)
        ;
    if (iter == ((void *)0)) {
        tmp = ResetFunctionQueue.last;
        if (tmp == ((void *)0)) {
            ResetFunctionQueue.first = func;
        } else {
            tmp->next = func;
        }
        func->prev = tmp;
        func->next = ((void *)0);
        ResetFunctionQueue.last = func;
        return;
    }
    func->next = iter;
    tmp = iter->prev;
    iter->prev = func;
    func->prev = tmp;
    if (tmp == ((void *)0)) {
        ResetFunctionQueue.first = func;
        return;
    }
    tmp->next = func;
}

/* Dolphin SDK os/OSReset.c: Reset is a CodeWarrior asm function in the original. It sets
 * HID0[ICFI] and syncs, waits on the time base, then writes the reset code to the processor
 * interface reset register and spins; the forward branches pull each stage into the
 * instruction cache before it runs. No compiler frame. */
#ifdef __MWERKS__
static void Reset(s32 resetCode);
#else
extern vu32 __PIRegs[];

/* HID0[ICFI], wait 0x1124 ticks, then the reset code into the processor interface reset register
 * (PI offset 0x24) and spin until the hardware resets. */
static void Reset(s32 resetCode) {
    u32 start;
    fzgx_platform_write_spr(HID0, fzgx_platform_read_spr(HID0) | 0x8);
    fzgx_platform_sync();
    start = OSGetTick();
    while (OSGetTick() - start < 0x1124)
        ;
    __PIRegs[9] = 3;
    __PIRegs[9] = resetCode;
    fzgx_platform_halt();
}
#endif

// The VI reset register is a hardware MMIO halfword.
extern volatile u32 __VIRegs[];
extern void ICFlashInvalidate(void);

void __OSDoHotReset(s32 reset_code);

#define RESET_CACHED(offset) ((void *)OS_LOWMEM(FZGX_ADDR_OS_THREAD_QUEUE - 0xdc + (offset)))

extern BOOL __PADDisableRecalibration(BOOL);
extern OSSram *__OSLockSram(void);
extern int OSEnableScheduler(void);
extern u32 LCDisable(void);
extern u32 OSDisableScheduler(void);
extern BOOL __OSSyncSram(void);
extern void *memset(void *, int, u32);
extern void OSCancelThread(OSThread *);
extern void __OSReboot(u32, u32);
extern void __OSStopAudioSystem(void);
extern void __OSUnlockSram(u32);
#ifdef __MWERKS__
#define RESET_ACTIVE_THREADS (*(OSThread **)RESET_CACHED(0xdc))
#define RESET_THREAD_NEXT(thread) (*(OSThread **)((u8 *)thread + 764))
#define RESET_THREAD_STATE(thread) (*(u16 *)((u8 *)thread + 712))
#else
extern OSThreadQueue __OSActiveThreadQueue;
extern u8 OS_REBOOT_BOOL;
#define RESET_ACTIVE_THREADS (__OSActiveThreadQueue.head)
#define RESET_THREAD_NEXT(thread) ((thread)->linkActive.next)
#define RESET_THREAD_STATE(thread) ((thread)->state)
#endif

static inline BOOL CallResetFunctions(BOOL final) {
    OSResetFunctionInfo *info;
    s32 v2;
    info = ResetFunctionQueue.first;
    v2 = 0;
    while (info != 0 && !v2) {
        v2 |= !info->func(final);
        info = info->next;
    }
    v2 |= !__OSSyncSram();
    if (v2) {
        return FALSE;
    }
    return TRUE;
}

static inline void KillThreads(void) {
    OSThread *v8;
    OSThread *v9;
    v8 = RESET_ACTIVE_THREADS;
    while (v8 != 0) {
        v9 = RESET_THREAD_NEXT(v8);
        switch (RESET_THREAD_STATE(v8)) {
        case 1:
        case 4:
            OSCancelThread(v8);
            break;
        }
        v8 = v9;
    }
}

void OSResetSystem(int arg0, u32 arg1, int arg2);

typedef struct Unk {
    u8 pad[0x24];
    u32 resetCode;
} Unk;

#ifdef __MWERKS__
// Hardware or OS state can change asynchronously.
volatile u8
    DAT_800030e2 : FZGX_ADDR_DAT_800030e2; // fzgx-allow: S2 SDK asynchronous state

// Hardware or OS state can change asynchronously.
volatile Unk
    DAT_cc003000 : FZGX_ADDR_DAT_cc003000; // fzgx-allow: S2 SDK asynchronous state
#else
/* The OS reboot flag (OSReboot.c's OS_REBOOT_BOOL, port-defined) and the processor interface
 * registers (the linker-defined register block). */
#define DAT_800030e2 OS_REBOOT_BOOL
#define DAT_cc003000 (*(volatile Unk *)__PIRegs) // fzgx-allow: S2 memory-mapped register
#endif

u32 OSGetResetCode(void);

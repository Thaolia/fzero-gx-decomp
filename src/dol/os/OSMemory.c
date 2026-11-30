#include <dolphin/os.h>
#include "dolphin/hw_regs.h"
#include <dolphin/os/OSCache.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSReset.h>
#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/os/OSError.h>
#include "sdk_addresses.h"
#include "platform/os_hooks.h"
#include "types.h"

u32 OSGetPhysicalMemSize(void) {
    return *(u32 *)OS_LOWMEM(FZGX_ADDR___OSPhysicalMemSize);
}

u32 OSGetConsoleSimulatedMemSize(void) {
    return *(u32 *)OS_LOWMEM(FZGX_ADDR___OSSimulatedMemSize);
}

#ifdef __MWERKS__
vu16 __MEMRegs[64] : FZGX_ADDR___MEMRegs;
#else
extern vu16 __MEMRegs[64];
#endif

BOOL OnReset(BOOL final) {
    if (final != 0) {
        __MEMRegs[8] = 0xFF;
        __OSMaskInterrupts(0xf0000000);
    }
    return 1;
}

extern OSErrorHandler __OSErrorTable[(16 + 1)];
void __OSUnhandledException(__OSException exception, OSContext *context, u32 dsisr, u32 dar);


void MEMIntrruptHandler(__OSInterrupt interrupt, OSContext *context) {
    u32 addr;
    u32 cause;
    cause = __MEMRegs[0xf];
    addr = (((u32)__MEMRegs[0x12] & 0x3ff) << 16) | __MEMRegs[0x11];
    __MEMRegs[0x10] = 0;
    if (__OSErrorTable[15]) {
        __OSErrorTable[15](15, context, cause, addr);
        return;
    }
    __OSUnhandledException(15, context, cause, addr);
}

/* Dolphin SDK os/OSMemory.c: Config24MB, Config48MB and RealMode are CodeWarrior asm
 * functions in the original. They program the instruction and data BATs (mtspr IBAT/DBAT)
 * and leave real mode with rfi through SRR0/SRR1, with no compiler frame. */
#ifdef __MWERKS__
static asm void Config24MB(void) {
    nofralloc
    li r7, 0x0
    lis r4, 0x0
    addi r4, r4, 0x2
    lis r3, 0x8000
    addi r3, r3, 0x1ff
    lis r6, 0x100
    addi r6, r6, 0x2
    lis r5, 0x8100
    addi r5, r5, 0xff
    isync
    mtspr DBAT0U, r7
    mtspr DBAT0L, r4
    mtspr DBAT0U, r3
    isync
    mtspr IBAT0U, r7
    mtspr IBAT0L, r4
    mtspr IBAT0U, r3
    isync
    mtspr DBAT2U, r7
    mtspr DBAT2L, r6
    mtspr DBAT2U, r5
    isync
    mtspr IBAT2U, r7
    mtspr IBAT2L, r6
    mtspr IBAT2U, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

static asm void Config48MB(void) {
    nofralloc
    li r7, 0x0
    lis r4, 0x0
    addi r4, r4, 0x2
    lis r3, 0x8000
    addi r3, r3, 0x3ff
    lis r6, 0x200
    addi r6, r6, 0x2
    lis r5, 0x8200
    addi r5, r5, 0x1ff
    isync
    mtspr DBAT0U, r7
    mtspr DBAT0L, r4
    mtspr DBAT0U, r3
    isync
    mtspr IBAT0U, r7
    mtspr IBAT0L, r4
    mtspr IBAT0U, r3
    isync
    mtspr DBAT2U, r7
    mtspr DBAT2L, r6
    mtspr DBAT2U, r5
    isync
    mtspr IBAT2U, r7
    mtspr IBAT2L, r6
    mtspr IBAT2U, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

static asm void RealMode(register u32 addr) {
    nofralloc
    clrlwi addr, addr, 2
    mtsrr0 addr
    mfmsr addr
    rlwinm addr, addr, 0, 28, 25
    mtsrr1 addr
    rfi
}
#else
/* Upper BAT: effective base (high halfword), block length and supervisor/user valid bits. Lower
 * BAT: physical base (high halfword) and read/write protection. */
#define BAT_UPPER(base, bits) (((u32)(base) << 16) | (bits))
#define BAT_LOWER(base, bits) (((u32)(base) << 16) | (bits))

/* MEM1 mapped cached by BAT0 and the rest by BAT2, data and instruction alike. */
static void ConfigBATs(u32 bat0u, u32 bat2l, u32 bat2u) {
    fzgx_platform_sync();
    fzgx_platform_write_spr(DBAT0U, 0);
    fzgx_platform_write_spr(DBAT0L, BAT_LOWER(0, 0x2));
    fzgx_platform_write_spr(DBAT0U, bat0u);
    fzgx_platform_sync();
    fzgx_platform_write_spr(IBAT0U, 0);
    fzgx_platform_write_spr(IBAT0L, BAT_LOWER(0, 0x2));
    fzgx_platform_write_spr(IBAT0U, bat0u);
    fzgx_platform_sync();
    fzgx_platform_write_spr(DBAT2U, 0);
    fzgx_platform_write_spr(DBAT2L, bat2l);
    fzgx_platform_write_spr(DBAT2U, bat2u);
    fzgx_platform_sync();
    fzgx_platform_write_spr(IBAT2U, 0);
    fzgx_platform_write_spr(IBAT2L, bat2l);
    fzgx_platform_write_spr(IBAT2U, bat2u);
    fzgx_platform_sync();
    fzgx_platform_write_msr(fzgx_platform_read_msr() | 0x30);
}

static void Config24MB(void) { ConfigBATs(BAT_UPPER(0x8000, 0x1FF), BAT_LOWER(0x0100, 0x2), BAT_UPPER(0x8100, 0xFF)); }

static void Config48MB(void) { ConfigBATs(BAT_UPPER(0x8000, 0x3FF), BAT_LOWER(0x0200, 0x2), BAT_UPPER(0x8200, 0x1FF)); }

/* Retail runs the configuration routine with address translation off (rfi to its physical
 * address); the routine turns translation back on before it returns. */
static void RealMode(uptr addr) { ((void (*)(void))addr)(); }
#endif

__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);

void OSRegisterResetFunction(OSResetFunctionInfo *func);

extern OSResetFunctionInfo ResetFunctionInfo;

void __OSInitMemoryProtection() {
    u32 padding[8];
    u32 simulatedSize;
    BOOL enabled;
    simulatedSize = OSGetConsoleSimulatedMemSize();
    enabled = OSDisableInterrupts();
    __MEMRegs[16] = 0;
    __MEMRegs[8] = 0xFF;
    __OSMaskInterrupts((0x80000000u >> (0)) | (0x80000000u >> (1)) | (0x80000000u >> (2)) |
                       (0x80000000u >> (3)));
    __OSSetInterruptHandler(0, MEMIntrruptHandler);
    __OSSetInterruptHandler(1, MEMIntrruptHandler);
    __OSSetInterruptHandler(2, MEMIntrruptHandler);
    __OSSetInterruptHandler(3, MEMIntrruptHandler);
    __OSSetInterruptHandler(4, MEMIntrruptHandler);
    OSRegisterResetFunction(&ResetFunctionInfo);
    if (OSGetConsoleSimulatedMemSize() < OSGetPhysicalMemSize() &&
        OSGetConsoleSimulatedMemSize() == 0x1800000) {
#ifdef __MWERKS__
        /* the console's MEM1 above the simulated size; a host has no such range */
        DCInvalidateRange((void *)FZGX_ADDR___OSUnmappedMemory, 0x1800000);
#endif
        __MEMRegs[20] = 2;
    }
    if (simulatedSize <= 0x1800000) {
        RealMode((uptr)&Config24MB);
    } else if (simulatedSize <= 0x3000000) {
        RealMode((uptr)&Config48MB);
    }
    __OSUnmaskInterrupts((0x80000000u >> (4)));
    OSRestoreInterrupts(enabled);
}

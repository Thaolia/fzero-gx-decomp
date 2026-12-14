/* PAL (GFZP01) sub-range fragment of dol/os/OSRtc.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#include <dolphin/exi.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSRtc.h>

#define RTC_CMD_READ 0x20000000
#define RTC_CMD_WRITE 0xa0000000
#define RTC_SRAM_ADDR 0x00000100
#define RTC_SRAM_SIZE 64
#define RTC_CHAN 0
#define RTC_DEV 1
#define RTC_FREQ 3

/* retail name of the SRAM control block (.bss) */
SramControlBlock Scb_8015BFC0 __attribute__((aligned(32)));
#define Scb Scb_8015BFC0

BOOL WriteSram(void *buffer, u32 offset, u32 size);

__declspec(section ".fzgxpool")
void WriteSramCallback(s32 chan, OSContext *context) {
    Scb.sync = WriteSram(Scb.sram + Scb.offset, Scb.offset, RTC_SRAM_SIZE - Scb.offset);
    if (Scb.sync) {
        Scb.offset = RTC_SRAM_SIZE;
    }
}

__declspec(section ".fzgxpool")
static inline BOOL ReadSram(void *buffer) {
    BOOL err;
    u32 cmd;

    DCInvalidateRange(buffer, RTC_SRAM_SIZE);
    if (!EXILock(RTC_CHAN, RTC_DEV, 0)) {
        return FALSE;
    }
    if (!EXISelect(RTC_CHAN, RTC_DEV, RTC_FREQ)) {
        EXIUnlock(RTC_CHAN);
        return FALSE;
    }
    cmd = RTC_CMD_READ | RTC_SRAM_ADDR;
    err = FALSE;
    err |= !EXIImm(RTC_CHAN, &cmd, 4, 1, NULL);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIDma(RTC_CHAN, buffer, RTC_SRAM_SIZE, 0, NULL);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIDeselect(RTC_CHAN);
    EXIUnlock(RTC_CHAN);
    return !err;
}

__declspec(section ".fzgxpool")
BOOL WriteSram(void *buffer, u32 offset, u32 size) {
    BOOL err;
    u32 cmd;

    if (!EXILock(RTC_CHAN, RTC_DEV, WriteSramCallback)) {
        return FALSE;
    }
    if (!EXISelect(RTC_CHAN, RTC_DEV, RTC_FREQ)) {
        EXIUnlock(RTC_CHAN);
        return FALSE;
    }
    offset <<= 6;
    cmd = RTC_CMD_WRITE | RTC_SRAM_ADDR + offset;
    err = FALSE;
    err |= !EXIImm(RTC_CHAN, &cmd, 4, 1, NULL);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIImmEx(RTC_CHAN, buffer, (s32)size, 1);
    err |= !EXIDeselect(RTC_CHAN);
    EXIUnlock(RTC_CHAN);
    return !err;
}

extern u32 OSGetGbsMode(void);
extern void OSSetGbsMode(u32 mode);

void __OSInitSram(void) {
    Scb.locked = Scb.enabled = FALSE;
    Scb.sync = ReadSram(Scb.sram);
    Scb.offset = RTC_SRAM_SIZE;
    OSSetGbsMode(OSGetGbsMode());
}

__declspec(section ".fzgxpool")
static inline void *LockSram(u32 offset) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (Scb.locked != FALSE) {
        OSRestoreInterrupts(enabled);
        return NULL;
    }
    Scb.enabled = enabled;
    Scb.locked = TRUE;
    return Scb.sram + offset;
}

__declspec(section ".fzgxpool")
OSSram *__OSLockSram(void) {
    return LockSram(0);
}

__declspec(section ".fzgxpool")
OSSramEx *__OSLockSramEx(void) {
    return LockSram(sizeof(OSSram));
}

__declspec(section ".fzgxpool")
BOOL UnlockSram(BOOL commit, u32 offset) {
    u16 *p;

    if (commit) {
        if (offset == 0) {
            OSSram *sram = (OSSram *)Scb.sram;
            if (2u < (sram->flags & 3)) {
                sram->flags &= ~3;
            }
            sram->checkSum = sram->checkSumInv = 0;
            for (p = (u16 *)&sram->counterBias; p < (u16 *)(Scb.sram + sizeof(OSSram)); p++) {
                sram->checkSum += *p;
                sram->checkSumInv += ~*p;
            }
        }
        if (offset < Scb.offset) {
            Scb.offset = offset;
        }
        Scb.sync = WriteSram(Scb.sram + Scb.offset, Scb.offset, RTC_SRAM_SIZE - Scb.offset);
        if (Scb.sync) {
            Scb.offset = RTC_SRAM_SIZE;
        }
    }
    Scb.locked = FALSE;
    OSRestoreInterrupts(Scb.enabled);
    return Scb.sync;
}

__declspec(section ".fzgxpool")
BOOL __OSUnlockSram(BOOL commit) {
    return UnlockSram(commit, 0);
}

__declspec(section ".fzgxpool")
BOOL __OSUnlockSramEx(BOOL commit) {
    return UnlockSram(commit, sizeof(OSSram));
}

__declspec(section ".fzgxpool")
BOOL __OSSyncSram(void) {
    return Scb.sync;
}

__declspec(section ".fzgxpool")
BOOL __OSReadROM(void *buffer, s32 length, s32 offset) {
    BOOL err;
    u32 cmd;

    DCInvalidateRange(buffer, (u32)length);
    if (!EXILock(RTC_CHAN, RTC_DEV, 0)) {
        return FALSE;
    }
    if (!EXISelect(RTC_CHAN, RTC_DEV, RTC_FREQ)) {
        EXIUnlock(RTC_CHAN);
        return FALSE;
    }
    cmd = (u32)(offset << 6);
    err = !EXIImm(RTC_CHAN, &cmd, 4, 1, 0);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIDma(RTC_CHAN, buffer, length, 0, NULL);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIDeselect(RTC_CHAN);
    EXIUnlock(RTC_CHAN);
    return !err;
}

__declspec(section ".fzgxpool")
u32 OSGetSoundMode(void) {
    OSSram *sram;
    u32 mode;

    sram = __OSLockSram();
    mode = (sram->flags & 0x4) ? 1 : 0;
    __OSUnlockSram(FALSE);
    return mode;
}

__declspec(section ".fzgxpool")
u32 OSGetProgressiveMode(void) {
    OSSram *sram;
    u32 mode;

    sram = __OSLockSram();
    mode = (sram->flags & 0x80) >> 7;
    __OSUnlockSram(FALSE);
    return mode;
}

__declspec(section ".fzgxpool")
void OSSetProgressiveMode(u32 mode) {
    OSSram *sram;

    mode <<= 7;
    mode &= 0x80;
    sram = __OSLockSram();
    if (mode == (sram->flags & 0x80)) {
        __OSUnlockSram(FALSE);
        return;
    }
    sram->flags &= ~0x80;
    sram->flags |= mode;
    __OSUnlockSram(TRUE);
}

__declspec(section ".fzgxpool")
u16 OSGetWirelessID(s32 channel) {
    OSSramEx *sram;
    u16 id;

    sram = __OSLockSramEx();
    id = sram->wirelessPadID[channel];
    __OSUnlockSramEx(FALSE);
    return id;
}

__declspec(section ".fzgxpool")
void OSSetWirelessID(s32 channel, u16 id) {
    OSSramEx *sram;

    sram = __OSLockSramEx();
    if (sram->wirelessPadID[channel] != id) {
        sram->wirelessPadID[channel] = id;
        __OSUnlockSramEx(TRUE);
        return;
    }
    __OSUnlockSramEx(FALSE);
}

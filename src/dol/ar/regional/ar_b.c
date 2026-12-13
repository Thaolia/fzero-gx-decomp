/* PAL (GFZP01) regional piece of dol/ar/ar.c: the USA source of __ARChecksize; the other functions of the USA unit sit in another PAL range or are PAL-specific. USA does not build this file. */
#include <types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/types.h>
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include "types.h"
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/ar.h>
#include <dolphin/base/PPCArch.h>

#ifdef __MWERKS__
vu16 __DSPRegs[32] : FZGX_ADDR___DSPRegs;
#else
extern vu16 __DSPRegs[32];
#endif

u32 ARGetDMAStatus(void);

void ARStartDMA(u32 type, uptr mainmem_addr, u32 aram_addr, u32 length);

extern u32 lbl_801A69F0;
extern u32 *lbl_801A69F8;
extern u32 lbl_801A69F4;

u32 ARAlloc(u32 value);

u32 ARFree(u32 *arg0);

typedef void (*ARCallback)(void);

void OSRegisterVersion(const char *id);

__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);

extern const char *lbl_801A64D8;

extern ARCallback lbl_801A69E0;

// Hardware or OS state can change asynchronously.
extern volatile BOOL lbl_801A69FC; // fzgx-allow: S2 SDK asynchronous state

void __ARHandler(__OSInterrupt interrupt, OSContext *context);

void __ARChecksize(void);

u32 ARInit(u32 *stack_index_addr, u32 num_entries);

void __ARHandler(__OSInterrupt interrupt, OSContext *context);

void *memset(void *dest, int value, size_t n);


extern u32 lbl_801A69E4;

extern u32 lbl_801A69E8;

extern u32 lbl_801A69EC;

static inline void __ARClearInterrupt(void) {
    u16 tmp;
    tmp = __DSPRegs[5];
    tmp = (u16)((tmp & ~(0x00000080 | 0x00000008)) | 0x00000020);
    __DSPRegs[5] = tmp;
}

static inline void __ARWaitForDMA(void) {
    while (__DSPRegs[5] & 0x0200) {
    }
}

static inline void __ARWriteDMA(uptr mmem_addr, u32 aram_addr, u32 length) {
    __DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x03ff) | (u16)(mmem_addr >> 16));
    __DSPRegs[16 + 1] = (u16)((__DSPRegs[16 + 1] & ~0xffe0) | (u16)(mmem_addr & 0xffff));
    __DSPRegs[18] = (u16)((__DSPRegs[18] & ~0x03ff) | (u16)(aram_addr >> 16));
    __DSPRegs[18 + 1] = (u16)((__DSPRegs[18 + 1] & ~0xffe0) | (u16)(aram_addr & 0xffff));
    __DSPRegs[20] = (u16)(__DSPRegs[20] & ~0x8000);
    __DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x03ff) | (u16)(length >> 16));
    __DSPRegs[20 + 1] = (u16)((__DSPRegs[20 + 1] & ~0xffe0) | (u16)(length & 0xffff));
    __ARWaitForDMA();
    __ARClearInterrupt();
}

static inline void __ARReadDMA(uptr mmem_addr, u32 aram_addr, u32 length) {
    __DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x03ff) | (u16)(mmem_addr >> 16));
    __DSPRegs[16 + 1] = (u16)((__DSPRegs[16 + 1] & ~0xffe0) | (u16)(mmem_addr & 0xffff));
    __DSPRegs[18] = (u16)((__DSPRegs[18] & ~0x03ff) | (u16)(aram_addr >> 16));
    __DSPRegs[18 + 1] = (u16)((__DSPRegs[18 + 1] & ~0xffe0) | (u16)(aram_addr & 0xffff));
    __DSPRegs[20] = (u16)(__DSPRegs[20] | 0x8000);
    __DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x03ff) | (u16)(length >> 16));
    __DSPRegs[20 + 1] = (u16)((__DSPRegs[20 + 1] & ~0xffe0) | (u16)(length & 0xffff));
    __ARWaitForDMA();
    __ARClearInterrupt();
}

void __ARChecksize(void) {
    u8 test_data_pad[0x20 + 31];
    u8 dummy_data_pad[0x20 + 31];
    u8 buffer_pad[0x20 + 31];
    u8 save_pad_1[0x20 + 31];
    u8 save_pad_2[0x20 + 31];
    u8 save_pad_3[0x20 + 31];
    u8 save_pad_4[0x20 + 31];
    u8 save_pad_5[0x20 + 31];
    u32 *test_data;
    u32 *dummy_data;
    u32 *buffer;
    u32 *save1;
    u32 *save2;
    u32 *save3;
    u32 *save4;
    u32 *save5;
    u16 ARAM_mode = 0;
    u32 ARAM_size = 0;
    u32 i;
    while (!(__DSPRegs[11] & 1))
        ;
    ARAM_mode = 3;
    ARAM_size = lbl_801A69E8 = 0x1000000;
    __DSPRegs[9] = (u16)((__DSPRegs[9] & ~(0x00000007 | 0x00000038)) | 0x20 | 2 | 1);
    test_data = (u32 *)((((uptr)(test_data_pad)) + 32 - 1) & ~(32 - 1));
    dummy_data = (u32 *)((((uptr)(dummy_data_pad)) + 32 - 1) & ~(32 - 1));
    buffer = (u32 *)((((uptr)(buffer_pad)) + 32 - 1) & ~(32 - 1));
    save1 = (u32 *)((((uptr)(save_pad_1)) + 32 - 1) & ~(32 - 1));
    save2 = (u32 *)((((uptr)(save_pad_2)) + 32 - 1) & ~(32 - 1));
    save3 = (u32 *)((((uptr)(save_pad_3)) + 32 - 1) & ~(32 - 1));
    save4 = (u32 *)((((uptr)(save_pad_4)) + 32 - 1) & ~(32 - 1));
    save5 = (u32 *)((((uptr)(save_pad_5)) + 32 - 1) & ~(32 - 1));
    for (i = 0; i < 8; i++) {
        *(test_data + i) = 0xdeadbeef;
        *(dummy_data + i) = 0xbad0bad0;
    }
    DCFlushRange((void *)test_data, 0x20);
    DCFlushRange((void *)dummy_data, 0x20);
    lbl_801A69EC = 0;
    DCInvalidateRange((void *)save1, 0x20);
    __ARReadDMA((uptr)save1, ARAM_size + 0, 0x20);
    PPCSync();
    __ARWriteDMA((uptr)test_data, ARAM_size + 0x0000000, 0x20);
    memset((void *)buffer, 0, 0x20);
    DCFlushRange((void *)buffer, 0x20);
    __ARReadDMA((uptr)buffer, ARAM_size + 0x0000000, 0x20);
    PPCSync();
    if (buffer[0] == test_data[0]) {
        DCInvalidateRange((void *)save2, 0x20);
        __ARReadDMA((uptr)save2, ARAM_size + 0x0200000, 0x20);
        PPCSync();
        DCInvalidateRange((void *)save3, 0x20);
        __ARReadDMA((uptr)save3, ARAM_size + 0x1000000, 0x20);
        PPCSync();
        DCInvalidateRange((void *)save4, 0x20);
        __ARReadDMA((uptr)save4, ARAM_size + 0x0000200, 0x20);
        PPCSync();
        DCInvalidateRange((void *)save5, 0x20);
        __ARReadDMA((uptr)save5, ARAM_size + 0x0400000, 0x20);
        PPCSync();
        __ARWriteDMA((uptr)dummy_data, ARAM_size + 0x0200000, 0x20);
        __ARWriteDMA((uptr)test_data, ARAM_size + 0x0000000, 0x20);
        memset((void *)buffer, 0, 0x20);
        DCFlushRange((void *)buffer, 0x20);
        __ARReadDMA((uptr)buffer, ARAM_size + 0x0200000, 0x20);
        PPCSync();
        if (buffer[0] == test_data[0]) {
            __ARWriteDMA((uptr)save1, ARAM_size + 0x0000000, 0x20);
            ARAM_mode |= 0 << 1;
            ARAM_size += 0x0200000;
            lbl_801A69EC = 0x0200000;
        } else {
            __ARWriteDMA((uptr)dummy_data, ARAM_size + 0x1000000, 0x20);
            __ARWriteDMA((uptr)test_data, ARAM_size + 0x0000000, 0x20);
            memset((void *)buffer, 0, 0x20);
            DCFlushRange((void *)buffer, 0x20);
            __ARReadDMA((uptr)buffer, ARAM_size + 0x1000000, 0x20);
            PPCSync();
            if (buffer[0] == test_data[0]) {
                __ARWriteDMA((uptr)save1, ARAM_size + 0x0000000, 0x20);
                __ARWriteDMA((uptr)save2, ARAM_size + 0x0200000, 0x20);
                ARAM_mode |= 4 << 1;
                ARAM_size += 0x0400000;
                lbl_801A69EC = 0x0400000;
            } else {
                __ARWriteDMA((uptr)dummy_data, ARAM_size + 0x0000200, 0x20);
                __ARWriteDMA((uptr)test_data, ARAM_size + 0x0000000, 0x20);
                memset((void *)buffer, 0, 0x20);
                DCFlushRange((void *)buffer, 0x20);
                __ARReadDMA((uptr)buffer, ARAM_size + 0x0000200, 0x20);
                PPCSync();
                if (buffer[0] == test_data[0]) {
                    __ARWriteDMA((uptr)save1, ARAM_size + 0x0000000, 0x20);
                    __ARWriteDMA((uptr)save2, ARAM_size + 0x0200000, 0x20);
                    __ARWriteDMA((uptr)save3, ARAM_size + 0x1000000, 0x20);
                    ARAM_mode |= 8 << 1;
                    ARAM_size += 0x0800000;
                    lbl_801A69EC = 0x0800000;
                } else {
                    __ARWriteDMA((uptr)dummy_data, ARAM_size + 0x0400000, 0x20);
                    __ARWriteDMA((uptr)test_data, ARAM_size + 0x0000000, 0x20);
                    memset((void *)buffer, 0, 0x20);
                    DCFlushRange((void *)buffer, 0x20);
                    __ARReadDMA((uptr)buffer, ARAM_size + 0x0400000, 0x20);
                    PPCSync();
                    if (buffer[0] == test_data[0]) {
                        __ARWriteDMA((uptr)save1, ARAM_size + 0x0000000, 0x20);
                        __ARWriteDMA((uptr)save2, ARAM_size + 0x0200000, 0x20);
                        __ARWriteDMA((uptr)save3, ARAM_size + 0x1000000, 0x20);
                        __ARWriteDMA((uptr)save4, ARAM_size + 0x0000200, 0x20);
                        ARAM_mode |= 12 << 1;
                        ARAM_size += 0x1000000;
                        lbl_801A69EC = 0x1000000;
                    } else {
                        __ARWriteDMA((uptr)save1, ARAM_size + 0x0000000, 0x20);
                        __ARWriteDMA((uptr)save2, ARAM_size + 0x0200000, 0x20);
                        __ARWriteDMA((uptr)save3, ARAM_size + 0x1000000, 0x20);
                        __ARWriteDMA((uptr)save4, ARAM_size + 0x0000200, 0x20);
                        __ARWriteDMA((uptr)save5, ARAM_size + 0x0400000, 0x20);
                        ARAM_mode |= 16 << 1;
                        ARAM_size += 0x2000000;
                        lbl_801A69EC = 0x2000000;
                    }
                }
            }
        }
        __DSPRegs[9] = (u16)((__DSPRegs[9] & ~(0x07 | 0x38)) | ARAM_mode);
    }
    *(u32 *)((void *)((u32)(0x00D0) + (0xC000 << 16))) = ARAM_size;  // fzgx-allow: A5 ARAM size word of OS low memory (the port drops ar.c)
    lbl_801A69E4 = ARAM_size;
}

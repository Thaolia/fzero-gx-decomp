/* PAL (GFZP01) sub-range fragment of dol/trk/targimpl.c: the USA source without the functions PAL compiles differently or that need a device (fn_8008B0E0, fn_8008B0E8, fn_8008B0F0, TRKInterruptHandler, TRKExceptionHandler, TRKSwapAndGo, TRKInterruptHandlerEnableInterrupts, fn_8008C124, TRKTargetAccessDefault, fn_8008C6E4, fn_8008C730, fn_8008C87C, fn_8008CB20, fn_8008CB28, fn_8008CB30, fn_8008CB38). USA does not build this file. */
#include "types.h"
#include "platform/trk_hooks.h"
#include "mmu_addr.h"

typedef enum {
    DS_NoError = 0x0,
    DS_StepError = 0x1,
    DS_ParameterError = 0x2,
    DS_EventQueueFull = 0x100,
    DS_NoMessageBufferAvailable = 0x300,
    DS_MessageBufferOverflow = 0x301,
    DS_MessageBufferReadError = 0x302,
    DS_DispatchError = 0x500,
    DS_InvalidMemory = 0x700,
    DS_InvalidRegister = 0x701,
    DS_CWDSException = 0x702,
    DS_UnsupportedError = 0x703,
    DS_InvalidProcessID = 0x704,
    DS_InvalidThreadID = 0x705,
    DS_OSError = 0x706,
    DS_Error800 = 0x800,
} DSError;

typedef enum {
    NUBEVENT_Null = 0,
    NUBEVENT_Shutdown = 1,
    NUBEVENT_Request = 2,
    NUBEVENT_Breakpoint = 3,
    NUBEVENT_Exception = 4,
    NUBEVENT_Support = 5,
} NubEventType;

typedef enum {
    VALIDMEM_Readable = 0,
    VALIDMEM_Writeable = 1,
} ValidMemoryOptions;

typedef int MessageBufferID;
typedef u32 NubEventID;

typedef struct TRKEvent {
    NubEventType eventType;
    NubEventID eventID;
    MessageBufferID msgBufID;
} TRKEvent;

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

typedef struct Default_PPC {
    u32 GPR[32];
    u32 PC;
    u32 LR;
    u32 CR;
    u32 CTR;
    u32 XER;
} Default_PPC;

typedef struct Float_PPC {
    u64 FPR[32];
    u64 FPSCR;
    u64 FPECR;
} Float_PPC;

typedef struct Extended1_PPC_6xx_7xx {
    u32 SR[16];
    u32 TBL;
    u32 TBU;
    u32 HID0;
    u32 HID1;
    u32 MSR;
    u32 PVR;
    u32 IBAT0U;
    u32 IBAT0L;
    u32 IBAT1U;
    u32 IBAT1L;
    u32 IBAT2U;
    u32 IBAT2L;
    u32 IBAT3U;
    u32 IBAT3L;
    u32 DBAT0U;
    u32 DBAT0L;
    u32 DBAT1U;
    u32 DBAT1L;
    u32 DBAT2U;
    u32 DBAT2L;
    u32 DBAT3U;
    u32 DBAT3L;
    u32 DMISS;
    u32 DCMP;
    u32 HASH1;
    u32 HASH2;
    u32 IMISS;
    u32 ICMP;
    u32 RPA;
    u32 SDR1;
    u32 DAR;
    u32 DSISR;
    u32 SPRG0;
    u32 SPRG1;
    u32 SPRG2;
    u32 SPRG3;
    u32 DEC;
    u32 IABR;
    u32 EAR;
    u32 DABR;
    u32 PMC1;
    u32 PMC2;
    u32 PMC3;
    u32 PMC4;
    u32 SIA;
    u32 MMCR0;
    u32 MMCR1;
    u32 THRM1;
    u32 THRM2;
    u32 THRM3;
    u32 ICTC;
    u32 L2CR;
    u32 UMMCR2;
    u32 UBAMR;
    u32 UMMCR0;
    u32 UPMC1;
    u32 UPMC2;
    u32 USIA;
    u32 UMMCR1;
    u32 UPMC3;
    u32 UPMC4;
    u32 USDA;
    u32 MMCR2;
    u32 BAMR;
    u32 SDA;
    u32 MSSCR0;
    u32 MSSCR1;
    u32 PIR;
    u32 exceptionID;
    u32 GQR[8];
    u32 HID_G;
    u32 WPAR;
    u32 DMA_U;
    u32 DMA_L;
} Extended1_PPC_6xx_7xx;

typedef struct Extended2_PPC_6xx_7xx {
    u32 PSR[32][2];
} Extended2_PPC_6xx_7xx;

typedef struct ProcessorState_PPC {
    Default_PPC Default;
    Float_PPC Float;
    Extended1_PPC_6xx_7xx Extended1;
    Extended2_PPC_6xx_7xx Extended2;
    u32 transport_handler_saved_ra;
} ProcessorState_PPC;

typedef struct TRKState {
    u32 gpr[32];
    u32 lr;
    u32 ctr;
    u32 xer;
    u32 msr;
    u32 dar;
    u32 dsisr;
    BOOL isStopped;
    BOOL inputActivated;
    void *inputPendingPtr;
} TRKState;

typedef struct StopInfo_PPC {
    u32 PC;
    u32 PCInstruction;
    u16 exceptionID;
} StopInfo_PPC;

typedef struct TRKExceptionStatus {
    StopInfo_PPC exceptionInfo;
    u8 inTRK;
    u8 exceptionDetected;
} TRKExceptionStatus;

typedef struct TRKStepStatus {
    s32 active;
    s32 type;
    u32 count;
    u32 rangeStart;
    u32 rangeEnd;
} TRKStepStatus;

typedef struct ASMTemplate {
    u32 code[10];
} ASMTemplate;

typedef struct memRange {
    u8 *start;
    u8 *end;
    BOOL readable;
    BOOL writeable;
} memRange;

extern TRKState gTRKState;
extern ProcessorState_PPC gTRKCPUState;
extern TRKExceptionStatus gTRKExceptionStatus;
extern TRKStepStatus lbl_8015B884;
extern u8 gTRKRestoreFlags[9];
extern u32 lbl_80095BA8[];
extern ASMTemplate lbl_80095B30;
extern ASMTemplate lbl_80095B58;
extern ASMTemplate lbl_80095B80;
extern u8 lbl_801A5624[20];
extern const memRange lbl_80095B20[1];

extern void fn_80088764(TRKEvent *, NubEventType);
extern DSError TRKPostEvent(TRKEvent *);
extern u32 fn_8008AA04(char *name, u8 type, u32 *status, s32 *length);
extern s32 fn_8008A91C(void *, u32 *);
extern u32 fn_8008A80C(u32, s32 *, u32, s32 *);
extern int fn_8008AD00(u32, u8 *, u32 *, s32 *, BOOL, BOOL);
extern void fn_8008AFF0(uptr, u32);
#ifndef __MWERKS__
#include "platform/os_hooks.h"
/* fn_8008AFF0 (an asm unit): makes code written to [addr, addr + size) visible to instruction
   fetch: store and flush the data cache lines, sync, invalidate the instruction cache lines. */
void fn_8008AFF0(uptr addr, u32 size) {
    void *p = (void *)addr;

    fzgx_platform_cache_range(FZGX_CACHE_DC_STORE, p, size);
    fzgx_platform_cache_range(FZGX_CACHE_DC_FLUSH, p, size);
    fzgx_platform_sync();
    fzgx_platform_cache_range(FZGX_CACHE_IC_INVALIDATE, p, size);
    fzgx_platform_sync();
}
#endif
extern void MWTRACE(int level, char *format, ...);
extern void *memset(void *, int, size_t);
extern int TRKAppendBuffer_ui8(TRKBuffer *, const u8 *, int);
extern s32 fn_8008AF58(s32);
extern int TRKAppendBuffer1_ui64(TRKBuffer *, u64);
extern int TRKReadBuffer1_ui64(TRKBuffer *, u64 *);
extern DSError TRKAppendBuffer_ui32(TRKBuffer *buffer, const u32 *data, int count);
extern DSError TRKReadBuffer_ui32(TRKBuffer *buffer, u32 *data, int count);
extern u32 fn_8008D154(u32);

extern u8 gTRKSaveState[];
extern u16 TRK_saved_exceptionID;
void TRKUARTInterruptHandler(void);
void TRKSaveExtended1Block(void);
void TRKRestoreExtended1Block(void);
void TRKPostInterruptEvent(void);
void TRKInterruptHandlerEnableInterrupts(void);
void TRKExceptionHandler(void);

/* MetroTRK Processor/ppc/Generic/targimpl.c: the MSR accessors, the MSR-switching byte copy,
 * the interrupt/exception entry points, TRKSwapAndGo and the trap stubs are CodeWarrior asm
 * functions in the original (mfmsr/mtmsr, SPRG and SRR access, rfi, tw traps, no compiler
 * frames); the target support routines are C. */
#ifdef __MWERKS__
u32 fn_8008B0E0(void);
#else
u32 fn_8008B0E0(void) {
    return fzgx_platform_read_msr();
}
#endif

#ifdef __MWERKS__
void fn_8008B0E8(u32 msr);
#else
void fn_8008B0E8(u32 msr) {
    fzgx_platform_write_msr(msr);
}
#endif

#ifdef __MWERKS__
void fn_8008B0F0(u32 dst, u32 src, u32 n, u32 writeMsr, u32 readMsr);
#else
/* The MSR switches select the source and destination address translation; a host has one
 * address space, so only the byte copy remains. */
void fn_8008B0F0(uptr dst, uptr src, u32 n, u32 writeMsr, u32 readMsr) {
    u32 i;

    for (i = 0; i != n; i++) {
        ((u8 *)dst)[i] = ((const u8 *)src)[i];
    }
}
#endif

#ifdef __MWERKS__
void TRKInterruptHandler(void);
#else
/* Exception entry, context resume and return-from-interrupt paths: reached only from the
 * debugger's exception vectors or message loop, which a host never enters. */
void TRKInterruptHandler(void) {
    fzgx_platform_trk_unreachable("TRKInterruptHandler");
}
#endif

#ifdef __MWERKS__
void TRKExceptionHandler(void);
#else
void TRKExceptionHandler(void) {
    fzgx_platform_trk_unreachable("TRKExceptionHandler");
}
#endif

#ifdef __MWERKS__
void TRKSwapAndGo(void);
#else
void TRKSwapAndGo(void) {
    fzgx_platform_trk_unreachable("TRKSwapAndGo");
}
#endif

#ifdef __MWERKS__
void TRKInterruptHandlerEnableInterrupts(void);
#else
void TRKInterruptHandlerEnableInterrupts(void) {
    fzgx_platform_trk_unreachable("TRKInterruptHandlerEnableInterrupts");
}
#endif

DSError fn_8008C6E4(void *data, u32 start);
s32 fn_8008C730(uptr arg0, u32 arg1, u32 *arg2, u32 arg3, s32 arg4);
DSError fn_8008C87C(const void *addr, size_t length, ValidMemoryOptions readWriteable);

void TRKTargetSetInputPendingPtr(void *ptr) {
    gTRKState.inputPendingPtr = ptr;
}

s32 fn_8008B484(void) {
    gTRKState.isStopped = 1;
    return 0;
}

void TRKTargetSetStopped(u32 arg0) {
    gTRKState.isStopped = arg0;
}

u32 TRKTargetStopped(void) {
    return gTRKState.isStopped;
}

s32 TRKTargetSupportRequest(void) {
    s32 local_c;
    s32 local_8;
    TRKEvent event;
    u32 *p14;
    s32 state;
    s32 result;

    state = gTRKCPUState.Default.GPR[3];
    if (state != 0xD1 && state != 0xD0 && state != 0xD2 && state != 0xD3 && state != 0xD4) {
        fn_80088764(&event, NUBEVENT_Exception);
        TRKPostEvent(&event);
        return 0;
    }

    if (state == 0xD2) {
        result = fn_8008AA04((char *)(uptr)gTRKCPUState.Default.GPR[4], (u8)gTRKCPUState.Default.GPR[5], (u32 *)(uptr)gTRKCPUState.Default.GPR[6], &local_c);
        if (local_c == 0 && result != 0) {
            local_c = 1;
        }
        gTRKCPUState.Default.GPR[3] = local_c;
    } else if (state == 0xD3) {
        result = fn_8008A91C((void *)(uptr)gTRKCPUState.Default.GPR[4], (u32 *)&local_c);
        if (local_c == 0 && result != 0) {
            local_c = 1;
        }
        gTRKCPUState.Default.GPR[3] = local_c;
    } else if (state == 0xD4) {
        local_8 = *(s32 *)(uptr)gTRKCPUState.Default.GPR[5];
        result = fn_8008A80C(gTRKCPUState.Default.GPR[4], &local_8, gTRKCPUState.Default.GPR[6] & 0xFF, &local_c);
        if (local_c == 0 && result != 0) {
            local_c = 1;
        }
        gTRKCPUState.Default.GPR[3] = local_c;
        *(s32 *)(uptr)gTRKCPUState.Default.GPR[5] = local_8;
    } else {
        p14 = (u32 *)(uptr)gTRKCPUState.Default.GPR[5];
        result = fn_8008AD00(gTRKCPUState.Default.GPR[4], (u8 *)(uptr)gTRKCPUState.Default.GPR[6], p14, &local_c, 1, state == 0xD1 ? 1 : 0);
        if (local_c == 0 && result != 0) {
            local_c = 1;
        }
        gTRKCPUState.Default.GPR[3] = local_c;
        if (state == 0xD1) {
            fn_8008AFF0(gTRKCPUState.Default.GPR[6], *p14);
        }
    }

    gTRKCPUState.Default.PC += 4;
    return result;
}

u32 fn_8008B6BC(void) {
    return gTRKCPUState.Default.PC;
}

s32 fn_8008B6CC(u32 arg0, u32 arg1, u32 arg2) {
    struct { u32 unk_0, unk_4, unk_8, unk_c, unk_10; } *p;
    u32 v0;
    u32 v1;

    v0 = arg0;
    if ((s32)arg2 != 0) {
        v0 = 1795;
    } else {
        p = (void *)&lbl_8015B884;
        p->unk_c = v0;
        v0 = 1;
        p->unk_10 = arg1;
        p->unk_4 = 1;
        p->unk_0 = 1;
        MWTRACE(v0, (char *)lbl_80095BA8);
        v1 = p->unk_4;
        gTRKCPUState.Extended1.MSR = gTRKCPUState.Extended1.MSR | 1024;
        if ((s32)v1 == 0 || (s32)v1 == 16) {
            struct { u32 unk_0, unk_4, unk_8, unk_c, unk_10; } *p2 = (void *)&lbl_8015B884;
            v0 = p2->unk_8;
            p2->unk_8 = v0 - 1;
        }
        ((struct { u8 pad[0x98]; u32 unk_98; } *)&gTRKState)->unk_98 = 0;
        v0 = 0;
    }
    return v0;
}

s32 fn_8008B784(u32 arg0, u32 arg1) {
    TRKStepStatus *p;
    u32 v0;
    u32 v1;

    v0 = arg0;
    if ((s32)arg1 != 0) {
        v0 = 1795;
    } else {
        p = &lbl_8015B884;
        p->count = v0;
        v0 = 1;
        p->type = 0;
        p->active = 1;
        MWTRACE(v0, (char *)lbl_80095BA8);
        v1 = p->type;
        gTRKCPUState.Extended1.MSR = gTRKCPUState.Extended1.MSR | 1024;
        if (p->type == 0 || (s32)v1 == 16) {
            v0 = p->count;
            p->count = v0 - 1;
        }
        v0 = 0;
        gTRKState.isStopped = 0;
    }
    return v0;
}

void fn_8008B830(TRKBuffer *arg0) {
    struct { u32 unk_0; } header;
    struct {
        u32 length;
        u8 type;
        u8 pad_5[3];
        u32 status;
        u32 header;
        u32 exception;
        u8 rest[0x2c];
    } data;
    u32 status;
    TRKBuffer *saved_arg;

    saved_arg = arg0;
    memset(&data, 0, 0x40);
    data.length = 0x40;
    data.type = 0x91;
    status = gTRKExceptionStatus.exceptionInfo.PC;
    data.status = status;
    fn_8008C6E4(&header, status);
    data.header = header.unk_0;
    data.exception = gTRKExceptionStatus.exceptionInfo.exceptionID;
    TRKAppendBuffer_ui8(saved_arg, (const u8 *)&data, 0x40);
}

void fn_8008B8B4(TRKBuffer *arg0) {
    struct {
        u32 length;
        u8 type;
        u8 pad_5[3];
        u32 state;
        u32 header;
        u32 cpu;
        u8 rest[0x30];
    } data;
    u32 header;

    memset(&data, 0, 0x40);
    data.length = 0x40;
    data.type = 0x90;
    data.state = gTRKCPUState.Default.PC;
    fn_8008C6E4(&header, gTRKCPUState.Default.PC);
    data.header = header;
    data.cpu = gTRKCPUState.Extended1.exceptionID & 0xffff;
    TRKAppendBuffer_ui8(arg0, (const u8 *)&data, 0x40);
}

s32 TRKTargetInterrupt(TRKEvent *arg0) {
    ProcessorState_PPC *p_cpu;
    s32 v0;
    s32 v1;
    s32 v3;

    v0 = 0;
    switch (arg0->eventType) {
    case NUBEVENT_Breakpoint:
    case NUBEVENT_Exception:
        if (lbl_8015B884.active != 0) {
            p_cpu = &gTRKCPUState;
            p_cpu->Extended1.MSR = p_cpu->Extended1.MSR & ~0x400;
            v1 = 1;
            if (lbl_8015B884.active != 0 && (p_cpu->Extended1.exceptionID & 0xFFFF) == 0xD00) {
                switch (lbl_8015B884.type) {
                case 0:
                    if (lbl_8015B884.count != 0) {
                        v1 = 0;
                    }
                    break;
                case 1:
                    if (p_cpu->Default.PC >= lbl_8015B884.rangeStart &&
                        p_cpu->Default.PC <= lbl_8015B884.rangeEnd) {
                        v1 = 0;
                    }
                    break;
                }
            }
            if (v1 != 0) {
                lbl_8015B884.active = 0;
            } else {
                lbl_8015B884.active = 1;
                MWTRACE(1, (char *)lbl_80095BA8);
                v3 = lbl_8015B884.type;
                p_cpu->Extended1.MSR = p_cpu->Extended1.MSR | 0x400;
                if (v3 == 0 || v3 == 16) {
                    lbl_8015B884.count--;
                }
                gTRKState.isStopped = 0;
            }
        }
        if (lbl_8015B884.active == 0) {
            gTRKState.isStopped = 1;
            v0 = fn_8008AF58(0x90);
        }
        break;
    }
    return v0;
}

void TRKPostInterruptEvent(void) {
    NubEventType eventType;
    TRKEvent event;
    u32 inst;
    if (gTRKState.inputActivated) {
        gTRKState.inputActivated = 0;
    } else {
        switch (gTRKCPUState.Extended1.exceptionID & 0xFFFF) {
        case 0xd00:
        case 0x700:
            fn_8008C6E4(&inst, gTRKCPUState.Default.PC);
            if (inst == 0xfe00000) {
                eventType = NUBEVENT_Support;
            } else {
                eventType = NUBEVENT_Breakpoint;
            }
            break;
        default:
            eventType = NUBEVENT_Exception;
            break;
        }
        fn_80088764(&event, eventType);
        TRKPostEvent(&event);
    }
}

s32 fn_8008BB7C(u32 firstRegister, u32 lastRegister, TRKBuffer *buffer, u32 *bytesReadOrWritten, BOOL readRegisters) {
    TRKExceptionStatus *status;
    u32 sprVal;
    uptr val[2];
    TRKExceptionStatus save;
    ASMTemplate buf1;
    ASMTemplate buf2;
    ASMTemplate buf3;
    ASMTemplate buf_write;
    ASMTemplate buf_read;
    u32 reg;
    s32 err;

    if (lastRegister > 31) {
        return 0x701;
    }

    status = &gTRKExceptionStatus;
    save = *status;
    status->exceptionDetected = 0;

    buf1 = lbl_80095B30;
    buf1.code[0] = 0x7C98E2A6;
    buf1.code[1] = 0x90830000;
    buf1.code[9] = 0x4E800020;
    fn_8008AFF0((uptr)&buf1, 0x28);
    ((void (*)(void *, void *))&buf1)(&sprVal, lbl_801A5624);

    sprVal |= 0xA0000000;

    buf2 = lbl_80095B30;
    buf2.code[0] = (0x8083U << 16);
    buf2.code[1] = 0x7C98E3A6;
    buf2.code[9] = 0x4E800020;
    fn_8008AFF0((uptr)&buf2, 0x28);
    ((void (*)(void *, void *))&buf2)(&sprVal, lbl_801A5624);

    sprVal = 0;

    buf3 = lbl_80095B30;
    buf3.code[0] = (0x8083U << 16);
    buf3.code[1] = 0x7C90E3A6;
    buf3.code[9] = 0x4E800020;
    fn_8008AFF0((uptr)&buf3, 0x28);
    ((void (*)(void *, void *))&buf3)(&sprVal, lbl_801A5624);

    *bytesReadOrWritten = 0;
    err = 0;
    for (reg = firstRegister; reg <= lastRegister && err == 0; reg++, *bytesReadOrWritten += 8) {
        if (readRegisters) {
            buf_write = lbl_80095B58;
            buf_write.code[0] = readRegisters ? ((reg << 21) | 0xF0030000) : ((reg << 21) | 0xE0030000);
            buf_write.code[9] = 0x4E800020;
            fn_8008AFF0((uptr)&buf_write, 0x28);
            ((void (*)(void *, void *))&buf_write)(val, lbl_801A5624);
            err = TRKAppendBuffer1_ui64(buffer, *(u64 *)val);
        } else {
            TRKReadBuffer1_ui64(buffer, (u64 *)val);
            buf_read = lbl_80095B58;
            buf_read.code[0] = readRegisters ? ((reg << 21) | 0xF0030000) : ((reg << 21) | 0xE0030000);
            buf_read.code[9] = 0x4E800020;
            fn_8008AFF0((uptr)&buf_read, 0x28);
            ((void (*)(void *, void *))&buf_read)(val, lbl_801A5624);
            err = 0;
        }
    }

    if (status->exceptionDetected != 0) {
        err = 0x702;
        *bytesReadOrWritten = 0;
    }

    gTRKExceptionStatus = save;
    return err;
}

DSError fn_8008BFB4(u32 firstRegister, u32 lastRegister, TRKBuffer *b, size_t *registersLengthPtr,
                    BOOL read) {
    TRKExceptionStatus tempExceptionStatus;
    int error;
    u32 *data;
    int count;
    if (lastRegister > 0x60) {
        return DS_InvalidRegister;
    }
    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;
    *registersLengthPtr = 0;
    if (firstRegister <= lastRegister) {
        data = (u32 *)&gTRKCPUState.Extended1 + firstRegister;
        count = lastRegister - firstRegister + 1;
        *registersLengthPtr += count * sizeof(u32);
        if (read) {
            error = TRKAppendBuffer_ui32(b, data, count);
        } else {
            if (data <= &gTRKCPUState.Extended1.TBU &&
                (data + count - 1) >= &gTRKCPUState.Extended1.TBL) {
                gTRKRestoreFlags[0] = 1;
            }
            if (data <= &gTRKCPUState.Extended1.DEC &&
                (data + count - 1) >= &gTRKCPUState.Extended1.DEC) {
                *((u8 *)&gTRKRestoreFlags + 1) = 1;
            }
            error = TRKReadBuffer_ui32(b, data, count);
        }
    }
    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = DS_CWDSException;
    }
    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}

static inline s32 ExecuteInstructions(u64 *value, ASMTemplate *instructions) {
    instructions->code[9] = 0x4E800020;
    fn_8008AFF0((uptr)instructions, 40);
    ((void (*)(u64 *, void *))instructions)(value, lbl_801A5624);
    return 0;
}

static inline s32 AccessFPSCR(u64 *value, s32 read) {
    ASMTemplate instructions = lbl_80095B30;
    if (read) {
        instructions.code[0] = 0x7C9EFAA6;
        instructions.code[1] = 0x90830000;
    } else {
        instructions.code[0] = (32u << 26) | (4u << 21) | (3u << 16);
        instructions.code[1] = 0x7C9EFBA6;
    }
    return ExecuteInstructions(value, &instructions);
}

static inline s32 AccessFP(u32 reg, u64 *value, s32 read) {
    s32 result = 0;
    ASMTemplate instructions = lbl_80095B80;
    if (reg < 32) {
        u32 instruction = (reg << 21) | 0xC8030000;
        if (read) instruction = (reg << 21) | 0xD8030000;
        instructions.code[0] = instruction;
        result = ExecuteInstructions(value, &instructions);
    } else if (reg == 32) {
        *value &= 0xFFFFFFFFULL;
    } else if (reg == 33) {
        if (!read) *(u32 *)value = ((u32 *)value)[1];
        result = AccessFPSCR(value, read);
        if (read) *value = (u64)*(u32 *)value & 0xFFFFFFFFULL;
    }
    return result;
}

s32 fn_8008C124(u32 arg0, u32 arg1, TRKBuffer *arg2, u32 *arg3, s32 arg4);

DSError TRKTargetAccessDefault(u32 firstRegister, u32 lastRegister, TRKBuffer *b, size_t *registersLengthPtr,
                               BOOL read);

DSError fn_8008C6E4(void *data, u32 start);

s32 fn_8008C730(uptr arg0, u32 arg1, u32 *arg2, u32 arg3, s32 arg4);

#pragma auto_inline on
DSError fn_8008C87C(const void *addr, size_t length, ValidMemoryOptions readWriteable);
#pragma auto_inline reset

#ifdef __MWERKS__
void fn_8008CB20(void);
#else
/* Host I/O traps (twi 31) serviced by the attached debugger, which sets the result. With no
 * debugger, report the I/O error result (1) that the UDP_Stubs callers map to failure; the
 * signatures are the ones those callers use. */
u32 fn_8008CB20(u32 command, u32 handle, u32 *length, uptr buffer) {
    return 1;
}
#endif

#ifdef __MWERKS__
void fn_8008CB28(void);
#else
u32 fn_8008CB28(u32 command, uptr name, u32 mode, uptr handle) {
    return 1;
}
#endif

#ifdef __MWERKS__
void fn_8008CB30(void);
#else
u32 fn_8008CB30(u32 command, u32 handle) {
    return 1;
}
#endif

#ifdef __MWERKS__
void fn_8008CB38(void);
#else
u8 fn_8008CB38(u32 command, u32 handle, uptr offset, u8 mode) {
    return 1;
}
#endif


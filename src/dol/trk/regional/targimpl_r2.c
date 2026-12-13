/* PAL (GFZP01) sub-range fragment of dol/trk/targimpl.c: the USA source without the functions PAL compiles differently or that need a device (fn_8008B0E0, fn_8008B0E8, fn_8008B0F0, TRKInterruptHandler, TRKExceptionHandler, TRKSwapAndGo, TRKInterruptHandlerEnableInterrupts, TRKTargetSetInputPendingPtr, fn_8008B484, TRKTargetSetStopped, TRKTargetStopped, TRKTargetSupportRequest, fn_8008B6BC, fn_8008B6CC, fn_8008B784, fn_8008B830, fn_8008B8B4, TRKTargetInterrupt, TRKPostInterruptEvent, fn_8008BB7C, fn_8008BFB4, fn_8008C124, fn_8008CB20, fn_8008CB28, fn_8008CB30, fn_8008CB38). USA does not build this file. */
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

void TRKTargetSetInputPendingPtr(void *ptr);

s32 fn_8008B484(void);

void TRKTargetSetStopped(u32 arg0);

u32 TRKTargetStopped(void);

s32 TRKTargetSupportRequest(void);

u32 fn_8008B6BC(void);

s32 fn_8008B6CC(u32 arg0, u32 arg1, u32 arg2);

s32 fn_8008B784(u32 arg0, u32 arg1);

void fn_8008B830(TRKBuffer *arg0);

void fn_8008B8B4(TRKBuffer *arg0);

s32 TRKTargetInterrupt(TRKEvent *arg0);

void TRKPostInterruptEvent(void);

s32 fn_8008BB7C(u32 firstRegister, u32 lastRegister, TRKBuffer *buffer, u32 *bytesReadOrWritten, BOOL readRegisters);

DSError fn_8008BFB4(u32 firstRegister, u32 lastRegister, TRKBuffer *b, size_t *registersLengthPtr,
                    BOOL read);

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
                               BOOL read) {
    DSError error;
    u32 count;
    u32 *data;
    TRKExceptionStatus tempExceptionStatus;
    if (lastRegister > 0x24) {
        return DS_InvalidRegister;
    }
    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;
    data = gTRKCPUState.Default.GPR + firstRegister;
    count = (lastRegister - firstRegister) + 1;
    *registersLengthPtr = count * sizeof(u32);
    if (read) {
        error = TRKAppendBuffer_ui32(b, data, count);
    } else {
        error = TRKReadBuffer_ui32(b, data, count);
    }
    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = DS_CWDSException;
    }
    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}

DSError fn_8008C6E4(void *data, u32 start) {
    u32 v0;
    u32 loc_8[2];
    u32 t0;
    loc_8[0] = 4;
    t0 = fn_8008C730((uptr)data, start, loc_8, 0, 1);
    v0 = t0;
    if ((s32)t0 == 0) {
        if (loc_8[0] != 4) {
            v0 = 1792;
        }
    }
    return (DSError)v0;
}

s32 fn_8008C730(uptr arg0, u32 arg1, u32 *arg2, u32 arg3, s32 arg4) {
    TRKExceptionStatus *status;
    TRKExceptionStatus save;
    uptr v0;
    u32 v1;

    status = &gTRKExceptionStatus;
    save = *status;
    status->exceptionDetected = 0;

    v0 = fn_8008D154(arg1);
    v1 = fn_8008C87C((const void *)FZGX_MMU_ADDR(v0), *arg2, (ValidMemoryOptions)(arg4 == 0));
    if (v1 != 0) {
        *arg2 = 0;
    } else {
        u32 v2;
        u32 f;
        v2 = fn_8008B0E0();
        f = v2 | (gTRKCPUState.Extended1.MSR & 0x10);
        if (arg4 != 0) {
            fn_8008B0F0(arg0, v0, *arg2, v2, f);
        } else {
            fn_8008B0F0(v0, arg0, *arg2, f, v2);
            fn_8008AFF0(v0, *arg2);
            if (arg1 != v0) {
                fn_8008AFF0(arg1, *arg2);
            }
        }
    }
    if (status->exceptionDetected != 0) {
        *arg2 = 0;
        v1 = 0x702;
    }
    gTRKExceptionStatus = save;
    return v1;
}

#pragma auto_inline on
DSError fn_8008C87C(const void *addr, size_t length, ValidMemoryOptions readWriteable) {
    DSError err = DS_InvalidMemory;
    const u8 *start;
    const u8 *end;
    int i;
    start = addr;
    end = ((const u8 *)addr + (length - 1));
    if (end < start)
        return DS_InvalidMemory;
    for (i = 0; (i < (sizeof(lbl_80095B20) / sizeof(memRange))); i++) {
        if ((start <= lbl_80095B20[i].end) &&
            (end >= lbl_80095B20[i].start)) {
            if (((readWriteable == VALIDMEM_Readable) && !lbl_80095B20[i].readable) ||
                ((readWriteable == VALIDMEM_Writeable) && !lbl_80095B20[i].writeable)) {
                err = DS_InvalidMemory;
            } else {
                err = DS_NoError;
                if (start < lbl_80095B20[i].start)
                    err = fn_8008C87C(start, (lbl_80095B20[i].start - start),
                                      readWriteable);
                if ((err == DS_NoError) && (end > lbl_80095B20[i].end))
                    err = fn_8008C87C(lbl_80095B20[i].end,
                                      (end - lbl_80095B20[i].end), readWriteable);
            }
            break;
        }
    }
    return err;
}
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


/* PAL (GFZP01) sub-range fragment of dol/pad/Pad.c: the USA source without the functions PAL compiles differently or that need a device (UpdateOrigin, PADOriginCallback, PADOriginUpdateCallback, PADProbeCallback, PADTypeAndStatusCallback, PADReceiveCheckCallback, PADReset, PADRecalibrate, PADInit, PADRead, fn_8001D32C, PADControlMotor, SPEC2_MakeStatus, PADSetAnalogMode, OnReset_Pad, SamplingHandler_Pad, PADSetSamplingCallback_Pad, __PADDisableRecalibration, fn_8001DF00). USA does not build this file. */
#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSReset.h>
#include <dolphin/si.h>
#include <dolphin/pad.h>
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include "fzgx_interior.h"

typedef void (*SPECCallback)(s32, PADStatus *, u32 *);
typedef void (*PADSamplingCallback)(void);
typedef void (*AIDCallback)();

extern u32 __PADSpec;
extern const char *lbl_801A64B0;
extern s32 lbl_801A64B4;
extern u32 lbl_801A64B8;
extern u32 lbl_801A64BC;
extern u32 lbl_801A64C0;
extern SPECCallback lbl_801A64C4;
extern char lbl_801A64C8[4];
extern char lbl_801A64CC[4];
extern u32 lbl_801A6818;
extern BOOL lbl_801A6978;
extern u32 lbl_801A697C;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL keeps the second word of USA's 8-byte lbl_801A697C as an object of its own, lbl_801A9E38 (dol/data/regional/lbl_801A6978_pal55.c); the host object
 * lbl_801A697C is 4 bytes, so +4 from it is whatever the link places after it */
extern u32 lbl_801A9E38;
#define lbl_801A697C__fzgx_offset_4 lbl_801A9E38
#else
#ifdef __MWERKS__
extern u32 lbl_801A697C__fzgx_offset_4;
#else
FZGX_OWNER(lbl_801A697C);
#define lbl_801A697C__fzgx_offset_4 (*(u32 *)(lbl_801A697C__fzgx_owner + 0x4))
#endif
#endif
extern u32 lbl_801A6984;
extern u32 lbl_801A6988;
extern u32 lbl_801A698C;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's words of USA's lbl_801A6990 (the mask of channels to reset: PAL PADRead / PADReset read lbl_801A9E48), lbl_801A6994 (the sampling callback: PAL
 * PADSetSamplingCallback_Pad stores lbl_801A9E50) and lbl_801A6998 (the PADRecalibrate result of OnReset_Pad: PAL fn_8001E7AC stores lbl_801A9E54) are objects
 * of their own, defined for the host by dol/data/lbl_801A6990.c; every PAL host user names them */
extern u32 lbl_801A9E48;
extern PADSamplingCallback lbl_801A9E50;
extern BOOL lbl_801A9E54;
#define lbl_801A6990 lbl_801A9E48
#define lbl_801A6994 lbl_801A9E50
#define lbl_801A6998 lbl_801A9E54
#else
extern u32 lbl_801A6990;
extern PADSamplingCallback lbl_801A6994;
extern BOOL lbl_801A6998;
#endif
extern AIDCallback lbl_801A69A4;
extern OSResetFunctionInfo lbl_801245E0;

#ifdef __MWERKS__
u8 GameChoice : FZGX_ADDR_GameChoice;
u16 __OSWirelessPadFixMode : FZGX_ADDR___OSWirelessPadFixMode;
#endif

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL host: the PAD type words and the origin records are the objects lbl_8015D0B0 (16 bytes, the Type of each channel) and lbl_8015D0C0 (64 bytes: four 12-byte
 * Origin records, then four words at +0x30), defined once by dol/data/regional/lbl_8015CF68_pal55_r1.c. A static copy per fragment would be written by one
 * fragment (PADTypeAndStatusCallback, UpdateOrigin, the SITransfer receive buffers) and read as zeros by another (SPEC2_MakeStatus, PADRead) */
FZGX_OWNER(lbl_8015D0B0);
FZGX_OWNER(lbl_8015D0C0);
#define lbl_8015D0B0 ((u32 *)lbl_8015D0B0__fzgx_owner)
#define lbl_8015D0C0__fzgx_offset_0 ((PADStatus *)lbl_8015D0C0__fzgx_owner)
#define lbl_8015D0C0__fzgx_offset_30 ((u32 *)(lbl_8015D0C0__fzgx_owner + 0x30))
#else
static u32 lbl_8015D0B0[4];
static PADStatus lbl_8015D0C0__fzgx_offset_0[4];
static u32 lbl_8015D0C0__fzgx_offset_30[4];
#endif

void *memset(void *dst, int val, unsigned long size);
void OSRegisterVersion(const char *id);
void SISetCommand(s32 chan, u32 command);
BOOL SIBusy(void);
u32 SIGetType(s32 chan);
void SIRefreshSamplingRate(void);
BOOL SIIsChanBusy(s32 chan);
u32 SIGetStatus(s32 chan);
void OSRegisterResetFunction(OSResetFunctionInfo *info);
void OSClearContext(OSContext *context);
void OSSetCurrentContext(OSContext *context);

void UpdateOrigin(s32 chan);
void PADOriginCallback(s32 chan, u32 error, OSContext *context);
void PADOriginUpdateCallback(s32 chan, u32 error, OSContext *context);
void PADProbeCallback(s32 chan, u32 error, OSContext *context);
void PADTypeAndStatusCallback(s32 chan, u32 type);
void PADReceiveCheckCallback(s32 chan, u32 type);
BOOL PADReset(u32 mask);
BOOL PADRecalibrate(u32 mask);
BOOL PADInit(void);
u32 PADRead(PADStatus *status);
void fn_8001D32C(u32 *commands);
void PADControlMotor(u32 channel, u32 command);
void PADSetSpec(u32 spec);
void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
void PADSetAnalogMode(u32 mode);
BOOL OnReset_Pad(BOOL final);
void SamplingHandler_Pad(__OSInterrupt interrupt, OSContext *context);
PADSamplingCallback PADSetSamplingCallback_Pad(PADSamplingCallback callback);
BOOL __PADDisableRecalibration(BOOL disable);
AIDCallback fn_8001DF00(AIDCallback callback);

static inline void PADEnable(s32 chan) {
    u32 cmd;
    u32 chanBit;
    u32 data[2];
    chanBit = 0x80000000 >> chan;
    lbl_801A697C |= chanBit;
    SIGetResponse(chan, data);
    cmd = (0x40 << 16) | lbl_801A64BC;
    SISetCommand(chan, cmd);
    SIEnablePolling(lbl_801A697C);
}

static inline void PADDisable(s32 chan) {
    BOOL enabled;
    u32 chanBit;
    enabled = OSDisableInterrupts();
    chanBit = 0x80000000 >> chan;
    SIDisablePolling(chanBit);
    lbl_801A697C &= ~chanBit;
    lbl_801A6988 &= ~chanBit;
    lbl_801A698C &= ~chanBit;
    lbl_801A6990 &= ~chanBit;
    OSSetWirelessID(chan, 0);
    OSRestoreInterrupts(enabled);
}

static inline void DoReset(void) {
    u32 chanBit;
    lbl_801A64B4 = __cntlzw(lbl_801A697C__fzgx_offset_4);
    if (lbl_801A64B4 == 32) {
        return;
    }
    chanBit = 0x80000000 >> lbl_801A64B4;
    lbl_801A697C__fzgx_offset_4 &= ~chanBit;
    memset(&lbl_8015D0C0__fzgx_offset_0[lbl_801A64B4], 0, sizeof(PADStatus));
    SIGetTypeAsync(lbl_801A64B4, PADTypeAndStatusCallback);
}

static inline BOOL PADSync(void) {
    return lbl_801A697C__fzgx_offset_4 == 0 && (s32)lbl_801A64B4 == 32 && !SIBusy();
}


void UpdateOrigin(s32 chan);

void PADOriginCallback(s32 chan, u32 error, OSContext *context);

void PADOriginUpdateCallback(s32 chan, u32 error, OSContext *context);

void PADProbeCallback(s32 chan, u32 error, OSContext *context);

void PADTypeAndStatusCallback(s32 chan, u32 type);

void PADReceiveCheckCallback(s32 chan, u32 type);

int PADReset(u32 mask);

BOOL PADRecalibrate(u32 mask);

BOOL PADInit();

u32 PADRead(PADStatus *status);

void fn_8001D32C(u32 *commands);

void PADControlMotor(u32 channel, u32 command);

void PADSetSpec(u32 spec) {
    __PADSpec = 0;
    switch (spec) {
    case 0:
        lbl_801A64C4 = SPEC0_MakeStatus;
        break;
    case 1:
        lbl_801A64C4 = SPEC1_MakeStatus;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        lbl_801A64C4 = SPEC2_MakeStatus;
        break;
    }
    lbl_801A64C0 = spec;
}

void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0008) ? 0x0100 : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? 0x0200 : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? 0x0400 : 0;
    status->button |= ((data[0] >> 16) & 0x0001) ? 0x0800 : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? 0x1000 : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (170 <= status->triggerLeft) {
        status->button |= 0x0040;
    }
    if (170 <= status->triggerRight) {
        status->button |= 0x0020;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0080) ? 0x0100 : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? 0x0200 : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? 0x0400 : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? 0x0800 : 0;
    status->button |= ((data[0] >> 16) & 0x0200) ? 0x1000 : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (170 <= status->triggerLeft) {
        status->button |= 0x0040;
    }
    if (170 <= status->triggerRight) {
        status->button |= 0x0020;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

static inline s8 ClampS8(s8 var, s8 org) {
    if (0 < org) {
        s8 min = (s8)(-128 + org);
        if (var < min)
            var = min;
    } else if (org < 0) {
        s8 max = (s8)(127 + org);
        if (max < var)
            var = max;
    }
    return var -= org;
}

static inline u8 ClampU8(u8 var, u8 org) {
    if (var < org)
        var = org;
    return var -= org;
}


void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);

void PADSetAnalogMode(u32 mode);

BOOL OnReset_Pad(BOOL final);

void SamplingHandler_Pad(__OSInterrupt interrupt, OSContext *context);

PADSamplingCallback PADSetSamplingCallback_Pad(PADSamplingCallback callback);

BOOL __PADDisableRecalibration(BOOL disable);

AIDCallback fn_8001DF00(AIDCallback callback);

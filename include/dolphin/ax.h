#ifndef DOLPHIN_AX_H
#define DOLPHIN_AX_H

/* Dolphin SDK AX voice library (ax.a). The parameter blocks are shared with the DSP, so they
 * keep retail's 32-bit layout on every target. */

#include "types.h"
#include "layout_check.h"
#include "mmu_addr.h"
#include "dolphin/ax_profile.h"

typedef struct AXPBMIX {
    u16 vL, vDeltaL, vR, vDeltaR;
    u16 vAuxAL, vDeltaAuxAL, vAuxAR, vDeltaAuxAR;
    u16 vAuxBL, vDeltaAuxBL, vAuxBR, vDeltaAuxBR;
    u16 vAuxBS, vDeltaAuxBS, vS, vDeltaS;
    u16 vAuxAS, vDeltaAuxAS;
} AXPBMIX;

typedef struct AXPBITD {
    u16 flag, bufferHi, bufferLo, shiftL, shiftR;
    u16 targetShiftL, targetShiftR;
} AXPBITD;

typedef struct AXPBUPDATE {
    u16 updNum[5];
    u16 dataHi, dataLo;
} AXPBUPDATE;

typedef struct AXPBDPOP {
    s16 aL, aAuxAL, aAuxBL, aR, aAuxAR, aAuxBR, aS, aAuxAS, aAuxBS;
} AXPBDPOP;

typedef struct AXPBVE {
    u16 currentVolume;
    s16 currentDelta;
} AXPBVE;

typedef struct AXPBFIR {
    u16 numCoefs, coefsHi, coefsLo;
} AXPBFIR;

typedef struct AXPBADDR {
    u16 loopFlag, format;
    u16 loopAddressHi, loopAddressLo;
    u16 endAddressHi, endAddressLo;
    u16 currentAddressHi, currentAddressLo;
} AXPBADDR;

typedef struct AXPBADPCM {
    u16 a[8][2];
    u16 gain, pred_scale, yn1, yn2;
} AXPBADPCM;

typedef struct AXPBSRC {
    u16 ratioHi, ratioLo, currentAddressFrac;
    u16 last_samples[4];
} AXPBSRC;

typedef struct AXPBADPCMLOOP {
    u16 loop_pred_scale, loop_yn1, loop_yn2;
} AXPBADPCMLOOP;

typedef struct AXPBLPF {
    u16 on, yn1, a0, b0;
} AXPBLPF;

typedef struct AXPB {
    u16 nextHi, nextLo, currHi, currLo;
    u16 srcSelect, coefSelect, mixerCtrl, state, type;
    AXPBMIX mix;
    AXPBITD itd;
    AXPBUPDATE update;
    AXPBDPOP dpop;
    AXPBVE ve;
    AXPBFIR fir;
    AXPBADDR addr;
    AXPBADPCM adpcm;
    AXPBSRC src;
    AXPBADPCMLOOP adpcmLoop;
    AXPBLPF lpf;
#ifdef VERSION_GFZP01
    /* PAL: the parameter block is 0xF4 bytes (table stride 0xEC -> 0xF4, AXVPB 0x224 -> 0x22C) */
    u16 pad[25];
#else
    u16 pad[21];
#endif
} AXPB;

CHECK_OFFSET_FIXED(AXPB, state, 0xE);
CHECK_OFFSET_FIXED(AXPB, addr, 0x6E);
#ifdef VERSION_GFZP01
CHECK_SIZE_FIXED(AXPB, 0xF4);
#else
CHECK_SIZE_FIXED(AXPB, 0xEC);
#endif

typedef void (*AXVoiceCallback)(void *voice);

/* Voice parameter block. Its pointer members are 32-bit words outside MWCC so that the retail
 * layout (read by offset in sasnd: state at 0x146, user context at word 5) holds on every
 * target; nothing outside the AX library follows them. */
typedef struct _AXVPB {
#ifdef __MWERKS__
    struct _AXVPB *next;
    struct _AXVPB *prev;
    struct _AXVPB *next1;
#else
    u32 next;
    u32 prev;
    u32 next1;
#endif
    u32 priority;
#ifdef __MWERKS__
    AXVoiceCallback callback;
#else
    u32 callback;
#endif
    u32 userContext;
    u32 index;
    u32 sync;
    u32 depop;
    u32 updateMS;
    u32 updateCounter;
    u32 updateTotal;
#ifdef __MWERKS__
    u16 *updateWrite;
#else
    u32 updateWrite;
#endif
    u16 updateData[128];
#ifdef __MWERKS__
    void *itdBuffer;
#else
    u32 itdBuffer;
#endif
    AXPB pb;
} AXVPB;

CHECK_OFFSET_FIXED(AXVPB, userContext, 0x14);
CHECK_OFFSET_FIXED(AXVPB, index, 0x18);
CHECK_OFFSET_FIXED(AXVPB, updateData, 0x34);
CHECK_OFFSET_FIXED(AXVPB, pb, 0x138);
CHECK_OFFSET_FIXED(AXVPB, pb.state, 0x146);
#ifdef VERSION_GFZP01
CHECK_SIZE_FIXED(AXVPB, 0x22C);
#else
CHECK_SIZE_FIXED(AXVPB, 0x224);
#endif

/* The CPU-side links of a voice (next, prev, next1, callback, updateWrite, itdBuffer) are the
 * 32-bit words retail stores; the port's sasnd/AX layer reads this block by offset, so they stay
 * words on a 64-bit host and go through the MMU handle table. Under MWCC they are the pointers
 * themselves. The table lbl_80164D60+0x8B00 holds 0x40 of these, 0x224 bytes apart. */
#ifdef __MWERKS__
#define AXVPB_LINK(field) (field)
#define AXVPB_LINK_SET(field, vpb) ((field) = (vpb))
#define AXVPB_CALLBACK(field) (field)
#define AXVPB_CALLBACK_SET(field, fn) ((field) = (fn))
#define AXVPB_BUF_SET(field, buf) ((field) = (buf))
#else
#define AXVPB_LINK(field) ((struct _AXVPB *)FZGX_MMU_ADDR(field))
#define AXVPB_LINK_SET(field, vpb) ((field) = FZGX_MMU_HANDLE(vpb))
#define AXVPB_CALLBACK(field) ((AXVoiceCallback)FZGX_MMU_ADDR(field))
#define AXVPB_CALLBACK_SET(field, fn) ((field) = FZGX_MMU_HANDLE((const void *)(fn)))
#define AXVPB_BUF_SET(field, buf) ((field) = FZGX_MMU_HANDLE(buf))
#endif

CHECK_SIZE_FIXED(AXPROFILE, 0x38);

typedef void (*AXCallback)(void);
/* data points at the three 32-bit sample buffers (left, right, surround) of one aux frame. */
typedef void (*AXAuxCallback)(void *data, void *context);

/* Retail symbols of the AX entry points this tree calls by name. */
void fn_80022014(AXCallback callback);
void fn_800211E0(AXAuxCallback callback, void *context);
void fn_800211EC(AXAuxCallback callback, void *context);
void fn_8002361C(AXPROFILE *profile, u32 maxProfiles);
#define AXRegisterCallback fn_80022014
#define AXRegisterAuxACallback fn_800211E0
#define AXRegisterAuxBCallback fn_800211EC
#define AXInitProfile fn_8002361C

#endif

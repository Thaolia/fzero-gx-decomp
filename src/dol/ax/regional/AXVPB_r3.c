/* PAL (GFZP01) sub-range fragment of dol/ax/AXVPB.c: the USA source without the functions PAL compiles differently or that need a device (fn_800224E4, fn_800224EC, fn_80022BF4, fn_80022E5C, fn_80022E68, fn_80022EA4). USA does not build this file. */
#include "dolphin/hw_regs.h"
#include "types.h"
#include "fzgx_endian.h"
#include "fzgx_interior.h"
#include "dolphin/ax.h"

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL);
extern u16 lbl_80164D60[35328];
extern u32 lbl_801A6B60;
extern u32 lbl_801A6B64;
extern u32 lbl_801A6B68;
extern void DCFlushRange(void *, u32);
extern void DCInvalidateRange(void *, u32);


u32 fn_800224E4(void);

struct fn_800224EC_Arg0 {
    u8 pad_0[0x18];
    u32 unk_18;
    u32 unk_1C;
    u8 pad_20[0x8];
    u32 unk_28;
};

void fn_800224EC(struct fn_800224EC_Arg0 *arg0);

struct Sig_fn_80022450_fn_80022450_Arg0 {
    u8 pad_0[0x52];
    s16 unk_52, unk_54, unk_56, unk_58, unk_5A, unk_5C, unk_5E, unk_60, unk_62;
};
struct Sig_fn_800209FC_fn_800209FC_Arg0 {
    u8 pad_0[8];
    u32 unk_8;
};
struct Table54 { u8 pad[0x54]; u32 value; };
struct Table14 { u8 pad[0x14]; u32 value; };

extern u8 lbl_80124710[];
extern uptr fn_800207E8(u32);
extern u32 fn_800211F8(void);
extern void fn_80022450(struct Sig_fn_80022450_fn_80022450_Arg0 *);
extern void fn_800209FC(struct Sig_fn_800209FC_fn_800209FC_Arg0 *);
#pragma opt_propagation off
#pragma opt_lifetimes off
void fn_80022BF4(u32 arg0);
#pragma opt_lifetimes reset

#pragma opt_propagation reset
#pragma opt_lifetimes reset

AXPB *fn_80022E5C(void);

void fn_80022E68(AXVPB *arg0);

/* one 0xEC-byte parameter block of the table at lbl_80164D60 is the AXPB the DSP reads, and one
   0x224-byte entry of the table at lbl_80164D60+0x8B00 is the AXVPB (dolphin/ax.h) that owns it */
typedef AXPB fn_80022EA4_Block;
typedef AXVPB fn_80022EA4_Entry;

/* lbl_80164D60 is four tables that the retail TU defined, so MWCC addresses them off one section base:
 * 0x40 blocks of 0xEC bytes, 0x40 buffers of 0x40 and of 0x100 bytes, then 0x40 entries of 0x224 bytes */
#ifdef __MWERKS__
fn_80022EA4_Block fzgx_obj_lbl_80164D60[0x40];
u8 fzgx_obj_lbl_80164D60__fzgx_offset_3B00[0x40][0x40];
u8 fzgx_obj_lbl_80164D60__fzgx_offset_4B00[0x40][0x100];
fn_80022EA4_Entry fzgx_obj_lbl_80164D60__fzgx_offset_8B00[0x40];
#else
/* the tables are views of lbl_80164D60, which the other AX code reads and writes */
FZGX_OWNER(lbl_80164D60);
#define fzgx_obj_lbl_80164D60 (*(fn_80022EA4_Block (*)[0x40])(lbl_80164D60__fzgx_owner + 0x0))
#define fzgx_obj_lbl_80164D60__fzgx_offset_3B00 (*(u8 (*)[0x40][0x40])(lbl_80164D60__fzgx_owner + 0x3B00))
#define fzgx_obj_lbl_80164D60__fzgx_offset_4B00 (*(u8 (*)[0x40][0x100])(lbl_80164D60__fzgx_owner + 0x4B00))
#define fzgx_obj_lbl_80164D60__fzgx_offset_8B00 (*(fn_80022EA4_Entry (*)[0x40])(lbl_80164D60__fzgx_owner + 0x8B00))
#endif

#pragma section code_type ".fzgxpool"
static void layout____bss_0(void) {
    volatile unsigned char sink; // fzgx-allow: S2 discarded layout primer
    sink = *(unsigned char *)&fzgx_obj_lbl_80164D60;
    sink = *(unsigned char *)&fzgx_obj_lbl_80164D60__fzgx_offset_3B00;
    sink = *(unsigned char *)&fzgx_obj_lbl_80164D60__fzgx_offset_4B00;
    sink = *(unsigned char *)&fzgx_obj_lbl_80164D60__fzgx_offset_8B00;
}
#pragma section code_type ".text"

extern void fn_800209DC(fn_80022EA4_Entry *entry);
/* fn_80022E68, which retail inlines here */
static inline void fn_80022E68_inline(fn_80022EA4_Entry *entry) {
    entry->pb.state = 0;
    entry->pb.itd.flag = 0;
    entry->sync = 164;
    entry->updateCounter = 0;
    entry->updateMS = 0;
    AXVPB_BUF_SET(entry->updateWrite, entry->updateData);
    entry->pb.update.updNum[4] = 0;
    entry->pb.update.updNum[3] = 0;
    entry->pb.update.updNum[2] = 0;
    entry->pb.update.updNum[1] = 0;
    entry->pb.update.updNum[0] = 0;
}

void fn_80022EA4(void);

// fn_800230A0: empty in retail (single blr).
void fn_800230A0(void) {
}

void fn_800230A4(AXVPB *arg0, s32 arg1) {
    s32 temp_r3;
    void *temp_r4;

    temp_r3 = OSDisableInterrupts();
    temp_r4 = ((u8 *)(arg0) + 0x138);
    switch (arg1) {                                 /* irregular */
    case 0:
        (*(s16 *)((u8 *)(temp_r4) + 8)) = 2;
        break;
    case 1:
        (*(s16 *)((u8 *)(temp_r4) + 8)) = 1;
        break;
    case 2:
        (*(s16 *)((u8 *)(temp_r4) + 8)) = 0;
        (*(s16 *)((u8 *)(temp_r4) + 10)) = 0;
        break;
    case 3:
        (*(s16 *)((u8 *)(temp_r4) + 8)) = 0;
        (*(s16 *)((u8 *)(temp_r4) + 10)) = 1;
        break;
    case 4:
        (*(s16 *)((u8 *)(temp_r4) + 8)) = 0;
        (*(s16 *)((u8 *)(temp_r4) + 10)) = 2;
        break;
    }
    (*(s32 *)((u8 *)(arg0) + 28)) = ((*(s32 *)((u8 *)(arg0) + 28)) | 1);
    OSRestoreInterrupts(temp_r3);
}

void fn_80023168(AXVPB *state, u16 value) {
    u32 level = OSDisableInterrupts();

    state->pb.state = value;
    state->sync |= 4;
    if (value == 0) {
        state->depop = 1;
    }

    OSRestoreInterrupts(level);
}

void fn_800231C4(AXVPB *work) {
    u32 interrupts = OSDisableInterrupts();
    work->pb.itd.flag = 1;
    work->pb.itd.targetShiftR = 0;
    work->pb.itd.targetShiftL = 0;
    work->pb.itd.shiftR = 0;
    work->pb.itd.shiftL = 0;
    work->sync = work->sync & ~0x40;
    work->sync = work->sync | 0x20;
    OSRestoreInterrupts(interrupts);
}

void fn_80023228(AXVPB *work, s16 field_178, s16 field_17a) {
    u32 interrupts;
    interrupts = OSDisableInterrupts();
    work->pb.itd.targetShiftL = field_178;
    work->pb.itd.targetShiftR = field_17a;
    work->sync = work->sync | 0x40;
    OSRestoreInterrupts(interrupts);
}

/* The ADPCM block's gain and predictor/scale halfwords as one word: gain in the high half on the
   console; outside MWCC the halfwords are host-order members of the parameter block. */
#ifdef __MWERKS__
#define AXVPB_GAIN_PRED(p, gain) (*(u32 *)(p) = (u32)(gain) << 16)
#else
#define AXVPB_GAIN_PRED(p, gain) (*(u16 *)(p) = (gain), *(u16 *)((u8 *)(p) + 2) = 0)
#endif

void fn_80023284(AXVPB *work, u8 *src) {
    BOOL old;
    u8 *dst;
    dst = (u8 *)work + 0x1a6;
    old = OSDisableInterrupts();

    *(u32 *)(dst + 0x0) = *(u32 *)(src + 0x0);
    *(u32 *)(dst + 0x4) = *(u32 *)(src + 0x4);
    *(u32 *)(dst + 0x8) = *(u32 *)(src + 0x8);
    *(u32 *)(dst + 0xc) = *(u32 *)(src + 0xc);

    switch (*(u16 *)(src + 2)) {
    case 0:
        break;
    case 10:
        *(u32 *)(dst + 0x10) = 0;
        *(u32 *)(dst + 0x14) = 0;
        *(u32 *)(dst + 0x18) = 0;
        *(u32 *)(dst + 0x1c) = 0;
        *(u32 *)(dst + 0x20) = 0;
        *(u32 *)(dst + 0x24) = 0;
        *(u32 *)(dst + 0x28) = 0;
        *(u32 *)(dst + 0x2c) = 0;
        AXVPB_GAIN_PRED(dst + 0x30, 0x0800);
        *(u32 *)(dst + 0x34) = 0;
        break;
    case 25:
        *(u32 *)(dst + 0x10) = 0;
        *(u32 *)(dst + 0x14) = 0;
        *(u32 *)(dst + 0x18) = 0;
        *(u32 *)(dst + 0x1c) = 0;
        *(u32 *)(dst + 0x20) = 0;
        *(u32 *)(dst + 0x24) = 0;
        *(u32 *)(dst + 0x28) = 0;
        *(u32 *)(dst + 0x2c) = 0;
        AXVPB_GAIN_PRED(dst + 0x30, 0x0100);
        *(u32 *)(dst + 0x34) = 0;
        break;
    }

    work->sync = work->sync & 0xFFFE1FFF;
    work->sync = (work->sync | 0x20000) | 0x1000;
    OSRestoreInterrupts(old);
}

void fn_80023394(uptr arg0, uptr arg1) {
    BOOL level;
    u32 *v0;
    u32 *v1;

    v0 = (u32 *)(arg0 + 438);
    v1 = (u32 *)arg1;
    level = OSDisableInterrupts();
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
    v0[4] = v1[4];
    v0[5] = v1[5];
    v0[6] = v1[6];
    v0[7] = v1[7];
    v0[8] = v1[8];
    v0[9] = v1[9];
    *(u32 *)((u8 *)arg0 + 28) |= 0x20000;
    OSRestoreInterrupts(level);
}

void fn_80023438(void *arg0, void *arg1) {
    BOOL level;
    sptr v0;
    uptr v2;
    sptr v1;
    v0 = (sptr)arg1;
    v1 = (sptr)arg0;
    v2 = (v1 + 478);
    level = OSDisableInterrupts();
    *(u16 *)((u8 *)v2 + 0) = *(u16 *)((u8 *)v0 + 0);
    *(u16 *)((u8 *)v2 + 2) = *(u16 *)((u8 *)v0 + 2);
    *(u16 *)((u8 *)v2 + 4) = *(u16 *)((u8 *)v0 + 4);
    *(u16 *)((u8 *)v2 + 6) = *(u16 *)((u8 *)v0 + 6);
    *(u16 *)((u8 *)v2 + 8) = *(u16 *)((u8 *)v0 + 8);
    *(u16 *)((u8 *)v2 + 10) = *(u16 *)((u8 *)v0 + 10);
    *(u16 *)((u8 *)v2 + 12) = *(u16 *)((u8 *)v0 + 12);
    *(u32 *)((u8 *)v1 + 28) = (*(u32 *)((u8 *)v1 + 28) & 0xFFF7FFFF);
    *(u32 *)((u8 *)v1 + 28) = (*(u32 *)((u8 *)v1 + 28) | 0x40000);
    OSRestoreInterrupts(level);
}

extern f32 lbl_801A6F78[2];
extern u32 __cvt_fp2unsigned(f64 value);
typedef struct Fn800234D0State {
    u8 pad_000[0x1c];
    u32 flags;
    u8 pad_020[0x1be];
    u16 value_high;
    u16 value_low;
} Fn800234D0State;

void fn_800234D0(Fn800234D0State *state, f32 value) {
    f32 scaled;
    u32 value_high;
    u32 value_low;
    u32 level;

    level = OSDisableInterrupts();
    scaled = lbl_801A6F78[0] * value;
    value_high = __cvt_fp2unsigned(scaled);
    value_low = __cvt_fp2unsigned(scaled);
    if (value_low > 0x40000) {
        value_high = 0x40000;
    }
    state->value_high = (value_high >> 16);
    state->value_low = value_high;
    state->flags |= 0x80000;
    OSRestoreInterrupts(level);
}

void fn_80023568(void *arg0, void *arg1) {
    BOOL level;
    sptr v0;
    uptr v2;
    sptr v1;
    v0 = (sptr)arg1;
    v1 = (sptr)arg0;
    v2 = (v1 + 492);
    level = OSDisableInterrupts();
    *(u16 *)((u8 *)v2 + 0) = *(u16 *)((u8 *)v0 + 0);
    *(u16 *)((u8 *)v2 + 2) = *(u16 *)((u8 *)v0 + 2);
    *(u16 *)((u8 *)v2 + 4) = *(u16 *)((u8 *)v0 + 4);
    *(u32 *)((u8 *)v1 + 28) = (*(u32 *)((u8 *)v1 + 28) | 0x100000);
    OSRestoreInterrupts(level);
}

#ifndef __MWERKS__
/* Host definition of PAL's AXSetVoiceLpf (retail: the asm of the next auto unit, linked under MWCC; USA has no such function): copies the four
 * halfwords of the filter into the voice's parameter block and flags the block for the next AX update, with interrupts off. The
 * filter arrives in host byte order, as the voice's own parameter block is. */
CHECK_OFFSET_FIXED(AXVPB, sync, 0x1C);
CHECK_OFFSET_FIXED(AXVPB, pb.lpf, 0x1F2);

void fn_8002424C(AXVPB *voice, const AXPBLPF *lpf) {
    BOOL level;

    level = OSDisableInterrupts();
    voice->pb.lpf.on = lpf->on;
    voice->pb.lpf.yn1 = lpf->yn1;
    voice->pb.lpf.a0 = lpf->a0;
    voice->pb.lpf.b0 = lpf->b0;
    voice->sync |= 0x200000;
    OSRestoreInterrupts(level);
}
#endif

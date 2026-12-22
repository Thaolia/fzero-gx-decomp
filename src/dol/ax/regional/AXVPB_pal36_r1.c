/* PAL (GFZP01) sub-range fragment of dol/ax/AXVPB.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include "dolphin/hw_regs.h"
#include "types.h"
#include "fzgx_endian.h"
#include "fzgx_interior.h"
#include "dolphin/ax.h"

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's table (retail lbl_801679E0) is 0x40 AXPB of 0xF4 bytes, 0x40 buffers of 0x40 and of 0x100 bytes and 0x40 AXVPB of 0x22C bytes: 0x11800 bytes,
 * 0x400 more than the USA object (35328 u16) that the port would link from its USA fallback member; fn_80022EA4 stores into all of it (M-168 class) */
u16 lbl_80164D60[0x11800 / 2] __attribute__((aligned(8), nocommon));
#else
extern u16 lbl_80164D60[35328];
#endif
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

void fn_80022E68(AXVPB *arg0) {
    arg0->pb.state = 0;
    arg0->pb.itd.flag = 0;
    arg0->sync = 164;
    arg0->updateCounter = 0;
    arg0->updateMS = 0;
    AXVPB_BUF_SET(arg0->updateWrite, arg0->updateData);
    arg0->pb.update.updNum[4] = 0;
    arg0->pb.update.updNum[3] = 0;
    arg0->pb.update.updNum[2] = 0;
    arg0->pb.update.updNum[1] = 0;
    arg0->pb.update.updNum[0] = 0;
    arg0->pb.lpf.on = 0;
}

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
/* the tables are views of lbl_80164D60, which the other AX code reads and writes; PAL's AXPB is 0xF4 bytes (ax.h), so the tables follow at 0x3D00, 0x4D00 and
 * 0x8D00 (PAL retail fn_80023B18 zeroes 0x3D00 bytes at the base, 0x1000 at +0x3D00 and 0x8B00 at +0x8D00); the offsets in the names are USA's */
FZGX_OWNER(lbl_80164D60);
#define fzgx_obj_lbl_80164D60 (*(fn_80022EA4_Block (*)[0x40])(lbl_80164D60__fzgx_owner + 0x0))
#define fzgx_obj_lbl_80164D60__fzgx_offset_3B00 (*(u8 (*)[0x40][0x40])(lbl_80164D60__fzgx_owner + 0x3D00))
#define fzgx_obj_lbl_80164D60__fzgx_offset_4B00 (*(u8 (*)[0x40][0x100])(lbl_80164D60__fzgx_owner + 0x4D00))
#define fzgx_obj_lbl_80164D60__fzgx_offset_8B00 (*(fn_80022EA4_Entry (*)[0x40])(lbl_80164D60__fzgx_owner + 0x8D00))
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
    entry->pb.lpf.on = 0;
}

void fn_80022EA4(void) {
    u32 i;
    s32 j;
    fn_80022EA4_Block *block;
    u8 *buf40;
    u8 *buf100;
    fn_80022EA4_Entry *entry;

    lbl_801A6B60 = OS_BUS_CLOCK / 400;
    lbl_801A6B64 = 0;

    /* a signed index gives retail's eight-store unrolled loops */
    for (j = 0; j < sizeof(fzgx_obj_lbl_80164D60) / 4; j++) {
        ((u32 *)fzgx_obj_lbl_80164D60)[j] = 0;
    }
    for (j = 0; j < sizeof(fzgx_obj_lbl_80164D60__fzgx_offset_3B00) / 4; j++) {
        ((u32 *)fzgx_obj_lbl_80164D60__fzgx_offset_3B00)[j] = 0;
    }
    for (j = 0; j < sizeof(fzgx_obj_lbl_80164D60__fzgx_offset_8B00) / 4; j++) {
        ((u32 *)fzgx_obj_lbl_80164D60__fzgx_offset_8B00)[j] = 0;
    }

    for (i = 0; i < 0x40; i++) {
        block = &fzgx_obj_lbl_80164D60[i];
        buf40 = fzgx_obj_lbl_80164D60__fzgx_offset_3B00[i];
        buf100 = fzgx_obj_lbl_80164D60__fzgx_offset_4B00[i];
        entry = &fzgx_obj_lbl_80164D60__fzgx_offset_8B00[i];

        entry->index = i;
        AXVPB_BUF_SET(entry->updateWrite, entry->updateData);
        AXVPB_BUF_SET(entry->itdBuffer, buf40);
        fn_80022E68_inline(entry);

        /* the blocks form a chain: each holds the next one's address as two halves, the last holds 0;
           the halves are DSP-visible 32-bit addresses, so they come from the MMU handle of the block */
        if (i == 0x3F) {
            entry->pb.nextHi = entry->pb.nextLo = block->nextHi = block->nextLo = 0;
        } else {
            entry->pb.nextHi = FZGX_MMU_HANDLE(block + 1) >> 16;
            entry->pb.nextLo = FZGX_MMU_HANDLE(block + 1);
            block->nextHi = FZGX_MMU_HANDLE(block + 1) >> 16;
            block->nextLo = FZGX_MMU_HANDLE(block + 1);
        }
        entry->pb.currHi = FZGX_MMU_HANDLE(block) >> 16;
        entry->pb.currLo = FZGX_MMU_HANDLE(block);
        block->currHi = FZGX_MMU_HANDLE(block) >> 16;
        block->currLo = FZGX_MMU_HANDLE(block);
        entry->pb.itd.bufferHi = FZGX_MMU_HANDLE(buf40) >> 16;
        entry->pb.itd.bufferLo = FZGX_MMU_HANDLE(buf40);
        block->itd.bufferHi = FZGX_MMU_HANDLE(buf40) >> 16;
        block->itd.bufferLo = FZGX_MMU_HANDLE(buf40);
        entry->pb.update.dataHi = FZGX_MMU_HANDLE(buf100) >> 16;
        entry->pb.update.dataLo = FZGX_MMU_HANDLE(buf100);
        block->update.dataHi = FZGX_MMU_HANDLE(buf100) >> 16;
        block->update.dataLo = FZGX_MMU_HANDLE(buf100);
        entry->priority = 1;
        fn_800209DC(entry);
    }
    DCFlushRange(fzgx_obj_lbl_80164D60, sizeof(fzgx_obj_lbl_80164D60));
}

// fn_800230A0: empty in retail (single blr).
void fn_800230A0(void);

void fn_800230A4(AXVPB *arg0, s32 arg1);

void fn_80023168(AXVPB *state, u16 value);

void fn_800231C4(AXVPB *work);

void fn_80023228(AXVPB *work, s16 field_178, s16 field_17a);

/* The ADPCM block's gain and predictor/scale halfwords as one word: gain in the high half on the
   console; outside MWCC the halfwords are host-order members of the parameter block. */
#ifdef __MWERKS__
#define AXVPB_GAIN_PRED(p, gain) (*(u32 *)(p) = (u32)(gain) << 16)
#else
#define AXVPB_GAIN_PRED(p, gain) (*(u16 *)(p) = (gain), *(u16 *)((u8 *)(p) + 2) = 0)
#endif

void fn_80023284(AXVPB *work, u8 *src);

void fn_80023394(uptr arg0, uptr arg1);

void fn_80023438(void *arg0, void *arg1);

extern f32 lbl_801A6F78[2];
extern u32 __cvt_fp2unsigned(f64 value);
typedef struct Fn800234D0State {
    u8 pad_000[0x1c];
    u32 flags;
    u8 pad_020[0x1be];
    u16 value_high;
    u16 value_low;
} Fn800234D0State;

void fn_800234D0(Fn800234D0State *state, f32 value);

void fn_80023568(void *arg0, void *arg1);

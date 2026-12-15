/* PAL (GFZP01) sub-range fragment of dol/ax/AXVPB.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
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

void fn_800224EC(struct fn_800224EC_Arg0 *arg0) {
    void *v2;
    u32 v1;
    uptr v0;
    u8 *base;
    u32 v4;
    u32 *v5;
    u32 *v6;
    u32 v8;
    u32 *v18;
    u32 *v19;
    u32 v20;
    u32 v22;

    base = (u8 *)lbl_80164D60;
    lbl_801A6B68++;
    v0 = (uptr)arg0 + 312;
    v2 = base + arg0->unk_18 * 244;
    v1 = arg0->unk_1C;
    if (v1 == 0) {
    *(u16 *)((u8 *)v0 + 14) = *(u16 *)((u8 *)v2 + 14);
    *(u16 *)((u8 *)v0 + 100) = *(u16 *)((u8 *)v2 + 100);
    *(u16 *)((u8 *)v0 + 122) = *(u16 *)((u8 *)v2 + 122);
    *(u16 *)((u8 *)v0 + 124) = *(u16 *)((u8 *)v2 + 124);
        return;
    }
    if ((v1 & 0x80000000) != 0) {
        *(u32 *)((u8 *)v2 + 0) = *(u32 *)((u8 *)v0 + 0);
        *(u32 *)((u8 *)v2 + 4) = *(u32 *)((u8 *)v0 + 4);
        *(u32 *)((u8 *)v2 + 8) = *(u32 *)((u8 *)v0 + 8);
        *(u32 *)((u8 *)v2 + 12) = *(u32 *)((u8 *)v0 + 12);
        *(u32 *)((u8 *)v2 + 16) = *(u32 *)((u8 *)v0 + 16);
        *(u32 *)((u8 *)v2 + 20) = *(u32 *)((u8 *)v0 + 20);
        *(u32 *)((u8 *)v2 + 24) = *(u32 *)((u8 *)v0 + 24);
        *(u32 *)((u8 *)v2 + 28) = *(u32 *)((u8 *)v0 + 28);
        *(u32 *)((u8 *)v2 + 32) = *(u32 *)((u8 *)v0 + 32);
        *(u32 *)((u8 *)v2 + 36) = *(u32 *)((u8 *)v0 + 36);
        *(u32 *)((u8 *)v2 + 40) = *(u32 *)((u8 *)v0 + 40);
        *(u32 *)((u8 *)v2 + 44) = *(u32 *)((u8 *)v0 + 44);
        *(u32 *)((u8 *)v2 + 48) = *(u32 *)((u8 *)v0 + 48);
        *(u32 *)((u8 *)v2 + 52) = *(u32 *)((u8 *)v0 + 52);
        *(u32 *)((u8 *)v2 + 56) = *(u32 *)((u8 *)v0 + 56);
        *(u32 *)((u8 *)v2 + 60) = *(u32 *)((u8 *)v0 + 60);
        *(u32 *)((u8 *)v2 + 64) = *(u32 *)((u8 *)v0 + 64);
        *(u32 *)((u8 *)v2 + 68) = *(u32 *)((u8 *)v0 + 68);
        *(u32 *)((u8 *)v2 + 72) = *(u32 *)((u8 *)v0 + 72);
        *(u32 *)((u8 *)v2 + 76) = *(u32 *)((u8 *)v0 + 76);
        *(u32 *)((u8 *)v2 + 80) = *(u32 *)((u8 *)v0 + 80);
        *(u32 *)((u8 *)v2 + 84) = *(u32 *)((u8 *)v0 + 84);
        *(u32 *)((u8 *)v2 + 88) = *(u32 *)((u8 *)v0 + 88);
        *(u32 *)((u8 *)v2 + 92) = *(u32 *)((u8 *)v0 + 92);
        *(u32 *)((u8 *)v2 + 96) = *(u32 *)((u8 *)v0 + 96);
        *(u32 *)((u8 *)v2 + 100) = *(u32 *)((u8 *)v0 + 100);
        *(u32 *)((u8 *)v2 + 104) = *(u32 *)((u8 *)v0 + 104);
        *(u32 *)((u8 *)v2 + 108) = *(u32 *)((u8 *)v0 + 108);
        *(u32 *)((u8 *)v2 + 112) = *(u32 *)((u8 *)v0 + 112);
        *(u32 *)((u8 *)v2 + 116) = *(u32 *)((u8 *)v0 + 116);
        *(u32 *)((u8 *)v2 + 120) = *(u32 *)((u8 *)v0 + 120);
        *(u32 *)((u8 *)v2 + 124) = *(u32 *)((u8 *)v0 + 124);
        *(u32 *)((u8 *)v2 + 128) = *(u32 *)((u8 *)v0 + 128);
        *(u32 *)((u8 *)v2 + 132) = *(u32 *)((u8 *)v0 + 132);
        *(u32 *)((u8 *)v2 + 136) = *(u32 *)((u8 *)v0 + 136);
        *(u32 *)((u8 *)v2 + 140) = *(u32 *)((u8 *)v0 + 140);
        *(u32 *)((u8 *)v2 + 144) = *(u32 *)((u8 *)v0 + 144);
        *(u32 *)((u8 *)v2 + 148) = *(u32 *)((u8 *)v0 + 148);
        *(u32 *)((u8 *)v2 + 152) = *(u32 *)((u8 *)v0 + 152);
        *(u32 *)((u8 *)v2 + 156) = *(u32 *)((u8 *)v0 + 156);
        *(u32 *)((u8 *)v2 + 160) = *(u32 *)((u8 *)v0 + 160);
        *(u32 *)((u8 *)v2 + 164) = *(u32 *)((u8 *)v0 + 164);
        *(u32 *)((u8 *)v2 + 168) = *(u32 *)((u8 *)v0 + 168);
        *(u32 *)((u8 *)v2 + 172) = *(u32 *)((u8 *)v0 + 172);
        *(u32 *)((u8 *)v2 + 176) = *(u32 *)((u8 *)v0 + 176);
        *(u32 *)((u8 *)v2 + 180) = *(u32 *)((u8 *)v0 + 180);
        *(u32 *)((u8 *)v2 + 184) = *(u32 *)((u8 *)v0 + 184);
        *(u32 *)((u8 *)v2 + 188) = *(u32 *)((u8 *)v0 + 188);
        *(u32 *)((u8 *)v2 + 192) = *(u32 *)((u8 *)v0 + 192);
        *(u32 *)((u8 *)v2 + 196) = *(u32 *)((u8 *)v0 + 196);
        *(u32 *)((u8 *)v2 + 200) = *(u32 *)((u8 *)v0 + 200);
        *(u32 *)((u8 *)v2 + 204) = *(u32 *)((u8 *)v0 + 204);
        v4 = arg0->unk_28;
        if (v4 == 0) { return; }
        v5 = (u32 *)((u8 *)arg0 + 52);
        v6 = (u32 *)(base + (arg0->unk_18 << 8));
        v6 += 4928;
        for (v8 = v4; v8 != 0; v8--) {
            *v5++ = *v6++;
        }
        return;
    }
    if ((v1 & 0x1) != 0) {
    *(u16 *)((u8 *)v2 + 8) = *(u16 *)((u8 *)v0 + 8);
    *(u16 *)((u8 *)v2 + 10) = *(u16 *)((u8 *)v0 + 10);
    }
    if ((v1 & 0x2) != 0) {
    *(u16 *)((u8 *)v2 + 12) = *(u16 *)((u8 *)v0 + 12);
    }
    if ((v1 & 0x4) != 0) {
    *(u16 *)((u8 *)v2 + 14) = *(u16 *)((u8 *)v0 + 14);
    } else {
    *(u16 *)((u8 *)v0 + 14) = *(u16 *)((u8 *)v2 + 14);
    }
    if ((v1 & 0x8) != 0) {
    *(u16 *)((u8 *)v2 + 16) = *(u16 *)((u8 *)v0 + 16);
    }
    if ((v1 & 0x10) != 0) {
    *(u16 *)((u8 *)v2 + 18) = *(u16 *)((u8 *)v0 + 18);
    *(u16 *)((u8 *)v2 + 20) = *(u16 *)((u8 *)v0 + 20);
    *(u16 *)((u8 *)v2 + 22) = *(u16 *)((u8 *)v0 + 22);
    *(u16 *)((u8 *)v2 + 24) = *(u16 *)((u8 *)v0 + 24);
    *(u16 *)((u8 *)v2 + 26) = *(u16 *)((u8 *)v0 + 26);
    *(u16 *)((u8 *)v2 + 28) = *(u16 *)((u8 *)v0 + 28);
    *(u16 *)((u8 *)v2 + 30) = *(u16 *)((u8 *)v0 + 30);
    *(u16 *)((u8 *)v2 + 32) = *(u16 *)((u8 *)v0 + 32);
    *(u16 *)((u8 *)v2 + 34) = *(u16 *)((u8 *)v0 + 34);
    *(u16 *)((u8 *)v2 + 36) = *(u16 *)((u8 *)v0 + 36);
    *(u16 *)((u8 *)v2 + 38) = *(u16 *)((u8 *)v0 + 38);
    *(u16 *)((u8 *)v2 + 40) = *(u16 *)((u8 *)v0 + 40);
    *(u16 *)((u8 *)v2 + 42) = *(u16 *)((u8 *)v0 + 42);
    *(u16 *)((u8 *)v2 + 44) = *(u16 *)((u8 *)v0 + 44);
    *(u16 *)((u8 *)v2 + 46) = *(u16 *)((u8 *)v0 + 46);
    *(u16 *)((u8 *)v2 + 48) = *(u16 *)((u8 *)v0 + 48);
    *(u16 *)((u8 *)v2 + 50) = *(u16 *)((u8 *)v0 + 50);
    *(u16 *)((u8 *)v2 + 52) = *(u16 *)((u8 *)v0 + 52);
    }
    if ((v1 & 0x40) != 0) {
    *(u16 *)((u8 *)v2 + 64) = *(u16 *)((u8 *)v0 + 64);
    *(u16 *)((u8 *)v2 + 66) = *(u16 *)((u8 *)v0 + 66);
    } else if ((v1 & 0x20) != 0) {
    *(u16 *)((u8 *)v2 + 54) = *(u16 *)((u8 *)v0 + 54);
    *(u16 *)((u8 *)v2 + 56) = *(u16 *)((u8 *)v0 + 56);
    *(u16 *)((u8 *)v2 + 58) = *(u16 *)((u8 *)v0 + 58);
    *(u16 *)((u8 *)v2 + 60) = *(u16 *)((u8 *)v0 + 60);
    *(u16 *)((u8 *)v2 + 62) = *(u16 *)((u8 *)v0 + 62);
    *(u16 *)((u8 *)v2 + 64) = *(u16 *)((u8 *)v0 + 64);
    *(u16 *)((u8 *)v2 + 66) = *(u16 *)((u8 *)v0 + 66);
        v18 = (u32 *)FZGX_MMU_ADDR(*(u32 *)((u8 *)arg0 + 0x134)); /* AXVPB.itdBuffer, a 32-bit handle */
        v18[0] = 0;
        v18[1] = 0;
        v18[2] = 0;
        v18[3] = 0;
        v18[4] = 0;
        v18[5] = 0;
        v18[6] = 0;
        v18[7] = 0;
        v18[8] = 0;
        v18[9] = 0;
        v18[10] = 0;
        v18[11] = 0;
        v18[12] = 0;
        v18[13] = 0;
        v18[14] = 0;
        v18[15] = 0;
    }
    if ((v1 & 0x80) != 0) {
    *(u16 *)((u8 *)v2 + 68) = *(u16 *)((u8 *)v0 + 68);
    *(u16 *)((u8 *)v2 + 70) = *(u16 *)((u8 *)v0 + 70);
    *(u16 *)((u8 *)v2 + 72) = *(u16 *)((u8 *)v0 + 72);
    *(u16 *)((u8 *)v2 + 74) = *(u16 *)((u8 *)v0 + 74);
    *(u16 *)((u8 *)v2 + 76) = *(u16 *)((u8 *)v0 + 76);
        v20 = arg0->unk_28;
        if (v20 != 0) {
            v19 = (u32 *)((u8 *)arg0 + 52);
            v18 = (u32 *)(base + (arg0->unk_18 << 8));
            v18 += 4928;
            for (v22 = v20; v22 != 0; v22--) {
                *v18++ = *v19++;
            }
        }
    }
    if ((v1 & 0x100) != 0) {
    *(u16 *)((u8 *)v2 + 82) = *(u16 *)((u8 *)v0 + 82);
    *(u16 *)((u8 *)v2 + 84) = *(u16 *)((u8 *)v0 + 84);
    *(u16 *)((u8 *)v2 + 86) = *(u16 *)((u8 *)v0 + 86);
    *(u16 *)((u8 *)v2 + 88) = *(u16 *)((u8 *)v0 + 88);
    *(u16 *)((u8 *)v2 + 90) = *(u16 *)((u8 *)v0 + 90);
    *(u16 *)((u8 *)v2 + 92) = *(u16 *)((u8 *)v0 + 92);
    *(u16 *)((u8 *)v2 + 94) = *(u16 *)((u8 *)v0 + 94);
    *(u16 *)((u8 *)v2 + 96) = *(u16 *)((u8 *)v0 + 96);
    *(u16 *)((u8 *)v2 + 98) = *(u16 *)((u8 *)v0 + 98);
    }
    if ((v1 & 0x400) != 0) {
    *(u16 *)((u8 *)v0 + 100) = *(u16 *)((u8 *)v2 + 100);
        *(s16 *)((u8 *)v2 + 102) = *(s16 *)((u8 *)v0 + 102);
    } else if ((v1 & 0x200) != 0) {
    *(u16 *)((u8 *)v2 + 100) = *(u16 *)((u8 *)v0 + 100);
        *(s16 *)((u8 *)v2 + 102) = *(s16 *)((u8 *)v0 + 102);
    }
    if ((v1 & 0x800) != 0) {
    *(u16 *)((u8 *)v2 + 104) = *(u16 *)((u8 *)v0 + 104);
    *(u16 *)((u8 *)v2 + 106) = *(u16 *)((u8 *)v0 + 106);
    *(u16 *)((u8 *)v2 + 108) = *(u16 *)((u8 *)v0 + 108);
    }
    if ((v1 & 0x1E000) != 0) {
        if ((v1 & 0x2000) != 0) {
    *(u16 *)((u8 *)v2 + 110) = *(u16 *)((u8 *)v0 + 110);
        }
        if ((v1 & 0x4000) != 0) {
            *(u32 *)((u8 *)v2 + 114) = *(u32 *)((u8 *)v0 + 114);
        }
        if ((v1 & 0x8000) != 0) {
            *(u32 *)((u8 *)v2 + 118) = *(u32 *)((u8 *)v0 + 118);
        }
        if ((v1 & 0x10000) != 0) {
            *(u32 *)((u8 *)v2 + 122) = *(u32 *)((u8 *)v0 + 122);
        } else {
            *(u32 *)((u8 *)v0 + 122) = *(u32 *)((u8 *)v2 + 122);
        }
    } else if ((v1 & 0x1000) != 0) {
        *(u32 *)((u8 *)v2 + 110) = *(u32 *)((u8 *)v0 + 110);
        *(u32 *)((u8 *)v2 + 114) = *(u32 *)((u8 *)v0 + 114);
        *(u32 *)((u8 *)v2 + 118) = *(u32 *)((u8 *)v0 + 118);
        *(u32 *)((u8 *)v2 + 122) = *(u32 *)((u8 *)v0 + 122);
    } else {
    *(u16 *)((u8 *)v0 + 122) = *(u16 *)((u8 *)v2 + 122);
    *(u16 *)((u8 *)v0 + 124) = *(u16 *)((u8 *)v2 + 124);
    }
    if ((v1 & 0x20000) != 0) {
        *(u32 *)((u8 *)v2 + 126) = *(u32 *)((u8 *)v0 + 126);
        *(u32 *)((u8 *)v2 + 130) = *(u32 *)((u8 *)v0 + 130);
        *(u32 *)((u8 *)v2 + 134) = *(u32 *)((u8 *)v0 + 134);
        *(u32 *)((u8 *)v2 + 138) = *(u32 *)((u8 *)v0 + 138);
        *(u32 *)((u8 *)v2 + 142) = *(u32 *)((u8 *)v0 + 142);
        *(u32 *)((u8 *)v2 + 146) = *(u32 *)((u8 *)v0 + 146);
        *(u32 *)((u8 *)v2 + 150) = *(u32 *)((u8 *)v0 + 150);
        *(u32 *)((u8 *)v2 + 154) = *(u32 *)((u8 *)v0 + 154);
        *(u32 *)((u8 *)v2 + 158) = *(u32 *)((u8 *)v0 + 158);
        *(u32 *)((u8 *)v2 + 162) = *(u32 *)((u8 *)v0 + 162);
    }
    if ((v1 & 0x80000) != 0) {
    *(u16 *)((u8 *)v2 + 166) = *(u16 *)((u8 *)v0 + 166);
    *(u16 *)((u8 *)v2 + 168) = *(u16 *)((u8 *)v0 + 168);
    } else if ((v1 & 0x40000) != 0) {
    *(u16 *)((u8 *)v2 + 166) = *(u16 *)((u8 *)v0 + 166);
    *(u16 *)((u8 *)v2 + 168) = *(u16 *)((u8 *)v0 + 168);
    *(u16 *)((u8 *)v2 + 170) = *(u16 *)((u8 *)v0 + 170);
    *(u16 *)((u8 *)v2 + 172) = *(u16 *)((u8 *)v0 + 172);
    *(u16 *)((u8 *)v2 + 174) = *(u16 *)((u8 *)v0 + 174);
    *(u16 *)((u8 *)v2 + 176) = *(u16 *)((u8 *)v0 + 176);
    *(u16 *)((u8 *)v2 + 178) = *(u16 *)((u8 *)v0 + 178);
    }
    if ((v1 & 0x100000) != 0) {
    *(u16 *)((u8 *)v2 + 180) = *(u16 *)((u8 *)v0 + 180);
    *(u16 *)((u8 *)v2 + 182) = *(u16 *)((u8 *)v0 + 182);
    *(u16 *)((u8 *)v2 + 184) = *(u16 *)((u8 *)v0 + 184);
    }
    if ((v1 & 0x400000) != 0) {
    *(u16 *)((u8 *)v2 + 190) = *(u16 *)((u8 *)v0 + 190);
    *(u16 *)((u8 *)v2 + 192) = *(u16 *)((u8 *)v0 + 192);
    } else if ((v1 & 0x200000) != 0) {
    *(u16 *)((u8 *)v2 + 186) = *(u16 *)((u8 *)v0 + 186);
    *(u16 *)((u8 *)v2 + 188) = *(u16 *)((u8 *)v0 + 188);
    *(u16 *)((u8 *)v2 + 190) = *(u16 *)((u8 *)v0 + 190);
    *(u16 *)((u8 *)v2 + 192) = *(u16 *)((u8 *)v0 + 192);
    }
}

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
static void layout____bss_0(void);
#pragma section code_type ".text"

extern void fn_800209DC(fn_80022EA4_Entry *entry);
/* fn_80022E68, which retail inlines here */
static inline void fn_80022E68_inline(fn_80022EA4_Entry *entry);

void fn_80022EA4(void);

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

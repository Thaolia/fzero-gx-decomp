#ifndef DOLPHIN_THP_THP_DEC_H
#define DOLPHIN_THP_THP_DEC_H

#include "types.h"
#include "layout_check.h"

/* One Huffman table (0xA8 bytes on PowerPC), built by THPDec_hdr.c and read by THPDec_mcu.c. */
typedef struct ThpHuff {
    u8 *bits;
    s8 *huffsize;
    s32 *huffcode;
    u16 numVals;
    u8 pad_E[0x2];
    u8 *vals;
    u8 pad_14[0x4];
    s32 maxcode[16];
    s32 sentinel;
    s32 pad_5C;
    s32 valptr[16];
    u8 pad_A0[0x4];
    u32 size_len;
} ThpHuff;

/* One image component (0x30 bytes on PowerPC); THPDec_draw.c's ImgComponent views it from w8 on. */
typedef struct ThpComp {
    u8 id;
    u8 h;
    u8 v;
    u8 tq;
    u8 dc;
    u8 ac;
    s16 pred;
    s32 w8;
    s32 hC;
    u8 *buf;
    u8 *dest;
    s32 hs;
    s32 vs;
    s32 blocks;
    s32 hpix;
    s32 rows;
    s32 cols;
} ThpComp;

/* The JPEG decoder context of a THP frame. */
typedef struct JpegDec {
    f32 quant[4][64];
    u8 *ptr;
    u8 *scan;
    u16 width;
    u16 height;
    u16 unk_40C;
    u16 unk_40E;
    u32 unk_410; /* bit buffer of the scan (fn_8003D42C) */
    u32 unk_414;
    u8 validHuffmanTabs;
    u8 validQuantTabs;
    u8 maxH;
    u8 maxV;
    u8 numComp;
    u8 unk_41D;
    u8 unk_41E;
    u8 format;
    ThpHuff huff[4];
    ThpComp comps[3];
    u8 *blocks[16];
    u8 mcu[0x10];
    u16 mcux;
    u16 nblocks;
    u16 mcuy;
    u16 unk_7A6;
    u16 unk_7A8;
    u16 unk_7AA;
    u16 unk_7AC;
    u16 restart;
    u16 restartLeft;
    u8 pad_7B2[0x2];
    u8 *heap;
    u32 gqr2;
    u32 gqr5;
    u32 gqr6;
    u32 gqr7;
} JpegDec;

CHECK_SIZE(ThpHuff, 0xA8);
CHECK_SIZE(ThpComp, 0x30);
CHECK_OFFSET(JpegDec, huff, 0x420);
CHECK_OFFSET(JpegDec, comps, 0x6C0);
CHECK_OFFSET(JpegDec, blocks, 0x750);
CHECK_OFFSET(JpegDec, mcu, 0x790);
CHECK_OFFSET(JpegDec, heap, 0x7B4);
CHECK_SIZE(JpegDec, 0x7C8);

#endif

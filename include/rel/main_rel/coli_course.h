#ifndef REL_MAIN_REL_COLI_COURSE_H
#define REL_MAIN_REL_COLI_COURSE_H

#include "types.h"

/* Host-side records of the course collision file (COLI_COURSEnn.lz) that stcoli.c builds from the
 * big-endian disc layout (stcoli.c: ColiDisc*). They hold real pointers; the size and field
 * offsets are retail's wherever pointers are 4 bytes. The blobs these records point to
 * (cells, segments, key tables, strings) stay in the loaded buffer. */

typedef struct ColiAnimTrack {
    s32 count;
    void *keys;
} ColiAnimTrack;

typedef struct ColiAnim {
    ColiAnimTrack tracks[6];
} ColiAnim;

typedef struct ColiBank {
    void **first;
    void **second;
} ColiBank;

typedef struct ColiExtra {
    u8 pad_0[0xC];
    f32 unk_C;
} ColiExtra;

typedef struct ColiObject {
    f32 x, y, z;
    s16 rx, ry, rz;
    u8 pad_12[2];
    ColiAnim *anim;
    f32 ox, oy, oz;
    void *unk_24;
    void **banks0[14];
    u8 pad_60[0x10];
    s32 columns;
    s32 rows;
    void *unk_78;
    void **banks1[14];
    u8 pad_B4[4];
    void *unk_B8;
    u8 pad_BC[4];
    void *unk_C0;
    u8 pad_C4[4];
    void *unk_C8;
    u8 pad_CC[4];
    void *unk_D0;
    u8 pad_D4[4];
    void *unk_D8;
    u8 pad_DC[4];
    void *unk_E0;
    u8 pad_E4[4];
    void *unk_E8;
    u8 pad_EC[8];
    ColiExtra *extra;
    u8 pad_F8[0xC];
    u32 flags;
    f32 unk_108;
    f32 unk_10C;
    ColiBank unk_110[2];
    u8 pad_120[0x4B0 - 0x120];
} ColiObject;

typedef struct ColiModelRef {
    s32 count;
    u8 *base;
    void *unk_8;
} ColiModelRef;

typedef struct ColiSub54Anim {
    u8 pad_0[0x30];
    void *unk_30;
    u8 pad_34[0x14];
    void *unk_48;
    u8 pad_4C[0x14];
    void *unk_60;
    u8 pad_64[0x14];
    void *unk_78;
    u8 pad_7C[0x14];
    void *unk_90;
    u8 pad_94[0x14];
    void *unk_A8;
    u8 pad_AC[0x14];
    void *unk_C0;
    u8 pad_C4[0x14];
    void *unk_D8;
    u8 pad_DC[0x14];
    void *unk_F0;
    u8 pad_F4[0x14];
    void *unk_108;
    u8 pad_10C[0x14];
    void *unk_120;
} ColiSub54Anim;

typedef struct ColiSub54Ptrs {
    void *unk_0;
    void *unk_4;
    void *unk_8;
    void *unk_C;
} ColiSub54Ptrs;

typedef struct ColiSub54C {
    u8 pad_0[0xC];
    void *unk_C;
} ColiSub54C;

typedef struct ColiSub54 {
    u8 pad_0[8];
    void *unk_8;
    u8 pad_C[0x24];
    ColiSub54Anim *unk_30;
    ColiSub54Ptrs *unk_34;
    ColiSub54C *unk_38;
    void *unk_3C;
} ColiSub54;

typedef struct ColiRec24 {
    void *unk_0;
    u8 pad_4[0x20];
} ColiRec24;

typedef struct ColiElem {
    u32 unk_0;
    u8 *unk_4;
    struct Fn1_1384C_Found *unk_8;
    u32 unk_C;
} ColiElem;

typedef struct ColiGroupC {
    u8 pad_0[0x1C];
    void *unk_1C;
    void *unk_20;
} ColiGroupC;

typedef struct ColiGroup {
    u32 unk_0;
    s32 count;
    ColiElem *elems;
    ColiGroupC *unk_C;
} ColiGroup;

typedef struct ColiRec70 {
    void *unk_0;
    u8 pad_4[0x20];
    void *unk_24;
    u8 pad_28[4];
    void *unk_2C;
    u8 pad_30[4];
    void *unk_34;
    u8 pad_38[4];
    void *unk_3C;
    u8 pad_40[4];
    void *unk_44;
    u8 pad_48[4];
    void *unk_4C;
    u8 pad_50[4];
    void *unk_54;
    u8 pad_58[4];
    void *unk_5C;
    u8 pad_60[0x10];
} ColiRec70;

typedef struct ColiRecA0 {
    u8 pad_0[0xC];
    void *unk_C;
    u8 pad_10[4];
    void *unk_14;
    u8 pad_18[4];
    void *unk_1C;
    u8 pad_20[0x80];
} ColiRecA0;

typedef struct ColiRec38 {
    u8 pad_0[0x10];
    ColiAnim *anim;
    u8 pad_14[0x24];
} ColiRec38;

typedef struct ColiHeader {
    f32 unk_0;
    f32 unk_4;
    s32 modelCount;
    ColiModelRef *models;
    u8 pad_10[4];
    void *unk_14;
    s32 objectCount;
    ColiObject *objects;
    void *unk_20;
    void *unk_24;
    u8 pad_28[4];
    void *unk_2C;
    u8 pad_30[0xC];
    void *unk_3C;
    u8 pad_40[4];
    void *unk_44;
    s32 sub54Count;
    s32 unk_4C;
    s32 unk_50;
    ColiSub54 *sub54;
    u8 pad_58[4];
    s32 rec24Count;
    ColiRec24 *rec24;
    s32 groupCount;
    ColiGroup *groups;
    s32 wordCount;
    void **words;
    s32 rec70Count;
    ColiRec70 *rec70;
    u8 pad_7C;
    u8 unk_7D;
    u8 pad_7E[2];
    ColiAnim *unk_80;
    void *unk_84;
    s32 recA0Count;
    ColiRecA0 *recA0;
    f32 *unk_90;
    u32 unk_94;
    void *unk_98;
    u32 unk_9C;
    void *unk_A0;
    u32 unk_A4;
    void *unk_A8;
    u32 unk_AC;
    void *unk_B0;
    s32 rec38Count;
    ColiRec38 *rec38;
    void **grid;
    f32 unk_C0;
    f32 unk_C4;
    f32 unk_C8;
    f32 unk_CC;
    s32 gridColumns;
    s32 gridRows;
} ColiHeader;

typedef struct ColiRuntime {
    u32 flags;
    u8 pad_4[4];
    f32 x, y, z;
    f32 dx, dy, dz;
    s16 rx, ry, rz;
    s16 rx2, ry2, rz2;
    u8 mtx_2C[0x30];
    u8 mtx_5C[0x30];
    u8 pad_8C[0xC];
    f32 unk_98;
    u32 unk_9C;
} ColiRuntime;

#endif

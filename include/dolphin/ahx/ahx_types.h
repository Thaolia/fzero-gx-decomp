#ifndef AHX_TYPES_H
#define AHX_TYPES_H

#include "types.h"
#include "fzgx_layout.h"

typedef struct AhxBits AhxBits;

typedef struct AhxEntry {
    u32 unk_0;
    s32 unk_4;
    u8 pad_8[0x180 - 0x8];
} AhxEntry;

typedef struct AhxPair {
    u32 a;
    u32 b;
} AhxPair;

/* Decoder state: the frame header fields at 0x354, the stream info at 0x384 and the per-channel tables at 0x3B8. */
typedef struct AhxDecoder {
    f32 *samples;
    u8 pad_4[0x340];
    u8 used;
    u8 unk_345;
    s8 index;
    u8 pad_347;
    s32 unk_348;
    AhxBits *unk_34C;
    void *unk_350;
    s32 unk_354;
    s32 unk_358;
    s32 unk_35C;
    s32 unk_360;
    s32 unk_364;
    s32 unk_368;
    s32 unk_36C;
    s32 unk_370;
    s32 unk_374;
    s32 unk_378;
    s32 unk_37C;
    s32 unk_380;
    s32 unk_384;
    s32 unk_388;
    s32 unk_38C;
    s32 unk_390;
    s32 unk_394;
    s32 unk_398;
    AhxEntry *unk_39C;
    AhxPair unk_3A0;
    s32 unk_3A8;
    AhxPair unk_3AC;
    s32 unk_3B4;
    s32 unk_3B8[14][32];
} AhxDecoder;

/* One synthesis object: a 1024-float ring per channel, addressed from a shared window and transform table. */
typedef struct AhxSynth {
    u8 active;
    s8 index;
    u8 pad_2[2];
    u32 offset[2];
    f32 *transform;
    f32 *window;
    f32 ring[2][0x400];
} AhxSynth;

/* The player's work region: the decoder (0xBB8 bytes in retail, with room for its sample buffer) then its synth. */
typedef struct AhxBlock {
    AhxDecoder decoder;
#if FZGX_RETAIL_LAYOUT
    u8 pad_AB8[0xBB8 - 0xAB8];
#endif
    AhxSynth synth;
} AhxBlock;

#endif

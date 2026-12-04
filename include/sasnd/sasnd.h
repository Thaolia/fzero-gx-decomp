#ifndef SASND_SASND_H
#define SASND_SASND_H

/* sasnd Ver 1.13h: state shared by the library's translation units. Member offsets and widths
 * are measured from retail accesses; names stay offset-based until a role is established. */

#include "types.h"
#include "layout_check.h"
#include "fzgx_layout.h"
#include "version.h"
#include "fzgx_endian.h"
#include "dolphin/arq.h"

#if VERSION == VERSION_PAL
#include "dolphin/ax.h"

/* GFZP01 only (PAL's fn_8002424C, `AXSetVoiceLpf`): copies the four halfwords of `lpf` (on, yn1, a0, b0, host byte order)
 * into the voice's AXPB low-pass filter and flags it for the next AX update, with interrupts off. */
void fn_8002424C(AXVPB *voice, const AXPBLPF *lpf);
#endif

/* PAL's bank header keeps every field 0x40 bytes later than USA and Japan (levelOffset 0x20 -> 0x60,
 * waveOffset 0x38 -> 0x78; the raw offsets read by the sound command code move the same way). */
#if VERSION == VERSION_PAL
#define SND_BANK_OFS(off) ((off) + 0x40)
#else
#define SND_BANK_OFS(off) (off)
#endif

typedef struct SndBank {
#if VERSION == VERSION_PAL
    u8 pad_0[0x60];
    u32 levelOffset;
    u8 pad_64[0x78 - 0x64];
    u32 waveOffset;
#else
    u8 pad_0[0x20];
    u32 levelOffset;
    u8 pad_24[0x38 - 0x24];
    u32 waveOffset;
#endif
} SndBank;

typedef struct SndChan {
    u32 unk_0;
    u32 base;
    SndBank *bank;
    u8 unk_C;
    u8 id;
    u8 unk_E;
    u8 unk_F;
} SndChan;

typedef struct SndMix {
    uptr unk_0;
    uptr unk_4;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C;
    u8 unk_D;
    u8 volume;
    u8 pan;
} SndMix;

/* key zone: split point, base value and slope (8.8 fixed point per key) */
typedef struct SndZone {
    u8 key;
    u8 val;
    s16 slope;
} SndZone;

typedef struct SndZoneList {
    u8 count;
    u8 offset;
} SndZoneList;

/* Disc record. PAL widens the voice parameter at 7 (u8) to a u16 at 8 and moves fader 8 -> 0xA and
 * flags 0xA -> 0xB (PAL fn_800627E4: lhz 0x8 / lbz 0xA / lbz 0xB (r16)); a new byte sits at 0xC and
 * the zone lists start at 0x10 instead of 0xC. */
typedef struct SndRegion {
    u8 size;
    u8 mode;
    u16 sample;
    u8 lo;
    u8 hi;
#if VERSION == VERSION_PAL
    u8 pad_6[2];
    u16 unk_7;
    u8 fader;
    u8 flags;
    u8 unk_C;
    u8 pad_D[3];
#else
    u8 pad_6;
    u8 unk_7;
    u8 fader;
    u8 pad_9;
    u8 flags;
    u8 pad_B;
#endif
    SndZoneList zone[6]; /* volume, pan, surround pan, pitch, aux A, aux B */
} SndRegion;

/* Voice parameter of a region (a u8 on USA/JP, a big-endian u16 on PAL). */
#if VERSION == VERSION_PAL
#define SND_REGION_VOICE_PARAM(region) FZGX_BE16_LOAD(&(region)->unk_7)
#else
#define SND_REGION_VOICE_PARAM(region) ((region)->unk_7)
#endif

/* One step of a track's current record, indexed by the SND_STEP_* fields. */
enum {
    SND_STEP_STATE,
    SND_STEP_FLAGS,
    SND_STEP_VOICE,
    SND_STEP_VOICE2,
    SND_STEP_SIZE
};

typedef struct SndTrack {
    u8 bank;
    u8 active;
    u8 id;
    u8 volume;
    u8 pan;
    u8 span;
    u8 auxA;
    u8 auxB;
    u8 unk_8;
    u8 coarse;
    u8 fine;
    u8 program;
    u8 count;
    u8 unk_D;
    u8 fader;
    u8 prio;
    SndRegion *regions;
    u8 voices[16][SND_STEP_SIZE];
} SndTrack;

typedef struct SndNote {
    u8 key;
    u8 flags;
    u16 sample;
    u8 pad_4[2];
    u8 pan;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    s8 unk_A;
    s8 unk_B;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    s16 unk_12;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    u8 unk_18;
    u8 pad_19[2];
    u8 unk_1B;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    u8 unk_1F;
    f32 unk_20;
    f32 unk_24;
    u16 unk_28;
    u16 unk_2A;
    u8 unk_2C;
#if VERSION == VERSION_PAL
    /* PAL's records are 0x40 bytes (stride 0x30 -> 0x40 at PAL 0x8005FC84, slwi 6 at 0x8005FCE0). PAL's fn_8005FBCC
     * (note start) reads the voice's sample-rate converter type at 0x2F and passes the four halfwords at 0x30
     * (an AXPBLPF: on, yn1, a0, b0, big-endian) to fn_8002424C (AXSetVoiceLpf). */
    u8 pad_2D[2];
    u8 unk_2F;
    u16 lpf[4];
    u8 pad_38[8];
#else
    u8 pad_2D[3];
#endif
} SndNote;

typedef struct SndHeader {
    u16 count;
    u8 lo;
    u8 hi;
    u8 pad_4[2];
    u8 unk_6;
    u8 pad_7[6];
    s8 unk_D;
    u8 pad_E;
    s8 unk_F;
    u8 pad_10[9];
    u8 unk_19;
    u8 unk_1A;
    u8 pad_1B[5];
    u8 min;
    u8 max;
    u16 offs[1];
} SndHeader;

/* A 16-byte entry of a program's split list, copied into a slot when the program starts. */
typedef struct SndSplit {
    u8 flags;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 pad_4[2];
    u8 unk_6;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 pad_F;
} SndSplit;

typedef struct SndSlot {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3[3];
    u8 unk_6;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C;
    u8 unk_D;
    s8 unk_E;
    s8 unk_F;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
    u8 unk_14;
    u8 unk_15;
    u8 pad_16[2];
    SndSplit *split;
    u8 *seq;
} SndSlot;

typedef struct SndWave {
    u32 offset;
    u32 loop_start;
    u32 loop_end;
    u16 coef[16];
    u16 gain;
    u16 ps;
    u16 yn1;
    u16 yn2;
    u16 loop_ps;
    u16 loop_yn1;
    u16 loop_yn2;
    u8 format;
    u8 stereo;
    u16 rate;
    u8 pad_3E[2];
    u32 offset2;
} SndWave;

typedef struct SndVoiceParams {
    u16 loop;
    u16 format;
    u16 loop_hi;
    u16 loop_lo;
    u16 end_hi;
    u16 end_lo;
    u16 cur_hi;
    u16 cur_lo;
} SndVoiceParams;

typedef struct SndAdpcm {
    u16 coef[16];
    u16 gain;
    u16 ps;
    u16 yn1;
    u16 yn2;
} SndAdpcm;

/* A voice embeds its AXART articulators (axart.h) in place: each is a header slot (`AXART_ART`: next
 * pointer + type), the payload words the sasnd code names, and the two LFO-carrying ones an
 * `AXART_LFO`. With 8-byte pointers `AXART_ART` is 16 bytes and `AXART_LFO` 40, and the articulators
 * start 8-byte aligned; retail's 8-byte slots would let each library call write over the next
 * articulator, and the last one (`unk_EC`) over the following voice's state, flags and track. The
 * checks that tie these offsets to the AXART types are in sasnd_core.c. */
#if FZGX_RETAIL_LAYOUT
#define SND_ART_SLOT 8
#define SND_LFO_SLOT 0x20
#define SND_ART_ALIGN
#else
#define SND_ART_SLOT 16
#define SND_LFO_SLOT 40
#define SND_ART_ALIGN __attribute__((aligned(8)))
#endif

typedef struct SndVoice {
    u8 state;
    u8 active;
    u8 slot;
    u8 flags;
    u8 unk_4;
    u8 unk_5;
    u8 track;
    u8 index;
    u8 prio;
    u8 link0;
    u8 link1;
    u8 channel;
    s16 rnd;
    u16 unk_E;
    s32 step;
    s32 vol;
    u32 time;
    SndNote *note;
    SndHeader *hdr;
    u32 unk_24;
    u32 unk_28;
    void *obj;
    u8 env[0x40] SND_ART_ALIGN;
    u8 unk_70[SND_ART_SLOT] SND_ART_ALIGN;
    s32 unk_78;
    u8 unk_7C[SND_ART_SLOT] SND_ART_ALIGN;
    s32 volDelta;
    u8 unk_88[SND_ART_SLOT] SND_ART_ALIGN;
    u8 unk_90;
    u8 unk_91;
    u8 pad_92[2];
    u8 unk_94[SND_ART_SLOT] SND_ART_ALIGN;
    s32 unk_9C;
    u8 unk_A0[SND_ART_SLOT] SND_ART_ALIGN;
    s32 unk_A8;
    u8 unk_AC[SND_ART_SLOT] SND_ART_ALIGN;
    s32 unk_B4;
    s32 unk_B8;
    s32 unk_BC;
    u8 unk_C0[SND_ART_SLOT] SND_ART_ALIGN;
    u8 unk_C8[SND_LFO_SLOT] SND_ART_ALIGN;
    s32 unk_E8;
    u8 unk_EC[SND_ART_SLOT] SND_ART_ALIGN;
    u8 unk_F4[SND_LFO_SLOT] SND_ART_ALIGN;
    s32 volEnv;
} SndVoice;

/* One sequence player. */
typedef struct SndSeq {
    u8 flags;
    u8 flags2;
    u8 chan;
    u8 status;
    u32 tempo;
    u32 cmd;
    s32 wait;
    u8 *base;
    uptr loop;
    u8 *cur;
    s32 vol;
    s32 prevVol;
    s32 volStep;
} SndSeq;

typedef struct SndState {
    SndChan chan[16];
    uptr unk_100;
    uptr unk_104[16];
    u32 unk_144[16];
    u8 unk_184[16];
    u32 unk_194;
    u8 *unk_198;
    s32 unk_19C;
    u32 unk_1A0;
    u32 unk_1A4;
    u32 unk_1A8;
    u32 unk_1AC[16];
    u32 unk_1EC[16];
    u8 unk_22C[16];
    u32 unk_23C;
    u32 inQueue[64];
    u32 outQueue[64];
    u8 outCount;
    u8 inCount;
    u8 outRead;
    u8 inWrite;
    u32 command;
    u32 unk_448;
    u32 unk_44C;
    u32 elapsed;
    u32 unk_454;
    u8 unk_458;
    u8 outWrite;
    u8 inRead;
    u8 curChan;
    u8 pad_45C;
    u8 ready;
    u8 budget;
    u8 unk_45F;
    u8 unk_460;
    u8 masterVolume;
    u8 unk_462;
    u8 unk_463;
    s8 busy;
    u8 unk_465;
    u8 pad_466[2];
    u32 frames;
    u32 unk_46C;
    u8 unk_470;
    u8 unk_471;
    u8 unk_472;
    u8 unk_473;
    u8 unk_474;
    u8 pad_475[3];
    u32 unk_478;
    u32 unk_47C;
    u8 pad_480[8];
    SndMix mix[16];
    SndSlot slot[64];
    u8 voiceMap[16][16][4];
    SndSeq seq[16];
    SndVoice voice[64];
    u8 volume;
    u8 pad_5A09[3];
    u32 unk_5A0C;
    s16 unk_5A10;
    s16 unk_5A12;
    s16 chanLevel[16];
    s16 unk_5A34[16];
    s16 unk_5A54[16];
    s16 trackLevel[16];
    s16 unk_5A94[16];
    s16 unk_5AB4[16];
    s16 unk_5AD4[16];
    s16 trackLevelInit[16];
    u32 lastTick;
    void (*unk_5B18)(u32, u32);
    void (*callback)(s32, u32);
    s32 unk_5B20;
    u8 pad_5B24[4];
} SndState;

/* Byte offset of a SndState member (an integer constant). The library's lifted bodies address the
 * state as base + index * sizeof(element) + SND_OFS(member); never spell these as PowerPC numbers. */
#define SND_OFS(member) LAYOUT_OFFSETOF(SndState, member)

/* The four AX effect work areas; only the parameters sasnd writes are named. The axfx kernels
 * (reverb_std.c, reverb_hi.c, chorus.c, delay.c) address them as their own structs, whose
 * pointers widen on LP64: there the parameters sit at the kernels' host offsets and the
 * objects have their host sizes. */
#if FZGX_RETAIL_LAYOUT
typedef struct SndFx0 {
    u8 pad_0[0x13C];
    u8 unk_13C;
    f32 unk_140;
    f32 unk_144;
    f32 unk_148;
    f32 unk_14C;
    f32 unk_150;
} SndFx0;

typedef struct SndFx1 {
    u8 pad_0[0x1C4];
    u8 unk_1C4;
    f32 unk_1C8;
    f32 unk_1CC;
    f32 unk_1D0;
    f32 unk_1D4;
    f32 unk_1D8;
    f32 unk_1DC;
} SndFx1;

typedef struct SndFx2 {
    u8 pad_0[0x90];
    u32 unk_90;
    u32 unk_94;
    u32 unk_98;
} SndFx2;

typedef struct SndFx3 {
    u8 pad_0[0x3C];
    u32 unk_3C;
    u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
    u32 unk_5C;
} SndFx3;
#else
typedef struct SndFx0 {
    u8 pad_0[0x1E8];
    u8 unk_13C;
    f32 unk_140;
    f32 unk_144;
    f32 unk_148;
    f32 unk_14C;
    f32 unk_150;
} __attribute__((aligned(8))) SndFx0;

typedef struct SndFx1 {
    u8 pad_0[0x2B8];
    u8 unk_1C4;
    f32 unk_1C8;
    f32 unk_1CC;
    f32 unk_1D0;
    f32 unk_1D4;
    f32 unk_1D8;
    f32 unk_1DC;
} __attribute__((aligned(8))) SndFx1;

typedef struct SndFx2 {
    u8 pad_0[0xC0];
    u32 unk_90;
    u32 unk_94;
    u32 unk_98;
} __attribute__((aligned(8))) SndFx2;

typedef struct SndFx3 {
    u8 pad_0[0x48];
    u32 unk_3C;
    u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
    u32 unk_5C;
} __attribute__((aligned(8))) SndFx3;
typedef char snd_fx_host_sizes[(sizeof(SndFx0) == 0x200 && sizeof(SndFx1) == 0x2D8 && sizeof(SndFx2) == 0xD0 && sizeof(SndFx3) == 0x70) ? 1 : -1];
#endif

CHECK_SIZE(SndFx0, 0x154);
CHECK_SIZE(SndFx1, 0x1E0);
CHECK_SIZE(SndFx2, 0x9C);
CHECK_SIZE(SndFx3, 0x60);

CHECK_SIZE(SndChan, 0x10);
CHECK_SIZE(SndMix, 0x10);
/* fn_80064FDC indexes chan[] and mix[] with one byte offset: their sizes must agree on every target. */
typedef char snd_chan_mix_stride[(sizeof(SndChan) == sizeof(SndMix)) ? 1 : -1];
CHECK_SIZE(SndTrack, 0x54);
CHECK_SIZE(SndSplit, 0x10);
CHECK_SIZE(SndSlot, 0x20);
CHECK_SIZE(SndWave, 0x44);
CHECK_SIZE(SndVoice, 0x118);
CHECK_SIZE(SndSeq, 0x28);
/* PAL's retail state ends at 0x5B1C: it has neither `callback` nor `unk_5B20` (no 0x5B1C/0x5B20 access in
 * PAL's sasnd, the bss object lbl_80196FB4 is 0x5B1C bytes). The host build keeps both after the retail end. */
CHECK_SIZE(SndState, 0x5B28);
#if VERSION == VERSION_PAL
CHECK_SIZE(SndNote, 0x40);
CHECK_OFFSET(SndNote, unk_2F, 0x2F);
CHECK_OFFSET(SndNote, lpf, 0x30);
CHECK_SIZE(SndRegion, 0x1C);
#else
CHECK_SIZE(SndNote, 0x30);
CHECK_SIZE(SndRegion, 0x18);
#endif
CHECK_OFFSET(SndNote, unk_2C, 0x2C);
CHECK_OFFSET(SndHeader, min, 0x20);
CHECK_OFFSET(SndSlot, split, 0x18);
CHECK_OFFSET(SndSlot, seq, 0x1C);
CHECK_OFFSET(SndVoice, env, 0x30);
CHECK_OFFSET(SndVoice, volDelta, 0x84);
CHECK_OFFSET(SndVoice, volEnv, 0x114);
CHECK_OFFSET(SndState, unk_1A4, 0x1A4);
CHECK_OFFSET(SndState, command, 0x444);
CHECK_OFFSET(SndState, curChan, 0x45B);
CHECK_OFFSET(SndState, masterVolume, 0x461);
CHECK_OFFSET(SndState, mix, 0x488);
CHECK_OFFSET(SndState, slot, 0x588);
CHECK_OFFSET(SndState, voiceMap, 0xD88);
CHECK_OFFSET(SndState, seq, 0x1188);
CHECK_OFFSET(SndState, inQueue, 0x240);
CHECK_OFFSET(SndState, outCount, 0x440);
CHECK_OFFSET(SndState, elapsed, 0x450);
CHECK_OFFSET(SndState, busy, 0x464);
CHECK_OFFSET(SndState, frames, 0x468);
CHECK_OFFSET(SndState, unk_478, 0x478);
CHECK_OFFSET(SndState, lastTick, 0x5B14);
CHECK_OFFSET(SndState, voice, 0x1408);
CHECK_OFFSET(SndState, volume, 0x5A08);
CHECK_OFFSET(SndState, chanLevel, 0x5A14);
CHECK_OFFSET(SndState, trackLevel, 0x5A74);
CHECK_OFFSET(SndState, trackLevelInit, 0x5AF4);
CHECK_OFFSET(SndState, callback, 0x5B1C);

/* Effect work areas of the two aux sends, defined in sasnd_core.c. */
extern SndFx3 lbl_801932A8;
extern SndFx3 lbl_80193308;
extern SndFx2 lbl_80193368;
extern SndFx2 lbl_80193404;
extern SndFx1 lbl_801934A0;
extern SndFx1 lbl_80193680;
extern SndFx0 lbl_80193860;
extern SndFx0 lbl_801939B4;

extern SndState *lbl_801A6C80;
extern SndTrack lbl_80192D68[16];

#ifndef __MWERKS__
/* Host only (sasnd_core.c): bank samples sit in ARAM as the disc's big-endian bytes; a PCM16 wave is swapped to
 * host order the first time it starts (`base` is its channel's sample base in ARAM). */
void fzgx_snd_pcm16_prepare(const SndWave *wave, u32 base);
#endif

#endif

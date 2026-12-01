#ifndef REL_MAIN_REL_SOUND_STATE_H
#define REL_MAIN_REL_SOUND_STATE_H

#include "types.h"
#include "dolphin/ax.h"
#include "layout_check.h"

/* Hand-owned: the state of main_rel's sound.c, its .bss 0x6EA98-0x6F520. Retail defines every
 * object separately (src/rel/main_rel/data/lbl_1_bss_*.c) and sound.c's functions address them off
 * one section base; the matching build's per-function copies are bound to the retail addresses, and
 * outside MWCC they name the typed members below. The generated headers keep their own views of
 * the objects other files share (Obj_1_bss_6EAB4, Obj_1_bss_6EAD0, Obj_1_bss_6F1E4). */

struct ADXTHandle;

/* lbl_1_bss_6EA98. WARNING: compiler-diff device, not original code: under MWCC globals.h's
 * declaration is the sound TU's .bss seen from its base (0x8D0 bytes); MWCC schedules the
 * base-relative accesses of 4 sound.c units by that declared size. The object is one word. */
#ifdef __MWERKS__
struct SoundTuBss {
    u8 bytes[0x8D0];
};
#else
struct SoundTuBss {
    u32 unk_0;
};
#endif

/* lbl_1_bss_6EA9C */
typedef struct SoundWait {
    u32 saved_heap;  /* fn_1_9FE74/fn_1_9FEE8: the heap fn_80008E84 switched away from */
    u32 wait_start;  /* OSTick: when fn_1_A02F0 & co started waiting for the AX callback */
} SoundWait;

/* the block fn_1_9FFD8 allocates for the two ADX stream players and their work areas */
typedef struct SoundStreams {
    struct ADXTHandle *unk_0;
    struct ADXTHandle *unk_4;
    u32 unk_8;
    u32 unk_C;
    u8 unk_10[0x4A248];
    u8 unk_4A258[0x4A248];
    u8 unk_944A0[0x3000];
} SoundStreams;

/* lbl_1_bss_6EAB4 */
typedef struct SoundControl {
    u32 flags;         /* 1/2: stream 0/1 fading in, 4/8: fading out, 0x20: channel fade (game.c sets 0x2C) */
    u16 unk_4;
    u16 unk_6;
    f32 fade_step[2];  /* per stream */
    u8 track;          /* the music track fn_1_A1588 started last */
    u8 unk_11;
    u8 started;        /* fn_1_A0680 sets it; fn_1_A2DF4/fn_1_A2E24 send nothing while it is clear */
    u8 unk_13;
    void *work;        /* the 0x28000-byte buffer fn_1_9FFD8 hands fn_80068BFC */
    u32 aram;          /* its ARAM area (ARAlloc), freed by fn_1_A02F0 */
} SoundControl;

/* lbl_1_bss_6EAD0 */
typedef struct SoundSystem {
    SoundStreams *unk_0;
    u32 unk_4;
    AXPROFILE profile[32];  /* AXInitProfile */
} SoundSystem;

/* one voice slot of lbl_1_bss_6F1E4 */
typedef struct SoundSlot {
    u8 flags;
    u8 id;
    u8 unk_2;
    u8 unk_3;
    s8 unk_4;
    u8 unk_5[0xB];
    f32 pitch;
} SoundSlot;

/* lbl_1_bss_6F1E4: retail's object is 0x55 bytes, this type is padded to 0x58 */
typedef struct SoundSlots {
    SoundSlot slot[4];
    u8 active[4];
    u8 unk_54;
} SoundSlots;

/* lbl_1_bss_6F23C: retail's object is 7 bytes, this type is padded to 8 */
typedef struct SoundRaceState {
    u32 flags;  /* 1: fn_1_A54FC's countdown runs, 0x20: fn_1_A2210 paused stream 1 */
    s8 unk_4;   /* fn_1_A31E4: cars counted last frame */
    s8 unk_5;
    u8 unk_6;
} SoundRaceState;

/* lbl_1_bss_6F244 */
typedef struct SoundMix {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 fade[4];          /* per channel fade step */
    s8 recent[30][2];    /* per car: {busy, idle} counters */
    s8 idle[30][2];
} SoundMix;

/* lbl_1_bss_6F31C */
typedef struct SoundMusic {
    s16 volume[2];       /* per stream */
    f32 target[2];       /* per stream fade target */
    u8 cycle;
    u8 pad_D[3];
    s16 unk_10[4];       /* per car */
    u8 unk_18[0x34];
    s8 counters[30][2];  /* per car: {busy, idle} */
} SoundMusic;

CHECK_SIZE_FIXED(SoundWait, 0x8);
CHECK_OFFSET(SoundStreams, unk_10, 0x10);
CHECK_OFFSET(SoundStreams, unk_4A258, 0x4A258);
CHECK_SIZE(SoundStreams, 0x974A0);
CHECK_OFFSET(SoundControl, track, 0x10);
CHECK_OFFSET(SoundControl, started, 0x12);
CHECK_OFFSET(SoundControl, work, 0x14);
CHECK_OFFSET(SoundControl, aram, 0x18);
CHECK_SIZE(SoundControl, 0x1C);
CHECK_OFFSET(SoundSystem, profile, 0x8);
CHECK_SIZE(SoundSystem, 0x708);
CHECK_OFFSET_FIXED(SoundSlot, unk_4, 0x4);
CHECK_OFFSET_FIXED(SoundSlot, pitch, 0x10);
CHECK_SIZE_FIXED(SoundSlot, 0x14);
CHECK_OFFSET_FIXED(SoundSlots, active, 0x50);
CHECK_OFFSET_FIXED(SoundSlots, unk_54, 0x54);
CHECK_OFFSET_FIXED(SoundRaceState, unk_6, 0x6);
CHECK_OFFSET_FIXED(SoundMix, recent, 0x8);
CHECK_OFFSET_FIXED(SoundMix, idle, 0x44);
CHECK_SIZE_FIXED(SoundMix, 0x80);
CHECK_OFFSET_FIXED(SoundMusic, target, 0x4);
CHECK_OFFSET_FIXED(SoundMusic, cycle, 0xC);
CHECK_OFFSET_FIXED(SoundMusic, unk_10, 0x10);
CHECK_OFFSET_FIXED(SoundMusic, counters, 0x4C);
CHECK_SIZE_FIXED(SoundMusic, 0x88);

#endif  // REL_MAIN_REL_SOUND_STATE_H

#ifndef REL_MAIN_REL_SOUND_SYSTEM_H
#define REL_MAIN_REL_SOUND_SYSTEM_H

#include "types.h"
#include "dolphin/ax_profile.h"

/* Hand-owned: the two sound objects other TUs (game.c, rob.c) reach through lbl_1_bss_6EAD0.
 * Kept apart from sound_state.h, which pulls in layout_check.h (rob.c defines its own CHECK_*);
 * the layout checks stay in sound_state.h. */

struct ADXTHandle;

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

/* lbl_1_bss_6EAD0 */
typedef struct SoundSystem {
    SoundStreams *unk_0;
    u32 unk_4;
    AXPROFILE profile[32];  /* AXInitProfile */
} SoundSystem;

#endif  // REL_MAIN_REL_SOUND_SYSTEM_H

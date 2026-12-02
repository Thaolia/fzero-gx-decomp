#ifndef DOLPHIN_AX_PROFILE_H
#define DOLPHIN_AX_PROFILE_H

#include "types.h"

/* Split from ax.h so that files defining their own CHECK_* (rob.c) can name the type. */
/* One AX frame of profiling timestamps (OSTime). */
typedef struct AXPROFILE {
    s64 axFrameStart;
    s64 auxProcessingStart;
    s64 auxProcessingEnd;
    s64 userCallbackStart;
    s64 userCallbackEnd;
    s64 axFrameEnd;
    u32 axNumVoices;
} AXPROFILE;

#endif  // DOLPHIN_AX_PROFILE_H

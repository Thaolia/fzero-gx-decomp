#ifndef DOLPHIN_MIX_H
#define DOLPHIN_MIX_H

/* Dolphin SDK AX mixer library (mix.a). */

#include "types.h"
#include "dolphin/ax.h"

#define MIX_SOUND_MODE_MONO 0
#define MIX_SOUND_MODE_STEREO 1
#define MIX_SOUND_MODE_SURROUND 2
#define MIX_SOUND_MODE_DPL2 3

/* Retail symbols of the MIX entry points this tree calls by name. */
void fn_80025E18(void);
void fn_80025EE0(void);
void fn_80025EE4(u32 mode);
u32 fn_80025EEC(void);
void fn_80025EF4(AXVPB *voice, u32 mode, int input, int auxA, int auxB, int pan, int span,
                 int fader);
void fn_80026D70(AXVPB *voice);
void fn_80026EE0(AXVPB *voice, int pan);
void fn_80026FE0(void);
#define MIXInit fn_80025E18
#define MIXQuit fn_80025EE0
#define MIXSetSoundMode fn_80025EE4
#define MIXGetSoundMode fn_80025EEC
#define MIXInitChannel fn_80025EF4
#define MIXReleaseChannel fn_80026D70
#define MIXSetPan fn_80026EE0
#define MIXUpdateSettings fn_80026FE0

#endif

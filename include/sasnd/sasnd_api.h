#ifndef SASND_SASND_API_H
#define SASND_SASND_API_H

#include "types.h"

/* The sound engine's entry points the game calls, with the types the definitions take
 * (sasnd.h's state types clash with the game's private views, so they stay out of here). */

/* Start-up: mode, work size, ARAM size, work buffer (used when mode != 0), ARAM base. */
s32 fn_80068BFC(u32 arg0, u32 arg1, u32 arg2, uptr arg3, u32 arg4);

#endif  // SASND_SASND_API_H

#ifndef DOLPHIN_OS_OSARENA_H
#define DOLPHIN_OS_OSARENA_H

#include "types.h"

void *OSGetArenaHi(void);
void *OSGetArenaLo(void);
void OSSetArenaHi(void *newHi);
void OSSetArenaLo(void *newLo);
void *OSAllocFromArenaLo(u32 size, u32 align);
void *OSAllocFromArenaHi(u32 size, u32 align);

#endif

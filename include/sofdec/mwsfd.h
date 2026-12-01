#ifndef SOFDEC_MWSFD_H
#define SOFDEC_MWSFD_H

#include "sofdec/mwsst.h"

/* GX layout: name only fields used by recovered player routines. */
typedef struct SfdHandle SfdHandle;
struct LSCObject;

typedef struct MwsPlayer {
    u8 unknown_000[0x0c];
    int playback_mode;
    u8 unknown_010[0x30];
    SfdHandle *sfd;
    u8 unknown_044[0x8];
    struct LSCObject *lsc; /* the stream list mwPlyEntryFname & co. queue file names on */
    u8 unknown_050[0x22];
    s8 paused;
    u8 unknown_073[0x179];
    MwsStHandle sound;
} MwsPlayer;

void mwSfdPause(MwsPlayer* player, int paused);

#endif

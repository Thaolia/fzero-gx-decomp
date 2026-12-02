#ifndef REL_MAIN_REL_CARD_REQUEST_H
#define REL_MAIN_REL_CARD_REQUEST_H

#include "types.h"

/* Hand-owned: the buffer words at +0x8 of the 0x48-byte memory card request (ghost.c's
 * GhostCardRequest, rep_memcard.c's RepMemcardReplay) that memcard.c reaches through several
 * private views. The buffer is a pointer, so every view embeds this at +8 and the members after it
 * sit where GhostCardRequest has them on any pointer width. */
typedef struct CardRequestBuf {
    uptr unk_0;  /* buffer */
    u32 unk_4;   /* its size */
    u32 unk_8;
} CardRequestBuf;

#endif  // REL_MAIN_REL_CARD_REQUEST_H

#ifndef FONT_PACKET_TAIL_H
#define FONT_PACKET_TAIL_H

#include "fzgx_layout.h"

/* Retail copies a font packet template as 0x58 bytes of words. FontDrawPacket's pointers widen on LP64
   (0x68 bytes), so a word-copy struct that is passed on as a FontDrawPacket ends with this member and
   the copy covers the pointers too. */
#if FZGX_RETAIL_LAYOUT
#define FONT_PACKET_HOST_TAIL
#else
#define FONT_PACKET_HOST_TAIL void *host_tail_[2];
#endif

#endif

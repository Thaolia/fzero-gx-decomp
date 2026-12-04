#ifndef SOFDEC_SFD_HANDLE_MEMORY_H
#define SOFDEC_SFD_HANDLE_MEMORY_H

#include "fzgx_layout.h"

/* Hand-owned: the memory mwsfdcre.c (fn_12_3763C) hands fn_12_2BCF4 to build a Sofdec movie handle in,
 * and counts in the work a player needs (fn_12_38704). fn_12_2BCF4 refuses less than
 * sizeof(SfdMovie) + 0x20. Retail's handle is 0x29D8 bytes; the host's (sfd_movie.h) is larger, and
 * sfd_movie.h checks this size covers it. */
#if FZGX_RETAIL_LAYOUT
#define SFD_HANDLE_MEMORY_SIZE 0x4000
#else
#define SFD_HANDLE_MEMORY_SIZE 0x4800
#endif

#endif  // SOFDEC_SFD_HANDLE_MEMORY_H

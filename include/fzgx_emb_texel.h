#ifndef FZGX_EMB_TEXEL_H
#define FZGX_EMB_TEXEL_H

#include "types.h"

/* one RGBA8 texel of the emblem canvas (emblem.c's EmbColor) */
#ifndef FZGX_TYPEDEF_EmbColor
#define FZGX_TYPEDEF_EmbColor
typedef struct EmbColor {
    u8 r, g, b, a;
} EmbColor;
#endif

/* WARNING: compiler-diff device, not original code: MWCC returns the packed texel in r3 whatever the
   declared type; AAPCS64 does so only for the same declared type, so the port calls the word-returning
   definition (emblem.c) and rebuilds the struct from it. */
#ifdef __MWERKS__
typedef EmbColor EmbTexel;
#define EMB_TEXEL(call) (call)
#else
typedef u32 EmbTexel;
static inline EmbColor emb_texel(u32 w) {
    union { u32 w; EmbColor c; } u;
    u.w = w;
    return u.c;
}
#define EMB_TEXEL(call) emb_texel(call)
#endif

#endif

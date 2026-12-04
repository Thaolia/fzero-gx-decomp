#ifndef DOLPHIN_AXART_LPF_H
#define DOLPHIN_AXART_LPF_H

#include "dolphin/axart.h"
#include "version.h"

/* GFZP01's axart.a differs from USA/JP: the auxiliary attenuations are 16.16 fixed point (AXARTAddSound and
 * AXARTServiceSound shift them by 16, like the main attenuation), and it has a low-pass-filter articulator (type 17,
 * served by fn_8002A968). PAL has the same eight AXARTInitArt* functions as USA and nothing else stores type 17 (the
 * `li 0x11` sites of its text are GX/stack code), so the game never creates one; the case is kept so that the library
 * follows the retail text. */
#if VERSION == VERSION_PAL
#define AXART_TYPE_LPF 17
#define AXART_AUX_SHIFT(aux) ((aux) >> 16)

typedef struct AXART_LPF {
    AXART_ART art;
    u32 reset;   /* nonzero: switch the filter on (and clear its history) rather than only reload the coefficients */
    u32 index;   /* coefficient pair in the 24-entry table */
    u32 pending; /* set by the game, cleared when the voice has been updated */
} AXART_LPF;

void fn_8002A968(AXART_LPF *articulator, AXVPB *voice);
#else
#define AXART_AUX_SHIFT(aux) (aux)
#endif

#endif

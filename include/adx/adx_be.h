#ifndef ADX_BE_H
#define ADX_BE_H

#include "types.h"
#include "fzgx_endian.h"

/* Signed halfword of the big-endian ADX stream: the plain lha load under MWCC (a cast of the
 * unsigned load would give lhz + extsh), assembled from bytes elsewhere. */
#ifdef __MWERKS__
#define ADX_BE16S_LOAD(p) (*(const s16 *)(p))
#else
#define ADX_BE16S_LOAD(p) ((s16)FZGX_BE16_LOAD(p))
#endif

#endif

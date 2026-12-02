#ifndef SOFDEC_LSC_ERR_STATE_H
#define SOFDEC_LSC_ERR_STATE_H

#include "types.h"
#include "fzgx_layout.h"

/* Hand-owned: lsc_err.c's state, one object outside MWCC (retail: lbl_80188970 callback word,
 * lbl_80188974 object word followed by the 0x100-byte message buffer, laid out in a row). The
 * callback and its object are pointers here instead of 32-bit handles. Retail's size is 0x108. */
typedef struct LscErrState {
    void (*callback)(void *, const char *);
    void *object;
    char message[0x100];
} LscErrState;

extern LscErrState lbl_80188970;

#endif

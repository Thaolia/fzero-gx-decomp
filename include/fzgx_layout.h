#ifndef FZGX_LAYOUT_H
#define FZGX_LAYOUT_H

/* Retail's 32-bit layout holds wherever pointers are 4 bytes: under MWCC, and on any other 32-bit
 * target (the port's PPC32 probe, a -m32 build). Hand-owned layouts that differ only because
 * pointers widen select on this, not on __MWERKS__; the same condition as layout_check.h. */
#if defined(__MWERKS__) || (defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4)
#define FZGX_RETAIL_LAYOUT 1
#else
#define FZGX_RETAIL_LAYOUT 0
#endif

#endif

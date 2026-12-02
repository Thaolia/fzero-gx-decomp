#ifndef MAIN_REL_DATA_STR_AT_H
#define MAIN_REL_DATA_STR_AT_H

#include "types.h"
#include "fzgx_interior.h"

/* A string block addressed as `base + off` from its first object: in retail the block is a run of
   separate objects. Outside MWCC the address names the object it really reaches (`obj`, declared
   with FZGX_OWNER) plus the distance into it. */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define FZGX_DATA_STR(base, off, obj, objoff) ((base) + (off))
#else
#define FZGX_DATA_STR(base, off, obj, objoff) ((void)(base), obj##__fzgx_owner + (objoff))
#endif

#endif

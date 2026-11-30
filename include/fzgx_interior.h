#ifndef FZGX_INTERIOR_H
#define FZGX_INTERIOR_H

#include "types.h"

/* Interior references. A block that needs OWNER + 0xHEX as a relocation (a pooled table entry, an
   address inside another object) declares `extern T OWNER__fzgx_offset_HEX[];` and the matching
   build's pool binding rewrites the relocation to OWNER + 0xHEX in the object. No C defines that
   name, so every other compiler spells the address itself:

       #ifdef __MWERKS__
       extern T OWNER__fzgx_offset_HEX[];
       #else
       FZGX_OWNER(OWNER);
       #define OWNER__fzgx_offset_HEX ((T *)(OWNER__fzgx_owner + 0xHEX))
       #endif

   FZGX_OWNER declares OWNER__fzgx_owner, a byte view of OWNER's linker symbol (an asm label), so it
   cannot conflict with the declaration a block or the collapsed TU gives OWNER itself. */
#ifndef __MWERKS__
#define FZGX_OWNER(owner) extern u8 owner##__fzgx_owner[] __asm__(#owner)
#endif

#endif

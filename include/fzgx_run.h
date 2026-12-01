#ifndef FZGX_RUN_H
#define FZGX_RUN_H

/* Runs of retail objects reached off one base. Retail code often addresses several adjacent objects
   through one view (a struct over &first, or first + offset); only MWCC's link keeps them adjacent,
   and other files name the objects, so they stay separate objects. A matched block keeps its view
   and names, at each access, the object the access lands on:

       FZGX_RUN(view->member, object)          the member, as an lvalue
       FZGX_RUN_ADDR(base + offset, address)   an address inside the run

   Under MWCC they are the access itself. Elsewhere FZGX_RUN is `object` typed as the access, whose
   size must be the object's (a 32-bit member over a pointer object does not compile there), and
   FZGX_RUN_ADDR is `address` converted to the type of the access. */
#ifdef __MWERKS__
#define FZGX_RUN(access, object) (access)
#define FZGX_RUN_ADDR(access, address) (access)
#else
#define FZGX_RUN(access, object) \
    (*(__typeof__(access) (*)[sizeof(access) == sizeof(object) ? 1 : -1])&(object))[0]
#define FZGX_RUN_ADDR(access, address) ((__typeof__(access))(address))
#endif

#endif

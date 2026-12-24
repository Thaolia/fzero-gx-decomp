/* JP (GFZJ01) copy of dol/__destroy_global_chain.c: the JP runtime is built at optimisation level 0. */
#include "types.h"

typedef void (*Destructor)(void *, s32);

typedef struct DestructorEntry {
    struct DestructorEntry *next;
    Destructor destroy;
    void *object;
} DestructorEntry;

extern DestructorEntry *__global_destructor_chain;

void __destroy_global_chain(void) {
    DestructorEntry *node;

    while ((node = __global_destructor_chain) != 0) {
        __global_destructor_chain = node->next;
        node->destroy(node->object, -1);
    }
}

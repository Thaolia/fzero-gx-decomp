#ifndef FZGX_NONNULL_H
#define FZGX_NONNULL_H

/* Host only (r830, class 56): the game's table lookups (`fn_1_86254(index)`, `fn_1_868C0`, `fn_1_86900`)
 * answer NULL while their table is not loaded or the id is unknown. Retail then reads or writes low
 * memory and goes on; the host faults. A consumer that has no NULL branch of its own takes a zeroed
 * object instead, so it reads zeros and its stores land in scratch. Never included under MWCC. */
#ifndef __MWERKS__

#define FZGX_NULL_OBJECT_SIZE 0x8000

static unsigned char fzgx_null_object[FZGX_NULL_OBJECT_SIZE] __attribute__((aligned(32)));

static inline void *fzgx_nonnull(void *p) {
    return p != 0 ? p : (void *)fzgx_null_object;
}

#endif

#endif

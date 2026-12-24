/* JP (GFZJ01) copy of dol/runtime/alloc.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

/* The block headers are two words (size, owner) and the user area follows them; every offset is
 * a multiple of the word, so the same code lays out 4-byte words under MWCC and 8-byte words on
 * LP64. */
#define WORD sizeof(unsigned long)

typedef struct Block Block;
typedef struct SubBlock SubBlock;
typedef struct FixBlock FixBlock;

struct Block {
    Block *prev;
    Block *next;
    unsigned long max_size;
    unsigned long size;
};

typedef struct FixSubBlock FixSubBlock;

struct FixBlock {
    FixBlock *prev;
    FixBlock *next;
    unsigned long client_size;
    FixSubBlock *free;
    unsigned long allocated;
};

struct FixSubBlock {
    FixBlock *block;
    FixSubBlock *next;
};

typedef struct FixStart {
    FixBlock *tail;
    FixBlock *head;
} FixStart;

typedef struct MemPoolObj {
    Block *start;
    FixStart fixed[6];
} MemPoolObj;

struct SubBlock {
    unsigned long size;
    Block *block;
    SubBlock *prev;
    SubBlock *next;
};

#define Block_size(bp) ((bp)->size & ~7)
#define Block_start(bp) (*(SubBlock **)((char *)(bp) + Block_size(bp) - sizeof(unsigned long)))
#define SubBlock_size(sb) ((sb)->size & ~7)
#define SubBlock_block(sb) ((Block *)((unsigned long)(sb)->block & ~1))
#define SubBlock_is_free(sb) (!((sb)->size & 2))
#define SubBlock_is_prev_allocated(sb) ((sb)->size & 4)

#define SubBlock_set_size(sb, sz)                                                     \
    (sb)->size &= 7;                                                                  \
    (sb)->size |= (sz) & ~7;                                                          \
    if (SubBlock_is_free(sb)) {                                                       \
        *(unsigned long *)((char *)(sb) + (sz) - sizeof(unsigned long)) = (sz);      \
    }

extern void fn_80079EF0(Block *);
extern uptr fn_80079FA8(u32);
extern void *memset(void *, int, unsigned long);
extern const u32 lbl_80094EC0[];

SubBlock *SubBlock_merge_prev(SubBlock *sb, SubBlock **start);
void SubBlock_merge_next(SubBlock *sb, SubBlock **start);
void SubBlock_construct(SubBlock *ths, unsigned long size_, Block *bp_, int prev_alloc, int this_alloc);
SubBlock *fn_8007AC0C(Block *ths, unsigned long size);

void fn_8007A23C(MemPoolObj *pool, void *ptr);
void *fn_8007A294(MemPoolObj *pool, unsigned long size);
void deallocate_from_fixed_pools(MemPoolObj *pool, void *ptr, unsigned long size);
void *fn_8007A440(MemPoolObj *pool, unsigned long size);
void __init_pool_obj(MemPoolObj *pool);
void FixBlock_construct(FixBlock *ths, FixBlock *prev, FixBlock *next, unsigned long index, FixSubBlock *chunk, unsigned long chunk_size);
void fn_8007A710(MemPoolObj *pool, void *ptr);
uptr fn_8007A9A4(Block **head, unsigned long size, unsigned long *remaining);
uptr fn_8007AA7C(MemPoolObj *pool, unsigned long size);
Block *fn_8007AB58(MemPoolObj *pool, unsigned long size);
Block *__pool_unlink(MemPoolObj *pool, Block *bp);
void __pool_link(MemPoolObj *pool, Block *bp);
void Block_unlink(Block *ths, SubBlock *sb);
void Block_link(Block *bp, SubBlock *sb);
void fn_8007ADF0(Block *ths, unsigned long size);


void fn_8007A710(MemPoolObj *pool, void *ptr) {
    SubBlock *sb = (SubBlock *)((u8 *)ptr - 2 * WORD);
    Block *bp = SubBlock_block(sb);
    SubBlock *first;
    int result;
    int empty;

    Block_link(bp, sb);
    first = (SubBlock *)((u8 *)bp + sizeof(Block));
    result = 0;
    if (SubBlock_is_free(first) && SubBlock_size(first) == Block_size(bp) - 6 * WORD) {
        result = 1;
    }
    empty = result;
    if (empty) {
        __pool_unlink(pool, bp);
        fn_80079EF0(bp);
    }
}

uptr fn_8007A9A4(Block **head, unsigned long size, unsigned long *remaining) {
    Block *node;
    uptr result;

    size += 2 * WORD;
    size = (size + 7) & ~7;
    if (size < 0x50) {
        size = 0x50;
    }
    *remaining = 0;
    node = *head;
    if (node == 0) {
        return 0;
    }
    do {
        if (size <= node->max_size) {
            result = (uptr)fn_8007AC0C(node, size);
            if (result != 0) {
                *head = node;
                goto found; /* leaves both search loops */
            }
        }
        if (node->max_size > 2 * WORD && *remaining < node->max_size - 2 * WORD) {
            *remaining = node->max_size - 2 * WORD;
        }
        node = node->next;
    } while (node != *head);
    return 0;
found:
    return result + 2 * WORD;
}

uptr fn_8007AA7C(MemPoolObj *pool, unsigned long size) {
    Block *block;
    uptr result;

    size += 2 * WORD;
    size = (size + 7) & ~7;
    if (size < 80) {
        size = 80;
    }
    block = pool->start != 0 ? pool->start : fn_8007AB58(pool, size);
    if (block == 0) {
        return 0;
    }
    do {
        if (size <= block->max_size) {
            result = (uptr)fn_8007AC0C(block, size);
            if (result != 0) {
                pool->start = block;
                goto found; /* leaves both search loops */
            }
        }
        block = block->next;
    } while (block != pool->start);
    block = fn_8007AB58(pool, size);
    if (block == 0) {
        return 0;
    }
    result = (uptr)fn_8007AC0C(block, size);
found:
    return result + 2 * WORD;
}

Block *fn_8007AB58(MemPoolObj *pool, unsigned long size) {
    Block *block;

    size += 6 * WORD;
    size = (size + 7) & ~7;
    if (size < 0x10000) {
        size = 0x10000;
    }
    block = (Block *)fn_80079FA8(size);
    if (block == 0) {
        return 0;
    }
    fn_8007ADF0(block, size);
    __pool_link(pool, block);
    return block;
}

Block *__pool_unlink(MemPoolObj *pool, Block *bp) {
    Block *next = bp->next;

    if (next == bp) {
        next = 0;
    }
    if (pool->start == bp) {
        pool->start = next;
    }
    if (next != 0) {
        next->prev = bp->prev;
        next->prev->next = next;
    }
    bp->next = 0;
    bp->prev = 0;
    return next;
}

void __pool_link(MemPoolObj *pool, Block *bp) {
    if (pool->start != 0) {
        bp->prev = pool->start->prev;
        bp->prev->next = bp;
        bp->next = pool->start;
        pool->start->prev = bp;
        pool->start = bp;
    } else {
        pool->start = bp;
        bp->prev = bp;
        bp->next = bp;
    }
}

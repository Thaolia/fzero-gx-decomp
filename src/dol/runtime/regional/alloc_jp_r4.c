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

extern u8 rgn_lbl_801A6658;
extern MemPoolObj lbl_801A2BE0;
MemPoolObj *AllocPool(void);

void fn_8007A23C(MemPoolObj *pool, void *ptr) {
    MemPoolObj *mp;
    unsigned long size;

    if (ptr != 0) {
        mp = pool;
        size = (*(unsigned long *)((u8 *)ptr - WORD) & 1) == 0
                   ? ((Block *)*(unsigned long *)((u8 *)ptr - WORD))->max_size
                   : (*(unsigned long *)((u8 *)ptr - 2 * WORD) & ~7) - 2 * WORD;
        if (size <= 68) {
            deallocate_from_fixed_pools(mp, ptr, size);
        } else {
            fn_8007A710(mp, ptr);
        }
    }
}

void *fn_8007A294(MemPoolObj *pool, unsigned long size) {
    void *result;
    MemPoolObj *mp;

    if (size == 0) {
        return 0;
    }
    if (size > (unsigned long)-49) {
        return 0;
    }
    mp = pool;
    if (size <= 68) {
        result = fn_8007A440(mp, size);
    } else {
        result = (void *)fn_8007AA7C(mp, size);
    }
    return result;
}

void deallocate_from_fixed_pools(MemPoolObj *pool, void *ptr, unsigned long size) {
    unsigned long index = 0;
    FixSubBlock *subblock;
    FixBlock *block;
    FixStart *start;
    while (size > lbl_80094EC0[index]) {
        index++;
    }
    start = &pool->fixed[index];
    subblock = (FixSubBlock *)((unsigned char *)ptr - WORD);
    block = subblock->block;
    if (block->free == 0 && start->head != block) {
        if (start->tail == block) {
            start->head = start->head->prev;
            start->tail = start->tail->prev;
        } else {
            block->prev->next = block->next;
            block->next->prev = block->prev;
            block->next = start->head;
            block->prev = block->next->prev;
            block->prev->next = block;
            block->next->prev = block;
            start->head = block;
        }
    }
    subblock->next = block->free;
    block->free = subblock;
    if (--block->allocated == 0) {
        if (start->head == block) {
            start->head = block->next;
        }
        if (start->tail == block) {
            start->tail = block->prev;
        }
        block->prev->next = block->next;
        block->next->prev = block->prev;
        if (start->head == block) {
            start->head = ((void *)0);
        }
        if (start->tail == block) {
            start->tail = ((void *)0);
        }
        fn_8007A710(pool, block);
    }
}

void *fn_8007A440(MemPoolObj *pool, unsigned long size) {
    unsigned long i = 0;
    FixStart *fs;
    FixBlock *b;

    while (size > lbl_80094EC0[i]) {
        i++;
    }
    fs = &pool->fixed[i];
    if (fs->head == 0 || fs->head->free == 0) {
        unsigned long req = 4096;
        unsigned long n = (req - sizeof(FixBlock)) / (lbl_80094EC0[i] + WORD);
        unsigned long n_used, avail;
        unsigned long bsize;

        if (n > 256) {
            n = 256;
        }
        n_used = n;
        while (n >= 10) {
            b = (FixBlock *)fn_8007A9A4(&pool->start, req = n * (lbl_80094EC0[i] + WORD) + sizeof(FixBlock), &avail);
            if (b != 0) {
                break;
            }
            if (avail > sizeof(FixBlock)) {
                n = (avail - sizeof(FixBlock)) / (lbl_80094EC0[i] + WORD);
            } else {
                n = 0;
            }
        }
        if (b == 0 && n < n_used) {
            n = n_used;
            b = (FixBlock *)fn_8007AA7C(pool, req = n * (lbl_80094EC0[i] + WORD) + sizeof(FixBlock));
            if (b == 0) {
                return 0;
            }
        }
        bsize = (*(unsigned long *)((u8 *)b - WORD) & 1) == 0
                    ? ((Block *)*(unsigned long *)((u8 *)b - WORD))->max_size
                    : (*(unsigned long *)((u8 *)b - 2 * WORD) & ~7) - 2 * WORD;
        if (fs->head == 0) {
            fs->head = b;
            fs->tail = b;
        }
        FixBlock_construct(b, fs->tail, fs->head, i, (FixSubBlock *)(b + 1), bsize - sizeof(FixBlock));
        fs->head = b;
    }
    {
    FixSubBlock *p = fs->head->free;
    fs->head->free = p->next;
    fs->head->allocated++;
    if (fs->head->free == 0) {
        fs->head = fs->head->next;
        fs->tail = fs->tail->next;
    }
    return (u8 *)p + WORD;
    }
}

MemPoolObj *AllocPool(void) {
    if (rgn_lbl_801A6658 == 0) {
        __init_pool_obj(&lbl_801A2BE0);
        rgn_lbl_801A6658 = 1;
    }
    return &lbl_801A2BE0;
}

void __init_pool_obj(MemPoolObj *pool) {
    memset(pool, 0, sizeof(MemPoolObj));
}

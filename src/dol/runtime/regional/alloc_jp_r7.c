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


void fn_8007ADF0(Block *ths, unsigned long size) {
    SubBlock *sb;

    ths->size = size | 2 | 1;
    *(unsigned long *)((u8 *)ths + size - 2 * WORD) = ths->size;
    sb = (SubBlock *)((u8 *)ths + sizeof(Block));
    SubBlock_construct(sb, size - 6 * WORD, ths, 0, 0);
    ths->max_size = size - 6 * WORD;
    Block_start(ths) = 0;
    Block_link(ths, sb);
}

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

static inline void SubBlock_set_free(SubBlock *sb) {
    unsigned long this_size = SubBlock_size(sb);

    sb->size &= ~2;
    *(unsigned long *)((char *)sb + this_size) &= ~4;
    *(unsigned long *)((char *)sb + this_size - sizeof(unsigned long)) = this_size;
}

static inline SubBlock *SubBlock_merge_prev(SubBlock *sb, SubBlock **start) {
    unsigned long prev_size;
    SubBlock *prev;

    if (!SubBlock_is_prev_allocated(sb)) {
        prev_size = *(unsigned long *)((char *)sb - sizeof(unsigned long));
        if (prev_size & 2) {
            return sb;
        }
        prev = (SubBlock *)((char *)sb - prev_size);
        SubBlock_set_size(prev, prev_size + SubBlock_size(sb));
        if (*start == sb) {
            *start = (*start)->next;
        }
        sb->next->prev = sb->prev;
        sb->next->prev->next = sb->next;
        return prev;
    }
    return sb;
}

static inline void SubBlock_merge_next(SubBlock *sb, SubBlock **start) {
    SubBlock *next;
    unsigned long this_size;

    next = (SubBlock *)((char *)sb + SubBlock_size(sb));
    if (SubBlock_is_free(next)) {
        this_size = SubBlock_size(sb) + SubBlock_size(next);
        SubBlock_set_size(sb, this_size);
        if (SubBlock_is_free(sb)) {
            *(unsigned long *)((char *)sb + this_size) &= ~4;
        } else {
            *(unsigned long *)((char *)sb + this_size) |= 4;
        }
        if (*start == next) {
            *start = (*start)->next;
        }
        if (*start == next) {
            *start = NULL;
        }
        next->next->prev = next->prev;
        next->prev->next = next->next;
    }
}

static inline void Block_link(Block *bp, SubBlock *sb) {
    SubBlock **start;

    SubBlock_set_free(sb);
    start = &Block_start(bp);
    if (*start != NULL) {
        sb->prev = (*start)->prev;
        sb->prev->next = sb;
        sb->next = *start;
        (*start)->prev = sb;
        *start = sb;
        *start = SubBlock_merge_prev(*start, start);
        SubBlock_merge_next(*start, start);
    } else {
        *start = sb;
        sb->prev = sb;
        sb->next = sb;
    }
    if (bp->max_size < SubBlock_size(*start)) {
        bp->max_size = SubBlock_size(*start);
    }
}

static inline int Block_empty(Block *bp) {
    SubBlock *sb = (SubBlock *)((char *)bp + sizeof(Block));

    return SubBlock_is_free(sb) && SubBlock_size(sb) == Block_size(bp) - 6 * WORD;
}

static inline void SubBlock_construct(SubBlock *ths, unsigned long size_, Block *bp_, int prev_alloc, int this_alloc) {
    ths->block = (Block *)((uptr)bp_ | 0x1);
    ths->size = size_;
    if (prev_alloc) ths->size |= 0x4;
    if (this_alloc) {
        ths->size |= 0x2;
        *(unsigned long *)((char *)ths + size_) |= 0x4;
    } else
        *(unsigned long *)((char *)ths + size_ - sizeof(unsigned long)) = size_;
}

static inline SubBlock *SubBlock_split(SubBlock *ths, unsigned long sz) {
    unsigned long origsize = SubBlock_size(ths);
    int isfree = SubBlock_is_free(ths);
    int isprevalloced = ths->size & 4;
    SubBlock *np = (SubBlock *)((char *)ths + sz);
    Block *bp = SubBlock_block(ths);

    SubBlock_construct(ths, sz, bp, isprevalloced, !isfree);
    SubBlock_construct(np, origsize - sz, bp, !isfree, !isfree);
    if (isfree) {
        np->next = ths->next;
        np->next->prev = np;
        np->prev = ths;
        ths->next = np;
    }
    return np;
}

static inline void Block_unlink(Block *ths, SubBlock *sb) {
    unsigned long this_size;
    unsigned long bsize;

    this_size = SubBlock_size(sb);
    sb->size |= 0x2;
    *(unsigned long *)((char *)sb + this_size) |= 0x4;
    bsize = Block_size(ths);
    if (*(SubBlock **)((char *)ths + bsize - sizeof(unsigned long)) == sb) {
        *(SubBlock **)((char *)ths + bsize - sizeof(unsigned long)) = sb->next;
    }
    if (*(SubBlock **)((char *)ths + bsize - sizeof(unsigned long)) == sb) {
        *(SubBlock **)((char *)ths + bsize - sizeof(unsigned long)) = 0;
        ths->max_size = 0;
    } else {
        sb->next->prev = sb->prev;
        sb->prev->next = sb->next;
    }
}

extern void fn_80079EF0(Block *);
extern uptr fn_80079FA8(u32);

Block *fn_8007AB58(MemPoolObj *pool, u32 arg1);
SubBlock *fn_8007AC0C(Block *ths, unsigned long size);
void fn_8007ADF0(uptr arg0, u32 arg1);

extern void __begin_critical_region(s32);
extern void __end_critical_region(s32);
extern void *memset(void *, int, unsigned long);
MemPoolObj lbl_801A3380 __attribute__((aligned(8)));
u8 lbl_801A6DD8 __attribute__((aligned(8)));
extern const u32 lbl_80094EC0[];

void deallocate_from_fixed_pools(MemPoolObj *pool, void *ptr, unsigned long size);
void *fn_8007A440(MemPoolObj *pool, unsigned long size);
void fn_8007A710(MemPoolObj *pool, void *ptr);
uptr fn_8007A9A4(Block **head, unsigned long size, unsigned long *remaining);
uptr fn_8007AA7C(MemPoolObj *pool, unsigned long size);
void fn_8007A23C(MemPoolObj *pool, void *ptr);
void *fn_8007A294(MemPoolObj *pool, unsigned long size);

static inline MemPoolObj *AllocPool(void) {
    if (lbl_801A6DD8 == 0) {
        memset(&lbl_801A3380, 0, sizeof(MemPoolObj));
        lbl_801A6DD8 = 1;
    }
    return &lbl_801A3380;
}

void fn_8007A150(void *ptr) {
    __begin_critical_region(1);
    fn_8007A23C(AllocPool(), ptr);
    __end_critical_region(1);
}

void *fn_8007A1C0(unsigned long size) {
    void *result;

    __begin_critical_region(1);
    result = fn_8007A294(AllocPool(), size);
    __end_critical_region(1);
    return result;
}

void fn_8007A23C(MemPoolObj *pool, void *ptr) {
    unsigned long size;

    if (ptr != 0) {
        size = *(unsigned long *)((u8 *)ptr - WORD);
        if ((size & 1) == 0) {
            size = ((Block *)size)->max_size;
        } else {
            size = (*(unsigned long *)((u8 *)ptr - 2 * WORD) & ~7) - 2 * WORD;
        }
        if (size <= 68) {
            deallocate_from_fixed_pools(pool, ptr, size);
        } else {
            fn_8007A710(pool, ptr);
        }
    }
}

void *fn_8007A294(MemPoolObj *pool, unsigned long size) {
    if (size == 0) {
        return 0;
    }
    if (size > (unsigned long)-49) {
        return 0;
    }
    if (size <= 68) {
        return fn_8007A440(pool, size);
    }
    return (void *)fn_8007AA7C(pool, size);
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
    if (block->free == ((void *)0) && start->head != block) {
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

static inline void FixBlock_construct(FixBlock *ths, FixBlock *prev, FixBlock *next, unsigned long index, unsigned long size) {
    unsigned long csize = lbl_80094EC0[index];
    unsigned long stride = csize + WORD;
    unsigned long n;
    unsigned long i;
    char *p;
    n = (size - sizeof(FixBlock)) / stride;
    p = (char *)ths + sizeof(FixBlock);
    ths->prev = prev;
    ths->next = next;
    prev->next = ths;
    next->prev = ths;
    ths->client_size = csize;
    for (i = 0; i < n - 1; i++) {
        char *q = p + stride;
        ((FixSubBlock *)p)->block = ths;
        ((FixSubBlock *)p)->next = (FixSubBlock *)q;
        p = q;
    }
    ((FixSubBlock *)p)->block = ths;
    ((FixSubBlock *)p)->next = 0;
    ths->free = (FixSubBlock *)(ths + 1);
    ths->allocated = 0;
}

static inline FixBlock * fn_8007A440_read_pointer(FixStart * owner) { return owner->tail->next; }
static inline FixBlock * fn_8007A440_read_pointer_(FixStart * owner) { return owner->head; }

void *fn_8007A440(MemPoolObj *pool, unsigned long size) {
    FixBlock * *fzgx_value;
    FixBlock * fzgx_live;
    unsigned long i = 0;
    FixStart *fs;
    FixBlock *b;
    FixSubBlock *p;
    while (size > lbl_80094EC0[i]) {
        i++;
    }
    fs = &pool->fixed[i];
    if (fs->head == 0 || fs->head->free == 0) {
        unsigned long n = (4096 - sizeof(FixBlock)) / (lbl_80094EC0[i] + WORD);
        unsigned long n_used, avail;
        unsigned long bsize;
        if (n > 256) n = 256;
        n_used = n;
        while (n >= 10) {
            b = (FixBlock *)fn_8007A9A4(&pool->start, n * (lbl_80094EC0[i] + WORD) + sizeof(FixBlock), &avail);
            if (b != 0) break;
            if (avail > sizeof(FixBlock))
                n = (avail - sizeof(FixBlock)) / (lbl_80094EC0[i] + WORD);
            else
                n = 0;
        }
        if (b == 0 && n < n_used) {
            b = (FixBlock *)fn_8007AA7C(pool, n_used * (lbl_80094EC0[i] + WORD) + sizeof(FixBlock));
            if (b == 0) return 0;
        }
        bsize = *(unsigned long *)((unsigned char *)b - WORD);
        if ((bsize & 1) == 0)
            bsize = ((Block *)bsize)->max_size;
        else
            bsize = (*(unsigned long *)((unsigned char *)b - 2 * WORD) & ~7) - 2 * WORD;
        if (fs->head == 0) {
            fs->head = b;
            fzgx_value = &(fs->tail);
            *fzgx_value = b;
        }
        fzgx_live = fn_8007A440_read_pointer_(fs);
        FixBlock_construct(b, fs->tail, fzgx_live, i, bsize);
        fs->head = b;
    }
    fzgx_live = fs->head;
    b = fzgx_live;
    p = b->free;
    b->free = p->next;
    fzgx_live = fs->head;
    fzgx_live->allocated++;
    if (fs->head->free == 0) {
        fzgx_live = fs->head;
        fs->head = fzgx_live->next;
        fs->tail = fn_8007A440_read_pointer(fs);
    }
    return (unsigned char *)p + WORD;
}

void fn_8007A710(MemPoolObj *pool, void *ptr) {
    SubBlock *sb = (SubBlock *)((char *)ptr - 2 * WORD);
    Block *bp = SubBlock_block(sb);
    Block *next;

    Block_link(bp, sb);
    if (Block_empty(bp)) {
        next = bp->next;
        if (next == bp) {
            next = NULL;
        }
        if (pool->start == bp) {
            pool->start = next;
        }
        if (next != NULL) {
            next->prev = bp->prev;
            next->prev->next = next;
        }
        bp->next = NULL;
        bp->prev = NULL;
        fn_80079EF0(bp);
    }
}

uptr fn_8007A9A4(Block **head, unsigned long size, unsigned long *remaining) {
    Block *node;
    uptr result;

    size = (size + 2 * WORD + 7) & ~7;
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
                /* both exits leave through the single return below */
                goto found;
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

uptr fn_8007AA7C(MemPoolObj *pool, unsigned long arg1) {
    Block *block;
    u32 size;
    uptr result;

    size = (u32)((arg1 + 2 * WORD + 7) & ~7);
    if (size < 80) {
        size = 80;
    }
    if (pool->start != 0) {
        block = pool->start;
    } else {
        block = fn_8007AB58(pool, size);
    }
    if (block == 0) {
        return 0;
    }
    do {
        if (size <= block->max_size) {
            result = (uptr)fn_8007AC0C(block, size);
            if (result != 0) {
                pool->start = block;
                /* both search paths leave through the single return below */
                goto found;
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

Block *fn_8007AB58(MemPoolObj *pool, u32 arg1) {
    Block *block;
    u32 size;

    size = (arg1 + 6 * WORD + 7) & ~0x7;
    if (size < 0x10000) {
        size = 0x10000;
    }
    block = (Block *)fn_80079FA8(size);
    if (block == 0) {
        return 0;
    }
    fn_8007ADF0((uptr)block, size);
    if (pool->start != 0) {
        block->prev = pool->start->prev;
        block->prev->next = block;
        block->next = pool->start;
        pool->start->prev = block;
        pool->start = block;
    } else {
        pool->start = block;
        block->prev = block;
        block->next = block;
    }
    return block;
}

SubBlock *fn_8007AC0C(Block *ths, unsigned long size) {
    SubBlock *st;
    SubBlock *sb;
    unsigned long sb_size;
    unsigned long max_found;

    st = Block_start(ths);
    if (st == 0) {
        ths->max_size = 0;
        return 0;
    }
    sb = st;
    sb_size = SubBlock_size(sb);
    max_found = sb_size;
    while (sb_size < size) {
        sb = sb->next;
        sb_size = SubBlock_size(sb);
        if (max_found < sb_size) {
            max_found = sb_size;
        }
        if (sb == st) {
            ths->max_size = max_found;
            return 0;
        }
    }
    if (sb_size - size >= 80) {
        SubBlock_split(sb, size);
    }
    Block_start(ths) = sb->next;
    Block_unlink(ths, sb);
    return sb;
}
#ifdef __MWERKS__
#pragma opt_propagation off
#endif
void fn_8007ADF0(uptr arg0, u32 arg1) {
    unsigned long total;
    uptr next;
    unsigned long size;
    uptr previous;
    unsigned long size_2;
    uptr current;
    unsigned long off;
    uptr end;
    uptr block;
    block = arg0 + 4 * WORD;
    *(unsigned long *)(arg0 + 3 * WORD) = arg1 | 3;
    *(unsigned long *)(arg0 + arg1 - 2 * WORD) = *(unsigned long *)(arg0 + 3 * WORD);
    *(unsigned long *)(arg0 + 5 * WORD) = arg0 | 1;
    *(unsigned long *)(arg0 + 4 * WORD) = arg1 - 6 * WORD;
    end = ((arg1) + block);
    *(unsigned long *)(end - 7 * WORD) = arg1 - 6 * WORD;
    *(unsigned long *)(arg0 + 2 * WORD) = arg1 - 6 * WORD;
    *(unsigned long *)(arg0 + (*(unsigned long *)(arg0 + 3 * WORD) & ~7) - WORD) = 0;
    size = *(unsigned long *)(4 * WORD + arg0) & ~7;
    *(unsigned long *)(arg0 + 4 * WORD) &= ~2;
    {
        uptr end_2;
        end_2 = block + size;
        *(unsigned long *)end_2 &= ~4;
        *(unsigned long *)(end_2 - WORD) = size;
    }
    off = (*(unsigned long *)(arg0 + 3 * WORD) & ~7) - WORD;
    if (*(unsigned long *)(arg0 + off) != 0) {
        *(unsigned long *)(block + 2 * WORD) = *(unsigned long *)(*(uptr *)(arg0 + off) + 2 * WORD);
        *(unsigned long *)(*(uptr *)(block + 2 * WORD) + 3 * WORD) = block;
        *(unsigned long *)(block + 3 * WORD) = *(unsigned long *)(arg0 + off);
        *(unsigned long *)(*(uptr *)(arg0 + off) + 2 * WORD) = block;
        *(unsigned long *)(arg0 + off) = block;
        current = *(unsigned long *)(arg0 + off);
        if (!(*(unsigned long *)current & 4)) {
            size_2 = *(unsigned long *)(current - WORD);
            if (size_2 & 2) {
                previous = current;
            } else {
                previous = current - size_2;
                *(unsigned long *)previous &= 7;
                *(unsigned long *)previous |= (size_2 + (*(unsigned long *)current & ~7)) & ~7;
                if (!(*(unsigned long *)previous & 2)) {
                    total = size_2 + (*(unsigned long *)current & ~7);
                    *(unsigned long *)(previous + total - WORD) = total;
                }
                {
                    unsigned long head = *(unsigned long *)(arg0 + off);
                    if (head == current) {
                        *(unsigned long *)(arg0 + off) = *(unsigned long *)(*(uptr *)(arg0 + off) + 3 * WORD);
                    }
                }
                *(unsigned long *)(*(uptr *)(current + 3 * WORD) + 2 * WORD) = *(unsigned long *)(current + 2 * WORD);
                *(unsigned long *)(*(uptr *)(*(uptr *)(current + 3 * WORD) + 2 * WORD) + 3 * WORD) = *(unsigned long *)(current + 3 * WORD);
            }
        } else {
            previous = current;
        }
        *(unsigned long *)(arg0 + off) = previous;
        current = *(unsigned long *)(arg0 + off);
        size_2 = *(unsigned long *)current & ~7;
        size = current + size_2;
        next = size;
        if (!(*(unsigned long *)next & 2)) {
            total = size_2 + (*(unsigned long *)next & ~7);
            *(unsigned long *)current &= 7;
            *(unsigned long *)current |= total & ~7;
            if (!(*(unsigned long *)current & 2)) {
                *(unsigned long *)(current + total - WORD) = total;
            }
            if (!(*(unsigned long *)current & 2)) {
                *(unsigned long *)(current + total) &= ~4;
            } else {
                *(unsigned long *)(current + total) |= 4;
            }
            {
                unsigned long head = *(unsigned long *)(arg0 + off);
                if (head == next) {
                    *(unsigned long *)(arg0 + off) = *(unsigned long *)(*(uptr *)(arg0 + off) + 3 * WORD);
                }
            }
            {
                unsigned long head = *(unsigned long *)(arg0 + off);
                if (head == next) {
                    *(unsigned long *)(arg0 + off) = 0;
                }
            }
            *(unsigned long *)(*(uptr *)(next + 3 * WORD) + 2 * WORD) = *(unsigned long *)(next + 2 * WORD);
            *(unsigned long *)(*(uptr *)(next + 2 * WORD) + 3 * WORD) = *(unsigned long *)(next + 3 * WORD);
        }
    } else {
        *(unsigned long *)(arg0 + off) = block;
        *(unsigned long *)(block + 2 * WORD) = block;
        *(unsigned long *)(block + 3 * WORD) = block;
    }
    {
        uptr head = *(unsigned long *)(arg0 + off);
        unsigned long maximum = *(unsigned long *)(arg0 + 2 * WORD);
        unsigned long available = *(unsigned long *)head & ~7;
        if (maximum < available) {
            *(unsigned long *)(arg0 + 2 * WORD) = available;
        }
    }
}
#ifdef __MWERKS__
#pragma opt_propagation reset
#endif

#include "types.h"
#include "layout_check.h"

/* A modified Dolphin SDK OSAlloc: the heap state can be switched between eight saved contexts. */

#define ALIGNMENT 32

#define InRange(cell, arenaStart, arenaEnd) ((uptr)arenaStart <= (uptr)cell) && ((uptr)cell < (uptr)arenaEnd)
#define OFFSET(n, a) (((uptr)(n)) & ((a) - 1))

/* The cell header is 0x20 bytes on retail and must stay so on every target: every heap block pays one header, and with the
 * pointers and the `long` widened the header became 0x40 bytes (M-105: heap 2 short by 28 KB). The pad takes what
 * the three members leave of the 0x20 bytes (0x14 on retail). */
typedef struct Cell {
    struct Cell *prev;
    struct Cell *next;
    long size;
    u8 pad_C[0x20 - 2 * sizeof(struct Cell *) - sizeof(long)];
} Cell;
CHECK_SIZE_FIXED(Cell, 0x20);

#define HEADERSIZE ((sizeof(Cell) + ALIGNMENT - 1) & ~(ALIGNMENT - 1))
#define MINOBJSIZE (HEADERSIZE + ALIGNMENT)

typedef struct HeapDesc {
    long size;
    Cell *free;
    Cell *allocated;
} HeapDesc;

typedef struct HeapContext {
    int currHeap;
    HeapDesc *heapArray;
    int numHeaps;
    void *arenaStart;
    void *arenaEnd;
} HeapContext;

extern void OSReport(const char *msg, ...);

extern int lbl_801A6410;            /* __OSCurrHeap */
extern HeapContext lbl_8015BE40[8]; /* saved heap contexts */
extern HeapContext lbl_8015BEE0;    /* the state a context switch displaced */
extern int lbl_801A6730;            /* active context, -1 for none */
extern int lbl_801A6734;
extern void *lbl_801A6738;          /* ArenaEnd */
extern void *lbl_801A673C;          /* ArenaStart */
extern int lbl_801A6740;            /* NumHeaps */
extern HeapDesc *lbl_801A6744;      /* HeapArray */

#define CurrHeap lbl_801A6410
#define HeapArray lbl_801A6744
#define NumHeaps lbl_801A6740
#define ArenaStart lbl_801A673C
#define ArenaEnd lbl_801A6738

void *fn_80009830(int heap, u32 size, const char *file, int line);
void fn_80009AA8(int heap, void *ptr, const char *file, int line);
long fn_80009CD4(void *ptr, u32 size, const char *file, int line);
void fn_80009468(void *arena);
void fn_8000951C(sptr heap);
void fn_800095A4(void);
int fn_80008FB0(void *start, void *end);

void *fn_80008E34(int heap, u32 size) {
    return fn_80009830(heap, size, "", 0);
}

void fn_80008E5C(int heap, void *ptr) {
    fn_80009AA8(heap, ptr, "", 0);
}

int fn_80008E84(int heap) {
    int prev;

    fn_8000951C(heap);
    prev = CurrHeap;
    CurrHeap = heap;
    fn_800095A4();
    return prev;
}

void *fn_80008EC8(void *arenaStart, void *arenaEnd, int maxHeaps) {
    u32 arraySize;
    int i;
    HeapDesc *hd;
    u8 *end;
    void *start;

    arraySize = maxHeaps * sizeof(HeapDesc);
    HeapArray = arenaStart;
    NumHeaps = maxHeaps;
    for (i = 0; i < NumHeaps; i++) {
        hd = &HeapArray[i];
        hd->size = -1;
        hd->free = hd->allocated = NULL;
    }
    end = (u8 *)HeapArray + arraySize;
    ArenaEnd = (void *)((uptr)arenaEnd & ~(ALIGNMENT - 1));
    CurrHeap = -1;
    start = (void *)(((uptr)end + ALIGNMENT - 1) & ~(ALIGNMENT - 1));
    ArenaStart = start;
    fn_80009468(end);
    return start;
}

int fn_80008F60(void *start, void *end) {
    lbl_801A6734 = 0;
    return fn_80008FB0(start, end);
}

int fn_80008F88(void *start, void *end) {
    lbl_801A6734 = 1;
    return fn_80008FB0(start, end);
}

int fn_80008FB0(void *start, void *end) {
    int heap;
    HeapDesc *hd;
    Cell *cell;

    fn_8000951C((sptr)start);
    start = (void *)(((uptr)start + ALIGNMENT - 1) & ~(ALIGNMENT - 1));
    end = (void *)((uptr)end & ~(ALIGNMENT - 1));
    hd = HeapArray;
    heap = 0;
    while (heap < NumHeaps) {
        if (hd->size < 0) {
            hd->size = (u8 *)end - (u8 *)start;
            cell = (Cell *)start;
            cell->prev = NULL;
            cell->next = NULL;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = NULL;
            fn_800095A4();
            return heap;
        }
        hd++;
        heap++;
    }
    fn_800095A4();
    return -1;
}

void fn_80009064(int heap) {
    fn_8000951C(heap);
    HeapArray[heap].size = -1;
    fn_800095A4();
}

#define CHECK(line, condition)                                          \
    if (!(condition)) {                                                 \
        OSReport("OSCheckHeap: Failed " #condition " in %d", line);     \
        fn_800095A4();                                                  \
        return -1;                                                      \
    }

long fn_800090A4(int heap) {
    HeapDesc *hd;
    Cell *cell;
    long atotal = 0;
    long ftotal = 0;
    long free = 0;
    long total;

    fn_8000951C(heap);
    CHECK(0x350, HeapArray);
    CHECK(0x351, 0 <= heap && heap < NumHeaps);

    hd = &HeapArray[heap];
    CHECK(0x354, 0 <= hd->size);

    CHECK(0x356, hd->allocated == NULL || hd->allocated->prev == NULL);

    for (cell = hd->allocated; cell; cell = cell->next) {
        CHECK(0x359, InRange(cell, ArenaStart, ArenaEnd));
        CHECK(0x35A, OFFSET(cell, ALIGNMENT) == 0);
        CHECK(0x35B, cell->next == NULL || cell->next->prev == cell);
        CHECK(0x35C, MINOBJSIZE <= cell->size);
        CHECK(0x35D, OFFSET(cell->size, ALIGNMENT) == 0);

        atotal += cell->size;
        CHECK(0x360, 0 < atotal && atotal <= hd->size);
    }

    CHECK(0x368, hd->free == NULL || hd->free->prev == NULL);

    for (cell = hd->free; cell; cell = cell->next) {
        CHECK(0x36B, InRange(cell, ArenaStart, ArenaEnd));
        CHECK(0x36C, OFFSET(cell, ALIGNMENT) == 0);
        CHECK(0x36D, cell->next == NULL || cell->next->prev == cell);
        CHECK(0x36E, MINOBJSIZE <= cell->size);
        CHECK(0x36F, OFFSET(cell->size, ALIGNMENT) == 0);
        CHECK(0x370, cell->next == NULL || (char*) cell + cell->size < (char*) cell->next);

        ftotal += cell->size;
        free += cell->size - HEADERSIZE;
        CHECK(0x374, 0 < ftotal && ftotal <= hd->size);
    }

    total = ftotal + atotal;
    CHECK(0x37C, total == hd->size);

    fn_800095A4();
    return free;
}

void fn_80009468(void *arena) {
    HeapContext *context;
    int i;

    for (i = 0, context = lbl_8015BE40; i < 8; i++, context++) {
        context->currHeap = -1;
        context->heapArray = NULL;
        context->numHeaps = 0;
        context->arenaStart = NULL;
        context->arenaEnd = NULL;
    }
    lbl_801A6730 = -1;
}

void fn_8000951C(sptr heap) {
    if (lbl_801A6730 != -1) {
        lbl_8015BEE0.currHeap = CurrHeap;
        lbl_8015BEE0.heapArray = HeapArray;
        lbl_8015BEE0.numHeaps = NumHeaps;
        lbl_8015BEE0.arenaStart = ArenaStart;
        lbl_8015BEE0.arenaEnd = ArenaEnd;
        CurrHeap = lbl_8015BE40[lbl_801A6730].currHeap;
        HeapArray = lbl_8015BE40[lbl_801A6730].heapArray;
        NumHeaps = lbl_8015BE40[lbl_801A6730].numHeaps;
        ArenaStart = lbl_8015BE40[lbl_801A6730].arenaStart;
        ArenaEnd = lbl_8015BE40[lbl_801A6730].arenaEnd;
    }
}

void fn_800095A4(void) {
    if (lbl_801A6730 != -1) {
        lbl_8015BE40[lbl_801A6730].currHeap = CurrHeap;
        lbl_8015BE40[lbl_801A6730].heapArray = HeapArray;
        lbl_8015BE40[lbl_801A6730].numHeaps = NumHeaps;
        lbl_8015BE40[lbl_801A6730].arenaStart = ArenaStart;
        lbl_8015BE40[lbl_801A6730].arenaEnd = ArenaEnd;
        CurrHeap = lbl_8015BEE0.currHeap;
        HeapArray = lbl_8015BEE0.heapArray;
        NumHeaps = lbl_8015BEE0.numHeaps;
        ArenaStart = lbl_8015BEE0.arenaStart;
        ArenaEnd = lbl_8015BEE0.arenaEnd;
    }
}

HeapDesc *fn_8000961C(int heap) {
    HeapDesc *hd;

    fn_8000951C(heap);
    if (heap < 0 || heap >= NumHeaps) {
        fn_800095A4();
        return NULL;
    }
    hd = &HeapArray[heap];
    if (hd->size < 0) {
        fn_800095A4();
        return NULL;
    }
    fn_800095A4();
    return hd;
}

static inline Cell *DLAddFront(Cell *list, Cell *cell) {
    cell->next = list;
    cell->prev = NULL;
    if (list != NULL) {
        list->prev = cell;
    }
    return cell;
}

static inline Cell *DLExtract(Cell *list, Cell *cell) {
    if (cell->next != NULL) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == NULL) {
        list = cell->next;
    } else {
        cell->prev->next = cell->next;
    }
    return list;
}

static inline Cell *DLInsert(Cell *list, Cell *cell) {
    Cell *prev;
    Cell *next;

    for (next = list, prev = NULL; next != NULL; prev = next, next = next->next) {
        if (cell <= next) {
            break;
        }
    }
    cell->next = next;
    cell->prev = prev;
    if (next != NULL) {
        next->prev = cell;
        if ((u8 *)cell + cell->size == (u8 *)next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next != NULL) {
                next->prev = cell;
            }
        }
    }
    if (prev != NULL) {
        prev->next = cell;
        if ((u8 *)prev + prev->size == (u8 *)cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next != NULL) {
                next->prev = prev;
            }
        }
        return list;
    }
    return cell;
}

/* WARNING: compiler-diff device, not original code: hd and list live in an inner block so that they
   take retail's registers (inner-scope locals are numbered below the function's own). */
void *fn_80009830(int heap, u32 size, const char *file, int line) {
    Cell *cell;
    Cell *next;
    Cell *prev;
    Cell *newCell;
    Cell *t;
    long allocSize;
    long leftoverSize;

    fn_8000951C(heap);
    {
        HeapDesc *hd;
        Cell *list;

        hd = &HeapArray[heap];
        allocSize = (size + HEADERSIZE + ALIGNMENT - 1) & ~(ALIGNMENT - 1);
        list = hd->free;
        for (cell = list; cell != NULL; cell = cell->next) {
            if (allocSize <= cell->size) {
                break;
            }
        }
        if (cell == NULL) {
            fn_800095A4();
            return NULL;
        }
        leftoverSize = cell->size - allocSize;
        if (leftoverSize < MINOBJSIZE) {
            t = cell->next;
            if (t != NULL) {
                t->prev = cell->prev;
            }
            next = cell->prev;
            if (next == NULL) {
                list = cell->next;
            } else {
                next->next = cell->next;
            }
            hd->free = list;
        } else {
            cell->size = allocSize;
            newCell = (Cell *)((u8 *)cell + allocSize);
            newCell->size = leftoverSize;
            newCell->prev = cell->prev;
            newCell->next = cell->next;
            prev = newCell->next;
            if (prev != NULL) {
                prev->prev = newCell;
            }
            next = newCell->prev;
            if (next != NULL) {
                next->next = newCell;
            } else {
                hd->free = newCell;
            }
        }
        prev = hd->allocated;
        cell->next = prev;
        cell->prev = NULL;
        if (prev != NULL) {
            prev->prev = cell;
        }
        hd->allocated = cell;
    }
    fn_800095A4();
#ifndef __MWERKS__
    /* A heap block keeps what its last owner wrote, and on the host those words are addresses that differ by machine (M-170: arena slice 309 of the
     * console / emulator comparison). Zero what is handed out, as M-166 does for the ordering table pool; zero is a state the game has to accept
     * from a block it has not written yet. */
    __builtin_memset((u8 *)cell + HEADERSIZE, 0, size);
#endif
    return (u8 *)cell + HEADERSIZE;
}


void fn_80009AA8(int heap, void *ptr, const char *file, int line) {
    HeapDesc *hd;
    Cell *cell;

    fn_8000951C(heap);
    cell = (Cell *)((u8 *)ptr - HEADERSIZE);
    hd = &HeapArray[heap];
    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
    fn_800095A4();
}

long fn_80009CAC(void *ptr, u32 size) {
    return fn_80009CD4(ptr, size, "", 0);
}

static inline Cell *find_block(Cell *list, Cell *cell) {
    while (list) {
        if (list == cell) return list;
        list = list->next;
    }
    return NULL;
}

long fn_80009CD4(void *ptr, u32 size, const char *file, int line) {
    int heap;
    HeapDesc *hd;
    Cell *cell;
    long oldSize;
    long leftover;
    long newSize;
    Cell *newCell;
    long freed;

    /* WARNING: compiler-diff device, not original code: the volatile read keeps the current heap */
    /* loaded before the context switch, as retail does. */
    heap = *(volatile int *)&CurrHeap;
    fn_8000951C(0);
    cell = (Cell *)((u8 *)ptr - HEADERSIZE);
    oldSize = cell->size;
    hd = &HeapArray[heap];
    /* Shrink only when the remainder can hold a cell header (64 bytes on retail, MINOBJSIZE there). */
    if (!find_block(hd->free, (Cell *)((u8 *)cell + oldSize)) && oldSize <= size + 2 * HEADERSIZE) return 0;
    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
    newSize = (size + HEADERSIZE + ALIGNMENT - 1) & ~(ALIGNMENT - 1);
    newCell = (Cell *)((u8 *)cell + newSize);
    freed = oldSize - newSize;
    leftover = cell->size;
    cell->size = newSize;
    newCell->size = leftover - newSize;
    newCell->prev = cell->prev;
    newCell->next = cell->next;
    if (newCell->next != NULL) newCell->next->prev = newCell;
    if (newCell->prev != NULL) newCell->prev->next = newCell;
    else hd->free = newCell;
    hd->allocated = DLAddFront(hd->allocated, cell);
    fn_800095A4();
    return -freed;
}


long fn_80009FA4(int heap) {
    return HeapArray[heap].size;
}

long fn_80009FB4(void *ptr) {
    return ((Cell *)((u8 *)ptr - HEADERSIZE))->size;
}

#ifndef __MWERKS__
/* Host only: what a failed allocation needs to say whether the heap is full or fragmented (M-105). Reads the lists the
 * way OSCheckHeap does but never trusts them: a damaged list ends the walk instead of faulting. freeBytes sums the
 * payload of every free cell, largestFree is the biggest single payload, blocks counts the allocated cells; a negative
 * blocks means the lists were not walkable. */
void fzgx_heap_stats(int heap, long *freeBytes, long *largestFree, long *blocks) {
    HeapDesc *hd;
    Cell *cell;
    long n;

    *freeBytes = 0;
    *largestFree = 0;
    *blocks = 0;
    fn_8000951C(heap);
    if (HeapArray == NULL || heap < 0 || heap >= NumHeaps || HeapArray[heap].size < 0) {
        *blocks = -1;
        fn_800095A4();
        return;
    }
    hd = &HeapArray[heap];
    for (cell = hd->free, n = 0; cell != NULL; cell = cell->next, n++) {
        if ((uptr)cell < (uptr)ArenaStart || (uptr)cell >= (uptr)ArenaEnd || n > 0x100000 || cell->size < (long)HEADERSIZE) {
            *blocks = -1;
            fn_800095A4();
            return;
        }
        *freeBytes += cell->size - HEADERSIZE;
        if (cell->size - (long)HEADERSIZE > *largestFree) {
            *largestFree = cell->size - HEADERSIZE;
        }
    }
    for (cell = hd->allocated, n = 0; cell != NULL; cell = cell->next, n++) {
        if ((uptr)cell < (uptr)ArenaStart || (uptr)cell >= (uptr)ArenaEnd || n > 0x100000) {
            *blocks = -1;
            fn_800095A4();
            return;
        }
    }
    *blocks = n;
    fn_800095A4();
}
#endif

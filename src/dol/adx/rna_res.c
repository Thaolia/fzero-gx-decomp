#include "types.h"
#include "fzgx_interior.h"

/* --- dol/fn_8005BE68.c --- */
/* --- dol/fn_8005BE68.c --- */
typedef struct RNAResource {
    int used;
    u32 buffer;
    u32 size;
} RNAResource;

u32 fn_8005BE68(RNAResource *resource) {
    if (resource == 0) {
        return 0;
    }
    return resource->size;
}

/* --- dol/fn_8005BE80.c --- */
typedef struct {
    int unk00;
    int unk04;
} Fn8005BE80Object;

int fn_8005BE80(Fn8005BE80Object* object) {
    if (object == 0) {
        return 0;
    }
    return object->unk04;
}

/* --- dol/fn_8005BE98.c --- */
struct fn_8005BE98_Arg0 {
    u32 unk_0;
};

void fn_8005BE98(struct fn_8005BE98_Arg0 *arg0) {
    if (arg0 == 0) { return; }
    arg0->unk_0 = 0;
}

/* --- dol/RNARES_Create.c --- */

void fn_8005A5BC(const char *message);

#ifdef __MWERKS__
extern RNAResource lbl_80192BE4[32];
#else
/* Retail .bss places this table right after lbl_80192BD0's five words, and fn_8005BFB4_Globals
 * reads it as that object's entries; elsewhere it is that member of the one definition below. */
FZGX_OWNER(lbl_80192BD0);
#define lbl_80192BE4 ((RNAResource *)(lbl_80192BD0__fzgx_owner + 0x14))
#endif

RNAResource *RNARES_Create(void) {
    int i;
    RNAResource *resource;
    for (i = 0; i < 32; i++) {
        if (lbl_80192BE4[i].used == 0) {
            break;
        }
    }
    if (i == 32) {
        fn_8005A5BC("E1070313:Not enough RNARES handle.\n");
        return 0;
    }
    resource = &lbl_80192BE4[i];
    resource->used = 1;
    return resource;
}

/* --- dol/fn_8005BFB4.c --- */
typedef struct RNAResEntry {
    s32 used;
    u32 unk_4;
    u32 unk_8;
} RNAResEntry;

typedef struct fn_8005BFB4_Globals {
    u32 count;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    RNAResEntry entries[32];
} fn_8005BFB4_Globals;

extern fn_8005BFB4_Globals lbl_80192BD0;
#ifndef __MWERKS__
/* dol/data/lbl_80192BD0.c gives the PowerPC build its two objects; elsewhere they are one. */
fn_8005BFB4_Globals lbl_80192BD0;
#endif
extern u32 ARFree(u32 *);
extern void fn_8005A5BC(const char *message);
extern char lbl_800929AC[43];
extern void *memset(void *, int, u32);

void fn_8005BFB4(void) {
    fn_8005BFB4_Globals *p;
    RNAResEntry *e;
    u32 stamp;
    u32 zero;
    u32 i;
    u32 k;
    u32 j;

    p = &lbl_80192BD0;
    if (--p->count == 0) {
        e = &p->entries[0];
        zero = 0;
        for (i = 0; i < 32; i++) {
            if (e->used == 1 && e != 0) {
                e->used = zero;
            }
            e++;
        }
        e = &p->entries[0];
        memset(e, 0, 0x180);
        if (((0) == (p->unk_4))) {
            ARFree(&stamp);
            if (stamp != p->unk_C) {
                fn_8005A5BC(lbl_800929AC);
            }
            p->unk_8 = 0;
            p->unk_C = 0;
            p->unk_10 = 0;
        }
    }
}

extern u32 ARAlloc(u32);
extern void *memset(void *, int, u32);

#pragma opt_propagation off
void fn_8005C120(void) {
    u32 off;
    u32 fzgx_value;
    u32 addr;
    fn_8005BFB4_Globals *s = &lbl_80192BD0;
    if (s->count == 0) {
        u32 i;
        u32 n;
        u32 base;
        RNAResEntry *e;
        if (s->unk_4 == 0) {
            s->unk_8 = 32;
            s->unk_C = 0x40000;
            s->unk_10 = ARAlloc(0x40000);
        }
        memset(s->entries, 0, 0x180);
        n = s->unk_8;
        base = s->unk_10;
        off = 0;
        e = s->entries;
        i = 0;
        for (; n > i; n--) {
            addr = base + off;
            e->unk_4 = addr >> 1;
            fzgx_value = 0x1000;
            e->unk_8 = fzgx_value;
            off += 0x2000;
            e++;
        }
    }
    s->count++;
}
#pragma opt_propagation reset

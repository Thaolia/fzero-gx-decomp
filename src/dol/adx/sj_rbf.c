#include "types.h"
#include "sofdec/sj.h"

extern void fn_800576DC(void);
extern u32 fn_80057728(void);
extern void *memset(void *dst, int val, u32 n);
extern u32 lbl_8018B2A0[];
#ifdef __MWERKS__
extern u32 lbl_8018B2A4[];
#endif
extern u8 lbl_80132300[];
extern u8 lbl_80092330[];
extern const f32 lbl_8009232C[];


/* SJ ring buffer object (0x40 bytes on PowerPC), SJRBF_MAX_OBJECTS of them in lbl_8018B2A4. */
typedef struct SJRingBuffer {
    const SJInterface *interface;
    s32 used;
    const void *uuid;
    s32 write_avail;
    s32 read_avail;
    s32 read_pos;
    s32 write_pos;
    u8 *base;
    s32 size;
    s32 mirror;
    s32 count[2][2];
    SJErrorCallback callback;
    void *callback_arg;
} SJRingBuffer;

#define SJRBF_MAX_OBJECTS 256
#ifndef __MWERKS__
/* dol/data/lbl_8018B2A0.c gives the PowerPC build its extent; elsewhere the table is typed here. */
SJRingBuffer lbl_8018B2A4[SJRBF_MAX_OBJECTS];
#endif

u32 fn_80057D88(uptr arg0, u32 arg1, u32 arg2) {
    u8 *ptr = (u8 *)arg0 + (arg1 << 3);
    ptr += arg2 << 2;
    return *(u32 *)(ptr + ((uptr)&((SJRingBuffer *)0)->count));
}

u32 fn_80057DA0(SJRingBuffer *arg0) {
    return arg0->mirror;
}

u32 fn_80057DA8(SJRingBuffer *arg0) {
    return arg0->size;
}

u8 *fn_80057DB0(SJRingBuffer *arg0) {
    return arg0->base;
}

int fn_80057DB8(SJRingBuffer *object, int mode, int limit, int *result) {
    s32 value;
    s32 clamped;

    fn_80057728();
    if (mode == 0) {
        value = object->mirror;
        value += object->size - object->read_pos;
        if (object->read_avail < value) {
            value = object->read_avail;
        }
        clamped = limit;
        if (value < limit) {
            clamped = value;
        }
        mode = clamped;
    } else if (mode == 1) {
        value = object->mirror;
        value += object->size - object->write_pos;
        if (object->write_avail < value) {
            value = object->write_avail;
        }
        clamped = limit;
        if (value < limit) {
            clamped = value;
        }
        mode = clamped;
    } else {
        mode = 0;
        if (object->callback != 0) {
            object->callback(object->callback_arg, -3);
        }
    }
    *result = mode;
    fn_800576DC();
    return !(limit - mode);
}

#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: SJ's unget_chunk returns nothing, but only a
   value-returning early exit keeps retail's `bne; b` branch pair (`return;` folds it into one beq). */
u32 fn_80057EC4(SJRingBuffer *arg0, s32 arg1, SJCK *arg2)
#else
void fn_80057EC4(SJRingBuffer *arg0, s32 arg1, SJCK *arg2)
#endif
{
    SJErrorCallback temp_r12;
    s32 t;
    s32 a;
    s32 b;

    if (arg2->len > 0) {
        if (arg2->data == 0) {
#ifdef __MWERKS__
            return (uptr)arg0;
#else
            return;
#endif
        }
        fn_80057728();
        if (arg1 == 0) {
            t = arg0->size;
            a = arg0->read_pos + t - arg2->len;
            b = arg2->data - arg0->base;
            if (a % t == b % t) {
                arg0->read_pos = a % t;
                arg0->read_avail += arg2->len;
            } else {
                temp_r12 = arg0->callback;
                if (temp_r12 != NULL) {
                    temp_r12(arg0->callback_arg, -3);
                }
            }
            arg0->count[0][0] -= arg2->len;
        } else if (arg1 == 1) {
            t = arg0->size;
            a = arg0->write_pos + t - arg2->len;
            b = arg2->data - arg0->base;
            if (a % t == b % t) {
                arg0->write_pos = a % t;
                arg0->write_avail += arg2->len;
            } else {
                temp_r12 = arg0->callback;
                if (temp_r12 != NULL) {
                    temp_r12(arg0->callback_arg, -3);
                }
            }
            arg0->count[1][0] -= arg2->len;
        } else {
            arg2->len = 0;
            arg2->data = 0;
            temp_r12 = arg0->callback;
            if (temp_r12 != NULL) {
                temp_r12(arg0->callback_arg, -3);
            }
        }
        fn_800576DC();
    }
}

extern void *memcpy(void *, const void *, u32);

void fn_80058070(SJRingBuffer *p, int mode, SJCK *span)
{
    if (span->len <= 0 || span->data == 0) {
        return;
    }

    fn_80057728();

    if (mode == 1) {
        p->write_avail += span->len;

        {
            sptr offset = (sptr)span->data - (sptr)p->base;
            if (offset < p->mirror) {
                int n = p->mirror - offset;
                if (span->len < n) {
                    n = span->len;
                }
                {
                    u8 *d = (u8 *)offset + (sptr)p->base;
                    d = (u8 *)((sptr)p->size + (sptr)d);
                    memcpy(d, span->data, n);
                }
            }
        }

        {
            int end_offset = span->data - p->base + span->len;
            if (end_offset > p->size) {
                int n = end_offset - p->size;
                if (span->len < n) {
                    n = span->len;
                }
                memcpy(p->base, p->base + (end_offset - n), n);
            }
        }

        p->count[1][1] += span->len;
    } else if (mode == 0) {
        p->read_avail += span->len;
        p->count[0][1] += span->len;
    } else {
        span->len = 0;
        span->data = 0;
        if (p->callback != 0) {
            p->callback(p->callback_arg, -3);
        }
    }

    fn_800576DC();
}

void fn_800581CC(SJRingBuffer *ring, s32 mode, int max, SJCK *chunk) {
    s32 space;

    fn_80057728();
    if (mode == 0) {
        space = ring->mirror + (ring->size - ring->read_pos);
        chunk->len = ring->read_avail < space ? ring->read_avail : space;
        chunk->len = chunk->len < max ? chunk->len : max;
        chunk->data = ring->base + ring->read_pos;
        ring->read_pos = (ring->read_pos + chunk->len) % ring->size;
        ring->read_avail -= chunk->len;
        ring->count[0][0] += chunk->len;
    } else if (mode == 1) {
        space = ring->mirror + (ring->size - ring->write_pos);
        chunk->len = ring->write_avail < space ? ring->write_avail : space;
        chunk->len = chunk->len < max ? chunk->len : max;
        chunk->data = ring->base + ring->write_pos;
        ring->write_pos = (ring->write_pos + chunk->len) % ring->size;
        ring->write_avail -= chunk->len;
        ring->count[1][0] += chunk->len;
    } else {
        chunk->len = 0;
        chunk->data = NULL;
        if (ring->callback != NULL) {
            ring->callback(ring->callback_arg, -3);
        }
    }
    fn_800576DC();
}

int fn_80058380(SJRingBuffer *object, int mode) {
    if (mode == 1) {
        return object->write_avail;
    }
    if (mode == 0) {
        return object->read_avail;
    }
    if (object->callback) {
        object->callback(object->callback_arg, -3);
    }
    return 0;
}

void fn_800583DC(SJRingBuffer *arg0) {
    fn_80057728();
    arg0->write_avail = 0;
    arg0->read_avail = arg0->size;
    arg0->read_pos = 0;
    arg0->write_pos = 0;
    arg0->count[0][0] = 0;
    arg0->count[0][1] = 0;
    arg0->count[1][0] = 0;
    arg0->count[1][1] = 0;
    fn_800576DC();
}

void fn_80058434(SJRingBuffer *arg0, SJErrorCallback arg1, void *arg2) {
    arg0->callback = arg1;
    arg0->callback_arg = arg2;
}

const void *fn_80058440(SJRingBuffer *arg0) {
    return arg0->uuid;
}

void fn_80058448(SJRingBuffer *arg0, u32 arg1, u32 arg2) {
    uptr v0;
    u32 v1;
    u32 v2;
    u32 t0;
    uptr t1;
    t0 = fn_80057728();
    v0 = t0;
    v1 = arg1;
    v2 = arg2;
    if (arg0 != 0) {
    v0 = (uptr)arg0;
    v1 = 0;
    v2 = sizeof(SJRingBuffer);
    t1 = (uptr)memset((void *)v0, v1, v2);
    v0 = t1;
    arg0->used = 0;
    }
    fn_800576DC();
}

void fn_800586E4(void);
SJRingBuffer *fn_80058498(void *a0, u32 a1, u32 a2) {
    s32 i;
    SJRingBuffer *entry;

    fn_80057728();

    for (i = 0; i < SJRBF_MAX_OBJECTS; i++) {
        if (((SJRingBuffer *)lbl_8018B2A4)[i].used == 0) {
            break;
        }
    }

    if (i == SJRBF_MAX_OBJECTS) {
        entry = 0;
    } else {
        entry = &((SJRingBuffer *)lbl_8018B2A4)[i];
        entry->used = 1;
        entry->interface = (const SJInterface *)lbl_80132300;
        entry->base = (u8 *)a0;
        entry->size = a1;
        entry->mirror = a2;
        entry->uuid = lbl_80092330;
        entry->callback = (SJErrorCallback)fn_800586E4;
        entry->callback_arg = entry;

        fn_80057728();
        entry->write_avail = 0;
        entry->read_avail = entry->size;
        entry->read_pos = 0;
        entry->write_pos = 0;
        entry->count[0][0] = 0;
        entry->count[0][1] = 0;
        entry->count[1][0] = 0;
        entry->count[1][1] = 0;
        fn_800576DC();
    }

    fn_800576DC();
    return entry;
}

struct Counter {
    u32 value;
};

void fn_80058630(void) {
    struct Counter *counter;
    fn_80057728();
    counter = (struct Counter *)&lbl_8018B2A0;
    if (--counter->value == 0) {
        memset((void *)lbl_8018B2A4, 0, SJRBF_MAX_OBJECTS * sizeof(SJRingBuffer));
    }
    fn_800576DC();
}

void fn_80058680(void) {
    uptr v0;
    u32 v1;
    u32 v2;
    u32 v3;
    uptr t1;
    /* Preserve the retail literal-pool read before initialization. */
    (void)*(volatile u32 *)&lbl_8009232C;
    fn_80057728();
    v1 = 0;
    v2 = 0;
    if ((s32)lbl_8018B2A0[0] == 0) {
        v1 = 0;
        v0 = (uptr)lbl_8018B2A4;
        v2 = SJRBF_MAX_OBJECTS * sizeof(SJRingBuffer);
        t1 = (uptr)memset((void *)v0, v1, v2);
        v0 = t1;
    }
    v3 = lbl_8018B2A0[0];
    lbl_8018B2A0[0] = (v3 + 1);
    fn_800576DC();
}

extern void fn_80058A20(const char *msg);
extern u32 lbl_80092340[];

void fn_800586E4(void) {
    fn_80058A20((const char *)lbl_80092340);
}

#include "types.h"

extern void fn_800576DC(void);
extern u32 fn_80057728(void);
extern void *memset(void *destination, int value, u32 size);
extern u32 lbl_8018AE18[];
#ifdef __MWERKS__
extern u8 lbl_8018AE1C[1156];
#endif


typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

typedef struct SJ SJ;

typedef struct SJInterface SJInterface;

typedef void (*SJErrorCallback)(void *object, int error);

struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

struct SJ {
    const SJInterface *interface;
};

typedef struct SJMemoryUuid {
    u32 time_low;
    u16 time_mid;
    u16 time_high_and_version;
    u8 clock_sequence_and_node[8];
} SJMemoryUuid;

typedef struct SJMemory {
    const SJInterface *interface;
    int used;
    const SJMemoryUuid *uuid;
    int available;
    int read_position;
    u8 *buffer;
    int buffer_size;
    SJErrorCallback error_callback;
    void *error_object;
} SJMemory;

u32 fn_80057774(SJMemory *arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 var_r0;
    s32 temp_r3;
    SJErrorCallback temp_r12;

    fn_80057728();
    if (arg1 == 0) {
        var_r0 = 0;
    } else if (arg1 == 1) {
        temp_r3 = arg0->available;
        var_r0 = (temp_r3 < arg2) ? temp_r3 : arg2;
    } else {
        var_r0 = 0;
        temp_r12 = arg0->error_callback;
        if (temp_r12 != NULL) {
            temp_r12(arg0->error_object, -3);
        }
    }
    *arg3 = var_r0;
    fn_800576DC();
    return !(arg2 - var_r0);
}

#define SJMEM_MAX_OBJECTS 32
#ifndef __MWERKS__
/* dol/data/lbl_8018AE18.c gives the PowerPC build its extent; elsewhere the table is typed here. */
SJMemory lbl_8018AE1C[SJMEM_MAX_OBJECTS];
#endif


/* WARNING: compiler-diff device, not original code: opt_dead_assignments off keeps the chunk->len load ahead of read_position (retail lwz 4(r30) first); without it 4 diff lines (two loads swapped); no spelling tried (-len + pos, pos -= len, local len, direct) reorders them */
#pragma opt_dead_assignments off
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: SJ's unget_chunk returns nothing, but only a
   value-returning early exit keeps retail's `bne; b` branch pair (`return;` folds it into one beq). */
u32 fn_8005782C(SJ *sj, int channel, SJCK *chunk)
#else
void fn_8005782C(SJ *sj, int channel, SJCK *chunk)
#endif
{
    int chunk_len;
    int position;
    int clamped_position;
    int data_position;
    SJMemory *memory;

    memory = (SJMemory *)sj;
    if (chunk->len > 0) {
        if (chunk->data == 0) {
#ifdef __MWERKS__
            return (uptr)memory;
#else
            return;
#endif
        }
        fn_80057728();
        if (channel == 0) {
            if (memory->error_callback != 0) {
                memory->error_callback(memory->error_object, -3);
            }
        } else if (channel == 1) {
            chunk_len = chunk->len;
            position = memory->read_position;
            position = position - chunk_len;
            clamped_position = position > 0 ? position : 0;
            memory->read_position = clamped_position;
            position = memory->available + chunk->len;
            memory->available = memory->buffer_size < position ? memory->buffer_size : position;
            data_position = chunk->data - memory->buffer;
            if (clamped_position != data_position && memory->error_callback != 0) {
                memory->error_callback(memory->error_object, -3);
            }
        } else {
            chunk->len = 0;
            chunk->data = 0;
            if (memory->error_callback != 0) {
                memory->error_callback(memory->error_object, -3);
            }
        }
        fn_800576DC();
    }
}
#pragma opt_dead_assignments reset

#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: SJ's put_chunk returns nothing, but only a
   value-returning early exit keeps retail's `bne; b` branch pair (`return;` folds it into one beq). */
u32 fn_8005795C(SJMemory *arg0, u32 arg1, SJCK *arg2)
#else
void fn_8005795C(SJMemory *arg0, u32 arg1, SJCK *arg2)
#endif
{
    u32 t1;
    if (arg2->len > 0) {
    if (arg2->data == 0) {
#ifdef __MWERKS__
    return (uptr)arg0;
#else
    return;
#endif
    }
    fn_80057728();
    if (arg1 > 1) {
    arg2->len = 0;
    arg2->data = 0;
    if (arg0->error_callback != 0) {
    t1 = ((u32 (*)(void *, u32))arg0->error_callback)(arg0->error_object, -3);
    }
    }
    fn_800576DC();
    }
}

void fn_800579F0(SJMemory *arg0, s32 arg1, s32 arg2, SJCK *arg3) {
    s32 var_r0;
    SJErrorCallback temp_r12;
    s32 temp_r3;

    fn_80057728();
    if (arg1 == 0) {
        arg3->len = 0;
        arg3->data = 0;
    } else if (arg1 == 1) {
        temp_r3 = arg0->available;
        var_r0 = arg2;
        if (temp_r3 < arg2) {
            var_r0 = temp_r3;
        }
        arg3->len = var_r0;
        arg3->data = arg0->buffer + arg0->read_position;
        arg0->read_position = arg0->read_position + arg3->len;
        arg0->available = arg0->available - arg3->len;
    } else {
        arg3->len = 0;
        arg3->data = 0;
        temp_r12 = arg0->error_callback;
        if (temp_r12 != NULL) {
            temp_r12(arg0->error_object, -3);
        }
    }
    fn_800576DC();
}

s32 fn_80057AD8(SJMemory *arg0, s32 arg1) {
    if (arg1 == 1) {
        return arg0->available;
    } else if (arg1 == 0) {
        return 0;
    } else {
        if (arg0->error_callback != 0) {
            arg0->error_callback(arg0->error_object, -3);
        }
        return 0;
    }
}

void fn_80057B34(SJMemory *arg0) {
    arg0->available = arg0->buffer_size;
    arg0->read_position = 0;
}

void fn_80057B48(SJMemory *arg0, SJErrorCallback arg1, void *arg2) {
    arg0->error_callback = arg1;
    arg0->error_object = arg2;
}

const SJMemoryUuid *fn_80057B54(SJMemory *arg0) {
    return arg0->uuid;
}

void fn_80057B5C(uptr arg0) {
    if (arg0 != 0) {
    memset((void *)arg0, 0, sizeof(SJMemory));
    ((SJMemory *)arg0)->used = 0;
    }
}

extern u8 lbl_801322D0[48];
extern u8 lbl_800922E0[16];
extern void fn_80057D60(void);

SJMemory *fn_80057B9C(void *arg0, int arg1) {
    SJMemory *entry;
    int count;

    for (count = 0; count < SJMEM_MAX_OBJECTS; count++) {
        if (((SJMemory *)lbl_8018AE1C)[count].used == 0) {
            break;
        }
    }
    if (count == SJMEM_MAX_OBJECTS) {
        return 0;
    }
    entry = &((SJMemory *)lbl_8018AE1C)[count];
    entry->used = 1;
    entry->interface = (const SJInterface *)lbl_801322D0;
    entry->buffer = arg0;
    entry->buffer_size = arg1;
    entry->uuid = (const SJMemoryUuid *)lbl_800922E0;
    entry->error_callback = (SJErrorCallback)fn_80057D60;
    entry->error_object = entry;
    entry->available = entry->buffer_size;
    entry->read_position = 0;
    return entry;
}

void fn_80057CC4(void) {
    if (--lbl_8018AE18[0] == 0) {
        memset(lbl_8018AE1C, 0, SJMEM_MAX_OBJECTS * sizeof(SJMemory));
    }
}

u32 fn_80057D0C(void) {
    uptr v0;
    uptr v1;
    uptr t0;
    if ((s32)lbl_8018AE18[0] == 0) {
    v1 = 0;
    v0 = (uptr)&lbl_8018AE1C;
    t0 = (uptr)memset((void *)v0, v1, SJMEM_MAX_OBJECTS * sizeof(SJMemory));
    v0 = t0;
    }
    v1 = (uptr)&lbl_8018AE18;
    v0 = *(u32 *)(v1);
    *(u32 *)((u8 *)v1 + 0) = (v0 + 1);
    return v0;
}

extern void fn_80058A20(const char *);
extern u32 lbl_800922F0[];

void fn_80057D60(void) {
    fn_80058A20((const char *)&lbl_800922F0);
}

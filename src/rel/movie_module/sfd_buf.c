#include "types.h"
#include "sofdec/sfd_movie.h"

typedef struct MovieState {
    u8 data[4];
} MovieState;

typedef struct fn_12_21D70_MovieModule_u2 {
    u8 padding00[0x44];
    int active;
} fn_12_21D70_MovieModule_u2;

extern void fn_12_24970(void *work);
extern void fn_12_24950(void *work);
extern int fn_12_2F210(void *module, int index, int command, uptr value, int flags);
extern int fn_12_24A88(void *module, int movie);
void fn_12_2CFEC(SfdBufferPtsQueueBody *queue);
int fn_12_2F1B4(SfdMovie *handle, int transport_index);
SJ *fn_80058498(void *buffer, int buffer_size, int extra_size);

/* fzgx:begin fn_12_21C00 */
/* --- rel/movie_module/fn_12_21C00.c --- */
int fn_12_21C00(SfdMovie *modules, int index) {
    int (*fzgx_live)(SJ *, int);
    u32 state;
    SJCK out2;
    SJCK out1;
    int result;
    SJ *movie;
    u32 extra;
    u8 *module;

    module = (u8 *)modules + index * 0x74;
    extra = result = 0;
    movie = SFD_BUFFER_SJ_OF(module, modules, index);
    if (SFD_BUFFER_AT(module).active != 0 && movie != 0) {
        fn_12_24970(&state);
        fzgx_live = movie->interface->get_num_data;
        result = fzgx_live(movie, 1);
        movie->interface->get_chunk(movie, 1, 0x7fffffff, &out1);
        if (out1.len < result) {
            movie->interface->get_chunk(movie, 1, 0x7fffffff, &out2);
            movie->interface->unget_chunk(movie, 1, &out2);
        } else {
            out2.data = 0;
            out2.len = 0;
        }
        movie->interface->unget_chunk(movie, 1, &out1);
        result = out1.len;
        extra = out2.len;
        fn_12_24950(&state);
    }
    return result + (int)extra;
}
/* fzgx:end fn_12_21C00 */

/* fzgx:begin fn_12_21D30 */
/* --- rel/movie_module/fn_12_21D30.c --- */
/* --- rel/movie_module/fn_12_21D30.c --- */
/* --- rel/movie_module/fn_12_21D30.c --- */
struct fn_12_21D30_E116_u32 { u32 unk_0; u8 pad_4[0x70]; };
struct fn_12_21D30_Arg0 {
    u8 pad_0[0x114C];
    struct fn_12_21D30_E116_u32 unk_114C[1];
};

u32 fn_12_21D30(struct fn_12_21D30_Arg0 *arg0, u32 arg1) {
    return arg0->unk_114C[arg1].unk_0;
}
/* fzgx:end fn_12_21D30 */

/* fzgx:begin fn_12_21D40 */
/* --- rel/movie_module/fn_12_21D40.c --- */
void fn_12_21D40(void *base, int index, int value) {
    u8 *p = (u8 *)base;
    int offset = index * 0x74;
    p += offset;
    *(int *)(p + 0x114c) = value;
}
/* fzgx:end fn_12_21D40 */

/* fzgx:begin fn_12_21D50 */
/* --- rel/movie_module/fn_12_21D50.c --- */
typedef struct fn_12_21D50_MovieEntry {
    int value;
    char unk04[0x70];
} fn_12_21D50_MovieEntry;

typedef struct fn_12_21D50_MovieModule_u1 {
    char unk0000[0x1148];
    fn_12_21D50_MovieEntry entries[1];
} fn_12_21D50_MovieModule_u1;

int fn_12_21D50(fn_12_21D50_MovieModule_u1 *module, int index) {
    return module->entries[index].value;
}
/* fzgx:end fn_12_21D50 */

/* fzgx:begin fn_12_21D60 */
/* --- rel/movie_module/fn_12_21D60.c --- */
typedef struct MovieEntry_u1 {
    int value;
    u8 padding[0x70];
} MovieEntry_u1;

typedef struct MovieModule_u1_u1 {
    u8 padding[0x1148];
    MovieEntry_u1 entries[1];
} MovieModule_u1_u1;

void fn_12_21D60(MovieModule_u1_u1 *module, int index, int value) {
    module->entries[index].value = value;
}
/* fzgx:end fn_12_21D60 */

/* fzgx:begin fn_12_21D70 */
/* --- rel/movie_module/fn_12_21D70.c --- */
typedef struct MovieRecord {
    u8 padding00[0x1144];
    int status;
    u8 padding1148[0x44];
    int transport;
} MovieRecord;



int fn_12_21D70(fn_12_21D70_MovieModule_u2 *module, int index, void *argument) {
    int result = 0;
    MovieRecord *entry = (MovieRecord *)((u8 *)module + index * 0x74);

    if (entry->status == 0) {
        result = fn_12_2F210( (void *)(fn_12_21D70_MovieModule_u2 *)(module), entry->transport, 0xc, (uptr)(argument), 0);
    }

    module->active = 1;
    return result;
}
/* fzgx:end fn_12_21D70 */

/* fzgx:begin fn_12_21DD4 */
#pragma optimization_level 4
#pragma use_lmw_stmw on
/* --- rel/movie_module/fn_12_21DD4.c --- */
/* --- rel/movie_module/fn_12_21DD4.c --- */
/* --- rel/movie_module/fn_12_21DD4.c --- */

int fn_12_21DD4(void *module, int index, uptr value) {
    u8 *entry = (u8 *)module + index * 0x74;

    if (*(s32 *)(entry + 0x1144) == 0) {
        return fn_12_2F210(module, *(int *)(entry + 0x118c), 0xb, value, 0);
    }
    return 0;
}
/* fzgx:end fn_12_21DD4 */

/* fzgx:begin fn_12_21E20 */
/* --- rel/movie_module/fn_12_21E20.c --- */
typedef struct fn_12_21E20_MovieEntry {
    char unk00[0x2c];
    int value;
    char unk30[0x44];
} fn_12_21E20_MovieEntry;

typedef struct MovieModule {
    char unk0000[0x1148];
    fn_12_21E20_MovieEntry entries[1];
} MovieModule;

void fn_12_21E20(MovieModule *module, int index, int delta) {
    if (module->entries[index].value < 0) {
        return;
    }
    module->entries[index].value += delta;
}
/* fzgx:end fn_12_21E20 */

/* fzgx:begin fn_12_21E40 */
/* --- rel/movie_module/fn_12_21E40.c --- */

int fn_12_21E40(void *module, int index, SJ **stream) {
    u8 *entry = (u8 *)module + index * 0x74;

    *stream = 0;
    if (*(s32 *)(entry + 0x1144) == 0) {
        return fn_12_24A88(module, 0xff000000 + 0x401);
    }

    *stream = SFD_BUFFER_SJ_OF(entry, module, index);
    return 0;
}
/* fzgx:end fn_12_21E40 */

/* fzgx:begin fn_12_21E94 */
/* --- rel/movie_module/fn_12_21E94.c --- */
int fn_12_21E94(SfdMovie *module, int index) {
    char movie[8];
    u8 *entry;
    int value;
    int delta;

    entry = (u8 *)module + index * 0x74;
    fn_12_24970(movie);
    value = SFD_BUFFER_AT(entry).work.ring.write_total;
    delta = SFD_BUFFER_AT(entry).work.ring.read_total;
    if (value == 0 && delta != 0) {
        SJ *stream = SFD_BUFFER_SJ_OF(entry, module, index);
#ifndef __MWERKS__
        if (stream == NULL) {  /* host only: the joint was destroyed (fn_12_22888); nothing is left to count */
            fn_12_24950(movie);
            return 0;
        }
#endif
        value = delta + stream->interface->get_num_data(stream, 1);
    }
    if (value < 0) {
        value = 0x7fffffff;
    }
    fn_12_24950(movie);
    return value;
}
/* fzgx:end fn_12_21E94 */

/* fzgx:begin fn_12_21F28 */
/* --- rel/movie_module/fn_12_21F28.c --- */
struct MovieEntry_u2 {
    int value;
    char padding[0x70];
};

struct fn_12_21F28_MovieModule_u2 {
    char padding[0x1174];
    struct MovieEntry_u2 entries[1];
};

int fn_12_21F28(struct fn_12_21F28_MovieModule_u2 *module, int index) {
    return module->entries[index].value;
}
/* fzgx:end fn_12_21F28 */

/* fzgx:begin fn_12_21F38 */
/* --- rel/movie_module/fn_12_21F38.c --- */
/* --- rel/movie_module/fn_12_21F38.c --- */
typedef struct MovieEntry_u3 {
    int value;
    u8 pad[0x70];
} MovieEntry_u3;

typedef struct MovieModule_u3 {
    u8 pad[0x115c];
    MovieEntry_u3 entries[1];
} MovieModule_u3;

int fn_12_21F38(MovieModule_u3 *module, int index) {
    return module->entries[index].value;
}
/* fzgx:end fn_12_21F38 */

/* fzgx:begin fn_12_21F48 */
/* --- rel/movie_module/fn_12_21F48.c --- */
void fn_12_21F48(u8 *module, int index, unsigned char *position, unsigned char *end_position) {
    MovieState state;
    u8 *entry;

    entry = module + index * 0x74;
    fn_12_24970(&state);
    SFD_BUFFER_DELIMITER_OF(entry, module, index) = position;
    SFD_BUFFER_DELIMITER_END_OF(entry, module, index) = end_position;
    fn_12_24950(&state);
}
/* fzgx:end fn_12_21F48 */

/* fzgx:begin fn_12_21FA4 */
/* --- rel/movie_module/fn_12_21FA4.c --- */
void fn_12_21FA4(SfdMovie *module, int index, unsigned char **value1, unsigned char **value2) {
    u8 *entry = (u8 *)module + index * 0x74;
    u8 movie_data[8];

    fn_12_24970(movie_data);
    *value1 = SFD_BUFFER_DELIMITER_OF(entry, module, index);
    *value2 = SFD_BUFFER_DELIMITER_END_OF(entry, module, index);
    fn_12_24950(movie_data);
}
/* fzgx:end fn_12_21FA4 */

/* fzgx:begin fn_12_22008 */
/* --- rel/movie_module/fn_12_22008.c --- */
static inline void sfbuf_RingGetChunks(SJ *sj, int channel, SJCK *first, SJCK *second) {
    int size;
#ifndef __MWERKS__
    if (sj == NULL) {  /* host only: no stream joint (destroyed, or never made): no data */
        first->data = 0;
        first->len = 0;
        second->data = 0;
        second->len = 0;
        return;
    }
#endif
    size = sj->interface->get_num_data(sj, channel);
    sj->interface->get_chunk(sj, channel, 0x7FFFFFFF, first);
    if (first->len < size) {
        sj->interface->get_chunk(sj, channel, 0x7FFFFFFF, second);
        sj->interface->unget_chunk(sj, channel, second);
    } else {
        second->data = 0;
        second->len = 0;
    }
    sj->interface->unget_chunk(sj, channel, first);
}

static inline int sfbuf_RingAddReadSub(SfdMovie *handle, int buffer_index, int amount) {
    int lock;
    SJCK first;
    SJCK wrap;
    int result = 0;
    int needed;
    SJCK remainder;
    SJCK chunk;
    SJ *source;
    SJ *sj;
    SfdBufferRingBody *ring;
    SfdBufferBody *buffer;
    SfdBufferSlotView *hn;
    hn = (SfdBufferSlotView *)((u8 *)handle + buffer_index * sizeof(SfdBufferBody));
    buffer = &hn->buffer;
    ring = &buffer->work.ring;
    sj = SFD_BUFFER_SJ_OF(hn, handle, buffer_index);
    if (amount == 0) {
        result = 0;
    } else if (buffer->active == 0 || sj == 0) {
        result = 0;
    } else {
        fn_12_24970(&lock);
        sj->interface->get_chunk(sj, 1, amount, &chunk);
        sj->interface->put_chunk(sj, 0, &chunk);
        if (chunk.len < amount) {
            needed = amount - chunk.len;
            sj->interface->get_chunk(sj, 1, needed, &remainder);
            sj->interface->put_chunk(sj, 0, &remainder);
            if (remainder.len < needed) {
                result = fn_12_24A88(handle, 0xFF00040B);
            }
        }
        if (buffer_index == 1) {
            source = SFD_BUFFER_SJ_R(ring, handle, buffer_index);
            sfbuf_RingGetChunks(source, 1, &first, &wrap);
            if ((SFD_BUFFER_DELIMITER_R(ring, handle, buffer_index) < first.data ||
                 SFD_BUFFER_DELIMITER_R(ring, handle, buffer_index) >= first.data + first.len) &&
                (SFD_BUFFER_DELIMITER_R(ring, handle, buffer_index) < wrap.data ||
                 SFD_BUFFER_DELIMITER_R(ring, handle, buffer_index) >= wrap.data + wrap.len)) {
                SFD_BUFFER_DELIMITER_R(ring, handle, buffer_index) = 0;
                SFD_BUFFER_DELIMITER_END_R(ring, handle, buffer_index) = 0;
            }
        }
        if (ring->read_total >= 0) {
            ring->read_total += amount;
        }
        *(int *)((u8 *)handle + 0x44) = 1;
        fn_12_24950(&lock);
    }
    return result;
}

int fn_12_22008(SfdMovie *handle, int buffer_index, int amount) {
    return sfbuf_RingAddReadSub(handle, buffer_index, amount);
}
/* fzgx:end fn_12_22008 */

/* fzgx:begin fn_12_22254 */
/* --- rel/movie_module/fn_12_22254.c --- */
static inline int sfbuf_RingAddWriteSub(SfdMovie *handle, int buffer_index, int amount) {
    int lock;
    int needed;
    int result = 0;
    SJCK remainder;
    SJCK chunk;
    SfdBufferRingBody *ring;
    SJ *sj;
    SfdBufferBody *buffer;
    SfdBufferSlotView *hn;
    hn = (SfdBufferSlotView *)((u8 *)handle + buffer_index * sizeof(SfdBufferBody));
    buffer = &hn->buffer;
    ring = &buffer->work.ring;
    sj = SFD_BUFFER_SJ_OF(hn, handle, buffer_index);
    if (amount == 0) {
        result = 0;
    } else if (buffer->active == 0 || sj == 0) {
        result = 0;
    } else {
        fn_12_24970(&lock);
        sj->interface->get_chunk(sj, 0, amount, &chunk);
        sj->interface->put_chunk(sj, 1, &chunk);
        if (chunk.len < amount) {
            needed = amount - chunk.len;
            sj->interface->get_chunk(sj, 0, needed, &remainder);
            sj->interface->put_chunk(sj, 1, &remainder);
            if (remainder.len < needed) {
                result = fn_12_24A88(handle, 0xFF00040B);
            }
        }
        if (ring->write_total >= 0) {
            ring->write_total += amount;
        }
        *(int *)((u8 *)handle + 0x44) = 1;
        fn_12_24950(&lock);
    }
    return result;
}

int fn_12_22254(SfdMovie *handle, int buffer_index, int amount, int value) {
    return sfbuf_RingAddWriteSub(handle, buffer_index, amount);
}
/* fzgx:end fn_12_22254 */

/* fzgx:begin fn_12_22390 */
/* --- rel/movie_module/fn_12_22390.c --- */
int fn_12_22390(u8 *module, int index, SfdRingChunks *out) {
    MovieState state;
    SJCK w;
    SJCK v;
    u8 *entry;
    SJ *obj;
    int result;

    out->data0 = 0;
    out->len0 = 0;
    out->data1 = 0;
    out->len1 = 0;
    out->reserved[0] = 0;
    out->reserved[1] = 0;
    out->reserved[2] = 0;
    entry = module + index * 0x74;
    obj = SFD_BUFFER_SJ_OF(entry, module, index);
    if (SFD_BUFFER_AT(entry).active == 0 || obj == 0) {
        return 0;
    }
    fn_12_24970(&state);
    result = obj->interface->get_num_data(obj, 1);
    obj->interface->get_chunk(obj, 1, 0x7fffffff, &v);
    if ((int)v.len < result) {
        obj->interface->get_chunk(obj, 1, 0x7fffffff, &w);
        obj->interface->unget_chunk(obj, 1, &w);
    } else {
        w.data = 0;
        w.len = 0;
    }
    obj->interface->unget_chunk(obj, 1, &v);
    out->data0 = v.data;
    out->len0 = v.len;
    out->data1 = w.data;
    out->len1 = w.len;
    fn_12_24950(&state);
    return 0;
}
/* fzgx:end fn_12_22390 */

/* fzgx:begin fn_12_224FC */
/* --- rel/movie_module/fn_12_224FC.c --- */
s32 fn_12_224FC(u8 *arg0, int arg1, SfdRingChunks *arg2) {
    MovieState loc_8;
    u8 *v0;
    SJCK loc_14;
    SJCK loc_C;
    SJ *v1;
    int v4;
    arg2->data0 = 0;
    v0 = arg0 + arg1 * 116;
    arg2->len0 = 0;
    arg2->data1 = 0;
    arg2->len1 = 0;
    arg2->reserved[0] = 0;
    arg2->reserved[1] = 0;
    arg2->reserved[2] = 0;
    v1 = SFD_BUFFER_SJ_OF(v0, arg0, arg1);
    if (SFD_BUFFER_AT(v0).active == 0 || v1 == 0) {
        return 0;
    }
    fn_12_24970(&loc_8);
    v4 = v1->interface->get_num_data(v1, 0);
    v1->interface->get_chunk(v1, 0, 0x7fffffff, &loc_C);
    if ((s32)loc_C.len < v4) {
        v1->interface->get_chunk(v1, 0, 0x7fffffff, &loc_14);
        v1->interface->unget_chunk(v1, 0, &loc_14);
    } else {
        loc_14.data = 0;
        loc_14.len = 0;
    }
    v1->interface->unget_chunk(v1, 0, &loc_C);
    arg2->data0 = loc_C.data;
    arg2->len0 = loc_C.len;
    arg2->data1 = loc_14.data;
    arg2->len1 = loc_14.len;
    fn_12_24950(&loc_8);
    return 0;
}
/* fzgx:end fn_12_224FC */

/* fzgx:begin fn_12_22668 */
/* --- rel/movie_module/fn_12_22668.c --- */
void fn_12_22668(u8 *module, int index, int subindex, SfdUserChannel *dst) {
    *dst = SFD_BUFFER_CHANNEL(module, index, subindex);
}
/* fzgx:end fn_12_22668 */

/* fzgx:begin fn_12_2269C */
/* --- rel/movie_module/fn_12_2269C.c --- */
void fn_12_2269C(u8 *module, int index, int subindex, SfdUserChannel *src) {
#ifndef __MWERKS__
    if (src == NULL) {  /* host only: fn_12_2FA90 had no user-channel table */
        return;
    }
#endif
    SFD_BUFFER_CHANNEL(module, index, subindex) = *src;
}
/* fzgx:end fn_12_2269C */

/* fzgx:begin fn_12_226D0 */
/* --- rel/movie_module/fn_12_226D0.c --- */
static inline int sfbuf_CheckSupply(SfdSupply *supply) {
    if (supply->stream_joint == 0) {
        return -1;
    }
    if (supply->kind == 0) {
        if (supply->buffer == 0) {
            return -1;
        }
        if (supply->buffer_size <= 0) {
            return -1;
        }
        if (supply->field_14 > 0) {
            return -1;
        }
    }
    return 0;
}

static inline void fn_12_226D0_sfbuf_SetSupply(SFD_BUFFER_PARAMS SfdBufferBody *buffer, SfdBufferRingBody *ring, SfdSupply *supply, int active) {
    int token;
    fn_12_24970(&token);
    buffer->active = active;
#if FZGX_RETAIL_LAYOUT
    *(SfdSupply *)ring = *supply;
#else
    ring->kind = supply->kind;
    ring->buffer_size = supply->buffer_size;
    ring->extra_size = supply->extra_size;
    ring->field_14 = supply->field_14;
    SFD_BUFFER_SJ(handle, index) = supply->stream_joint;
    SFD_BUFFER_DATA(handle, index) = supply->buffer;
    SFD_BUFFER_PTS_ENTRIES(handle, index) = 0;
#endif
    SFD_BUFFER_DELIMITER_R(ring, handle, index) = 0;
    SFD_BUFFER_DELIMITER_END_R(ring, handle, index) = 0;
    ring->write_total = 0;
    ring->read_total = 0;
    fn_12_2CFEC(&ring->pts_queue);
    fn_12_24950(&token);
}

int fn_12_226D0(SfdMovie *handle, SfdSupply *supply) {
    int buffer_index;
    SfdBufferRingBody *ring;
    SfdBufferBody *buffer;
    SfdBufferSlotView *hn;
    if (sfbuf_CheckSupply(supply) != 0) {
        return fn_12_24A88(handle, 0xFF000408);
    }
    if (fn_12_2F1B4(handle, 1) != 0) {
        buffer_index = 0;
    } else if (fn_12_2F1B4(handle, 2) != 0) {
        buffer_index = 1;
    } else if (fn_12_2F1B4(handle, 3) != 0) {
        buffer_index = 2;
    } else {
        buffer_index = 0;
    }
    hn = (SfdBufferSlotView *)((u8 *)handle + buffer_index * sizeof(SfdBufferBody));
    buffer = &hn->buffer;
    ring = &buffer->work.ring;
    if (hn->buffer.storage_mode != 4) {
        return fn_12_24A88(handle, 0xFF000409);
    }
    fn_12_226D0_sfbuf_SetSupply(SFD_BUFFER_ARGS(handle, buffer_index) buffer, ring, supply, supply->stream_joint != 0);
    return 0;
}
/* fzgx:end fn_12_226D0 */

/* fzgx:begin fn_12_22888 */
/* --- rel/movie_module/fn_12_22888.c --- */
void fn_12_22888(u8 *module) {
    SfdBufferBody *entries = &SFD_BUFFER_AT(module);
    SfdBufferRingBody *s;
    SJ *o;

    s = &entries[0].work.ring;
    if (entries[0].storage_mode == 5 && (o = SFD_BUFFER_SJ_R(s, module, 0)) != 0) {
        o->interface->destroy(o);
        SFD_BUFFER_SJ_R(s, module, 0) = 0;
    }
    s = &entries[1].work.ring;
    if (entries[1].storage_mode == 5 && (o = SFD_BUFFER_SJ_R(s, module, 1)) != 0) {
        o->interface->destroy(o);
        SFD_BUFFER_SJ_R(s, module, 1) = 0;
    }
    s = &entries[2].work.ring;
    if (entries[2].storage_mode == 5 && (o = SFD_BUFFER_SJ_R(s, module, 2)) != 0) {
        o->interface->destroy(o);
        SFD_BUFFER_SJ_R(s, module, 2) = 0;
    }
}
#pragma use_lmw_stmw reset
#pragma optimization_level reset
/* fzgx:end fn_12_22888 */

/* fzgx:begin fn_12_22954 */
#pragma optimization_level 4
#pragma use_lmw_stmw on
/* --- rel/movie_module/fn_12_22954.c --- */
static inline void fn_12_22954_sfbuf_SetSupply(SFD_BUFFER_PARAMS SfdBufferBody *buffer, SfdBufferRingBody *ring, SfdSupply *supply, int active) {
    int token;
    fn_12_24970(&token);
    buffer->active = active;
#if FZGX_RETAIL_LAYOUT
    *(SfdSupply *)ring = *supply;
#else
    ring->kind = supply->kind;
    ring->buffer_size = supply->buffer_size;
    ring->extra_size = supply->extra_size;
    ring->field_14 = supply->field_14;
    SFD_BUFFER_SJ(handle, index) = supply->stream_joint;
    SFD_BUFFER_DATA(handle, index) = supply->buffer;
    SFD_BUFFER_PTS_ENTRIES(handle, index) = 0;
#endif
    SFD_BUFFER_DELIMITER_R(ring, handle, index) = 0;
    SFD_BUFFER_DELIMITER_END_R(ring, handle, index) = 0;
    ring->write_total = 0;
    ring->read_total = 0;
    fn_12_2CFEC(&ring->pts_queue);
    fn_12_24950(&token);
}

static inline SJ *sfbuf_CreateStreamJoint(SfdSupply *supply, uptr address, int buffer_size, int extra_size) {
    if (buffer_size <= 0) {
        return 0;
    }
    supply->extra_size = extra_size;
    supply->field_14 = 0;
    supply->stream_joint = fn_80058498((unsigned char *)address, buffer_size, extra_size);
    return supply->stream_joint;
}

static inline int sfbuf_InitRing(SFD_BUFFER_PARAMS SfdBufferBody *buffer, uptr *address, int size, int extra_size) {
    int active;
    int storage_mode;
    SfdSupply supply;
    int result;
    if (size == 0) {
        active = 0;
        storage_mode = 4;
    } else {
        active = 1;
        storage_mode = 5;
        supply.kind = 0;
        supply.buffer = (unsigned char *)*address;
        supply.buffer_size = size - extra_size;
        if (sfbuf_CreateStreamJoint(&supply, *address, supply.buffer_size, extra_size) == 0) {
            return -1;
        }
        fn_12_22954_sfbuf_SetSupply(SFD_BUFFER_ARGS(handle, index) buffer, &buffer->work.ring, &supply, 1);
    }
    buffer->storage_mode = storage_mode;
    buffer->active = active;
    buffer->prepared = 0;
    buffer->terminated = 0;
    buffer->input_transport = 9;
    buffer->output_transport = 9;
    return 0;
}

/* The 16 video frame states (0x5C bytes each) of the movie object, from 0x14E0. */
typedef struct SfdVideoFramesView {
    union {
        unsigned char padding_extent[13720];
        struct {
            unsigned char padding_video_frames[0x14E0];
            unsigned char video_frames[16 * 0x5C];
        } view_video_frames;
    } fields;
} SfdVideoFramesView;

static inline void sfbuf_InitVideo(SfdVideoFramesView *handle, SFD_BUFFER_INDEX_PARAM SfdBufferBody *buffer, uptr *address, int *size) {
    long i;
    int active;
    active = *size != 0;
    buffer->storage_mode = 1;
    buffer->active = active;
    buffer->prepared = 0;
    buffer->terminated = 0;
    buffer->input_transport = 9;
    buffer->output_transport = 9;
    SFD_BUFFER_VIDEO_DATA_B(buffer, handle, index) = (unsigned char *)*address;
    buffer->work.video.buffer_size = *size;
    buffer->work.video.reserved_08 = 0;
    buffer->work.video.reserved_0C = 0;
#if FZGX_RETAIL_LAYOUT
    SFD_BUFFER_VIDEO_FRAMES_B(buffer, handle, index) = handle->fields.view_video_frames.video_frames;
#else
    SFD_BUFFER_VIDEO_FRAMES_B(buffer, handle, index) = ((SfdMovie *)handle)->host.video_frames;
#endif
    for (i = 0; i < SFD_VIDEO_FRAME_COUNT; i++) {
        ((SfdVideoFrameRecord *)SFD_BUFFER_VIDEO_FRAMES_B(buffer, handle, index))[i].state = 0;
    }
}

static inline void sfbuf_InitAudio(SFD_BUFFER_PARAMS SfdBufferBody *buffer, uptr *address, int *size) {
    int i;
    int active;
    active = *size != 0;
    buffer->storage_mode = 2;
    buffer->active = active;
    buffer->prepared = 0;
    buffer->terminated = 0;
    buffer->input_transport = 9;
    buffer->output_transport = 9;
    SFD_BUFFER_AUDIO_DATA_B(buffer, handle, index) = (unsigned char *)*address;
    buffer->work.audio.buffer_size = *size;
    for (i = 0; i < 7; i++) {
        buffer->work.audio.reserved[i] = 0;
    }
    buffer->work.audio.reserved_tail[0] = 0;
    buffer->work.audio.reserved_tail[1] = 0;
    buffer->work.audio.reserved_tail[2] = 0;
}

int fn_12_22954(SfdVideoFramesView *handle, SfdBufferBody *buffers, SfdBufferCreateConfig *create) {
    uptr addresses[9];
    int remainder;
    int result0;
    int result1;
    int result2;
    int index;
    uptr *cursor;
    uptr current;
    current = (uptr)create->memory;
    cursor = addresses;
    for (index = 0; index < 7; index++) {
        *cursor++ = current;
        current += create->buffer_sizes[index];
    }
    *cursor = current;
    remainder = create->buffer_sizes[0] % create->ring_alignment;
    result0 = sfbuf_InitRing(SFD_BUFFER_ARGS(handle, 0) &buffers[0], &addresses[0], create->buffer_sizes[0], remainder);
    result1 = sfbuf_InitRing(SFD_BUFFER_ARGS(handle, 1) &buffers[1], &addresses[1], create->buffer_sizes[1], 0x800);
    result2 = sfbuf_InitRing(SFD_BUFFER_ARGS(handle, 2) &buffers[2], &addresses[2], create->buffer_sizes[2], 0);
    if (result0 != 0 || result1 != 0 || result2 != 0) {
        return fn_12_24A88( (void *)(handle), 0xFF00040A);
    }
    sfbuf_InitVideo(handle, SFD_BUFFER_INDEX_ARG(3) &buffers[3], &addresses[3], &create->buffer_sizes[3]);
    sfbuf_InitAudio(SFD_BUFFER_ARGS(handle, 4) &buffers[4], &addresses[4], &create->buffer_sizes[4]);
    sfbuf_InitVideo(handle, SFD_BUFFER_INDEX_ARG(5) &buffers[5], &addresses[5], &create->buffer_sizes[5]);
    sfbuf_InitAudio(SFD_BUFFER_ARGS(handle, 6) &buffers[6], &addresses[6], &create->buffer_sizes[6]);
    buffers[7].storage_mode = 3;
    buffers[7].active = 1;
    buffers[7].prepared = 0;
    buffers[7].terminated = 0;
    buffers[7].input_transport = 9;
    buffers[7].output_transport = 9;
    for (index = 0; index < 3; index++) {
        SFD_BUFFER_CHANNEL_B(&buffers[7], handle, 7, index).stream_joint = 0;
        SFD_BUFFER_CHANNEL_B(&buffers[7], handle, 7, index).handle_callback = 0;
        SFD_BUFFER_CHANNEL_B(&buffers[7], handle, 7, index).object_callback = 0;
        SFD_BUFFER_CHANNEL_B(&buffers[7], handle, 7, index).object = 0;
    }
    return 0;
}
/* fzgx:end fn_12_22954 */

/* fzgx:begin fn_12_22FB4 */
/* --- rel/movie_module/fn_12_22FB4.c --- */
// fn_12_22FB4: empty in retail (single blr).
void fn_12_22FB4(int *work) {
}
/* fzgx:end fn_12_22FB4 */

/* fzgx:begin fn_12_22FB8 */
/* --- rel/movie_module/fn_12_22FB8.c --- */
// fn_12_22FB8: empty in retail (single blr).
void fn_12_22FB8(int *work) {
}
#pragma use_lmw_stmw reset
#pragma optimization_level reset
/* fzgx:end fn_12_22FB8 */

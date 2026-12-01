#include "types.h"
#include "layout_check.h"

#ifdef __MWERKS__
extern u8 lbl_8017D708[3680];
#endif
extern s32 lbl_8017D6FC;
extern void fn_800547C8(void *);
extern void fn_80054AB0(void *);
extern s32 fn_80059B44(void);
extern s32 fn_80059AB4(void);
extern void *fn_80054B6C(char *, void *, int);
extern s32 fn_80054930(void *, s32, s32);
extern s32 fn_800549F0(void *);
extern s32 fn_800546A0(void *);
extern s32 fn_80054870(void *, s32, u8 *);
extern s32 fn_80058A40(s32 *);
extern void *memset(void *, int, u32);
void fn_8004A5F4(void *);
void fn_8004A80C(void *);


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

enum {
    ADXSTM_STATUS_STOP = 1,
    ADXSTM_STATUS_READING = 2,
    ADXSTM_STATUS_END = 3,
    ADXSTM_STATUS_ERROR = 4,
    ADXSTM_MAX_SECTORS = 0xFFFFF,
    ADXSTM_SECTOR_SIZE = 0x800,
    ADXSTM_NUM_OBJECTS = 40
};

typedef struct CvFsObject CvFsObject;

/* An ADX stream (ADXSTM) object: 0x5C bytes on PowerPC, ADXSTM_NUM_OBJECTS of them in
 * lbl_8017D708. Offsets measured from the retail accessors. */
typedef struct ADXStream {
    s8 used;
    s8 status;
    s8 read_active;
    s8 retry_count;
    SJ *sj;
    void *file;
    s32 file_offset;
    s32 file_size;
    s32 read_size;
    s32 minimum_size;
    s32 request_sectors;
    SJCK request_chunk;
    s32 maximum_request_sectors;
    s32 eos_sector;
    u32 transferred_bytes;
    void (*eos_callback)(void *object);
    void *eos_object;
    s32 buffer_size;
    s8 stop_now;
    s8 stop_requested;
    s8 bind_requested;
    s8 release_requested;
    s8 start_requested;
    s8 stop_pending;
    u8 reserved_46[6];
    char *filename;
    void *directory;
    s32 position;
    u32 transfer_limit;
} ADXStream;

CHECK_SIZE(ADXStream, 0x5C);
CHECK_OFFSET(ADXStream, stop_now, 0x40);
CHECK_OFFSET(ADXStream, position, 0x54);

/* volatile: fn_8004A5F4 reads the position back from memory after storing it, as retail does */
#define ADXSTM_POSITION(stm) (*(volatile s32 *)&(stm)->position)

#ifndef __MWERKS__
/* dol/data/lbl_8017D708.c gives the PowerPC build its extent; elsewhere the table is typed here. */
ADXStream lbl_8017D708[ADXSTM_NUM_OBJECTS];
#endif


void ADXSTM_ExecServer(void) {
    s32 index;
    if (fn_80058A40(&lbl_8017D6FC) != 0) {
        for (index = 0; index < ADXSTM_NUM_OBJECTS; index++) {
            if (((ADXStream *)lbl_8017D708)[index].used == 1) {
                fn_8004A5F4(&((ADXStream *)lbl_8017D708)[index]);
            }
        }
        lbl_8017D6FC = 0;
    }
}

extern char lbl_80090990[];
extern void fn_80047464(char *message, char *filename);
void fn_8004A5F4(void *arg0_v) {
    ADXStream *arg0 = (ADXStream *)arg0_v;
    s32 sectors;
    s32 bytes;

    if (arg0->read_active == 0) {
        if (arg0->start_requested == 1) {
            arg0->start_requested = 0;
            if (arg0->release_requested == 0) {
                arg0->status = 1;
            }
        }
        if (arg0->bind_requested == 1) {
            void *handle = arg0->file;
            if (handle != 0) {
                arg0->file = 0;
                fn_80054AB0(handle);
            }
            arg0->bind_requested = 0;
            arg0->stop_pending = 0;
        }
        fn_80059B44();
        if (arg0->stop_requested == 1) {
            arg0->stop_pending = 1;
            fn_80059AB4();
            if (arg0->file == 0) {
                void *handle = fn_80054B6C(arg0->filename, arg0->directory, 0);
                arg0->file = handle;
                if (handle == 0) {
                    fn_80047464(lbl_80090990, arg0->filename);
                    arg0->status = 4;
                    arg0->stop_pending = 0;
                    arg0->stop_requested = 0;
                    return;
                }
                fn_80054930(arg0->file, 0, 2);
                sectors = fn_800549F0(arg0->file);
                bytes = sectors << 11;
                fn_80054930(arg0->file, 0, 0);
                if (arg0->file_size + 0x80010000u == 0xF800u) {
                    arg0->file_size = bytes;
                } else {
                    if (arg0->file_offset > sectors) {
                        arg0->file_offset = sectors;
                    }
                    if ((arg0->file_size / 0x800) + arg0->file_offset > sectors) {
                        arg0->file_size = (sectors - arg0->file_offset) * 0x800;
                    }
                }
                ADXSTM_POSITION(arg0) = 0;
                if (ADXSTM_POSITION(arg0) * 0x800 > arg0->file_size) {
                    ADXSTM_POSITION(arg0) = (arg0->file_size / 0x800) +
                        (arg0->file_size % 0x800 > 0);
                }
                arg0->stop_requested = 0;
            }
        } else {
            fn_80059AB4();
        }
        if (arg0->release_requested == 1) {
            arg0->release_requested = 0;
        }
    }
    if (arg0->status == 2) {
        if (arg0->stop_pending == 1) {
            fn_8004A80C(arg0);
        }
    }
}

typedef struct Fn8004A80C_Chunk {
    u8 *data;
    s32 len;
} Fn8004A80C_Chunk;

typedef struct Fn8004A80C_SJ Fn8004A80C_SJ;

typedef struct Fn8004A80C_SJVtbl {
    void *reserved[6];
    void (*GetChunk)(Fn8004A80C_SJ *sj, s32 id, s32 nbyte, Fn8004A80C_Chunk *ck);
    void (*UngetChunk)(Fn8004A80C_SJ *sj, s32 id, Fn8004A80C_Chunk *ck);
    void (*PutChunk)(Fn8004A80C_SJ *sj, s32 id, Fn8004A80C_Chunk *ck);
    s32 (*GetNumData)(Fn8004A80C_SJ *sj, s32 id);
} Fn8004A80C_SJVtbl;

struct Fn8004A80C_SJ {
    Fn8004A80C_SJVtbl *vtbl;
};

extern s32 lbl_8017D700;
extern s32 lbl_8017D704;
extern void fn_800589BC(Fn8004A80C_Chunk *ck, s32 nbyte, Fn8004A80C_Chunk *ck1, Fn8004A80C_Chunk *ck2);
static inline void fn_8004A80C_retry(ADXStream *stm) {
    if (lbl_8017D700 >= 0) {
        if (stm->retry_count >= lbl_8017D700) {
            stm->status = 4;
        } else {
            stm->retry_count++;
        }
    }
}

void fn_8004A80C(void *stm_v) {
    ADXStream *stm = (ADXStream *)stm_v;
    Fn8004A80C_SJ *sj;
    s32 stat;
    s32 nbyte;
    s32 nsct;
    s32 end;
    Fn8004A80C_Chunk ck1;
    Fn8004A80C_Chunk ck2;
    Fn8004A80C_Chunk ck;

    sj = (Fn8004A80C_SJ *)stm->sj;
    stat = fn_800546A0(stm->file);
    fn_80059B44();
    if (stm->read_active == 1) {
        if (stat == 1) {
            stm->read_active = 0;
            fn_80059AB4();
            nbyte = stm->request_sectors << 11;
            fn_800589BC((Fn8004A80C_Chunk *)&stm->request_chunk, nbyte, &ck1, &ck2);
            sj->vtbl->PutChunk(sj, 1, &ck1);
            sj->vtbl->UngetChunk(sj, 0, &ck2);
            stm->position += stm->request_sectors;
            stm->transferred_bytes += nbyte;
            stm->request_chunk.data = NULL;
            stm->request_chunk.len = 0;
            end = stm->file_size / 0x800 + (stm->file_size % 0x800 > 0);
            if (stm->position == stm->eos_sector && stm->eos_callback != NULL) {
                stm->eos_callback(stm->eos_object);
            }
            if (stm->position >= end) {
                stm->status = 3;
            } else if ((stm->transferred_bytes >> 11) >= stm->transfer_limit && stm->transfer_limit < 0xFFFFF) {
                stm->status = 3;
            }
            stm->retry_count = 0;
        } else if (stat == 3) {
            stm->read_active = 0;
            fn_80059AB4();
            sj->vtbl->UngetChunk(sj, 0, (Fn8004A80C_Chunk *)&stm->request_chunk);
            stm->request_chunk.data = NULL;
            stm->request_chunk.len = 0;
            fn_8004A80C_retry(stm);
        } else {
            fn_80059AB4();
        }
        return;
    }

    stm->read_active = 1;
    stm->request_chunk.data = NULL;
    stm->request_chunk.len = 0;
    fn_80059AB4();
    if (stm->stop_now == 1 || stm->start_requested == 1) {
        stm->read_active = 0;
        return;
    }
    if (stm->file_size == 0) {
        stm->read_active = 0;
        stm->request_sectors = 0;
        stm->status = 3;
        return;
    }
    if (sj == NULL || sj->vtbl == NULL) {
        stm->read_active = 0;
        lbl_8017D704++;
        return;
    }
    if (stm->buffer_size - sj->vtbl->GetNumData(sj, 0) >= stm->minimum_size) {
        stm->read_active = 0;
        return;
    }
    sj->vtbl->GetChunk(sj, 0, stm->read_size, &ck);
    nsct = ck.len / 0x800;
    end = (nsct < stm->eos_sector - stm->position) ? nsct : stm->eos_sector - stm->position;
    nsct = stm->file_size / 0x800 - stm->position;
    if (end < nsct) {
        nsct = end;
    }
    end = stm->maximum_request_sectors;
    if (nsct < end) {
        end = nsct;
    }
    fn_80054930(stm->file, stm->file_offset + stm->position, 0);
    stm->request_sectors = fn_80054870(stm->file, end, ck.data);
    stm->request_chunk.data = ck.data;
    stm->request_chunk.len = ck.len;
    if (stm->request_sectors > 0) {
        return;
    }
    sj->vtbl->UngetChunk(sj, 0, (Fn8004A80C_Chunk *)&stm->request_chunk);
    stm->request_chunk.data = NULL;
    stm->request_chunk.len = 0;
    stm->read_active = 0;
    if (fn_800546A0(stm->file) == 3) {
        fn_8004A80C_retry(stm);
    }
}

void fn_8004AC04(ADXStream* p, int a)
{
    if (a >= 0) {
        p->eos_sector = a;
        return;
    }
    {
        int q;
        q = p->file_size % 2048 > 0;
        q = (p->file_size / 2048) + q;
        p->eos_sector = q;
    }
}

void fn_8004AC4C(ADXStream *arg0, void (*func)(void *object), void *object) {
    arg0->eos_callback = func;
    arg0->eos_object = object;
}

static inline void endStatus_A80C(ADXStream *arg0) {
    fn_80059B44();
    if (arg0->status == 2 && arg0->read_active == 1) {
        arg0->start_requested = 1;
        if (arg0->release_requested == 1) {
            arg0->release_requested = 0;
        }
    } else {
        arg0->status = 1;
    }
    fn_80059AB4();
}

static inline void stop_A80C(ADXStream *arg0) {
    if (arg0->file != NULL && arg0->bind_requested == 0) {
        fn_800547C8(arg0->file);
    }
    fn_80059B44();
    arg0->status = 1;
    arg0->read_active = 0;
    arg0->request_chunk.data = 0;
    fn_80059AB4();
    endStatus_A80C(arg0);
}

static inline void execServer_A80C(void) {
    s32 index;

    if (fn_80058A40(&lbl_8017D6FC) != 0) {
        for (index = 0; index < 40; index++) {
            if (((ADXStream *)lbl_8017D708)[index].used == 1) {
                fn_8004A5F4(&((ADXStream *)lbl_8017D708)[index]);
            }
        }
        lbl_8017D6FC = 0;
    }
}

void fn_8004AC58(ADXStream *arg0) {
    stop_A80C(arg0);
    do {
        execServer_A80C();
    } while (arg0->status != 1 || arg0->request_chunk.data != 0);
}

void fn_8004AD84(ADXStream *self) {
    fn_80059B44();
    if (self->status == 2 && self->read_active == 1) {
        self->start_requested = 1;
        if (self->release_requested == 1) {
            self->release_requested = 0;
        }
    } else {
        self->status = 1;
    }
    fn_80059AB4();
}

extern void fn_80046718(void);
extern void fn_80046738(void);

s32 fn_8004ADF4(uptr arg0) {
    fn_80046738();
    ((ADXStream *)arg0)->transferred_bytes = 0;
    ((ADXStream *)arg0)->retry_count = 0;
    if (((ADXStream *)arg0)->file_size == 0) {
    ((ADXStream *)arg0)->status = 3;
    } else {
    ((ADXStream *)arg0)->status = 2;
    }
    ((ADXStream *)arg0)->read_active = 0;
    ((ADXStream *)arg0)->request_chunk.data = 0;
    ((ADXStream *)arg0)->request_chunk.len = 0;
    ((ADXStream *)arg0)->release_requested = 1;
    ((ADXStream *)arg0)->transfer_limit = (0x100000 - 1);
    fn_80046718();
    return 1;
}

s32 fn_8004AE78(ADXStream *arg0) {
    uptr v0;
    v0 = (uptr)arg0;
    if (arg0->file != 0) {
    v0 = ((ADXStream *)v0)->position;
    return v0;
    }
    v0 = 0;
    return v0;
}

// Donor seed for fn_8004AE94 (addr 0x8004AE94)
// Extracted from adxt_8004AC04.c (original name: fn_8004AE94)

int fn_8004AE94(ADXStream* p, int n)
{
    p->position = n;
    if (p->position * 2048 > p->file_size) {
        p->position = p->file_size / 2048 + (p->file_size % 2048 > 0);
    }
    return p->position;
}

s32 fn_8004AEE4(ADXStream *arg0) {
    return arg0->status;
}

static inline void endStatus_AEF0(ADXStream *arg0) {
    fn_80059B44();
    if (arg0->status == 2 && arg0->read_active == 1) {
        arg0->start_requested = 1;
        if (arg0->release_requested == 1) {
            arg0->release_requested = 0;
        }
    } else {
        arg0->status = 1;
    }
    fn_80059AB4();
}

static inline void stop_AEF0(ADXStream *arg0) {
    if (arg0->file != NULL && arg0->bind_requested == 0) {
        fn_800547C8(arg0->file);
    }
    fn_80059B44();
    arg0->status = 1;
    arg0->read_active = 0;
    arg0->request_chunk.data = 0;
    fn_80059AB4();
    endStatus_AEF0(arg0);
}

static inline void execServer_AEF0(void) {
    s32 index;

    if (fn_80058A40((s32 *)((u8 *)&lbl_8017D6FC)) != 0) {
        for (index = 0; index < 40; index++) {
            if (((ADXStream *)lbl_8017D708)[index].used == 1) {
                fn_8004A5F4(&((ADXStream *)lbl_8017D708)[index]);
            }
        }
        *(s32 *)((u8 *)&lbl_8017D6FC) = 0;
    }
}

void fn_8004AEF0(ADXStream *arg0) {
    stop_AEF0(arg0);
    do {
        execServer_AEF0();
    } while (arg0->status != 1 || arg0->request_chunk.data != 0);
    endStatus_AEF0(arg0);
    fn_80059B44();
    if (arg0->stop_pending == 1) {
        arg0->bind_requested = 1;
    }
    arg0->stop_requested = 0;
    fn_80059AB4();
    for (;;) {
        if (arg0->stop_pending == 0) {
            break;
        }
        execServer_AEF0();
    }
}

void fn_8004B0EC(ADXStream *self) {
    fn_80059B44();
    if (self->status == 2 && self->read_active == 1) {
        self->start_requested = 1;
        if (self->release_requested == 1) {
            self->release_requested = 0;
        }
    } else {
        self->status = 1;
    }
    fn_80059AB4();
    fn_80059B44();
    if (self->stop_pending == 1) {
        self->bind_requested = 1;
    }
    self->stop_requested = 0;
    fn_80059AB4();
}

void fn_8004B180(ADXStream *stream, const char *filename, void *directory, s32 offset, s32 sectors) {
    fn_80059B44();
    stream->file_offset = offset;
    stream->file_size = sectors << 11;
    stream->filename = (char *)filename;
    stream->directory = directory;
    stream->stop_requested = 1;
    fn_80059AB4();
}

void fn_8004B1DC(ADXStream *arg0) {
    if (arg0 != NULL) {
        stop_AEF0(arg0);
        do {
            execServer_AEF0();
        } while (arg0->status != 1 || arg0->request_chunk.data != 0);
        stop_AEF0(arg0);
        do {
            execServer_AEF0();
        } while (arg0->status != 1 || arg0->request_chunk.data != 0);
        endStatus_AEF0(arg0);
        fn_80059B44();
        if (arg0->stop_pending == 1) {
            arg0->bind_requested = 1;
        }
        arg0->stop_requested = 0;
        fn_80059AB4();
        for (;;) {
            if (arg0->stop_pending == 0) {
                break;
            }
            execServer_AEF0();
        }
        arg0->used = 0;
        memset(arg0, 0, sizeof(ADXStream));
    }
}

typedef struct StmSource StmSource;

typedef struct StmSourceVtbl {
    void *reserved_00[9];
    s32 (*get_count)(StmSource *src, s32 flag);
} StmSourceVtbl;

struct StmSource {
    StmSourceVtbl *vtbl;
};

extern s32 lbl_8012B900[4];
extern s32 lbl_8017D6F8[];
extern void fn_80046738(void);
extern void fn_80046718(void);

static inline ADXStream *adxstm_CreateIn(StmSource *src, s32 start, s32 count) {
    ADXStream *stm;
    u32 i;

    stm = 0;
    for (i = 0; (s32)i < count; i++) {
        stm = &((ADXStream *)lbl_8017D708)[start + i];
        if (stm->used == 0) {
            break;
        }
    }
    if ((s32)i == count) {
        return 0;
    }
    fn_80046738();
    stm->status = 1;
    stm->read_active = 0;
    stm->sj = (SJ *)src;
    stm->file = 0;
    stm->file_offset = 0;
    stm->file_size = 0;
    stm->maximum_request_sectors = 0x200;
    stm->position = 0;
    stm->transfer_limit = 0xFFFFF;
    stm->eos_sector = stm->file_size / 2048;
    if (stm->file_size % 2048 > 0) {
        stm->eos_sector++;
    }
    if (stm->sj != 0) {
        stm->buffer_size = src->vtbl->get_count(src, 0) + src->vtbl->get_count(src, 1);
        stm->minimum_size = stm->read_size = stm->buffer_size;
    }
    stm->stop_now = 0;
    stm->used = 1;
    fn_80046718();
    return stm;
}

ADXStream *fn_8004B4E0(StmSource *src, s32 kind) {
    s32 *config = lbl_8012B900;
    if (kind < 0x100) {
        return adxstm_CreateIn(src, ((lbl_8017D6F8)[0]), config[0]);
    }
    return adxstm_CreateIn(src, config[1], config[2]);
}

// fn_8004B79C: empty in retail (single blr).
void fn_8004B79C(void) {
}

s32 fn_8004B7A0(void) {
    memset(lbl_8017D708, 0, ADXSTM_NUM_OBJECTS * sizeof(ADXStream));
    return 1;
}

extern void fn_80046F7C(u32);

void fn_8004B7D4(u32 value) {
    fn_80046F7C(value);
}

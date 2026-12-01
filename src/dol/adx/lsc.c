#include "types.h"
#include "layout_check.h"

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

typedef struct ADXStream ADXStream;

typedef struct LSCStreamInfo {
    s32 id;
    const char *filename;
    u32 filename_checksum;
    void *directory;
    s32 offset;
    s32 sector_count;
    s32 state;
    s32 read_sectors;
} LSCStreamInfo;

typedef struct LSCObject {
    s8 used;
    s8 state;
    s8 reading;
    s8 loop;
    s8 paused;
    u8 reserved_05;
    u16 reserved_06;
    SJ *sj;
    SJCK chunk;
    s32 minimum_buffer_size;
    s32 buffer_size;
    s32 write_position;
    s32 read_position;
    s32 stream_count;
    ADXStream *stream;
    s32 file_sectors;
    s32 requested_sectors;
    s32 error_count;
    LSCStreamInfo stream_info[16];
} LSCObject;





extern void fn_80056710(void *);
extern void fn_800566F0(void *);
extern void fn_8004AC58(void *);

extern u32 fn_800565FC(const char *, ...);
extern u32 lbl_80092188[];
extern u32 lbl_800921D0[];


u32 fn_80056730(uptr arg0, u32 arg1) {
    uptr v0;
    u32 t0;
    v0 = arg0;
    if (arg0 == 0) {
    v0 = (uptr)&lbl_80092188;
    t0 = fn_800565FC((const char *)v0);
    v0 = t0;
    } else {
    *(u8 *)((u8 *)v0 + 3) = arg1;
    }
    return v0;
}

typedef u32 (*fn_8005676C_Fn0)(u32, u32);
struct fn_8005676C_lbl_80188A78 {
    uptr unk_0;
    u32 unk_4;
    u32 unk_8;
};

extern struct fn_8005676C_lbl_80188A78 lbl_80188A78[];

void fn_8005676C(void) {
    u32 v0;
    u32 t0;
    if (lbl_80188A78[0].unk_0 != 0) {
    v0 = lbl_80188A78[0].unk_4;
    t0 = ((fn_8005676C_Fn0)lbl_80188A78[0].unk_0)(v0, lbl_80188A78[0].unk_8);
    v0 = t0;
    }
}

u32 fn_800567AC(uptr arg0) {
    uptr v0;
    u32 t0;
    v0 = arg0;
    if (arg0 == 0) {
    v0 = (uptr)&lbl_80092188;
    t0 = fn_800565FC((const char *)v0);
    v0 = t0;
    v0 = -1;
    } else {
    v0 = *(u32 *)(v0 + LAYOUT_OFFSETOF(LSCObject, minimum_buffer_size));
    }
    return v0;
}

extern u32 lbl_800921AC[];

u32 fn_800567EC(uptr arg0, u32 arg1) {
    uptr v0;
    u32 t0, t1;
    v0 = arg0;
    if (arg0 == 0) {
    v0 = (uptr)&lbl_80092188;
    t0 = fn_800565FC((const char *)v0);
    v0 = t0;
    } else {
    if ((s32)arg1 < 0 || (s32)arg1 > (s32)*(u32 *)(v0 + LAYOUT_OFFSETOF(LSCObject, buffer_size))) {
    v0 = (uptr)&lbl_800921AC;
    t1 = fn_800565FC((const char *)v0, arg1);
    v0 = t1;
    } else {
    *(u32 *)((u8 *)v0 + LAYOUT_OFFSETOF(LSCObject, minimum_buffer_size)) = arg1;
    }
    }
    return v0;
}

u32 fn_80056850(uptr arg0, u32 arg1) {
    uptr v0;
    s32 v3;
    LSCObject *tbl;

    v0 = arg0;
    if (arg0 == 0) {
    v0 = (uptr)&lbl_80092188;
    fn_800565FC((const char *)v0);
    v0 = 0;
    } else {
    tbl = (LSCObject *)arg0;
    for (v3 = 0; v3 < 16; v3++) {
    if ((s32)tbl->stream_info[v3].id == (s32)arg1) {
    break;
    }
    }
    if (v3 == 16) {
    v0 = (uptr)&lbl_800921D0;
    fn_800565FC((const char *)v0, arg1);
    v0 = 0;
    } else {
    v0 = tbl->stream_info[v3].read_sectors;
    }
    }
    return v0;
}

int fn_80056950(LSCObject *tbl, int value) {
    int count;

    if (tbl == 0) {
        fn_800565FC((const char *)&lbl_80092188);
        return -1;
    }

    for (count = 0; count < 16; count++) {
        if (tbl->stream_info[count].id == value) {
            break;
        }
    }

    if (count == 16) {
        fn_800565FC((const char *)&lbl_800921D0);
        return -1;
    }

    return tbl->stream_info[count].state;
}

uptr fn_80056A50(LSCObject *arg0, s32 arg1) {
    s32 i;

    if (arg0 == 0) {
        fn_800565FC((const char *)&lbl_80092188);
        return 0;
    }

    for (i = 0; i < 16; i++) {
        s32 v = arg0->stream_info[i].id;
        if (v == arg1) {
            break;
        }
    }

    if (i == 16) {
        fn_800565FC((const char *)&lbl_800921D0);
        return 0;
    }

    return (uptr)arg0->stream_info[i].filename;
}

extern u32 lbl_800921F4[];

s32 fn_80056B50(LSCObject *arg0, s32 arg1) {
    if (arg0 == 0) {
        fn_800565FC((const char *)&lbl_80092188);
        return -1;
    }
    if (arg1 < 0 || arg1 >= arg0->stream_count) {
        fn_800565FC((const char *)&lbl_800921F4);
        return -1;
    }
    arg1 = arg0->read_position + arg1;
    return arg0->stream_info[arg1 % 16].id;
}

s32 fn_80056BE0(LSCObject *lsc) {
    s32 result;
    if (lsc == 0) {
        fn_800565FC((const char *)lbl_80092188);
        result = -1;
    } else {
        result = lsc->stream_count;
    }
    return result;
}

s32 fn_80056C20(uptr arg0) {
    uptr v0;
    u32 t0;

    v0 = arg0;
    if (arg0 == 0) {
        v0 = (uptr)&lbl_80092188;
        t0 = fn_800565FC((const char *)v0);
        v0 = t0;
        v0 = -1;
    } else {
        v0 = *(s8 *)(v0 + 1);
    }
    return v0;
}

extern void fn_80057494(void *);

extern LSCObject lbl_80188A8C[16];

void fn_80056C64(void) {
    u8 local[16];
    s32 i;

    fn_80056710(local);
    i = 0;
    do {
        if (lbl_80188A8C[i].used == 1) {
            fn_80057494(&lbl_80188A8C[i]);
        }
        i++;
    } while (i < 0x10);
    fn_800566F0(local);
}


void fn_80056CD0(LSCObject *arg0) {
    if (arg0 == 0) {
        fn_800565FC((const char *)&lbl_80092188);
    } else if (arg0->state) {
        arg0->state = 0;
        if (arg0->stream != 0 && arg0->reading == 1) {
            fn_8004AC58(arg0->stream);
            arg0->reading = 0;
        }
        arg0->file_sectors = 0;
        if (arg0 == 0) {
            fn_800565FC((const char *)&lbl_80092188);
        } else if (!arg0->state) {
            arg0->write_position = 0;
            arg0->read_position = 0;
            arg0->stream_count = 0;
        }
        arg0->error_count = 0;
    }
}





static inline void lsc_ResetEntries(LSCObject *lsc) {
    if (lsc == 0) {
        fn_800565FC("E0003: Illigal parameter lsc=NULL\n");
    } else if (lsc->state == 0) {
        lsc->write_position = 0;
        lsc->read_position = 0;
        lsc->stream_count = 0;
    }
}

static inline void LSC_Stop(LSCObject *lsc) {
    if (lsc == 0) {
        fn_800565FC("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    if (lsc->state != 0) {
        lsc->state = 0;
        if (lsc->stream != 0 && lsc->reading == 1) {
            fn_8004AC58(lsc->stream);
            lsc->reading = 0;
        }
        lsc->file_sectors = 0;
        lsc_ResetEntries(lsc);
        lsc->error_count = 0;
    }
}

void LSC_Start(LSCObject *lsc) {
    s32 critical_state;
    if (lsc == 0) {
        fn_800565FC("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    fn_80056710(&critical_state);
    if (lsc->state != 0) {
        LSC_Stop(lsc);
    }
    if (lsc->stream_count > 0) {
        lsc->state = 2;
    } else {
        lsc->state = 1;
    }
    fn_800566F0(&critical_state);
}


typedef LSCObject LSCObject_u1;

void fn_8005676C(void);
s32 fn_80056E9C(LSCObject_u1 *lsc, const char *filename, void *directory, s32 offset, s32 sector_count);
unsigned long strlen(const char *str);
s32 fn_8004AEE4(ADXStream *stream);
s32 fn_8004AE78(ADXStream *stream);
void fn_8004AD84(ADXStream *stream);
void fn_8004B0EC(ADXStream *stream);
void fn_8004B180(ADXStream *stream, const char *filename, void *directory, s32 offset, s32 sector_count);
void fn_8004AC04(ADXStream *stream, s32 sector_count);
s32 fn_8004A550(ADXStream *stream, s32 minimum_size, s32 buffer_size);
void fn_8004AE94(ADXStream *stream, s32 position);
void fn_8004ADF4(ADXStream *stream);


static inline LSCStreamInfo *lsc_GetWriteEntry(LSCObject_u1 *lsc) {
    return &lsc->stream_info[lsc->write_position];
}

s32 fn_80056E9C(LSCObject_u1 *lsc, const char *filename, void *directory, s32 offset, s32 sector_count) {
    LSCStreamInfo *info;
    s32 stream_id;
    u32 *words;
    unsigned long i;
    unsigned long filename_length;

    if (lsc == 0) {
        fn_800565FC("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    if (lsc->stream_count >= 16) {
        return -1;
    }
    if (filename == 0) {
        fn_800565FC("E0011: Illigal parameter fname=%s\n", filename);
        return -1;
    }

    words = (u32 *)filename;
    stream_id = lsc->stream_info[(lsc->write_position + 15) % 16].id;
    info = lsc_GetWriteEntry(lsc);
    stream_id = (stream_id == 0x7FFFFFFF) ? 0 : stream_id + 1;
    info->id = stream_id;
    info->filename = filename;
    filename_length = strlen(filename) / 4;
    info->filename_checksum = 0;
    for (i = 0; i < filename_length; i++) {
        info->filename_checksum += words[i];
    }
    info->offset = offset;
    info->sector_count = sector_count;
    info->directory = directory;
    info->state = 0;
    info->read_sectors = 0;

    lsc->stream_count++;
    lsc->write_position = (lsc->write_position + 1) % 16;
    if (lsc->state == 1) {
        lsc->state = 2;
    }
    return stream_id;
}

void fn_800570DC(uptr arg0, uptr arg1) {
    fn_80056E9C((void *)arg0, (void *)arg1, 0, 0, (0x100000 - 1));
}

void fn_8005710C(LSCObject *object, struct ADXStream *stream) {
    object->stream = stream;
}

extern void *memset(void *dest, int value, size_t n);

u32 fn_80057114(uptr arg0) {
    uptr v0;
    u32 t0, t1, t2, t3;
    v0 = arg0;
    if (arg0 != 0) {
    if (arg0 == 0) {
    v0 = (uptr)&lbl_80092188;
    t0 = fn_800565FC((const char *)v0);
    v0 = t0;
    } else {
    if (((LSCObject *)arg0)->state != 0) {
    ((LSCObject *)arg0)->state = 0;
    v0 = (uptr)((LSCObject *)arg0)->stream;
    if (v0 != 0 && (s32)(u8)((LSCObject *)arg0)->reading == 1) {
    fn_8004AC58((void *)v0);
    v0 = t1;
    ((LSCObject *)arg0)->reading = 0;
    }
    v0 = 0;
    ((LSCObject *)arg0)->file_sectors = v0;
    if (arg0 == 0) {
    v0 = (uptr)&lbl_80092188;
    t2 = fn_800565FC((const char *)v0);
    v0 = t2;
    } else {
    if (((LSCObject *)arg0)->state == 0) {
    ((LSCObject *)arg0)->write_position = v0;
    ((LSCObject *)arg0)->read_position = v0;
    ((LSCObject *)arg0)->stream_count = v0;
    }
    }
    ((LSCObject *)arg0)->error_count = 0;
    }
    }
    v0 = arg0;
    ((LSCObject *)arg0)->used = 0;
    t3 = (uptr)memset((void *)v0, 0, sizeof(LSCObject));
    v0 = t3;
    }
    return v0;
}

typedef struct Fn800571EC_Stream Fn800571EC_Stream;

typedef struct Fn800571EC_StreamVtbl {
    void *pad_0[9];
    s32 (*unk_24)(Fn800571EC_Stream *, s32);
} Fn800571EC_StreamVtbl;

struct Fn800571EC_Stream {
    Fn800571EC_StreamVtbl *vtbl;
};

extern char lbl_80092238[];
extern char lbl_80092264[];

static inline LSCObject *fn_800571EC_FindFree(void) {
    LSCObject *entry = NULL;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (lbl_80188A8C[i].used == 0) {
            entry = &lbl_80188A8C[i];
            break;
        }
    }
    return entry;
}

LSCObject *fn_800571EC(Fn800571EC_Stream *stream) {
    u8 lock[8];
    LSCObject *entry;
    s32 i;

    if (stream == NULL) {
        fn_800565FC(lbl_80092238);
        return NULL;
    }

    fn_80056710(lock);
    entry = fn_800571EC_FindFree();

    if (entry == NULL) {
        fn_800565FC(lbl_80092264);
    } else {
        entry->sj = (SJ *)stream;
        entry->state = 0;
        entry->buffer_size = stream->vtbl->unk_24(stream, 0) + stream->vtbl->unk_24(stream, 1);
        entry->minimum_buffer_size = entry->buffer_size * 8 / 10;
        for (i = 0; i < 16; i++) {
            entry->stream_info[i].state = 0;
        }
        entry->used = 1;
    }
    fn_800566F0(lock);
    return entry;
}

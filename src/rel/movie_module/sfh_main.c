#include "types.h"

/* SFHObjectInfo (fn_12_331A8): capacity, active count, the SFHHandle table */
struct fn_12_330E0_lbl_12_bss_1B75C {
    s32 unk_0;
    u32 unk_4;
    uptr unk_8;
};
#include "fzgx_endian.h"

#include "sofdec/sfh_handle.h"

typedef struct SFHObjectInfo {
    int capacity;
    int active_count;
    SFHHandle *objects;
} SFHObjectInfo;

/* The TU's .bss in retail order: the scalar `= 0` first, the others by first use (fn_12_330E0, fn_12_331A8). */
s32 lbl_12_bss_1B758 = 0;
SFHObjectInfo lbl_12_bss_1B75C;
uptr lbl_12_bss_1B768;
extern void *memset(void *, int, u32);
extern void *memcpy(void *, const void *, u32);
extern u8 *strstr(u8 *str, const u8 *needle);
extern char lbl_12_rodata_10DC[5];
extern const char lbl_12_rodata_10A8[49];
extern s32 memcmp(uptr arg0, uptr arg1, u32 arg2);
extern char lbl_12_rodata_10E4[25];

/* fzgx:begin fn_12_30BF8 */
/* --- rel/movie_module/fn_12_30BF8.c --- */
/* --- rel/movie_module/fn_12_30BF8.c --- */

typedef struct SFHStreamRecord {
    unsigned char reserved[0x18];
    unsigned char id;
    unsigned char codec;
    union {
        unsigned char codec_bytes[2];
        unsigned short codec_word;
    };
    union {
        unsigned char media_bytes[4];
        unsigned int media_word;
    };
    unsigned char effective_features;
    unsigned char color_type;
    unsigned char picture_type;
    unsigned char flags;
    unsigned char expand;
    unsigned char gop_n;
    unsigned char gop_m;
    unsigned char fx_type;
    unsigned char trailing[0x18];
} SFHStreamRecord;

static inline int sfh_is_valid(const SFHHandle *handle) {
    int valid;
    switch (handle->state) {
    case -1:
    case 0:
    case 1:
        valid = 0;
        break;
    default:
        valid = 1;
        break;
    }
    return valid;
}

static inline int sfh_is_version_ok(const SFHHandle *handle) {
    return handle->version == 0x6B || handle->version >= 0x6E;
}

static inline int sfh_is_analyzable(const SFHHandle *handle) {
    if (!sfh_is_valid(handle))
        return 0;
    if (!sfh_is_version_ok(handle))
        return 0;
    return 1;
}

static inline unsigned int sfh_stream_class(unsigned char stream_id) {
    unsigned int type = stream_id;
    if (type >= 0xC0 && type <= 0xDF) {
        type = 0xC0;
    } else if (type >= 0xE0 && type <= 0xEF) {
        type = 0xE0;
    } else if (type == 0xBD || type == 0xBF) {
        type = 0xBD;
    } else {
        type = 0;
    }
    return type;
}

static inline int sfh_is_effective_video(const SFHStreamRecord *stream, unsigned char stream_id) {
    int valid;
    if (sfh_stream_class(stream_id) != 0xE0) {
        valid = 0;
    } else if (stream->effective_features > 1) {
        valid = 0;
    } else if (stream->effective_features == 0) {
        valid = 0;
    } else {
        valid = 1;
    }
    return valid;
}

static inline const SFHStreamRecord *sfh_find_handle_stream(const SFHHandle *handle, unsigned int stream_id) { const unsigned char *header = handle->header;
    int i;
    const SFHStreamRecord *candidate;
    const SFHStreamRecord *stream;
    if (!sfh_is_analyzable(handle))
        return 0;
    stream = 0;
    i = 0;
    for (; i < 26; i++) {
        candidate = (const SFHStreamRecord *)(header + 0x180);
        if (candidate->id == stream_id) {
            stream = candidate;
            break;
        }
        header += sizeof(SFHStreamRecord);
    }
    return stream;
}

int fn_12_30BF8(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->gop_m;
    if (*result > 0x3F) *result = -1;
    return 1;
}
/* fzgx:end fn_12_30BF8 */

/* fzgx:begin fn_12_30D8C */
int fn_12_30D8C(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->gop_n;
    if (*result > 0x3F) *result = -1;
    return 1;
}
/* fzgx:end fn_12_30D8C */

/* fzgx:begin fn_12_30F20 */
int fn_12_30F20(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->expand;
    return 1;
}
/* fzgx:end fn_12_30F20 */

/* fzgx:begin fn_12_310A0 */
int fn_12_310A0(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0)
        return 0;
    if (!sfh_is_effective_video(stream, stream_id))
        return 0;
    *result = (stream->flags >> 4) & 1;
    return 1;
}
/* fzgx:end fn_12_310A0 */

/* fzgx:begin fn_12_31224 */
int fn_12_31224(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->flags & 1;
    return 1;
}
/* fzgx:end fn_12_31224 */

/* fzgx:begin fn_12_313A8 */
int fn_12_313A8(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->picture_type;
    return 1;
}
/* fzgx:end fn_12_313A8 */

/* fzgx:begin fn_12_31528 */
int fn_12_31528(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->color_type;
    return 1;
}
/* fzgx:end fn_12_31528 */

/* fzgx:begin fn_12_316A8 */
static inline int sfh_picture_rate(unsigned int code) {
    switch (code) {
    case 1: return 23976;
    case 2: return 24000;
    case 3: return 25000;
    case 4: return 29970;
    case 5: return 30000;
    case 6: return 50000;
    case 7: return 59940;
    case 8: return 60000;
    default: return 0;
    }
}
int fn_12_316A8(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    *result = sfh_picture_rate(stream->media_bytes[3]);
    return 1;
}
/* fzgx:end fn_12_316A8 */

/* fzgx:begin fn_12_31860 */
int fn_12_31860(SFHHandle *handle, unsigned char stream_id, int *width, int *height) {
    const SFHStreamRecord *stream;
    const unsigned char *dimensions;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    dimensions = stream->media_bytes;
    *width = dimensions[0];
    *width = (*width << 4) | ((dimensions[1] >> 4) & 0xF);
    *width &= 0xFFF;
    *height = dimensions[1];
    *height = (*height << 8) | dimensions[2];
    *height &= 0xFFF;
    return 1;
}
/* fzgx:end fn_12_31860 */

/* fzgx:begin fn_12_319EC */
int fn_12_319EC(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    int encoded_rate;
    int bit_rate;
    int value;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    encoded_rate = FZGX_BE16_FIELD(stream->codec_word);
    bit_rate = (signed short)(unsigned short)(
        ((encoded_rate << 8) & 0xFF00) |
        (unsigned char)(encoded_rate >> 8));
    value = bit_rate;
    if (bit_rate == 0xFFFF) value = 0;
    *result = value;
    return 1;
}
/* fzgx:end fn_12_319EC */

/* fzgx:begin fn_12_31B5C */
int fn_12_31B5C(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    *result = stream->codec;
    return 1;
}
/* fzgx:end fn_12_31B5C */

/* fzgx:begin fn_12_31CA4 */
/* --- rel/movie_module/fn_12_31CA4.c --- */
/* little-endian header number, see swap_movie_word */
static inline unsigned int sfh_swap_word(unsigned int value) {
    unsigned int low = (unsigned short)value;

    return (low << 24) | ((low << 8) & 0xFF0000) | ((value >> 8) & 0xFF00) | (value >> 24);
}

int fn_12_31CA4(SFHHandle *handle, unsigned char stream_id, unsigned int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    *result = sfh_swap_word(FZGX_BE32_FIELD(stream->media_word));
    return 1;
}
/* fzgx:end fn_12_31CA4 */

/* fzgx:begin fn_12_31DFC */
int fn_12_31DFC(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    *result = stream->codec_bytes[1];
    return 1;
}
/* fzgx:end fn_12_31DFC */

/* fzgx:begin fn_12_31F44 */
int fn_12_31F44(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    if (stream->codec != 1) return 0;
    *result = stream->codec_bytes[0];
    return 1;
}
/* fzgx:end fn_12_31F44 */

/* fzgx:begin fn_12_320A0 */
int fn_12_320A0(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    *result = stream->codec;
    return 1;
}
/* fzgx:end fn_12_320A0 */

/* fzgx:begin fn_12_321E8 */
/* --- rel/movie_module/fn_12_321E8.c --- */
/* --- rel/movie_module/fn_12_321E8.c --- */
typedef struct MovieContext {
    int state;
    void *movie;
    u8 _pad[4];
    int kind;
} MovieContext;

/* The SFH header holds little-endian numbers: retail loads the word big-endian and swaps it, so the host
 * loads it big-endian too (FZGX_BE*_LOAD) before the same swap. */
static inline u32 swap_movie_word(u32 value) {
    u32 low = (u16)value;

    return (low << 24) | ((low << 8) & 0xff0000) | ((value >> 8) & 0xff00) | (value >> 24);
}

int fn_12_321E8(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
    case -1: case 0: case 1:
        ok = 0;
        break;
    default:
        ok = 1;
        break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = swap_movie_word(FZGX_BE32_LOAD(movie + 0xc0));
    return 1;
}
/* fzgx:end fn_12_321E8 */

/* fzgx:begin fn_12_32280 */
/* --- rel/movie_module/fn_12_32280.c --- */
int fn_12_32280(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
    case -1: case 0: case 1:
        ok = 0;
        break;
    default:
        ok = 1;
        break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = swap_movie_word(FZGX_BE32_LOAD(movie + 0xbc));
    return 1;
}
/* fzgx:end fn_12_32280 */

/* fzgx:begin fn_12_32318 */
/* --- rel/movie_module/fn_12_32318.c --- */
int fn_12_32318(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
    case -1: case 0: case 1:
        ok = 0;
        break;
    default:
        ok = 1;
        break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = swap_movie_word(FZGX_BE32_LOAD(movie + 0xb8));
    return 1;
}
/* fzgx:end fn_12_32318 */

/* fzgx:begin fn_12_323B0 */
/* --- rel/movie_module/fn_12_323B0.c --- */
int fn_12_323B0(MovieContext *self, u32 *result) {
    int kind_ok;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
    case -1: case 0: case 1:
        ok = 0;
        break;
    default:
        ok = 1;
        break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        int kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    if (self->kind < 0x6e) {
        return 0;
    }

    *result = swap_movie_word(FZGX_BE32_LOAD(movie + 0xb4));
    return 1;
}
/* fzgx:end fn_12_323B0 */

/* fzgx:begin fn_12_3245C */
/* --- rel/movie_module/fn_12_3245C.c --- */
/* --- rel/movie_module/fn_12_3245C.c --- */

int fn_12_3245C(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
    case -1: case 0: case 1:
        ok = 0;
        break;
    default:
        ok = 1;
        break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = movie[0xb3];
    return 1;
}
/* fzgx:end fn_12_3245C */

/* fzgx:begin fn_12_324E4 */
/* --- rel/movie_module/fn_12_324E4.c --- */
int fn_12_324E4(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
    case -1: case 0: case 1:
        ok = 0;
        break;
    default:
        ok = 1;
        break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = movie[0xb2];
    return 1;
}
/* fzgx:end fn_12_324E4 */

/* fzgx:begin fn_12_3256C */
/* --- rel/movie_module/fn_12_3256C.c --- */
int fn_12_3256C(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
case -1: case 0: case 1: {

        ok = 0;
    
} break;
default: {

        ok = 1;
    
} break;
}

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = ((movie)[0xb1]);
    return 1;
}
/* fzgx:end fn_12_3256C */

/* fzgx:begin fn_12_325F4 */
/* --- rel/movie_module/fn_12_325F4.c --- */
int fn_12_325F4(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
case -1: case 0: case 1: {

        ok = 0;
    
} break;
default: {

        ok = 1;
    
} break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = movie[0xb0];
    return 1;
}
/* fzgx:end fn_12_325F4 */

/* fzgx:begin fn_12_3267C */
/* --- rel/movie_module/fn_12_3267C.c --- */
int fn_12_3267C(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
    case -1: case 0: case 1:
        ok = 0;
        break;
    default:
        ok = 1;
        break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = swap_movie_word(FZGX_BE32_LOAD(movie + 0x8c));
    return 1;
}
/* fzgx:end fn_12_3267C */

/* fzgx:begin fn_12_32714 */
/* --- rel/movie_module/fn_12_32714.c --- */
/* --- rel/movie_module/fn_12_32714.c --- */

static inline s16 swap_movie_value(s16 value) {
    return (s16)(u16)(((((value << 8) & 0xff00)) | (((value >> 8) & 0xff))));
}

int fn_12_32714(MovieContext *self, s32 *result) {
    s32 kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;
    s16 value;

    switch (self->state) {
    case -1: case 0: case 1:
        ok = 0;
        break;
    default:
        ok = 1;
        break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = (s16)(0);
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = (s16)(1);
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    value = FZGX_BE16S_LOAD(movie + 0x88);
    *result = swap_movie_value(value);
    return 1;
}
/* fzgx:end fn_12_32714 */

/* fzgx:begin fn_12_327AC */
/* --- rel/movie_module/fn_12_327AC.c --- */
int fn_12_327AC(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
case -1: case 0: case 1: {

        ok = 0;
    
} break;
default: {

        ok = 1;
    
} break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = movie[0x84];
    return 1;
}
/* fzgx:end fn_12_327AC */

/* fzgx:begin fn_12_32834 */
/* --- rel/movie_module/fn_12_32834.c --- */
int fn_12_32834(MovieContext *self, u32 *result) {
    int kind_ok;
    int kind;
    u8 *movie = (u8 *)self->movie;
    int ok;

    switch (self->state) {
    case -1: case 0: case 1:
        ok = 0;
        break;
    default:
        ok = 1;
        break;
    }

    if (ok == 0) {
        ok = 0;
    } else {
        kind = self->kind;
        kind_ok = 0;
        if (kind == 0x6b || kind >= 0x6e) {
            kind_ok = 1;
        }
        if (!(kind_ok != 0)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok == 0) {
        return 0;
    }

    *result = swap_movie_word(FZGX_BE32_LOAD(movie + 0x80));
    return 1;
}
/* fzgx:end fn_12_32834 */

/* fzgx:begin fn_12_328CC */
/* --- rel/movie_module/fn_12_328CC.c --- */

static inline int sfh_get_tool_str(SFHHandle *handle, const unsigned char *source, char *output) {
    if (!sfh_is_valid(handle)) return 0;
    memset(output, 0, 0x21);
    memcpy(output, source, 0x20);
    return 1;
}

static inline int sfh_is_digit(int character) {
    int valid = 0;
    if (character >= '0' && character <= '9') valid = 1;
    return valid;
}

static inline int sfh_atoi(const char **text) {
    const char *digit = *text;
    int character;
    int value = 0;

    for (;;) {
        character = *digit;
        if (character == '.' || character == ' ' || character == 0) break;
        if (!sfh_is_digit(character)) break;
        value = value * 10 + character;
        value -= '0';
        digit++;
    }
    *text = digit;
    return value;
}

static inline int sfh_get_str_ver(const char *text, int *major, int *minor) {
    const char *digit = ((const char *)strstr( (u8 *)(const char *)(text), (const u8 *)(const char *)((((const char *)&lbl_12_rodata_10DC)))));

    if (digit == 0) return 0;
    digit += 4;
    *major = sfh_atoi(&digit);
    digit++;
    *minor = sfh_atoi(&digit);
    return 1;
}

int fn_12_328CC(SFHHandle *handle, int *major, int *minor) {
    const unsigned char *header;
    const unsigned char *tool_string;
    char tool_version[33];

    header = handle->header;
    tool_string = header + 0x60;
    if (!sfh_get_tool_str(handle, tool_string, tool_version)) return 0;
    if (!sfh_get_str_ver(tool_version, major, minor)) return 0;
    return 1;
}
/* fzgx:end fn_12_328CC */

/* fzgx:begin fn_12_32A70 */
static inline const SFHStreamRecord *sfh_find_stream(const unsigned char *header, unsigned int stream_id) { long i;
    const SFHStreamRecord *candidate;
    const SFHStreamRecord *stream;
    stream = 0;
    for (i = 0; i < 26; i++) {
        candidate = (const SFHStreamRecord *)(header + 0x180 + i * 0x40);
        if (candidate->id == stream_id) {
            stream = candidate;
            break;
        }
    }
    return stream;
}

static inline const SFHStreamRecord *sfh_feature_stream(const SFHHandle *handle, unsigned int stream_id) { const unsigned char *header = handle->header;
    const SFHStreamRecord *stream;
    stream = !sfh_is_analyzable(handle) ? 0 : sfh_find_stream(header, stream_id);
    return stream;
}

static inline int sfh_effective_features(const SFHStreamRecord *stream, unsigned int stream_id, unsigned int expected_class) { int valid;
    if (sfh_stream_class(stream_id) != expected_class) {
        valid = 0;
    } else if (stream->effective_features > 1) {
        valid = 0;
    } else if (stream->effective_features == 0) {
        valid = 0;
    } else {
        valid = 1;
    }
    return valid;
}

int fn_12_32A70(SFHHandle *handle, unsigned char stream_id, int *result) {
    const SFHStreamRecord *stream;
    int stream_class;
    unsigned int stream_id_value;
    if (handle->version < 0x6E)
        return 0;
    stream_id_value = stream_id;
    stream_class = sfh_stream_class(stream_id_value);
    switch (stream_class) {
    case 0xC0:
        stream = sfh_feature_stream(handle, stream_id_value);
        if (stream == 0)
            return 0;
        *result = sfh_effective_features(stream, stream_id_value, 0xC0);
        break;
    case 0xE0:
        stream = sfh_feature_stream(handle, stream_id_value);
        if (stream == 0)
            return 0;
        *result = sfh_effective_features(stream, stream_id_value, 0xE0);
        break;
    default:
        return 0;
    }
    return 1;
}
/* fzgx:end fn_12_32A70 */

/* fzgx:begin fn_12_32DBC */
int fn_12_32DBC(SFHHandle *handle, unsigned char stream_id, int *result) {
    const unsigned char *header;
    *result = 0;
    header = handle->header;
    if (!sfh_is_analyzable(handle))
        return 0;
    if (sfh_find_stream(header, stream_id) != 0) {
        *result = 1;
    } else {
        *result = 0;
    }
    return 1;
}
/* fzgx:end fn_12_32DBC */

/* fzgx:begin fn_12_32EAC */
/* --- rel/movie_module/fn_12_32EAC.c --- */
struct fn_12_32EAC_Arg0 {
    u32 unk_0;
    uptr unk_4;
    u32 unk_8;
    u32 unk_C;
};
struct fn_12_32EAC_Arg1 {
    u32 unk_0;
};


static inline s32 digit(s32 c) {
    s32 result = 0;
    if (c >= 48 && c <= 57) result = 1;
    return result;
}
static inline u32 number(s8 **p) {
    s8 *v6 = *p;
    s32 c;
    u32 v0 = 0;
    for (;;) {
        c = *v6;
        if (c == 46 || c == 32 || c == 0) break;
        if (!digit(c)) break;
        v0 = c + v0 * 10;
        v0 -= 48;
        ++v6;
    }
    *p = v6;
    return v0;
}
static inline s32 parse(u8 *buf, u32 *major, u32 *minor) {
    s8 *v4 = (s8 *)strstr(buf, (const u8 *)lbl_12_rodata_10DC);
    if (!v4) return 0;
    v4 += 4;
    *major = number(&v4);
    ++v4;
    *minor = number(&v4);
    return 1;
}
static inline s32 copy(struct fn_12_32EAC_Arg0 *arg0, void *buf) {
    uptr v1 = arg0->unk_4 + 96;
    s32 ok;
    switch ((s32)arg0->unk_0) {
    case -1: case 0: case 1: ok = 0; break;
    default: ok = 1; break;
    }
    if (!ok) return 0;
    memset(buf, 0, 33);
    memcpy(buf, (void *)v1, 32);
    return 1;
}
static inline s32 version(struct fn_12_32EAC_Arg0 *arg0, u32 *major, u32 *minor) {
    struct { u8 a[33]; } loc_8;
    if (!copy(arg0, &loc_8)) return 0;
    if (!parse((u8 *)&loc_8, major, minor)) return 0;
    return 1;
}
s32 fn_12_32EAC(struct fn_12_32EAC_Arg0 *arg0, struct fn_12_32EAC_Arg1 *arg1) {
    uptr v0;
    u32 v2;
    u32 v3;
    arg1->unk_0 = 0;
    v0 = arg0->unk_4 + 32;
    if ((s32)((u32)__cntlzw(arg0->unk_0) >> 5) == 1) return 0;
    if (arg0->unk_8 < 2048) {
        arg0->unk_0 = -1;
        return 0;
    }
    if (memcmp(v0, (uptr)lbl_12_rodata_10E4, 24) != 0) {
        arg0->unk_0 = -1;
        return 0;
    }
    arg0->unk_0 = 2;
    if (!version(arg0, &v2, &v3)) return 0;
    arg0->unk_C = v3 + v2 * 100;
    arg1->unk_0 = 1;
    return 1;
}
/* fzgx:end fn_12_32EAC */

/* fzgx:begin fn_12_330E0 */
/* --- rel/movie_module/fn_12_330E0.c --- */

struct fn_12_330E0_Arg0 {
    u32 unk_0;
    uptr unk_4;
    u32 unk_8;
    u32 unk_C;
};

u32 fn_12_330E0(struct fn_12_330E0_Arg0 *arg0) {
    u32 v0;
    arg0->unk_0 = 0;
    arg0->unk_4 = 0;
    arg0->unk_8 = 0;
    arg0->unk_C = 0;
    v0 = (*((struct fn_12_330E0_lbl_12_bss_1B75C *)&lbl_12_bss_1B75C)).unk_4;
    (*((struct fn_12_330E0_lbl_12_bss_1B75C *)&lbl_12_bss_1B75C)).unk_4 = (v0 - 1);
    return v0;
}
/* fzgx:end fn_12_330E0 */

/* fzgx:begin fn_12_3310C */
/* --- rel/movie_module/fn_12_3310C.c --- */

typedef struct MovieEntry {
    s32 used;
    uptr arg0;
    u32 arg1;
    u32 unk_0c;
} MovieEntry;
#if !FZGX_RETAIL_LAYOUT
/* fn_12_3310C walks the table fn_12_331A8 clears (SFHHandle records) with this view */
_Static_assert(sizeof(MovieEntry) == sizeof(SFHHandle), "MovieEntry and SFHHandle have one stride");
#endif

MovieEntry *fn_12_3310C(const void *arg0, u32 arg1) {
    MovieEntry *entry;
    s32 count;
    MovieEntry *last;
    s32 index;
    s32 i;

    count = (*((struct fn_12_330E0_lbl_12_bss_1B75C *)&lbl_12_bss_1B75C)).unk_0;
    last = 0;
    index = (s32)(*((struct fn_12_330E0_lbl_12_bss_1B75C *)&lbl_12_bss_1B75C)).unk_4;
    entry = (MovieEntry *)(*((struct fn_12_330E0_lbl_12_bss_1B75C *)&lbl_12_bss_1B75C)).unk_8;
    if (index >= count) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        last = entry;
        if (entry->used == 0) {
            break;
        }
        entry++;
    }

    last->used = 1;
    last->arg0 = (uptr)arg0;
    last->arg1 = arg1;
    (*((struct fn_12_330E0_lbl_12_bss_1B75C *)&lbl_12_bss_1B75C)).unk_4++;
    return last;
}
/* fzgx:end fn_12_3310C */

/* fzgx:begin fn_12_33178 */
/* --- rel/movie_module/fn_12_33178.c --- */

void fn_12_33178(void) {
    if (--lbl_12_bss_1B758 > 0) {
        return;
    }
    (*((struct fn_12_330E0_lbl_12_bss_1B75C *)&lbl_12_bss_1B75C)).unk_0 = 0;
    (*((struct fn_12_330E0_lbl_12_bss_1B75C *)&lbl_12_bss_1B75C)).unk_4 = 0;
    (*((struct fn_12_330E0_lbl_12_bss_1B75C *)&lbl_12_bss_1B75C)).unk_8 = 0;
}
/* fzgx:end fn_12_33178 */

/* fzgx:begin fn_12_331A8 */




static inline void sfh_ClearHn(SFHHandle *objects, int capacity) {
    int i;
    for (i = 0; i < capacity; i++) {
        objects[i].state = 0;
        objects[i].header = 0;
        objects[i].header_size = 0;
        objects[i].version = 0;
    }
}

void fn_12_331A8(int capacity, SFHHandle *objects) {
    if ((s32)lbl_12_bss_1B758 > 0) {
        return;
    }
    lbl_12_bss_1B758++;
    lbl_12_bss_1B768 = (uptr)lbl_12_rodata_10A8;
    sfh_ClearHn(objects, capacity);
    lbl_12_bss_1B75C.capacity = capacity;
    lbl_12_bss_1B75C.active_count = 0;
    lbl_12_bss_1B75C.objects = objects;
}
/* fzgx:end fn_12_331A8 */

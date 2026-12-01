#include "types.h"
#include "sofdec/mpv.h"
#include "sofdec/sj.h"
#include "sofdec/mpvabdec.h"

typedef s32 (*MPVFunc)();

/* motion vector code state of one prediction direction (0x2C0 forward, 0x2E4 backward) */
typedef struct MPVMotionCode {
    u32 full_pel;  /* 0x00 */
    u32 r_size;    /* 0x04: f_code - 1 */
    u32 shift;     /* 0x08: 27 - r_size */
    u32 f;         /* 0x0C: 1 << r_size */
    s32 pmv[4];    /* 0x10: cleared by fn_12_9744 */
    u32 unk_20;
} MPVMotionCode;

typedef struct MPVUserStream {
    SJ *stream;
    void (*callback)(void *argument, int index);
    void *callback_argument;
} MPVUserStream;

typedef struct MPVHandle {
    u8 pad_0[0x190];
    s32 conditions[16];             /* 0x190 */
    s32 width;                      /* 0x1D0 */
    s32 height;                     /* 0x1D4 */
    s32 mb_width;                   /* 0x1D8 */
    s32 mb_height;                  /* 0x1DC */
    s32 frame_rate_code;            /* 0x1E0 */
    u32 temporal_reference;         /* 0x1E4 */
    s32 picture_coding_type;        /* 0x1E8 */
    u32 drop_frame;                 /* 0x1EC */
    u32 time_hours;                 /* 0x1F0 */
    u32 time_minutes;               /* 0x1F4 */
    u32 time_seconds;               /* 0x1F8 */
    u32 time_pictures;              /* 0x1FC */
    u32 gop_count;                  /* 0x200 */
    u8 pad_204[0x28];
    s32 unk_22c;                    /* 0x22C */
    s32 unk_230;                    /* 0x230 */
    u8 pad_234[0x40];
    s32 aspect_ratio;               /* 0x274 */
    s32 bit_rate;                   /* 0x278 */
    s32 vbv_buffer_size;            /* 0x27C */
    s32 constrained;                /* 0x280 */
    u32 closed_gop;                 /* 0x284 */
    u32 broken_link;                /* 0x288 */
    u32 vbv_delay;                  /* 0x28C */
    MPVFunc func_290;               /* 0x290 */
    MPVFunc func_294;               /* 0x294: called after a slice header */
    MPVFunc func_298;
    MPVFunc func_29c;
    MPVFunc func_2a0;
    MPVFunc func_2a4;
    MPVFunc func_2a8;
    MPVFunc func_2ac;
    MPVFunc func_2b0;
    MPVFunc func_2b4;
    u32 unk_2b8;
    u32 quantizer_scale;            /* 0x2BC */
    MPVMotionCode motion[2];        /* 0x2C0 */
    u32 mb_address;                 /* 0x308 */
    s32 mb_count;                   /* 0x30C: macroblocks per picture - 1 */
    u8 pad_310[0x930];
    u8 intra_quantizer_matrix[0x40];     /* 0xC40 */
    u8 non_intra_quantizer_matrix[0x40]; /* 0xC80 */
    u8 pad_cc0[0x600];
    s32 unk_12c0;                   /* 0x12C0: set when a picture was dropped */
    s32 unk_12c4;                   /* 0x12C4 */
    SJCK header_chunk;              /* 0x12C8 */
    s32 bit_offset;                 /* 0x12D0 */
    s32 decoder_mode;               /* 0x12D4 */
    s32 stc_code[3];                /* 0x12D8 */
    s32 dc_mode;                    /* 0x12E4 */
    s32 (*decode_intra_block)(MPVABDECContext *, MPVABDECBlock *);    /* 0x12E8 */
    s32 (*decode_nonintra_block)(MPVABDECContext *, MPVABDECBlock *); /* 0x12EC */
    u32 unk_12f0;
    s32 unk_12f4;                   /* 0x12F4 */
    u8 *y_dc_size;                  /* 0x12F8 */
    u8 *chroma_dc_size;             /* 0x12FC */
    u32 unk_1300;
    s32 header_level;               /* 0x1304: 1 sequence, 2 GOP, 3 picture */
    MPVUserStream user_streams[4];  /* 0x1308 */
    void *picture_user_buffer;      /* 0x1338 */
    s32 picture_user_capacity;      /* 0x133C */
    s32 picture_user_size;          /* 0x1340 */
    u8 mb_position[0x654][2];       /* 0x1344 */
} MPVHandle;

u32 fn_800589BC(const SJCK *source, s32 nbyte, SJCK *first, SJCK *remainder);
SJ *fn_80057B9C(void *buffer, int buffer_size);
int fn_12_A660(MPVHandle *handle, int error);
extern s32 fn_12_CAB4(MPVHandle *handle);
extern u8 *fn_12_A0D8(u8 *data, s32 size, u32 mask);
extern u32 fn_12_A2C4(const u8 *data);
extern int fn_12_20170(void *context, void *stream);
extern void fn_12_9730(MPVHandle *handle);
extern void fn_12_9744(MPVMotionCode *motion);
struct MPVContext;
extern s32 MPVCDEC_IntraBlocks(struct MPVContext *context);
extern s32 fn_12_72F4(void *o);
extern void fn_12_33364(u32 *dst, u32 *src, u32 size);
extern void fn_12_33428(u32 *dst, u32 value, u32 count);
extern int atoi(const char *str);
extern s32 strncmp(const char *s1, const char *s2, size_t n);
void *memcpy(void *destination, const void *source, size_t size);
extern const char lbl_12_rodata_87C[];
extern const char lbl_12_rodata_884[];
extern s8 *lbl_12_bss_6918;
extern s8 *lbl_12_bss_6914;
extern s8 *lbl_12_bss_6910;
extern s8 *lbl_12_bss_690C;
extern u32 lbl_12_bss_4DC0[];
extern s8 lbl_12_bss_4E00[];
extern MPVFunc const lbl_12_rodata_7A4[];
extern MPVFunc const lbl_12_rodata_7AC[];
#ifdef __MWERKS__
extern s32 fn_12_11188__fzgx_offset_0(void);
extern s32 fn_12_11204__fzgx_offset_0(void);
extern s32 fn_12_11254__fzgx_offset_0(void);
extern s32 fn_12_11860__fzgx_offset_0(void);
extern s32 fn_12_120E4__fzgx_offset_0(void);
extern s32 fn_12_121BC__fzgx_offset_0(void);
extern s32 fn_12_12270__fzgx_offset_0(void);
extern s32 fn_12_124A0__fzgx_offset_0(void);
extern s32 fn_12_77F4__fzgx_offset_0(void);
extern s32 fn_12_7870__fzgx_offset_0(void);
extern s32 fn_12_78C0__fzgx_offset_0(void);
extern s32 fn_12_7940__fzgx_offset_0(void);
extern s32 fn_12_86B8__fzgx_offset_0(void);
extern s32 fn_12_873C__fzgx_offset_0(void);
extern s32 fn_12_879C__fzgx_offset_0(void);
extern s32 fn_12_87FC__fzgx_offset_0(void);
extern s32 fn_12_89D4__fzgx_offset_0(void);
extern s32 fn_12_8A10__fzgx_offset_0(void);
extern s32 fn_12_8BD8__fzgx_offset_0(void);
extern s32 fn_12_8F80__fzgx_offset_0(void);
extern s32 fn_12_975C__fzgx_offset_0(void);
extern s32 fn_12_9D08__fzgx_offset_0(void);
#else
/* offset 0 of a function is the function itself; the tables hold them as MPVFunc */
struct fn_12_7870_Arg2;
struct fn_12_7870_Arg3;
struct fn_12_8A10_Arg0;
struct fn_12_8BD8_ctx;
struct fn_12_975C_Arg1;
struct fn_12_9D08_ctx;
extern void fn_12_11188(void *movie, u32 value, u32 *out, const void *dimensions);
extern void fn_12_11204(uptr arg0, uptr arg1, struct fn_12_7870_Arg2 *arg2, struct fn_12_7870_Arg3 *arg3);
extern void fn_12_11254(void *movie, s32 frame);
extern void fn_12_11860(void *context, s32 count);
extern void fn_12_120E4(void *module);
extern void fn_12_121BC(void *module);
extern void fn_12_12270(void *module);
extern void fn_12_124A0(void *context);
extern void fn_12_77F4(void *movie, s32 arg1, int *out, const void *scale);
extern void fn_12_7870(uptr arg0, uptr arg1, struct fn_12_7870_Arg2 *arg2, struct fn_12_7870_Arg3 *arg3);
extern void fn_12_78C0(void *movie, s32 frame);
extern void fn_12_7940(void *m, s32 n);
extern void fn_12_86B8(void *arg0);
extern void fn_12_873C(void *module);
extern void fn_12_879C(void *module);
extern void fn_12_87FC(void *module);
extern void fn_12_89D4(void *module);
extern void fn_12_8A10(struct fn_12_8A10_Arg0 *arg0);
extern void fn_12_8BD8(struct fn_12_8BD8_ctx *arg0, void *arg1);
extern void fn_12_8F80(void *context, void *stream);
extern void fn_12_975C(uptr arg0, struct fn_12_975C_Arg1 *arg1);
extern void fn_12_9D08(struct fn_12_9D08_ctx *arg0, void *arg1);
#define fn_12_11188__fzgx_offset_0 ((MPVFunc)fn_12_11188)
#define fn_12_11204__fzgx_offset_0 ((MPVFunc)fn_12_11204)
#define fn_12_11254__fzgx_offset_0 ((MPVFunc)fn_12_11254)
#define fn_12_11860__fzgx_offset_0 ((MPVFunc)fn_12_11860)
#define fn_12_120E4__fzgx_offset_0 ((MPVFunc)fn_12_120E4)
#define fn_12_121BC__fzgx_offset_0 ((MPVFunc)fn_12_121BC)
#define fn_12_12270__fzgx_offset_0 ((MPVFunc)fn_12_12270)
#define fn_12_124A0__fzgx_offset_0 ((MPVFunc)fn_12_124A0)
#define fn_12_77F4__fzgx_offset_0 ((MPVFunc)fn_12_77F4)
#define fn_12_7870__fzgx_offset_0 ((MPVFunc)fn_12_7870)
#define fn_12_78C0__fzgx_offset_0 ((MPVFunc)fn_12_78C0)
#define fn_12_7940__fzgx_offset_0 ((MPVFunc)fn_12_7940)
#define fn_12_86B8__fzgx_offset_0 ((MPVFunc)fn_12_86B8)
#define fn_12_873C__fzgx_offset_0 ((MPVFunc)fn_12_873C)
#define fn_12_879C__fzgx_offset_0 ((MPVFunc)fn_12_879C)
#define fn_12_87FC__fzgx_offset_0 ((MPVFunc)fn_12_87FC)
#define fn_12_89D4__fzgx_offset_0 ((MPVFunc)fn_12_89D4)
#define fn_12_8A10__fzgx_offset_0 ((MPVFunc)fn_12_8A10)
#define fn_12_8BD8__fzgx_offset_0 ((MPVFunc)fn_12_8BD8)
#define fn_12_8F80__fzgx_offset_0 ((MPVFunc)fn_12_8F80)
#define fn_12_975C__fzgx_offset_0 ((MPVFunc)fn_12_975C)
#define fn_12_9D08__fzgx_offset_0 ((MPVFunc)fn_12_9D08)
#endif

void fn_12_ABDC(MPVHandle *arg0, SJ *arg1);
int fn_12_AE70(MPVHandle *context, SJ *stream);
int fn_12_B254(MPVHandle *context, const u8 *data, int length);
int fn_12_B3E0(MPVHandle *context, const u8 *data, int length);
s32 fn_12_B598(MPVHandle *ctx, SJ *movie);
s32 fn_12_B9E8(MPVHandle *arg0, SJ *stream);
int fn_12_BBC0(MPVHandle *context, SJ *stream);
int fn_12_C2C8(void *handle, SJ *stream);

/* MPV_MoveChunk, inlined by its callers in this file */
static inline int mpvhdec_MoveChunk(SJ *stream, int channel, int size) {
    SJCK chunk;
    int source_channel = channel;
    channel = channel == 0;
    stream->interface->get_chunk(stream, source_channel, size, &chunk);
    stream->interface->put_chunk(stream, channel, &chunk);
    return chunk.len;
}

/* fzgx:begin fn_12_ABDC */
#pragma opt_propagation off

/* --- rel/movie_module/fn_12_ABDC.c --- */
void fn_12_ABDC(MPVHandle *arg0, SJ *arg1)
{
 uptr v0;
 u32 v8;
 u32 v9;
 u32 v2;
 u8 *v1;
 u32 v3;
 u32 v4;
 u32 v5;
 u32 v6;
 u32 v7;
 u32 v10;
 u32 v11;
 u32 v12;
 u32 v13;
 u32 v14;
 u32 v15;
 u32 v16;
 u32 v17;
 uptr v18;
 u32 v19;
 uptr v20;
 SJCK chunk;
 arg1->interface->get_chunk(arg1, 1, 0x7fffffff, &arg0->header_chunk);
 v0 = (uptr)arg0->header_chunk.data;
 v1 = (u8 *)(v0 & ~3);
 v2 = (v0 - (uptr)v1) << 3;
 v5 = *(u32 *)v1;
 v6 = *(u32 *)(v1 + 4);
 v1 += 8;
 v5 <<= v2;
 if ((s32)v2 >= 32) {
  v2 -= 32;
  v5 = v6 << v2;
  v6 = *(u32 *)v1;
  v1 += 4;
 }
 if ((s32)v2 != 0) {
  v8 = v6 << v2;
  v0 = v5 | (v6 >> (32 - v2));
 } else {
  v0 = v5;
  v8 = v6;
 }
 v9 = *(u32 *)v1;
 v1 += 4;
 arg0->mb_address = (((v0 & 0xff) - 1) * arg0->mb_width) - 1;
 if ((s32)v2 >= 27) {
  v2 -= 27;
  if (v2 != 0) {
   v8 |= v9 >> (5 - v2);
   arg0->quantizer_scale = v8 >> 27;
   v8 = v9 << v2;
  } else {
   v15 = v8 >> 27;
   v8 = v9;
   arg0->quantizer_scale = v15;
  }
  v9 = *(u32 *)v1;
  v1 += 4;
 } else {
  v16 = v8 >> 27;
  v8 <<= 5;
  arg0->quantizer_scale = v16;
  v2 += 5;
 }
 fn_12_9744(&arg0->motion[0]);
 fn_12_9744(&arg0->motion[1]);
 fn_12_9730(arg0);
 for (;;) {
  if (!(v8 >> 31)) {
   v2 += 1;
   if ((s32)v2 >= 32) {
    v2 -= 32;
    v1 += 4;
   }
   break;
  }
  v2 += 9;
  if ((s32)v2 >= 32) {
   v2 -= 32;
   v8 = v9 << v2;
   v9 = *(u32 *)v1;
   v1 += 4;
  } else {
   v8 <<= 9;
  }
  v0 = (uptr)v1 + (((s32)v2 + 7) >> 3);
  v19 = arg0->header_chunk.len;
  v18 = (uptr)arg0->header_chunk.data;
  v20 = v0 - 8 - v18;
  if ((s32)v19 <= (s32)v20) return;
 }
 arg0->bit_offset = v2 & 7;
 v20 = (uptr)v1 + (((s32)(v2 - arg0->bit_offset) + 7) >> 3);
 v18 = (uptr)arg0->header_chunk.data;
 fn_800589BC(&arg0->header_chunk, (s32)(v20 - 8 - v18), &arg0->header_chunk, &chunk);
 arg1->interface->put_chunk(arg1, 0, &arg0->header_chunk);
 arg1->interface->unget_chunk(arg1, 1, &chunk);
 arg0->func_294(arg0, arg1);
}
/* fzgx:end fn_12_ABDC */

/* fzgx:begin MPV_MoveChunk */
/* --- rel/movie_module/MPV_MoveChunk.c --- */
int MPV_MoveChunk(SJ *stream, int channel, int size) {
    SJCK chunk;
    int source_channel = channel;
    channel = channel == 0;
    stream->interface->get_chunk(stream, source_channel, size, &chunk);
    stream->interface->put_chunk(stream, channel, &chunk);
    return chunk.len;
}
#pragma opt_propagation reset
/* fzgx:end MPV_MoveChunk */

/* fzgx:begin fn_12_AE70 */
static inline int mpvhdec_IsWantedDelim(int delimiter_type, int wanted_mask) {
    return (delimiter_type & wanted_mask) != 0;
}

int fn_12_AE70(MPVHandle *context, SJ *stream) {
    unsigned char * fzgx_live;
    SJCK header;
    SJCK remainder;
    SJCK chunk;
    const u8 *delimiter;
    struct { int value; } delimiter_type;
    int error;
    int picture_state;
    context->unk_12f4 = context->conditions[7];
    for (;;) {
        picture_state = context->conditions[1];
        if (context->unk_12c0 != 0) {
            context->unk_12c0 = 0;
            context->unk_12c4++;
            context->unk_22c++;
            if (picture_state == 0) {
                error = -2;
                goto error_check; /* Keep the verified branch to error_check. */
            }
            context->unk_230++;
        }
        if (picture_state == 0) {
            error = -2;
        } else {
            error = -3;
        }
        for (;;) {
            stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &chunk);
            if (chunk.len < 4) {
                stream->interface->unget_chunk(stream, 1, &chunk);
                delimiter_type.value = 0;
            } else {
                fzgx_live = chunk.data;
                delimiter = fn_12_A0D8(fzgx_live, chunk.len, -1);
                if (delimiter == 0) {
                    fn_800589BC(&chunk, chunk.len - 3, &chunk, &remainder);
                    stream->interface->put_chunk(stream, 0, &chunk);
                    stream->interface->unget_chunk(stream, 1, &remainder);
                    continue;
                }
                delimiter_type.value = (int)fn_12_A2C4(delimiter);
                fzgx_live = chunk.data;
                fn_800589BC(&chunk, delimiter - fzgx_live, &chunk, &remainder);
                stream->interface->put_chunk(stream, 0, &chunk);
                stream->interface->unget_chunk(stream, 1, &remainder);
            }
            if (delimiter_type.value == 0) {
                break;
            }
            if (mpvhdec_IsWantedDelim(delimiter_type.value, -1)) {
                error = 0;
                break;
            }
            if (mpvhdec_MoveChunk(stream, 1, 4) != 4) {
                break;
            }
        }
    error_check:
        if (error != 0) {
            return fn_12_A660(context, error);
        }
        stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &header);
        stream->interface->unget_chunk(stream, 1, &header);
        if (header.len >= 4 && ((int)fn_12_A2C4(header.data) & 1) != 0) {
            fn_12_ABDC(context, stream);
        } else {
            return 0;
        }
    }
}
/* fzgx:end fn_12_AE70 */

/* fzgx:begin MPV_GoNextDelimSj */
/* --- rel/movie_module/MPV_GoNextDelimSj.c --- */
int MPV_GoNextDelimSj(SJ *stream) {
    SJCK chunk;
    SJCK remainder;
    const u8 *delimiter;
    int delimiter_type;
    for (;;) {
        stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &chunk);
        if (chunk.len < 4) {
            stream->interface->unget_chunk(stream, 1, &chunk);
            delimiter_type = 0;
            break;
        }
        delimiter = fn_12_A0D8(chunk.data, chunk.len, -1);
        if (delimiter == 0) {
            fn_800589BC(&chunk, chunk.len - 3, &chunk, &remainder);
            stream->interface->put_chunk(stream, 0, &chunk);
            stream->interface->unget_chunk(stream, 1, &remainder);
            continue;
        }
        delimiter_type = (int)fn_12_A2C4(delimiter);
        fn_800589BC(&chunk, delimiter - chunk.data, &chunk, &remainder);
        stream->interface->put_chunk(stream, 0, &chunk);
        stream->interface->unget_chunk(stream, 1, &remainder);
        break;
    }
    return delimiter_type;
}
/* fzgx:end MPV_GoNextDelimSj */

/* fzgx:begin fn_12_B254 */
/* --- rel/movie_module/fn_12_B254.c --- */
int fn_12_B254(MPVHandle *context, const u8 *data, int length) {
    const u8 *current;
    int offset;
    int result;
    result = 0;
    offset = 0;
    while (offset < length - 4) {
        current = data + offset;
        if (strncmp((const char *)(current += 4), lbl_12_rodata_87C, 7) == 0) {
            if (atoi((const char *)current + 0x10) == 0) {
                context->dc_mode = 0;
            } else {
                context->dc_mode = 3;
            }
        }
        if (strncmp((const char *)current, lbl_12_rodata_884, 7) == 0) {
            context->stc_code[0] = atoi((const char *)current + 0x10);
            context->stc_code[1] = atoi((const char *)current + 0x18);
            context->stc_code[2] = atoi((const char *)current + 0x20);
        }
        if ((int)fn_12_A2C4(current) != 0) {
            break;
        }
        offset++;
    }
    if (context->dc_mode == 0) {
        context->decode_intra_block = MPVABDEC_IntraBlock;
        context->y_dc_size = (u8 *)lbl_12_bss_6918;
        context->chroma_dc_size = (u8 *)lbl_12_bss_6914;
    } else {
        context->decode_intra_block = MPVABDEC_IntraBlockDc11;
        context->y_dc_size = (u8 *)lbl_12_bss_6910;
        context->chroma_dc_size = (u8 *)lbl_12_bss_690C;
    }
    if (context->stc_code[0] == 8) {
        result = -1;
    } else {
        if (context->dc_mode == 0) {
            context->decode_intra_block = MPVABDEC_IntraBlock;
        } else {
            context->decode_intra_block = MPVABDEC_IntraBlockDc11;
        }
        context->decode_nonintra_block = MPVABDEC_NintraBlock;
    }
    return result;
}
/* fzgx:end fn_12_B254 */

/* fzgx:begin fn_12_B3E0 */
/* --- rel/movie_module/fn_12_B3E0.c --- */
#pragma opt_propagation off
#pragma opt_lifetimes off
int fn_12_B3E0(MPVHandle *context, const u8 *data, int length) {
    SJ *user_sj;
    SJCK first;
    SJCK second;
    int delimiter_result;
    int sequence_result;
    int index;
    int delimiter_offset;
    int scan_index;
    int picture_copy_size;
    sequence_result = 0;
    delimiter_result = 0;
    delimiter_offset = length - 3;
    scan_index = 4;
    index = context->header_level;
    while (scan_index < delimiter_offset) {
        if ((int)fn_12_A2C4(data + scan_index) != 0) {
            break;
        }
        scan_index++;
    }
    if (scan_index == length - 3) {
        delimiter_result = -1;
    }
    delimiter_offset = scan_index;
    if (index == 1) {
        sequence_result = fn_12_B254(context, data, scan_index);
    }
    user_sj = context->user_streams[index].stream;
    if (user_sj != 0) {
        user_sj->interface->get_chunk(user_sj, 0, delimiter_offset, &first);
        memcpy(first.data, data, first.len);
        user_sj->interface->put_chunk(user_sj, 1, &first);
        if (first.len < delimiter_offset) {
            user_sj->interface->get_chunk(user_sj, 0, delimiter_offset - first.len, &second);
            memcpy(second.data, data + first.len, second.len);
            user_sj->interface->put_chunk(user_sj, 1, &second);
        }
        if (context->user_streams[index].callback != 0) {
            context->user_streams[index].callback(context->user_streams[index].callback_argument,
                                                  index);
        }
    }
    if (index == 3 && context->picture_user_buffer != 0) {
        picture_copy_size = context->picture_user_capacity;
        if (delimiter_offset < picture_copy_size) {
            picture_copy_size = delimiter_offset;
        }
        context->picture_user_size = picture_copy_size;
        memcpy(context->picture_user_buffer, data, context->picture_user_size);
    }
    if (sequence_result != 0) {
        return sequence_result;
    }
    return delimiter_result;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
/* fzgx:end fn_12_B3E0 */

/* fzgx:begin fn_12_B598 */
#pragma peephole reset

/* --- rel/movie_module/fn_12_B598.c --- */
/* picture-type dispatch tables, indexed [non-intra?][picture type]; the
 * whole cluster is addressed off one section base in retail */
static MPVFunc const fn_12_AE70__fzgx_pool_init_lbl_12_rodata_768[5] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0, fn_12_9D08__fzgx_offset_0, fn_12_975C__fzgx_offset_0, fn_12_8F80__fzgx_offset_0, fn_12_8BD8__fzgx_offset_0
};
static MPVFunc const fn_12_AE70__fzgx_pool_init_fzgx_tbl_77C[2][5] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0, 0, fn_12_11860__fzgx_offset_0, fn_12_11254__fzgx_offset_0, 0, 0, 0, fn_12_7940__fzgx_offset_0,
    fn_12_78C0__fzgx_offset_0, 0
};
static MPVFunc const fn_12_AE70__fzgx_pool_init_lbl_12_rodata_7A4[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    fn_12_11204__fzgx_offset_0, fn_12_7870__fzgx_offset_0
};
static MPVFunc const fn_12_AE70__fzgx_pool_init_lbl_12_rodata_7AC[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    fn_12_11188__fzgx_offset_0, fn_12_77F4__fzgx_offset_0
};
static MPVFunc const fn_12_AE70__fzgx_pool_init_fzgx_tbl_7B4[2][2][5] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0, fn_12_124A0__fzgx_offset_0, fn_12_124A0__fzgx_offset_0, fn_12_124A0__fzgx_offset_0, fn_12_124A0__fzgx_offset_0, 0, fn_12_8A10__fzgx_offset_0, fn_12_8A10__fzgx_offset_0,
    fn_12_89D4__fzgx_offset_0, fn_12_8A10__fzgx_offset_0, 0, fn_12_124A0__fzgx_offset_0, fn_12_124A0__fzgx_offset_0, fn_12_124A0__fzgx_offset_0, fn_12_124A0__fzgx_offset_0, 0,
    fn_12_89D4__fzgx_offset_0, fn_12_89D4__fzgx_offset_0, fn_12_89D4__fzgx_offset_0, fn_12_89D4__fzgx_offset_0
};
static MPVFunc const fn_12_AE70__fzgx_pool_init_fzgx_tbl_804[2][5] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0, 0, fn_12_12270__fzgx_offset_0, fn_12_12270__fzgx_offset_0, 0, 0, 0, fn_12_87FC__fzgx_offset_0,
    fn_12_879C__fzgx_offset_0, 0
};
static MPVFunc const fn_12_AE70__fzgx_pool_init_fzgx_tbl_82C[2][5] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0, 0, 0, fn_12_121BC__fzgx_offset_0, 0, 0, 0, 0,
    fn_12_873C__fzgx_offset_0, 0
};
static MPVFunc const fn_12_AE70__fzgx_pool_init_fzgx_tbl_854[2][5] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0, 0, 0, fn_12_120E4__fzgx_offset_0, 0, 0, 0, 0,
    fn_12_86B8__fzgx_offset_0, 0
};

/* read N bits (N < 32) from the cached big-endian bit window */
#define GET_BITS(n, dst)                                        \
    if (shift >= 32 - (n)) {                                    \
        shift -= 32 - (n);                                      \
        if (shift != 0) {                                       \
            current |= next >> ((n) - shift);                   \
            dst = current >> (32 - (n));                        \
            current = next << shift;                            \
        } else {                                                \
            dst = current >> (32 - (n));                        \
            current = next;                                     \
        }                                                       \
        next = *p++;                                            \
    } else {                                                    \
        dst = current >> (32 - (n));                            \
        current <<= (n);                                        \
        shift += (n);                                           \
    }

#define SKIP_BIT()                                              \
    if (shift == 31) {                                          \
        current = next;                                         \
        next = *p++;                                            \
        shift = 0;                                              \
    } else {                                                    \
        current <<= 1;                                          \
        shift++;                                                \
    }

#pragma opt_propagation off
s32 fn_12_B598(MPVHandle *ctx, SJ *movie) {
    SJCK result;
    u32 word;
    s32 shift;
    u32 next;
    u32 current;
    u32 cur;
    u32 *p;
    u32 value;
    s32 type;
    s32 ne;
    s32 mode;
    uptr base;
    s32 whole;
    u8 *end;

    ctx->header_level = 3;
    movie->interface->get_chunk(movie, 1, 0x7fffffff, &ctx->header_chunk);
    p = (u32 *)((uptr)ctx->header_chunk.data & ~3);
    shift = ((uptr)ctx->header_chunk.data - (uptr)p) * 8;
    word = p[1];
    p += 2;
    if (shift >= 32) { word = *p++; shift -= 32; }
    cur = word;
    if (shift != 0) cur = word << shift;
    next = *p++;
    current = cur;

    GET_BITS(10, ctx->temporal_reference)
    GET_BITS(3, value)
    ctx->picture_coding_type = value;
    GET_BITS(16, ctx->vbv_delay)

    type = ctx->picture_coding_type;
    if (type == 2 || type == 3) {
        ctx->motion[0].full_pel = current >> 31;
        SKIP_BIT()
        GET_BITS(3, value)
        value -= 1;
        ctx->motion[0].r_size = value;
        ctx->motion[0].shift = 27 - value;
        ctx->motion[0].f = 1 << value;
    }
    if (type == 3) {
        ctx->motion[1].full_pel = current >> 31;
        SKIP_BIT()
        GET_BITS(3, value)
        value -= 1;
        ctx->motion[1].r_size = value;
        ctx->motion[1].shift = 27 - value;
        ctx->motion[1].f = 1 << value;
    }

    ne = ctx->conditions[6] != 3;
    mode = ctx->conditions[4];
    ctx->func_294 = fn_12_AE70__fzgx_pool_init_lbl_12_rodata_768[type];
    ctx->func_298 = fn_12_AE70__fzgx_pool_init_fzgx_tbl_77C[ne][type];
    ctx->func_29c = MPVCDEC_IntraBlocks;
    ctx->func_2a0 = fn_12_72F4;
    ctx->func_2a4 = fn_12_AE70__fzgx_pool_init_fzgx_tbl_7B4[mode][ne][type];
    ctx->func_2ac = fn_12_AE70__fzgx_pool_init_fzgx_tbl_82C[ne][type];
    ctx->func_2b0 = fn_12_AE70__fzgx_pool_init_fzgx_tbl_804[ne][type];
    ctx->func_2b4 = fn_12_AE70__fzgx_pool_init_fzgx_tbl_854[ne][type];
    ctx->func_2a8 = ctx->func_2b0;

    /* skip extra information: 1-bit flag followed by an 8-bit byte */
    for (;;) {
        if ((current >> 31) == 0) {
            shift++;
            if (shift >= 32) {
                shift -= 32;
                p++;
            }
            break;
        }
        shift += 9;
        if (shift >= 32) {
            shift -= 32;
            current = next << shift;
            next = *p++;
        } else {
            current <<= 9;
        }
        end = (u8 *)p + ((shift + 7) >> 3);
        if (ctx->header_chunk.len <= (s32)(end - 8 - ctx->header_chunk.data)) {
            return -3;
        }
    }

    ctx->bit_offset = shift & 7;
    base = (uptr)ctx->header_chunk.data;
    whole = shift - ctx->bit_offset;
    p = (u32 *)((u8 *)p + ((whole + 7) >> 3));
    p = (u32 *)((u8 *)p - 8 - (u8 *)base);
    fn_800589BC(&ctx->header_chunk, (sptr)p, &ctx->header_chunk, &result);
    movie->interface->put_chunk(movie, 0, &ctx->header_chunk);
    movie->interface->unget_chunk(movie, 1, &result);
    return 0;
}
#pragma opt_propagation reset
#undef GET_BITS
#undef SKIP_BIT
/* fzgx:end fn_12_B598 */

/* fzgx:begin fn_12_B9E8 */
#pragma opt_lifetimes off
s32 fn_12_B9E8(MPVHandle *arg0, SJ *stream) {
    SJ *sj = stream;
    u32 v5;
    u32 v2;
    struct { u32 value; } v4;
    s32 v3;
    uptr v8;
    u32 v6;
    uptr v1;
    u32 v9;
    uptr v10;
    SJCK loc_8;
    arg0->header_level = 2;
    arg0->gop_count = arg0->gop_count + 1;
    sj->interface->get_chunk(sj, 1, 0x7FFFFFFF, &arg0->header_chunk);
    v1 = (((~0x3) & ((uptr)arg0->header_chunk.data)));
    v2 = *(u32 *)((u8 *)v1 + 4);
    v3 = (s32)(((uptr)arg0->header_chunk.data - v1) << 3);
    v1 = v1 + 8;
    if (v3 >= 32) {
    v2 = *(u32 *)((u8 *)v1 + 0);
    v1 = v1 + 4;
    v3 -= 32;
    }
    if (v3 != 0) {
    v2 = (v2 << v3);
    }
    v4.value = *(u32 *)((u8 *)v1 + 0);
    v1 = v1 + 4;
    if (v3 >= 7) {
    v3 -= 7;
    if (v3 != 0) {
    v5 = (v2 | ((u32)v4.value >> (25 - v3)));
    v6 = ((u32)v5 >> 7);
    v5 = ((u32)v4.value << v3);
    } else {
    v6 = ((u32)v2 >> 7);
    v5 = v4.value;
    }
    v4.value = *(u32 *)((u8 *)v1 + 0);
    v1 = v1 + 4;
    } else {
    v6 = ((u32)v2 >> 7);
    v5 = (v2 << 25);
    v3 += 25;
    }
    arg0->time_pictures = (v6 & 0x3F);
    arg0->time_seconds = ((v6 >> 6) & 0x3F);
    arg0->time_minutes = ((v6 >> 13) & 0x3F);
    arg0->time_hours = ((v6 >> 19) & 0x1F);
    arg0->drop_frame = ((u32)v6 >> 24);
    arg0->closed_gop = ((u32)v5 >> 31);
    if (v3 == 31) {
    v5 = v4.value;
    v3 = 0;
    v1 = v1 + 4;
    } else {
    v6 = (v5 << 1);
    v5 = v6;
    v3++;
    }
    arg0->broken_link = ((u32)v5 >> 31);
    if (v3 == 31) {
    v3 = 0;
    v1 = ((4) + (v1));
    } else {
    v3++;
    }
    arg0->bit_offset = (v3 & 0x7);
    v8 = (uptr)arg0->header_chunk.data;
    v9 = (v3 - arg0->bit_offset);
    v1 = (v1 + ((s32)(v9 + 7) >> 3));
    fn_800589BC(&arg0->header_chunk, ((v1 - 8) - v8), &arg0->header_chunk, &loc_8);
    /* retail reuses the data-pointer temporary for the interface pointer */
    v8 = (uptr)sj->interface;
    v10 = v8;
    ((const SJInterface *)v10)->put_chunk(sj, 0, &arg0->header_chunk);
    sj->interface->unget_chunk(sj, 1, &loc_8);
    return 0;
}
#pragma opt_lifetimes reset
/* fzgx:end fn_12_B9E8 */

/* fzgx:begin fn_12_BBC0 */
/* --- rel/movie_module/fn_12_BBC0.c --- */
#pragma use_lmw_stmw on



/* read n bits (n < 32) from the cached big-endian bit window */
#define GET_BITS(n, dst)                                        \
    if (shift >= 32 - (n)) {                                    \
        shift -= 32 - (n);                                      \
        if (shift != 0) {                                       \
            current |= next >> ((n) - shift);                   \
            dst = current >> (32 - (n));                        \
            current = next << shift;                            \
        } else {                                                \
            dst = current >> (32 - (n));                        \
            current = next;                                     \
        }                                                       \
        next = *p++;                                            \
    } else {                                                    \
        dst = current >> (32 - (n));                            \
        current <<= (n);                                        \
        shift += (n);                                           \
    }
/* read one bit */
#define GET_BIT(dst)                                            \
    dst = current >> 31;                                        \
    if (shift == 31) {                                          \
        current = next;                                         \
        next = *p++;                                            \
        shift = 0;                                              \
    } else {                                                    \
        current <<= 1;                                          \
        shift++;                                                \
    }
#define SKIP_BITS(n)                                            \
    shift += (n);                                               \
    if (shift >= 32) {                                          \
        shift -= 32;                                            \
        current = next << shift;                                \
        next = *p++;                                            \
    } else {                                                    \
        current <<= (n);                                        \
    }

/* as in fn_12_B598, the end-of-header byte count needs the explicit temporaries kept */
#pragma opt_propagation off
int fn_12_BBC0(MPVHandle *context, SJ *stream) {
    SJCK remainder;
    s32 width;
    s32 i;
    s32 j;
    u8 *data;
    s32 whole;
    u32 flag;
    u32 next;
    s32 shift;
    u32 current;
    u32 *p;
    u32 value;
    u32 word;
#ifdef __MWERKS__
#define MB_CURSOR current
#define MB_END word
#else
    /* current is a 32-bit bit window; the table cursor needs its own pointer-wide variables */
    uptr mb_cursor;
    uptr mb_end;
#define MB_CURSOR mb_cursor
#define MB_END mb_end
#endif

    context->header_level = 1;
    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->header_chunk);
    p = (u32 *)((uptr)context->header_chunk.data & ~3);
    shift = ((uptr)context->header_chunk.data - (uptr)p) * 8;
    word = p[1];
    p += 2;
    if (shift >= 32) {
        word = *p++;
        shift -= 32;
    }
    if (shift != 0) {
        word <<= shift;
    }
    next = *p++;
    current = word;

    GET_BITS(12, context->width)
    GET_BITS(12, context->height)
    GET_BITS(4, context->aspect_ratio)
    GET_BITS(4, value)
    context->frame_rate_code = value;
    GET_BITS(18, context->bit_rate)
    SKIP_BITS(1)
    GET_BITS(10, context->vbv_buffer_size)
    GET_BIT(context->constrained)
    GET_BIT(flag)
    if (flag != 0) {
        for (i = 0; i < 64; i++) {
            GET_BITS(8, value)
            context->intra_quantizer_matrix[lbl_12_bss_4E00[i]] = value;
        }
    } else {
        fn_12_33364((u32 *)context->intra_quantizer_matrix, lbl_12_bss_4DC0, 16);
    }
    GET_BIT(flag)
    if (flag != 0) {
        for (j = 0; j < 64; j++) {
            GET_BITS(8, value)
            context->non_intra_quantizer_matrix[lbl_12_bss_4E00[j]] = value;
        }
    } else {
        fn_12_33428((u32 *)context->non_intra_quantizer_matrix, 0x10101010, 16);
    }

    context->mb_width = (context->width + 15) >> 4;
    context->mb_height = (context->height + 15) >> 4;
    context->mb_count = context->mb_height * context->mb_width - 1;
    /* the bit-window words are dead here and are reused below: next as the table index, current/word as the
     * cursor and end of the 0x654 two-byte entries at 0x1344, j/i as the two counters (retail's register
     * assignment follows that reuse) */
    width = context->mb_width;
    next = context->conditions[6] != 3;
    if (width * context->mb_height < 0x654) {
        MB_CURSOR = (uptr)context->mb_position[0];
        MB_END = MB_CURSOR + 0xca8;
        j = 0;
        i = 0;
        while (MB_CURSOR < MB_END) {
            if (i >= width) {
                i = 0;
                j++;
            }
            ((u8 *)MB_CURSOR)[0] = j;
            ((u8 *)MB_CURSOR)[1] = i;
            MB_CURSOR += 2;
            i++;
        }
        context->func_290 = lbl_12_rodata_7A4[next];
    } else {
        context->func_290 = lbl_12_rodata_7AC[next];
    }

    context->bit_offset = shift & 7;
    data = context->header_chunk.data;
    whole = shift - context->bit_offset;
    p = (u32 *)((uptr)p + ((whole + 7) >> 3));
    fn_800589BC(&context->header_chunk, ((uptr)p - 8) - (uptr)data, &context->header_chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1, &remainder);
    return 0;
}
#undef MB_CURSOR
#undef MB_END
#undef GET_BITS
#undef GET_BIT
#undef SKIP_BITS
/* fzgx:end fn_12_BBC0 */

/* fzgx:begin fn_12_C218 */
#pragma opt_propagation reset

/* --- rel/movie_module/fn_12_C218.c --- */
s32 fn_12_C218(void *arg0, SJCK *args, s32 *result) {
    s32 status;
    s32 elapsed;
    SJ *movie;

    movie = fn_80057B9C(args->data, args->len);
    if (movie == 0) {
        return -1;
    }
    status = fn_12_C2C8(arg0, movie);
    elapsed = movie->interface->get_num_data(movie, 1);
    *result = args->len - elapsed;
    movie->interface->destroy(movie);
    return status;
}
#pragma use_lmw_stmw reset
/* fzgx:end fn_12_C218 */

/* fzgx:begin fn_12_C2C8 */
/* --- rel/movie_module/fn_12_C2C8.c --- */
static inline int mpvhdec_ReadDelimSj(SJ *stream) {
    SJCK chunk;
    SJCK remainder;
    const u8 *delimiter;
    int delimiter_type;
    for (;;) {
        stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &chunk);
        if (chunk.len < 4) {
            stream->interface->unget_chunk(stream, 1, &chunk);
            return 0;
        }
        delimiter = fn_12_A0D8(chunk.data, chunk.len, -1);
        if (delimiter != 0) {
            break;
        }
        fn_800589BC(&chunk, chunk.len - 3, &chunk, &remainder);
        stream->interface->put_chunk(stream, 0, &chunk);
        stream->interface->unget_chunk(stream, 1, &remainder);
    }
    delimiter_type = fn_12_A2C4(delimiter);
    fn_800589BC(&chunk, delimiter - chunk.data, &chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &chunk);
    stream->interface->unget_chunk(stream, 1, &remainder);
    return delimiter_type;
}

static inline int mpvhdec_DetectDecoderMode(MPVHandle *context, const u8 *data, int length) {
    const u8 *delimiter;
    int delimiter_type;
    if (context->decoder_mode != 0) {
        return context->decoder_mode;
    }
    delimiter = fn_12_A0D8((u8 *)data, length, 0x40);
    if (delimiter == 0) {
        return context->decoder_mode;
    }
    delimiter += 4;
    delimiter = fn_12_A0D8((u8 *)delimiter, length - (delimiter - data), -1);
    if (delimiter == 0) {
        return context->decoder_mode;
    }
    delimiter_type = fn_12_A2C4(delimiter);
    if (delimiter_type & 0x10) {
        context->decoder_mode = 2;
    } else if (delimiter_type != 0) {
        context->decoder_mode = 1;
    }
    return context->decoder_mode;
}

static inline int mpvhdec_SeekPictureData(MPVHandle *context, SJ *stream, int wanted_mask) {
    int condition;
    int error;
    int delimiter_type;
    condition = context->conditions[1];
    if (context->unk_12c0 != 0) {
        context->unk_12c0 = 0;
        context->unk_12c4++;
        context->unk_22c++;
        if (condition == 0) {
            return -2;
        }
        context->unk_230++;
    }
    if (condition == 0) {
        error = -2;
    } else {
        error = -3;
    }
    for (;;) {
        delimiter_type = mpvhdec_ReadDelimSj(stream);
        if (delimiter_type == 0) {
            break;
        }
        if ((delimiter_type & wanted_mask) != 0) {
            error = 0;
            break;
        }
        if (mpvhdec_MoveChunk(stream, 1, 4) != 4) {
            break;
        }
    }
    return error;
}

/* MPV_GoNextDelimSj, inlined */
static inline int mpvhdec_GoNextDelimSj(SJ *stream) {
    SJCK chunk;
    SJCK remainder;
    const u8 *delimiter;
    int delimiter_type;
    for (;;) {
        stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &chunk);
        if (chunk.len < 4) {
            stream->interface->unget_chunk(stream, 1, &chunk);
            delimiter_type = 0;
            break;
        }
        delimiter = fn_12_A0D8(chunk.data, chunk.len, -1);
        if (delimiter == 0) {
            fn_800589BC(&chunk, chunk.len - 3, &chunk, &remainder);
            stream->interface->put_chunk(stream, 0, &chunk);
            stream->interface->unget_chunk(stream, 1, &remainder);
            continue;
        }
        delimiter_type = fn_12_A2C4(delimiter);
        fn_800589BC(&chunk, delimiter - chunk.data, &chunk, &remainder);
        stream->interface->put_chunk(stream, 0, &chunk);
        stream->interface->unget_chunk(stream, 1, &remainder);
        break;
    }
    return delimiter_type;
}

static inline void mpvhdec_ConsumeDelim(MPVHandle *context, SJ *stream) {
    SJCK remainder;
    s32 bits;
    u32 *p;
    u32 initial;
    s32 cnt;
    u8 *cursor;
    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->header_chunk);
    p = (u32 *)((uptr)context->header_chunk.data & ~3);
    initial = p[1];
    bits = ((uptr)context->header_chunk.data - (uptr)p) * 8;
    p += 2;
    if (bits >= 32) {
        bits -= 32;
        initial = *p++;
    }
    if (bits) {
        initial <<= bits;
    }
    context->bit_offset = bits & 7;
    cnt = (bits - context->bit_offset + 7) >> 3;
    cursor = (u8 *)(p - 1) + cnt;
    fn_800589BC(&context->header_chunk, cursor - context->header_chunk.data, &context->header_chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1, &remainder);
    mpvhdec_GoNextDelimSj(stream);
}

static inline void mpvhdec_ConsumeUserData(MPVHandle *context, SJ *stream) {
    SJCK remainder;
    s32 bits;
    u32 *p;
    u32 initial;
    s32 cnt;
    u8 *cursor;
    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->header_chunk);
    p = (u32 *)((uptr)context->header_chunk.data & ~3);
    initial = p[1];
    bits = ((uptr)context->header_chunk.data - (uptr)p) * 8;
    p += 2;
    if (bits >= 32) {
        bits -= 32;
        initial = *p++;
    }
    if (bits) {
        initial <<= bits;
    }
    fn_12_B3E0(context, context->header_chunk.data, context->header_chunk.len);
    context->bit_offset = bits & 7;
    cnt = (bits - context->bit_offset + 7) >> 3;
    cursor = (u8 *)(p - 1) + cnt;
    fn_800589BC(&context->header_chunk, cursor - context->header_chunk.data, &context->header_chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1, &remainder);
    mpvhdec_GoNextDelimSj(stream);
}

int fn_12_C2C8(void *handle, SJ *stream) {
    MPVHandle *context = handle;
    SJCK initial_chunk;
    SJCK chunk;
    const u8 *chunk_data;
    int chunk_len;
    int delimiter_type;
    int error;
    if (fn_12_CAB4(context) != 0) {
        return fn_12_A660(0, 0xFF03020C);
    }
    context->picture_user_size = 0;
    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &initial_chunk);
    stream->interface->unget_chunk(stream, 1, &initial_chunk);
    chunk_data = initial_chunk.data;
    chunk_len = initial_chunk.len;
    if (mpvhdec_DetectDecoderMode(context, chunk_data, chunk_len) == 2) {
        return fn_12_20170(context, stream);
    }
    for (;;) {
        error = mpvhdec_SeekPictureData(context, stream, -1);
        if (error != 0) {
            return fn_12_A660(context, error);
        }
        stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &chunk);
        stream->interface->unget_chunk(stream, 1, &chunk);
        delimiter_type = chunk.len < 4 ? 0 : fn_12_A2C4(chunk.data);
        if (delimiter_type == 0 || (delimiter_type & 3) != 0) {
            break;
        }
        switch (delimiter_type) {
        case 0x40:
            fn_12_BBC0(context, stream);
            break;
        case 8:
            fn_12_B9E8(context, stream);
            break;
        case 4:
            fn_12_B598(context, stream);
            break;
        case 0x10:
            mpvhdec_ConsumeDelim(context, stream);
            break;
        case 0x20:
            mpvhdec_ConsumeUserData(context, stream);
            break;
        }
    }
    return error;
}
/* fzgx:end fn_12_C2C8 */

/* fzgx:begin fn_12_CA60 */
/* --- rel/movie_module/fn_12_CA60.c --- */
void fn_12_CA60(MPVHandle *self, void **buffer, s32 *size) {
    if (buffer != 0) {
        *buffer = self->picture_user_buffer;
    }
    if (size != 0) {
        *size = self->picture_user_size;
    }
}
/* fzgx:end fn_12_CA60 */

/* fzgx:begin fn_12_CA84 */
/* --- rel/movie_module/fn_12_CA84.c --- */
void fn_12_CA84(MPVHandle *self, void *buffer, s32 capacity) {
    self->picture_user_buffer = buffer;
    self->picture_user_capacity = capacity;
    self->picture_user_size = 0;
}
/* fzgx:end fn_12_CA84 */

/* fzgx:begin fn_12_CA98 */
/* --- rel/movie_module/fn_12_CA98.c --- */
void fn_12_CA98(MPVHandle *self, s32 index, SJ *stream, void (*callback)(void *argument, int index),
                void *callback_argument) {
    MPVUserStream *entry = &self->user_streams[index];
    entry->stream = stream;
    entry->callback = callback;
    entry->callback_argument = callback_argument;
}
/* fzgx:end fn_12_CA98 */

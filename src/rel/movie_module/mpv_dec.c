#include "types.h"
#include "fzgx_endian.h"
#include "sofdec/sj.h"
#include "sofdec/mpv_context.h"

typedef void (*fn1_t)(void *);

typedef void (*fn0_t)(u32);

typedef struct fn_12_8F80_SJCK {
    union {
        unsigned char padding_extent[2 * sizeof(unsigned char *)];
        struct {
            unsigned char *data;
        } view_data;
        struct {
            unsigned char padding_len[sizeof(unsigned char *)];
            int len;
        } view_len;
    } fields;
} fn_12_8F80_SJCK;

typedef struct fn_12_8F80_SJInterface fn_12_8F80_SJInterface;

typedef struct fn_12_8F80_SJ fn_12_8F80_SJ;

struct fn_12_8F80_SJInterface {
    union {
        unsigned char padding_extent[12 * sizeof(void *)];
        struct {
            unsigned char padding_get_chunk[6 * sizeof(void *)];
            void (*get_chunk)(fn_12_8F80_SJ *sj, int channel, int max_size, fn_12_8F80_SJCK *chunk);
        } view_get_chunk;
        struct {
            unsigned char padding_unget_chunk[7 * sizeof(void *)];
            void (*unget_chunk)(fn_12_8F80_SJ *sj, int channel, fn_12_8F80_SJCK *chunk);
        } view_unget_chunk;
        struct {
            unsigned char padding_put_chunk[8 * sizeof(void *)];
            void (*put_chunk)(fn_12_8F80_SJ *sj, int channel, fn_12_8F80_SJCK *chunk);
        } view_put_chunk;
    } fields;
};

struct fn_12_8F80_SJ {
    union {
        unsigned char padding_extent[4];
        struct {
            const fn_12_8F80_SJInterface *interface;
        } view_interface;
    } fields;
};

#ifndef FZGX_TYPEDEF_Sig_fn_800589BC_Arg2
#define FZGX_TYPEDEF_Sig_fn_800589BC_Arg2
struct Sig_fn_800589BC_fn_800589BC_Arg2 { u8 lab_pad[8]; u32 unk_0, unk_4; };
#endif

#ifndef FZGX_TYPEDEF_Sig_fn_800589BC_Arg3
#define FZGX_TYPEDEF_Sig_fn_800589BC_Arg3
struct Sig_fn_800589BC_fn_800589BC_Arg3 { unsigned char *unk_0; int unk_4; }; /* an SJCK */
#endif

#ifndef FZGX_TYPEDEF_MovieBits
#define FZGX_TYPEDEF_MovieBits
typedef struct MovieBits {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    u32 *field_c;
} MovieBits;

typedef struct MovieCode {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_c;
} MovieCode;
#endif

extern void fn_800589BC(const SJCK *, s32, SJCK *, SJCK *);
extern s16 *lbl_12_bss_6934;
extern s16 *lbl_12_bss_6930;
extern s16 *lbl_12_bss_6928;
extern s16 *lbl_12_bss_691C;
extern int MPV_GoNextDelimSj(SJ *stream);
extern s32 fn_12_9594(MovieBits *state, MovieCode *code, s32 *out, s32 *base);
extern s16 *lbl_12_bss_6944;
extern s16 *lbl_12_bss_6940;
extern s16 *lbl_12_bss_6924;
extern s16 *lbl_12_bss_6920;

/* fzgx:begin fn_12_8BD8 */
typedef void (*fn1_t)(void *);
typedef void (*fn0_t)(u32);

#pragma opt_propagation off
void fn_12_8BD8(MPVContext_u1 *arg0, SJ *arg1) {
    SJCK localA;
    SJCK localB;
    s32 sh8;
    u32 w0;
    u32 w1;
    s32 sh;
    u32 *ptr;
    u32 v_2;
    u32 v;
    u32 code;
    u32 t;
    s32 len;
    u8 run_code;
    s32 old;
    sptr n;
    uptr lab_t1;

    arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->header_chunk);

    ptr = (u32 *)((uptr)arg0->header_chunk.data & ~3);
    sh = (s32)((arg0->header_chunk.data - (u8 *)ptr) * 8);
    w0 = FZGX_BE32_LOAD(ptr) << sh;
    w1 = FZGX_BE32_LOAD(ptr + 1);
    ptr += 2;
    sh += arg0->field_12d0;
    if (sh >= 32) {
        sh -= 32;
        w0 = w1 << sh;
        w1 = FZGX_BE32_LOAD(ptr);
        ptr++;
    } else {
        w0 <<= arg0->field_12d0;
    }

    for (;;) {
        v = w0 >> 9;
        if (sh > 9) {
            v |= w1 >> (41 - sh);
        }
        if (v == 0) {
            break;
        }
        old = arg0->macroblock_index;
        /* Stuffing and escape codes retry without testing the start delimiter. */
        for (;;) {
            code = w0 >> 20;
            if (sh > 20) {
                code |= w1 >> (52 - sh);
            }
            if ((code >> 8) == 0) {
                t = lbl_12_bss_6944[code];
            } else {
                t = lbl_12_bss_6940[code >> 6];
            }
            v_2 = t & 0xF;
            sh += v_2;
            if (sh >= 32) {
                sh -= 32;
                w0 = w1 << sh;
                w1 = FZGX_BE32_LOAD(ptr);
                ptr++;
            } else {
                w0 <<= v_2;
            }
            run_code = (t >> 2) & 0xFF;
            len = run_code >> 2;
            if (len == 0x22) {
                continue;
            }
            if (len == 0x23) {
                arg0->macroblock_index += 0x21;
                continue;
            }
            break;
        }
        if (len == 0x24) {
            v_2 = -2;
        } else {
            arg0->macroblock_index += len;
            arg0->field_310 = t >> 10;
            if (arg0->macroblock_index > arg0->last_macroblock_index) {
                v_2 = -2;
            } else {
                v_2 = arg0->macroblock_index - old;
            }
        }
        v_2 = v_2 + 0x10000;
        if ((u32)v_2 == 0xFFFE) {
            break;
        }
        arg0->bit_reader.bits = w0;
        arg0->bit_reader.next_bits = w1;
        arg0->bit_reader.bit_offset = sh;
        arg0->bit_reader.words = ptr;
        arg0->decode_intra_blocks(arg0);
        arg0->motion_intra(arg0);
        if (--arg0->field_12f4 <= 0) {
            arg0->field_12f4 = arg0->condition_state.decoder.field_1AC;
            arg0->condition_state.decoder.callback(arg0->condition_state.decoder.callback_argument);
        }
        w0 = arg0->bit_reader.bits;
        w1 = arg0->bit_reader.next_bits;
        sh = arg0->bit_reader.bit_offset;
        ptr = (u32 *)arg0->bit_reader.words;
        /* This variant reads one continuation bit after each decoded block. */
        v_2 = w0 >> 31;
        if (sh == 31) {
            w0 = w1;
            w1 = FZGX_BE32_LOAD(ptr++);
            sh = 0;
        } else {
            w0 <<= 1;
            sh++;
        }
        if (v_2 != 1) {
            break;
        }
        sh8 = sh & 7;
        n = (uptr)ptr;
        n += ((sh - sh8 + 7) >> 3);
        n -= 8;
        n -= (uptr)arg0->header_chunk.data;
        /* Split off the consumed prefix when fewer than 2 KiB remain. */
        if (arg0->header_chunk.len - n > 0x800) {
            continue;
        }
        fn_800589BC(&arg0->header_chunk, n, &arg0->header_chunk, &localA);
        arg1->interface->put_chunk(arg1, 0, &arg0->header_chunk);
        arg1->interface->unget_chunk(arg1, 1, &localA);
        arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->header_chunk);
        ptr = (u32 *)((uptr)arg0->header_chunk.data & ~3);
        sh = (s32)((arg0->header_chunk.data - (u8 *)ptr) * 8);
        w0 = FZGX_BE32_LOAD(ptr) << sh;
        w1 = FZGX_BE32_LOAD(ptr + 1);
        ptr += 2;
        sh += sh8;
        if (sh >= 32) {
            sh -= 32;
            w0 = w1 << sh;
            w1 = FZGX_BE32_LOAD(ptr);
            ptr++;
        } else {
            w0 <<= sh8;
        }
    }

    arg0->field_12d0 = sh & 7;
    ptr = (u32 *)((u8 *)ptr + ((sh - arg0->field_12d0 + 7) >> 3));
    ptr = (u32 *)((u8 *)ptr - 8);
    lab_t1 = (uptr)arg0->header_chunk.data;
    fn_800589BC(&arg0->header_chunk, (s32)((u8 *)ptr - (u8 *)lab_t1), &arg0->header_chunk, &localB);
    arg1->interface->put_chunk(arg1, 0, &arg0->header_chunk);
    arg1->interface->unget_chunk(arg1, 1, &localB);
    MPV_GoNextDelimSj( (SJ *)((fn_12_8F80_SJ *)(SJ *)(arg1)));
}
#pragma opt_propagation reset
/* fzgx:end fn_12_8BD8 */

/* fzgx:begin fn_12_8F80 */


static inline void mpvdec_InitMacroblockReader(const u8 *data, int extra_offset, const u32 **words, u32 *bits, u32 *next_bits, int *bit_offset) { *words = (const u32 *)((uptr)data & ~3UL);
    *bit_offset = (int)(data - (const u8 *)*words) * 8;
    *bits = FZGX_BE32_LOAD(*words);
    *next_bits = FZGX_BE32_LOAD(*words + 1);
    *bits <<= *bit_offset;
    *words += 2;
    *bit_offset += extra_offset;
    if (*bit_offset >= 32) {
        *bit_offset -= 32;
        *bits = *next_bits << *bit_offset;
        *next_bits = FZGX_BE32_LOAD((*words)++);
    } else {
        *bits <<= extra_offset;
    }
}

#pragma opt_common_subs off
void fn_12_8F80(MPVContext_u1 *context, SJ *stream) {
    SJCK refill_remainder;
    SJCK final_remainder;
    int bit_offset;
    u32 bits;
    u32 next_bits;
    const u32 *words;
    u32 peek;
    u32 delta;
    u32 quantizer;
    int residual_offset;
    int consumed;
    int first_macroblock = 1;
    stream->interface->get_chunk(
        stream, 1, 0x7FFFFFFF, &context->header_chunk);
    mpvdec_InitMacroblockReader(
        context->header_chunk.data,
        context->field_12d0, &words, &bits, &next_bits, &bit_offset);
    for (;;) {
        int old_index;
        s16 descriptor;
        peek = bits;
        peek = peek >> 9;
        if (bit_offset > 9) {
            peek |= next_bits >> (41 - bit_offset);
        }
        if (((0) == (peek))) {
            break;
        }
        old_index = context->macroblock_index;
        for (;;) {
            int descriptor;
            u8 code_length;
            u8 encoded_increment;
            int increment;
            peek = bits >> 21;
            if (bit_offset > 21) {
                peek |= next_bits >> (53 - bit_offset);
            }
            if ((peek >> 7) == 0) {
                descriptor = lbl_12_bss_6934[peek];
            } else {
                descriptor = lbl_12_bss_6930[peek >> 6];
            }
            code_length = descriptor & 0xF;
            bit_offset += code_length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = FZGX_BE32_LOAD(words++);
            } else {
                bits <<= code_length;
            }
            encoded_increment = (u32)descriptor >> 2;
            increment = encoded_increment >> 2;
            if (increment == 34) {
                continue;
            }
            if (increment == 35) {
                context->macroblock_index += 33;
                continue;
            }
            if (increment == 36) {
                delta = (u32)-2;
            } else {
                context->macroblock_index += increment;
                context->field_310 = (u32)descriptor >> 10;
                if (context->macroblock_index >
                    context->last_macroblock_index) {
                    delta = (u32)-2;
                } else {
                    delta = context->macroblock_index - old_index;
                }
            }
            break;
        }
        if (delta == (u32)-2) {
            break;
        }
        if (!first_macroblock && delta > 1) {
            context->skip_macroblocks(context, delta);
            context->dc_predictor_y = 0x400;
            context->dc_predictor_cr = 0x400;
            context->dc_predictor_cb = 0x400;
        }
        if ((context->field_310 & 0x20) == 0) {
            int descriptor;
            peek = bits >> 26;
            if (bit_offset > 26) {
                peek |= next_bits >> (58 - bit_offset);
            }
            descriptor = lbl_12_bss_6928[peek];
            context->field_310 = (u32)descriptor >> 8;
            bit_offset += ((0xff) & (descriptor));
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = FZGX_BE32_LOAD(words++);
            } else {
                bits <<= descriptor & 0xff;
            }
        }
        if ((context->field_310 & 0x10) != 0) {
            if (bit_offset >= 27) {
                bit_offset -= 27;
                if (bit_offset != 0) {
                    bits |= next_bits >> (5 - bit_offset);
                    quantizer = bits >> 27;
                    bits = next_bits << bit_offset;
                } else {
                    quantizer = bits >> 27;
                    bits = next_bits;
                }
                next_bits = FZGX_BE32_LOAD(words++);
            } else {
                quantizer = bits >> 27;
                bits <<= 5;
                bit_offset += 5;
            }
            context->quantizer_scale = quantizer;
        }
        if ((context->field_310 & 8) != 0) {
            int horizontal_result;
            int vertical_result;
            context->bit_reader.bits = bits;
            context->bit_reader.next_bits = next_bits;
            context->bit_reader.bit_offset =
                bit_offset;
            context->bit_reader.words = words;
            horizontal_result =
                fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->forward_motion),
                           &context->forward_motion.horizontal,
                           &context->forward_motion.previous_horizontal);
            vertical_result = fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->forward_motion),
                &context->forward_motion.vertical,
                &context->forward_motion.previous_vertical);
            bits = context->bit_reader.bits;
            next_bits = context->bit_reader.next_bits;
            bit_offset =
                context->bit_reader.bit_offset;
            words = context->bit_reader.words;
            if ((horizontal_result | vertical_result) != 0) {
                break;
            }
        }
        if ((context->field_310 & 4) != 0) {
            int horizontal_result;
            int vertical_result;
            context->bit_reader.bits = bits;
            context->bit_reader.next_bits = next_bits;
            context->bit_reader.bit_offset =
                bit_offset;
            context->bit_reader.words = words;
            horizontal_result =
                fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->backward_motion),
                           &context->backward_motion.horizontal,
                           &context->backward_motion.previous_horizontal);
            vertical_result = fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->backward_motion),
                &context->backward_motion.vertical,
                &context->backward_motion.previous_vertical);
            bits = context->bit_reader.bits;
            next_bits = context->bit_reader.next_bits;
            bit_offset =
                context->bit_reader.bit_offset;
            words = context->bit_reader.words;
            if ((horizontal_result | vertical_result) != 0) {
                break;
            }
        }
        if ((context->field_310 & 2) != 0) {
            s16 descriptor;
            u8 code_length;
            peek = bits >> 23;
            if (bit_offset > 23) {
                peek |= next_bits >> (55 - bit_offset);
            }
            descriptor = lbl_12_bss_691C[peek];
            context->cbp_mask = ((u32)(u16)descriptor << 16) & 0xFFF00000;
            bit_offset += ((0xff) & (descriptor));
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = FZGX_BE32_LOAD(words++);
            } else {
                bits <<= ((0xff) & (descriptor));
            }
        } else {
            context->cbp_mask = 0;
        }
        context->bit_reader.bits = bits;
        context->bit_reader.next_bits = next_bits;
        context->bit_reader.bit_offset = bit_offset;
        context->bit_reader.words = words;
        if ((context->field_310 & 1) != 0) {
            context->decode_intra_blocks(context);
            context->motion_intra(context);
            context->forward_motion.previous_horizontal = 0;
            context->forward_motion.previous_vertical = 0;
            context->forward_motion.horizontal =
                0;
            context->forward_motion.vertical = 0;
            context->backward_motion.previous_horizontal = 0;
            context->backward_motion.previous_vertical = 0;
            context->backward_motion.horizontal =
                0;
            context->backward_motion.vertical = 0;
        } else {
            void (**motion_modes)(MPVContext_u1 *) =
                &context->motion_skipped;
            context->motion_skipped =
                motion_modes[(context->field_310 & 0xC) >> 2];
            if (context->cbp_mask != 0) {
                context->decode_nonintra_blocks(context);
            }
            context->motion_skipped(context);
            context->dc_predictor_y = 0x400;
            context->dc_predictor_cr = 0x400;
            context->dc_predictor_cb = 0x400;
        }
        if (--context->field_12f4 <= 0) {
            context->field_12f4 =
                context->condition_state.decoder
                    .field_1AC;
            context->condition_state.decoder.callback(
                    context->condition_state.decoder
                        .callback_argument);
        }
        bits = context->bit_reader.bits;
        next_bits = context->bit_reader.next_bits;
        bit_offset = context->bit_reader.bit_offset;
        words = context->bit_reader.words;
        residual_offset = ((7) & (bit_offset));
        consumed = (s32)(((const u8 *)(words - 2) + ((bit_offset - residual_offset + 7) >> 3)) -
                   (const u8 *)context->header_chunk.data);
        if (context->header_chunk.len - consumed <=
            0x800) {
            fn_800589BC( (const SJCK *)(const SJCK *)(&context->header_chunk), consumed, (SJCK *)(SJCK *)(&context->header_chunk), (SJCK *)(SJCK *)(&refill_remainder));
            stream->interface->put_chunk(
                stream, 0, &context->header_chunk);
            stream->interface->unget_chunk(
                stream, 1, &refill_remainder);
            stream->interface->get_chunk(
                stream, 1, 0x7FFFFFFF, &context->header_chunk);
            mpvdec_InitMacroblockReader(
                context->header_chunk.data,
                residual_offset, &words, &bits, &next_bits, &bit_offset);
        }
        first_macroblock = 0;
    }
    context->field_12d0 = ((7) & (bit_offset));
    consumed = (s32)(((const u8 *)(words - 2) +
                ((bit_offset - context->field_12d0 + 7) >> 3)) -
               (const u8 *)context->header_chunk.data);
    fn_800589BC( (const SJCK *)(const SJCK *)(&context->header_chunk), consumed, (SJCK *)(SJCK *)(&context->header_chunk), (SJCK *)(SJCK *)(&final_remainder));
    stream->interface->put_chunk(
        stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1,
                                                                                 &final_remainder);
    MPV_GoNextDelimSj( (SJ *)(SJ *)(stream));
}
#pragma opt_common_subs reset
/* fzgx:end fn_12_8F80 */

/* fzgx:begin fn_12_9594 */
/* --- rel/movie_module/fn_12_9594.c --- */



#pragma opt_lifetimes off
s32 fn_12_9594(MovieBits *state, MovieCode *code, s32 *out, s32 *base) {
    u32 bits;
    s32 count;
    u32 word;
    u32 *ptr;
    s32 ret;
    s32 value;
    s32 index;
    s32 shift;
    s32 nb;
    ret = 0;
    bits = state->field_0;
    count = state->field_8;
    word = state->field_4;
    ptr = (state->field_c);
    nb = code->field_4;
{
    s32 sg;
    sg = code->field_8;
    index = bits >> 21;
    if (count > 21)
        index |= word >> (53 - count);

    if (((u32)index >> 7) == 0)
        value = *(s16 *)((u8 *)lbl_12_bss_6924 + ((u32)index << 1));
    else
        value = *(s16 *)((u8 *)lbl_12_bss_6920 + (((u32)index >> 6) << 1));

{
    s32 token;
    token = (s8)value;
    index = token;
    if (token == 0x7f) {
        ret = -1;
    } else {
        shift = (u16)value >> 8;
        count += shift;
        if (count >= 0x20) {
            count -= 0x20;
            bits = word << count;
            word = FZGX_BE32_LOAD(ptr++);
        } else {
            bits <<= shift;
        }
        if (index == 0) {
            *out = *base;
        } else {
            if (nb != 0) {
                if (count >= 0x20 - nb) {
                    count -= 0x20 - nb;
                    if (count != 0) {
                        bits |= word >> (nb - count);
                        value = bits >> (0x20 - nb);
                        bits = word << count;
                    } else {
                        value = bits >> (0x20 - nb);
                        bits = word;
                    }
                    shift = FZGX_BE32_LOAD(ptr++);
                    word = shift;
                } else {
                    value = bits >> (0x20 - nb);
                    count += nb;
                    bits <<= nb;
                }
                token = code->field_c - 1 - value;
                index <<= nb;
                if (index > 0)
                    index -= token;
                else
                    index += token;
            }
            index += *base;
            *out = (index << sg) >> sg;
            *base = *out;
        }
        if (code->field_0 != 0)
            *out <<= 1;
    }
}
    }
    state->field_0 = bits;
    state->field_4 = word;
    state->field_8 = count;
    state->field_c = ptr;
    return ret;
}
/* fzgx:end fn_12_9594 */

/* fzgx:begin fn_12_9730 */
#pragma opt_lifetimes reset

/* --- rel/movie_module/fn_12_9730.c --- */
/* --- rel/movie_module/fn_12_9730.c --- */
#include "sofdec/mpv_context.h"

void fn_12_9730(MPVContext_u1 *module) {
    module->dc_predictor_y = 0x400;
    module->dc_predictor_cr = 0x400;
    module->dc_predictor_cb = 0x400;
}
/* fzgx:end fn_12_9730 */

/* fzgx:begin fn_12_9744 */
/* --- rel/movie_module/fn_12_9744.c --- */
#include "sofdec/mpv_context.h"

void fn_12_9744(MPVMotionInfo *movie) {
    movie->previous_horizontal = 0;
    movie->previous_vertical = 0;
    movie->horizontal = 0;
    movie->vertical = 0;
}
/* fzgx:end fn_12_9744 */

/* fzgx:begin fn_12_975C noprologue */
#include "types.h"
#include "sofdec/sj.h"
#include "sofdec/mpv_context.h"
#ifndef FZGX_TYPEDEF_MovieBits
#define FZGX_TYPEDEF_MovieBits
typedef struct MovieBits {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    u32 *field_c;
} MovieBits;

typedef struct MovieCode {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_c;
} MovieCode;
#endif
#ifndef FZGX_TYPEDEF_Sig_fn_800589BC_Arg2
#define FZGX_TYPEDEF_Sig_fn_800589BC_Arg2
struct Sig_fn_800589BC_fn_800589BC_Arg2 { u8 lab_pad[8]; u32 unk_0, unk_4; };
#endif
#ifndef FZGX_TYPEDEF_Sig_fn_800589BC_Arg3
#define FZGX_TYPEDEF_Sig_fn_800589BC_Arg3
struct Sig_fn_800589BC_fn_800589BC_Arg3 { unsigned char *unk_0; int unk_4; }; /* an SJCK */
#endif
extern uptr lbl_12_bss_693C, lbl_12_bss_6938, lbl_12_bss_692C;
extern s16 *lbl_12_bss_691C;
extern s32 fn_12_9594(MovieBits *state, MovieCode *code, s32 *out, s32 *base);
extern void fn_800589BC(const SJCK *, s32, SJCK *, SJCK *);
extern int MPV_GoNextDelimSj(SJ *);
#define SJGET() (arg1->interface->get_chunk(arg1,1,0x7fffffff,&arg0->header_chunk))
#define SJPUT() (arg1->interface->put_chunk(arg1,0,&arg0->header_chunk))
#define SJRET(p) (arg1->interface->unget_chunk(arg1,1,p))
/* The stream words are big-endian. WARNING: compiler-diff device, not original code: MWCC allocates
 * registers differently when the cast operand (an address held in an integer) is parenthesised by
 * FZGX_BE32_LOAD, so the MWCC branch keeps the original text. */
#ifdef __MWERKS__
#define MPV_WORD_AT(a) *(u32 *)a
#else
#define MPV_WORD_AT(a) FZGX_BE32_LOAD((const void *)(a))
#endif
#define ADV(n) { v11 += (n); if(v11>=32) { v11-=32; v12=v13<<v11; v13=MPV_WORD_AT(v14); v14+=4; } else v12<<=(n); }
#pragma opt_propagation off
#pragma opt_lifetimes off
static inline void fn_12_975C_call_fn_800589BC(SJCK *a0, s32 a1, SJCK *a2, SJCK *a3) { fn_800589BC(a0,a1,a2,a3); }
void fn_12_975C(MPVContext_u1 *arg0, SJ *arg1) {
 s32 v11;
 u32 v12;
 u32 v13;
 u32 v35_2;
 uptr v14;
 s32 v15=1;
 SJCK *lab_t0; uptr v0; s32 v2; u32 v10, v16, v18, v19, v22, v23, v25, v28, v32, v34; uptr v35; SJCK *v40;
 s32 v20;
 u32 v21;
 s32 v24, v33;
 int t3;
 SJCK loc_10;
 SJCK loc_8;
 SJGET();
 {
 u32 v1;
 v0=(uptr)arg0->header_chunk.data; v1=arg0->field_12d0; v14=v0&~3;
 v12=MPV_WORD_AT(v14); v11=(s32)(((u8 *)v0-(u8 *)v14)<<3); v13=MPV_WORD_AT((v14+4));
 v12<<=v11; v14+=8; v11+=v1;
 if(v11>=32) {v11-=32; v12=v13<<v11; v13=MPV_WORD_AT(v14); v14+=4;}
 else v12<<=v1;
 }
 for(;;) {
 v10=v12>>9; if(v11>9) v10|=v13>>(41-v11);
 if(!v10) break;
 v21=arg0->macroblock_index;
 for(;;) {
 v16=v12>>21; if(v11>21) v16|=v13>>(53-v11);
 if((v16>>7)==0) v18=*(s16 *)(lbl_12_bss_693C+(v16<<1));
 else v18=*(s16 *)(lbl_12_bss_6938+((v16>>5)&0x7fffffe));
 v19=v18&15; ADV(v19);
 v20=(s32)((v18>>2)&255)>>2;
 if(v20==34) continue;
 if(v20==35) { arg0->macroblock_index+=33; continue; }
 break;
 }
 if(v20==36) v22=-2;
 else {
 arg0->macroblock_index=arg0->macroblock_index+v20;
 arg0->field_310=v18>>10;
 v22=arg0->macroblock_index;
 if((s32)v22>arg0->last_macroblock_index) v22=-2; else v22-=v21;
 }
 if(v22==0xfffffffe) break;
 if(v15==0 && v22>1) {
 arg0->skip_macroblocks(arg0,v22); arg0->forward_motion.previous_horizontal=0; arg0->forward_motion.previous_vertical=0; arg0->forward_motion.horizontal=0; arg0->forward_motion.vertical=0;
 arg0->dc_predictor_y=1024; arg0->dc_predictor_cr=1024; arg0->dc_predictor_cb=1024;
 }
 if(!(arg0->field_310&32)) {
 v23=v12>>27; if(v11>27) v23|=v13>>(59-v11);
 v24=*(s16 *)(lbl_12_bss_692C+(v23<<1));
 v25=v24&255; v24=(u32)v24>>8; v11+=v25; arg0->field_310=v24;
 if(v11>=32) {v11-=32; v12=v13<<v11; v13=MPV_WORD_AT(v14); v14+=4;}
 else v12<<=v25;
 }
 if(arg0->field_310&16) {
 if(v11>=27) {
 v11-=27;
 if(v11!=0) {v12|=v13>>(5-v11); v28=v12>>27; v12=v13<<v11;}
 else {v28=v12>>27; v12=v13;}
 v13=MPV_WORD_AT(v14); v14+=4;
 } else {v28=v12>>27; v12<<=5; v11+=5; }
 arg0->quantizer_scale=v28;
 }
 if(arg0->field_310&8) {
 arg0->bit_reader.bits=v12; arg0->bit_reader.next_bits=v13; arg0->bit_reader.bit_offset=v11; arg0->bit_reader.words=(const u32 *)v14;
 v15=fn_12_9594((MovieBits *)&arg0->bit_reader,(MovieCode *)&arg0->forward_motion,&arg0->forward_motion.horizontal,&arg0->forward_motion.previous_horizontal);
 t3=fn_12_9594((MovieBits *)&arg0->bit_reader,(MovieCode *)&arg0->forward_motion,&arg0->forward_motion.vertical,&arg0->forward_motion.previous_vertical);
 v12=arg0->bit_reader.bits; v13=arg0->bit_reader.next_bits; v11=arg0->bit_reader.bit_offset; v14=(uptr)arg0->bit_reader.words;
 if(v15|t3) break;
 } else {arg0->forward_motion.previous_horizontal=0;arg0->forward_motion.previous_vertical=0;arg0->forward_motion.horizontal=0;arg0->forward_motion.vertical=0;}
 if(arg0->field_310&2) {
 v32=v12>>23; if(v11>23) v32|=v13>>(55-v11);
 v33=*(s16 *)((u8 *)lbl_12_bss_691C+(v32<<1));
 v34=v33&255; v33=(u32)v33<<16; v33&=0xfff00000; v11+=v34; arg0->cbp_mask=v33;
 if(v11>=32) {v11-=32;v12=v13<<v11;v13=MPV_WORD_AT(v14);v14+=4;}
 else v12<<=v34;
 } else arg0->cbp_mask=0;
 arg0->bit_reader.bits=v12;arg0->bit_reader.next_bits=v13;arg0->bit_reader.bit_offset=v11;arg0->bit_reader.words=(const u32 *)v14;
 if(arg0->field_310&1) {arg0->decode_intra_blocks(arg0);arg0->motion_intra(arg0);}
 else {if(arg0->cbp_mask!=0) arg0->decode_nonintra_blocks(arg0);arg0->motion_forward(arg0);arg0->dc_predictor_y=1024;arg0->dc_predictor_cr=1024;arg0->dc_predictor_cb=1024;}
 if(--arg0->field_12f4<=0) {arg0->field_12f4=arg0->condition_state.decoder.field_1AC;arg0->condition_state.decoder.callback(arg0->condition_state.decoder.callback_argument);}
 v11=arg0->bit_reader.bit_offset;v14=(uptr)arg0->bit_reader.words;v15=v11&7;
 v12=arg0->bit_reader.bits;v13=arg0->bit_reader.next_bits;
 {
 uptr end;
 u8 *dp;
 end=v14+((v11-v15+7)>>3);
 dp=arg0->header_chunk.data;
 end-=8;
 v2=(s32)((u8 *)end-dp);
 }
 if((arg0->header_chunk.len-v2)<=2048) {
 v40=&arg0->header_chunk;
 lab_t0=v40;
 fn_12_975C_call_fn_800589BC(lab_t0,v2,v40,&loc_10);
 SJPUT();SJRET(&loc_10);SJGET();
 v0=(uptr)arg0->header_chunk.data;v14=v0&~3;
 v12=MPV_WORD_AT(v14);v11=(s32)(((u8 *)v0-(u8 *)v14)<<3);v13=MPV_WORD_AT((v14+4));
 v12<<=v11;v14+=8;v11+=v15;
 if(v11>=32) {v11-=32;v12=v13<<v11;v13=MPV_WORD_AT(v14);v14+=4;}
 else v12<<=v15;
 }
 v15=0;
 }
 arg0->field_12d0=v11&7;v40=&arg0->header_chunk;
 lab_t0=v40;
 v0=arg0->field_12d0;
 {
 uptr v21_2;
 s32 v35_b;
 v21_2=(uptr)arg0->header_chunk.data;
 v35_b=v11-arg0->field_12d0;
 v0=(v35_b+7)>>3;
 v35=v14+v0;
 v0=v35-8;
 v35_2=(s32)((u8 *)v0-(u8 *)v21_2);
 }
 fn_800589BC(lab_t0,v35_2,v40,&loc_8);
 SJPUT();SJRET(&loc_8);MPV_GoNextDelimSj(arg1);
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#undef SJGET
#undef SJPUT
#undef SJRET
#undef ADV
/* fzgx:end fn_12_975C */

/* fzgx:begin fn_12_9D08 */
typedef void (*fn1_t)(void *);
typedef void (*fn0_t)(u32);

#pragma opt_propagation off
void fn_12_9D08(MPVContext_u1 *arg0, SJ *arg1) {
    SJCK localA;
    SJCK localB;
    s32 sh8;
    u32 w0;
    u32 w1;
    s32 sh;
    u32 *ptr;
    u32 v_2;
    u32 v;
    u32 code;
    u32 t;
    s32 len;
    u8 run_code;
    s32 old;
    sptr n;
    uptr lab_t1;

    arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->header_chunk);

    ptr = (u32 *)((uptr)arg0->header_chunk.data & ~3);
    sh = (s32)((arg0->header_chunk.data - (u8 *)ptr) * 8);
    w0 = FZGX_BE32_LOAD(ptr) << sh;
    w1 = FZGX_BE32_LOAD(ptr + 1);
    ptr += 2;
    sh += arg0->field_12d0;
    if (sh >= 32) {
        sh -= 32;
        w0 = w1 << sh;
        w1 = FZGX_BE32_LOAD(ptr);
        ptr++;
    } else {
        w0 <<= arg0->field_12d0;
    }

    for (;;) {
        v = w0 >> 9;
        if (sh > 9) {
            v |= w1 >> (41 - sh);
        }
        if (v == 0) {
            break;
        }
        old = arg0->macroblock_index;
        /* Stuffing and escape codes retry without testing the start delimiter. */
        for (;;) {
            code = w0 >> 20;
            if (sh > 20) {
                code |= w1 >> (52 - sh);
            }
            if ((code >> 8) == 0) {
                t = lbl_12_bss_6944[code];
            } else {
                t = lbl_12_bss_6940[code >> 6];
            }
            v_2 = t & 0xF;
            sh += v_2;
            if (sh >= 32) {
                sh -= 32;
                w0 = w1 << sh;
                w1 = FZGX_BE32_LOAD(ptr);
                ptr++;
            } else {
                w0 <<= v_2;
            }
            run_code = (t >> 2) & 0xFF;
            len = run_code >> 2;
            if (len == 0x22) {
                continue;
            }
            if (len == 0x23) {
                arg0->macroblock_index += 0x21;
                continue;
            }
            break;
        }
        if (len == 0x24) {
            v_2 = -2;
        } else {
            arg0->macroblock_index += len;
            arg0->field_310 = t >> 10;
            if (arg0->macroblock_index > arg0->last_macroblock_index) {
                v_2 = -2;
            } else {
                v_2 = arg0->macroblock_index - old;
            }
        }
        v_2 = v_2 + 0x10000;
        if ((u32)v_2 == 0xFFFE) {
            break;
        }
        if (arg0->field_310 & 0x10) {
            if (sh >= 27) {
                sh -= 27;
                if (sh != 0) {
                    w0 |= w1 >> (5 - sh);
                    v_2 = w0 >> 27;
                    w0 = w1 << sh;
                } else {
                    v_2 = w0 >> 27;
                    w0 = w1;
                }
                w1 = FZGX_BE32_LOAD(ptr);
                ptr++;
            } else {
                v_2 = w0 >> 27;
                w0 <<= 5;
                sh += 5;
            }
            arg0->quantizer_scale = v_2;
        }
        arg0->bit_reader.bits = w0;
        arg0->bit_reader.next_bits = w1;
        arg0->bit_reader.bit_offset = sh;
        arg0->bit_reader.words = ptr;
        arg0->decode_intra_blocks(arg0);
        arg0->motion_intra(arg0);
        if (--arg0->field_12f4 <= 0) {
            arg0->field_12f4 = arg0->condition_state.decoder.field_1AC;
            arg0->condition_state.decoder.callback(arg0->condition_state.decoder.callback_argument);
        }
        w0 = arg0->bit_reader.bits;
        w1 = arg0->bit_reader.next_bits;
        sh = arg0->bit_reader.bit_offset;
        ptr = (u32 *)arg0->bit_reader.words;
        sh8 = sh & 7;
        n = (uptr)ptr;
        n += ((sh - sh8 + 7) >> 3);
        n -= 8;
        n -= (uptr)arg0->header_chunk.data;
        /* Split off the consumed prefix when fewer than 2 KiB remain. */
        if (arg0->header_chunk.len - n > 0x800) {
            continue;
        }
        fn_800589BC(&arg0->header_chunk, n, &arg0->header_chunk, &localA);
        arg1->interface->put_chunk(arg1, 0, &arg0->header_chunk);
        arg1->interface->unget_chunk(arg1, 1, &localA);
        arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->header_chunk);
        ptr = (u32 *)((uptr)arg0->header_chunk.data & ~3);
        sh = (s32)((arg0->header_chunk.data - (u8 *)ptr) * 8);
        w0 = FZGX_BE32_LOAD(ptr) << sh;
        w1 = FZGX_BE32_LOAD(ptr + 1);
        ptr += 2;
        sh += sh8;
        if (sh >= 32) {
            sh -= 32;
            w0 = w1 << sh;
            w1 = FZGX_BE32_LOAD(ptr);
            ptr++;
        } else {
            w0 <<= sh8;
        }
    }

    arg0->field_12d0 = sh & 7;
    ptr = (u32 *)((u8 *)ptr + ((sh - arg0->field_12d0 + 7) >> 3));
    ptr = (u32 *)((u8 *)ptr - 8);
    lab_t1 = (uptr)arg0->header_chunk.data;
    fn_800589BC(&arg0->header_chunk, (s32)((u8 *)ptr - (u8 *)lab_t1), &arg0->header_chunk, &localB);
    arg1->interface->put_chunk(arg1, 0, &arg0->header_chunk);
    arg1->interface->unget_chunk(arg1, 1, &localB);
    MPV_GoNextDelimSj( (SJ *)((fn_12_8F80_SJ *)(SJ *)(arg1)));
}
#pragma opt_propagation reset
/* fzgx:end fn_12_9D08 */

#ifndef REL_TITLE_TITLE_DATA_VIEWS_H
#define REL_TITLE_TITLE_DATA_VIEWS_H

#include "types.h"

/* Hand-owned: how operation.c, operation_regional.c and title.c reach the title module's .data.
 * Retail addresses it all from one base (lbl_8_data_7E50 + offset) with 4-byte pointers. Under
 * MWCC the callers keep that original spelling. Elsewhere pointers are wider, so the offsets move
 * and the callers name the object and member instead, through the accessors defined in
 * src/rel/title/data/lbl_8_data_8420.c (which owns the layouts). */

/* Text that retail's data import stores as big-endian u32 words: a little-endian host swaps it
 * back so the bytes read in order. */
#ifdef __MWERKS__
#define TITLE_TEXT_WORD(w) (w)
#else
#define TITLE_TEXT_WORD(w) ((((w) & 0xFFU) << 24) | (((w) & 0xFF00U) << 8) | (((w) >> 8) & 0xFF00U) | ((w) >> 24))
#endif

/* The same for a word read through a halfword view (an s16 table) and for an RGBA word whose bytes
 * are handed on in memory order (r, g, b, a); the latter is the byte swap of the text spelling. */
#ifdef __MWERKS__
#define TITLE_HALF_WORDS(w) (w)
#define TITLE_COLOR_BYTES(w) (w)
#else
#define TITLE_HALF_WORDS(w) ((((w) & 0xFFFFU) << 16) | ((w) >> 16))
#define TITLE_COLOR_BYTES(w) TITLE_TEXT_WORD(w)
#endif

#ifndef __MWERKS__
#define TITLE_STEP_COUNT 9

/* lbl_8_data_8AD4 (data + 0xC84): the TU's file name (+0x0) and two path strings (+0xC, +0x1C). */
const char *title_data_8AD4_text(u32 offset);
/* The 13 attract-mode callbacks (data + 0xCA4) and the 13 four-word cue records (data + 0xCD8). */
void (**title_data_8AD4_callbacks(void))(void);
s32 *title_data_8AD4_cues(void);
/* lbl_8_data_8C5C (data + 0xE0C): nine {name, frame} steps (data + 0xE14) and the two path formats. */
const char *title_step_name(s32 index);
s32 title_step_key(s32 index);
const char *title_data_8C5C_rep_format(void);
const char *title_data_8C5C_fzc_format(void);
/* lbl_8_data_95B8 (data + 0x1790): eleven state functions, their lengths and durations, the count. */
void (**title_data_95B8_funcs(void))(void);
s32 *title_data_95B8_lens(void);
s32 *title_data_95B8_durs(void);
s32 title_data_95B8_count(void);
/* lbl_8_data_A01C (data + 0x2204): three 0x14-byte captions. */
const char *title_data_A01C_text(s32 index);
/* The string at byte OFFSET of lbl_8_data_A01C (offset 0x38 and up). */
const char *title_data_A01C_str(u32 offset);
#endif

#endif

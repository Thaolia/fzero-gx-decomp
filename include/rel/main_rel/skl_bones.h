#ifndef REL_MAIN_REL_SKL_BONES_H
#define REL_MAIN_REL_SKL_BONES_H

#include "types.h"
#include "fzgx_layout.h"
#include "fzgx_endian.h"

/* Bone count of a loaded .skl file, the factor that sizes its MotaSkel allocation. Retail reads the
 * file's own big-endian u16; the host bounds it by the block the loader filled (game_b.c), so a damaged
 * or truncated file cannot make the allocation or fn_1_4247C's parse outgrow it. */
#if FZGX_RETAIL_LAYOUT
#define SKL_BONE_COUNT(file) FZGX_BE16_LOAD(file)
#else
extern u32 fzgx_skl_bone_count(const void *file);
extern u32 fzgx_noted_block_size(const void *base);
extern void fzgx_mota_note_block(const void *base, u32 size);
#define SKL_BONE_COUNT(file) fzgx_skl_bone_count(file)
#endif

#endif

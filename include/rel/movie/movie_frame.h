#ifndef REL_MOVIE_MOVIE_FRAME_H
#define REL_MOVIE_MOVIE_FRAME_H

#include "types.h"
#include "fzgx_layout.h"

/* Hand-owned: the frame description the movie player's caller keeps (movie.c's sFrame, 0x4C bytes of
 * words), fn_12_33C78 (mwsfdfrm.c) fills and fn_12_35914 (mwsfdsfx.c) reads back. Its first word is
 * the address of the decoded frame buffer on the console. A host address does not fit that word, so
 * on the host the first word is only a non-zero flag, and the pointers sit past the words, at
 * MOVIE_FRAME_TAIL_OFFSET (MovieFrame carries the storage, MOVIE_FRAME_TAIL). */

#define MOVIE_FRAME_WORDS_SIZE 0x4C

#if FZGX_RETAIL_LAYOUT
/* the frame buffer is the first word */
#define MOVIE_FRAME_BUFFER(frame) (*(void **)(frame))
#define MOVIE_FRAME_TAIL
#else
#define MOVIE_FRAME_TAIL_OFFSET 0x50

typedef struct MovieFrameTail {
    void *buffer;
    u8 *user_data;
} MovieFrameTail;

#define MOVIE_FRAME_TAIL_OF(frame) ((MovieFrameTail *)((u8 *)(frame) + MOVIE_FRAME_TAIL_OFFSET))
#define MOVIE_FRAME_BUFFER(frame) (MOVIE_FRAME_TAIL_OF(frame)->buffer)
#define MOVIE_FRAME_USER(frame) (MOVIE_FRAME_TAIL_OF(frame)->user_data)
/* the members that end a frame description on the host, after its words */
#define MOVIE_FRAME_TAIL \
    u8 pad_4C[MOVIE_FRAME_TAIL_OFFSET - MOVIE_FRAME_WORDS_SIZE]; \
    MovieFrameTail tail;
#endif

#endif  // REL_MOVIE_MOVIE_FRAME_H

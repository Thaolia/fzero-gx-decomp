/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
#include "rel/main_rel/custom_memcard.h"

extern s32 lbl_1_data_416B8[41][3];
extern char lbl_1_data_418A4[23];
extern char lbl_1_data_418BC[23];
extern const char *lbl_1_data_418D4[0x6];
extern char lbl_1_data_418EC[51];
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* Host only. PAL's "Please wait" line of the memory-card screen is a six-cell table (English, German, French, Spanish, Italian, Japanese) at PAL .data
   0x4AAFC, its text at 0x4AA6C..0x4AAFC; the USA member (weak under PAL) holds USA's English and Japanese lines in every cell, so a German, French, Spanish or
   Italian game showed the Japanese line. Retail bytes; the readers index the table by lbl_801A66B4 (0..4 on the host, see spline_d_b). */
static char fzgx_pal_wait_text_0[] = "Please wait a moment.";
static char fzgx_pal_wait_text_1[] = "Bitte warten!";
static char fzgx_pal_wait_text_2[] = "Veuillez patienter un instant.";
static char fzgx_pal_wait_text_3[] = "Espera un momento.";
static char fzgx_pal_wait_text_4[] = "Un momento per favore.";
static char fzgx_pal_wait_text_5[] = "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\202\255\202\276\202\263\202\242\201B";
const char *lbl_1_data_418D4[6] __attribute__((aligned(4))) = {
    fzgx_pal_wait_text_0,
    fzgx_pal_wait_text_1,
    fzgx_pal_wait_text_2,
    fzgx_pal_wait_text_3,
    fzgx_pal_wait_text_4,
    fzgx_pal_wait_text_5
};
#endif



#pragma explicit_zero_data on
__declspec(section ".data") s32 lbl_1_data_416B8[41][3] __attribute__((aligned(8))) = {
    {5, 1, 3},
    {3, 3, 1},
    {4, 1, 4},
    {2, 4, 1},
    {1, 4, 2},
    {1, 2, 3},
    {2, 3, 2},
    {2, 2, 3},
    {5, 1, 4},
    {5, 2, 2},
    {2, 2, 3},
    {2, 3, 2},
    {5, 1, 3},
    {2, 4, 1},
    {2, 4, 1},
    {3, 1, 4},
    {1, 2, 4},
    {3, 3, 1},
    {3, 3, 1},
    {5, 2, 2},
    {5, 2, 2},
    {5, 1, 3},
    {2, 1, 5},
    {1, 3, 3},
    {2, 1, 5},
    {4, 1, 4},
    {3, 1, 4},
    {5, 2, 2},
    {1, 2, 5},
    {1, 5, 1},
    {1, 2, 4},
    {1, 2, 5},
    {5, 1, 3},
    {3, 3, 1},
    {2, 1, 5},
    {4, 1, 4},
    {2, 3, 2},
    {4, 2, 1},
    {2, 4, 2},
    {1, 4, 2},
    {2, 2, 3}
};
#pragma explicit_zero_data reset















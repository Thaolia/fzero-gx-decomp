#include "types.h"


/* --- dol/fn_80058754.c --- */
struct fn_80058754_lbl_8018F2A8 {
    u32 unk_0;
};

extern struct fn_80058754_lbl_8018F2A8 lbl_8018F2A8[];
extern u32 lbl_8018F2AC[];
extern void *memset(void *, int, size_t);

void fn_80058754(void);

/* --- dol/SJ_SearchTag.c --- */
typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

int strncmp(const char *lhs, const char *rhs, unsigned long count);

extern int lbl_80132330[0x70];

static inline int sj_hexstr_to_val(const unsigned char *text, const int *table) {
    int value;
    value = table[(signed char)text[0]];
    value = (value << 4) + table[(signed char)text[1]];
    value = (value << 4) + table[(signed char)text[2]];
    value = (value << 4) + table[(signed char)text[3]];
    value = (value << 4) + table[(signed char)text[4]];
    value = (value << 4) + table[(signed char)text[5]];
    value = (value << 4) + table[(signed char)text[6]];
    return value;
}

unsigned char *SJ_SearchTag(const SJCK *source, const char *tag, const char *terminator,
                           SJCK *result);

/* --- dol/fn_800589BC.c --- */
uptr fn_800589BC(const SJCK *arg0, u32 arg1, SJCK *arg2, SJCK *arg3);

/* --- dol/fn_80058A20.c --- */
extern void fn_800595A4(const char *);

void fn_80058A20(const char *msg) {
    fn_800595A4(msg);
}

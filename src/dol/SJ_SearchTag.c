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
                           SJCK *result) {
    unsigned char *current;
    unsigned char *end;
    unsigned char *start;
    const int *table;
    result->data = 0;
    table = lbl_80132330;
    result->len = 0;
    start = source->data;
    current = start;
    end = start + source->len;
    while (current < end) {
        if (strncmp((const char *)current, tag, 7) == 0) {
            result->data = current + 0x10;
            result->len = sj_hexstr_to_val(current + 8, lbl_80132330);
            break;
        }
        if (terminator != 0 && strncmp((const char *)current, terminator, 7) == 0) {
            return 0;
        }
        current += sj_hexstr_to_val(current + 8, table) + 0x10;
    }
    return current < end ? current : 0;
}

/* --- dol/fn_800589BC.c --- */
uptr fn_800589BC(const SJCK *arg0, u32 arg1, SJCK *arg2, SJCK *arg3) {
    uptr v0;
    uptr v1;
    *arg2 = *arg0;
    arg3->len = arg2->len;
    if (arg2->len > (s32)arg1) {
    arg2->len = arg1;
    }
    v0 = arg2->len;
    arg3->len = (arg3->len - v0);
    if (arg3->len == 0) {
    arg3->data = 0;
    return v0;
    }
    v1 = (uptr)arg2->data;
    arg3->data = arg2->data + arg2->len;
    return v1;
}

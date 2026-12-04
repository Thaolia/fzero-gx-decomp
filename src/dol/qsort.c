#include "msl/decimal.h"


/* --- dol/printf.c --- */
/* MSL C printf.c (Metrowerks runtime library). The formatter body is adapted
 * from CC0 ShulkMaster/mk-deception, src/runtime/printf.c, donor revision
 * 33b1e0082c7630ee4f20b828559966872ae670e1. The functions are in retail order. */

#ifdef __MWERKS__
typedef struct MkVaListState {
    signed char gpr;
    signed char fpr;
    unsigned short reserved;
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];
#else
#include "runtime/va_list.h"
#endif

typedef __va_list va_list;

#include "msl/file.h"

typedef struct __OutStrCtrl {
    char *CharStr;
    size_t MaxCharCount;
    size_t CharsWritten;
} __OutStrCtrl;

/* __ctype_map */
extern unsigned char lbl_8015B100[];

static inline int isdigit(int c) { return (int)(lbl_8015B100[(unsigned char)c] & 0x10); }

static inline int isupper(int c) { return (int)(lbl_8015B100[(unsigned char)c] & 0x80); }

int __pformatter(void *(*WriteProc)(void *, const char *, size_t), void *WriteProcArg,
                 const char *format_str, va_list arg);
void *fn_80080974(void *pCtrl, const char *pBuffer, size_t char_num);

static inline int vsnprintf(char *s, size_t n, const char *format, va_list arg) {
    int end;
    __OutStrCtrl osc;
    osc.CharStr = s;
    osc.MaxCharCount = n;
    osc.CharsWritten = 0;
    end = __pformatter(&fn_80080974, &osc, format, arg);
    if (s) {
        s[(end < n) ? end : n - 1] = '\0';
    }
    return end;
}

/* __StringWrite */
void *fn_80080974(void *pCtrl, const char *pBuffer, size_t char_num);

int __pformatter(void *(*WriteProc)(void *, const char *, size_t), void *WriteProcArg,
                 const char *format_str, va_list arg);

/* --- dol/qsort.c --- */
/* --- dol/qsort.c --- */
extern void qsort(void *base, unsigned long count, unsigned long size,
                        int (*compare)(const void *, const void *));

void qsort(void *base, size_t count, size_t size,
                 int (*compare)(const void *, const void *)) {
    size_t root;
    size_t remaining;
    size_t child;
    unsigned char *bytes = base;
    unsigned char *root_ptr;
    unsigned char *end_ptr;
    unsigned char *parent_ptr;
    unsigned char *child_ptr;
    if (count < 2)
        return;
    remaining = count;
    root = count / 2 + 1;
    root_ptr = bytes + size * (root - 1);
    end_ptr = bytes + size * (count - 1);
    for (;;) {
        if (root > 1) {
            --root;
            root_ptr -= size;
        } else {
            signed char *destination = (signed char *)(end_ptr - 1);
            signed char *source = (signed char *)(root_ptr - 1);
            size_t index;
            int temporary;
            for (index = size + 1; --index != 0;) {
                temporary = source[1];
                source[1] = destination[1];
                destination[1] = temporary;
                ++source;
                ++destination;
            }
            --remaining;
            if (remaining == 1)
                return;
            end_ptr -= size;
        }
        child = root;
        child_ptr = bytes + size * (root - 1);
        while (child * 2 <= remaining) {
            child *= 2;
            parent_ptr = child_ptr;
            child_ptr = bytes + size * (child - 1);
            if (child < remaining) {
                unsigned char *next = child_ptr + size;
                if (compare(child_ptr, next) < 0) {
                    child_ptr = next;
                    ++child;
                }
            }
            if (compare(parent_ptr, child_ptr) < 0) {
                signed char *destination = (signed char *)(child_ptr - 1);
                signed char *source = (signed char *)(parent_ptr - 1);
                size_t index;
                int temporary;
                for (index = size + 1; --index != 0;) {
                    temporary = source[1];
                    source[1] = destination[1];
                    destination[1] = temporary;
                    ++source;
                    ++destination;
                }
            } else {
                break;
            }
        }
    }
}

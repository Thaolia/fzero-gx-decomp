/* JP (GFZJ01) copy of dol/runtime/string.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

char *strtok(char *string, const char *delimiters);

extern char *lbl_801A6640;

extern char *lbl_801A6644;

u8 *strstr(u8 *str, const u8 *needle);
char *strtok(char *string, const char *delimiters);
char *strrchr(const char *str, int c);
char *strchr(const char *str, int c);
s32 strncmp(const char *s1, const char *s2, size_t n);
int strcmp(const char *s1, const char *s2);
char *strncat(char *dest, const char *src, size_t n);
char *strcat(char *dest, const char *src);
char *strncpy(char *dst, const char *src, size_t n);
char *strcpy(char *dst, const char *src);
size_t strlen(const char *str);

size_t strlen(const char *str);

char *strcpy(char *dst, const char *src);

char *strncpy(char *dst, const char *src, size_t n);

char *strcat(char *dest, const char *src);

char *strncat(char *dest, const char *src, size_t n);

int strcmp(const char *s1, const char *s2);

s32 strncmp(const char *s1, const char *s2, size_t n);

char *strchr(const char *str, int c);

char *strrchr(const char *str, int c);

char *strtok(char *string, const char *delimiters);

u8 *strstr(u8 *str, const u8 *needle);

char *strcat(char *dest, const char *src) {
    const unsigned char *s = (const unsigned char *)src - 1;
    unsigned char *d = (unsigned char *)dest - 1;

    while (*++d != 0) {
    }
    --d;
    while ((*++d = *++s) != 0) {
    }
    return dest;
}

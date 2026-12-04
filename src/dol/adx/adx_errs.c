#include "types.h"
#include "fzgx_endian.h"
#include "adx/adx_be.h"

/* --- dol/fn_80046F88.c --- */
/* --- dol/ADX_DecodeInfoExLoop.c --- */
/* --- dol/ADX_DecodeInfoExLoop.c --- */
typedef union AdxHeaderMagic {
    unsigned short value;
    struct {
        unsigned char high;
        unsigned char low;
    } bytes;
} AdxHeaderMagic;

typedef union AdxHeaderOffset {
    short value;
} AdxHeaderOffset;

typedef struct AdxHeader {
    AdxHeaderMagic magic;
    AdxHeaderOffset copyright_offset;
    unsigned char encoding;
    unsigned char block_size;
    unsigned char bits_per_sample;
    unsigned char channel_count;
    unsigned char sample_rate_0;
    unsigned char sample_rate_1;
    unsigned char sample_rate_2;
    unsigned char sample_rate_3;
    unsigned char total_samples_0;
    unsigned char total_samples_1;
    unsigned char total_samples_2;
    unsigned char total_samples_3;
    unsigned short highpass_frequency;
    unsigned char version;
    unsigned char flags;
    unsigned char reserved[4];
    unsigned short delay[4];
} AdxHeader;

static inline int decode_info_header(AdxHeader *header, int buffer_len, unsigned int *version) {
    int result = 0;
    if (buffer_len < 0x14) {
        result = -1;
    } else if (FZGX_BE16_LOAD(&header->magic.value) != 0x8000) {
        result = -2;
    } else if (ADX_BE16S_LOAD(&header->copyright_offset.value) < 0x10) {
        result = -1;
    } else {
        *version = header->version;
    }
    return result;
}

/* --- dol/fn_80046AC0.c --- */
/* --- dol/fn_80046AC0.c --- */
/* --- dol/fn_80046AC0.c --- */

/* --- dol/fn_80046B90.c --- */


/* --- dol/fn_80046BE0.c --- */


/* --- dol/fn_80046C28.c --- */

/* --- dol/ADX_ScanInfoCode.c --- */

/* --- dol/fn_80046D94.c --- */
/* ADX_GetCoefficient (adx_dcd.c, CRI ADX): IIR prediction coefficients for a cutoff. */

/* --- dol/fn_80046F7C.c --- */

/* --- dol/fn_80046F88.c --- */
/* ADXERR_ItoA2, from the CC0 MK Deception decomp (adx_errs.c) */

extern unsigned long strlen(const char *string);
extern char *strncat(char *destination, const char *source, unsigned long size);
typedef void (*AdxErrCallback)(void *, const char *);

struct AdxErrState {
    AdxErrCallback unk_0;
    void *unk_4;
    u8 unk_8[32];
    u8 unk_28[256];
};

#ifdef __MWERKS__
extern signed char lbl_8017B038[32];
#else
/* Retail .bss holds the error state as three objects (lbl_8017B030, lbl_8017B034, lbl_8017B038)
 * that AdxErrState views as one; elsewhere it is one object, defined here. */
struct AdxErrState lbl_8017B030[1];
#define lbl_8017B034 (&lbl_8017B030[0].unk_4)
#define lbl_8017B038 ((signed char *)lbl_8017B030[0].unk_8)
#endif

static inline void adxerr_itoa(int value, signed char* string, int length)
{
    int i;
    int n;
    int l;

    for (i = 0; i < 32; i++) {
        string[i] = value % 10;
        value /= 10;
        if (value == 0) {
            string[i] = '\0';
            break;
        }
    }

    l = strlen((const char*)lbl_8017B038);
    n = length - 1;
    if (l < n) {
        n = l;
    }
    for (i = 0; i < n; i++) {
        string[i] = lbl_8017B038[n - 1 - i];
    }
    string[i] = '\0';
}

void fn_80046F88(int value1, int value2, signed char* string, int length)
{
    adxerr_itoa(value1, string, length);
    strncat((char*)string, " ", length - strlen((const char*)string) - 1);
    adxerr_itoa(value2, string + strlen((const char*)string),
                4 - strlen((const char*)string));
}

/* --- dol/adx/adx_errs.c --- */

#ifdef __MWERKS__
extern struct AdxErrState lbl_8017B030[];
extern void *lbl_8017B034[];
#endif
extern void SVM_CallErr(const char *, ...);
extern char *strncpy(char *, const char *, size_t);
extern void fn_80058EF4(AdxErrCallback, void *);
extern void *memset(void *, int, size_t);

void fn_80047464(uptr arg0, uptr arg1) {
    struct AdxErrState *p_lbl_8017B030;
    p_lbl_8017B030 = (struct AdxErrState *)&lbl_8017B030;
    strncpy((char *)&p_lbl_8017B030->unk_28, (const char *)arg0, 255);
    strncat((char *)&p_lbl_8017B030->unk_28, (const char *)arg1, 255);
    if (p_lbl_8017B030->unk_0 != 0) {
        p_lbl_8017B030->unk_0(
            p_lbl_8017B030->unk_4,
            (const char *)p_lbl_8017B030->unk_28);
    }
    SVM_CallErr((const char *)p_lbl_8017B030->unk_28);
}

void fn_800474E4(const char *arg0) {
    struct AdxErrState *p_lbl_8017B030;
    p_lbl_8017B030 = (struct AdxErrState *)&lbl_8017B030;
    strncpy((char *)p_lbl_8017B030->unk_28, (const char *)arg0, 255);
    if (p_lbl_8017B030->unk_0 != 0) {
        p_lbl_8017B030->unk_0(
            p_lbl_8017B030->unk_4,
            (const char *)&p_lbl_8017B030->unk_28[0]);
    }
    SVM_CallErr((const char *)p_lbl_8017B030->unk_28);
}

void fn_80047548(AdxErrCallback arg0, void *arg1) {
    lbl_8017B030[0].unk_0 = arg0;
    lbl_8017B034[0] = arg1;
    fn_80058EF4(arg0, arg1);
}

void fn_80047578(void) {
    struct AdxErrState *p_lbl_8017B030;
    p_lbl_8017B030 = (struct AdxErrState *)&lbl_8017B030;
    memset(p_lbl_8017B030->unk_28, 0, sizeof(p_lbl_8017B030->unk_28));
    p_lbl_8017B030->unk_0 = 0;
    p_lbl_8017B030->unk_4 = 0;
}

void fn_800475C0(void) {
    struct AdxErrState *p_lbl_8017B030;
    p_lbl_8017B030 = (struct AdxErrState *)&lbl_8017B030;
    memset(p_lbl_8017B030->unk_28, 0, sizeof(p_lbl_8017B030->unk_28));
    p_lbl_8017B030->unk_0 = 0;
    p_lbl_8017B030->unk_4 = 0;
}

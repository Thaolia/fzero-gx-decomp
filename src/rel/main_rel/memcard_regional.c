/* Previously matched Japan/PAL fragments retained until memcard.c matches those releases as one TU. */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/memcard_card.h"
#include "rel/main_rel/memcard.h"
#include "dolphin/card.h"
extern u32 lbl_801A6410;
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_AB45C(void);
extern const f32 lbl_1_rodata_4CA8;
extern const f64 lbl_1_rodata_4CB0;
extern const f32 lbl_1_rodata_4CAC;
extern void strcpy(void *dst, void *src);
extern void strcat(void *dst, void *src);
extern const f64 lbl_1_rodata_4CC8;
extern s32 fn_80030754(s32 chan, s32 fileNo, u8 attr, CARDCallback callback); /* CARDSetAttributesAsync */
extern u8 lbl_1_bss_718B8;
extern u8 lbl_1_bss_718B8__fzgx_offset_1[7];
extern int fn_8002A744(void);
extern void fn_8002A74C(u16 value);
extern s32 fn_8002DFE0(s32 arg0, void *arg1, void *arg2);
extern void fn_1_B9C38(s32 index);
extern void fn_1_1596DC(u32);
extern void fn_1_484CC(u32);
extern void fn_80008BEC(void *dst, s32 value, s32 size);
extern void fn_1_AA6D8(s32 arg0, u32 arg1, void *arg2);
extern void fn_1_F755C(u8 value);
extern void fn_1_A6840(u8 value);
extern void OSPanic(void *arg0, u32 arg1, ...);
extern void fn_1_F79C8(void);
extern u32 lbl_801A6410;
extern void strncpy(void *arg0, void *arg1, int arg2);
extern s32 lbl_1_bss_77310;
extern uptr lbl_1_bss_7730C;
extern u8 lbl_1_bss_772C8[66];
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern s32 fn_8002FC14(s32 chan, void *fileName);
extern s32 fn_80030338(s32 chan, void *oldName, void *newName);
extern const f64 lbl_1_rodata_4CB8;
extern void fn_1_C36EC(void);
#ifndef __MWERKS__
extern void fn_80008BA8(void *, void *, u32);
#endif

/* fzgx:begin fn_1_ABB4C */

typedef unsigned char u8;
typedef unsigned short u16;

/* lbl_1_bss_9F8: .bss size 0x50, referenced by 67 functions, shape {'object': 301} */
typedef struct {
u16 unk_0; /* 22 loads, 0 stores */
u16 unk_2; /* 35 loads, 0 stores */
u8 pad_4[0x4];
u16 unk_8; /* 108 loads, 0 stores */
u16 unk_A; /* 22 loads, 0 stores */
u8 pad_C[0x4];
u16 unk_10; /* 56 loads, 0 stores */
u16 unk_12; /* 53 loads, 0 stores */
u8 pad_14[0x3C];
} Obj_1_bss_9F8_fn_1_ABB4C;

extern void fn_1_A2DC4(u32);
/* fzgx-allow: A1 absolute retail data address */
/* fzgx-allow: A1 absolute retail data address */
void fn_1_ABB4C(fn_1_AAB98_Entry *arg) {
fn_1_AAB98_Obj *state;
s32 value;
if ((arg->unk_2A & 1) == 0) {
state = arg->unk_24;
if (((((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_10 & 1) != 0 ||
(((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_12 & 1) != 0) &&
state->unk_1 == 1) {
fn_1_A2DC4(0xA9011300 );
state->unk_1 = 0;
/* Volatile prevents the compiler from reusing the first status read. */
} else if ((((*((u16 *)&((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_10) >> 1) & 1) != 0 ||
((((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_12 >> 1) & 1) != 0) &&
state->unk_1 == 0) {
fn_1_A2DC4(0xA9011300 );
state->unk_1 = 1;
}
if (((((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_8 >> 8) & 1) != 0) {
fn_1_A2DC4(0xA9011100 );
value = 1;
} else {
value = 0;
}
state = arg->unk_24;
state->unk_4 = value;
state = arg->unk_24;
if (state->unk_4 == 2) {
state->unk_1 = 1;
}
}
}
/* fzgx:end fn_1_ABB4C */

/* fzgx:begin fn_1_ABC5C */
void fn_1_ABC5C(fn_1_AAB98_Entry *arg) {
    fn_1_AAB98_Entry *state;

    state = arg;
    state->unk_24->unk_2 = 0x12c;
    CARDFastDeleteAsync(arg->unk_0, arg->unk_10.fileNo, NULL);
}
/* fzgx:end fn_1_ABC5C */

/* fzgx:begin fn_1_ABC98 */
void fn_1_ABC98(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_4 = CARDGetResultCode(arg->unk_0);
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_ABC98 */

/* fzgx:begin fn_1_ABCE8 */
void fn_1_ABCE8(fn_1_AAB98_Entry *arg) {
    u8 local[0x40];

    strcpy(local, arg->unk_24->unk_98);
    strcat(local, lbl_1_data_3C89C);
    arg->unk_24->unk_2 = 0x12c;
    CARDCreateAsync(arg->unk_0, (const char *)local, arg->unk_24->unk_C,
        &arg->unk_10, NULL);
}
/* fzgx:end fn_1_ABCE8 */

/* fzgx:begin fn_1_ABD58 */
void fn_1_ABD58(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_4 = CARDGetResultCode(arg->unk_0);
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_ABD58 */

/* fzgx:begin fn_1_ABDA8 */
void fn_1_ABDA8(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
}
/* fzgx:end fn_1_ABDA8 */

/* fzgx:begin fn_1_ABDB8 */
#include "rel/main_rel/globals.h"

// Loads the payload into its result buffer and clears the stale offset on success.
void fn_1_ABDB8(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_4 =
        CARDGetStatus(arg->unk_0, arg->unk_10.fileNo, &arg->unk_24->unk_20);
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_ABDB8 */

/* fzgx:begin fn_1_ABE14 */
extern s32 fn_8002C0A0(s32 id);

void fn_1_ABE14(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 300;
    arg->unk_30 = fn_8002C0A0(arg->unk_0);
    arg->unk_38 = lbl_1_rodata_4CA8;
    arg->unk_2A |= 2;
    CARDWriteAsync(&arg->unk_10, arg->unk_24->unk_94, arg->unk_24->unk_C, 0, NULL);
}
/* fzgx:end fn_1_ABE14 */

/* fzgx:begin fn_1_ABE88 */
#include "types.h"

struct fn_1_ABE88_Arg0 {
    u8 unk_0;
};




extern s32 CARDGetResultCode(s32);
extern s32 fn_8002C0A0(s32);


void fn_1_ABE88(fn_1_AAB98_Entry *arg0) {
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code: the typed body below compiles to the
     * same instructions but numbers fewer compiler temporaries, which renames later @N literals */
    (*(u32 *)((u8 *)((*(void **)((u8 *)(arg0) + 36))) + 4)) = CARDGetResultCode(((*(u8 *)(arg0))));
    (*(f32 *)((u8 *)(arg0) + 56)) = (f32) (s32) (fn_8002C0A0(((*(u8 *)(arg0)))) - (*(s32 *)((u8 *)(arg0) + 48))) / (u32) ((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 36))) + 12)) + 0x2000);
    if ((s32) (*(u32 *)((u8 *)((*(void **)((u8 *)(arg0) + 36))) + 4)) != -1) {
        (*((u8 *)(arg0) + 42)) = ((*((u8 *)(arg0) + 42)) & 0xFFFFFFFD);
        (*(s16 *)((u8 *)((*(void **)((u8 *)(arg0) + 36))) + 2)) = 0;
    }
#else
    arg0->unk_24->unk_4 = CARDGetResultCode(arg0->unk_0);
    arg0->unk_38 = (f32)(s32)(fn_8002C0A0(arg0->unk_0) - arg0->unk_30) / (u32)(arg0->unk_24->unk_C + 0x2000);
    if (arg0->unk_24->unk_4 != -1) {
        arg0->unk_2A &= ~2;
        arg0->unk_24->unk_2 = 0;
    }
#endif
}
/* fzgx:end fn_1_ABE88 */

/* fzgx:begin fn_1_ABF44 */
void fn_1_ABF44(fn_1_AAB98_Entry *arg) {
    u8 work[0x40];
    s32 value;
    const u8 *buf;
    s32 aligned;

    arg->unk_24->unk_2 = 300;
    strcpy(work, arg->unk_24->unk_98);
    strcat(work, lbl_1_data_3C7C4);
    value = CARDOpen(arg->unk_0, (const char *)work, &arg->unk_10);
    arg->unk_24->unk_4 = value;
    arg->unk_30 = fn_8002C0A0(arg->unk_0);
    arg->unk_38 = lbl_1_rodata_4CA8;
    arg->unk_2A |= 2;
    buf = (const u8 *)arg->unk_24->unk_94 + arg->unk_24->unk_8C->unk_44;
    aligned = (arg->unk_24->unk_8C->unk_48 + 0x1fff) & ~0x1fff;
    CARDWriteAsync(&arg->unk_10, buf, aligned, arg->unk_24->unk_8C->unk_44, NULL);
}
/* fzgx:end fn_1_ABF44 */

/* fzgx:begin fn_1_AC000 */



extern s32 CARDGetResultCode(s32);
extern s32 fn_8002C0A0(s32);

void fn_1_AC000(fn_1_AAB98_Entry *target) {
    f32 numerator;
    f32 denominator;
    f32 ratio;

    target->unk_24->unk_4 = CARDGetResultCode(target->unk_0);

    ratio = (((u32)target->unk_24->unk_8C->unk_48 + 0x1fff) & ~0x1fff);
    denominator = ((((u32)target->unk_24->unk_8C->unk_48 + 0x1fff) & ~0x1fff) + 0x4000);
    ratio = ratio / denominator;

    numerator = (s32)(fn_8002C0A0(target->unk_0) - target->unk_30);
    denominator = ((((u32)target->unk_24->unk_8C->unk_48 + 0x1fff) & ~0x1fff) + 0x2000);
    target->unk_38 = ratio * numerator / denominator;

    if (target->unk_24->unk_4 != -1 && target->unk_24->unk_4 != 0) {
        target->unk_2A = target->unk_2A & 0xfffffffd;
        target->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AC000 */

/* fzgx:begin fn_1_AC12C */
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);

extern void strcpy(void *dst, void *src);
extern void strcat(void *dst, void *src);
extern void fn_8002A74C(u16 value);
extern void fn_80008BEC(void *dst, s32 value, s32 size);
extern void fn_1_AA6D8(s32 arg0, u32 arg1, void *arg2);
extern void fn_1_A6840(u8 value);
extern void OSPanic(void *arg0, u32 arg1, ...);
extern void fn_1_F79C8(void);
extern void strncpy(void *arg0, void *arg1, int arg2);
extern uptr lbl_1_bss_7730C;

extern s32 fn_8002C0A0(s32 id);

// Initializes the request state, records the backing resource, and starts its transfer.
void fn_1_AC12C(fn_1_AAB98_Entry *request) {
    request->unk_24->unk_2 = 300;
    request->unk_30 = fn_8002C0A0(request->unk_0);
    CARDWriteAsync(&request->unk_10, request->unk_24->unk_94, 0x4000, 0, NULL);
}
/* fzgx:end fn_1_AC12C */

/* fzgx:begin fn_1_AD0A0 noprologue */
#include "types.h"
#include "dolphin/card.h"
#include "dolphin/card/CARDPriv.h"
#include "rel/main_rel/memcard_card.h"

extern f32 lbl_1_rodata_4CD0;
extern f64 lbl_1_rodata_4CB8;
extern s32 CARDGetStatus(s32, s32, CARDStat *);


void fn_1_AD0A0(fn_1_AAB98_Entry *arg0) {
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code: the typed body below compiles to the
     * same instructions but numbers fewer compiler temporaries, which renames later @N literals */
    u8 temp_r4;

    temp_r4 = *((u8 *)(arg0) + 44);
    if (temp_r4 < 0x7FU) {
        (*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 36))) + 4)) = CARDGetStatus((*(u8 *)(arg0)), temp_r4, (CARDStat *)((u8 *)((*(void **)((u8 *)(arg0) + 36))) + 0x20));
    }
    (*(f32 *)((u8 *)(arg0) + 56)) = ((*((u8 *)(arg0) + 44)) / lbl_1_rodata_4CD0);
    if ((*((u8 *)(arg0) + 44)) == 0x7E) {
        (*((u8 *)(arg0) + 42)) = ((*((u8 *)(arg0) + 42)) & 0xFFFFFFFD);
        (*(s16 *)((u8 *)((*(void **)((u8 *)(arg0) + 36))) + 2)) = 0;
    }
#else
    u8 temp_r4;

    temp_r4 = arg0->unk_2C;
    if (temp_r4 < 0x7FU) {
        arg0->unk_24->unk_4 = CARDGetStatus(arg0->unk_0, temp_r4, &arg0->unk_24->unk_20);
    }
    arg0->unk_38 = arg0->unk_2C / lbl_1_rodata_4CD0;
    if (arg0->unk_2C == 0x7E) {
        arg0->unk_2A = arg0->unk_2A & 0xFFFFFFFD;
        arg0->unk_24->unk_2 = 0;
    }
#endif
}
/* fzgx:end fn_1_AD0A0 */

/* fzgx:begin fn_1_AEC34 */
// Finalize the card operation and publish its completion state.
void fn_1_AEC34(MemcardRequest *request, fn_1_AAB98_Entry *operation) {
    if ((operation->unk_24->unk_8 & 0x20) == 0) {
        if (request->unk_8 != 0) {
            strncpy((u8 *)operation->unk_24->unk_94 + 0x24,
                        request->unk_8, 0x20);
        }
        fn_80008BA8((u8 *)operation->unk_24->unk_94 + 0x2060,
                    request->unk_C, operation->unk_24->unk_E4);
    }
    operation->unk_3 = 3;
    lbl_1_bss_77310 = 1;
    lbl_1_bss_7730C = 0;
}
/* fzgx:end fn_1_AEC34 */

/* fzgx:begin fn_1_B5258 noprologue */
#include "types.h"

extern void strcpy(char *destination, const char *source);
extern char *strstr(char *buffer, const char *source);
extern unsigned int strlen(const char *string);
extern char *strncpy(char *destination, const char *source, unsigned int count);
extern char *strcat(char *destination, const char *source);

void fn_1_B5258(char *destination, void *unused, const char *source, const char *suffix) {
    char buffer[0x400];
    char *prefix;
    unsigned int source_length;
    unsigned int prefix_length;

    strcpy(buffer, unused);
    prefix = strstr(buffer, source);
    if (prefix == 0) {
        strcpy(destination, buffer);
    } else {
        source_length = strlen(source);
        if (prefix != buffer) {
            prefix_length = (unsigned int)(prefix - buffer);
            strncpy(destination, buffer, prefix_length);
            destination[prefix_length] = 0;
        } else {
            destination[0] = 0;
        }
        strcat(destination, suffix);
        strcat(destination, prefix + source_length);
    }
}
/* fzgx:end fn_1_B5258 */

/* fzgx:begin fn_1_B7C6C noprologue */
#include "types.h"
#include "rel/main_rel/memcard_card.h"

extern u8 lbl_1_bss_718B1;

s32 fn_1_B7C6C(u32 arg0) {
    u32 index = arg0 & 0xff;
    switch (index) {
    case 0:
    case 1:
        return lbl_1_bss_716C8[index].unk_1;
    default:
        break;
    }

    if (lbl_1_bss_718B1 == 5) {
        return 0;
    }
    return lbl_1_bss_716C8[lbl_1_bss_718B1].unk_1;
}
/* fzgx:end fn_1_B7C6C */

/* fzgx:begin fn_1_B8170 noprologue */
#include "types.h"
#include "rel/main_rel/memcard_card.h"
#include "rel/main_rel/memcard.h"

extern const MemcardKind lbl_1_rodata_4AE0[6];
extern u8 lbl_1_data_3C7C4[216];
extern u8 lbl_1_data_3C89C[68];

extern void strcpy(void *dst, const void *src);
extern void strcat(void *dst, const void *src);
#include "dolphin/card.h"

static inline s32 wait_card(s32 card, void *work, CARDFileInfo *info) {
    s32 result;

    do {
        result = CARDOpen(card, (const char *)work, info);
    } while (result == -1);
    return result;
}

static inline s32 wait_write(CARDFileInfo *info) {
    s32 result;

    do {
        result = CARDClose(info);
    } while (result == -1);
    return result;
}

u32 fn_1_B8170(s32 card) {
    u8 work1[0x40];
    u8 work2[0x40];
    const char *table;
    u32 flags;
    fn_1_AAB98_Entry *entry;

    entry = &lbl_1_bss_716C8[card];
    table = lbl_1_rodata_4AE0[1].name;
    flags = 0;

    strcpy(work1, table);
    strcat(work1, lbl_1_data_3C7C4);
    if (wait_card(card, work1, &entry->unk_10) == 0) {
        wait_write(&entry->unk_10);
        flags |= 2;
    } else {
        strcpy(work2, table);
        strcat(work2, lbl_1_data_3C89C);
        if (wait_card(card, work2, &entry->unk_10) == 0) {
            wait_write(&entry->unk_10);
            flags |= 2;
        } else {
            flags &= ~2;
        }
    }

    table = lbl_1_rodata_4AE0[3].name;
    strcpy(work1, table);
    strcat(work1, lbl_1_data_3C7C4);
    if (wait_card(card, work1, &entry->unk_10) == 0) {
        wait_write(&entry->unk_10);
        flags |= 8;
    } else {
        strcpy(work2, table);
        strcat(work2, lbl_1_data_3C89C);
        if (wait_card(card, work2, &entry->unk_10) == 0) {
            wait_write(&entry->unk_10);
            flags |= 8;
        } else {
            flags &= ~8;
        }
    }
    return flags;
}
/* fzgx:end fn_1_B8170 */

/* fzgx:begin fn_1_BB974 noprologue */
#include "types.h"
#include "rel/main_rel/memcard_card.h"

typedef struct {
    u8 unk_0, unk_1, unk_2, unk_3, unk_4, unk_5, unk_6, unk_7;
} McFileKey;

extern McFileKey lbl_1_bss_7A39C[2][127];

// Sorts both cards' directory listings: type 2 files first, then type 4, then the rest;
// the type 2, 4 and 5 groups are each ordered by time.
void fn_1_BB974(void) {
    s32 i;
    s32 j;
    s32 count;
    s32 start;
    s32 n;
    s32 card;
    McFile *files;
    McFileKey *keys;
    McFile file1;
    McFile file5;
    McFile file4;
    McFile file3;
    McFile file2;
    McFileKey key1;
    McFileKey key5;
    McFileKey key4;
    McFileKey key3;
    McFileKey key2;

    for (card = 0; card < 2; card++) {
        files = lbl_1_bss_77380[card];
        keys = lbl_1_bss_7A39C[card];

        count = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].size != 0) {
                count++;
            }
        }

        /* type 2 files to the front */
        for (i = 0; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                if (files[i].type != 2 && files[j].type == 2) {
                    file1 = files[i];
                    files[i] = files[j];
                    files[j] = file1;
                    key1 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key1;
                }
            }
        }

        /* type 4 files right after them */
        start = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 2) {
                start++;
            }
        }
        for (i = start; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                if (files[i].type != 4 && files[j].type == 4) {
                    file2 = files[i];
                    files[i] = files[j];
                    files[j] = file2;
                    key2 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key2;
                }
            }
        }

        /* each group by time */
        start = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 2) {
                start++;
            }
        }
        for (i = 0; i < start - 1; i++) {
            for (j = i + 1; j < start; j++) {
                if (files[i].time > files[j].time) {
                    file3 = files[i];
                    files[i] = files[j];
                    files[j] = file3;
                    key3 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key3;
                }
            }
        }

        n = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 4) {
                n++;
            }
        }
        for (i = start; i < start + n - 1; i++) {
            for (j = i + 1; j < start + n; j++) {
                if (files[i].time > files[j].time) {
                    file4 = files[i];
                    files[i] = files[j];
                    files[j] = file4;
                    key4 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key4;
                }
            }
        }
        start += n;

        n = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 5) {
                n++;
            }
        }
        for (i = start; i < start + n - 1; i++) {
            for (j = i + 1; j < start + n; j++) {
                if (files[i].time > files[j].time) {
                    file5 = files[i];
                    files[i] = files[j];
                    files[j] = file5;
                    key5 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key5;
                }
            }
        }
    }
}
/* fzgx:end fn_1_BB974 */

/* fzgx:begin fn_1_BF520 */
#include "types.h"

struct fn_1_BF520_Arg4 {
    u32 unk_0;
};
struct fn_1_BF520_Copy88 { u32 a[22]; };
struct fn_1_BF520_lbl_1_rodata_4CB0 {
    f64 unk_0;
};
extern f32 lbl_1_rodata_4D18;
extern f32 lbl_1_rodata_5080;


#include "font.h"
#include "font_packet_tail.h"
extern const FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_50164(void *, f32, f32, f32, f32);

struct FzgxCopy_88 { u32 words[22]; FONT_PACKET_HOST_TAIL };
void fn_1_BF520(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4) {
    struct FzgxCopy_88 loc_8;

    loc_8 = *(const struct FzgxCopy_88 *)(&lbl_1_rodata_26F8);
    loc_8.words[0] = 0xC;
    loc_8.words[0xF] = *arg4;
    (*(f32 *)((u8 *)(&loc_8) + 12)) = lbl_1_rodata_5080;
    (*(f32 *)((u8 *)(&loc_8) + 4)) = arg0;
    (*(f32 *)((u8 *)(&loc_8) + 8)) = arg1;
    fn_1_50164((void *)&loc_8, arg2, arg3, (*(f32 *)(&lbl_1_rodata_4D18)), (*(f32 *)(&lbl_1_rodata_4D18)));
}
/* fzgx:end fn_1_BF520 */

/* fzgx:begin fn_1_C132C */
#include "rel/main_rel/card_request.h"
/* the request fn_1_C0510 dispatches (first is at 0x16 on the console; the buffer widens on LP64) */
typedef struct {
    u8 pad_0[8];
    CardRequestBuf buf;
    s8 type;
    s16 first;
} Fn1C132CObject;

void fn_1_C132C(Fn1C132CObject *object, u8 *data, void *unused2) {
    MemcardRequest local;

    fn_80008BEC(&local, 0, sizeof(local));
    local.unk_0 = data[1];
    local.unk_14 = (char *)(data + 2);
    fn_1_AA6D8(5, (u8)object->first, &local);
}
/* fzgx:end fn_1_C132C */

/* fzgx:begin fn_1_C23CC */
extern void fn_80008BA8(void *arg0, void *arg1, u32 arg2);

void fn_1_C23CC(void *base0, u32 stride0, u32 arg2, void *base1,
                u32 stride1, u32 count_add, u32 offset, u32 count) {
    s32 i;
    u32 size;
    u32 end;
    u32 p;

    i = count >> 2;
    size = (stride1 & 0x7FFFFFF) << 3;
    end = count + count_add;
    p = count;
    while (p < end) {
        fn_80008BA8((u8 *)base0 + (((offset + i * stride0) & 0x7FFFFFF) << 3),
                    (u8 *)base1 + (((i * stride1) & 0x7FFFFFF) << 3),
                    size);
        i++;
        p += 4;
    }
}
/* fzgx:end fn_1_C23CC */

/* fzgx:begin fn_1_C2454 */
#include "fzgx_run.h"

/* retail reaches these four objects as a run past lbl_1_bss_716C0 */
extern u8 lbl_1_bss_7ABBC[8];
extern u8 lbl_1_bss_7ABC4;
extern u32 lbl_1_bss_7ABC8;
extern u8 lbl_1_bss_7ABCC[84];

void fn_1_C2454(void) {
    u8 *state = &lbl_1_bss_716C0 + 0x10000;

    FZGX_RUN(state[-0x6b04], lbl_1_bss_7ABBC[0]) = 0;
    FZGX_RUN(state[-0x6afc], lbl_1_bss_7ABC4) = 0;
    fn_1_C36EC();
    FZGX_RUN(*(u32 *)(state - 0x6af8), lbl_1_bss_7ABC8) = 3;
    FZGX_RUN(state[-0x6af4], lbl_1_bss_7ABCC[0]) = 0;
}
/* fzgx:end fn_1_C2454 */

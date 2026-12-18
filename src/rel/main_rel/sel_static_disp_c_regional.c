/* Previously matched Japan/PAL units of sel_static_disp_c.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "fzgx_endian.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sel_static_disp.h"
#include "rel/main_rel/static_disp_record.h"
#include "font.h"

#if defined(__MWERKS__) || !defined(FZGX_SSDC_TYPES)
#ifndef __MWERKS__
#define FZGX_SSDC_TYPES
#endif
struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0x1C];
};

struct fn_1_13F8C4_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E43C {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E440 {
    u32 unk_0;
};

typedef struct {
    s16 indices[2];
    u8 pad8[4];
    u32 flags;
} Source;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;
#endif

extern void fn_1_14E9E4(int arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
#include "rel/main_rel/data/lbl_1_rodata_9B04.h"
extern sptr fn_1_12ADA0(void *arg0, void *arg1);
extern void fn_1_8019C(void *arg0);
#ifdef __MWERKS__
extern void fn_1_12A7C4(const char *src, char *dst, int size);
#else
extern s32 fn_1_12A7C4(const char *src, void *dst, u32 size);
#endif
extern u8 lbl_8015B200[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *arg0);
extern void fn_1_14D728(Source *source, StaticDispRecord *displays);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
#ifdef __MWERKS__
extern Fn1_14E9E4Entry *fn_1_14F608(int arg0);
#else
extern u8 *fn_1_14F608(int arg0);
#endif
extern void fn_80008BA8(void *arg0, void *arg1, u32 arg2);
extern u8 lbl_1_rodata_A18C[450 * sizeof(void *)];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
#include "rel/main_rel/data/lbl_1_rodata_AF9C.h"
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
#include "rel/main_rel/data/lbl_1_rodata_CB98.h"
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
#include "rel/main_rel/data/lbl_1_rodata_B884.h"
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];

/* fzgx:begin fn_1_14EEC4 */
typedef struct {
    uptr values[3][6];
} StaticDispTable;

void *fn_1_14EEC4(s16 index, void *obj, s16 subindex) {
    StaticDispTable table;

    table = *(StaticDispTable *)&lbl_1_rodata_B884;
    strcpy( obj, (const char *)(table.values[index][subindex]));
    return obj;
}
/* fzgx:end fn_1_14EEC4 */

/* fzgx:begin fn_1_14EF40 */
typedef struct {
    u8 pad[4];
    f32 value;
    u8 tail[8];
} Fn1_14EF40Value;


s16 fn_1_14EF40(int arg0, int arg1, int arg2) {
    Fn1_14EF40Value value;
    s16 accum;

    fn_1_14E9E4(arg0, &value);
    accum = value.value;
    fn_1_14E9E4(arg1, &value);
    accum = (accum + value.value);
    fn_1_14E9E4(arg2, &value);
    return (accum + value.value);
}
/* fzgx:end fn_1_14EF40 */

/* fzgx:begin fn_1_14F014 */
// fn_1_14F014: returns a constant.
int fn_1_14F014(void) {
    return 75;
}
/* fzgx:end fn_1_14F014 */

/* fzgx:begin fn_1_14F01C */
typedef struct {
    u8 unk0[2];
    s16 value;
    u8 unk4[12];
} fn_1_14F01C_Entry;

typedef struct {
    fn_1_14F01C_Entry entries[75];
} fn_1_14F01C_Table;

// Count entries in the static display table whose value matches the argument.
s16 fn_1_14F01C(s16 value) {
    fn_1_14F01C_Table table;
    s16 count;
    s16 i;

    table = *(fn_1_14F01C_Table *)lbl_1_rodata_B8D8;
    i = 0;
    count = 0;
    while (i < 75) {
        if (FZGX_BE16S_FIELD(table.entries[i].value) == value) {
            count++;
        }
        i++;
    }
    return count;
}
/* fzgx:end fn_1_14F01C */

/* fzgx:begin fn_1_14F090 */
typedef struct {
    u8 unk0[2];
    s16 value;
    u8 unk4[12];
} fn_1_14F090_Entry;

typedef struct {
    fn_1_14F090_Entry entries[75];
} fn_1_14F090_Table;

// Finds the index of the requested occurrence of a value in the static table.
s16 fn_1_14F090(s16 value, s16 occurrence) {
    fn_1_14F090_Table table;
    s16 i;
    s16 count;

    table = *(fn_1_14F090_Table *)lbl_1_rodata_BD88;
    i = 0;
    count = 0;
    while (i < 75) {
        if (FZGX_BE16S_FIELD(table.entries[i].value) == value) {
            if (count == occurrence) {
                return i;
            }
            count++;
        }
        i++;
    }
    return -1;
}
/* fzgx:end fn_1_14F090 */

/* fzgx:begin fn_1_14D5CC noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sel_static_disp.h"
#include "rel/main_rel/static_disp_record.h"
#include "font.h"
#include "rel/main_rel/data_str_at.h"

#ifndef __MWERKS__
/* The string block at lbl_1_data_43E78 is a run of separate retail objects (PAL and JP keep the USA offsets between them:
 * 0x1388 to lbl_1_data_45200, 0x2428 to lbl_1_data_462A0); FZGX_DATA_STR names the object each string lies in. */
FZGX_OWNER(lbl_1_data_451A8);
FZGX_OWNER(lbl_1_data_45200);
FZGX_OWNER(lbl_1_data_45204);
FZGX_OWNER(lbl_1_data_462A0);
FZGX_OWNER(lbl_1_data_462A4);
#endif

#if defined(__MWERKS__) || !defined(FZGX_SSDC_TYPES)
#ifndef __MWERKS__
#define FZGX_SSDC_TYPES
#endif
struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0x1C];
};

struct fn_1_13F8C4_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E43C {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E440 {
    u32 unk_0;
};

typedef struct {
    s16 indices[2];
    u8 pad8[4];
    u32 flags;
} Source;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;
#endif

extern void fn_1_14E9E4(int arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
#include "rel/main_rel/data/lbl_1_rodata_9B04.h"
extern sptr fn_1_12ADA0(void *arg0, void *arg1);
extern void fn_1_8019C(void *arg0);
#ifdef __MWERKS__
extern void fn_1_12A7C4(const char *src, char *dst, int size);
#else
extern s32 fn_1_12A7C4(const char *src, void *dst, u32 size);
#endif
extern u8 lbl_8015B200[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *arg0);
extern void fn_1_14D728(Source *source, StaticDispRecord *displays);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
#ifdef __MWERKS__
extern Fn1_14E9E4Entry *fn_1_14F608(int arg0);
#else
extern u8 *fn_1_14F608(int arg0);
#endif
extern void fn_80008BA8(void *arg0, void *arg1, u32 arg2);
extern u8 lbl_1_rodata_A18C[450 * sizeof(void *)];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
#include "rel/main_rel/data/lbl_1_rodata_AF9C.h"
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
#include "rel/main_rel/data/lbl_1_rodata_CB98.h"
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
#include "rel/main_rel/data/lbl_1_rodata_B884.h"
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];

// Keep sampling candidates until one satisfies the required and forbidden flags.
s16 fn_1_14D5CC(s16 arg0, u32 required_mask, u32 forbidden_mask) {
    s16 candidate_index;
    s32 random_value;

    do {
        lbl_801A63C0 = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
        random_value = (lbl_801A63C0 >> 16) & 0x7fff;
        candidate_index =
            fn_1_14F090(arg0, (random_value % fn_1_14F01C(arg0)));
        random_value = fn_1_14D6D8(candidate_index);
    } while ((required_mask & random_value) == 0 ||
             (forbidden_mask & fn_1_14D6D8(candidate_index)) != 0);

    return candidate_index;
}
/* fzgx:end fn_1_14D5CC */

/* fzgx:begin fn_1_14D670 noprologue */
s16 fn_1_14D670(void) {
    u32 value;
    s32 sample;
    s16 result;

    do {
        value = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
        lbl_801A63C0 = value;
        sample = (value >> 16) & 0x7fff;
        result = sample % 30;
    } while (result == 2 || (u16)(result - 4) <= 2);

    return result;
}
/* fzgx:end fn_1_14D670 */

/* fzgx:begin fn_1_14D6D8 noprologue */
typedef struct {
    u32 values[75];
} Table75;

u32 fn_1_14D6D8(s16 index) {
    Table75 values = *(Table75 *)lbl_1_rodata_99D8;

    return values.values[index];
}
/* fzgx:end fn_1_14D6D8 */

/* fzgx:begin fn_1_14D728 noprologue */
#include "rel/main_rel/fmi_swap.h"
typedef struct { uptr values[75]; } InitTable;

void fn_1_14D728(Source *source, StaticDispRecord *displays) {
    char * data = (((char *)&lbl_1_data_43E78));
    InitTable table;
    struct { StaticDispRecord * value; } current;
    Source * base;
    struct { s16 * value; } index_ptr;
    s16 group;

#ifndef __MWERKS__
    if (source == NULL || displays == NULL) {  /* host only: a NULL source or record set */
        return;
    }
#endif
    table = *(InitTable *)&lbl_1_rodata_9B04;
    base = source;
    index_ptr.value = source->indices;
    current.value = displays;

    for (group = 0; group < 3u; group++) {
        s16 index = *index_ptr.value;
        current.value->index = index;
        if (index != -1) {
            s16 slot;
            s16 pos;
            for (pos = 0; pos < strlen((char *)((table.values)[index])); pos++) {
                u8 *p = (u8 *)((table.values)[index]);
                u8 c = ((p)[pos]);
                p[pos] = (c == -1) ? -1 : (((((u8 *)&lbl_8015B200)))[c]);
            }
            for (slot = 0; slot < 4; slot++) {
                if (current.value->handle[slot] == 0 && (base->flags & (1 << slot)) != 0) {
                    char buffer[0x20];
                    if (slot == 0)
                        sprintf(buffer, FZGX_DATA_STR(data, 0x1338, lbl_1_data_451A8, 0x8), ((table.values)[index]), slot);
                    else
                        sprintf(buffer, FZGX_DATA_STR(data, 0x1348, lbl_1_data_451A8, 0x18), ((table.values)[index]), slot + 1);
                    current.value->handle[slot] = ((void *)fn_1_12ADA0( (void *)(char *)(buffer), current.value->object));
                    fn_1_8019C(((slot)[current.value->handle]));
                }
            }
            {
                char buffer[0x20];
                sprintf(buffer, FZGX_DATA_STR(data, 0x135c, lbl_1_data_451A8, 0x2c), ((table.values)[index]));
                fn_1_12A7C4(buffer, current.value->text, 0x320);
                FZGX_FMI_SWAP(current.value->text);
            }
        }
        index_ptr.value++;
        current.value = (StaticDispRecord *)((u8 *)current.value + sizeof(StaticDispRecord));
    }
}
/* fzgx:end fn_1_14D728 */

/* fzgx:begin fn_1_14D8DC noprologue */
void fn_1_14D8DC(u8 *arg0, u8 *arg1, s16 arg2) {
    u8 *data;
    u8 *p1;
    u8 *p0;
    s16 i;

    data = lbl_1_data_43E78;
    if (lbl_1_bss_6D82C == 0) {
        fn_1_12AB38(FZGX_DATA_STR(data, 0x136c, lbl_1_data_451A8, 0x3c));
        lbl_1_bss_6D82C = (uptr)fn_1_D3884(FZGX_DATA_STR(data, 0x1378, lbl_1_data_451A8, 0x48));
        fn_1_12AB38(FZGX_DATA_STR(data, 0x1388, lbl_1_data_45200, 0));
    }

    fn_1_12AB38(FZGX_DATA_STR(data, 0x138c, lbl_1_data_45204, 0));

    p1 = arg1;
    p0 = arg0;
    for (i = 0; i < arg2; i++) {
        fn_1_14D728( (Source *)(p0), (StaticDispRecord *)(p1));
        p1 += sizeof(StaticDispSet);
        p0 += 0x10;
    }

    fn_1_12AB38(FZGX_DATA_STR(data, 0x1388, lbl_1_data_45200, 0));
}
/* fzgx:end fn_1_14D8DC */

/* fzgx:begin fn_1_14E2DC noprologue */
#include "types.h"
#include "mmu_addr.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "rel/main_rel/static_disp_record.h"
#include "font.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/car_test.h"



typedef float f32;


typedef unsigned char u8;

#if defined(__MWERKS__) || !defined(FZGX_SSDC_TYPES)
#ifndef __MWERKS__
#define FZGX_SSDC_TYPES
#endif
struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0x1C];
};

struct fn_1_13F8C4_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E43C {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E440 {
    u32 unk_0;
};

typedef struct {
    s16 indices[2];
    u8 pad8[4];
    u32 flags;
} Source;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;
#endif

typedef unsigned short u16;

#if defined(__MWERKS__) || !defined(FZGX_SSDC_FONT_TYPES)
#ifndef __MWERKS__
#define FZGX_SSDC_FONT_TYPES
#endif
typedef struct {
u32 value;
} Val;

typedef struct {
u8 pad8[8];
Val *value;
} Ref;

typedef struct CompareEntry {
    s16 index;
    f32 value;
} CompareEntry;

typedef struct fn_1_14DEC8_FontVertex {
f32 x, y, z;
} fn_1_14DEC8_FontVertex;

typedef struct fn_1_14DEC8_FontDrawPacket fn_1_14DEC8_FontDrawPacket;

struct fn_1_14DEC8_FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
fn_1_14DEC8_FontDrawPacket* secondary;
void (*vertex_callback)(fn_1_14DEC8_FontDrawPacket* packet, fn_1_14DEC8_FontVertex* vertices);
u32 unk_54;
};

struct Names {
	u8 *p[75];
};

typedef struct fn_1_14DEC8_2_FontVertex {
f32 x, y, z;
} fn_1_14DEC8_2_FontVertex;

typedef struct fn_1_14DEC8_2_FontDrawPacket fn_1_14DEC8_2_FontDrawPacket;

struct fn_1_14DEC8_2_FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
fn_1_14DEC8_2_FontDrawPacket* secondary;
void (*vertex_callback)(fn_1_14DEC8_2_FontDrawPacket* packet, fn_1_14DEC8_2_FontVertex* vertices);
u32 unk_54;
};
#endif

extern void fn_1_14E9E4(int arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
#include "rel/main_rel/data/lbl_1_rodata_9B04.h"
extern sptr fn_1_12ADA0(void *arg0, void *arg1);
extern void fn_1_8019C(void *arg0);
extern s32 fn_1_12A7C4(const char *arg0, void *arg1, u32 arg2);
extern u8 lbl_8015B200[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *name);
extern void fn_1_14D728(Source *source, StaticDispRecord *displays);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
extern u8 *fn_1_14F608(int arg0);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u8 lbl_1_rodata_A18C[450 * sizeof(void *)];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
#include "rel/main_rel/data/lbl_1_rodata_AF9C.h"
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
#include "rel/main_rel/data/lbl_1_rodata_CB98.h"
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
#include "rel/main_rel/data/lbl_1_rodata_B884.h"
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];
extern const f32 lbl_1_rodata_9C30;
extern void fn_1_55FF0(f32 scale);
extern void fn_80072558(void);
extern void fn_1_151C3C(s16 index, s16 row);
extern void fn_1_556B8(void *value);
extern void fn_1_55210(void *value);
extern void fn_1_151C78(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern char * fn_1_14EA74(s16, char *, s16);
#include "rel/main_rel/data/lbl_1_rodata_A894.h"

/* the part record's model pointer chain (+0x344, +0x8, +0x0), as fn_1_14DEC8 and fn_1_14E09C read it */
typedef struct {
    u32 value;
} fn_1_14E2DC_Val;
typedef struct {
    u8 pad_0[0x8];
    fn_1_14E2DC_Val *value;
} fn_1_14E2DC_Ref;

/* fn_1_14DEC8 (the body), inlined with arg4 = 0, its two searches for the record + STATIC_DISP_POINT_A / + STATIC_DISP_POINT_B written out */
static inline void fn_1_14E2DC_body(void *arg0, void **arg1, void **arg2, s16 arg3, f32 arg5) {
    StaticDispRecord *obj;
    s16 *entry;
    void *r;
    s16 *p;
    s16 *p1;
    s16 j;
    s16 i;
    void *r1;
    int same;
    void *value;

    same = lbl_1_rodata_9C30 == arg5;
    if (!same) {
        fn_1_55FF0(arg5);
    }
    entry = arg0;
    obj = (StaticDispRecord *)((u8 *)arg0 + arg3 * sizeof(void *));
    for (i = 0; (u32)i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            value = (void *)FZGX_MMU_ADDR(((fn_1_14E2DC_Ref *)obj->handle[0])->value->value);
            if (value != 0) {
                fn_80072558();
                fn_1_151C3C(0, *(s16 *)((u8 *)arg0 + i * sizeof(StaticDispRecord)));
                if (same) {
                    fn_1_556B8(value);
                } else {
                    fn_1_55210(value);
                }
                fn_1_151C78();
                r1 = 0;
                p1 = arg0;
                for (j = 0; (u32)j < 3; j++) {
                    if (fn_1_14F344(*p1) == 0) {
                        r1 = (u8 *)arg0 + j * sizeof(StaticDispRecord) + STATIC_DISP_POINT_A;
                        break;
                    }
                    p1 = (s16 *)((u8 *)p1 + sizeof(StaticDispRecord));
                }
                *arg1 = r1;
                r = 0;
                j = 0;
                p = arg0;
                for (; (u32)j < 3; j++) {
                    if (fn_1_14F344(*p) == 0) {
                        r = (u8 *)arg0 + j * sizeof(StaticDispRecord) + STATIC_DISP_POINT_B;
                        break;
                    }
                    p = (s16 *)((u8 *)p + sizeof(StaticDispRecord));
                }
                *arg2 = r;
                break;
            }
        }
        entry = (s16 *)((u8 *)entry + sizeof(StaticDispRecord));
        obj = (StaticDispRecord *)((u8 *)obj + sizeof(StaticDispRecord));
    }
}

/* opt_lifetimes off (as fn_1_13A460 and fn_1_13D460 in this file): retail reuses the body loop's registers in the
 * two searches. The cockpit (kind 1) and booster (kind 2) draws of fn_1_14E09C and fn_1_14E1E0 are written out;
 * the booster loop steps slot itself, as retail steps r31 */
#pragma opt_lifetimes off
void fn_1_14E2DC(void *parts, s16 index, f32 alpha) {
    void *cockpit_point = 0;
    void *booster_point = 0;
    s16 *entry;
    StaticDispRecord *slot;
    StaticDispRecord *obj;
    void *value;
    int same;
    s16 i;

#ifndef __MWERKS__
    if (parts == NULL) {  /* host only: a NULL part set (Car::unk_3A0 is NULL unless the 0x04000000 flag is set) */
        return;
    }
#endif
    fn_1_14E2DC_body(parts, &cockpit_point, &booster_point, index, alpha);
    slot = (StaticDispRecord *)((u8 *)parts + index * sizeof(void *));
    lbl_8006DAEC();
    same = lbl_1_rodata_9C30 == alpha;
    if (cockpit_point != 0) {
        if (!same) {
            fn_1_55FF0(alpha);
        }
        entry = parts;
        obj = slot;
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 1) {
                value = (void *)FZGX_MMU_ADDR(((fn_1_14E2DC_Ref *)obj->handle[0])->value->value);
                if (value != 0) {
                    lbl_8006E0A4(cockpit_point);
                    fn_80072558();
                    fn_1_151C3C(1, *entry);
                    if (same) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + sizeof(StaticDispRecord));
            obj = (StaticDispRecord *)((u8 *)obj + sizeof(StaticDispRecord));
        }
    }
    lbl_8006DBE4();
    same = lbl_1_rodata_9C30 == alpha;
    if (booster_point != 0) {
        if (!same) {
            fn_1_55FF0(alpha);
        }
        entry = parts;
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 2) {
                value = (void *)FZGX_MMU_ADDR(((fn_1_14E2DC_Ref *)slot->handle[0])->value->value);
                if (value != 0) {
                    lbl_8006E0A4(booster_point);
                    fn_80072558();
                    fn_1_151C3C(2, *entry);
                    if (same) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + sizeof(StaticDispRecord));
            slot = (StaticDispRecord *)((u8 *)slot + sizeof(StaticDispRecord));
        }
    }
    lbl_8006DC20();
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_14E2DC */

/* fzgx:begin fn_1_14E5E4 noprologue */
#pragma opt_lifetimes off

/* Returns base + i * sizeof(StaticDispRecord) + off for the first of three entries whose kind is 0. */
static inline void *fn_1_14E5E4_find(void *base, int off) {
    s16 i;
    s16 *entry = base;
    void *r = 0;
    for (i = 0; i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            r = (u8 *)base + i * sizeof(StaticDispRecord) + off;
            break;
        }
        entry = ((s16 *)((u8 *)entry + sizeof(StaticDispRecord)));
    }
    return r;
}

static inline void *fn_1_14E5E4_find2(void *base, int off) {
    s16 i;
    s16 *entry;
    void *r = 0;
    i = 0;
    entry = base;
    for (; i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            r = (u8 *)base + i * sizeof(StaticDispRecord) + off;
            break;
        }
        entry = ((s16 *)((u8 *)entry + sizeof(StaticDispRecord)));
    }
    return r;
}

/* Same-TU siblings fn_1_14DEC8 / fn_1_14E09C (and its kind-2 twin), inlined here by retail. */
static inline void drawKind0(void *arg0, void **arg1, void **argB, s16 arg3, int arg4, f32 arg5) {
    StaticDispRecord *obj;
    s16 *entry;
    s16 i;
    int same;
    void *value;
    void *second;

    second = *argB;
    same = lbl_1_rodata_9C30 == arg5;
    if (!same) {
        fn_1_55FF0(arg5);
    }

    i = 0;
    entry = arg0;
    obj = (StaticDispRecord *)((u8 *)arg0 + arg3 * sizeof(void *));
    for (; (u32)i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            value = (void *)FZGX_MMU_ADDR(((Ref *)obj->handle[0])->value->value);
            if (value != 0) {
                fn_80072558();
                fn_1_151C3C(0, *(s16 *)((u8 *)arg0 + i * sizeof(StaticDispRecord)));
                if (same || arg4 != 0) {
                    fn_1_556B8(value);
                } else {
                    fn_1_55210(value);
                }
                fn_1_151C78();
                value = 0;
                second = arg0;
                for (i = 0; (u32)i < 3; i++) {
                    if (fn_1_14F344(*(s16 *)second) == 0) {
                        value = (u8 *)arg0 + i * sizeof(StaticDispRecord) + STATIC_DISP_POINT_A;
                        break;
                    }
                    second = (u8 *)second + sizeof(StaticDispRecord);
                }
                second = 0;
                *arg1 = value;
                i = 0;
                value = arg0;
                for (; (u32)i < 3; i++) {
                    if (fn_1_14F344(*(s16 *)value) == 0) {
                        second = (u8 *)arg0 + i * sizeof(StaticDispRecord) + STATIC_DISP_POINT_B;
                        break;
                    }
                    value = (u8 *)value + sizeof(StaticDispRecord);
                }
                break;
            }
        }
        entry = (s16 *)((u8 *)entry + sizeof(StaticDispRecord));
        obj = (StaticDispRecord *)((u8 *)obj + sizeof(StaticDispRecord));
    }
    *argB = second;
}

static inline void drawKinds(void *arg0, void *arg1, void *argB, s16 arg2, int arg3, f32 arg4) {
    s16 i;
    void *value;
    StaticDispRecord *obj;
    StaticDispRecord *obj2;
    s16 *entry;
    int same;

    same = lbl_1_rodata_9C30 == arg4;
    if (arg1 != 0) {
        if (!same) {
            fn_1_55FF0(arg4);
        }

        entry = arg0;
        obj = (StaticDispRecord *)((u8 *)arg0 + arg2 * sizeof(void *));
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 1) {
                value = (void *)FZGX_MMU_ADDR(((Ref *)obj->handle[0])->value->value);
                if (value != 0) {
                    lbl_8006E0A4(arg1);
                    fn_80072558();
                    fn_1_151C3C(1, *entry);
                    if (same || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + sizeof(StaticDispRecord));
            obj = (StaticDispRecord *)((u8 *)obj + sizeof(StaticDispRecord));
        }
    }
    lbl_8006DBE4();
    same = lbl_1_rodata_9C30 == arg4;
    if (argB != 0) {
        if (!same) {
            fn_1_55FF0(arg4);
        }

        entry = arg0;
        obj2 = (StaticDispRecord *)((u8 *)arg0 + arg2 * sizeof(void *));
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 2) {
                value = (void *)FZGX_MMU_ADDR(((Ref *)obj2->handle[0])->value->value);
                if (value != 0) {
                    lbl_8006E0A4(argB);
                    fn_80072558();
                    fn_1_151C3C(2, *entry);
                    if (same || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + sizeof(StaticDispRecord));
            obj2 = (StaticDispRecord *)((u8 *)obj2 + sizeof(StaticDispRecord));
        }
    }
}

void fn_1_14E5E4(void *arg0, s16 arg1, f32 arg2) {
    void *a;
    void *b;

    a = 0;
    b = 0;
    drawKind0(arg0, &a, &b, arg1, 1, arg2);
    lbl_8006DAEC();
    drawKinds(arg0, a, b, arg1, 1, arg2);
    lbl_8006DC20();
}
/* fzgx:end fn_1_14E5E4 */

/* fzgx:begin fn_1_14E8A4 noprologue */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "rel/main_rel/static_disp_record.h"
#include "font.h"
#include "rel/main_rel/data_str_at.h"

#ifndef __MWERKS__
/* The string block at lbl_1_data_43E78 is a run of separate retail objects (PAL and JP keep the USA offsets between them:
 * 0x1388 to lbl_1_data_45200, 0x2428 to lbl_1_data_462A0); FZGX_DATA_STR names the object each string lies in. */
FZGX_OWNER(lbl_1_data_451A8);
FZGX_OWNER(lbl_1_data_45200);
FZGX_OWNER(lbl_1_data_45204);
FZGX_OWNER(lbl_1_data_462A0);
FZGX_OWNER(lbl_1_data_462A4);
#endif
#include "rel/main_rel/game.h"
#include "rel/main_rel/car_test.h"



typedef float f32;


typedef unsigned char u8;

#if defined(__MWERKS__) || !defined(FZGX_SSDC_TYPES)
#ifndef __MWERKS__
#define FZGX_SSDC_TYPES
#endif
struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0x1C];
};

struct fn_1_13F8C4_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E43C {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E440 {
    u32 unk_0;
};

typedef struct {
    s16 indices[2];
    u8 pad8[4];
    u32 flags;
} Source;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;
#endif

typedef unsigned short u16;

#if defined(__MWERKS__) || !defined(FZGX_SSDC_FONT_TYPES)
#ifndef __MWERKS__
#define FZGX_SSDC_FONT_TYPES
#endif
typedef struct {
u32 value;
} Val;

typedef struct {
u8 pad8[8];
Val *value;
} Ref;

typedef struct CompareEntry {
    s16 index;
    f32 value;
} CompareEntry;

typedef struct fn_1_14DEC8_FontVertex {
f32 x, y, z;
} fn_1_14DEC8_FontVertex;

typedef struct fn_1_14DEC8_FontDrawPacket fn_1_14DEC8_FontDrawPacket;

struct fn_1_14DEC8_FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
fn_1_14DEC8_FontDrawPacket* secondary;
void (*vertex_callback)(fn_1_14DEC8_FontDrawPacket* packet, fn_1_14DEC8_FontVertex* vertices);
u32 unk_54;
};

struct Names {
	u8 *p[75];
};

typedef struct fn_1_14DEC8_2_FontVertex {
f32 x, y, z;
} fn_1_14DEC8_2_FontVertex;

typedef struct fn_1_14DEC8_2_FontDrawPacket fn_1_14DEC8_2_FontDrawPacket;

struct fn_1_14DEC8_2_FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
fn_1_14DEC8_2_FontDrawPacket* secondary;
void (*vertex_callback)(fn_1_14DEC8_2_FontDrawPacket* packet, fn_1_14DEC8_2_FontVertex* vertices);
u32 unk_54;
};
#endif

extern void fn_1_14E9E4(int arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
#include "rel/main_rel/data/lbl_1_rodata_9B04.h"
extern sptr fn_1_12ADA0(void *arg0, void *arg1);
extern void fn_1_8019C(void *arg0);
extern s32 fn_1_12A7C4(const char *arg0, void *arg1, u32 arg2);
extern u8 lbl_8015B200[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *name);
extern void fn_1_14D728(Source *source, StaticDispRecord *displays);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
extern u8 *fn_1_14F608(int arg0);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u8 lbl_1_rodata_A18C[450 * sizeof(void *)];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
#include "rel/main_rel/data/lbl_1_rodata_AF9C.h"
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
#include "rel/main_rel/data/lbl_1_rodata_CB98.h"
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
#include "rel/main_rel/data/lbl_1_rodata_B884.h"
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];
extern const f32 lbl_1_rodata_9C30;
extern void fn_1_55FF0(f32 scale);
extern void fn_80072558(void);
extern void fn_1_151C3C(s16 index, s16 row);
extern void fn_1_556B8(void *value);
extern void fn_1_55210(void *value);
extern void fn_1_151C78(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern char * fn_1_14EA74(s16, char *, s16);
#include "rel/main_rel/data/lbl_1_rodata_A894.h"

typedef struct {
    s16 value;
    s16 sort_key;
} Fn1_14E8A4Entry;

int fn_1_14E8A4(const Fn1_14E8A4Entry *arg0, const Fn1_14E8A4Entry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg0->sort_key - arg1->sort_key;
}
/* fzgx:end fn_1_14E8A4 */

/* fzgx:begin fn_1_14E8CC noprologue */
typedef struct {
    s16 value;
    u8 pad[8];
    s16 sort_key;
} Fn1_14E8CCEntry;

int fn_1_14E8CC(const Fn1_14E8CCEntry *arg0, const Fn1_14E8CCEntry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg0->sort_key - arg1->sort_key;
}
/* fzgx:end fn_1_14E8CC */

/* fzgx:begin fn_1_14E8F4 noprologue */
typedef struct {
    s16 value;
    u8 padding[8];
    s16 sort_key;
} Fn1_14E8F4Entry;

int fn_1_14E8F4(const Fn1_14E8F4Entry *arg0, const Fn1_14E8F4Entry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg1->sort_key - arg0->sort_key;
}
/* fzgx:end fn_1_14E8F4 */

/* fzgx:begin fn_1_14E91C noprologue */
typedef struct {
    s16 value;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 sort_key;
} Fn1_14E91CEntry;

int fn_1_14E91C(const Fn1_14E91CEntry *arg0, const Fn1_14E91CEntry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg0->sort_key - arg1->sort_key;
}
/* fzgx:end fn_1_14E91C */

/* fzgx:begin fn_1_14E944 noprologue */
typedef struct {
    s16 value;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 sort_key;
} Fn1_14E944Entry;

int fn_1_14E944(const Fn1_14E944Entry *arg0, const Fn1_14E944Entry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg1->sort_key - arg0->sort_key;
}
/* fzgx:end fn_1_14E944 */

/* fzgx:begin fn_1_14E96C noprologue */
s32 fn_1_14E96C(const CompareEntry *a, const CompareEntry *b)
{
    if (a->value == b->value) {
        return a->index - b->index;
    }
    return (a->value - b->value);
}
/* fzgx:end fn_1_14E96C */

/* fzgx:begin fn_1_14E9A8 noprologue */
s32 fn_1_14E9A8(const CompareEntry *a, const CompareEntry *b)
{
    if (a->value == b->value) {
        return a->index - b->index;
    }
    return (b->value - a->value);
}
/* fzgx:end fn_1_14E9A8 */

/* fzgx:begin fn_1_14E9E4 noprologue */
typedef struct {
    Fn1_14E9E4Entry entries[75];
} Fn1_14E9E4Blob;


void fn_1_14E9E4(int arg0, void *arg1) {
    Fn1_14E9E4Blob buf;

    buf = *(Fn1_14E9E4Blob *)lbl_1_rodata_9CDC;
    buf.entries[(s16)arg0].value = ((Fn1_14E9E4Entry *)fn_1_14F608(arg0))->value;
    fn_80008BA8( (void *)((uptr)(arg1)), (void *)((uptr)(&buf.entries[(s16)arg0])), 16);
}
/* fzgx:end fn_1_14E9E4 */

/* fzgx:begin fn_1_14EA74 noprologue */
typedef struct {
    u8 bytes[450 * sizeof(void *)];
} Fn1_14EA74Blob;


char * fn_1_14EA74(s16 arg0, char *arg1, s16 arg2) {
    char first[0x40];
    u8 second[0x40];
    Fn1_14EA74Blob local;
    const char *data;
    u8 *base;
    s32 index;

    data = (((char *)&lbl_1_data_43E78));
    local = *(const Fn1_14EA74Blob *)lbl_1_rodata_A18C;
    base = local.bytes;
    index = arg0 * (6 * sizeof(void *)) + arg2 * sizeof(void *);
    if ((s16)fn_1_14FE48(*(void **)(base + index), (void *)(FZGX_DATA_STR(data, 0x2428, lbl_1_data_462A0, 0x0))) < 2) {
        sprintf(arg1, FZGX_DATA_STR(data, 0x242c, lbl_1_data_462A4, 0),
                fn_1_14FDAC(*(void **)(base + index), (void *)(FZGX_DATA_STR(data, 0x2428, lbl_1_data_462A0, 0x0)), 0, first));
    } else {
        if (fn_1_14F344(arg0) == 0) {
            fn_1_14FDAC(*(void **)(base + index), (void *)(FZGX_DATA_STR(data, 0x2428, lbl_1_data_462A0, 0x0)), 0, first);
            fn_1_14FDAC(*(void **)(base + index), (void *)(FZGX_DATA_STR(data, 0x2428, lbl_1_data_462A0, 0x0)), 1, second);
            if (second[0] == 0x2d) {
                sprintf(arg1, FZGX_DATA_STR(data, 0x2430, lbl_1_data_462A4, 0x4), first, second);
            } else {
                sprintf(arg1, FZGX_DATA_STR(data, 0x2438, lbl_1_data_462A4, 0xc), first, second);
            }
        }
        sprintf(arg1, FZGX_DATA_STR(data, 0x2438, lbl_1_data_462A4, 0xc),
                fn_1_14FDAC(*(void **)(base + index), (void *)(FZGX_DATA_STR(data, 0x2428, lbl_1_data_462A0, 0x0)), 0, first),
                fn_1_14FDAC(*(void **)(base + index), (void *)(FZGX_DATA_STR(data, 0x2428, lbl_1_data_462A0, 0x0)), 1, second));
    }
    return arg1;
}
/* fzgx:end fn_1_14EA74 */

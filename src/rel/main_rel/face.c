#include "version.h"
#include "types.h"
#include "rel_module.h"
#include "rel/main_rel/globals.h"
#define lbl_1_bss_7ACD8 _face_h_lbl_1_bss_7ACD8
#include "rel/main_rel/face.h"
#include "fzgx_interior.h"
#include "fzgx_layout.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/data_str_at.h"

#ifndef __MWERKS__
FZGX_OWNER(lbl_1_data_3D928);
FZGX_OWNER(lbl_1_data_3DA2C);
#endif
#undef lbl_1_bss_7ACD8
typedef struct { Obj_1_bss_7ACD8_Target *entries; void **list4; void **list8; u8 countC; u8 countD; u8 padE[2]; s32 unk10; } FaceMgrGlobal;
extern FaceMgrGlobal lbl_1_bss_7ACD8;

extern u32 lbl_801A6410;
extern u8 lbl_1_data_3D670[];
extern char *lbl_1_data_20D1C[];
extern u32 lbl_1_bss_7ACEC;
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: casting the pointer result renumbers MWCC's @N literals */
extern u32 fn_1_45D0(u32, u32, void*, u32);
#define FACE_ALLOC(size, line) fn_1_45D0(lbl_801A6410, size, lbl_1_data_3DA2C, line)
#else
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
#define FACE_ALLOC(size, line) ((uptr)fn_1_45D0(lbl_801A6410, size, (const char *)lbl_1_data_3DA2C, line))
#endif
extern int fn_80008F88(void *start, void *end);
extern void fn_80009064(u32);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_D2F50(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_D2F84(void);
extern s16 fn_1_3F0C8(void);
extern u32 fn_1_864E8(s32 value);
extern void OSPanic(char*, ...);
extern u8 fn_1_86810(u32);
extern void qsort(void*, u32, u32, void*);
extern s32 fn_1_D2E18(u8*, u8*);
extern uptr lbl_1_bss_7AD00;
extern uptr lbl_1_bss_7AD04;
extern uptr lbl_1_bss_7AD08[7];
extern uptr lbl_1_bss_7AD24[9];
extern u32 lbl_801A6CE0;
extern uptr lbl_801A6CFC;
extern void* fn_1_48E8(u32, u32);
extern int OSLink(void *newModule, void *bss);
extern void OSReport(const char*, ...);
extern u32 fn_80008E84(u32);
extern void *lbl_1_bss_7ACF8[2];
extern void strcpy(void *, const void *);
extern void strcat(void *, const void *);

/* fzgx:begin fn_1_D123C */
#include "game/main_rel/car_types.h"
#include "fzgx_endian.h"
#include "rel/main_rel/loadfile.h"

extern void DCInvalidateRange(void *addr, u32 nBytes);
extern s16 fn_1_12C7B8(s16 arg);
extern u32 fn_1_12C930(u32);
extern s8 fn_1_86690(s8 index);
extern void *fn_1_868C0(s8 index);
extern void fn_80006E10(const char *path);
extern void *fn_80071100(void *arg0, void *arg1, void *arg2);
extern int sprintf(char *s, const char *format, ...);
extern u8 lbl_1_bss_9C[12];

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
uptr fn_1_D1780__fzgx_obj_lbl_1_bss_7ACD8;
u32 lbl_1_bss_7ACDC;
u32 lbl_1_bss_7ACE0;
u8 fn_1_D1780__lbl_1_bss_7ACE0__fzgx_offset_4;
u8 fn_1_D1780__fzgx_obj_lbl_1_bss_7ACE5;
u16 fn_1_D1780__fzgx_pool_lbl_1_bss_7ACD8_gap_7ACE6;
u32 fn_1_D1780__fzgx_obj_lbl_1_bss_7ACE8;
#else
/* Outside MWCC lbl_1_bss_7ACD8 is one FaceMgrGlobal (see its data unit); the retail objects
   7ACDC..7ACE8 are its members. */
#define fn_1_D1780__fzgx_obj_lbl_1_bss_7ACD8 (*(uptr *)&lbl_1_bss_7ACD8.entries)
#define lbl_1_bss_7ACDC (*(uptr *)&lbl_1_bss_7ACD8.list4)
#define lbl_1_bss_7ACE0 (*(uptr *)&lbl_1_bss_7ACD8.list8)
#define fn_1_D1780__lbl_1_bss_7ACE0__fzgx_offset_4 lbl_1_bss_7ACD8.countC
#define fn_1_D1780__fzgx_obj_lbl_1_bss_7ACE5 lbl_1_bss_7ACD8.countD
#define lbl_1_bss_7ACE5 lbl_1_bss_7ACD8.countD
#define fn_1_D1780__fzgx_pool_lbl_1_bss_7ACD8_gap_7ACE6 (*(u16 *)lbl_1_bss_7ACD8.padE)
#define fn_1_D1780__fzgx_obj_lbl_1_bss_7ACE8 (*(u32 *)&lbl_1_bss_7ACD8.unk10)
#define lbl_1_bss_7ACE8 (*(u32 *)&lbl_1_bss_7ACD8.unk10)
#endif

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_D1780__fzgx_obj_lbl_1_bss_7ACD8;
    s = *(u8 *)&lbl_1_bss_7ACDC;
    s = *(u8 *)&lbl_1_bss_7ACE0;
    s = fn_1_D1780__lbl_1_bss_7ACE0__fzgx_offset_4;
    s = fn_1_D1780__fzgx_obj_lbl_1_bss_7ACE5;
    s = *(u8 *)&fn_1_D1780__fzgx_pool_lbl_1_bss_7ACD8_gap_7ACE6;
    s = *(u8 *)&fn_1_D1780__fzgx_obj_lbl_1_bss_7ACE8;
}
#pragma section code_type ".text"
/* avload.c's TexFile: texture count, the texture headers after it, the file, owned-storage flag. */
typedef struct FaceTexFile { u32 count; void *headers; u8 *file; u32 owned; } FaceTexFile;
/* The model table fn_80071100 fills (avdisp_tail.c's fn_80078DA8_out): its flag word follows the pointer at +8, so it is at
   0x10 under MWCC but 0x14 on LP64, where fn_800711A8 reads it (an owned-flag left set leaks the block). */
typedef struct FaceModelTable { u32 count; u32 unk_4; void *entries; u32 unk_C; u32 flags; } FaceModelTable;

s32 fn_1_D123C(u8 arg0) {
    u8 *base = (u8 *)&lbl_1_data_3D670;
    char buf[0x78];
    LoadFile res;
    s32 sid;
    void *ptr;
    s16 f;
    uptr v4;
    u8 v1;
    u8 v5;
    FaceTexFile *entry;
    u32 *aligned;
    u32 size;
    u32 *aligned2;
    u32 size2;
    u32 *entry2;

    fn_80006E10((const char *)FZGX_DATA_STR(base, 0x2BC, lbl_1_data_3D928, 0x4));
    sid = (s8)arg0;
    v1 = fn_1_12C7B8(fn_1_86690(sid));
    ptr = fn_1_868C0(sid);
#ifndef __MWERKS__
    if (ptr == NULL) {  /* host only: no car table, or a seat past the count; restore the directory like the failure returns below */
        fn_80006E10((const char *)FZGX_DATA_STR(base, 0x3B8, lbl_1_data_3D928, 0x100));
        return 0;
    }
#endif
    v4 = ((uptr *)lbl_1_data_20D1C)[(s16)fn_1_12C930(v1)];
    f = ((Car *)ptr)->cv;
    v5 = f;
    v5 %= 4;
    if (v5 != 0 && v5 != 4) {
        sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x2C4, lbl_1_data_3D928, 0xc), v4, v5);
        if (fn_1_45730(buf, &res) == 0) {
            sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x2D8, lbl_1_data_3D928, 0x20), v4);
            OSReport((const char *)FZGX_DATA_STR(base, 0x2E4, lbl_1_data_3D928, 0x2c), v1, v5);
        }
        fn_1_45850(&res);
    } else {
        sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x2D8, lbl_1_data_3D928, 0x20), v4);
    }
    if (lbl_1_bss_960 == 9) {
        switch ((s8)lbl_1_bss_9C[0]) {
        case 3:
            if (v1 == 6) sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x318, lbl_1_data_3D928, 0x60));
            break;
        case 5:
            if (v1 == 6) sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x32C, lbl_1_data_3D928, 0x74));
            break;
        case 4:
            if (v1 == 0x17 && v5 != 0) {
                switch (arg0 % 5) {
                case 0: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x340, lbl_1_data_3D928, 0x88)); break;
                case 1: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x358, lbl_1_data_3D928, 0xa0)); break;
                case 2: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x370, lbl_1_data_3D928, 0xb8)); break;
                case 3: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x388, lbl_1_data_3D928, 0xd0)); break;
                default: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x3A0, lbl_1_data_3D928, 0xe8)); break;
                }
            }
            break;
        }
    }
    if (fn_1_45730(buf, &res) == 0) {
        fn_80006E10((const char *)FZGX_DATA_STR(base, 0x3B8, lbl_1_data_3D928, 0x100));
        return 0;
    }
    size = fn_1_45B2C(&res);
    if ((*(void ***)&lbl_1_bss_7ACE0)[arg0] != 0) {
        entry = (FaceTexFile *)(*(void ***)&lbl_1_bss_7ACE0)[arg0];
    } else {
        entry = (FaceTexFile *)fn_1_45D0(lbl_801A6410,
                             (((size + 0x1F) & ~0x1F) + 0x20),
                             (void *)FZGX_DATA_STR(base, 0x3BC, lbl_1_data_3DA2C, 0x0), 0xD2);
    }
    aligned = (u32 *)(((uptr)entry + 0x3F) & ~0x1F);
    DCInvalidateRange(aligned, size);
    fn_1_458A0(&res, aligned, size, 0);
    entry->count = FZGX_BE32_LOAD(aligned);
    entry->headers = &aligned[1];
    entry->file = (u8 *)aligned;
    entry->owned = 0;
    (*(void ***)&lbl_1_bss_7ACE0)[arg0] = entry;
    sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x3C4, lbl_1_data_3DA2C, 0x8), v4);
    if (lbl_1_bss_960 == 9) {
        switch ((s8)lbl_1_bss_9C[0]) {
        case 3:
            if (v1 == 6) sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x3D0, lbl_1_data_3DA2C, 0x14));
            break;
        case 5:
            if (v1 == 6) sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x3E4, lbl_1_data_3DA2C, 0x28));
            break;
        case 4:
            if (v1 == 0x17 && v5 != 0) {
                switch (arg0 % 5) {
                case 0: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x3F8, lbl_1_data_3DA2C, 0x3c)); break;
                case 1: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x410, lbl_1_data_3DA2C, 0x54)); break;
                case 2: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x428, lbl_1_data_3DA2C, 0x6c)); break;
                case 3: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x440, lbl_1_data_3DA2C, 0x84)); break;
                default: sprintf(buf, (const char *)FZGX_DATA_STR(base, 0x458, lbl_1_data_3DA2C, 0x9c)); break;
                }
            }
            break;
        }
    }
    if (fn_1_45730(buf, &res) == 0) {
        fn_80006E10((const char *)FZGX_DATA_STR(base, 0x3B8, lbl_1_data_3D928, 0x100));
        return 0;
    }
    size2 = fn_1_45B2C(&res);
    if ((*(void ***)&lbl_1_bss_7ACDC)[arg0] != 0) {
        entry2 = (u32 *)(*(void ***)&lbl_1_bss_7ACDC)[arg0];
    } else {
        entry2 = (u32 *)fn_1_45D0(lbl_801A6410,
                             (((size2 + 0x1F) & ~0x1F) + 0x20),
                             (void *)FZGX_DATA_STR(base, 0x3BC, lbl_1_data_3DA2C, 0x0), 0x121);
    }
    aligned2 = (u32 *)((u8 *)entry2 + 0x20);
    DCInvalidateRange(aligned2, size2);
    fn_1_458A0(&res, aligned2, size2, 0);
    fn_80071100(aligned2, entry2, (*(void ***)&lbl_1_bss_7ACE0)[arg0]);
    ((FaceModelTable *)entry2)->flags &= ~1;
    (*(void ***)&lbl_1_bss_7ACDC)[arg0] = entry2;
    fn_80006E10((const char *)FZGX_DATA_STR(base, 0x3B8, lbl_1_data_3D928, 0x100));
    return 1;
}
/* fzgx:end fn_1_D123C */

/* fzgx:begin fn_1_D1780 */
void fn_1_D1780(void) {
    uptr result;

    lbl_1_bss_7ACEC = 0x40000;
    result = FACE_ALLOC(0x40000, 0x14a);
    lbl_1_bss_7ACF0 = result;
    lbl_1_data_3D924 = fn_80008F88((void *)result, (void *)(result + lbl_1_bss_7ACEC));
}
/* fzgx:end fn_1_D1780 */

/* fzgx:begin fn_1_D17E8 */
void fn_1_D17E8(void) {
    fn_80009064(lbl_1_data_3D924);
    fn_1_46B4(lbl_801A6410, (void *)(uptr)lbl_1_bss_7ACF0, (const char *)lbl_1_data_3DA2C, 0x152);
    lbl_1_data_3D924 = -1;
}
/* fzgx:end fn_1_D17E8 */

/* fzgx:begin fn_1_D1848 */
extern void *fn_1_4630(u32, u32, u8 *, u32);
extern u8 fn_1_86624(void);
extern void *memset(void *, int, u32);
typedef u8 Sig_GXGetTexBufferSize_GXBool;
extern u32 GXGetTexBufferSize(u16, u16, u32, Sig_GXGetTexBufferSize_GXBool, u8);


extern void OSReport(const char *, ...);
#pragma section code_type ".fzgxpool"
static void fzgx_string_layout(void) {
    /* fzgx-allow: S2 layout primer: MWCC emits string literals in first-use order; the section is dropped at integration */
    
}
#pragma section code_type ".text"

typedef struct { f32 x, y, z; } FaceInit;

void fn_1_D1848(void) {
    u32 texsize;
    s32 i;
    Obj_1_bss_7ACD8_Target *obj;
    u8 idx;

    
    fn_1_D2F50();
    fn_1_D1780__fzgx_obj_lbl_1_bss_7ACD8 = (uptr)fn_1_4630(lbl_801A6410, 6 * sizeof(Obj_1_bss_7ACD8_Target), lbl_1_data_3DA2C, 0x15F);
    fn_1_D1780__fzgx_obj_lbl_1_bss_7ACE8 = 0;
    idx = fn_1_86624();
    fn_1_D1780__lbl_1_bss_7ACE0__fzgx_offset_4 = idx;
    lbl_1_bss_7ACDC = (uptr)fn_1_4630(lbl_801A6410, idx * sizeof(void *), lbl_1_data_3DA2C, 0x173);
    lbl_1_bss_7ACE0 = (uptr)fn_1_4630(lbl_801A6410, fn_1_D1780__lbl_1_bss_7ACE0__fzgx_offset_4 * sizeof(void *), lbl_1_data_3DA2C, 0x174);
    texsize = GXGetTexBufferSize(0x40, 0x40, 5, 0, 0);
    obj = (Obj_1_bss_7ACD8_Target *)fn_1_D1780__fzgx_obj_lbl_1_bss_7ACD8;
    for (i = 0; i < 6; i++) {
        FaceInit init = { 0.0f, 0.0f, 1.8f };
        *(FaceInit *)&obj->unk_2C = init;
        obj->unk_1C = 0;
        obj->unk_4 = 0xFF;
        obj->unk_0 &= 0x7FFFFFFFu;
        obj->unk_0 &= ~0x40000000;
        obj->unk_60 = FACE_ALLOC(texsize, 0x18A);
        memset((void *)obj->unk_60, 0, 4);
        obj++;
    }
    fn_1_D2F84();
}
/* fzgx:end fn_1_D1848 */

/* fzgx:begin fn_1_D19B8 */
#if FZGX_RETAIL_LAYOUT
extern f32 lbl_1_rodata_26F8[22];
#else
extern f32 lbl_1_rodata_26F8[26]; /* FontDrawPacket's pointers widen it to 0x68 bytes */
#endif
extern int sprintf(char *, const char *, ...);
extern s16 fn_1_12C7B8(s16);
extern s32 fn_1_465D0(char *, s32);
extern s8 fn_1_86690(s8);
extern u32 fn_1_12C930(u32);
extern u8 fn_1_86624(void);
extern u8 lbl_1_bss_9C[12];
extern void *fn_1_868C0(s8);
extern void fn_80006E10(const char *path);


void fn_1_D19B8(u8 *arg0) {
    u8 *p_lbl_1_data_3D670;
    s32 v2;
    char *v1;
    u8 v3;
    s8 v6;
    s32 i;
    char loc_88[0x80];
    char loc_8[0x80];

    /* WARNING: compiler-diff device, not original code. Base-pointer carrier for the retail data section base. */
    p_lbl_1_data_3D670 = (u8 *)&lbl_1_data_3D670;
    fn_80006E10((char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x2bc, lbl_1_data_3D928, 0x4));

    fn_1_465D0((char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x470, lbl_1_data_3DA2C, 0xb4), 3);
    fn_1_465D0((char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x480, lbl_1_data_3DA2C, 0xc4), 3);
    i = 0;
    while (i < (s8)fn_1_86624()) {
        v1 = lbl_1_data_20D1C[(s16)fn_1_12C930((s8)fn_1_12C7B8(fn_1_86690(i)))];
        fn_1_868C0(i);
        v2 = 31 - __cntlzw((s8)*arg0);
        v3 = v2;
        v3 %= 4;
        if (v3 != 0 && v3 != 4) {
            sprintf(loc_88, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x2c4, lbl_1_data_3D928, 0xc), v1, v3);
            fn_1_465D0(loc_88, 1);
        }
        i++;
        arg0++;
    }

    if (lbl_1_bss_960 == 9) {
        v6 = lbl_1_bss_9C[0];
        switch (v6) {
        case 3:
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x3d0, lbl_1_data_3DA2C, 0x14));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x318, lbl_1_data_3D928, 0x60));
            fn_1_465D0(loc_8, 1);
            break;
        case 5:
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x3e4, lbl_1_data_3DA2C, 0x28));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x32c, lbl_1_data_3D928, 0x74));
            fn_1_465D0(loc_8, 1);
            break;
        case 4:
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x3f8, lbl_1_data_3DA2C, 0x3c));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x340, lbl_1_data_3D928, 0x88));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(FZGX_DATA_STR(p_lbl_1_data_3D670, 0x410, lbl_1_data_3DA2C, 0x54)));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x358, lbl_1_data_3D928, 0xa0));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x428, lbl_1_data_3DA2C, 0x6c));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x370, lbl_1_data_3D928, 0xb8));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x440, lbl_1_data_3DA2C, 0x84));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x388, lbl_1_data_3D928, 0xd0));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x458, lbl_1_data_3DA2C, 0x9c));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x3a0, lbl_1_data_3D928, 0xe8));
            fn_1_465D0(loc_8, 1);
            break;
        }
    }

    fn_80006E10((char *)FZGX_DATA_STR(p_lbl_1_data_3D670, 0x3b8, lbl_1_data_3D928, 0x100));
}
/* fzgx:end fn_1_D19B8 */

/* fzgx:begin fn_1_D1C94 */
extern u32 lbl_1_data_3D924;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u8 pad_C[0x4];
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u8 pad_20[0x18];
    u32 unk_38;
    u32 unk_3C;
    u8 pad_40[0x20];
    uptr unk_60; /* the pointer slot that widens the entry on LP64 (Obj_1_bss_7ACD8_Target) */
} Ent;

extern u8 fn_1_D2E44(u32);
extern s8 fn_1_86690(s8);
extern s16 fn_1_12C7B8(s16);
extern s32 fn_1_D123C(u8);
extern u32 fn_1_3F440(u8);
extern void fn_1_D2F50(void);
extern void fn_1_D2F84(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);

void fn_1_D1C94(void) {
    FaceMgrGlobal *p;
    Ent *obj;
    s32 count;
    u32 mask;
    s32 i;
    s32 n;

    p = &lbl_1_bss_7ACD8;
    if ((s32)lbl_1_data_3D924 != -1) {
        fn_1_D2F50();
#ifndef __MWERKS__
        if (p->entries == NULL || p->list4 == NULL || p->list8 == NULL) {  /* host only: fn_1_D1F88 freed the tables */
            fn_1_D2F84();
            return;
        }
#endif
        if (p->unk10 != 0) {
            u8 c = p->countC;
            p->countD = c;
            if (c > 4) {
                p->countD = 4;
            }
        } else {
            p->countD = 0;
            mask = 0x20000880;
            n = 0;
            while ((u32)n < p->countC) {
                if ((fn_1_864E8(n) & mask) == 0) {
                    p->countD++;
                }
                n++;
            }
            if (p->countD > 6) {
                p->countD = 6;
            }
        }

        obj = (Ent *)p->entries;
        i = 0;
        while ((u32)i < p->countD) {
            if (obj == 0) {
                fn_1_D2F84();
                return;
            }
            if (obj->unk_4 != 0xff) {
                u32 off = obj->unk_4 & 0xFF;
                if (p->list8[off] != NULL) {
                    fn_80071718(p->list8[off]);
                    p->list8[off] = NULL;
                }
                if (p->list4[off] != NULL) {
                    fn_800711A8(p->list4[off]);
                    p->list4[off] = NULL;
                }
            }
            i++;
            obj++;
        }

        count = 0;
        if (p->unk10 != 0) {
            i = 0;
            obj = (Ent *)p->entries;
            while ((u32)i < p->countD) {
                u8 res = fn_1_D2E44(i);
                if (obj == 0) {
                    fn_1_D2F84();
                    return;
                }
                if ((u32)count <= (p->countD - 1)) {
                    u32 v = res;
                    obj->unk_10 = v;
                    obj->unk_14 = v;
                    obj->unk_18 = i;
                    obj->unk_4 = i;
                    obj->unk_8 = fn_1_12C7B8(fn_1_86690(i));
                    obj->unk_3C = 0;
                    obj->unk_38 = 0;
                    obj->unk_1C = 20;
                    if (fn_1_D123C(obj->unk_4) != 0) {
                        obj->unk_0 &= 0x7FFFFFFF;
                    } else {
                        obj->unk_0 |= 0x80000000;
                    }
                    count++;
                    obj++;
                }
                i++;
            }
        } else {
            obj = (Ent *)p->entries;
            n = 0;
            while ((u32)n < p->countC) {
                u8 res = fn_1_D2E44(n);
                s32 lim;
                if (obj == 0) {
                    fn_1_D2F84();
                    return;
                }
                lim = p->countD - 1;
                if ((s32)(res & 0xFF) <= lim && (u32)count <= lim) {
                    u32 v = res;
                    obj->unk_10 = v;
                    obj->unk_14 = v;
                    obj->unk_18 = fn_1_3F440(res);
                    obj->unk_4 = n;
                    obj->unk_8 = fn_1_12C7B8(fn_1_86690(n));
                    obj->unk_3C = 0;
                    obj->unk_38 = 0;
                    obj->unk_1C = 20;
                    if (fn_1_D123C(obj->unk_4) != 0) {
                        obj->unk_0 &= 0x7FFFFFFF;
                    } else {
                        obj->unk_0 |= 0x80000000;
                    }
                    count++;
                    obj++;
                }
                n++;
            }
        }
        fn_1_D2F84();
    }
}
/* fzgx:end fn_1_D1C94 */

/* fzgx:begin fn_1_D1F88 */
void fn_1_D1F88(void) {
    FaceMgrGlobal *state;
    s32 i;
    Obj_1_bss_7ACD8_Target* obj;
    u32 index;

    state = &lbl_1_bss_7ACD8;
    if ((s32)lbl_1_data_3D924 != -1) {
        fn_1_D2F50();
#ifndef __MWERKS__
        if (state->entries == NULL || state->list4 == NULL || state->list8 == NULL) {  /* host only: already freed (or never made) */
            fn_1_D2F84();
            return;
        }
#endif
        i = 0;
        obj = state->entries;
        for (; i < 6; i++, obj++) {
            if (obj->unk_60 != 0) {
                fn_1_46B4(lbl_801A6410, (void *)obj->unk_60, (const char *)lbl_1_data_3DA2C, 0x271);
                obj->unk_60 = 0;
            }
            if (i < state->countD) {
                index = obj->unk_4 & 0xFF;
                if (state->list8[index] != NULL) {
                    fn_80071718(state->list8[index]);
                    state->list8[index] = NULL;
                }
                if (state->list4[index] != NULL) {
                    fn_800711A8(state->list4[index]);
                    state->list4[index] = NULL;
                }
            }
        }
        if (state->list4 != 0) {
            fn_1_46B4(lbl_801A6410, state->list4, (const char *)lbl_1_data_3DA2C, 0x277);
            state->list4 = 0;
        }
        if (state->list8 != 0) {
            fn_1_46B4(lbl_801A6410, state->list8, (const char *)lbl_1_data_3DA2C, 0x278);
            state->list8 = 0;
        }
        if (state->entries != 0) {
            fn_1_46B4(lbl_801A6410, state->entries, (const char *)lbl_1_data_3DA2C, 0x27B);
            state->entries = 0;
        }
        fn_1_D2F84();
    }
}
/* fzgx:end fn_1_D1F88 */

/* fzgx:begin fn_1_D2110 */
extern u32 lbl_801A6410;
extern u32 lbl_1_bss_7ACEC;
#ifdef __MWERKS__
extern u32 fn_1_45D0(u32, u32, void*, u32);
#else
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
#endif
extern int fn_80008F88(void *start, void *end);
extern void fn_80009064(u32);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_D2F50(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_D2F84(void);
extern s16 fn_1_3F0C8(void);
extern u32 fn_1_864E8(s32 value);
extern void OSPanic(char*, ...);
extern u8 fn_1_86810(u32);
extern void qsort(void*, u32, u32, void*);
extern s32 fn_1_D2E18(u8*, u8*);
extern uptr lbl_1_bss_7AD00;
extern uptr lbl_1_bss_7AD04;
extern uptr lbl_1_bss_7AD08[7];
extern uptr lbl_1_bss_7AD24[9];
extern u32 lbl_801A6CE0;
extern uptr lbl_801A6CFC;
extern void* fn_1_48E8(u32, u32);
extern int OSLink(void *newModule, void *bss);
extern void OSReport(const char*, ...);
extern u32 fn_80008E84(u32);
extern void *lbl_1_bss_7ACF8[2];
extern void strcpy(void *, const void *);
extern void strcat(void *, const void *);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} FaceVec;

typedef struct {
    u8 pad_0[0x20];
    FaceVec prev;  /* 0x20 */
    FaceVec pos;   /* 0x2C */
    u32 timer;     /* 0x38 */
    u32 state;     /* 0x3C */
} FaceObj;

extern u32 fn_1_584AC(void);

void fn_1_D2110(FaceObj *o) {
    FaceVec d = { 0.0f, 0.0f, 0.0f };
    f32 tz;
    f32 tx;
    f32 ty;
    f32 s;
    u32 lab_v;

    lab_v = o->state;
    if (lab_v != 0) {
        if (lab_v > 35 && lab_v < 40) {
            d.y = 0.08f;
        }
        if (lab_v > 25 && lab_v < 30) {
            d.y = 0.08f;
        }
        if (lab_v < 20) {
            d.y = 0.08f;
        }
    }
    o->pos.x += d.x;
    o->pos.y -= d.y;
    o->pos.z -= d.z;
    if (o->state != 0) {
        o->pos.x += 0.1 * -o->pos.x;
        o->pos.y += 0.1 * -o->pos.y;
        o->pos.z += 0.1 * (1.8f - o->pos.z);
    } else if (o->timer != 0) {
        s = o->timer / 10.0f;
        tx = 0.5 * (s * ((u16)fn_1_584AC() / 32767.0f - 0.5));
        ty = s * ((u16)fn_1_584AC() / 32767.0f - 0.5);
        tz = 1.8f + s * ((u16)fn_1_584AC() / 32767.0f - 0.5);
        o->pos.x += 0.2 * (tx - o->pos.x);
        o->pos.y += 0.2 * (ty - o->pos.y);
        o->pos.z += 0.2 * (tz - o->pos.z);
    } else {
        o->pos.x += 0.1 * -o->pos.x;
        o->pos.y += 0.1 * -o->pos.y;
        o->pos.z += 0.1 * (1.8f - o->pos.z);
    }
    o->prev = o->pos;
}
/* fzgx:end fn_1_D2110 */

/* fzgx:begin fn_1_D2404 */
typedef struct FaceEntry {
    u32 flags;
    u32 id;
    s32 unk8;
    u8 padC[4];
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u8 pad20[0x18];
    u32 unk38;
    u32 unk3C;
    u8 pad40[0x20];
    uptr unk60; /* the pointer slot of Obj_1_bss_7ACD8_Target: keeps e++ on the host stride (M-122) */
} FaceEntry;

typedef struct FaceManager {
    FaceEntry *entries;
    void **list4;
    void **list8;
    u8 countC;
    u8 countD;
    u8 padE[2];
    s32 unk10;
} FaceManager;


extern u32 fn_1_58C4(void);
extern void fn_1_D2F50(void);
extern void fn_1_D2F84(void);
extern s8 fn_1_86690(s8);
extern s16 fn_1_12C7B8(s16);

void fn_1_D2404(void) {
    FaceManager *mgr = (FaceManager *)&lbl_1_bss_7ACD8;
    s8 player;
    s32 id;
    u8 j;
    FaceEntry *e_2;
    FaceEntry *g;
    u32 idx;
    u8 m;
    FaceEntry *f;
    FaceEntry *e;
    u8 i;
    u8 n;
    u8 slot;
    s32 found;
    s32 pending;
    u8 q;
    u8 k;

    if (fn_1_58C4() <= 1 && (s32)lbl_1_data_3D924 != -1) {
        fn_1_D2F50();
        e = mgr->entries;
        for (i = 0; i < mgr->countD; i++, e++) {
            e->unk14 = fn_1_D2E44((u8)e->id);
        }
        e_2 = mgr->entries;
        for (j = 0; j < mgr->countD; j++, e_2++) {
            fn_1_D2110((void *)e_2);
            if (e_2->unk3C != 0) {
                e_2->unk3C--;
            }
            if (e_2->unk38 != 0) {
                e_2->unk38--;
            }
            if ((fn_1_864E8(e_2->id) & 0x2800000) && fn_1_3F0C8() == 41) {
                e_2->unk38 = 10;
            }
            if (e_2->unk10 != e_2->unk14) {
#ifndef __MWERKS__
                /* host only: when the place changes again in the frame after an update, the original counts down from 0 and the portrait stays wrong for 2^32 frames */
                if (e_2->unk1C == 0) {
                    e_2->unk1C = 20;
                }
#endif
                e_2->unk1C--;
            } else {
                e_2->unk1C = 20;
            }
            if (e_2->unk1C != 0) {
                continue;
            }
            f = mgr->entries;
            for (k = 0; k < mgr->countD; k++, f++) {
                if (mgr->unk10 == 0 && f->unk10 < 6 && f->unk14 >= 6) {
                    idx = (u8)f->id;
                    if (mgr->list8[idx] != NULL) {
                        fn_80071718(mgr->list8[idx]);
                        mgr->list8[idx] = NULL;
                    }
                    if (mgr->list4[idx] != NULL) {
                        fn_800711A8(mgr->list4[idx]);
                        mgr->list4[idx] = NULL;
                    }
                }
                if (f->unk10 != 0 && f->unk14 == 0 && fn_1_3F0C8() == 41) {
                    f->unk3C = 70;
                } else {
                    f->unk3C = 0;
                }
                f->unk10 = f->unk14;
                if (mgr->unk10 != 0) {
                    f->unk18 = f->id;
                } else {
                    f->unk18 = fn_1_3F440(f->unk14);
                }
            }
            if (mgr->unk10 != 0) {
                continue;
            }
            player = j;
            for (m = 0; m < mgr->countC; m++) {
                id = m;
                slot = fn_1_D2E44((u8)id);
                if (slot >= 6) {
                    continue;
                }
                g = mgr->entries;
                found = 1;
                f = g;
                for (n = 0; n < mgr->countD; n++, f++) {
                    if (f->unk10 < 6 && found && m == f->id) {
                        found = 0;
                    }
                }
                if (!found) {
                    continue;
                }
                pending = 1;
                for (q = 0; q < mgr->countD; q++, g++) {
                    if (g->unk10 >= 6 && pending) {
                        g->unk10 = slot;
                        g->unk14 = slot;
                        g->id = id;
                        g->unk8 = fn_1_12C7B8(fn_1_86690(player));
                        if (mgr->unk10 != 0) {
                            g->unk18 = m;
                        } else {
                            g->unk18 = fn_1_3F440(g->unk14);
                        }
                        if (fn_1_D123C(m)) {
                            g->flags &= ~0x80000000;
                        } else {
                            g->flags |= 0x80000000;
                        }
                        if (g->unk14 == 0) {
                            g->unk3C = 70;
                        } else {
                            g->unk3C = 0;
                        }
                        pending = 0;
                    }
                }
            }
        }
        fn_1_D2F84();
    }
}
/* fzgx:end fn_1_D2404 */

/* fzgx:begin fn_1_D27B8 */
#include "dolphin/hw_regs.h"
#include "mathutil_mtxA_translate_col.h"

typedef struct FaceVec_2 {
    f32 x;
    f32 y;
    f32 z;
} FaceVec_2;

typedef struct FaceColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} FaceColor;

typedef struct FaceEntry_2 {
    u32 flags;
    u32 id;
    s32 unk8;
    u8 padC[4];
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    FaceVec_2 prev;
    FaceVec_2 pos;
    u32 unk38;
    u32 unk3C;
    u8 pad40[0x20];
    void *unk60;
} FaceEntry_2;

typedef struct FaceManager_2 {
    FaceEntry_2 *entries;
    void **list4;
    void **list8;
    u8 countC;
    u8 countD;
} FaceManager_2;

typedef struct FaceRacer {
    u8 pad0[0x94];
    u32 unk94;
    u32 unk98;
    u32 unk9C;
    u32 unkA0;
    u32 unkA4;
    u8 padA8[0x190 - 0xA8];
    u32 unk190;
    u8 pad194[2];
    u8 unk196;
    u8 pad197[0x478 - 0x197];
    f32 unk478;
} FaceRacer;

extern u8 lbl_1_data_3DB00[0x2C];
extern void *lbl_801A6D00;
extern u32 lbl_801A66A0;

extern u32 fn_1_58C4(void);
extern void fn_1_D2F50(void);
extern void fn_1_D2F84(void);
extern void fn_1_550A8(void);
extern void fn_1_550E0(void);
extern void fn_1_56298(f32, f32, f32, f32);
extern f32 fn_1_867F8(u32);
extern FaceRacer *fn_1_86254(u32);
extern void fn_1_556B8(void *);
extern void lbl_8006DD14(void *, void *);
extern void fn_80038F10(f32 *);
extern void GXGetScissor(u32 *, u32 *, u32 *, u32 *);
extern void GXGetProjectionv(f32 *);
extern void fn_80074918(u8, s32, u8);
extern void C_MTXPerspective(f32 (*)[4], f32, f32, f32, f32);
extern void fn_800737E4(f32 (*)[4], s32);
extern void fn_80038EEC(f32, f32, f32, f32, f32, f32);
extern void fn_80074188(u32, u32, u32, u32);
extern void fn_8006F120(FaceVec_2 *, FaceVec_2 *);
extern void lbl_8006DB74(void *);
extern void fn_80074CF4(f32, f32, f32);
extern void lbl_8006D758(void);
extern void fn_80074300(u16, u16, u16, u16);
extern void fn_80074438(s32, s32, s32, s32);
extern void fn_800744F8(FaceColor, u32);
extern void fn_8003526C(void *, u8);
extern void fn_80007C2C(void);
extern void fn_80077A18(void);
extern void *fn_80071268(void *, void *);
extern void lbl_8006DFE8(void *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_z(s16);
extern void fn_80072558(void);
extern void GXInvalidateTexAll(void);
extern void fn_80072270(f32 *);

#pragma section code_type ".fzgxpool"

/* layout primer: this function's literals at 0x58-0x6F */
static void fzgx_pool_layout_3(f32 *f) {
    f[5] = 5.0f;
    f[6] = 0.1f;
    f[7] = 90000.0f;
    f[8] = 0.0f;
    f[9] = 1.0f;
    f[10] = -0.02f;
}

/* layout primer: this function's literals at 0x70-0x78, before its initializers at 0x7C */
static void fzgx_pool_layout_4(f32 *f) {
    f[11] = 4e-5f;
    f[12] = 65536.0f;
    f[13] = 10430.378f;
}
#pragma section code_type ".text"

static inline void face_set_color(void) {
    FaceColor c = { 0, 0, 0, 0 };
    fn_800744F8(c, 0xFFFFFF);
}

/* retail translates mtxA in place (each fmadds result in its multiplicand register) */
void fn_1_D27B8(void) {
    FaceManager_2 *mgr = (FaceManager_2 *)&lbl_1_bss_7ACD8;
    f32 saved[3][4];
    f32 persp[4][4];
    f32 view[3][4];
    f32 viewport[6];
    f32 proj[7];
    u32 sx;
    u32 sy;
    u32 sw;
    u32 sh;
    void *model;
    s32 i;
    FaceEntry_2 *e;
    u32 id;
    FaceRacer *racer;
    f32 energy;
    s32 period;
    f32 t;
    f32 a;
    f32 b;
    f32 k;
    f64 size;
    f32 rx;
    f32 ry;
    u32 seed;
#ifndef __MWERKS__
    static FaceRacer fzgx_no_racer;
#endif

    if (fn_1_58C4() <= 1 && (s32)lbl_1_data_3D924 != -1) {
        fn_1_D2F50();
        lbl_8006DD14((u8 *)lbl_801A6D00 + 0x30, saved);
        fn_80038F10(viewport);
        GXGetScissor(&sx, &sy, &sw, &sh);
        GXGetProjectionv(proj);
        fn_1_550A8();
        fn_80074918(1, 7, 0);
        C_MTXPerspective(persp, 5.0f, 1.0f, 0.1f, 90000.0f);
        fn_800737E4(persp, 0);
        fn_80038EEC(512.0f, 352.0f, 128.0f, 128.0f, 0.0f, 1.0f);
        fn_80074188(512, 352, 128, 128);
        e = mgr->entries;
        for (i = 0; i < mgr->countD; i++, e++) {
            if (e->unk10 < 6) {
                if (fn_1_3F0C8() == 42) {
                    e->unk38 = e->unk3C = 0;
                }
                {
                    FaceVec_2 zero = { 0.0f, 0.0f, 0.0f };
                    fn_8006F120(&e->prev, &zero);
                }
                lbl_8006DB74((u8 *)lbl_801A6D00 + 0x30);
                if (e->unk38 != 0 && fn_1_3F0C8() == 41) {
                    if (e->unk38 % 3 == 0) {
                        fn_1_56298(0.5f, 0.5f, 0.5f, 0.5f);
                    } else {
                        fn_1_56298(0.1f, 0.1f, 0.1f, 0.5f);
                    }
                } else {
                    fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
                }
                energy = fn_1_867F8(e->id);
                if (energy < 25.0f && fn_1_3F0C8() == 41) {
                    period = 30;
                    if (energy < 15.0f) {
                        period = 15;
                    }
                    t = (lbl_801A66A0 % period) / (f32)period;
                    t = t < 0.1f ? 0.1f : (t > 1.0f ? 1.0f : t);
                    fn_80074CF4(1.0f, t, t);
                } else {
                    fn_80074CF4(1.0f, 1.0f, 1.0f);
                }
                model = mgr->list4[e->id];
                lbl_8006D758();
                fn_80074300(512, 352, 128, 128);
                size = 64.0;
                fn_80074438(size, size, 5, 1);
                face_set_color();
                fn_8003526C(e->unk60, 1);
                fn_80007C2C();
                if (model != NULL) {
                    id = e->id;
                    fn_80077A18();
                    lbl_8006DB74(view);
                    model = fn_80071268(model, lbl_1_data_3DB00);
                    if (model != NULL) {
                        lbl_8006DFE8(view);
                        mathutil_mtxA_rotate_x(-0x4000);
                        mathutil_mtxA_rotate_z(-0x4000);
                        mathutil_mtxA_translate_z(-0.02f);
                        if (fn_1_3F0C8() == 41) {
                            racer = fn_1_86254(id);
#ifndef __MWERKS__
                            if (racer == NULL) {  /* host only: no racer table; retail reads zeroes from low memory */
                                racer = &fzgx_no_racer;
                            }
#endif
                            if (racer->unk190 != 0) {
                                if (racer->unk196 != 0) {
                                    mathutil_mtxA_rotate_z(-racer->unk190);
                                } else {
                                    mathutil_mtxA_rotate_z(racer->unk190);
                                }
                            }
                            seed = racer->unk94 ^ racer->unk98 ^ racer->unk9C;
                            a = ((seed ^ racer->unkA4) & 0xFFFF) / 65536.0f;
                            b = ((seed ^ racer->unkA0) & 0xFFFF) / 65536.0f;
                            k = 4e-5f * racer->unk478;
                            rx = k * a;
                            ry = k * b;
                            mathutil_mtxA_rotate_x((s16)(10430.378f * rx) * 2);
                            mathutil_mtxA_rotate_y((s16)(10430.378f * ry) * 2);
                        }
                        fn_80072558();
                        fn_1_556B8(model);
                    }
                    fn_8003526C(e->unk60, 1);
                }
                GXInvalidateTexAll();
                fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
        fn_80074918(1, 3, 1);
        fn_1_550E0();
        lbl_8006DD14(saved, (u8 *)lbl_801A6D00 + 0x30);
        fn_80038EEC(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
        fn_80074188(sx, sy, sw, sh);
        fn_80072270(proj);
        fn_1_D2F84();
    }
}
/* fzgx:end fn_1_D27B8 */

/* fzgx:begin fn_1_D2D24 */
Obj_1_bss_7ACD8_Target *fn_1_D2D24(s32 index) {
    return &lbl_1_bss_7ACD8.entries[index];
}
/* fzgx:end fn_1_D2D24 */

/* fzgx:begin fn_1_D2D38 */
u32 fn_1_D2D38(void) {
    return lbl_1_bss_7ACE8;
}
/* fzgx:end fn_1_D2D38 */

/* fzgx:begin fn_1_D2D48 */
u8 fn_1_D2D48(void) {
    return lbl_1_bss_7ACE5;
}
/* fzgx:end fn_1_D2D48 */

/* fzgx:begin fn_1_D2D58 */
Obj_1_bss_7ACD8_Target *fn_1_D2D58(s32 index) {
    s32 i;

#ifndef __MWERKS__
    if (lbl_1_bss_7ACD8.entries == NULL) {  /* host only: fn_1_D1F88 freed the table */
        return 0;
    }
#endif
    for (i = 0; i < lbl_1_bss_7ACE5; i++) {
        if ((u32)index == lbl_1_bss_7ACD8.entries[i].unk_10) {
            if (fn_1_3F0C8() == 0x29 &&
                (fn_1_864E8(lbl_1_bss_7ACD8.entries[i].unk_4) & 0x20000880) != 0) {
                return 0;
            }
            return &lbl_1_bss_7ACD8.entries[i];
        }
    }
    return 0;
}
/* fzgx:end fn_1_D2D58 */

/* fzgx:begin fn_1_D2E18 */
// fn_1_D2E18: 3-way byte comparison (a > b returns 1, a < b returns -1, a == b returns 0)
s32 fn_1_D2E18(u8* a, u8* b) {
    u8 va = *a;
    u8 vb = *b;
    s32 d1;
    s32 d2;
    if (va > vb) {
        return 1;
    }
    d1 = va - vb;
    d2 = vb - va;
    return (d1 | d2) >> 31;
}
/* fzgx:end fn_1_D2E18 */

/* fzgx:begin fn_1_D2E44 */
u8 fn_1_D2E44(u32 index) {
    u8 values[4];
    u8 j;
    u32 i;

    if ((s32)lbl_1_bss_7ACE8 != 0) {
        if (index >= 4) {
            OSPanic((char*)lbl_1_data_3DA2C, 0x4f3, lbl_1_data_3DB2C);
        }
        for (i = 0; (u8)i < lbl_1_bss_7ACE5; i++) {
            values[(u8)i] = fn_1_86810((u8)i);
        }
        qsort(values, lbl_1_bss_7ACE5, 1, fn_1_D2E18);
        for (j = 0; j < lbl_1_bss_7ACE5; j++) {
            if (values[j] == fn_1_86810(index)) {
                return j;
            }
        }
        return values[index];
    }
    return fn_1_86810(index);
}
/* fzgx:end fn_1_D2E44 */

/* fzgx:begin fn_1_D2F50 */
// Stores the initialized enemy-control handle for later subsystem updates.
extern struct { u32 unk_0; } lbl_1_data_3D928;
void fn_1_D2F50(void) {
    lbl_1_data_3D928.unk_0 = fn_80008E84(lbl_1_data_3D924);
}
/* fzgx:end fn_1_D2F50 */

/* fzgx:begin fn_1_D2F84 */
void fn_1_D2F84(void) {
    fn_80008E84(lbl_1_data_3D928.unk_0);
}
/* fzgx:end fn_1_D2F84 */

/* fzgx:begin fn_1_D2FB0 */
u32 fn_1_D2FB0(void) {
    return lbl_1_data_3D924;
}
/* fzgx:end fn_1_D2FB0 */

/* fzgx:begin fn_1_D2FC0 */
#include <dolphin/dvd.h>
#include "fzgx_endian.h"

typedef struct Output {
    void* data;
    void* aux;
} Output;

typedef struct Allocated {
    u8 unk_0[0x20];
    u32 size;
    u8 unk_24[0x10];
    void (*init)(void);
} Allocated;

extern int DVDOpen(void*, DVDFileInfo*);
extern int fn_80006354(DVDFileInfo*, void*, u32, u32);
extern void DVDClose(DVDFileInfo*);
void fn_1_D3020(void* unused, Output* output);

void fn_1_D2FC0(void) {
    struct {
        u32 a[16];
    } loc_8;

    strcpy(&loc_8, VERSION_SELECT("fze.", "fze.", "fz."));
    strcat(&loc_8, "window");
    strcat(&loc_8, ".rel");
    fn_1_D3020(&loc_8, (Output *)lbl_1_bss_7ACF8);
}
/* fzgx:end fn_1_D2FC0 */

/* fzgx:begin fn_1_D3020 */
void fn_1_D3020(void* unused, Output* output) {
    DVDFileInfo local;
    Allocated* object;
    s32 size;

    if ((lbl_801A6CE0 & 0x8) == 0) {
        return;
    }
    output->data = 0;
    output->aux = 0;
    if (DVDOpen(unused, &local) == 0) {
        return;
    }
    size = (local.length + 0x1f) & ~0x1f;
    if (lbl_801A6CFC < 0x82000000) {
        object = fn_1_48E8(size, 0x20);
        output->data = object;
#ifndef __MWERKS__
        if (object == NULL) {  /* host only: the arena had no room (fn_1_48E8 returned 0) */
            return;
        }
#endif
    } else {
        OSReport("Caution : Debug Window can't use. (Arena problem)\n");
        return;
    }
    if (fn_80006354(&local, output->data, size, 0) != 0) {
        object = output->data;
        size = 0x20;
        if (FZGX_BE32_FIELD(object->size) != 0) {
            size = FZGX_BE32_FIELD(object->size);
        }
        output->aux = fn_1_48E8(size, 0x20);
        OSLink(output->data, output->aux);
        object = output->data;
        FZGX_MODULE_ENTRY(void (*)(void), object, FZGX_MODULE_PROLOG, object->init)();
    } else {
        OSReport("Caution : Debug Window can't use. (Cant read DVD)\n");
        output->data = 0;
    }
    DVDClose(&local);
}
/* fzgx:end fn_1_D3020 */

/* fzgx:begin fn_1_D3144 */
// fn_1_D3144: Conditionally call function pointer from BSS
void fn_1_D3144(void) {
    uptr fn_ptr = lbl_1_bss_7AD00;
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D3144 */

/* fzgx:begin fn_1_D3178 */
void fn_1_D3178(void) {
    uptr fn_ptr = lbl_1_bss_7AD04;
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D3178 */

/* fzgx:begin fn_1_D31AC */
void fn_1_D31AC(void) {
    uptr fn_ptr = lbl_1_bss_7AD08[0];
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D31AC */

/* fzgx:begin fn_1_D31E0 */
void fn_1_D31E0(void) {
    uptr fn_ptr = lbl_1_bss_7AD24[0];
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D31E0 */

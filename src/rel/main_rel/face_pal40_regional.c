/* PAL (GFZP01) code-only regional fragments of rel/main_rel/face.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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
extern u8 lbl_1_bss_9C[12]; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
uptr fn_1_D1780__fzgx_obj_lbl_1_bss_7ACD8;
extern u32 lbl_1_bss_7ACDC;
extern u32 lbl_1_bss_7ACE0;
u8 fn_1_D1780__lbl_1_bss_7ACE0__fzgx_offset_4;
u8 fn_1_D1780__fzgx_obj_lbl_1_bss_7ACE5;
u16 fn_1_D1780__fzgx_pool_lbl_1_bss_7ACD8_gap_7ACE6;
u32 fn_1_D1780__fzgx_obj_lbl_1_bss_7ACE8;
#else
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
void fzgx_bss_layout(void);
#pragma section code_type ".text"
typedef struct FaceTexFile { u32 count; void *headers; u8 *file; u32 owned; } FaceTexFile;
typedef struct FaceModelTable { u32 count; u32 unk_4; void *entries; u32 unk_C; u32 flags; } FaceModelTable;

void fn_1_D17E8(void);
extern void *fn_1_4630(u32, u32, u8 *, u32);
extern u8 fn_1_86624(void);
extern void *memset(void *, int, u32);
typedef u8 Sig_GXGetTexBufferSize_GXBool;
extern u32 GXGetTexBufferSize(u16, u16, u32, Sig_GXGetTexBufferSize_GXBool, u8);
extern void OSReport(const char *, ...);
#pragma section code_type ".fzgxpool"
void fzgx_string_layout(void);
#pragma section code_type ".text"
typedef struct { f32 x, y, z; } FaceInit;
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
void fn_1_D19B8(u8 *arg0);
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
void fn_1_D1C94(void);
void fn_1_D1F88(void);
extern u32 lbl_801A6410;
extern u32 lbl_1_bss_7ACEC;
#ifdef __MWERKS__
#else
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
void fn_1_D2110(FaceObj *o);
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
void fn_1_D2404(void);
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
void fzgx_pool_layout_3(f32 *f); /* layout primer: this function's literals at 0x70-0x78, before its initializers at 0x7C */
void fzgx_pool_layout_4(f32 *f);
#pragma section code_type ".text"
inline void face_set_color(void); /* retail translates mtxA in place (each fmadds result in its multiplicand register) */
void fn_1_D27B8(void);
Obj_1_bss_7ACD8_Target *fn_1_D2D24(s32 index);
u32 fn_1_D2D38(void);
u8 fn_1_D2D48(void);
Obj_1_bss_7ACD8_Target *fn_1_D2D58(s32 index);
s32 fn_1_D2E18(u8* a, u8* b);
u8 fn_1_D2E44(u32 index);
extern struct { u32 unk_0; } lbl_1_data_3D928;
void fn_1_D2F50(void);
void fn_1_D2F84(void);
u32 fn_1_D2FB0(void);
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
void fn_1_D2FC0(void);
void fn_1_D3020(void* unused, Output* output);
void fn_1_D3144(void);
void fn_1_D3178(void);
void fn_1_D31AC(void);
void fn_1_D31E0(void);
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
#ifdef __MWERKS__ /* host: both are macros over lbl_1_bss_7ACD8 (above) */
u32 lbl_1_bss_7ACDC;
u32 lbl_1_bss_7ACE0;
#endif
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_7ACDC;
    s = *(u8 *)&lbl_1_bss_7ACE0;
}

/* fzgx:begin fn_1_D17E8 */
void fn_1_D17E8(void) {
    fn_80009064(lbl_1_data_3D924);
    fn_1_46B4(lbl_801A6410, (void *)(uptr)lbl_1_bss_7ACF0, (const char *)lbl_1_data_3DA2C, 0x152);
    lbl_1_data_3D924 = -1;
}
/* fzgx:end fn_1_D17E8 */

/* fzgx:begin fn_1_D1C94 */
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

/* fzgx:begin fn_1_D2404 */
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
void fn_1_D2FC0(void) {
    struct {
        u32 a[16];
    } loc_8;

    strcpy(&loc_8, "fzp.");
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

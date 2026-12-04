/* Previously matched Japan/PAL units of operation.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/title/globals.h"
#include "rel/title/operation.h"
#include "rel/main_rel/loadfile.h"
#include "rel/title/operation_state.h"
#include "rel/title/title_data_views.h"
#include "rel/title/title_snapshot.h"
extern uptr lbl_1_bss_38460[7];
extern u8 lbl_1_data_1E5C0[0x34];
extern u32 lbl_801A6410;
extern s32 lbl_801A66A0;
extern s32 lbl_801A66B4;
extern f32 lbl_8_rodata_160[10];
extern f32 lbl_8_rodata_198;
extern void fn_1_412A0(u32);
extern void fn_1_3EB78(u8, u8 *, u8 *, u32 *);
extern void fn_1_3ED8C(void *, u8, u8, u8, u8, u8, u32);
extern void fn_8_663C(void);
extern void fn_1_3EF08(u8);
extern void fn_1_3EF8C(u8);
extern void fn_1_3EFF0(void (*)(void *), u8);
extern void fn_1_3F02C(void (*)(void *));
extern f32 lbl_8006D0B4(f32);
extern void fn_8_C9A8(s32, s32, f32);
extern void GXGetProjectionv(f32 *);
extern void C_MTXOrtho(f32 (*)[4], f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(f32 (*)[4], s32);
extern void fn_80072270(f32 *);
extern void fn_1_56000(s32, s32, s32);
extern void fn_1_14DE80(void *, void **, void **, s32, f32);
extern void lbl_8006DAEC(void);
extern void fn_1_14E054(void *, void *, s32, f32);
extern void lbl_8006DBE4(void);
extern void fn_1_14E198(void *, void *, s32, f32);
extern void lbl_8006DC20(void);
extern f32 lbl_8_rodata_2FC[1];
/* the colour is passed by value (GXColor / a 4-byte record) */
struct fn_800371F8_Color { u8 r, g, b, a; };
extern void fn_800371F8(s32, struct fn_800371F8_Color);
extern void fn_8003462C(u32, u32, u32);
extern void fn_8007245C(u32);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072CC4(u32, u32, u32, u32, u32);
extern void fn_80072D64(u32, u32, u32, u32, u32, u32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80073678(u32);
extern void fn_80073C6C(s32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_800747D0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80074918(u8, s32, u8);
extern void fn_1_4965C(u8);
extern f32 lbl_8006D188(u32);
extern void fn_1_55FF0(f32);
extern u32 fn_1_D0790(void);
extern int fn_8_CF58(void);
extern int fn_8_CF60(void);
extern int fn_8_CF68(void);
extern s32 fn_8_CF70(void);
extern void fn_8_D020(void);

/* fzgx:begin fn_8_988C */
extern int sprintf(char *, const char *, ...);

#ifdef __MWERKS__
struct fn_8_988C_ctx {
    u8 pad_0[0x8];
    uptr unk_8;
    u8 pad_C[0x130];
    uptr unk_13C[9];
    uptr unk_160[9];
    uptr unk_184[9];
    uptr unk_1A8[9];
    uptr unk_1CC[9][4];
    u32 unk_25C[9];
};
#endif

struct fn_8_988C_lbl_801A6410 {
    u32 unk_0;
};






extern u32 lbl_1_bss_970;
extern const f32 lbl_8_rodata_194;

extern void *fn_1_4630(u32, u32, const char *, int);
extern void DCFlushRange(void *, u32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_1_A8F78(void);
extern void fn_1_4BB0(void);
extern void fn_8006CE1C(f32);

#ifdef __MWERKS__
#define R988C_DATA(data) uptr data
#define R988C_DATA_INIT(data) data = (uptr)(*(u8 (*)[])&lbl_8_data_7E50)
#define R988C_CTX(ctx) uptr ctx
#define R988C_CTX_INIT(ctx) ctx = (uptr)&(*(struct fn_8_988C_ctx *)&lbl_8_bss_2A8)
#define R988C_MEMBER(ctx, off, name, type) ((type)((ctx) + (off)))
#define R988C_8(ctx) (*(uptr *)((ctx) + 0x8))
#define R988C_SRC_DECL(src) u32 *src
#define R988C_SRC_INIT(src, data) src = (u32 *)((data) + 0xe14)
#define R988C_SRC_NEXT(src) src += 2
#define R988C_NAME(src, i) (src)[0]
#define R988C_FMT_REP(data) ((const char *)((data) + 0xe78))
#define R988C_FMT_FZC(data) ((const char *)((data) + 0xe90))
#define R988C_FILE(data) ((const char *)((data) + 0xc84))
#else
#define R988C_DATA(data) (void)0
#define R988C_DATA_INIT(data) (void)0
#define R988C_CTX(ctx) TitleOperationState *ctx
#define R988C_CTX_INIT(ctx) ctx = &TITLE_OPERATION
#define R988C_MEMBER(ctx, off, name, type) ((type)((ctx)->name))
#define R988C_8(ctx) ((ctx)->unk_8)
#define R988C_SRC_DECL(src) (void)0
#define R988C_SRC_INIT(src, data) (void)0
#define R988C_SRC_NEXT(src) (void)0
#define R988C_NAME(src, i) title_step_name(i)
#define R988C_FMT_REP(data) title_data_8C5C_rep_format()
#define R988C_FMT_FZC(data) title_data_8C5C_fzc_format()
#define R988C_FILE(data) title_data_8AD4_text(0)
#endif

void fn_8_988C(void) {
    R988C_DATA(data);
    R988C_CTX(ctx);
    R988C_SRC_DECL(src);
    u32 *v25C;
    uptr *v13C;
    uptr *v160;
    uptr *v184;
    uptr *v1A8;
    uptr *v1CC;
    LoadFile res;
    u8 buf[0xfc];
    s32 i;
    uptr base;
    s32 j;
    uptr dest;

    R988C_DATA_INIT(data);
    R988C_CTX_INIT(ctx);
    fn_1_A8F78();
    fn_1_4BB0();
    fn_8006CE1C(lbl_8_rodata_194);
    lbl_1_bss_970 = 1200;
    R988C_SRC_INIT(src, data);
    v25C = R988C_MEMBER(ctx, 0x25c, unk_25C, u32 *);
    v13C = R988C_MEMBER(ctx, 0x13c, unk_13C, uptr *);
    v160 = R988C_MEMBER(ctx, 0x160, unk_160, uptr *);
    v184 = R988C_MEMBER(ctx, 0x184, unk_184, uptr *);
    v1A8 = R988C_MEMBER(ctx, 0x1a8, unk_1A8, uptr *);
    v1CC = R988C_MEMBER(ctx, 0x1cc, unk_1CC[0], uptr *);
    for (i = 0; i < 9; i++) {
        sprintf((char *)buf, R988C_FMT_REP(data), R988C_NAME(src, i));
        if (fn_1_45730((const char *)buf, &res) != 0) {
            v25C[0] = fn_1_45B2C(&res);
            v13C[0] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, v25C[0], R988C_FILE(data), 2454);
            DCFlushRange((void *)v13C[0], v25C[0] + 32);
            fn_1_458A0(&res, (void *)v13C[0], (v25C[0] + 31) & ~31, 0);
            fn_1_45850(&res);
        }
        sprintf((char *)buf, R988C_FMT_FZC(data), R988C_NAME(src, i));
        if (fn_1_45730((const char *)buf, &res) != 0) {
            v160[0] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x620, R988C_FILE(data), 2472);
            v184[0] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x1fc, R988C_FILE(data), 2473);
            v1A8[0] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x194, R988C_FILE(data), 2474);
            for (j = 0; j < 4; j++) {
                v1CC[j] = (uptr)fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0xc0, R988C_FILE(data), 2476);
            }
            fn_1_458A0(&res, (void *)R988C_8(ctx), (fn_1_45B2C(&res) + 31) & ~31, 0);
            fn_1_45850(&res);
            TITLE_SNAPSHOT_CONVERT((void *)R988C_8(ctx));
            base = R988C_8(ctx);
            fn_80008BA8((void *)v160[0], (void *)base, 0x5a0);
            fn_80008BA8((void *)v184[0], (void *)(base + 0x5a0), 0x1fc);
            dest = base + 0x79c;
            for (j = 0; j < 4; j++) {
                fn_80008BA8((void *)v1CC[j], (void *)dest, 0xc0);
                dest += 0xc0;
            }
            fn_80008BA8((void *)v1A8[0], (void *)dest, 0x194);
        }
        R988C_SRC_NEXT(src);
        v25C++;
        v13C++;
        v160++;
        v184++;
        v1A8++;
        v1CC += 4;
    }
}
/* fzgx:end fn_8_988C */

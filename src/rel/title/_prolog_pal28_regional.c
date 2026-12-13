/* PAL (GFZP01) code-only regional fragments of rel/title/_prolog.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "rel/title/globals.h"
#include "rel/main_rel/game_task.h"
#include "rel/title/title_state.h"
#include "rel/title/title_data_views.h"
struct fn_8_784_lbl_1_bss_6EAD0 {
    uptr unk_0;
};
struct fn_8_0_lbl_801A6D00 {
    f32 (*unk_0)[4];
};
typedef struct Sig_GXInitTexObj__GXTexObj {
    u32 dummy[8];
} Sig_GXInitTexObj_GXTexObj;
typedef enum Sig_GXInitTexObj__GXTexFmt {
    Sig_GXInitTexObj_GX_TF_I4 = 0x0,
    Sig_GXInitTexObj_GX_TF_I8 = 0x1,
    Sig_GXInitTexObj_GX_TF_IA4 = 0x2,
    Sig_GXInitTexObj_GX_TF_IA8 = 0x3,
    Sig_GXInitTexObj_GX_TF_RGB565 = 0x4,
    Sig_GXInitTexObj_GX_TF_RGB5A3 = 0x5,
    Sig_GXInitTexObj_GX_TF_RGBA8 = 0x6,
    Sig_GXInitTexObj_GX_TF_CMPR = 0xE,
    Sig_GXInitTexObj_GX_CTF_R4 = 0x0 | 0x20,
    Sig_GXInitTexObj_GX_CTF_RA4 = 0x2 | 0x20,
    Sig_GXInitTexObj_GX_CTF_RA8 = 0x3 | 0x20,
    Sig_GXInitTexObj_GX_CTF_YUVA8 = 0x6 | 0x20,
    Sig_GXInitTexObj_GX_CTF_A8 = 0x7 | 0x20,
    Sig_GXInitTexObj_GX_CTF_R8 = 0x8 | 0x20,
    Sig_GXInitTexObj_GX_CTF_G8 = 0x9 | 0x20,
    Sig_GXInitTexObj_GX_CTF_B8 = 0xA | 0x20,
    Sig_GXInitTexObj_GX_CTF_RG8 = 0xB | 0x20,
    Sig_GXInitTexObj_GX_CTF_GB8 = 0xC | 0x20,
    Sig_GXInitTexObj_GX_TF_Z8 = 0x1 | 0x10,
    Sig_GXInitTexObj_GX_TF_Z16 = 0x3 | 0x10,
    Sig_GXInitTexObj_GX_TF_Z24X8 = 0x6 | 0x10,
    Sig_GXInitTexObj_GX_CTF_Z4 = 0x0 | 0x10 | 0x20,
    Sig_GXInitTexObj_GX_CTF_Z8M = 0x9 | 0x10 | 0x20,
    Sig_GXInitTexObj_GX_CTF_Z8L = 0xA | 0x10 | 0x20,
    Sig_GXInitTexObj_GX_CTF_Z16L = 0xC | 0x10 | 0x20,
    Sig_GXInitTexObj_GX_TF_A8 = Sig_GXInitTexObj_GX_CTF_A8,
} Sig_GXInitTexObj_GXTexFmt;
typedef enum Sig_GXInitTexObj__GXTexWrapMode {
    Sig_GXInitTexObj_GX_CLAMP,
    Sig_GXInitTexObj_GX_REPEAT,
    Sig_GXInitTexObj_GX_MIRROR,
    Sig_GXInitTexObj_GX_MAX_TEXWRAPMODE,
} Sig_GXInitTexObj_GXTexWrapMode;
extern struct fn_8_0_lbl_801A6D00 lbl_801A6D00;
extern void GXInitTexObj(Sig_GXInitTexObj_GXTexObj *, void *, u16, u16, Sig_GXInitTexObj_GXTexFmt, Sig_GXInitTexObj_GXTexWrapMode, Sig_GXInitTexObj_GXTexWrapMode, u8);
#ifdef __MWERKS__
extern u32 lbl_8_bss_228;
extern u32 lbl_8_bss_22C;
#endif
extern f32 lbl_8_rodata_0[];
#ifndef __MWERKS__
extern const f32 lbl_8_rodata_1C;
extern const f32 lbl_8_rodata_38;
extern const f32 lbl_8_rodata_3C;
extern const f32 lbl_8_rodata_40;
extern const f32 lbl_8_rodata_44;
#endif
extern u8 lbl_1_bss_9C8[];
extern u8 lbl_1_bss_9F8[];
extern u8 lbl_1_bss_8B3A0[];
extern void fn_1_49410(void);
extern void fn_1_495C8(u8 value);
extern void fn_1_495FC(void);
extern void fn_1_4954C(f32 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4A0D8(const u8 *s);
extern void fn_1_49614(void);
extern u8 fn_8_1304__fzgx_offset_0[];
extern u8 fn_8_1344__fzgx_offset_0[];
extern u8 fn_8_1394__fzgx_offset_0[];
extern u8 fn_8_1C08__fzgx_offset_0[];
extern u8 fn_8_1C0C__fzgx_offset_0[];
extern u8 fn_8_1C10__fzgx_offset_0[];
extern u8 fn_8_1C14__fzgx_offset_0[];
extern u8 fn_8_1C18__fzgx_offset_0[];
extern u8 fn_8_1C90__fzgx_offset_0[];
extern u8 fn_8_1F64__fzgx_offset_0[];
extern u8 fn_8_1F74__fzgx_offset_0[];
extern u8 fn_8_1FB0__fzgx_offset_0[];
extern u8 fn_8_2120__fzgx_offset_0[];
extern u8 fn_8_25F8__fzgx_offset_0[];
extern u8 fn_8_2660__fzgx_offset_0[];
extern u8 fn_8_4E8C__fzgx_offset_0[];
extern u8 fn_8_4E90__fzgx_offset_0[];
extern u8 fn_8_4F64__fzgx_offset_0[];
extern u8 fn_8_516C__fzgx_offset_0[];
extern u8 fn_8_520C__fzgx_offset_0[];
extern u8 fn_8_5210__fzgx_offset_0[];
extern u8 fn_8_5214__fzgx_offset_0[];
extern u8 fn_8_5218__fzgx_offset_0[];
extern u8 fn_8_530C__fzgx_offset_0[];
extern u8 fn_8_5514__fzgx_offset_0[];
extern u8 fn_8_55CC__fzgx_offset_0[];
extern u8 fn_8_5608__fzgx_offset_0[];
extern u8 fn_8_5810__fzgx_offset_0[];
extern u8 fn_8_5B44__fzgx_offset_0[];
extern u8 fn_8_5C4C__fzgx_offset_0[];
extern u8 fn_8_5C50__fzgx_offset_0[];
extern u8 fn_8_BD8__fzgx_offset_0[];
extern u8 fn_8_BDC__fzgx_offset_0[];
extern u8 fn_8_BE0__fzgx_offset_0[];
extern u8 fn_8_BE4__fzgx_offset_0[];
extern u8 fn_8_EC4__fzgx_offset_0[];
extern u8 lbl_8_data_0__fzgx_offset_0[];
extern u8 lbl_8_data_108__fzgx_offset_0[];
extern u8 lbl_8_data_10__fzgx_offset_0[];
extern u8 lbl_8_data_118__fzgx_offset_0[];
extern u8 lbl_8_data_120__fzgx_offset_0[];
extern u8 lbl_8_data_12C__fzgx_offset_0[];
extern u8 lbl_8_data_134__fzgx_offset_0[];
extern u8 lbl_8_data_140__fzgx_offset_0[];
extern u8 lbl_8_data_150__fzgx_offset_0[];
extern u8 lbl_8_data_15C__fzgx_offset_0[];
extern u8 lbl_8_data_168__fzgx_offset_0[];
extern u8 lbl_8_data_170__fzgx_offset_0[];
extern u8 lbl_8_data_184__fzgx_offset_0[];
extern u8 lbl_8_data_194__fzgx_offset_0[];
extern u8 lbl_8_data_1A4__fzgx_offset_0[];
extern u8 lbl_8_data_1B0__fzgx_offset_0[];
extern u8 lbl_8_data_1BC__fzgx_offset_0[];
extern u8 lbl_8_data_1CC__fzgx_offset_0[];
extern u8 lbl_8_data_1C__fzgx_offset_0[];
extern u8 lbl_8_data_1D4__fzgx_offset_0[];
extern u8 lbl_8_data_1E0__fzgx_offset_0[];
extern u8 lbl_8_data_1E8__fzgx_offset_0[];
extern u8 lbl_8_data_1F0__fzgx_offset_0[];
extern u8 lbl_8_data_1F8__fzgx_offset_0[];
extern u8 lbl_8_data_28__fzgx_offset_0[];
extern u8 lbl_8_data_2B4__fzgx_offset_0[];
extern u8 lbl_8_data_2BC__fzgx_offset_0[];
extern u8 lbl_8_data_2C4__fzgx_offset_0[];
extern u8 lbl_8_data_2CC__fzgx_offset_0[];
extern u8 lbl_8_data_2D4__fzgx_offset_0[];
extern u8 lbl_8_data_2DC__fzgx_offset_0[];
extern u8 lbl_8_data_2E4__fzgx_offset_0[];
extern u8 lbl_8_data_2EC__fzgx_offset_0[];
extern u8 lbl_8_data_2F8__fzgx_offset_0[];
extern u8 lbl_8_data_300__fzgx_offset_0[];
extern u8 lbl_8_data_308__fzgx_offset_0[];
extern u8 lbl_8_data_310__fzgx_offset_0[];
extern u8 lbl_8_data_34__fzgx_offset_0[];
extern u8 lbl_8_data_3C__fzgx_offset_0[];
extern u8 lbl_8_data_44__fzgx_offset_0[];
extern u8 lbl_8_data_4C__fzgx_offset_0[];
extern u8 lbl_8_data_4__fzgx_offset_0[];
extern u8 lbl_8_data_54__fzgx_offset_0[];
extern u8 lbl_8_data_60__fzgx_offset_0[];
extern u8 lbl_8_data_70__fzgx_offset_0[];
extern u8 lbl_8_data_80__fzgx_offset_0[];
extern u8 lbl_8_data_88__fzgx_offset_0[];
extern u8 lbl_8_data_90__fzgx_offset_0[];
extern u8 lbl_8_data_9C__fzgx_offset_0[];
extern u8 lbl_8_data_A8__fzgx_offset_0[];
extern u8 lbl_8_data_B8__fzgx_offset_0[];
extern u8 lbl_8_data_C0__fzgx_offset_0[];
extern u8 lbl_8_data_CC__fzgx_offset_0[];
extern u8 lbl_8_data_D8__fzgx_offset_0[];
extern u8 lbl_8_data_E8__fzgx_offset_0[];
extern u8 lbl_8_data_F0__fzgx_offset_0[];
extern u8 lbl_8_data_FC__fzgx_offset_0[];
extern void fn_1_D0790(void);
#ifdef __MWERKS__
extern u8 lbl_8_bss_230;
#endif
extern struct fn_8_784_lbl_1_bss_6EAD0 lbl_1_bss_6EAD0;
extern s8 fn_1_5370(s8 arg0, s32 arg1);
extern void fn_1_A1588(void *h, u8 track);
extern int fn_8_4D8(u32 *obj);
extern int fn_8_6FC(void);
extern int fn_8_704(void);
extern s32 fn_8_754(void);
extern void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, s32 type);
extern u32 OSGetTick(void);
extern void lbl_8006D7F4(f32, f32, f32);
extern void lbl_8006DAEC(void);
extern void DCFlushRange(void *, u32);
extern void fn_800729B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80073678(u32 arg0);
extern void fn_80073778(void *obj, s32 index);
extern void fn_80073898(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80074660(u32 arg0);
extern void lbl_8006DB30(void);
extern void lbl_8006E15C(f32, f32, f32);
#ifdef __MWERKS__
extern u8 lbl_8_bss_C;
extern u8 lbl_8_bss_20[];
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_prime1(void);
#pragma section code_type ".text"
inline s32 fire_texel_offset(u32 x, u32 y, u32 buf);
inline s32 fire_row_offset(u32 x, u32 tile_y, u32 row, u32 buf);
inline s32 fire_row_byte_offset(u32 x, u32 tile_y, u32 row, u32 buf);
void fn_8_0(void);
extern uptr fn_8_0__fzgx_pool_data_lbl_8_data_0[246];
extern u32 fn_8_0__fzgx_pool_data_lbl_8_data_0_3D8[2];
extern u32 fn_8_0__fzgx_pool_data_lbl_8_data_0_3E0[3];
extern u32 fn_8_0__fzgx_pool_data_lbl_8_data_0_3EC[5];
extern u32 fn_8_0__fzgx_pool_data_lbl_8_data_0_400[4];
extern u32 fn_8_0__fzgx_pool_data_lbl_8_data_0_410[3];
extern u32 fn_8_0__fzgx_pool_data_lbl_8_data_0_41C[6];
#pragma section code_type ".fzgxpool"
void fzgx_data_layout_lbl_8_data_0(void);
#pragma section code_type ".text"
int fn_8_4D8(u32 *obj);
int fn_8_6FC(void);
struct fn_8_704_lbl_1_bss_9C8 {
    u8 pad_0[2];
    u8 fzgx_pad_before_unk_A[0x8];
    s8 unk_A;
};
struct fn_8_704_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    u16 unk_8;
};
struct fn_8_704_lbl_1_bss_8B3A0 {
    u8 pad_0[0x9E];
    s8 unk_9E;
};
#ifdef __MWERKS__
extern u8 lbl_8_bss_0;
#endif
int fn_8_704(void);
s32 fn_8_754(void);
void fn_8_784(GameTaskHooks *arg0);
#undef steps

/* fzgx:begin fn_8_6FC */
int fn_8_6FC(void) {
    return 0;
}
/* fzgx:end fn_8_6FC */

/* fzgx:begin fn_8_754 */
s32 fn_8_754(void) {
    lbl_8_bss_230 = 0;
    fn_1_D0790();
    return 0;
}
/* fzgx:end fn_8_754 */

/* fzgx:begin fn_8_784 */
void fn_8_784(GameTaskHooks *arg0) {
    arg0->unk_A8 = (GameTaskHook)fn_8_4D8;
    arg0->unk_C4 = (GameTaskHook)fn_8_704;
    arg0->unk_CC = (GameTaskHook)fn_8_6FC;
    arg0->unk_AC = fn_8_754;
    lbl_8_bss_228 = 0;
    lbl_8_bss_22C = -1;
    fn_1_5370(1, 0);
    arg0->flags = ((arg0->flags | 0x8200000) | 33033);
    fn_1_A1588( (void *)(*(uptr *)(lbl_1_bss_6EAD0.unk_0)), 1);
}
#undef steps
/* fzgx:end fn_8_784 */

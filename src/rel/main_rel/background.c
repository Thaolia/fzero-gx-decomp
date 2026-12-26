#include "types.h"
#include "version.h"
#include "fzgx_ppcfp_expr.h"
#include "gcmf_be.h"
#include "rel/main_rel/coli_course.h"
#include "mmu_addr.h"
#include "fzgx_interior.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/burner.h"
#include "rel/main_rel/burner_devices.h"
#include "fpscr.h"
#include "psvec.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/screen_effect.h"
#include "rel/main_rel/background.h"
#include "mathutil_lc.h"
#include "game/main_rel/car_types.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#include "rel/main_rel/game_mode.h"
#endif
#include "fzgx_layout.h"
#include "rel/main_rel/motasglist.h"
#include "fzgx_endian.h"
#include "rel/main_rel/skl_bones.h"
#include "rel/main_rel/bg_san_work.h"
#include "rel/main_rel/bg_san_b_work.h"
#include "rel/main_rel/bg_san_c_work.h"
#include "rel/main_rel/bg_san_d_work.h"
#include "rel/main_rel/bg_cas_d_work.h"
#include "rel/main_rel/sel_static_disp_work.h"
#include "rel/main_rel/scene_state.h"
#include "rel/main_rel/stage_object.h"






typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CCE8_Vec3;

typedef struct {
    u8 pad[0x1e];
    u8 count;
} Burner;

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9C724_Vec;

typedef struct {
    u8 unk_0;
    s8 unk_1;
} Obj9C;

/* a ColiModelFrame: its `object` (the loaded model) is at +8 on the console, past the widened name pointer here */
typedef struct fn_1_9AF80_Sub {
#if FZGX_RETAIL_LAYOUT
    u8 pad_0[0x8];
    u32 unk_8;
#else
    u8 pad_0[0x10];
    void *unk_8;
#endif
} fn_1_9AF80_Sub;

typedef struct fn_1_9AF80_Model {
    u8 pad_0[0x8];
    fn_1_9AF80_Sub *sub;
    u32 *flags;
} fn_1_9AF80_Model;

typedef struct fn_1_9AF80_Vec {
    f32 x, y, z;
} fn_1_9AF80_Vec;

typedef struct fn_1_9AF80_Track {
    s32 cursor[4];
    u32 count;
    void *keys;
} fn_1_9AF80_Track;

typedef struct fn_1_9AF80_Anim {
    f32 start;                      /* 0x00 */
    f32 end;                        /* 0x04 */
    s32 frame[4];                   /* 0x08 */
    u32 mask;                       /* 0x18 */
    fn_1_9AF80_Track scale[3];      /* 0x1C */
    fn_1_9AF80_Track rot[3];        /* 0x64 */
    fn_1_9AF80_Track pos[3];        /* 0xAC */
    fn_1_9AF80_Track visible;       /* 0xF4 */
    fn_1_9AF80_Track alpha;         /* 0x10C */
} fn_1_9AF80_Anim;

typedef struct fn_1_9AF80_Dest {
    void *unk_0[4];
    fn_1_9AF80_Vec pos;
    s16 rot[3];
    fn_1_9AF80_Vec scale;
} fn_1_9AF80_Dest;

/* a skeleton (frame is at 0x4C on the console; its pointers move it where they widen) */
typedef MotaSkel fn_1_9AF80_Owner;

typedef struct fn_1_9AF80_Entry {
    s32 lo;
    s32 hi;
    u8 unk_8;
    u8 unk_9;
    u8 pad_A;
    s8 hold;
    s32 frame[4];
} fn_1_9AF80_Entry;

typedef struct fn_1_9AF80_List {
    u32 unk_0;
    fn_1_9AF80_Owner *owner;
    s32 count;
    fn_1_9AF80_Entry *entries;
} fn_1_9AF80_List;

typedef struct fn_1_9AF80_Obj {
    u32 flags;                      /* 0x00 */
    u32 unk_4;
    fn_1_9AF80_Model *model;        /* 0x08 */
    fn_1_9AF80_Vec pos;             /* 0x0C */
    s16 rot[3];                     /* 0x18 */
    u16 mode;                       /* 0x1E */
    fn_1_9AF80_Vec scale;           /* 0x20 */
    f32 alpha;                      /* 0x2C */
    fn_1_9AF80_Anim *anim;          /* 0x30 */
    fn_1_9AF80_Dest *dest;          /* 0x34 */
    fn_1_9AF80_List *list;          /* 0x38 */
    void *unk_3C;
} fn_1_9AF80_Obj;

/* fn_1_9BBE4 walks these records by byte offset; the offsets follow the record's own layout */
enum fn_1_9AF80_ObjLayout {
    BO_MASK = (sptr)&((fn_1_9AF80_Obj *)0)->unk_4,
    BO_MODEL = (sptr)&((fn_1_9AF80_Obj *)0)->model,
    BO_POS = (sptr)&((fn_1_9AF80_Obj *)0)->pos,
    BO_ROT = (sptr)&((fn_1_9AF80_Obj *)0)->rot,
    BO_SCALE = (sptr)&((fn_1_9AF80_Obj *)0)->scale,
    BO_ALPHA = (sptr)&((fn_1_9AF80_Obj *)0)->alpha,
    BO_DEST = (sptr)&((fn_1_9AF80_Obj *)0)->dest,
    BO_LIST = (sptr)&((fn_1_9AF80_Obj *)0)->list,
    BO_MTX = (sptr)&((fn_1_9AF80_Obj *)0)->unk_3C,
    BO_SIZE = sizeof(fn_1_9AF80_Obj)
};

typedef struct {
    f32 x, y, z;
} fn_1_98E18_Vec;

typedef u32 (*FilterCallback)(u32, void *);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef struct {
    u32 flags;
    s32 count;
    void *nodes;
} EffectManager;

/* the course's group record (ColiGroup) at index 25/42 and a copy of its first element's third word */
typedef struct { u32 a; void *b; void *c; } BurnerResourceData;

typedef ColiGroup BurnerSavedResource;

#ifndef __MWERKS__
#include "rel/main_rel/data/lbl_1_data_2CB8C.h"
#include "rel/main_rel/data/lbl_1_data_2CBDC.h"
typedef union { BurnerResourceData v; } BurnerResourceView;
typedef union { BurnerSavedResource v; } BurnerSavedView;
_Static_assert(sizeof(BurnerResourceData) <= sizeof(ColiElem)
    && __builtin_offsetof(BurnerResourceData, b) == __builtin_offsetof(ColiElem, unk_4)
    && __builtin_offsetof(BurnerResourceData, c) == __builtin_offsetof(ColiElem, unk_8), "burner element view");
#endif

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Sig_fn_1_D7724_Vec3Bits;

typedef struct {
    u8 pad_0[0x214];
    u16 unk_214;
} fn_1_9C724_Car;

typedef CarProgress fn_1_9C724_Progress;

typedef struct {
    u8 unk_00[8];
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    f32 unk_14;
} Sig_fn_1_555D0_Object;

extern int sprintf(char *s, const char *format, ...);
extern s32 fn_1_46DC4(const char *path);
#ifdef __MWERKS__
extern u8 fn_1_101348__fzgx_offset_0[];
extern u8 fn_1_1013A0__fzgx_offset_0[];
extern u8 fn_1_1013C0__fzgx_offset_0[];
extern u8 fn_1_1013C4__fzgx_offset_0[];
extern u8 fn_1_101400__fzgx_offset_0[];
extern u8 fn_1_101404__fzgx_offset_0[];
extern u8 fn_1_101424__fzgx_offset_0[];
extern u8 fn_1_101428__fzgx_offset_0[];
extern u8 fn_1_101448__fzgx_offset_0[];
extern u8 fn_1_10144C__fzgx_offset_0[];
extern u8 fn_1_101454__fzgx_offset_0[];
extern u8 fn_1_150500__fzgx_offset_0[];
extern u8 fn_1_150518__fzgx_offset_0[];
extern u8 fn_1_150570__fzgx_offset_0[];
extern u8 fn_1_150574__fzgx_offset_0[];
extern u8 fn_1_1505B4__fzgx_offset_0[];
extern u8 fn_1_150608__fzgx_offset_0[];
extern u8 fn_1_150650__fzgx_offset_0[];
extern u8 fn_1_151764__fzgx_offset_0[];
extern u8 fn_1_15176C__fzgx_offset_0[];
extern u8 fn_1_153988__fzgx_offset_0[];
extern u8 fn_1_15398C__fzgx_offset_0[];
extern u8 fn_1_1539D0__fzgx_offset_0[];
extern u8 fn_1_153A28__fzgx_offset_0[];
extern u8 fn_1_153AAC__fzgx_offset_0[];
extern u8 fn_1_153AB0__fzgx_offset_0[];
extern u8 fn_1_153AF4__fzgx_offset_0[];
extern u8 fn_1_1543E8__fzgx_offset_0[];
extern u8 fn_1_154410__fzgx_offset_0[];
extern u8 fn_1_1586A8__fzgx_offset_0[];
extern u8 fn_1_1586AC__fzgx_offset_0[];
extern u8 fn_1_158980__fzgx_offset_0[];
extern u8 fn_1_158984__fzgx_offset_0[];
extern u8 fn_1_15903C__fzgx_offset_0[];
extern u8 fn_1_159040__fzgx_offset_0[];
extern u8 fn_1_159060__fzgx_offset_0[];
extern u8 fn_1_159064__fzgx_offset_0[];
extern u8 fn_1_15906C__fzgx_offset_0[];
extern u8 fn_1_15B428__fzgx_offset_0[];
extern u8 fn_1_15B42C__fzgx_offset_0[];
extern u8 fn_1_15B4F8__fzgx_offset_0[];
extern u8 fn_1_15B4FC__fzgx_offset_0[];
extern u8 fn_1_15B51C__fzgx_offset_0[];
extern u8 fn_1_15B520__fzgx_offset_0[];
extern u8 fn_1_15B540__fzgx_offset_0[];
extern u8 fn_1_15B698__fzgx_offset_0[];
extern u8 fn_1_15B70C__fzgx_offset_0[];
extern u8 fn_1_D3C00__fzgx_offset_0[];
extern u8 fn_1_D3C04__fzgx_offset_0[];
extern u8 fn_1_D3C58__fzgx_offset_0[];
extern u8 fn_1_D3CF4__fzgx_offset_0[];
extern u8 fn_1_D3DDC__fzgx_offset_0[];
extern u8 fn_1_D3E08__fzgx_offset_0[];
extern u8 fn_1_D3E8C__fzgx_offset_0[];
extern u8 fn_1_D5C68__fzgx_offset_0[];
extern u8 fn_1_D5C70__fzgx_offset_0[];
extern u8 fn_1_D720C__fzgx_offset_0[];
extern u8 fn_1_D7274__fzgx_offset_0[];
extern u8 fn_1_D744C__fzgx_offset_0[];
extern u8 fn_1_D74C4__fzgx_offset_0[];
extern u8 fn_1_D75CC__fzgx_offset_0[];
extern u8 fn_1_D7688__fzgx_offset_0[];
extern u8 fn_1_D76EC__fzgx_offset_0[];
extern u8 fn_1_D8F4C__fzgx_offset_0[];
extern u8 fn_1_D8FC4__fzgx_offset_0[];
extern u8 fn_1_DA7B8__fzgx_offset_0[];
extern u8 fn_1_DA7E4__fzgx_offset_0[];
extern u8 fn_1_DA9F0__fzgx_offset_0[];
extern u8 fn_1_DAA34__fzgx_offset_0[];
extern u8 fn_1_DAA58__fzgx_offset_0[];
extern u8 fn_1_DAAC4__fzgx_offset_0[];
extern u8 fn_1_DAAF8__fzgx_offset_0[];
extern u8 fn_1_DAB5C__fzgx_offset_0[];
extern u8 fn_1_DABB4__fzgx_offset_0[];
extern u8 fn_1_DAD68__fzgx_offset_0[];
extern u8 fn_1_DAD6C__fzgx_offset_0[];
extern u8 fn_1_DADA8__fzgx_offset_0[];
extern u8 fn_1_DAE24__fzgx_offset_0[];
extern u8 fn_1_DAEF8__fzgx_offset_0[];
extern u8 fn_1_DAEFC__fzgx_offset_0[];
extern u8 fn_1_DAF90__fzgx_offset_0[];
extern u8 fn_1_DC1B8__fzgx_offset_0[];
extern u8 fn_1_DC1C0__fzgx_offset_0[];
extern u8 fn_1_DC204__fzgx_offset_0[];
extern u8 fn_1_DC208__fzgx_offset_0[];
extern u8 fn_1_DC264__fzgx_offset_0[];
extern u8 fn_1_DC268__fzgx_offset_0[];
extern u8 fn_1_DC2F8__fzgx_offset_0[];
extern u8 fn_1_DC33C__fzgx_offset_0[];
extern u8 fn_1_DC3A0__fzgx_offset_0[];
extern u8 fn_1_DCB9C__fzgx_offset_0[];
extern u8 fn_1_DCBF4__fzgx_offset_0[];
extern u8 fn_1_F5AAC__fzgx_offset_0[];
extern u8 fn_1_F5AB0__fzgx_offset_0[];
extern u8 fn_1_F5AEC__fzgx_offset_0[];
extern u8 fn_1_F5AF0__fzgx_offset_0[];
extern u8 fn_1_F5B38__fzgx_offset_0[];
extern u8 fn_1_F5B3C__fzgx_offset_0[];
extern u8 fn_1_F5B84__fzgx_offset_0[];
extern u8 fn_1_F70C0__fzgx_offset_0[];
extern u8 fn_1_F70C8__fzgx_offset_0[];
extern u8 fn_1_FA6C0__fzgx_offset_0[];
extern u8 fn_1_FA75C__fzgx_offset_0[];
extern u8 fn_1_FA82C__fzgx_offset_0[];
extern u8 fn_1_FA830__fzgx_offset_0[];
extern u8 fn_1_FA854__fzgx_offset_0[];
extern u8 fn_1_FA878__fzgx_offset_0[];
extern u8 fn_1_FA898__fzgx_offset_0[];
extern u8 fn_1_FB770__fzgx_offset_0[];
extern u8 fn_1_FB798__fzgx_offset_0[];
extern u8 fn_1_FE5E0__fzgx_offset_0[];
extern u8 fn_1_FE5E4__fzgx_offset_0[];
extern u8 fn_1_FE640__fzgx_offset_0[];
extern u8 fn_1_FE644__fzgx_offset_0[];
extern u8 fn_1_FE780__fzgx_offset_0[];
extern u8 fn_1_FE784__fzgx_offset_0[];
extern u8 fn_1_FE7D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E968__fzgx_offset_0[];
extern u8 lbl_1_data_1E974__fzgx_offset_0[];
extern u8 lbl_1_data_1E980__fzgx_offset_0[];
extern u8 lbl_1_data_1E98C__fzgx_offset_0[];
extern u8 lbl_1_data_1E998__fzgx_offset_0[];
extern u8 lbl_1_data_1E9A4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9B0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9BC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9C8__fzgx_offset_0[];
extern u8 lbl_1_data_1E9D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9E0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9EC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9F8__fzgx_offset_0[];
extern u8 lbl_1_data_1EA04__fzgx_offset_0[];
extern u8 lbl_1_data_1EA10__fzgx_offset_0[];
extern u8 lbl_1_data_1EA1C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA34__fzgx_offset_0[];
extern u8 lbl_1_data_1EA40__fzgx_offset_0[];
extern u8 lbl_1_data_1EA4C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA58__fzgx_offset_0[];
extern u8 lbl_1_data_1EA64__fzgx_offset_0[];
extern u8 lbl_1_data_1ED48__fzgx_offset_0[];
extern u8 lbl_1_data_1ED54__fzgx_offset_0[];
extern u8 lbl_1_data_1ED60__fzgx_offset_0[];
extern u8 lbl_1_data_1ED6C__fzgx_offset_0[];
extern u8 lbl_1_data_1ED78__fzgx_offset_0[];
extern u8 lbl_1_data_1ED84__fzgx_offset_0[];
extern u8 lbl_1_data_1ED90__fzgx_offset_0[];
extern u8 lbl_1_data_1ED9C__fzgx_offset_0[];
extern u8 lbl_1_data_1EDA8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDB4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDC0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDCC__fzgx_offset_0[];
extern u8 lbl_1_data_1EDD8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDE4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDF0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDFC__fzgx_offset_0[];
extern u8 lbl_1_data_1EE08__fzgx_offset_0[];
extern u8 lbl_1_data_1EE14__fzgx_offset_0[];
extern u8 lbl_1_data_1EE20__fzgx_offset_0[];
extern u8 lbl_1_data_1EE2C__fzgx_offset_0[];
extern u8 lbl_1_data_1EE38__fzgx_offset_0[];
extern u8 lbl_1_data_2A0C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0E0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A0F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A10C__fzgx_offset_0[];
extern u8 lbl_1_data_2A13C__fzgx_offset_0[];
extern u8 lbl_1_data_2A144__fzgx_offset_0[];
extern u8 lbl_1_data_2A14C__fzgx_offset_0[];
extern u8 lbl_1_data_2A15C__fzgx_offset_0[];
extern u8 lbl_1_data_2A16C__fzgx_offset_0[];
extern u8 lbl_1_data_2A17C__fzgx_offset_0[];
extern u8 lbl_1_data_2A18C__fzgx_offset_0[];
extern u8 lbl_1_data_2A19C__fzgx_offset_0[];
extern u8 lbl_1_data_2A1AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A200__fzgx_offset_0[];
extern u8 lbl_1_data_2A210__fzgx_offset_0[];
extern u8 lbl_1_data_2A21C__fzgx_offset_0[];
extern u8 lbl_1_data_2A228__fzgx_offset_0[];
extern u8 lbl_1_data_2A234__fzgx_offset_0[];
extern u8 lbl_1_data_2A240__fzgx_offset_0[];
extern u8 lbl_1_data_2A250__fzgx_offset_0[];
extern u8 lbl_1_data_2A260__fzgx_offset_0[];
extern u8 lbl_1_data_2A270__fzgx_offset_0[];
extern u8 lbl_1_data_2A280__fzgx_offset_0[];
extern u8 lbl_1_data_2A290__fzgx_offset_0[];
extern u8 lbl_1_data_2A2A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A30C__fzgx_offset_0[];
extern u8 lbl_1_data_2A314__fzgx_offset_0[];
extern u8 lbl_1_data_2A31C__fzgx_offset_0[];
extern u8 lbl_1_data_2A32C__fzgx_offset_0[];
extern u8 lbl_1_data_2A33C__fzgx_offset_0[];
extern u8 lbl_1_data_2A34C__fzgx_offset_0[];
extern u8 lbl_1_data_2A35C__fzgx_offset_0[];
extern u8 lbl_1_data_2A37C__fzgx_offset_0[];
extern u8 lbl_1_data_2A384__fzgx_offset_0[];
extern u8 lbl_1_data_2A3B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3CC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A40C__fzgx_offset_0[];
extern u8 lbl_1_data_2A41C__fzgx_offset_0[];
extern u8 lbl_1_data_2A444__fzgx_offset_0[];
extern u8 lbl_1_data_2A46C__fzgx_offset_0[];
extern u8 lbl_1_data_2A474__fzgx_offset_0[];
extern u8 lbl_1_data_2A47C__fzgx_offset_0[];
extern u8 lbl_1_data_2A484__fzgx_offset_0[];
extern u8 lbl_1_data_2A494__fzgx_offset_0[];
extern u8 lbl_1_data_2A49C__fzgx_offset_0[];
extern u8 lbl_1_data_2A4B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A4D4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4E8__fzgx_offset_0[];
extern u8 lbl_1_data_2A508__fzgx_offset_0[];
extern u8 lbl_1_data_2A518__fzgx_offset_0[];
extern u8 lbl_1_data_2A528__fzgx_offset_0[];
extern u8 lbl_1_data_2A530__fzgx_offset_0[];
extern u8 lbl_1_data_2A538__fzgx_offset_0[];
extern u8 lbl_1_data_2A544__fzgx_offset_0[];
extern u8 lbl_1_data_2A55C__fzgx_offset_0[];
extern u8 lbl_1_data_2A570__fzgx_offset_0[];
extern u8 lbl_1_data_2A580__fzgx_offset_0[];
extern u8 lbl_1_data_2A5D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A5DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A608__fzgx_offset_0[];
extern u8 lbl_1_data_2A618__fzgx_offset_0[];
extern u8 lbl_1_data_2A624__fzgx_offset_0[];
extern u8 lbl_1_data_2A62C__fzgx_offset_0[];
extern u8 lbl_1_data_2A664__fzgx_offset_0[];
extern u8 lbl_1_data_2A66C__fzgx_offset_0[];
extern u8 lbl_1_data_2A674__fzgx_offset_0[];
extern u8 lbl_1_data_2A684__fzgx_offset_0[];
extern u8 lbl_1_data_2A690__fzgx_offset_0[];
extern u8 lbl_1_data_2A69C__fzgx_offset_0[];
extern u8 lbl_1_data_2A6A8__fzgx_offset_0[];
extern u8 lbl_1_data_2A6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A6C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A700__fzgx_offset_0[];
extern u8 lbl_1_data_2A70C__fzgx_offset_0[];
extern u8 lbl_1_data_2A718__fzgx_offset_0[];
extern u8 lbl_1_data_2A724__fzgx_offset_0[];
extern u8 lbl_1_data_2A730__fzgx_offset_0[];
extern u8 lbl_1_data_2A740__fzgx_offset_0[];
extern u8 lbl_1_data_2A74C__fzgx_offset_0[];
extern u8 lbl_1_data_2A758__fzgx_offset_0[];
extern u8 lbl_1_data_2A764__fzgx_offset_0[];
extern u8 lbl_1_data_2A774__fzgx_offset_0[];
extern u8 lbl_1_data_2A980__fzgx_offset_0[];
extern u8 lbl_1_data_2A988__fzgx_offset_0[];
extern u8 lbl_1_data_2A994__fzgx_offset_0[];
extern u8 lbl_1_data_2A9A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2A9C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A9D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9F8__fzgx_offset_0[];
extern u8 lbl_1_data_2AA04__fzgx_offset_0[];
extern u8 lbl_1_data_2AA14__fzgx_offset_0[];
extern u8 lbl_1_data_2AA7C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA8C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA9C__fzgx_offset_0[];
extern u8 lbl_1_data_2AAAC__fzgx_offset_0[];
extern u8 lbl_1_data_2AABC__fzgx_offset_0[];
extern u8 lbl_1_data_2AAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2AAE4__fzgx_offset_0[];
extern u8 lbl_1_data_2AAF8__fzgx_offset_0[];
extern u8 lbl_1_data_2AB08__fzgx_offset_0[];
extern u8 lbl_1_data_2AB1C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB40__fzgx_offset_0[];
extern u8 lbl_1_data_2AEC4__fzgx_offset_0[];
extern u8 lbl_1_data_2AECC__fzgx_offset_0[];
extern u8 lbl_1_data_2AED4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE0__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE8__fzgx_offset_0[];
extern u8 lbl_1_data_2AEF4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEFC__fzgx_offset_0[];
extern u8 lbl_1_data_2AF04__fzgx_offset_0[];
extern u8 lbl_1_data_2AF10__fzgx_offset_0[];
extern u8 lbl_1_data_2AF18__fzgx_offset_0[];
extern u8 lbl_1_data_2AF20__fzgx_offset_0[];
extern u8 lbl_1_data_2AF2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF34__fzgx_offset_0[];
extern u8 lbl_1_data_2AF3C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF44__fzgx_offset_0[];
extern u8 lbl_1_data_2AF4C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF54__fzgx_offset_0[];
extern u8 lbl_1_data_2AF60__fzgx_offset_0[];
extern u8 lbl_1_data_2AF68__fzgx_offset_0[];
extern u8 lbl_1_data_2B15C__fzgx_offset_0[];
extern u8 lbl_1_data_2B160__fzgx_offset_0[];
extern u8 lbl_1_data_2B16C__fzgx_offset_0[];
extern u8 lbl_1_data_2B178__fzgx_offset_0[];
extern u8 lbl_1_data_2B184__fzgx_offset_0[];
extern u8 lbl_1_data_2B190__fzgx_offset_0[];
extern u8 lbl_1_data_2B19C__fzgx_offset_0[];
extern u8 lbl_1_data_2B1A8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B1D0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1F0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B208__fzgx_offset_0[];
extern u8 lbl_1_data_2B218__fzgx_offset_0[];
extern u8 lbl_1_data_2B220__fzgx_offset_0[];
extern u8 lbl_1_data_2B230__fzgx_offset_0[];
extern u8 lbl_1_data_2B240__fzgx_offset_0[];
extern u8 lbl_1_data_2B248__fzgx_offset_0[];
extern u8 lbl_1_data_2B258__fzgx_offset_0[];
extern u8 lbl_1_data_2B268__fzgx_offset_0[];
extern u8 lbl_1_data_2B274__fzgx_offset_0[];
extern u8 lbl_1_data_2B284__fzgx_offset_0[];
extern u8 lbl_1_data_2B294__fzgx_offset_0[];
extern u8 lbl_1_data_2B2A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B474__fzgx_offset_0[];
extern u8 lbl_1_data_2B47C__fzgx_offset_0[];
extern u8 lbl_1_data_2B48C__fzgx_offset_0[];
extern u8 lbl_1_data_2B49C__fzgx_offset_0[];
extern u8 lbl_1_data_2B4AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4BC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B50C__fzgx_offset_0[];
extern u8 lbl_1_data_2B520__fzgx_offset_0[];
extern u8 lbl_1_data_2B530__fzgx_offset_0[];
extern u8 lbl_1_data_2B540__fzgx_offset_0[];
extern u8 lbl_1_data_2B550__fzgx_offset_0[];
extern u8 lbl_1_data_2B560__fzgx_offset_0[];
extern u8 lbl_1_data_2B574__fzgx_offset_0[];
extern u8 lbl_1_data_2B584__fzgx_offset_0[];
extern u8 lbl_1_data_2B594__fzgx_offset_0[];
extern u8 lbl_1_data_2B5A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5D4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5E4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B604__fzgx_offset_0[];
extern u8 lbl_1_data_2B614__fzgx_offset_0[];
extern u8 lbl_1_data_2B624__fzgx_offset_0[];
extern u8 lbl_1_data_2B634__fzgx_offset_0[];
extern u8 lbl_1_data_2B644__fzgx_offset_0[];
extern u8 lbl_1_data_2B654__fzgx_offset_0[];
extern u8 lbl_1_data_2B664__fzgx_offset_0[];
extern u8 lbl_1_data_2B678__fzgx_offset_0[];
extern u8 lbl_1_data_2B68C__fzgx_offset_0[];
extern u8 lbl_1_data_2B6A0__fzgx_offset_0[];
extern u8 lbl_1_data_2B6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B6C8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6E8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2B708__fzgx_offset_0[];
extern u8 lbl_1_data_2B718__fzgx_offset_0[];
extern u8 lbl_1_data_2B728__fzgx_offset_0[];
extern u8 lbl_1_data_2B738__fzgx_offset_0[];
extern u8 lbl_1_data_2B748__fzgx_offset_0[];
extern u8 lbl_1_data_2B758__fzgx_offset_0[];
extern u8 lbl_1_data_2B768__fzgx_offset_0[];
extern u8 lbl_1_data_2B77C__fzgx_offset_0[];
extern u8 lbl_1_data_2B790__fzgx_offset_0[];
extern u8 lbl_1_data_2B7A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B7B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B7CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B7E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B7F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B808__fzgx_offset_0[];
extern u8 lbl_1_data_2B81C__fzgx_offset_0[];
extern u8 lbl_1_data_2B830__fzgx_offset_0[];
extern u8 lbl_1_data_2B840__fzgx_offset_0[];
extern u8 lbl_1_data_2B850__fzgx_offset_0[];
extern u8 lbl_1_data_2B860__fzgx_offset_0[];
extern u8 lbl_1_data_2B870__fzgx_offset_0[];
extern u8 lbl_1_data_2B884__fzgx_offset_0[];
extern u8 lbl_1_data_2B894__fzgx_offset_0[];
extern u8 lbl_1_data_2B8A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B8EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B900__fzgx_offset_0[];
extern u8 lbl_1_data_2B914__fzgx_offset_0[];
extern u8 lbl_1_data_2B928__fzgx_offset_0[];
extern u8 lbl_1_data_2B93C__fzgx_offset_0[];
extern u8 lbl_1_data_2B948__fzgx_offset_0[];
extern u8 lbl_1_data_2B954__fzgx_offset_0[];
extern u8 lbl_1_data_2B960__fzgx_offset_0[];
extern u8 lbl_1_data_2B96C__fzgx_offset_0[];
extern u8 lbl_1_data_2B97C__fzgx_offset_0[];
extern u8 lbl_1_data_2B990__fzgx_offset_0[];
extern u8 lbl_1_data_2B9A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B9CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9F0__fzgx_offset_0[];
extern u8 lbl_1_data_2BA04__fzgx_offset_0[];
extern u8 lbl_1_data_2BA18__fzgx_offset_0[];
extern u8 lbl_1_data_2BA2C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA40__fzgx_offset_0[];
extern u8 lbl_1_data_2BA4C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA58__fzgx_offset_0[];
extern u8 lbl_1_data_2BA64__fzgx_offset_0[];
extern u8 lbl_1_data_2BA70__fzgx_offset_0[];
extern u8 lbl_1_data_2BA80__fzgx_offset_0[];
extern u8 lbl_1_data_2BA94__fzgx_offset_0[];
extern u8 lbl_1_data_2BAA8__fzgx_offset_0[];
extern u8 lbl_1_data_2BABC__fzgx_offset_0[];
extern u8 lbl_1_data_2BAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BAE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BAFC__fzgx_offset_0[];
extern u8 lbl_1_data_2BB10__fzgx_offset_0[];
extern u8 lbl_1_data_2BB24__fzgx_offset_0[];
extern u8 lbl_1_data_2BB38__fzgx_offset_0[];
extern u8 lbl_1_data_2BB48__fzgx_offset_0[];
extern u8 lbl_1_data_2BB58__fzgx_offset_0[];
extern u8 lbl_1_data_2BB68__fzgx_offset_0[];
extern u8 lbl_1_data_2BB78__fzgx_offset_0[];
extern u8 lbl_1_data_2BB88__fzgx_offset_0[];
extern u8 lbl_1_data_2BB9C__fzgx_offset_0[];
extern u8 lbl_1_data_2BBB0__fzgx_offset_0[];
extern u8 lbl_1_data_2BBC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BBD8__fzgx_offset_0[];
extern u8 lbl_1_data_2BBEC__fzgx_offset_0[];
extern u8 lbl_1_data_2BC00__fzgx_offset_0[];
extern u8 lbl_1_data_2BC14__fzgx_offset_0[];
extern u8 lbl_1_data_2BC28__fzgx_offset_0[];
extern u8 lbl_1_data_2BC3C__fzgx_offset_0[];
extern u8 lbl_1_data_2BC50__fzgx_offset_0[];
extern u8 lbl_1_data_2BC64__fzgx_offset_0[];
extern u8 lbl_1_data_2BC78__fzgx_offset_0[];
extern u8 lbl_1_data_2BC8C__fzgx_offset_0[];
extern u8 lbl_1_data_2BCA0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCB4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCDC__fzgx_offset_0[];
extern u8 lbl_1_data_2BCE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BCF4__fzgx_offset_0[];
extern u8 lbl_1_data_2BD00__fzgx_offset_0[];
extern u8 lbl_1_data_2BD10__fzgx_offset_0[];
extern u8 lbl_1_data_2BD20__fzgx_offset_0[];
extern u8 lbl_1_data_2BD30__fzgx_offset_0[];
extern u8 lbl_1_data_2BD40__fzgx_offset_0[];
extern u8 lbl_1_data_2C7BC__fzgx_offset_0[];
extern u8 lbl_1_data_2C7C0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E4__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E8__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F8__fzgx_offset_0[];
extern u8 lbl_1_data_2C804__fzgx_offset_0[];
extern u8 lbl_1_data_2C80C__fzgx_offset_0[];
extern u8 lbl_1_data_2C818__fzgx_offset_0[];
extern u8 lbl_1_data_2C824__fzgx_offset_0[];
extern u8 lbl_1_data_2C86C__fzgx_offset_0[];
extern u8 lbl_1_data_2C870__fzgx_offset_0[];
extern u8 lbl_1_data_2C890__fzgx_offset_0[];
extern u8 lbl_1_data_2C8B0__fzgx_offset_0[];
extern u8 lbl_1_data_2C8D0__fzgx_offset_0[];
#else
extern u8 fn_1_101348__fzgx_offset_0[] __asm__("fn_1_101348");
extern u8 fn_1_1013A0__fzgx_offset_0[] __asm__("fn_1_1013A0");
extern u8 fn_1_1013C0__fzgx_offset_0[] __asm__("fn_1_1013C0");
extern u8 fn_1_1013C4__fzgx_offset_0[] __asm__("fn_1_1013C4");
extern u8 fn_1_101400__fzgx_offset_0[] __asm__("fn_1_101400");
extern u8 fn_1_101404__fzgx_offset_0[] __asm__("fn_1_101404");
extern u8 fn_1_101424__fzgx_offset_0[] __asm__("fn_1_101424");
extern u8 fn_1_101428__fzgx_offset_0[] __asm__("fn_1_101428");
extern u8 fn_1_101448__fzgx_offset_0[] __asm__("fn_1_101448");
extern u8 fn_1_10144C__fzgx_offset_0[] __asm__("fn_1_10144C");
extern u8 fn_1_101454__fzgx_offset_0[] __asm__("fn_1_101454");
extern u8 fn_1_150500__fzgx_offset_0[] __asm__("fn_1_150500");
extern u8 fn_1_150518__fzgx_offset_0[] __asm__("fn_1_150518");
extern u8 fn_1_150570__fzgx_offset_0[] __asm__("fn_1_150570");
extern u8 fn_1_150574__fzgx_offset_0[] __asm__("fn_1_150574");
extern u8 fn_1_1505B4__fzgx_offset_0[] __asm__("fn_1_1505B4");
extern u8 fn_1_150608__fzgx_offset_0[] __asm__("fn_1_150608");
extern u8 fn_1_150650__fzgx_offset_0[] __asm__("fn_1_150650");
extern u8 fn_1_151764__fzgx_offset_0[] __asm__("fn_1_151764");
extern u8 fn_1_15176C__fzgx_offset_0[] __asm__("fn_1_15176C");
extern u8 fn_1_153988__fzgx_offset_0[] __asm__("fn_1_153988");
extern u8 fn_1_15398C__fzgx_offset_0[] __asm__("fn_1_15398C");
extern u8 fn_1_1539D0__fzgx_offset_0[] __asm__("fn_1_1539D0");
extern u8 fn_1_153A28__fzgx_offset_0[] __asm__("fn_1_153A28");
extern u8 fn_1_153AAC__fzgx_offset_0[] __asm__("fn_1_153AAC");
extern u8 fn_1_153AB0__fzgx_offset_0[] __asm__("fn_1_153AB0");
extern u8 fn_1_153AF4__fzgx_offset_0[] __asm__("fn_1_153AF4");
extern u8 fn_1_1543E8__fzgx_offset_0[] __asm__("fn_1_1543E8");
extern u8 fn_1_154410__fzgx_offset_0[] __asm__("fn_1_154410");
extern u8 fn_1_1586A8__fzgx_offset_0[] __asm__("fn_1_1586A8");
extern u8 fn_1_1586AC__fzgx_offset_0[] __asm__("fn_1_1586AC");
extern u8 fn_1_158980__fzgx_offset_0[] __asm__("fn_1_158980");
extern u8 fn_1_158984__fzgx_offset_0[] __asm__("fn_1_158984");
extern u8 fn_1_15903C__fzgx_offset_0[] __asm__("fn_1_15903C");
extern u8 fn_1_159040__fzgx_offset_0[] __asm__("fn_1_159040");
extern u8 fn_1_159060__fzgx_offset_0[] __asm__("fn_1_159060");
extern u8 fn_1_159064__fzgx_offset_0[] __asm__("fn_1_159064");
extern u8 fn_1_15906C__fzgx_offset_0[] __asm__("fn_1_15906C");
extern u8 fn_1_15B428__fzgx_offset_0[] __asm__("fn_1_15B428");
extern u8 fn_1_15B42C__fzgx_offset_0[] __asm__("fn_1_15B42C");
extern u8 fn_1_15B4F8__fzgx_offset_0[] __asm__("fn_1_15B4F8");
extern u8 fn_1_15B4FC__fzgx_offset_0[] __asm__("fn_1_15B4FC");
extern u8 fn_1_15B51C__fzgx_offset_0[] __asm__("fn_1_15B51C");
extern u8 fn_1_15B520__fzgx_offset_0[] __asm__("fn_1_15B520");
extern u8 fn_1_15B540__fzgx_offset_0[] __asm__("fn_1_15B540");
extern u8 fn_1_15B698__fzgx_offset_0[] __asm__("fn_1_15B698");
extern u8 fn_1_15B70C__fzgx_offset_0[] __asm__("fn_1_15B70C");
extern u8 fn_1_D3C00__fzgx_offset_0[] __asm__("fn_1_D3C00");
extern u8 fn_1_D3C04__fzgx_offset_0[] __asm__("fn_1_D3C04");
extern u8 fn_1_D3C58__fzgx_offset_0[] __asm__("fn_1_D3C58");
extern u8 fn_1_D3CF4__fzgx_offset_0[] __asm__("fn_1_D3CF4");
extern u8 fn_1_D3DDC__fzgx_offset_0[] __asm__("fn_1_D3DDC");
extern u8 fn_1_D3E08__fzgx_offset_0[] __asm__("fn_1_D3E08");
extern u8 fn_1_D3E8C__fzgx_offset_0[] __asm__("fn_1_D3E8C");
extern u8 fn_1_D5C68__fzgx_offset_0[] __asm__("fn_1_D5C68");
extern u8 fn_1_D5C70__fzgx_offset_0[] __asm__("fn_1_D5C70");
extern u8 fn_1_D720C__fzgx_offset_0[] __asm__("fn_1_D720C");
extern u8 fn_1_D7274__fzgx_offset_0[] __asm__("fn_1_D7274");
extern u8 fn_1_D744C__fzgx_offset_0[] __asm__("fn_1_D744C");
extern u8 fn_1_D74C4__fzgx_offset_0[] __asm__("fn_1_D74C4");
extern u8 fn_1_D75CC__fzgx_offset_0[] __asm__("fn_1_D75CC");
extern u8 fn_1_D7688__fzgx_offset_0[] __asm__("fn_1_D7688");
extern u8 fn_1_D76EC__fzgx_offset_0[] __asm__("fn_1_D76EC");
extern u8 fn_1_D8F4C__fzgx_offset_0[] __asm__("fn_1_D8F4C");
extern u8 fn_1_D8FC4__fzgx_offset_0[] __asm__("fn_1_D8FC4");
extern u8 fn_1_DA7B8__fzgx_offset_0[] __asm__("fn_1_DA7B8");
extern u8 fn_1_DA7E4__fzgx_offset_0[] __asm__("fn_1_DA7E4");
extern u8 fn_1_DA9F0__fzgx_offset_0[] __asm__("fn_1_DA9F0");
extern u8 fn_1_DAA34__fzgx_offset_0[] __asm__("fn_1_DAA34");
extern u8 fn_1_DAA58__fzgx_offset_0[] __asm__("fn_1_DAA58");
extern u8 fn_1_DAAC4__fzgx_offset_0[] __asm__("fn_1_DAAC4");
extern u8 fn_1_DAAF8__fzgx_offset_0[] __asm__("fn_1_DAAF8");
extern u8 fn_1_DAB5C__fzgx_offset_0[] __asm__("fn_1_DAB5C");
extern u8 fn_1_DABB4__fzgx_offset_0[] __asm__("fn_1_DABB4");
extern u8 fn_1_DAD68__fzgx_offset_0[] __asm__("fn_1_DAD68");
extern u8 fn_1_DAD6C__fzgx_offset_0[] __asm__("fn_1_DAD6C");
extern u8 fn_1_DADA8__fzgx_offset_0[] __asm__("fn_1_DADA8");
extern u8 fn_1_DAE24__fzgx_offset_0[] __asm__("fn_1_DAE24");
extern u8 fn_1_DAEF8__fzgx_offset_0[] __asm__("fn_1_DAEF8");
extern u8 fn_1_DAEFC__fzgx_offset_0[] __asm__("fn_1_DAEFC");
extern u8 fn_1_DAF90__fzgx_offset_0[] __asm__("fn_1_DAF90");
extern u8 fn_1_DC1B8__fzgx_offset_0[] __asm__("fn_1_DC1B8");
extern u8 fn_1_DC1C0__fzgx_offset_0[] __asm__("fn_1_DC1C0");
extern u8 fn_1_DC204__fzgx_offset_0[] __asm__("fn_1_DC204");
extern u8 fn_1_DC208__fzgx_offset_0[] __asm__("fn_1_DC208");
extern u8 fn_1_DC264__fzgx_offset_0[] __asm__("fn_1_DC264");
extern u8 fn_1_DC268__fzgx_offset_0[] __asm__("fn_1_DC268");
extern u8 fn_1_DC2F8__fzgx_offset_0[] __asm__("fn_1_DC2F8");
extern u8 fn_1_DC33C__fzgx_offset_0[] __asm__("fn_1_DC33C");
extern u8 fn_1_DC3A0__fzgx_offset_0[] __asm__("fn_1_DC3A0");
extern u8 fn_1_DCB9C__fzgx_offset_0[] __asm__("fn_1_DCB9C");
extern u8 fn_1_DCBF4__fzgx_offset_0[] __asm__("fn_1_DCBF4");
extern u8 fn_1_F5AAC__fzgx_offset_0[] __asm__("fn_1_F5AAC");
extern u8 fn_1_F5AB0__fzgx_offset_0[] __asm__("fn_1_F5AB0");
extern u8 fn_1_F5AEC__fzgx_offset_0[] __asm__("fn_1_F5AEC");
extern u8 fn_1_F5AF0__fzgx_offset_0[] __asm__("fn_1_F5AF0");
extern u8 fn_1_F5B38__fzgx_offset_0[] __asm__("fn_1_F5B38");
extern u8 fn_1_F5B3C__fzgx_offset_0[] __asm__("fn_1_F5B3C");
extern u8 fn_1_F5B84__fzgx_offset_0[] __asm__("fn_1_F5B84");
extern u8 fn_1_F70C0__fzgx_offset_0[] __asm__("fn_1_F70C0");
extern u8 fn_1_F70C8__fzgx_offset_0[] __asm__("fn_1_F70C8");
extern u8 fn_1_FA6C0__fzgx_offset_0[] __asm__("fn_1_FA6C0");
extern u8 fn_1_FA75C__fzgx_offset_0[] __asm__("fn_1_FA75C");
extern u8 fn_1_FA82C__fzgx_offset_0[] __asm__("fn_1_FA82C");
extern u8 fn_1_FA830__fzgx_offset_0[] __asm__("fn_1_FA830");
extern u8 fn_1_FA854__fzgx_offset_0[] __asm__("fn_1_FA854");
extern u8 fn_1_FA878__fzgx_offset_0[] __asm__("fn_1_FA878");
extern u8 fn_1_FA898__fzgx_offset_0[] __asm__("fn_1_FA898");
extern u8 fn_1_FB770__fzgx_offset_0[] __asm__("fn_1_FB770");
extern u8 fn_1_FB798__fzgx_offset_0[] __asm__("fn_1_FB798");
extern u8 fn_1_FE5E0__fzgx_offset_0[] __asm__("fn_1_FE5E0");
extern u8 fn_1_FE5E4__fzgx_offset_0[] __asm__("fn_1_FE5E4");
extern u8 fn_1_FE640__fzgx_offset_0[] __asm__("fn_1_FE640");
extern u8 fn_1_FE644__fzgx_offset_0[] __asm__("fn_1_FE644");
extern u8 fn_1_FE780__fzgx_offset_0[] __asm__("fn_1_FE780");
extern u8 fn_1_FE784__fzgx_offset_0[] __asm__("fn_1_FE784");
extern u8 fn_1_FE7D4__fzgx_offset_0[] __asm__("fn_1_FE7D4");
extern u8 lbl_1_data_1E968__fzgx_offset_0[] __asm__("lbl_1_data_1E968");
extern u8 lbl_1_data_1E974__fzgx_offset_0[] __asm__("lbl_1_data_1E974");
extern u8 lbl_1_data_1E980__fzgx_offset_0[] __asm__("lbl_1_data_1E980");
extern u8 lbl_1_data_1E98C__fzgx_offset_0[] __asm__("lbl_1_data_1E98C");
extern u8 lbl_1_data_1E998__fzgx_offset_0[] __asm__("lbl_1_data_1E998");
extern u8 lbl_1_data_1E9A4__fzgx_offset_0[] __asm__("lbl_1_data_1E9A4");
extern u8 lbl_1_data_1E9B0__fzgx_offset_0[] __asm__("lbl_1_data_1E9B0");
extern u8 lbl_1_data_1E9BC__fzgx_offset_0[] __asm__("lbl_1_data_1E9BC");
extern u8 lbl_1_data_1E9C8__fzgx_offset_0[] __asm__("lbl_1_data_1E9C8");
extern u8 lbl_1_data_1E9D4__fzgx_offset_0[] __asm__("lbl_1_data_1E9D4");
extern u8 lbl_1_data_1E9E0__fzgx_offset_0[] __asm__("lbl_1_data_1E9E0");
extern u8 lbl_1_data_1E9EC__fzgx_offset_0[] __asm__("lbl_1_data_1E9EC");
extern u8 lbl_1_data_1E9F8__fzgx_offset_0[] __asm__("lbl_1_data_1E9F8");
extern u8 lbl_1_data_1EA04__fzgx_offset_0[] __asm__("lbl_1_data_1EA04");
extern u8 lbl_1_data_1EA10__fzgx_offset_0[] __asm__("lbl_1_data_1EA10");
extern u8 lbl_1_data_1EA1C__fzgx_offset_0[] __asm__("lbl_1_data_1EA1C");
extern u8 lbl_1_data_1EA34__fzgx_offset_0[] __asm__("lbl_1_data_1EA34");
extern u8 lbl_1_data_1EA40__fzgx_offset_0[] __asm__("lbl_1_data_1EA40");
extern u8 lbl_1_data_1EA4C__fzgx_offset_0[] __asm__("lbl_1_data_1EA4C");
extern u8 lbl_1_data_1EA58__fzgx_offset_0[] __asm__("lbl_1_data_1EA58");
extern u8 lbl_1_data_1EA64__fzgx_offset_0[] __asm__("lbl_1_data_1EA64");
extern u8 lbl_1_data_1ED48__fzgx_offset_0[] __asm__("lbl_1_data_1ED48");
extern u8 lbl_1_data_1ED54__fzgx_offset_0[] __asm__("lbl_1_data_1ED54");
extern u8 lbl_1_data_1ED60__fzgx_offset_0[] __asm__("lbl_1_data_1ED60");
extern u8 lbl_1_data_1ED6C__fzgx_offset_0[] __asm__("lbl_1_data_1ED6C");
extern u8 lbl_1_data_1ED78__fzgx_offset_0[] __asm__("lbl_1_data_1ED78");
extern u8 lbl_1_data_1ED84__fzgx_offset_0[] __asm__("lbl_1_data_1ED84");
extern u8 lbl_1_data_1ED90__fzgx_offset_0[] __asm__("lbl_1_data_1ED90");
extern u8 lbl_1_data_1ED9C__fzgx_offset_0[] __asm__("lbl_1_data_1ED9C");
extern u8 lbl_1_data_1EDA8__fzgx_offset_0[] __asm__("lbl_1_data_1EDA8");
extern u8 lbl_1_data_1EDB4__fzgx_offset_0[] __asm__("lbl_1_data_1EDB4");
extern u8 lbl_1_data_1EDC0__fzgx_offset_0[] __asm__("lbl_1_data_1EDC0");
extern u8 lbl_1_data_1EDCC__fzgx_offset_0[] __asm__("lbl_1_data_1EDCC");
extern u8 lbl_1_data_1EDD8__fzgx_offset_0[] __asm__("lbl_1_data_1EDD8");
extern u8 lbl_1_data_1EDE4__fzgx_offset_0[] __asm__("lbl_1_data_1EDE4");
extern u8 lbl_1_data_1EDF0__fzgx_offset_0[] __asm__("lbl_1_data_1EDF0");
extern u8 lbl_1_data_1EDFC__fzgx_offset_0[] __asm__("lbl_1_data_1EDFC");
extern u8 lbl_1_data_1EE08__fzgx_offset_0[] __asm__("lbl_1_data_1EE08");
extern u8 lbl_1_data_1EE14__fzgx_offset_0[] __asm__("lbl_1_data_1EE14");
extern u8 lbl_1_data_1EE20__fzgx_offset_0[] __asm__("lbl_1_data_1EE20");
extern u8 lbl_1_data_1EE2C__fzgx_offset_0[] __asm__("lbl_1_data_1EE2C");
extern u8 lbl_1_data_1EE38__fzgx_offset_0[] __asm__("lbl_1_data_1EE38");
extern u8 lbl_1_data_2A0C0__fzgx_offset_0[] __asm__("lbl_1_data_2A0C0");
extern u8 lbl_1_data_2A0D0__fzgx_offset_0[] __asm__("lbl_1_data_2A0D0");
extern u8 lbl_1_data_2A0E0__fzgx_offset_0[] __asm__("lbl_1_data_2A0E0");
extern u8 lbl_1_data_2A0EC__fzgx_offset_0[] __asm__("lbl_1_data_2A0EC");
extern u8 lbl_1_data_2A0F8__fzgx_offset_0[] __asm__("lbl_1_data_2A0F8");
extern u8 lbl_1_data_2A10C__fzgx_offset_0[] __asm__("lbl_1_data_2A10C");
extern u8 lbl_1_data_2A13C__fzgx_offset_0[] __asm__("lbl_1_data_2A13C");
extern u8 lbl_1_data_2A144__fzgx_offset_0[] __asm__("lbl_1_data_2A144");
extern u8 lbl_1_data_2A14C__fzgx_offset_0[] __asm__("lbl_1_data_2A14C");
extern u8 lbl_1_data_2A15C__fzgx_offset_0[] __asm__("lbl_1_data_2A15C");
extern u8 lbl_1_data_2A16C__fzgx_offset_0[] __asm__("lbl_1_data_2A16C");
extern u8 lbl_1_data_2A17C__fzgx_offset_0[] __asm__("lbl_1_data_2A17C");
extern u8 lbl_1_data_2A18C__fzgx_offset_0[] __asm__("lbl_1_data_2A18C");
extern u8 lbl_1_data_2A19C__fzgx_offset_0[] __asm__("lbl_1_data_2A19C");
extern u8 lbl_1_data_2A1AC__fzgx_offset_0[] __asm__("lbl_1_data_2A1AC");
extern u8 lbl_1_data_2A1FC__fzgx_offset_0[] __asm__("lbl_1_data_2A1FC");
extern u8 lbl_1_data_2A200__fzgx_offset_0[] __asm__("lbl_1_data_2A200");
extern u8 lbl_1_data_2A210__fzgx_offset_0[] __asm__("lbl_1_data_2A210");
extern u8 lbl_1_data_2A21C__fzgx_offset_0[] __asm__("lbl_1_data_2A21C");
extern u8 lbl_1_data_2A228__fzgx_offset_0[] __asm__("lbl_1_data_2A228");
extern u8 lbl_1_data_2A234__fzgx_offset_0[] __asm__("lbl_1_data_2A234");
extern u8 lbl_1_data_2A240__fzgx_offset_0[] __asm__("lbl_1_data_2A240");
extern u8 lbl_1_data_2A250__fzgx_offset_0[] __asm__("lbl_1_data_2A250");
extern u8 lbl_1_data_2A260__fzgx_offset_0[] __asm__("lbl_1_data_2A260");
extern u8 lbl_1_data_2A270__fzgx_offset_0[] __asm__("lbl_1_data_2A270");
extern u8 lbl_1_data_2A280__fzgx_offset_0[] __asm__("lbl_1_data_2A280");
extern u8 lbl_1_data_2A290__fzgx_offset_0[] __asm__("lbl_1_data_2A290");
extern u8 lbl_1_data_2A2A0__fzgx_offset_0[] __asm__("lbl_1_data_2A2A0");
extern u8 lbl_1_data_2A2AC__fzgx_offset_0[] __asm__("lbl_1_data_2A2AC");
extern u8 lbl_1_data_2A30C__fzgx_offset_0[] __asm__("lbl_1_data_2A30C");
extern u8 lbl_1_data_2A314__fzgx_offset_0[] __asm__("lbl_1_data_2A314");
extern u8 lbl_1_data_2A31C__fzgx_offset_0[] __asm__("lbl_1_data_2A31C");
extern u8 lbl_1_data_2A32C__fzgx_offset_0[] __asm__("lbl_1_data_2A32C");
extern u8 lbl_1_data_2A33C__fzgx_offset_0[] __asm__("lbl_1_data_2A33C");
extern u8 lbl_1_data_2A34C__fzgx_offset_0[] __asm__("lbl_1_data_2A34C");
extern u8 lbl_1_data_2A35C__fzgx_offset_0[] __asm__("lbl_1_data_2A35C");
extern u8 lbl_1_data_2A37C__fzgx_offset_0[] __asm__("lbl_1_data_2A37C");
extern u8 lbl_1_data_2A384__fzgx_offset_0[] __asm__("lbl_1_data_2A384");
extern u8 lbl_1_data_2A3B4__fzgx_offset_0[] __asm__("lbl_1_data_2A3B4");
extern u8 lbl_1_data_2A3C4__fzgx_offset_0[] __asm__("lbl_1_data_2A3C4");
extern u8 lbl_1_data_2A3CC__fzgx_offset_0[] __asm__("lbl_1_data_2A3CC");
extern u8 lbl_1_data_2A3DC__fzgx_offset_0[] __asm__("lbl_1_data_2A3DC");
extern u8 lbl_1_data_2A3EC__fzgx_offset_0[] __asm__("lbl_1_data_2A3EC");
extern u8 lbl_1_data_2A3FC__fzgx_offset_0[] __asm__("lbl_1_data_2A3FC");
extern u8 lbl_1_data_2A40C__fzgx_offset_0[] __asm__("lbl_1_data_2A40C");
extern u8 lbl_1_data_2A41C__fzgx_offset_0[] __asm__("lbl_1_data_2A41C");
extern u8 lbl_1_data_2A444__fzgx_offset_0[] __asm__("lbl_1_data_2A444");
extern u8 lbl_1_data_2A46C__fzgx_offset_0[] __asm__("lbl_1_data_2A46C");
extern u8 lbl_1_data_2A474__fzgx_offset_0[] __asm__("lbl_1_data_2A474");
extern u8 lbl_1_data_2A47C__fzgx_offset_0[] __asm__("lbl_1_data_2A47C");
extern u8 lbl_1_data_2A484__fzgx_offset_0[] __asm__("lbl_1_data_2A484");
extern u8 lbl_1_data_2A494__fzgx_offset_0[] __asm__("lbl_1_data_2A494");
extern u8 lbl_1_data_2A49C__fzgx_offset_0[] __asm__("lbl_1_data_2A49C");
extern u8 lbl_1_data_2A4B4__fzgx_offset_0[] __asm__("lbl_1_data_2A4B4");
extern u8 lbl_1_data_2A4C0__fzgx_offset_0[] __asm__("lbl_1_data_2A4C0");
extern u8 lbl_1_data_2A4D4__fzgx_offset_0[] __asm__("lbl_1_data_2A4D4");
extern u8 lbl_1_data_2A4E8__fzgx_offset_0[] __asm__("lbl_1_data_2A4E8");
extern u8 lbl_1_data_2A508__fzgx_offset_0[] __asm__("lbl_1_data_2A508");
extern u8 lbl_1_data_2A518__fzgx_offset_0[] __asm__("lbl_1_data_2A518");
extern u8 lbl_1_data_2A528__fzgx_offset_0[] __asm__("lbl_1_data_2A528");
extern u8 lbl_1_data_2A530__fzgx_offset_0[] __asm__("lbl_1_data_2A530");
extern u8 lbl_1_data_2A538__fzgx_offset_0[] __asm__("lbl_1_data_2A538");
extern u8 lbl_1_data_2A544__fzgx_offset_0[] __asm__("lbl_1_data_2A544");
extern u8 lbl_1_data_2A55C__fzgx_offset_0[] __asm__("lbl_1_data_2A55C");
extern u8 lbl_1_data_2A570__fzgx_offset_0[] __asm__("lbl_1_data_2A570");
extern u8 lbl_1_data_2A580__fzgx_offset_0[] __asm__("lbl_1_data_2A580");
extern u8 lbl_1_data_2A5D0__fzgx_offset_0[] __asm__("lbl_1_data_2A5D0");
extern u8 lbl_1_data_2A5DC__fzgx_offset_0[] __asm__("lbl_1_data_2A5DC");
extern u8 lbl_1_data_2A5EC__fzgx_offset_0[] __asm__("lbl_1_data_2A5EC");
extern u8 lbl_1_data_2A5F8__fzgx_offset_0[] __asm__("lbl_1_data_2A5F8");
extern u8 lbl_1_data_2A608__fzgx_offset_0[] __asm__("lbl_1_data_2A608");
extern u8 lbl_1_data_2A618__fzgx_offset_0[] __asm__("lbl_1_data_2A618");
extern u8 lbl_1_data_2A624__fzgx_offset_0[] __asm__("lbl_1_data_2A624");
extern u8 lbl_1_data_2A62C__fzgx_offset_0[] __asm__("lbl_1_data_2A62C");
extern u8 lbl_1_data_2A664__fzgx_offset_0[] __asm__("lbl_1_data_2A664");
extern u8 lbl_1_data_2A66C__fzgx_offset_0[] __asm__("lbl_1_data_2A66C");
extern u8 lbl_1_data_2A674__fzgx_offset_0[] __asm__("lbl_1_data_2A674");
extern u8 lbl_1_data_2A684__fzgx_offset_0[] __asm__("lbl_1_data_2A684");
extern u8 lbl_1_data_2A690__fzgx_offset_0[] __asm__("lbl_1_data_2A690");
extern u8 lbl_1_data_2A69C__fzgx_offset_0[] __asm__("lbl_1_data_2A69C");
extern u8 lbl_1_data_2A6A8__fzgx_offset_0[] __asm__("lbl_1_data_2A6A8");
extern u8 lbl_1_data_2A6B4__fzgx_offset_0[] __asm__("lbl_1_data_2A6B4");
extern u8 lbl_1_data_2A6C0__fzgx_offset_0[] __asm__("lbl_1_data_2A6C0");
extern u8 lbl_1_data_2A6F0__fzgx_offset_0[] __asm__("lbl_1_data_2A6F0");
extern u8 lbl_1_data_2A6F8__fzgx_offset_0[] __asm__("lbl_1_data_2A6F8");
extern u8 lbl_1_data_2A700__fzgx_offset_0[] __asm__("lbl_1_data_2A700");
extern u8 lbl_1_data_2A70C__fzgx_offset_0[] __asm__("lbl_1_data_2A70C");
extern u8 lbl_1_data_2A718__fzgx_offset_0[] __asm__("lbl_1_data_2A718");
extern u8 lbl_1_data_2A724__fzgx_offset_0[] __asm__("lbl_1_data_2A724");
extern u8 lbl_1_data_2A730__fzgx_offset_0[] __asm__("lbl_1_data_2A730");
extern u8 lbl_1_data_2A740__fzgx_offset_0[] __asm__("lbl_1_data_2A740");
extern u8 lbl_1_data_2A74C__fzgx_offset_0[] __asm__("lbl_1_data_2A74C");
extern u8 lbl_1_data_2A758__fzgx_offset_0[] __asm__("lbl_1_data_2A758");
extern u8 lbl_1_data_2A764__fzgx_offset_0[] __asm__("lbl_1_data_2A764");
extern u8 lbl_1_data_2A774__fzgx_offset_0[] __asm__("lbl_1_data_2A774");
extern u8 lbl_1_data_2A980__fzgx_offset_0[] __asm__("lbl_1_data_2A980");
extern u8 lbl_1_data_2A988__fzgx_offset_0[] __asm__("lbl_1_data_2A988");
extern u8 lbl_1_data_2A994__fzgx_offset_0[] __asm__("lbl_1_data_2A994");
extern u8 lbl_1_data_2A9A0__fzgx_offset_0[] __asm__("lbl_1_data_2A9A0");
extern u8 lbl_1_data_2A9AC__fzgx_offset_0[] __asm__("lbl_1_data_2A9AC");
extern u8 lbl_1_data_2A9B8__fzgx_offset_0[] __asm__("lbl_1_data_2A9B8");
extern u8 lbl_1_data_2A9C4__fzgx_offset_0[] __asm__("lbl_1_data_2A9C4");
extern u8 lbl_1_data_2A9D0__fzgx_offset_0[] __asm__("lbl_1_data_2A9D0");
extern u8 lbl_1_data_2A9DC__fzgx_offset_0[] __asm__("lbl_1_data_2A9DC");
extern u8 lbl_1_data_2A9EC__fzgx_offset_0[] __asm__("lbl_1_data_2A9EC");
extern u8 lbl_1_data_2A9F8__fzgx_offset_0[] __asm__("lbl_1_data_2A9F8");
extern u8 lbl_1_data_2AA04__fzgx_offset_0[] __asm__("lbl_1_data_2AA04");
extern u8 lbl_1_data_2AA14__fzgx_offset_0[] __asm__("lbl_1_data_2AA14");
extern u8 lbl_1_data_2AA7C__fzgx_offset_0[] __asm__("lbl_1_data_2AA7C");
extern u8 lbl_1_data_2AA8C__fzgx_offset_0[] __asm__("lbl_1_data_2AA8C");
extern u8 lbl_1_data_2AA9C__fzgx_offset_0[] __asm__("lbl_1_data_2AA9C");
extern u8 lbl_1_data_2AAAC__fzgx_offset_0[] __asm__("lbl_1_data_2AAAC");
extern u8 lbl_1_data_2AABC__fzgx_offset_0[] __asm__("lbl_1_data_2AABC");
extern u8 lbl_1_data_2AAD0__fzgx_offset_0[] __asm__("lbl_1_data_2AAD0");
extern u8 lbl_1_data_2AAE4__fzgx_offset_0[] __asm__("lbl_1_data_2AAE4");
extern u8 lbl_1_data_2AAF8__fzgx_offset_0[] __asm__("lbl_1_data_2AAF8");
extern u8 lbl_1_data_2AB08__fzgx_offset_0[] __asm__("lbl_1_data_2AB08");
extern u8 lbl_1_data_2AB1C__fzgx_offset_0[] __asm__("lbl_1_data_2AB1C");
extern u8 lbl_1_data_2AB2C__fzgx_offset_0[] __asm__("lbl_1_data_2AB2C");
extern u8 lbl_1_data_2AB40__fzgx_offset_0[] __asm__("lbl_1_data_2AB40");
extern u8 lbl_1_data_2AEC4__fzgx_offset_0[] __asm__("lbl_1_data_2AEC4");
extern u8 lbl_1_data_2AECC__fzgx_offset_0[] __asm__("lbl_1_data_2AECC");
extern u8 lbl_1_data_2AED4__fzgx_offset_0[] __asm__("lbl_1_data_2AED4");
extern u8 lbl_1_data_2AEE0__fzgx_offset_0[] __asm__("lbl_1_data_2AEE0");
extern u8 lbl_1_data_2AEE8__fzgx_offset_0[] __asm__("lbl_1_data_2AEE8");
extern u8 lbl_1_data_2AEF4__fzgx_offset_0[] __asm__("lbl_1_data_2AEF4");
extern u8 lbl_1_data_2AEFC__fzgx_offset_0[] __asm__("lbl_1_data_2AEFC");
extern u8 lbl_1_data_2AF04__fzgx_offset_0[] __asm__("lbl_1_data_2AF04");
extern u8 lbl_1_data_2AF10__fzgx_offset_0[] __asm__("lbl_1_data_2AF10");
extern u8 lbl_1_data_2AF18__fzgx_offset_0[] __asm__("lbl_1_data_2AF18");
extern u8 lbl_1_data_2AF20__fzgx_offset_0[] __asm__("lbl_1_data_2AF20");
extern u8 lbl_1_data_2AF2C__fzgx_offset_0[] __asm__("lbl_1_data_2AF2C");
extern u8 lbl_1_data_2AF34__fzgx_offset_0[] __asm__("lbl_1_data_2AF34");
extern u8 lbl_1_data_2AF3C__fzgx_offset_0[] __asm__("lbl_1_data_2AF3C");
extern u8 lbl_1_data_2AF44__fzgx_offset_0[] __asm__("lbl_1_data_2AF44");
extern u8 lbl_1_data_2AF4C__fzgx_offset_0[] __asm__("lbl_1_data_2AF4C");
extern u8 lbl_1_data_2AF54__fzgx_offset_0[] __asm__("lbl_1_data_2AF54");
extern u8 lbl_1_data_2AF60__fzgx_offset_0[] __asm__("lbl_1_data_2AF60");
extern u8 lbl_1_data_2AF68__fzgx_offset_0[] __asm__("lbl_1_data_2AF68");
extern u8 lbl_1_data_2B15C__fzgx_offset_0[] __asm__("lbl_1_data_2B15C");
extern u8 lbl_1_data_2B160__fzgx_offset_0[] __asm__("lbl_1_data_2B160");
extern u8 lbl_1_data_2B16C__fzgx_offset_0[] __asm__("lbl_1_data_2B16C");
extern u8 lbl_1_data_2B178__fzgx_offset_0[] __asm__("lbl_1_data_2B178");
extern u8 lbl_1_data_2B184__fzgx_offset_0[] __asm__("lbl_1_data_2B184");
extern u8 lbl_1_data_2B190__fzgx_offset_0[] __asm__("lbl_1_data_2B190");
extern u8 lbl_1_data_2B19C__fzgx_offset_0[] __asm__("lbl_1_data_2B19C");
extern u8 lbl_1_data_2B1A8__fzgx_offset_0[] __asm__("lbl_1_data_2B1A8");
extern u8 lbl_1_data_2B1B8__fzgx_offset_0[] __asm__("lbl_1_data_2B1B8");
extern u8 lbl_1_data_2B1C4__fzgx_offset_0[] __asm__("lbl_1_data_2B1C4");
extern u8 lbl_1_data_2B1D0__fzgx_offset_0[] __asm__("lbl_1_data_2B1D0");
extern u8 lbl_1_data_2B1E0__fzgx_offset_0[] __asm__("lbl_1_data_2B1E0");
extern u8 lbl_1_data_2B1F0__fzgx_offset_0[] __asm__("lbl_1_data_2B1F0");
extern u8 lbl_1_data_2B1FC__fzgx_offset_0[] __asm__("lbl_1_data_2B1FC");
extern u8 lbl_1_data_2B208__fzgx_offset_0[] __asm__("lbl_1_data_2B208");
extern u8 lbl_1_data_2B218__fzgx_offset_0[] __asm__("lbl_1_data_2B218");
extern u8 lbl_1_data_2B220__fzgx_offset_0[] __asm__("lbl_1_data_2B220");
extern u8 lbl_1_data_2B230__fzgx_offset_0[] __asm__("lbl_1_data_2B230");
extern u8 lbl_1_data_2B240__fzgx_offset_0[] __asm__("lbl_1_data_2B240");
extern u8 lbl_1_data_2B248__fzgx_offset_0[] __asm__("lbl_1_data_2B248");
extern u8 lbl_1_data_2B258__fzgx_offset_0[] __asm__("lbl_1_data_2B258");
extern u8 lbl_1_data_2B268__fzgx_offset_0[] __asm__("lbl_1_data_2B268");
extern u8 lbl_1_data_2B274__fzgx_offset_0[] __asm__("lbl_1_data_2B274");
extern u8 lbl_1_data_2B284__fzgx_offset_0[] __asm__("lbl_1_data_2B284");
extern u8 lbl_1_data_2B294__fzgx_offset_0[] __asm__("lbl_1_data_2B294");
extern u8 lbl_1_data_2B2A4__fzgx_offset_0[] __asm__("lbl_1_data_2B2A4");
extern u8 lbl_1_data_2B2AC__fzgx_offset_0[] __asm__("lbl_1_data_2B2AC");
extern u8 lbl_1_data_2B474__fzgx_offset_0[] __asm__("lbl_1_data_2B474");
extern u8 lbl_1_data_2B47C__fzgx_offset_0[] __asm__("lbl_1_data_2B47C");
extern u8 lbl_1_data_2B48C__fzgx_offset_0[] __asm__("lbl_1_data_2B48C");
extern u8 lbl_1_data_2B49C__fzgx_offset_0[] __asm__("lbl_1_data_2B49C");
extern u8 lbl_1_data_2B4AC__fzgx_offset_0[] __asm__("lbl_1_data_2B4AC");
extern u8 lbl_1_data_2B4BC__fzgx_offset_0[] __asm__("lbl_1_data_2B4BC");
extern u8 lbl_1_data_2B4CC__fzgx_offset_0[] __asm__("lbl_1_data_2B4CC");
extern u8 lbl_1_data_2B4DC__fzgx_offset_0[] __asm__("lbl_1_data_2B4DC");
extern u8 lbl_1_data_2B4EC__fzgx_offset_0[] __asm__("lbl_1_data_2B4EC");
extern u8 lbl_1_data_2B4FC__fzgx_offset_0[] __asm__("lbl_1_data_2B4FC");
extern u8 lbl_1_data_2B50C__fzgx_offset_0[] __asm__("lbl_1_data_2B50C");
extern u8 lbl_1_data_2B520__fzgx_offset_0[] __asm__("lbl_1_data_2B520");
extern u8 lbl_1_data_2B530__fzgx_offset_0[] __asm__("lbl_1_data_2B530");
extern u8 lbl_1_data_2B540__fzgx_offset_0[] __asm__("lbl_1_data_2B540");
extern u8 lbl_1_data_2B550__fzgx_offset_0[] __asm__("lbl_1_data_2B550");
extern u8 lbl_1_data_2B560__fzgx_offset_0[] __asm__("lbl_1_data_2B560");
extern u8 lbl_1_data_2B574__fzgx_offset_0[] __asm__("lbl_1_data_2B574");
extern u8 lbl_1_data_2B584__fzgx_offset_0[] __asm__("lbl_1_data_2B584");
extern u8 lbl_1_data_2B594__fzgx_offset_0[] __asm__("lbl_1_data_2B594");
extern u8 lbl_1_data_2B5A4__fzgx_offset_0[] __asm__("lbl_1_data_2B5A4");
extern u8 lbl_1_data_2B5B4__fzgx_offset_0[] __asm__("lbl_1_data_2B5B4");
extern u8 lbl_1_data_2B5C4__fzgx_offset_0[] __asm__("lbl_1_data_2B5C4");
extern u8 lbl_1_data_2B5D4__fzgx_offset_0[] __asm__("lbl_1_data_2B5D4");
extern u8 lbl_1_data_2B5E4__fzgx_offset_0[] __asm__("lbl_1_data_2B5E4");
extern u8 lbl_1_data_2B5F4__fzgx_offset_0[] __asm__("lbl_1_data_2B5F4");
extern u8 lbl_1_data_2B604__fzgx_offset_0[] __asm__("lbl_1_data_2B604");
extern u8 lbl_1_data_2B614__fzgx_offset_0[] __asm__("lbl_1_data_2B614");
extern u8 lbl_1_data_2B624__fzgx_offset_0[] __asm__("lbl_1_data_2B624");
extern u8 lbl_1_data_2B634__fzgx_offset_0[] __asm__("lbl_1_data_2B634");
extern u8 lbl_1_data_2B644__fzgx_offset_0[] __asm__("lbl_1_data_2B644");
extern u8 lbl_1_data_2B654__fzgx_offset_0[] __asm__("lbl_1_data_2B654");
extern u8 lbl_1_data_2B664__fzgx_offset_0[] __asm__("lbl_1_data_2B664");
extern u8 lbl_1_data_2B678__fzgx_offset_0[] __asm__("lbl_1_data_2B678");
extern u8 lbl_1_data_2B68C__fzgx_offset_0[] __asm__("lbl_1_data_2B68C");
extern u8 lbl_1_data_2B6A0__fzgx_offset_0[] __asm__("lbl_1_data_2B6A0");
extern u8 lbl_1_data_2B6B4__fzgx_offset_0[] __asm__("lbl_1_data_2B6B4");
extern u8 lbl_1_data_2B6C8__fzgx_offset_0[] __asm__("lbl_1_data_2B6C8");
extern u8 lbl_1_data_2B6D8__fzgx_offset_0[] __asm__("lbl_1_data_2B6D8");
extern u8 lbl_1_data_2B6E8__fzgx_offset_0[] __asm__("lbl_1_data_2B6E8");
extern u8 lbl_1_data_2B6F8__fzgx_offset_0[] __asm__("lbl_1_data_2B6F8");
extern u8 lbl_1_data_2B708__fzgx_offset_0[] __asm__("lbl_1_data_2B708");
extern u8 lbl_1_data_2B718__fzgx_offset_0[] __asm__("lbl_1_data_2B718");
extern u8 lbl_1_data_2B728__fzgx_offset_0[] __asm__("lbl_1_data_2B728");
extern u8 lbl_1_data_2B738__fzgx_offset_0[] __asm__("lbl_1_data_2B738");
extern u8 lbl_1_data_2B748__fzgx_offset_0[] __asm__("lbl_1_data_2B748");
extern u8 lbl_1_data_2B758__fzgx_offset_0[] __asm__("lbl_1_data_2B758");
extern u8 lbl_1_data_2B768__fzgx_offset_0[] __asm__("lbl_1_data_2B768");
extern u8 lbl_1_data_2B77C__fzgx_offset_0[] __asm__("lbl_1_data_2B77C");
extern u8 lbl_1_data_2B790__fzgx_offset_0[] __asm__("lbl_1_data_2B790");
extern u8 lbl_1_data_2B7A4__fzgx_offset_0[] __asm__("lbl_1_data_2B7A4");
extern u8 lbl_1_data_2B7B8__fzgx_offset_0[] __asm__("lbl_1_data_2B7B8");
extern u8 lbl_1_data_2B7CC__fzgx_offset_0[] __asm__("lbl_1_data_2B7CC");
extern u8 lbl_1_data_2B7E0__fzgx_offset_0[] __asm__("lbl_1_data_2B7E0");
extern u8 lbl_1_data_2B7F4__fzgx_offset_0[] __asm__("lbl_1_data_2B7F4");
extern u8 lbl_1_data_2B808__fzgx_offset_0[] __asm__("lbl_1_data_2B808");
extern u8 lbl_1_data_2B81C__fzgx_offset_0[] __asm__("lbl_1_data_2B81C");
extern u8 lbl_1_data_2B830__fzgx_offset_0[] __asm__("lbl_1_data_2B830");
extern u8 lbl_1_data_2B840__fzgx_offset_0[] __asm__("lbl_1_data_2B840");
extern u8 lbl_1_data_2B850__fzgx_offset_0[] __asm__("lbl_1_data_2B850");
extern u8 lbl_1_data_2B860__fzgx_offset_0[] __asm__("lbl_1_data_2B860");
extern u8 lbl_1_data_2B870__fzgx_offset_0[] __asm__("lbl_1_data_2B870");
extern u8 lbl_1_data_2B884__fzgx_offset_0[] __asm__("lbl_1_data_2B884");
extern u8 lbl_1_data_2B894__fzgx_offset_0[] __asm__("lbl_1_data_2B894");
extern u8 lbl_1_data_2B8A4__fzgx_offset_0[] __asm__("lbl_1_data_2B8A4");
extern u8 lbl_1_data_2B8B4__fzgx_offset_0[] __asm__("lbl_1_data_2B8B4");
extern u8 lbl_1_data_2B8C4__fzgx_offset_0[] __asm__("lbl_1_data_2B8C4");
extern u8 lbl_1_data_2B8D8__fzgx_offset_0[] __asm__("lbl_1_data_2B8D8");
extern u8 lbl_1_data_2B8EC__fzgx_offset_0[] __asm__("lbl_1_data_2B8EC");
extern u8 lbl_1_data_2B900__fzgx_offset_0[] __asm__("lbl_1_data_2B900");
extern u8 lbl_1_data_2B914__fzgx_offset_0[] __asm__("lbl_1_data_2B914");
extern u8 lbl_1_data_2B928__fzgx_offset_0[] __asm__("lbl_1_data_2B928");
extern u8 lbl_1_data_2B93C__fzgx_offset_0[] __asm__("lbl_1_data_2B93C");
extern u8 lbl_1_data_2B948__fzgx_offset_0[] __asm__("lbl_1_data_2B948");
extern u8 lbl_1_data_2B954__fzgx_offset_0[] __asm__("lbl_1_data_2B954");
extern u8 lbl_1_data_2B960__fzgx_offset_0[] __asm__("lbl_1_data_2B960");
extern u8 lbl_1_data_2B96C__fzgx_offset_0[] __asm__("lbl_1_data_2B96C");
extern u8 lbl_1_data_2B97C__fzgx_offset_0[] __asm__("lbl_1_data_2B97C");
extern u8 lbl_1_data_2B990__fzgx_offset_0[] __asm__("lbl_1_data_2B990");
extern u8 lbl_1_data_2B9A4__fzgx_offset_0[] __asm__("lbl_1_data_2B9A4");
extern u8 lbl_1_data_2B9B8__fzgx_offset_0[] __asm__("lbl_1_data_2B9B8");
extern u8 lbl_1_data_2B9CC__fzgx_offset_0[] __asm__("lbl_1_data_2B9CC");
extern u8 lbl_1_data_2B9DC__fzgx_offset_0[] __asm__("lbl_1_data_2B9DC");
extern u8 lbl_1_data_2B9F0__fzgx_offset_0[] __asm__("lbl_1_data_2B9F0");
extern u8 lbl_1_data_2BA04__fzgx_offset_0[] __asm__("lbl_1_data_2BA04");
extern u8 lbl_1_data_2BA18__fzgx_offset_0[] __asm__("lbl_1_data_2BA18");
extern u8 lbl_1_data_2BA2C__fzgx_offset_0[] __asm__("lbl_1_data_2BA2C");
extern u8 lbl_1_data_2BA40__fzgx_offset_0[] __asm__("lbl_1_data_2BA40");
extern u8 lbl_1_data_2BA4C__fzgx_offset_0[] __asm__("lbl_1_data_2BA4C");
extern u8 lbl_1_data_2BA58__fzgx_offset_0[] __asm__("lbl_1_data_2BA58");
extern u8 lbl_1_data_2BA64__fzgx_offset_0[] __asm__("lbl_1_data_2BA64");
extern u8 lbl_1_data_2BA70__fzgx_offset_0[] __asm__("lbl_1_data_2BA70");
extern u8 lbl_1_data_2BA80__fzgx_offset_0[] __asm__("lbl_1_data_2BA80");
extern u8 lbl_1_data_2BA94__fzgx_offset_0[] __asm__("lbl_1_data_2BA94");
extern u8 lbl_1_data_2BAA8__fzgx_offset_0[] __asm__("lbl_1_data_2BAA8");
extern u8 lbl_1_data_2BABC__fzgx_offset_0[] __asm__("lbl_1_data_2BABC");
extern u8 lbl_1_data_2BAD0__fzgx_offset_0[] __asm__("lbl_1_data_2BAD0");
extern u8 lbl_1_data_2BAE8__fzgx_offset_0[] __asm__("lbl_1_data_2BAE8");
extern u8 lbl_1_data_2BAFC__fzgx_offset_0[] __asm__("lbl_1_data_2BAFC");
extern u8 lbl_1_data_2BB10__fzgx_offset_0[] __asm__("lbl_1_data_2BB10");
extern u8 lbl_1_data_2BB24__fzgx_offset_0[] __asm__("lbl_1_data_2BB24");
extern u8 lbl_1_data_2BB38__fzgx_offset_0[] __asm__("lbl_1_data_2BB38");
extern u8 lbl_1_data_2BB48__fzgx_offset_0[] __asm__("lbl_1_data_2BB48");
extern u8 lbl_1_data_2BB58__fzgx_offset_0[] __asm__("lbl_1_data_2BB58");
extern u8 lbl_1_data_2BB68__fzgx_offset_0[] __asm__("lbl_1_data_2BB68");
extern u8 lbl_1_data_2BB78__fzgx_offset_0[] __asm__("lbl_1_data_2BB78");
extern u8 lbl_1_data_2BB88__fzgx_offset_0[] __asm__("lbl_1_data_2BB88");
extern u8 lbl_1_data_2BB9C__fzgx_offset_0[] __asm__("lbl_1_data_2BB9C");
extern u8 lbl_1_data_2BBB0__fzgx_offset_0[] __asm__("lbl_1_data_2BBB0");
extern u8 lbl_1_data_2BBC4__fzgx_offset_0[] __asm__("lbl_1_data_2BBC4");
extern u8 lbl_1_data_2BBD8__fzgx_offset_0[] __asm__("lbl_1_data_2BBD8");
extern u8 lbl_1_data_2BBEC__fzgx_offset_0[] __asm__("lbl_1_data_2BBEC");
extern u8 lbl_1_data_2BC00__fzgx_offset_0[] __asm__("lbl_1_data_2BC00");
extern u8 lbl_1_data_2BC14__fzgx_offset_0[] __asm__("lbl_1_data_2BC14");
extern u8 lbl_1_data_2BC28__fzgx_offset_0[] __asm__("lbl_1_data_2BC28");
extern u8 lbl_1_data_2BC3C__fzgx_offset_0[] __asm__("lbl_1_data_2BC3C");
extern u8 lbl_1_data_2BC50__fzgx_offset_0[] __asm__("lbl_1_data_2BC50");
extern u8 lbl_1_data_2BC64__fzgx_offset_0[] __asm__("lbl_1_data_2BC64");
extern u8 lbl_1_data_2BC78__fzgx_offset_0[] __asm__("lbl_1_data_2BC78");
extern u8 lbl_1_data_2BC8C__fzgx_offset_0[] __asm__("lbl_1_data_2BC8C");
extern u8 lbl_1_data_2BCA0__fzgx_offset_0[] __asm__("lbl_1_data_2BCA0");
extern u8 lbl_1_data_2BCB4__fzgx_offset_0[] __asm__("lbl_1_data_2BCB4");
extern u8 lbl_1_data_2BCC4__fzgx_offset_0[] __asm__("lbl_1_data_2BCC4");
extern u8 lbl_1_data_2BCD0__fzgx_offset_0[] __asm__("lbl_1_data_2BCD0");
extern u8 lbl_1_data_2BCDC__fzgx_offset_0[] __asm__("lbl_1_data_2BCDC");
extern u8 lbl_1_data_2BCE8__fzgx_offset_0[] __asm__("lbl_1_data_2BCE8");
extern u8 lbl_1_data_2BCF4__fzgx_offset_0[] __asm__("lbl_1_data_2BCF4");
extern u8 lbl_1_data_2BD00__fzgx_offset_0[] __asm__("lbl_1_data_2BD00");
extern u8 lbl_1_data_2BD10__fzgx_offset_0[] __asm__("lbl_1_data_2BD10");
extern u8 lbl_1_data_2BD20__fzgx_offset_0[] __asm__("lbl_1_data_2BD20");
extern u8 lbl_1_data_2BD30__fzgx_offset_0[] __asm__("lbl_1_data_2BD30");
extern u8 lbl_1_data_2BD40__fzgx_offset_0[] __asm__("lbl_1_data_2BD40");
extern u8 lbl_1_data_2C7BC__fzgx_offset_0[] __asm__("lbl_1_data_2C7BC");
extern u8 lbl_1_data_2C7C0__fzgx_offset_0[] __asm__("lbl_1_data_2C7C0");
extern u8 lbl_1_data_2C7E4__fzgx_offset_0[] __asm__("lbl_1_data_2C7E4");
extern u8 lbl_1_data_2C7E8__fzgx_offset_0[] __asm__("lbl_1_data_2C7E8");
extern u8 lbl_1_data_2C7F0__fzgx_offset_0[] __asm__("lbl_1_data_2C7F0");
extern u8 lbl_1_data_2C7F8__fzgx_offset_0[] __asm__("lbl_1_data_2C7F8");
extern u8 lbl_1_data_2C804__fzgx_offset_0[] __asm__("lbl_1_data_2C804");
extern u8 lbl_1_data_2C80C__fzgx_offset_0[] __asm__("lbl_1_data_2C80C");
extern u8 lbl_1_data_2C818__fzgx_offset_0[] __asm__("lbl_1_data_2C818");
extern u8 lbl_1_data_2C824__fzgx_offset_0[] __asm__("lbl_1_data_2C824");
extern u8 lbl_1_data_2C86C__fzgx_offset_0[] __asm__("lbl_1_data_2C86C");
extern u8 lbl_1_data_2C870__fzgx_offset_0[] __asm__("lbl_1_data_2C870");
extern u8 lbl_1_data_2C890__fzgx_offset_0[] __asm__("lbl_1_data_2C890");
extern u8 lbl_1_data_2C8B0__fzgx_offset_0[] __asm__("lbl_1_data_2C8B0");
extern u8 lbl_1_data_2C8D0__fzgx_offset_0[] __asm__("lbl_1_data_2C8D0");
#endif
extern u32 lbl_801A6410;
extern u32 lbl_1_bss_6EA50;
extern u32 lbl_1_bss_6EA54;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void *fn_1_4630(int heap, u32 size, const char *file, int line);
extern void *fn_1_45D0(int heap, u32 size, const char *file, int line);
extern void fn_1_103054(void);
extern void fn_1_10302C(void);
extern void fn_1_9D2EC(void);
extern u8 fn_1_7B074(void);
extern void *fn_1_D3A4C(void *name);
extern void *fn_1_D3768(void *name, void *user);
extern u32 fn_80077D40(void *archive);
extern u32 fn_80077BD4(void *models);
extern void fn_1_9CF78(void *arg0, FilterCallback arg1);
extern void fn_1_9D994(s32 mode);
extern void lbl_8006DFE8(Fn183D28Vec3 *);
extern sptr fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
#ifdef __MWERKS__
extern u8 lbl_1_data_2CB8C__fzgx_offset_0[];
extern u8 lbl_1_data_2CBDC__fzgx_offset_0[];
#endif
extern BurnerSavedResource lbl_1_bss_6EA58;
extern BurnerSavedResource lbl_1_bss_6EA68;
extern uptr lbl_1_bss_38460[7];
#include "rel/main_rel/ord_tbl_work.h"
extern OrdTblWork *lbl_801A66CC;
extern f32 lbl_8006DAEC(void);
extern s16 fn_1_7B054(void);
extern s32 fn_1_6F84(void);
extern u32 fn_1_20A5C(void *, void *);
extern void *fn_1_79E54(void *, u32 *outId, f32 *outF, s32 advance, f32 scale);
extern void *fn_1_7A240(void *, u32 *outId, f32 *outF, void *arg3, f32 scale);
extern void fn_800720B0(s32 arg0);
extern void lbl_8006D1BC(s16, f32 *, f32 *);
extern u32 lbl_8006D9E8(f32, f32, f32);
extern void mathutil_mtxA_rotate_z(s16);
extern void GXInvalidateTexAll(void);
extern void fn_1_566EC(int enable, u8 alpha);
extern void fn_1_9AF80(fn_1_9AF80_Obj *obj, s32 count, s32 reset);
extern void fn_1_9CCE8(s32);
extern void fn_1_9CD6C(void *, f32);
extern void fn_1_D7724(Sig_fn_1_D7724_Vec3Bits *dst, s16 index);
extern void fn_8006E250(Vec3f *, Vec3f *);
extern void lbl_8006DCA4(void);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E0A4(const void *translation);
extern void lbl_8006E13C(void *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern void fn_1_D7758(Vec *pos, f32 scale);
extern void fn_1_D76F0(const f32 *src, s16 index);
extern s32 fn_1_54F5C(void *arg0, f32 arg1, f32 arg2);
extern void lbl_8006DB30(void);
extern void fn_80072558(void);
extern void fn_1_5638C(uptr value);
extern void fn_1_5631C(const u32 *);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
extern u32 fn_1_56018(s32 enable);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_556B8(void *value);
extern void fn_1_553C4(void *value, s32 index);
extern void fn_1_55210(void *value);
extern void fn_1_9D3E8(void *, void *, void *);
extern void fn_1_55678(void *value);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern void fn_80077E7C(void *);
extern u32 lbl_1_rodata_4210;
typedef struct _GXColor {
    u8 r, g, b, a;
} GXColor;
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code */
extern void fn_80007AB4(u32 *arg0);
#else
extern void fn_80007AB4(GXColor color);
#endif
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern void lbl_8006D7B0(void);
extern s32 lbl_8006D24C(f32, f32);
extern size_t strlen(const char *str);
extern s32 fn_8006FC5C(const char *, const char *, s32);
extern s32 fn_8006FC1C(const char *, const char *);
extern u32 fn_1_9D260(void);
extern s16 fn_1_3F0C8(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
extern s32 fn_8006FDEC(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_9D360(Burner *burner, MotaSkel *table, u8 *indices);
extern void lbl_8006E1B0(void *, void *);
extern void fn_1_862D4(u32 arg0, void *arg1);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern int fn_1_41488(void *table, const char *value);
extern void fn_1_4270C(void *arg0, void *arg1, u32 arg2);
extern f32 lbl_1_rodata_4260[16];
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006D848(f32);
extern void fn_8006E294(fn_1_9CCE8_Vec3 *);
extern uptr lbl_801A6D00;
extern uptr lbl_1_bss_6EA78;
extern uptr lbl_1_bss_6EA7C;
extern const f32 lbl_1_rodata_41FC;
extern s8 fn_1_86624(void);
extern u8 * fn_1_14F04(void);
extern f32 lbl_1_rodata_4244[7];
extern void fn_1_17920(s32 index, f32 t, void *arg1);
extern void fn_1_85C58(s32 index, f32 arg1);
extern void fn_80006E10(const char *path);
extern void fn_1_4247C(void *, void *, void *);
extern void fn_1_426E4(void *, void *);
extern s32 fn_1_9D93C(s32, u32 *);
extern f32 fn_1_9E14C(s32 count, BackgroundCurveKey *keys, f32 t);
extern s32 fn_1_3FC48(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_555D0(Sig_fn_1_555D0_Object *);
extern void lbl_8006E0B4(f32, f32, f32);
extern u32 lbl_801A63C0;
extern u32 lbl_801A66A0;
extern Vec lbl_1_bss_6EA10[4];
extern u32 lbl_1_bss_6EA40[4];
extern Obj9C lbl_1_bss_9C;
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_9D9E4(void);
extern void fn_1_9DB04(void);
extern void fn_1_102FD0(void);
extern void fn_1_9AD20(void);
extern u32 fn_1_58C4(void);
extern void fn_1_103030(void);
extern void fn_1_9AD54(void);
extern void fn_1_103058(void);
extern void fn_1_9AD88(void);
extern void fn_1_9ADCC(Obj_1_data_2A7E0_At3C *arg0, s32 arg1);
extern void fn_1_42E74(void *object);
extern f32 fn_1_9E170(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t);
extern u32 fn_1_5910(void);
extern s16 camera_get_mode(void);
extern u32 fn_1_8C5DC(u32 index);
extern s32 fn_1_7000(void);
extern void *fn_1_86254(int index);
extern uptr fn_1_8627C(s32 index);
extern u32 fn_1_864E8(int index);
extern u32 camera_forward_status(void);
extern u8 fn_1_12850(void);
extern u32 fn_1_1FC98(void *pos, u32 mask);
extern u32 camera_is_mode_0x0b(void);
extern const u8 lbl_1_rodata_41F0[];

typedef struct NameHolder {
    u8 pad[4];
    char *name;
} NameHolder;

typedef struct NameLink {
    u8 pad[8];
    NameHolder *holder;
} NameLink;

typedef struct NameEntry {
    u8 pad[8];
    NameLink *link;
    u8 pad2[sizeof(ColiSub54) - 8 - sizeof(void *)];
} NameEntry;

typedef struct NameRule {
    s32 type;
    char *str;
} NameRule;

extern void fn_1_9D0EC(NameEntry *arg0, s32 arg1, NameRule *arg2, s32 (*arg3)(s32, NameEntry *));
extern void fn_80077F8C(Burner *);
extern uptr fn_80077A18(void);
extern s32 fn_1_465D0(char *path, s32 arg1);

/* fzgx:begin fn_1_9A1E8 */
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);



typedef struct {
    u8 a, b, c, d;
} BurnerParam;

typedef struct {
    u32 w[4];
} BurnerColor;

typedef struct {
    s16 unk_0;
    BurnerParam unk_2;
    u8 unk_6[4];
    u8 pad_A[0x2];
    u32 unk_C[4];
    f32 unk_1C[4];
    uptr unk_2C;
    u8 pad_30[0x4];
    uptr unk_34;
    uptr unk_38;
    uptr unk_3C;
    u32 unk_40;
    u32 unk_44;
    u8 pad_48[LAYOUT_OFFSETOF(Obj_1_data_2A7E0, unk_70) - LAYOUT_OFFSETOF(Obj_1_data_2A7E0, unk_48)];  /* unk_68 is a uptr (the saved order table) */
    u8 unk_70;
    u8 pad_71[0x7];
    uptr unk_78;
    uptr unk_7C;
    uptr unk_80;
    s32 unk_84;
    u32 unk_88;
    BurnerColor unk_8C;
    f32 unk_9C;
    u16 unk_A0;
    u8 pad_A2[0x2];
} fn_1_9A1E8_BurnerState;


typedef struct {
    u8 pad_0[sizeof(uptr)];
    void (*init)(void);
    uptr unk_8[7];
} Data2ABAC;

typedef struct {
    u8 pad_0[0x30];
} Data2C8D0;



#ifdef __MWERKS__
u32 fn_1_9A1E8__fzgx_obj_lbl_1_data_2A0C0[4] = {1};
#else
FZGX_OWNER(lbl_1_data_2A0C0);
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2A0C0 (*(u32 (*)[4])(lbl_1_data_2A0C0__fzgx_owner + 0x0))
#endif
u8 fn_1_9A1E8__fzgx_pool_gap_2A0D0[0x2A7E0 - 0x2A0D0] = {1};
#ifdef __MWERKS__
fn_1_9A1E8_BurnerState fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0 = {1};
#else
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0 (*(fn_1_9A1E8_BurnerState *)&lbl_1_data_2A7E0)
#endif
#ifdef __MWERKS__
BurnerParam fn_1_9A1E8__fzgx_obj_lbl_1_data_2A884[21] = {1};
#else
/* lbl_1_data_2A884 is the tail of lbl_1_data_2A7E0 (retail +0xA4), which is pad_A2 + 2 in the widened layout */
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2A884 (*(BurnerParam (*)[21])(lbl_1_data_2A7E0.pad_A2 + 2))
#endif
u8 fn_1_9A1E8__fzgx_pool_gap_2A8D8[0x2ABAC - 0x2A8D8] = {1};
#ifdef __MWERKS__
Data2ABAC fn_1_9A1E8__fzgx_obj_lbl_1_data_2ABAC[22] = {1};
#else
FZGX_OWNER(lbl_1_data_2ABAC);
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2ABAC (*(Data2ABAC (*)[22])(lbl_1_data_2ABAC__fzgx_owner + 0x0))
#endif
u8 fn_1_9A1E8__fzgx_pool_gap_2AEC4[0x2C8D0 - 0x2AEC4] = {1};
#ifdef __MWERKS__
Data2C8D0 fn_1_9A1E8__fzgx_obj_lbl_1_data_2C8D0 = {1};
#endif
#ifdef __MWERKS__
BurnerColor fn_1_9A1E8__fzgx_obj_lbl_1_data_2C900 = {1};
BurnerColor fn_1_9A1E8__fzgx_obj_lbl_1_data_2C910[37] = {1};
#else
/* at_30 .. at_28C of lbl_1_data_2C8D0 are one run of u32 in both layouts (the pointer members all precede at_30) */
#include "rel/main_rel/data/lbl_1_data_2C8D0.h"
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2C900 (*(BurnerColor *)&lbl_1_data_2C8D0.at_30)
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2C910 ((BurnerColor *)&lbl_1_data_2C8D0.at_40)
#endif

static inline s32 rand(void)
{
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

static inline void srand(u32 seed)
{
    lbl_801A63C0 = seed ^ 0xCAE87FB5;
}

static inline Vec vec_zero(void)
{
    Vec v = {0.0f, 0.0f, 0.0f};
    return v;
}

void fn_1_9A1E8(void)
{
    s16 index = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0;
    uptr s3c = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_3C;
    u32 seed = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_40;
    uptr s78 = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_78;
    uptr s7c = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_7C;
    uptr s80 = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_80;
    u8 s70 = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_70;
    u32 next;
    s16 course;
    BurnerColor *color;
    s32 i;
    u32 viewports;
    s32 mode;

    fn_80008BEC(&fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0, 0, sizeof(fn_1_9A1E8_BurnerState));
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0 = index;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_3C = s3c;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_40 = seed;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_78 = s78;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_7C = s7c;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_80 = s80;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_70 = s70;
    for (i = 0; i < 4; i++) {
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_6[i] = 0;
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_C[i] = 0;
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_1C[i] = 0.0f;
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_2 = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A884[fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0 > 0 ? fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0 : 0];
    for (i = 0; i < 4; i++) {
        lbl_1_bss_6EA10[i] = vec_zero();
        lbl_1_bss_6EA40[i] = 0;
    }
    next = rand();
    srand(seed);
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_44 = rand();
    fn_1_9D9E4();
    fn_1_102FD0();
    if (fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0 > 0) {
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2ABAC[fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0].init();
    } else {
        fn_1_9AD20();
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_40 = lbl_801A66A0 + rand();
    srand(next);
    course = fn_1_7B054();
    if (fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_84 != 0) {
        viewports = 4;
    } else {
        viewports = fn_1_58C4();
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_88 = viewports;
    color = &fn_1_9A1E8__fzgx_obj_lbl_1_data_2C900;
    if ((u32)course < 37) {
        color = &fn_1_9A1E8__fzgx_obj_lbl_1_data_2C910[course];
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_8C = *color;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_9C = 0.0f;
    mode = lbl_1_bss_960;
    if (mode == 9 && lbl_1_bss_84.unk_14 != 0) {
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_9C = *(f32 *)lbl_1_bss_84.unk_14;
        lbl_1_bss_84.unk_14 = 0;
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_A0 = 0xF00;
    if (mode == 9) {
        switch (lbl_1_bss_9C.unk_1) {
        case 0:
            fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_A0 = 0x100;
            break;
        case 1:
            fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_A0 = 0x200;
            break;
        case 2:
            fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_A0 = 0x400;
            break;
        }
    }
}
/* fzgx:end fn_1_9A1E8 */

/* fzgx:begin fn_1_9A508 */
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);



typedef struct {
#if FZGX_RETAIL_LAYOUT
    u8 pad[0x20];
#else
    void *pad[8];
#endif
    void *callback;
} SelectionRow;

typedef struct {
    s16 index;
    u8 pad[0x3CA];
} SelectionState;

#ifdef __MWERKS__
u8 lbl_1_data_2A0C0[0x10] = "OCE_LIGHTMAP_A";
#else
extern u8 lbl_1_data_2A0C0[0x10];
#endif
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[16]; void *p_40[1]; u32 w_44[1]; void *p_48[1]; u32 w_4C[1]; void *p_50[1];
        u32 w_54[1]; void *p_58[1]; u32 w_5C[1]; void *p_60[1]; u32 w_64[31]; void *p_E0[1];
        u32 w_E4[1]; void *p_E8[1]; u32 w_EC[1]; void *p_F0[1]; u32 w_F4[1]; void *p_F8[1];
        u32 w_FC[1]; void *p_100[1]; u32 w_104[1]; void *p_108[1]; u32 w_10C[1]; void *p_110[1];
        u32 w_114[1]; void *p_118[1]; u32 w_11C[1]; void *p_120[1]; u32 w_124[4]; void *p_134[1];
        u32 w_138[42]; void *p_1E0[1]; u32 w_1E4[1]; void *p_1E8[1]; u32 w_1EC[1]; void *p_1F0[1];
        u32 w_1F4[1]; void *p_1F8[1]; u32 w_1FC[1]; void *p_200[1]; u32 w_204[1]; void *p_208[1];
        u32 w_20C[1]; void *p_210[1]; u32 w_214[1]; void *p_218[1]; u32 w_21C[1]; void *p_220[1];
        u32 w_224[1]; void *p_228[1]; u32 w_22C[1]; void *p_230[1]; u32 w_234[7]; void *p_250[1];
        u32 w_254[15]; void *p_290[1]; u32 w_294[1]; void *p_298[1]; u32 w_29C[1]; void *p_2A0[1];
        u32 w_2A4[5]; void *p_2B8[1]; u32 w_2BC[1]; void *p_2C0[1]; u32 w_2C4[1]; void *p_2C8[1];
        u32 w_2CC[1]; void *p_2D0[1]; u32 w_2D4[1]; void *p_2D8[1]; u32 w_2DC[3]; void *p_2E8[1];
        u32 w_2EC[5]; void *p_300[1]; u32 w_304[19]; void *p_350[1]; u32 w_354[1]; void *p_358[1];
        u32 w_35C[1]; void *p_360[1]; u32 w_364[1]; void *p_368[1]; u32 w_36C[3]; void *p_378[1];
        u32 w_37C[1]; void *p_380[1]; u32 w_384[1]; void *p_388[1]; u32 w_38C[1]; void *p_390[1];
        u32 w_394[9]; void *p_3B8[1]; u32 w_3BC[5]; void *p_3D0[1]; u32 w_3D4[1]; void *p_3D8[1];
        u32 w_3DC[16]; void *p_41C[1]; u32 w_420[1]; void *p_424[1]; u32 w_428[1]; void *p_42C[1];
        u32 w_430[7]; void *p_44C[1]; u32 w_450[25]; void *p_4B4[1]; u32 w_4B8[1]; void *p_4BC[1];
        u32 w_4C0[1]; void *p_4C4[1]; u32 w_4C8[1]; void *p_4CC[1]; u32 w_4D0[1]; void *p_4D4[1];
        u32 w_4D8[1]; void *p_4DC[1]; u32 w_4E0[1]; void *p_4E4[1]; u32 w_4E8[1]; void *p_4EC[1];
        u32 w_4F0[1]; void *p_4F4[1]; u32 w_4F8[6]; void *p_510[1]; u32 w_514[19]; void *p_560[1];
        u32 w_564[1]; void *p_568[1]; u32 w_56C[1]; void *p_570[1]; u32 w_574[1]; void *p_578[1];
        u32 w_57C[1]; void *p_580[1]; u32 w_584[1]; void *p_588[1]; u32 w_58C[7]; void *p_5A8[1];
        u32 w_5AC[18]; void *p_5F4[1]; u32 w_5F8[1]; void *p_5FC[1]; u32 w_600[1]; void *p_604[1];
        u32 w_608[1]; void *p_60C[1]; u32 w_610[1]; void *p_614[1]; u32 w_618[36]; void *p_6A8[1];
        u32 w_6AC[1]; void *p_6B0[1]; u32 w_6B4[1]; void *p_6B8[1]; u32 w_6BC[1]; void *p_6C0[1];
        u32 w_6C4[1]; void *p_6C8[1]; u32 w_6CC[1]; void *p_6D0[1]; u32 w_6D4[1]; void *p_6D8[1];
        u32 w_6DC[1]; void *p_6E0[1]; u32 w_6E4[1]; void *p_6E8[1]; u32 w_6EC[1]; void *p_6F0[1];
        u32 w_6F4[1]; void *p_6F8[1]; u32 w_6FC[5];
    } r;
    u32 w[452]; u8 v[0x710];
} fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_10 = {{
    {0x4F43455F, 0x57415645, 0x5F504154, 0x5F420000, 0x4F43455F, 0x4E414D49, 0x5F000000, 0x4F434E5F,
    0x504F4F4C, 0x0, 0x42494742, 0x4C55455F, 0x52454E5A, 0x5F465245, 0x41303100, 0x1},
    {lbl_1_data_2A0C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A0D0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0E0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A0F8__fzgx_offset_0}, {0x3, 0x0, 0x5F6C746D, 0x70000000, 0x5F6C746D, 0x70320000, 0x4F43455F,
    0x43415343, 0x4144455F, 0x0, 0x4F43455F, 0x4332375F, 0x43415343, 0x41444500, 0x43554245,
    0x5F474154, 0x455F415F, 0x4C4F4400, 0x43554245, 0x5F425F41, 0x5F4C4F44, 0x0, 0x43554245,
    0x5F445F41, 0x5F4C4F44, 0x0, 0x42494742, 0x4C55455F, 0x53554E30, 0x31000000, 0x2},
    {lbl_1_data_2A13C__fzgx_offset_0}, {0x2}, {lbl_1_data_2A144__fzgx_offset_0}, {0x0}, {lbl_1_data_2A14C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A15C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A16C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A17C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A18C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A19C__fzgx_offset_0}, {0x3, 0x0, 0x5F5F5F00, 0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3, 0x0,
    0x5041544C, 0x414D505F, 0x41000000, 0x5041544C, 0x414D505F, 0x42000000, 0x5041544C, 0x414D505F,
    0x43000000, 0x5041544C, 0x414D505F, 0x44000000, 0x424E535F, 0x534B595F, 0x4B554D4F, 0x5F000000,
    0x4C49475F, 0x47524F55, 0x4E445F41, 0x0, 0x4330385F, 0x5241494E, 0x524F4144, 0x0,
    0x4330395F, 0x5241494E, 0x524F4144, 0x0, 0x4332335F, 0x5241494E, 0x524F4144, 0x0,
    0x4333345F, 0x5241494E, 0x524F4144, 0x0, 0x52455041, 0x4952504F, 0x494E5400, 0x0},
    {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A240__fzgx_offset_0}, {0x0}, {lbl_1_data_2A250__fzgx_offset_0}, {0x0}, {lbl_1_data_2A260__fzgx_offset_0}, {0x0}, {lbl_1_data_2A270__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A280__fzgx_offset_0}, {0x0}, {lbl_1_data_2A290__fzgx_offset_0}, {0x0}, {lbl_1_data_2A2A0__fzgx_offset_0}, {0x3, 0x0, 0x3,
    0x0, 0x464C4147, 0x0, 0x0}, {lbl_1_data_2A314__fzgx_offset_0}, {0x3, 0x0, 0x464F525F,
    0x4546465F, 0x48413031, 0x0, 0x464F525F, 0x52454E5A, 0x5F465245, 0x41000000, 0x464F525F,
    0x4546465F, 0x47524E4C, 0x49470000, 0x1}, {lbl_1_data_2A32C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A33C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A34C__fzgx_offset_0}, {0x3, 0x0, 0x464F525F, 0x53554E00, 0x0}, {lbl_1_data_2A37C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x3,
    0x0, 0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3, 0x0, 0x535F5348, 0x49500000, 0x0},
    {lbl_1_data_2A3C4__fzgx_offset_0}, {0x3, 0x0, 0x53414E5F, 0x57415645, 0x5F504154, 0x5F4D0000, 0x53414E5F,
    0x57415645, 0x5F504154, 0x5F530000, 0x474F524F, 0x46524147, 0x5F767478, 0x0, 0x474F524F,
    0x46524147, 0x325F7674, 0x78000000, 0x1}, {lbl_1_data_2A3DC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3EC__fzgx_offset_0}, {0x1},
    {lbl_1_data_2A3FC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A40C__fzgx_offset_0}, {0x3, 0x0, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x3,
    0x0, 0x3, 0x0, 0x44494345, 0x0, 0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3,
    0x0, 0x434F494E, 0x0, 0x0}, {lbl_1_data_2A494__fzgx_offset_0}, {0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3,
    0x0, 0x4D45545F, 0x434F4D45, 0x54303200, 0x4546465F, 0x524F434B, 0x46495245, 0x5F415F52,
    0x32533100, 0x4546465F, 0x524F434B, 0x46495245, 0x5F425F52, 0x32533100, 0x1}, {lbl_1_data_2A4B4__fzgx_offset_0},
    {0x1}, {lbl_1_data_2A4C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4D4__fzgx_offset_0}, {0x3, 0x0, 0x4D45545F, 0x42494753,
    0x54415230, 0x31000000, 0x0}, {lbl_1_data_2A508__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0,
    0x454C565F, 0x544F5000, 0x454C565F, 0x434F4C4F, 0x4E590000, 0x454C565F, 0x544F5745, 0x52424153,
    0x4530315F, 0x415F4C4F, 0x44000000, 0x454C565F, 0x43415247, 0x4F30315F, 0x415F4C4F, 0x44000000,
    0x454C565F, 0x424F5830, 0x315F415F, 0x4C4F4400, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x0}, {lbl_1_data_2A530__fzgx_offset_0}, {0x0}, {lbl_1_data_2A538__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A544__fzgx_offset_0}, {0x0}, {lbl_1_data_2A55C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A570__fzgx_offset_0}, {0x3, 0x0,
    0x57494E44, 0x4F573031, 0x0, 0x0}, {lbl_1_data_2A5D0__fzgx_offset_0}, {0x3, 0x0, 0x53454152,
    0x43483031, 0x0, 0x53454152, 0x43485F41, 0x524D3031, 0x0, 0x53454152, 0x43485F41,
    0x524D3032, 0x0, 0x5343414D, 0x504F494E, 0x54303100, 0x464C4153, 0x48303100, 0x0},
    {lbl_1_data_2A5D0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A5EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A5F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A608__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A618__fzgx_offset_0}, {0x0}, {lbl_1_data_2A624__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x43554245,
    0x0, 0x0}, {lbl_1_data_2A66C__fzgx_offset_0}, {0x3, 0x0, 0x4654565F, 0x4C4F474F, 0x0,
    0x4654565F, 0x52494E47, 0x0, 0x4654565F, 0x52494E47, 0x5F460000, 0x4654565F, 0x45415254,
    0x48000000, 0x4654565F, 0x52494E47, 0x5F540000, 0x0}, {lbl_1_data_2A684__fzgx_offset_0}, {0x1}, {lbl_1_data_2A690__fzgx_offset_0},
    {0x1}, {lbl_1_data_2A69C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A6A8__fzgx_offset_0}, {0x1}, {lbl_1_data_2A6B4__fzgx_offset_0}, {0x3, 0x0,
    0x43415244, 0x49535000, 0x47414C44, 0x49535000, 0x57494E4E, 0x45523031, 0x0, 0x57494E4E,
    0x45523032, 0x0, 0x57494E4E, 0x45523033, 0x0, 0x57494E4E, 0x45523034, 0x0,
    0x48594F55, 0x53594F55, 0x53504F54, 0x0, 0x48594F55, 0x53594F55, 0x0, 0x4D55545F,
    0x47524F55, 0x4E440000, 0x4D55545F, 0x53544152, 0x53000000, 0x4D55545F, 0x43495459, 0x5F4C4947,
    0x48545300, 0x0}, {lbl_1_data_2A6F0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A6F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A700__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A70C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A718__fzgx_offset_0}, {0x0}, {lbl_1_data_2A724__fzgx_offset_0}, {0x0}, {lbl_1_data_2A730__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A740__fzgx_offset_0}, {0x0}, {lbl_1_data_2A74C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A758__fzgx_offset_0}, {0x0}, {lbl_1_data_2A764__fzgx_offset_0}, {0x3,
    0x0, 0x0, 0x0, 0x0}
}};
#ifdef __MWERKS__
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[62]; void *p_F8[42]; u32 w_1A0[41]; void *p_244[21]; u32 w_298[55]; void *p_374[21];
        u32 w_3C8[1];
    } r;
    u32 w[243]; SelectionState v;
} fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720 = {{
    {FZGX_BE32_WORD(0x8080), FZGX_BE32_WORD(0x80000000), 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}, {lbl_1_data_1E968__fzgx_offset_0, lbl_1_data_1E974__fzgx_offset_0,
    lbl_1_data_1E980__fzgx_offset_0, lbl_1_data_1E98C__fzgx_offset_0, lbl_1_data_1E998__fzgx_offset_0, lbl_1_data_1E9A4__fzgx_offset_0, lbl_1_data_1E9B0__fzgx_offset_0, lbl_1_data_1E9BC__fzgx_offset_0, lbl_1_data_1E9C8__fzgx_offset_0, lbl_1_data_1E9D4__fzgx_offset_0,
    lbl_1_data_1E9E0__fzgx_offset_0, lbl_1_data_1E9EC__fzgx_offset_0, lbl_1_data_1E9F8__fzgx_offset_0, lbl_1_data_1EA04__fzgx_offset_0, lbl_1_data_1EA10__fzgx_offset_0, lbl_1_data_1EA1C__fzgx_offset_0, lbl_1_data_1EA34__fzgx_offset_0, lbl_1_data_1EA40__fzgx_offset_0,
    lbl_1_data_1EA4C__fzgx_offset_0, lbl_1_data_1EA58__fzgx_offset_0, lbl_1_data_1EA64__fzgx_offset_0, lbl_1_data_1ED48__fzgx_offset_0, lbl_1_data_1ED54__fzgx_offset_0, lbl_1_data_1ED60__fzgx_offset_0, lbl_1_data_1ED6C__fzgx_offset_0, lbl_1_data_1ED78__fzgx_offset_0,
    lbl_1_data_1ED84__fzgx_offset_0, lbl_1_data_1ED90__fzgx_offset_0, lbl_1_data_1ED9C__fzgx_offset_0, lbl_1_data_1EDA8__fzgx_offset_0, lbl_1_data_1EDB4__fzgx_offset_0, lbl_1_data_1EDC0__fzgx_offset_0, lbl_1_data_1EDCC__fzgx_offset_0, lbl_1_data_1EDD8__fzgx_offset_0,
    lbl_1_data_1EDE4__fzgx_offset_0, lbl_1_data_1EDF0__fzgx_offset_0, lbl_1_data_1EDFC__fzgx_offset_0, lbl_1_data_1EE08__fzgx_offset_0, lbl_1_data_1EE14__fzgx_offset_0, lbl_1_data_1EE20__fzgx_offset_0, lbl_1_data_1EE2C__fzgx_offset_0, lbl_1_data_1EE38__fzgx_offset_0},
    {0x4E554C4C, 0x0, 0x4D555445, 0x20434954, 0x59000000, 0x504F5254, 0x20544F57, 0x4E000000,
    0x42494720, 0x424C5545, 0x0, 0x4C494748, 0x544E494E, 0x47000000, 0x53414E44, 0x204F4345,
    0x414E0000, 0x47524545, 0x4E20504C, 0x414E5400, 0x46495245, 0x20464945, 0x4C440000, 0x43415349,
    0x4E4F2050, 0x414C4143, 0x45000000, 0x4F555445, 0x52205350, 0x41434500, 0x4145524F, 0x504F4C49,
    0x53000000, 0x434F534D, 0x4F205445, 0x524D494E, 0x414C0000, 0x5048414E, 0x544F4D20, 0x524F4144,
    0x0}, {lbl_1_data_2A980__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A9A0__fzgx_offset_0, lbl_1_data_2A9A0__fzgx_offset_0, lbl_1_data_2A9AC__fzgx_offset_0,
    lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9C4__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0, lbl_1_data_2A9DC__fzgx_offset_0, lbl_1_data_2A9EC__fzgx_offset_0,
    lbl_1_data_2A9F8__fzgx_offset_0, lbl_1_data_2AA04__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2AA14__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0}, {0x0, 0x837E8385,
    0x815B8367, 0x20835683, 0x65834200, 0x837C815B, 0x83672083, 0x5E834583, 0x93000000, 0x83728362, /* fzgx-allow: A1 retail data bytes */
    0x834F2083, 0x75838B81, 0x5B000000, 0x83898343, 0x8367836A, 0x8393834F, 0x0, 0x83548393,
    0x83682083, 0x49815B83, 0x56838383, 0x93000000, 0x834F838A, 0x815B8393, 0x20837683, 0x89839383, /* fzgx-allow: A1 retail data bytes */
    0x67000000, 0x83748340, 0x83438341, 0x20837483, 0x42815B83, 0x8B836800, 0x834A8357, 0x836D2083,
    0x70838C83, 0x58000000, 0x83418345, 0x835E815B, 0x20835883, 0x79815B83, 0x58000000, 0x83478341,
    0x838D837C, 0x838A8358, 0x0, 0x83528358, 0x83822083, 0x5E815B83, 0x7E836983, 0x8B000000,
    0x83748340, 0x83938367, 0x83802083, 0x8D815B83, 0x68000000}, {lbl_1_data_2A980__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA8C__fzgx_offset_0,
    lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AABC__fzgx_offset_0, lbl_1_data_2AABC__fzgx_offset_0, lbl_1_data_2AAD0__fzgx_offset_0,
    lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAF8__fzgx_offset_0, lbl_1_data_2AB08__fzgx_offset_0, lbl_1_data_2AB1C__fzgx_offset_0, lbl_1_data_2AB2C__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0,
    lbl_1_data_2AB40__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0}, {0x0}
}};
#else
/* retail lbl_1_data_2A7E0 itself (index = unk_0, the current stage): only the index is read, so the view
   stops there (SelectionState is wider than the object) */
#define fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720 (*(union { struct { s16 index; } v; } *)&lbl_1_data_2A7E0)
#endif
#if FZGX_RETAIL_LAYOUT
static union { struct { u32 w_0[9]; void *p_24[180]; u32 w_2F4[54]; void *p_3CC[20]; u32 w_41C[24]; void *p_47C[19]; } r; u32 w[306]; SelectionRow v[34]; } fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_AEC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0}, {fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0,
    fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0, fn_1_DAEFC__fzgx_offset_0,
    fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0,
    fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0,
    fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0, fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0,
    fn_1_DAA34__fzgx_offset_0, fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0, fn_1_D3C04__fzgx_offset_0,
    fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0,
    fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0,
    fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0, fn_1_D8F4C__fzgx_offset_0,
    fn_1_D8FC4__fzgx_offset_0, fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0,
    fn_1_D8F4C__fzgx_offset_0, fn_1_D8FC4__fzgx_offset_0, fn_1_DC204__fzgx_offset_0, fn_1_DC208__fzgx_offset_0, fn_1_DC264__fzgx_offset_0, fn_1_DC268__fzgx_offset_0, fn_1_DC2F8__fzgx_offset_0, fn_1_DC33C__fzgx_offset_0,
    fn_1_DC3A0__fzgx_offset_0, fn_1_DCB9C__fzgx_offset_0, fn_1_DCBF4__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0, fn_1_F5B38__fzgx_offset_0,
    fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0,
    fn_1_F5B38__fzgx_offset_0, fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0, fn_1_FA6C0__fzgx_offset_0, fn_1_FA75C__fzgx_offset_0, fn_1_FA82C__fzgx_offset_0,
    fn_1_FA830__fzgx_offset_0, fn_1_FA854__fzgx_offset_0, fn_1_FA878__fzgx_offset_0, fn_1_FA898__fzgx_offset_0, fn_1_FB770__fzgx_offset_0, fn_1_FB798__fzgx_offset_0, fn_1_FE5E0__fzgx_offset_0, fn_1_FE5E4__fzgx_offset_0,
    fn_1_FE640__fzgx_offset_0, fn_1_FE644__fzgx_offset_0, fn_1_FE780__fzgx_offset_0, fn_1_FE784__fzgx_offset_0, fn_1_FE7D4__fzgx_offset_0, fn_1_101348__fzgx_offset_0, fn_1_1013A0__fzgx_offset_0, fn_1_153988__fzgx_offset_0,
    fn_1_15398C__fzgx_offset_0, fn_1_1539D0__fzgx_offset_0, fn_1_153A28__fzgx_offset_0, fn_1_153AAC__fzgx_offset_0, fn_1_153AB0__fzgx_offset_0, fn_1_153AF4__fzgx_offset_0, fn_1_1543E8__fzgx_offset_0, fn_1_154410__fzgx_offset_0,
    fn_1_150500__fzgx_offset_0, fn_1_150518__fzgx_offset_0, fn_1_150570__fzgx_offset_0, fn_1_1505B4__fzgx_offset_0, fn_1_150574__fzgx_offset_0, fn_1_150608__fzgx_offset_0, fn_1_150650__fzgx_offset_0, fn_1_151764__fzgx_offset_0,
    fn_1_15176C__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0,
    fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0,
    fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1586A8__fzgx_offset_0, fn_1_1586AC__fzgx_offset_0, fn_1_158980__fzgx_offset_0, fn_1_158984__fzgx_offset_0, fn_1_15903C__fzgx_offset_0,
    fn_1_159040__fzgx_offset_0, fn_1_159060__fzgx_offset_0, fn_1_159064__fzgx_offset_0, fn_1_15906C__fzgx_offset_0, fn_1_15B428__fzgx_offset_0, fn_1_15B42C__fzgx_offset_0, fn_1_15B4F8__fzgx_offset_0, fn_1_15B4FC__fzgx_offset_0,
    fn_1_15B51C__fzgx_offset_0, fn_1_15B520__fzgx_offset_0, fn_1_15B540__fzgx_offset_0, fn_1_15B698__fzgx_offset_0, fn_1_15B70C__fzgx_offset_0}, {0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x62675F6D, 0x75740000,
    0x62675F70, 0x6F720000, 0x62675F70, 0x6F725F73, 0x0, 0x62675F62, 0x69670000, 0x62675F62,
    0x69675F73, 0x0, 0x62675F6C, 0x69670000, 0x62675F73, 0x616E0000, 0x62675F73, 0x616E5F73,
    0x0, 0x62675F66, 0x6F720000, 0x62675F66, 0x69720000, 0x62675F66, 0x69725F73, 0x0,
    0x62675F63, 0x61730000, 0x62675F6D, 0x65740000, 0x62675F74, 0x6F770000, 0x62675F65, 0x6C650000,
    0x62675F63, 0x6F6D0000, 0x62675F63, 0x6F6D5F73, 0x0, 0x62675F72, 0x61690000, 0x62675F77,
    0x696E5F67, 0x78000000, 0x0}, {lbl_1_data_2AEC4__fzgx_offset_0, lbl_1_data_2AECC__fzgx_offset_0, lbl_1_data_2AED4__fzgx_offset_0, lbl_1_data_2AEE0__fzgx_offset_0, lbl_1_data_2AEE8__fzgx_offset_0,
    lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEFC__fzgx_offset_0, lbl_1_data_2AF04__fzgx_offset_0, lbl_1_data_2AF10__fzgx_offset_0, lbl_1_data_2AF18__fzgx_offset_0, lbl_1_data_2AF20__fzgx_offset_0, lbl_1_data_2AF2C__fzgx_offset_0,
    lbl_1_data_2AF34__fzgx_offset_0, lbl_1_data_2AF3C__fzgx_offset_0, lbl_1_data_2AF44__fzgx_offset_0, lbl_1_data_2AF4C__fzgx_offset_0, lbl_1_data_2AF54__fzgx_offset_0, lbl_1_data_2AF60__fzgx_offset_0, lbl_1_data_2AF68__fzgx_offset_0}, {0x0,
    0x0, 0x4, 0x202C0, 0x202C0, 0x18B0, 0x18B0, 0xFD80, 0xFD80,
    0x1C60, 0x1C60, 0x226C, 0x764, 0x764, 0x174, 0x1B1E8, 0x1704,
    0x2748, 0x4, 0x4, 0x157CC, 0x128, 0x0, 0x0}, {lbl_1_data_2A30C__fzgx_offset_0,
    lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0, lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A41C__fzgx_offset_0,
    lbl_1_data_2A35C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A484__fzgx_offset_0, lbl_1_data_2A4E8__fzgx_offset_0, lbl_1_data_2A5DC__fzgx_offset_0, lbl_1_data_2A528__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0,
    lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A664__fzgx_offset_0}
}};
#else
/* the stage hook table (lbl_1_data_2ABAC, nine code addresses per stage) at the host stride; rows 0..21 */
static union { SelectionRow v[22]; } fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_AEC = {{
    {{0}, 0},
    {{fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0}, fn_1_101454__fzgx_offset_0},
    {{fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0, fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0}, fn_1_DC1C0__fzgx_offset_0},
    {{fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0, fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0}, fn_1_DC1C0__fzgx_offset_0},
    {{fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0, fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0}, fn_1_DABB4__fzgx_offset_0},
    {{fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0, fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0}, fn_1_DABB4__fzgx_offset_0},
    {{fn_1_D3C00__fzgx_offset_0, fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0}, fn_1_D5C70__fzgx_offset_0},
    {{fn_1_D3C00__fzgx_offset_0, fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0}, fn_1_D5C70__fzgx_offset_0},
    {{fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0, fn_1_D8F4C__fzgx_offset_0}, fn_1_D8FC4__fzgx_offset_0},
    {{fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0, fn_1_D8F4C__fzgx_offset_0}, fn_1_D8FC4__fzgx_offset_0},
    {{fn_1_DC204__fzgx_offset_0, fn_1_DC208__fzgx_offset_0, fn_1_DC264__fzgx_offset_0, fn_1_DC268__fzgx_offset_0, fn_1_DC2F8__fzgx_offset_0, fn_1_DC33C__fzgx_offset_0, fn_1_DC3A0__fzgx_offset_0, fn_1_DCB9C__fzgx_offset_0}, fn_1_DCBF4__fzgx_offset_0},
    {{fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0, fn_1_F5B38__fzgx_offset_0, fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0}, fn_1_F70C8__fzgx_offset_0},
    {{fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0, fn_1_F5B38__fzgx_offset_0, fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0}, fn_1_F70C8__fzgx_offset_0},
    {{fn_1_FA6C0__fzgx_offset_0, fn_1_FA75C__fzgx_offset_0, fn_1_FA82C__fzgx_offset_0, fn_1_FA830__fzgx_offset_0, fn_1_FA854__fzgx_offset_0, fn_1_FA878__fzgx_offset_0, fn_1_FA898__fzgx_offset_0, fn_1_FB770__fzgx_offset_0}, fn_1_FB798__fzgx_offset_0},
    {{fn_1_FE5E0__fzgx_offset_0, fn_1_FE5E4__fzgx_offset_0, fn_1_FE640__fzgx_offset_0, fn_1_FE644__fzgx_offset_0, fn_1_FE780__fzgx_offset_0, fn_1_FE784__fzgx_offset_0, fn_1_FE7D4__fzgx_offset_0, fn_1_101348__fzgx_offset_0}, fn_1_1013A0__fzgx_offset_0},
    {{fn_1_153988__fzgx_offset_0, fn_1_15398C__fzgx_offset_0, fn_1_1539D0__fzgx_offset_0, fn_1_153A28__fzgx_offset_0, fn_1_153AAC__fzgx_offset_0, fn_1_153AB0__fzgx_offset_0, fn_1_153AF4__fzgx_offset_0, fn_1_1543E8__fzgx_offset_0}, fn_1_154410__fzgx_offset_0},
    {{fn_1_150500__fzgx_offset_0, fn_1_150518__fzgx_offset_0, fn_1_150570__fzgx_offset_0, fn_1_1505B4__fzgx_offset_0, fn_1_150574__fzgx_offset_0, fn_1_150608__fzgx_offset_0, fn_1_150650__fzgx_offset_0, fn_1_151764__fzgx_offset_0}, fn_1_15176C__fzgx_offset_0},
    {{fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0}, fn_1_101454__fzgx_offset_0},
    {{fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0}, fn_1_101454__fzgx_offset_0},
    {{fn_1_1586A8__fzgx_offset_0, fn_1_1586AC__fzgx_offset_0, fn_1_158980__fzgx_offset_0, fn_1_158984__fzgx_offset_0, fn_1_15903C__fzgx_offset_0, fn_1_159040__fzgx_offset_0, fn_1_159060__fzgx_offset_0, fn_1_159064__fzgx_offset_0}, fn_1_15906C__fzgx_offset_0},
    {{fn_1_15B428__fzgx_offset_0, fn_1_15B42C__fzgx_offset_0, fn_1_15B4F8__fzgx_offset_0, fn_1_15B4FC__fzgx_offset_0, fn_1_15B51C__fzgx_offset_0, fn_1_15B520__fzgx_offset_0, fn_1_15B540__fzgx_offset_0, fn_1_15B698__fzgx_offset_0}, fn_1_15B70C__fzgx_offset_0},
    {{0}, 0}
}};
#endif
static union { struct { void *p_0[1]; u32 w_4[1]; } r; u32 w[2]; u32 v[2]; } fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_FB4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {lbl_1_data_2A6C0__fzgx_offset_0}, {0x0}
}};
static union { struct { u32 w_0[1]; void *p_4[20]; u32 w_54[2]; } r; u32 w[23]; void *v[23]; } fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_FBC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0}, {lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0,
    lbl_1_data_2A444__fzgx_offset_0, lbl_1_data_2A444__fzgx_offset_0, lbl_1_data_2A384__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A49C__fzgx_offset_0, lbl_1_data_2A518__fzgx_offset_0, lbl_1_data_2A62C__fzgx_offset_0,
    lbl_1_data_2A580__fzgx_offset_0, lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A674__fzgx_offset_0, lbl_1_data_2A774__fzgx_offset_0}, {0x0, 0x8010101}
}};

void fn_1_9A508(void) {
    s32 index = fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720.v.index;
#ifndef __MWERKS__
    /* lbl_1_bss_3BE0 is NULL between the stage teardown (stcoli.c fn_1_14CB4) and the next load; retail reads low memory here */
    if (COLI_HDR == NULL) {
        return;
    }
#endif
    fn_1_9AD20();
    fn_1_9D0EC((NameEntry *)COLI_HDR->sub54, COLI_HDR->sub54Count,
               (NameRule *)fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_FBC.v[index],
               (s32 (*)(s32, NameEntry *))fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_AEC.v[index].callback);
}
/* fzgx:end fn_1_9A508 */

/* fzgx:begin fn_1_9A578 */
// Advances the burner state and invokes the callback for the active entry.
void fn_1_9A578(void) {
    void (**callback)(void);

    if (lbl_1_data_2A7E0.unk_0 > 0) {
        fn_1_10302C();
        callback = (void (**)(void))&lbl_1_data_2ABAC;
        callback[lbl_1_data_2A7E0.unk_0 * 9 + 2]();
    }
}
/* fzgx:end fn_1_9A578 */

/* fzgx:begin fn_1_9A5CC */
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);


#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_9A5CC_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 6885000.0f;
    d = 4503599627370496.0;
}
#pragma section code_type ".text"

/* local view of lbl_1_data_2A7E0 with the fields this function touches (globals.h's type lacks 0x6-0x2B) */
typedef struct {
    s16 unk_0;
    u8 pad_2[0x4];
    u8 unk_6[4];
    u8 pad_A[0x2];
    u32 unk_C[4];
    f32 unk_1C[4];
    uptr unk_2C;
    u8 pad_30[0x4];
    uptr unk_34;
    uptr unk_38;
    uptr unk_3C;
    u8 pad_40[0x4];
    u32 unk_44;
    u8 pad_48[LAYOUT_OFFSETOF(Obj_1_data_2A7E0, unk_78) - LAYOUT_OFFSETOF(Obj_1_data_2A7E0, unk_48)];  /* unk_68 is a uptr */
    uptr unk_78;
    uptr unk_7C;
    uptr unk_80;
    s32 unk_84;
    u32 unk_88;
    u8 pad_8C[0x8];
    f32 unk_94;
    f32 unk_98;
    u8 pad_9C[0x5C];
} fn_1_9A5CC_Data2A7E0;

/* one of the 0x24-byte entries of lbl_1_data_2ABAC (0x318 bytes, 22 entries) */
typedef struct {
    u8 pad_0[3 * sizeof(uptr)];
    void (*unk_C)(void);
    uptr unk_10[5];
} fn_1_9A5CC_Data2ABAC;

typedef struct {
    u8 pad_0[0x4];
    uptr unk_4;
    u32 unk_8;
    f32 unk_C;
    u32 unk_10;
    uptr unk_14;
    u32 unk_18;
    f32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    uptr unk_28;
    u8 pad_2C[0x264];
} fn_1_9A5CC_Data2C8D0;


/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base (lbl_1_data_2A0C0); the fzgx_pool_gap_ objects span the retail objects in between */
#ifdef __MWERKS__
u32 fn_1_9A5CC__fzgx_obj_lbl_1_data_2A0C0[4] = {1};
#else
FZGX_OWNER(lbl_1_data_2A0C0);
#define fn_1_9A5CC__fzgx_obj_lbl_1_data_2A0C0 (*(u32 (*)[4])(lbl_1_data_2A0C0__fzgx_owner + 0x0))
#endif
u8 fn_1_9A5CC__fzgx_pool_gap_2A0D0[0x2A7E0 - 0x2A0D0] = {1};
#ifdef __MWERKS__
fn_1_9A5CC_Data2A7E0 fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0 = {1};
#else
#define fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0 (*(fn_1_9A5CC_Data2A7E0 *)&lbl_1_data_2A7E0)
#endif
u8 fn_1_9A5CC__fzgx_pool_gap_2A8D8[0x2ABAC - 0x2A8D8] = {1};
#ifdef __MWERKS__
fn_1_9A5CC_Data2ABAC fn_1_9A5CC__fzgx_obj_lbl_1_data_2ABAC[22] = {1};
#else
FZGX_OWNER(lbl_1_data_2ABAC);
#define fn_1_9A5CC__fzgx_obj_lbl_1_data_2ABAC (*(fn_1_9A5CC_Data2ABAC (*)[22])(lbl_1_data_2ABAC__fzgx_owner + 0x0))
#endif
u8 fn_1_9A5CC__fzgx_pool_gap_2AEC4[0x2C8D0 - 0x2AEC4] = {1};
#ifdef __MWERKS__
fn_1_9A5CC_Data2C8D0 fn_1_9A5CC__fzgx_obj_lbl_1_data_2C8D0 = {1};
#else
FZGX_OWNER(lbl_1_data_2C8D0);
#define fn_1_9A5CC__fzgx_obj_lbl_1_data_2C8D0 (*(fn_1_9A5CC_Data2C8D0 *)(lbl_1_data_2C8D0__fzgx_owner + 0x0))
#endif

/* The BackGroundCalc task (priority 23). Stores the viewport count, advances four frame counters (each by its
 * step byte; counter 1 holds while fn_1_3F0C8 returns 0x27) that wrap at 6885000 and are mirrored as floats,
 * then runs entry [0x2A7E0]'s update from lbl_1_data_2ABAC while that index is positive and fn_1_9D230 is 0
 * (fewer than three viewports), and fn_1_9AD54 otherwise. */
void fn_1_9A5CC(void) {
    u32 viewports;
    s32 i;

    if (fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_84 != 0) {
        viewports = 4;
    } else {
        viewports = fn_1_58C4();
    }
    fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_88 = viewports;
    fn_1_9A5CC__fzgx_obj_lbl_1_data_2C8D0.unk_C = fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_98;
    fn_1_9A5CC__fzgx_obj_lbl_1_data_2C8D0.unk_1C = fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_94;
    for (i = 0; i < 4; i++) {
        /* retail stores single bytes at 0x2A7E6 + i (stb), though symbols.txt types lbl_1_data_2A7E0 as 4-byte data */
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[i] = 0;
        switch (i) {
        case 1:
            if ((s16)fn_1_3F0C8() != 0x27) {
                fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[i] = 1;
            }
            break;
        default:
            fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[i] = 1;
            break;
        }
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[i] += fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[i];
        if (fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[i] >= 6885000) {
            fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[i] = 0;
        }
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_1C[i] = fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[i];
    }
    fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_44++;
    if (lbl_1_bss_960 == 10) {
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[1] = 0;
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[1] = 6885000;
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_1C[1] = 6885000.0f;
    }
    fn_1_103030();
    if (fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_0 > 0) {
        fn_1_9D260();
        if (fn_1_9D230() == 0) {
            fn_1_9A5CC__fzgx_obj_lbl_1_data_2ABAC[fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_0].unk_C();
            return;
        }
    }
    fn_1_9AD54();
}
/* fzgx:end fn_1_9A5CC */

/* fzgx:begin fn_1_9A770 */
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);


typedef void (*fn_1_9A770_callback)(void);

// Invokes the registered burner callback when one is installed.
void fn_1_9A770(void) {
    fn_1_9A770_callback callback = (fn_1_9A770_callback)lbl_1_data_2A7E0.unk_38;

    if (callback != 0) {
        callback();
    }
}
/* fzgx:end fn_1_9A770 */

/* fzgx:begin fn_1_9A7A8 */
void fn_1_9A7A8(u32 *value) {
    *(u32 *)((u8 *)&lbl_1_data_2A7E0 + 2) = *value;
}
/* fzgx:end fn_1_9A7A8 */

/* fzgx:begin fn_1_9A7BC */
/* The stage state lbl_1_data_2A7E0 under its widened layout: the same fields, the pads reach them. */
#if FZGX_RETAIL_LAYOUT
#define FN9A7BC_PAD_02 0x82
#else
#define FN9A7BC_PAD_02 (__builtin_offsetof(Obj_1_data_2A7E0, unk_84) - 2)
#endif
typedef struct {
    s16 idx;
    u8 pad_02[FN9A7BC_PAD_02];
    s32 unk_84;
    s32 unk_88;
    u8 pad_8C[8];
    f32 unk_94;
    f32 unk_98;
} Fn9A7BCA;

#if FZGX_RETAIL_LAYOUT
#define FN9A7BC_B_PAD 0xc
#define FN9A7BC_B_PAD2 0xc
#else
#define FN9A7BC_B_PAD __builtin_offsetof(fn_1_9A5CC_Data2C8D0, unk_C)
#define FN9A7BC_B_PAD2 (__builtin_offsetof(fn_1_9A5CC_Data2C8D0, unk_1C) - __builtin_offsetof(fn_1_9A5CC_Data2C8D0, unk_C) - sizeof(f32))
#endif
#ifndef __MWERKS__
/* only the word view `.w` of the retail pool unions is read */
typedef union {
    u32 w[1];
} Fn9A770PoolWords;
#endif
typedef struct {
    u8 pad[FN9A7BC_B_PAD];
    f32 unk_c;
    u8 pad2[FN9A7BC_B_PAD2];
    f32 unk_1c;
} Fn9A7BCB;

typedef struct {
    u8 pad[5 * sizeof(void *)];
    void (*fn)(void);
    u8 pad2[3 * sizeof(void *)];
} Fn9A7BCC;



#pragma opt_common_subs off
static inline s32 Fn9A7BC_flag(Fn9A7BCA *a) {
    return a->unk_84;
}


static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[20]; void *p_50[1]; u32 w_54[1]; void *p_58[1]; u32 w_5C[1]; void *p_60[1];
        u32 w_64[1]; void *p_68[1]; u32 w_6C[1]; void *p_70[1]; u32 w_74[31]; void *p_F0[1];
        u32 w_F4[1]; void *p_F8[1]; u32 w_FC[1]; void *p_100[1]; u32 w_104[1]; void *p_108[1];
        u32 w_10C[1]; void *p_110[1]; u32 w_114[1]; void *p_118[1]; u32 w_11C[1]; void *p_120[1];
        u32 w_124[1]; void *p_128[1]; u32 w_12C[1]; void *p_130[1]; u32 w_134[4]; void *p_144[1];
        u32 w_148[42]; void *p_1F0[1]; u32 w_1F4[1]; void *p_1F8[1]; u32 w_1FC[1]; void *p_200[1];
        u32 w_204[1]; void *p_208[1]; u32 w_20C[1]; void *p_210[1]; u32 w_214[1]; void *p_218[1];
        u32 w_21C[1]; void *p_220[1]; u32 w_224[1]; void *p_228[1]; u32 w_22C[1]; void *p_230[1];
        u32 w_234[1]; void *p_238[1]; u32 w_23C[1]; void *p_240[1]; u32 w_244[7]; void *p_260[1];
        u32 w_264[15]; void *p_2A0[1]; u32 w_2A4[1]; void *p_2A8[1]; u32 w_2AC[1]; void *p_2B0[1];
        u32 w_2B4[5]; void *p_2C8[1]; u32 w_2CC[1]; void *p_2D0[1]; u32 w_2D4[1]; void *p_2D8[1];
        u32 w_2DC[1]; void *p_2E0[1]; u32 w_2E4[1]; void *p_2E8[1]; u32 w_2EC[3]; void *p_2F8[1];
        u32 w_2FC[5]; void *p_310[1]; u32 w_314[19]; void *p_360[1]; u32 w_364[1]; void *p_368[1];
        u32 w_36C[1]; void *p_370[1]; u32 w_374[1]; void *p_378[1]; u32 w_37C[3]; void *p_388[1];
        u32 w_38C[1]; void *p_390[1]; u32 w_394[1]; void *p_398[1]; u32 w_39C[1]; void *p_3A0[1];
        u32 w_3A4[9]; void *p_3C8[1]; u32 w_3CC[5]; void *p_3E0[1]; u32 w_3E4[1]; void *p_3E8[1];
        u32 w_3EC[16]; void *p_42C[1]; u32 w_430[1]; void *p_434[1]; u32 w_438[1]; void *p_43C[1];
        u32 w_440[7]; void *p_45C[1]; u32 w_460[25]; void *p_4C4[1]; u32 w_4C8[1]; void *p_4CC[1];
        u32 w_4D0[1]; void *p_4D4[1]; u32 w_4D8[1]; void *p_4DC[1]; u32 w_4E0[1]; void *p_4E4[1];
        u32 w_4E8[1]; void *p_4EC[1]; u32 w_4F0[1]; void *p_4F4[1]; u32 w_4F8[1]; void *p_4FC[1];
        u32 w_500[1]; void *p_504[1]; u32 w_508[6]; void *p_520[1]; u32 w_524[19]; void *p_570[1];
        u32 w_574[1]; void *p_578[1]; u32 w_57C[1]; void *p_580[1]; u32 w_584[1]; void *p_588[1];
        u32 w_58C[1]; void *p_590[1]; u32 w_594[1]; void *p_598[1]; u32 w_59C[7]; void *p_5B8[1];
        u32 w_5BC[18]; void *p_604[1]; u32 w_608[1]; void *p_60C[1]; u32 w_610[1]; void *p_614[1];
        u32 w_618[1]; void *p_61C[1]; u32 w_620[1]; void *p_624[1]; u32 w_628[36]; void *p_6B8[1];
        u32 w_6BC[1]; void *p_6C0[1]; u32 w_6C4[1]; void *p_6C8[1]; u32 w_6CC[1]; void *p_6D0[1];
        u32 w_6D4[1]; void *p_6D8[1]; u32 w_6DC[1]; void *p_6E0[1]; u32 w_6E4[1]; void *p_6E8[1];
        u32 w_6EC[1]; void *p_6F0[1]; u32 w_6F4[1]; void *p_6F8[1]; u32 w_6FC[1]; void *p_700[1];
        u32 w_704[1]; void *p_708[1]; u32 w_70C[5];
    } r;
    u32 w[456];
} fn_1_9A770__fzgx_pool_data_lbl_1_data_2A0C0 = {{
    {0x4F43455F, 0x4C494748, 0x544D4150, 0x5F410000, 0x4F43455F, 0x57415645, 0x5F504154, 0x5F420000,
    0x4F43455F, 0x4E414D49, 0x5F000000, 0x4F434E5F, 0x504F4F4C, 0x0, 0x42494742, 0x4C55455F,
    0x52454E5A, 0x5F465245, 0x41303100, 0x1}, {lbl_1_data_2A0C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A0D0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A0E0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0F8__fzgx_offset_0}, {0x3, 0x0, 0x5F6C746D,
    0x70000000, 0x5F6C746D, 0x70320000, 0x4F43455F, 0x43415343, 0x4144455F, 0x0, 0x4F43455F,
    0x4332375F, 0x43415343, 0x41444500, 0x43554245, 0x5F474154, 0x455F415F, 0x4C4F4400, 0x43554245,
    0x5F425F41, 0x5F4C4F44, 0x0, 0x43554245, 0x5F445F41, 0x5F4C4F44, 0x0, 0x42494742,
    0x4C55455F, 0x53554E30, 0x31000000, 0x2}, {lbl_1_data_2A13C__fzgx_offset_0}, {0x2}, {lbl_1_data_2A144__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A14C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A15C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A16C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A17C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A18C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A19C__fzgx_offset_0}, {0x3, 0x0, 0x5F5F5F00,
    0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3, 0x0, 0x5041544C, 0x414D505F, 0x41000000, 0x5041544C,
    0x414D505F, 0x42000000, 0x5041544C, 0x414D505F, 0x43000000, 0x5041544C, 0x414D505F, 0x44000000,
    0x424E535F, 0x534B595F, 0x4B554D4F, 0x5F000000, 0x4C49475F, 0x47524F55, 0x4E445F41, 0x0,
    0x4330385F, 0x5241494E, 0x524F4144, 0x0, 0x4330395F, 0x5241494E, 0x524F4144, 0x0,
    0x4332335F, 0x5241494E, 0x524F4144, 0x0, 0x4333345F, 0x5241494E, 0x524F4144, 0x0,
    0x52455041, 0x4952504F, 0x494E5400, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x0}, {lbl_1_data_2A240__fzgx_offset_0}, {0x0}, {lbl_1_data_2A250__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A260__fzgx_offset_0}, {0x0}, {lbl_1_data_2A270__fzgx_offset_0}, {0x0}, {lbl_1_data_2A280__fzgx_offset_0}, {0x0}, {lbl_1_data_2A290__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A2A0__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x464C4147, 0x0, 0x0},
    {lbl_1_data_2A314__fzgx_offset_0}, {0x3, 0x0, 0x464F525F, 0x4546465F, 0x48413031, 0x0, 0x464F525F,
    0x52454E5A, 0x5F465245, 0x41000000, 0x464F525F, 0x4546465F, 0x47524E4C, 0x49470000, 0x1},
    {lbl_1_data_2A32C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A33C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A34C__fzgx_offset_0}, {0x3, 0x0, 0x464F525F,
    0x53554E00, 0x0}, {lbl_1_data_2A37C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3,
    0x0, 0x535F5348, 0x49500000, 0x0}, {lbl_1_data_2A3C4__fzgx_offset_0}, {0x3, 0x0, 0x53414E5F,
    0x57415645, 0x5F504154, 0x5F4D0000, 0x53414E5F, 0x57415645, 0x5F504154, 0x5F530000, 0x474F524F,
    0x46524147, 0x5F767478, 0x0, 0x474F524F, 0x46524147, 0x325F7674, 0x78000000, 0x1},
    {lbl_1_data_2A3DC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3EC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3FC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A40C__fzgx_offset_0}, {0x3,
    0x0, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x3, 0x0, 0x44494345,
    0x0, 0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x434F494E, 0x0, 0x0},
    {lbl_1_data_2A494__fzgx_offset_0}, {0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x4D45545F, 0x434F4D45, 0x54303200,
    0x4546465F, 0x524F434B, 0x46495245, 0x5F415F52, 0x32533100, 0x4546465F, 0x524F434B, 0x46495245,
    0x5F425F52, 0x32533100, 0x1}, {lbl_1_data_2A4B4__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4D4__fzgx_offset_0},
    {0x3, 0x0, 0x4D45545F, 0x42494753, 0x54415230, 0x31000000, 0x0}, {lbl_1_data_2A508__fzgx_offset_0},
    {0x3, 0x0, 0x3, 0x0, 0x454C565F, 0x544F5000, 0x454C565F, 0x434F4C4F,
    0x4E590000, 0x454C565F, 0x544F5745, 0x52424153, 0x4530315F, 0x415F4C4F, 0x44000000, 0x454C565F,
    0x43415247, 0x4F30315F, 0x415F4C4F, 0x44000000, 0x454C565F, 0x424F5830, 0x315F415F, 0x4C4F4400,
    0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A530__fzgx_offset_0}, {0x0}, {lbl_1_data_2A538__fzgx_offset_0}, {0x0}, {lbl_1_data_2A544__fzgx_offset_0}, {0x0}, {lbl_1_data_2A55C__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A570__fzgx_offset_0}, {0x3, 0x0, 0x57494E44, 0x4F573031, 0x0, 0x0},
    {lbl_1_data_2A5D0__fzgx_offset_0}, {0x3, 0x0, 0x53454152, 0x43483031, 0x0, 0x53454152, 0x43485F41,
    0x524D3031, 0x0, 0x53454152, 0x43485F41, 0x524D3032, 0x0, 0x5343414D, 0x504F494E,
    0x54303100, 0x464C4153, 0x48303100, 0x0}, {lbl_1_data_2A5D0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A5EC__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A5F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A608__fzgx_offset_0}, {0x0}, {lbl_1_data_2A618__fzgx_offset_0}, {0x0}, {lbl_1_data_2A624__fzgx_offset_0}, {0x3,
    0x0, 0x3, 0x0, 0x43554245, 0x0, 0x0}, {lbl_1_data_2A66C__fzgx_offset_0}, {0x3,
    0x0, 0x4654565F, 0x4C4F474F, 0x0, 0x4654565F, 0x52494E47, 0x0, 0x4654565F,
    0x52494E47, 0x5F460000, 0x4654565F, 0x45415254, 0x48000000, 0x4654565F, 0x52494E47, 0x5F540000,
    0x0}, {lbl_1_data_2A684__fzgx_offset_0}, {0x1}, {lbl_1_data_2A690__fzgx_offset_0}, {0x1}, {lbl_1_data_2A69C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A6A8__fzgx_offset_0},
    {0x1}, {lbl_1_data_2A6B4__fzgx_offset_0}, {0x3, 0x0, 0x43415244, 0x49535000, 0x47414C44, 0x49535000,
    0x57494E4E, 0x45523031, 0x0, 0x57494E4E, 0x45523032, 0x0, 0x57494E4E, 0x45523033,
    0x0, 0x57494E4E, 0x45523034, 0x0, 0x48594F55, 0x53594F55, 0x53504F54, 0x0,
    0x48594F55, 0x53594F55, 0x0, 0x4D55545F, 0x47524F55, 0x4E440000, 0x4D55545F, 0x53544152,
    0x53000000, 0x4D55545F, 0x43495459, 0x5F4C4947, 0x48545300, 0x0}, {lbl_1_data_2A6F0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A6F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A700__fzgx_offset_0}, {0x0}, {lbl_1_data_2A70C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A718__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A724__fzgx_offset_0}, {0x0}, {lbl_1_data_2A730__fzgx_offset_0}, {0x0}, {lbl_1_data_2A740__fzgx_offset_0}, {0x0}, {lbl_1_data_2A74C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A758__fzgx_offset_0}, {0x0}, {lbl_1_data_2A764__fzgx_offset_0}, {0x3, 0x0, 0x0, 0x0, 0x0}
}};
#ifdef __MWERKS__
static u32 fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0[62] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x8080, 0x80000000, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
#else
/* a copy would not see the stage state the other units write */
#define fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0 ((u32 *)&lbl_1_data_2A7E0)
#endif
static union { struct { void *p_0[42]; u32 w_A8[41]; void *p_14C[21]; u32 w_1A0[55]; void *p_27C[21]; u32 w_2D0[1]; } r; u32 w[181]; } fn_1_9A770__fzgx_pool_data_lbl_1_data_2A8D8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {lbl_1_data_1E968__fzgx_offset_0, lbl_1_data_1E974__fzgx_offset_0, lbl_1_data_1E980__fzgx_offset_0, lbl_1_data_1E98C__fzgx_offset_0, lbl_1_data_1E998__fzgx_offset_0, lbl_1_data_1E9A4__fzgx_offset_0, lbl_1_data_1E9B0__fzgx_offset_0, lbl_1_data_1E9BC__fzgx_offset_0,
    lbl_1_data_1E9C8__fzgx_offset_0, lbl_1_data_1E9D4__fzgx_offset_0, lbl_1_data_1E9E0__fzgx_offset_0, lbl_1_data_1E9EC__fzgx_offset_0, lbl_1_data_1E9F8__fzgx_offset_0, lbl_1_data_1EA04__fzgx_offset_0, lbl_1_data_1EA10__fzgx_offset_0, lbl_1_data_1EA1C__fzgx_offset_0,
    lbl_1_data_1EA34__fzgx_offset_0, lbl_1_data_1EA40__fzgx_offset_0, lbl_1_data_1EA4C__fzgx_offset_0, lbl_1_data_1EA58__fzgx_offset_0, lbl_1_data_1EA64__fzgx_offset_0, lbl_1_data_1ED48__fzgx_offset_0, lbl_1_data_1ED54__fzgx_offset_0, lbl_1_data_1ED60__fzgx_offset_0,
    lbl_1_data_1ED6C__fzgx_offset_0, lbl_1_data_1ED78__fzgx_offset_0, lbl_1_data_1ED84__fzgx_offset_0, lbl_1_data_1ED90__fzgx_offset_0, lbl_1_data_1ED9C__fzgx_offset_0, lbl_1_data_1EDA8__fzgx_offset_0, lbl_1_data_1EDB4__fzgx_offset_0, lbl_1_data_1EDC0__fzgx_offset_0,
    lbl_1_data_1EDCC__fzgx_offset_0, lbl_1_data_1EDD8__fzgx_offset_0, lbl_1_data_1EDE4__fzgx_offset_0, lbl_1_data_1EDF0__fzgx_offset_0, lbl_1_data_1EDFC__fzgx_offset_0, lbl_1_data_1EE08__fzgx_offset_0, lbl_1_data_1EE14__fzgx_offset_0, lbl_1_data_1EE20__fzgx_offset_0,
    lbl_1_data_1EE2C__fzgx_offset_0, lbl_1_data_1EE38__fzgx_offset_0}, {0x4E554C4C, 0x0, 0x4D555445, 0x20434954, 0x59000000, 0x504F5254,
    0x20544F57, 0x4E000000, 0x42494720, 0x424C5545, 0x0, 0x4C494748, 0x544E494E, 0x47000000,
    0x53414E44, 0x204F4345, 0x414E0000, 0x47524545, 0x4E20504C, 0x414E5400, 0x46495245, 0x20464945,
    0x4C440000, 0x43415349, 0x4E4F2050, 0x414C4143, 0x45000000, 0x4F555445, 0x52205350, 0x41434500,
    0x4145524F, 0x504F4C49, 0x53000000, 0x434F534D, 0x4F205445, 0x524D494E, 0x414C0000, 0x5048414E,
    0x544F4D20, 0x524F4144, 0x0}, {lbl_1_data_2A980__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A9A0__fzgx_offset_0,
    lbl_1_data_2A9A0__fzgx_offset_0, lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9C4__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0,
    lbl_1_data_2A9DC__fzgx_offset_0, lbl_1_data_2A9EC__fzgx_offset_0, lbl_1_data_2A9F8__fzgx_offset_0, lbl_1_data_2AA04__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2AA14__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0},
    {0x0, 0x837E8385, 0x815B8367, 0x20835683, 0x65834200, 0x837C815B, 0x83672083, 0x5E834583, /* fzgx-allow: A1 retail data bytes */
    0x93000000, 0x83728362, 0x834F2083, 0x75838B81, 0x5B000000, 0x83898343, 0x8367836A, 0x8393834F,
    0x0, 0x83548393, 0x83682083, 0x49815B83, 0x56838383, 0x93000000, 0x834F838A, 0x815B8393, /* fzgx-allow: A1 retail data bytes */
    0x20837683, 0x89839383, 0x67000000, 0x83748340, 0x83438341, 0x20837483, 0x42815B83, 0x8B836800,
    0x834A8357, 0x836D2083, 0x70838C83, 0x58000000, 0x83418345, 0x835E815B, 0x20835883, 0x79815B83,
    0x58000000, 0x83478341, 0x838D837C, 0x838A8358, 0x0, 0x83528358, 0x83822083, 0x5E815B83,
    0x7E836983, 0x8B000000, 0x83748340, 0x83938367, 0x83802083, 0x8D815B83, 0x68000000}, {lbl_1_data_2A980__fzgx_offset_0,
    lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AABC__fzgx_offset_0,
    lbl_1_data_2AABC__fzgx_offset_0, lbl_1_data_2AAD0__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAF8__fzgx_offset_0, lbl_1_data_2AB08__fzgx_offset_0, lbl_1_data_2AB1C__fzgx_offset_0, lbl_1_data_2AB2C__fzgx_offset_0,
    lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AB40__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0}, {0x0}
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[9]; void *p_24[180]; u32 w_2F4[9]; } r; u32 w[198]; } fn_1_9A770__fzgx_pool_data_lbl_1_data_2ABAC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0}, {fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0,
    fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0, fn_1_DAEFC__fzgx_offset_0,
    fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0,
    fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0,
    fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0, fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0,
    fn_1_DAA34__fzgx_offset_0, fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0, fn_1_D3C04__fzgx_offset_0,
    fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0,
    fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0,
    fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0, fn_1_D8F4C__fzgx_offset_0,
    fn_1_D8FC4__fzgx_offset_0, fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0,
    fn_1_D8F4C__fzgx_offset_0, fn_1_D8FC4__fzgx_offset_0, fn_1_DC204__fzgx_offset_0, fn_1_DC208__fzgx_offset_0, fn_1_DC264__fzgx_offset_0, fn_1_DC268__fzgx_offset_0, fn_1_DC2F8__fzgx_offset_0, fn_1_DC33C__fzgx_offset_0,
    fn_1_DC3A0__fzgx_offset_0, fn_1_DCB9C__fzgx_offset_0, fn_1_DCBF4__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0, fn_1_F5B38__fzgx_offset_0,
    fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0,
    fn_1_F5B38__fzgx_offset_0, fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0, fn_1_FA6C0__fzgx_offset_0, fn_1_FA75C__fzgx_offset_0, fn_1_FA82C__fzgx_offset_0,
    fn_1_FA830__fzgx_offset_0, fn_1_FA854__fzgx_offset_0, fn_1_FA878__fzgx_offset_0, fn_1_FA898__fzgx_offset_0, fn_1_FB770__fzgx_offset_0, fn_1_FB798__fzgx_offset_0, fn_1_FE5E0__fzgx_offset_0, fn_1_FE5E4__fzgx_offset_0,
    fn_1_FE640__fzgx_offset_0, fn_1_FE644__fzgx_offset_0, fn_1_FE780__fzgx_offset_0, fn_1_FE784__fzgx_offset_0, fn_1_FE7D4__fzgx_offset_0, fn_1_101348__fzgx_offset_0, fn_1_1013A0__fzgx_offset_0, fn_1_153988__fzgx_offset_0,
    fn_1_15398C__fzgx_offset_0, fn_1_1539D0__fzgx_offset_0, fn_1_153A28__fzgx_offset_0, fn_1_153AAC__fzgx_offset_0, fn_1_153AB0__fzgx_offset_0, fn_1_153AF4__fzgx_offset_0, fn_1_1543E8__fzgx_offset_0, fn_1_154410__fzgx_offset_0,
    fn_1_150500__fzgx_offset_0, fn_1_150518__fzgx_offset_0, fn_1_150570__fzgx_offset_0, fn_1_1505B4__fzgx_offset_0, fn_1_150574__fzgx_offset_0, fn_1_150608__fzgx_offset_0, fn_1_150650__fzgx_offset_0, fn_1_151764__fzgx_offset_0,
    fn_1_15176C__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0,
    fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0,
    fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1586A8__fzgx_offset_0, fn_1_1586AC__fzgx_offset_0, fn_1_158980__fzgx_offset_0, fn_1_158984__fzgx_offset_0, fn_1_15903C__fzgx_offset_0,
    fn_1_159040__fzgx_offset_0, fn_1_159060__fzgx_offset_0, fn_1_159064__fzgx_offset_0, fn_1_15906C__fzgx_offset_0, fn_1_15B428__fzgx_offset_0, fn_1_15B42C__fzgx_offset_0, fn_1_15B4F8__fzgx_offset_0, fn_1_15B4FC__fzgx_offset_0,
    fn_1_15B51C__fzgx_offset_0, fn_1_15B520__fzgx_offset_0, fn_1_15B540__fzgx_offset_0, fn_1_15B698__fzgx_offset_0, fn_1_15B70C__fzgx_offset_0}, {0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0}
}};
#else
/* fn_1_9A7BC reads the hook table through the copy: nine 8-byte slots per stage, the one table the other burner units use */
FZGX_OWNER(lbl_1_data_2ABAC);
#define fn_1_9A770__fzgx_pool_data_lbl_1_data_2ABAC (*(Fn9A770PoolWords *)lbl_1_data_2ABAC__fzgx_owner)
#endif
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[45]; void *p_B4[20]; u32 w_104[24]; void *p_164[20]; u32 w_1B4[2]; void *p_1BC[20];
        u32 w_20C[122]; void *p_3F4[111]; u32 w_5B0[568]; void *p_E90[666]; u32 w_18F8[29]; void *p_196C[1];
        u32 w_1970[1]; void *p_1974[2]; u32 w_197C[1]; void *p_1980[2]; u32 w_1988[1]; void *p_198C[2];
        u32 w_1994[1]; void *p_1998[2]; u32 w_19A0[1]; void *p_19A4[1]; u32 w_19A8[2]; void *p_19B0[1];
        u32 w_19B4[4]; void *p_19C4[1]; u32 w_19C8[2]; void *p_19D0[1]; u32 w_19D4[4]; void *p_19E4[1];
        u32 w_19E8[2]; void *p_19F0[1]; u32 w_19F4[4]; void *p_1A04[1]; u32 w_1A08[1];
    } r;
    u32 w[1667];
} fn_1_9A770__fzgx_pool_data_lbl_1_data_2AEC4 = {{
    {0x62675F6D, 0x75740000, 0x62675F70, 0x6F720000, 0x62675F70, 0x6F725F73, 0x0, 0x62675F62,
    0x69670000, 0x62675F62, 0x69675F73, 0x0, 0x62675F6C, 0x69670000, 0x62675F73, 0x616E0000,
    0x62675F73, 0x616E5F73, 0x0, 0x62675F66, 0x6F720000, 0x62675F66, 0x69720000, 0x62675F66,
    0x69725F73, 0x0, 0x62675F63, 0x61730000, 0x62675F6D, 0x65740000, 0x62675F74, 0x6F770000,
    0x62675F65, 0x6C650000, 0x62675F63, 0x6F6D0000, 0x62675F63, 0x6F6D5F73, 0x0, 0x62675F72,
    0x61690000, 0x62675F77, 0x696E5F67, 0x78000000, 0x0}, {lbl_1_data_2AEC4__fzgx_offset_0, lbl_1_data_2AECC__fzgx_offset_0, lbl_1_data_2AED4__fzgx_offset_0,
    lbl_1_data_2AEE0__fzgx_offset_0, lbl_1_data_2AEE8__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEFC__fzgx_offset_0, lbl_1_data_2AF04__fzgx_offset_0, lbl_1_data_2AF10__fzgx_offset_0, lbl_1_data_2AF18__fzgx_offset_0,
    lbl_1_data_2AF20__fzgx_offset_0, lbl_1_data_2AF2C__fzgx_offset_0, lbl_1_data_2AF34__fzgx_offset_0, lbl_1_data_2AF3C__fzgx_offset_0, lbl_1_data_2AF44__fzgx_offset_0, lbl_1_data_2AF4C__fzgx_offset_0, lbl_1_data_2AF54__fzgx_offset_0, lbl_1_data_2AF60__fzgx_offset_0,
    lbl_1_data_2AF68__fzgx_offset_0}, {0x0, 0x0, 0x4, 0x202C0, 0x202C0, 0x18B0, 0x18B0,
    0xFD80, 0xFD80, 0x1C60, 0x1C60, 0x226C, 0x764, 0x764, 0x174,
    0x1B1E8, 0x1704, 0x2748, 0x4, 0x4, 0x157CC, 0x128, 0x0,
    0x0}, {lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0,
    lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A35C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A484__fzgx_offset_0, lbl_1_data_2A4E8__fzgx_offset_0, lbl_1_data_2A5DC__fzgx_offset_0,
    lbl_1_data_2A528__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A664__fzgx_offset_0, lbl_1_data_2A6C0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2A31C__fzgx_offset_0,
    lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A444__fzgx_offset_0, lbl_1_data_2A444__fzgx_offset_0,
    lbl_1_data_2A384__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A49C__fzgx_offset_0, lbl_1_data_2A518__fzgx_offset_0, lbl_1_data_2A62C__fzgx_offset_0, lbl_1_data_2A580__fzgx_offset_0, lbl_1_data_2A31C__fzgx_offset_0,
    lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A674__fzgx_offset_0, lbl_1_data_2A774__fzgx_offset_0}, {0x0, 0x8010101, 0x10F0202, 0x6060A0A, 0x602040B,
    0xD0B0B0E, 0xE0F1006, 0x10080804, 0x130D080F, 0xE02060A, 0x1112090D, 0x5070301, 0xC130000,
    0x141400, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x10202, 0x3030404, 0x5050607, 0x708090A, 0xB0C0C0D, 0x1000000, 0x2D2D2D00, 0x54776973,
    0x7420526F, 0x61640000, 0x53657269, 0x616C2047, 0x61707300, 0x4D756C74, 0x69706C65, 0x78000000,
    0x4165726F, 0x20446976, 0x65000000, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x48616C66, 0x20506970,
    0x65000000, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x4D6F6269, 0x75732052, 0x696E6700,
    0x4C6F6E67, 0x20506970, 0x65000000, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x43796C69,
    0x6E646572, 0x204B6E6F, 0x74000000, 0x53706C69, 0x74204F76, 0x616C0000, 0x556E6475, 0x6C617469,
    0x6F6E0000, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x54726964, 0x656E7400, 0x4C617465,
    0x72616C20, 0x53686966, 0x74000000, 0x53757266, 0x61636520, 0x536C6964, 0x65000000, 0x4F726465,
    0x616C0000, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x446F7562, 0x6C652042, 0x72616E63,
    0x68657300, 0x53637265, 0x77204472, 0x69766500, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000,
    0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x5468756E, 0x64657220, 0x526F6164, 0x0,
    0x53706972, 0x616C0000, 0x536F6E69, 0x63204F76, 0x616C0000}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B16C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0, lbl_1_data_2B1A8__fzgx_offset_0,
    lbl_1_data_2B1B8__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0, lbl_1_data_2B230__fzgx_offset_0,
    lbl_1_data_2B240__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0, lbl_1_data_2B294__fzgx_offset_0,
    lbl_1_data_2B2A4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0}, {0x96A292E8, 0x0, 0x47455220, 0x54776973,
    0x7420526F, 0x61640000, 0x46524520, 0x54776973, 0x7420526F, 0x61640000, 0x53504120, 0x54776973,
    0x7420526F, 0x61640000, 0x49544120, 0x54776973, 0x7420526F, 0x61640000, 0x83638343, 0x83588367,
    0x838D815B, 0x83680000, 0x47455220, 0x53657269, 0x616C2047, 0x61707300, 0x46524520, 0x53657269,
    0x616C2047, 0x61707300, 0x53504120, 0x53657269, 0x616C2047, 0x61707300, 0x49544120, 0x53657269,
    0x616C2047, 0x61707300, 0x8356838A, 0x8341838B, 0x834D8383, 0x83628376, 0x0, 0x47455220,
    0x4D756C74, 0x69706C65, 0x78000000, 0x46524520, 0x4D756C74, 0x69706C65, 0x78000000, 0x53504120,
    0x4D756C74, 0x69706C65, 0x78000000, 0x49544120, 0x4D756C74, 0x69706C65, 0x78000000, 0x837D838B,
    0x83608376, 0x838C8362, 0x834E8358, 0x0, 0x47455220, 0x4165726F, 0x20446976, 0x65000000,
    0x46524520, 0x4165726F, 0x20446976, 0x65000000, 0x53504120, 0x4165726F, 0x20446976, 0x65000000,
    0x49544120, 0x4165726F, 0x20446976, 0x65000000, 0x83478341, 0x838D835F, 0x83438375, 0x0,
    0x47455220, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x46524520, 0x4C6F6F70, 0x2043726F, 0x73730000,
    0x53504120, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x49544120, 0x4C6F6F70, 0x2043726F, 0x73730000,
    0x838B815B, 0x8376834E, 0x838D8358, 0x0, 0x47455220, 0x48616C66, 0x20506970, 0x65000000,
    0x46524520, 0x48616C66, 0x20506970, 0x65000000, 0x53504120, 0x48616C66, 0x20506970, 0x65000000,
    0x49544120, 0x48616C66, 0x20506970, 0x65000000, 0x836E815B, 0x83748370, 0x83438376, 0x0,
    0x47455220, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x46524520, 0x496E7465, 0x72736563,
    0x74696F6E, 0x0, 0x53504120, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x49544120,
    0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x83438393, 0x835E815B, 0x835A834E, 0x83568387,
    0x83930000, 0x47455220, 0x4D6F6269, 0x75732052, 0x696E6700, 0x46524520, 0x4D6F6269, 0x75732052,
    0x696E6700, 0x53504120, 0x4D6F6269, 0x75732052, 0x696E6700, 0x49544120, 0x4D6F6269, 0x75732052,
    0x696E6700, 0x83818372, 0x83458358, 0x838A8393, 0x834F0000, 0x47455220, 0x4C6F6E67, 0x20506970,
    0x65000000, 0x46524520, 0x4C6F6E67, 0x20506970, 0x65000000, 0x53504120, 0x4C6F6E67, 0x20506970,
    0x65000000, 0x49544120, 0x4C6F6E67, 0x20506970, 0x65000000, 0x838D8393, 0x834F8370, 0x83438376,
    0x0, 0x47455220, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x46524520, 0x44726966,
    0x74204869, 0x67687761, 0x79000000, 0x53504120, 0x44726966, 0x74204869, 0x67687761, 0x79000000,
    0x49544120, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x8368838A, 0x83748367, 0x836E8343,
    0x83458346, 0x83430000, 0x47455220, 0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x46524520,
    0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x53504120, 0x43796C69, 0x6E646572, 0x204B6E6F,
    0x74000000, 0x49544120, 0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x8356838A, 0x8393835F,
    0x815B836D, 0x83628367, 0x0, 0x47455220, 0x53706C69, 0x74204F76, 0x616C0000, 0x46524520, /* fzgx-allow: A1 retail data bytes */
    0x53706C69, 0x74204F76, 0x616C0000, 0x53504120, 0x53706C69, 0x74204F76, 0x616C0000, 0x49544120,
    0x53706C69, 0x74206F76, 0x616C0000, 0x83588376, 0x838A8362, 0x83678349, 0x815B836F, 0x838B0000, /* fzgx-allow: A1 retail data bytes */
    0x47455220, 0x556E6475, 0x6C617469, 0x6F6E0000, 0x46524520, 0x556E6475, 0x6C617469, 0x6F6E0000,
    0x53504120, 0x556E6475, 0x6C617469, 0x6F6E0000, 0x49544120, 0x556E6475, 0x6C617469, 0x6F6E0000,
    0x83418393, 0x83668385, 0x838C815B, 0x83568387, 0x83930000, 0x47455220, 0x44726167, 0x6F6E2053,
    0x6C6F7065, 0x0, 0x46524520, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x53504120,
    0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x49544120, 0x44726167, 0x6F6E2053, 0x6C6F7065,
    0x0, 0x83688389, 0x83538393, 0x8358838D, 0x815B8376, 0x0, 0x47455220, 0x54726964, /* fzgx-allow: A1 retail data bytes */
    0x656E7400, 0x46524520, 0x54726964, 0x656E7400, 0x53504120, 0x54726964, 0x656E7400, 0x49544120,
    0x54726964, 0x656E7400, 0x83678389, 0x83438366, 0x83938367, 0x0, 0x47455220, 0x4C617465,
    0x72616C20, 0x53686966, 0x74000000, 0x46524520, 0x4C617465, 0x72616C20, 0x53686966, 0x74000000,
    0x53504120, 0x4C617465, 0x72616C20, 0x53686966, 0x74000000, 0x49544120, 0x4C617465, 0x72616C20,
    0x53686966, 0x74000000, 0x83898365, 0x8389838B, 0x83568374, 0x83670000, 0x47455220, 0x53757266,
    0x61636520, 0x536C6964, 0x65000000, 0x46524520, 0x53757266, 0x61636520, 0x536C6964, 0x65000000,
    0x53504120, 0x53757266, 0x61636520, 0x536C6964, 0x65000000, 0x49544120, 0x53757266, 0x61636520,
    0x536C6964, 0x65000000, 0x8354815B, 0x83748346, 0x83588358, 0x83898343, 0x83680000, 0x47455220,
    0x4F726465, 0x616C0000, 0x46524520, 0x4F726465, 0x616C0000, 0x53504120, 0x4F726465, 0x616C0000,
    0x49544120, 0x4F726465, 0x616C0000, 0x8349815B, 0x83668342, 0x815B838B, 0x0, 0x47455220, /* fzgx-allow: A1 retail data bytes */
    0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x46524520, 0x536C696D, 0x2D6C696E, 0x6520536C,
    0x69747300, 0x53504120, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x49544120, 0x536C696D,
    0x2D6C696E, 0x6520536C, 0x69747300, 0x8358838A, 0x83808389, 0x83438393, 0x8358838A, 0x83628367,
    0x0, 0x47455220, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300, 0x46524520, 0x446F7562,
    0x6C652042, 0x72616E63, 0x68657300, 0x53504120, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300,
    0x49544120, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300, 0x835F8375, 0x838B8375, 0x83898393,
    0x83600000, 0x47455220, 0x53637265, 0x77204472, 0x69766500, 0x46524520, 0x53637265, 0x77204472,
    0x69766500, 0x53504120, 0x53637265, 0x77204472, 0x69766500, 0x49544120, 0x53637265, 0x77204472,
    0x69766500, 0x8358834E, 0x838A8385, 0x815B8368, 0x83898343, 0x83750000, 0x47455220, 0x4D657465, /* fzgx-allow: A1 retail data bytes */
    0x6F722053, 0x74726561, 0x6D000000, 0x46524520, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000,
    0x53504120, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000, 0x49544120, 0x4D657465, 0x6F722053,
    0x74726561, 0x6D000000, 0x83818365, 0x83498358, 0x8367838A, 0x815B8380, 0x0, 0x47455220, /* fzgx-allow: A1 retail data bytes */
    0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x46524520, 0x43796C69, 0x6E646572, 0x20576176,
    0x65000000, 0x53504120, 0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x49544120, 0x43796C69,
    0x6E646572, 0x20576176, 0x65000000, 0x8356838A, 0x8393835F, 0x815B8345, 0x8346815B, 0x83750000, /* fzgx-allow: A1 retail data bytes */
    0x47455220, 0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x46524520, 0x5468756E, 0x64657220,
    0x526F6164, 0x0, 0x53504120, 0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x49544120,
    0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x83548393, 0x835F815B, 0x838D815B, 0x83680000,
    0x47455220, 0x53706972, 0x616C0000, 0x46524520, 0x53706972, 0x616C0000, 0x53504120, 0x53706972,
    0x616C0000, 0x49544120, 0x53706972, 0x616C0000, 0x83588370, 0x83438389, 0x838B0000, 0x47455220,
    0x536F6E69, 0x63204F76, 0x616C0000, 0x46524520, 0x536F6E69, 0x63204F76, 0x616C0000, 0x53504120,
    0x536F6E69, 0x63204F76, 0x616C0000, 0x49544120, 0x536F6E69, 0x63204F76, 0x616C0000, 0x835C836A,
    0x8362834E, 0x8349815B, 0x836F838B, 0x0}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0, lbl_1_data_2B47C__fzgx_offset_0, lbl_1_data_2B48C__fzgx_offset_0, lbl_1_data_2B49C__fzgx_offset_0, lbl_1_data_2B4AC__fzgx_offset_0, lbl_1_data_2B4BC__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B16C__fzgx_offset_0, lbl_1_data_2B4CC__fzgx_offset_0,
    lbl_1_data_2B4DC__fzgx_offset_0, lbl_1_data_2B4EC__fzgx_offset_0, lbl_1_data_2B4FC__fzgx_offset_0, lbl_1_data_2B50C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B520__fzgx_offset_0, lbl_1_data_2B530__fzgx_offset_0, lbl_1_data_2B540__fzgx_offset_0, lbl_1_data_2B550__fzgx_offset_0, lbl_1_data_2B560__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0, lbl_1_data_2B574__fzgx_offset_0,
    lbl_1_data_2B584__fzgx_offset_0, lbl_1_data_2B594__fzgx_offset_0, lbl_1_data_2B5A4__fzgx_offset_0, lbl_1_data_2B5B4__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B5C4__fzgx_offset_0, lbl_1_data_2B5D4__fzgx_offset_0, lbl_1_data_2B5E4__fzgx_offset_0,
    lbl_1_data_2B5F4__fzgx_offset_0, lbl_1_data_2B604__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0, lbl_1_data_2B614__fzgx_offset_0, lbl_1_data_2B624__fzgx_offset_0, lbl_1_data_2B634__fzgx_offset_0, lbl_1_data_2B644__fzgx_offset_0, lbl_1_data_2B654__fzgx_offset_0,
    lbl_1_data_2B1A8__fzgx_offset_0, lbl_1_data_2B664__fzgx_offset_0, lbl_1_data_2B678__fzgx_offset_0, lbl_1_data_2B68C__fzgx_offset_0, lbl_1_data_2B6A0__fzgx_offset_0, lbl_1_data_2B6B4__fzgx_offset_0, lbl_1_data_2B1B8__fzgx_offset_0, lbl_1_data_2B6C8__fzgx_offset_0,
    lbl_1_data_2B6D8__fzgx_offset_0, lbl_1_data_2B6E8__fzgx_offset_0, lbl_1_data_2B6F8__fzgx_offset_0, lbl_1_data_2B708__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B718__fzgx_offset_0, lbl_1_data_2B728__fzgx_offset_0, lbl_1_data_2B738__fzgx_offset_0, lbl_1_data_2B748__fzgx_offset_0, lbl_1_data_2B758__fzgx_offset_0,
    lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B768__fzgx_offset_0, lbl_1_data_2B77C__fzgx_offset_0, lbl_1_data_2B790__fzgx_offset_0, lbl_1_data_2B7A4__fzgx_offset_0, lbl_1_data_2B7B8__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0, lbl_1_data_2B7CC__fzgx_offset_0,
    lbl_1_data_2B7E0__fzgx_offset_0, lbl_1_data_2B7F4__fzgx_offset_0, lbl_1_data_2B808__fzgx_offset_0, lbl_1_data_2B81C__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B830__fzgx_offset_0, lbl_1_data_2B840__fzgx_offset_0, lbl_1_data_2B850__fzgx_offset_0,
    lbl_1_data_2B860__fzgx_offset_0, lbl_1_data_2B870__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0, lbl_1_data_2B884__fzgx_offset_0, lbl_1_data_2B894__fzgx_offset_0, lbl_1_data_2B8A4__fzgx_offset_0, lbl_1_data_2B8B4__fzgx_offset_0, lbl_1_data_2B8C4__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B8D8__fzgx_offset_0, lbl_1_data_2B8EC__fzgx_offset_0, lbl_1_data_2B900__fzgx_offset_0, lbl_1_data_2B914__fzgx_offset_0, lbl_1_data_2B928__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B93C__fzgx_offset_0, lbl_1_data_2B948__fzgx_offset_0, lbl_1_data_2B954__fzgx_offset_0,
    lbl_1_data_2B960__fzgx_offset_0, lbl_1_data_2B96C__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0, lbl_1_data_2B97C__fzgx_offset_0, lbl_1_data_2B990__fzgx_offset_0, lbl_1_data_2B9A4__fzgx_offset_0, lbl_1_data_2B9B8__fzgx_offset_0, lbl_1_data_2B9CC__fzgx_offset_0,
    lbl_1_data_2B230__fzgx_offset_0, lbl_1_data_2B9DC__fzgx_offset_0, lbl_1_data_2B9F0__fzgx_offset_0, lbl_1_data_2BA04__fzgx_offset_0, lbl_1_data_2BA18__fzgx_offset_0, lbl_1_data_2BA2C__fzgx_offset_0, lbl_1_data_2B240__fzgx_offset_0, lbl_1_data_2BA40__fzgx_offset_0,
    lbl_1_data_2BA4C__fzgx_offset_0, lbl_1_data_2BA58__fzgx_offset_0, lbl_1_data_2BA64__fzgx_offset_0, lbl_1_data_2BA70__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2BA80__fzgx_offset_0, lbl_1_data_2BA94__fzgx_offset_0, lbl_1_data_2BAA8__fzgx_offset_0,
    lbl_1_data_2BABC__fzgx_offset_0, lbl_1_data_2BAD0__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2BAE8__fzgx_offset_0, lbl_1_data_2BAFC__fzgx_offset_0, lbl_1_data_2BB10__fzgx_offset_0, lbl_1_data_2BB24__fzgx_offset_0, lbl_1_data_2BB38__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0, lbl_1_data_2BB48__fzgx_offset_0,
    lbl_1_data_2BB58__fzgx_offset_0, lbl_1_data_2BB68__fzgx_offset_0, lbl_1_data_2BB78__fzgx_offset_0, lbl_1_data_2BB88__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2BB9C__fzgx_offset_0, lbl_1_data_2BBB0__fzgx_offset_0, lbl_1_data_2BBC4__fzgx_offset_0,
    lbl_1_data_2BBD8__fzgx_offset_0, lbl_1_data_2BBEC__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0, lbl_1_data_2BC00__fzgx_offset_0, lbl_1_data_2BC14__fzgx_offset_0, lbl_1_data_2BC28__fzgx_offset_0, lbl_1_data_2BC3C__fzgx_offset_0, lbl_1_data_2BC50__fzgx_offset_0,
    lbl_1_data_2B294__fzgx_offset_0, lbl_1_data_2BC64__fzgx_offset_0, lbl_1_data_2BC78__fzgx_offset_0, lbl_1_data_2BC8C__fzgx_offset_0, lbl_1_data_2BCA0__fzgx_offset_0, lbl_1_data_2BCB4__fzgx_offset_0, lbl_1_data_2B2A4__fzgx_offset_0, lbl_1_data_2BCC4__fzgx_offset_0,
    lbl_1_data_2BCD0__fzgx_offset_0, lbl_1_data_2BCDC__fzgx_offset_0, lbl_1_data_2BCE8__fzgx_offset_0, lbl_1_data_2BCF4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0, lbl_1_data_2BD20__fzgx_offset_0,
    lbl_1_data_2BD30__fzgx_offset_0, lbl_1_data_2BD40__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0, lbl_1_data_2BD20__fzgx_offset_0, lbl_1_data_2BD30__fzgx_offset_0, lbl_1_data_2BD40__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0}, {0x1020304, 0x10203,
    0x4050607, 0x8090A0B, 0xC0D0E0F, 0x10111213, 0x14151617, 0x18191A1B, 0x1C1D1E1F, 0x20212223,
    0x10200, 0x10203, 0x4050600, 0x10203, 0x4050607, 0x42494746, 0x49534830, 0x31000000,
    0x574F524D, 0x0, 0x4B494E47, 0x5F434F42, 0x52410000, 0x53414E44, 0x5F464953, 0x48000000,
    0x53414E44, 0x5F424952, 0x44000000}, {lbl_1_data_2C7F8__fzgx_offset_0}, {0x3}, {lbl_1_data_2C7BC__fzgx_offset_0, lbl_1_data_2C804__fzgx_offset_0}, {0x9},
    {lbl_1_data_2C7C0__fzgx_offset_0, lbl_1_data_2C80C__fzgx_offset_0}, {0x0}, {lbl_1_data_2C7E4__fzgx_offset_0, lbl_1_data_2C818__fzgx_offset_0}, {0x1}, {lbl_1_data_2C7E8__fzgx_offset_0, lbl_1_data_2C824__fzgx_offset_0},
    {0x1}, {lbl_1_data_2C7F0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x44610000, 0x102,
    0x1}, {lbl_1_data_2C870__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43C80000, 0x102,
    0x1}, {lbl_1_data_2C890__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43480000, 0x102,
    0x1}, {lbl_1_data_2C8B0__fzgx_offset_0}, {0x0}
}};
#ifdef __MWERKS__
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[1]; void *p_4[1]; u32 w_8[3]; void *p_14[1]; u32 w_18[4]; void *p_28[1];
        u32 w_2C[153];
    } r;
    u32 w[164];
} fn_1_9A770__fzgx_pool_data_lbl_1_data_2C8D0 = {{
    {0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x447A0000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x43FA0000,
    0x3, 0x2}, {lbl_1_data_2C8D0__fzgx_offset_0}, {0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43960000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x42C80000, 0x43480000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x1, 0x43960000, 0x44160000, 0x1, 0x1, 0x43FA0000, 0x447A0000,
    0x1, 0x1, 0x43480000, 0x43C80000, 0x1, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43FA0000, 0x442F0000,
    0x1, 0x1, 0x43C80000, 0x44480000, 0x0, 0x1, 0x44BB8000, 0x451C4000,
    0x0, 0x1, 0x447A0000, 0x44BB8000, 0x0, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x42C80000, 0x43480000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x1, 0x43FA0000, 0x447A0000, 0x0, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x1, 0x43FA0000, 0x447A0000, 0x1, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x1, 0x42C80000, 0x43480000, 0x1, 0x1, 0x42C80000, 0x43960000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43FA0000,
    0x1, 0x1, 0x43FA0000, 0x447A0000, 0x0, 0x1, 0x451C4000, 0x453B8000,
    0x1, 0x1, 0x43960000, 0x44160000, 0x1, 0x1, 0x43480000, 0x43960000,
    0x0, 0x1, 0x447A0000, 0x44FA0000}
}};
#else
/* fn_1_9A7BC writes this object through the copy; it is the one fn_1_9A5CC and the others use */
FZGX_OWNER(lbl_1_data_2C8D0);
#define fn_1_9A770__fzgx_pool_data_lbl_1_data_2C8D0 (*(Fn9A770PoolWords *)lbl_1_data_2C8D0__fzgx_owner)
#endif
#pragma section code_type ".fzgxpool"
static void fn_1_9A7BC_fzgx_data_layout_lbl_1_data_2A0C0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A0C0.w;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A8D8.w;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2ABAC.w;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2AEC4.w;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2C8D0.w;
}
#pragma section code_type ".text"

void fn_1_9A7BC(void) {
    Fn9A7BCB *b;
    Fn9A7BCA *a = (Fn9A7BCA *)((uptr)((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0));
    Fn9A7BCC *c;
    f32 y, x;
    s32 v;
    if (Fn9A7BC_flag(a) != 0) {
        v = 4;
    } else {
        v = ((s32)fn_1_58C4());
    }
    b = (Fn9A7BCB *)((uptr)((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2C8D0.w));
    {
        Fn9A7BCA *src = (Fn9A7BCA *)((uptr)((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0));
        x = src->unk_98;
        y = src->unk_94;
        src->unk_88 = v;
        b->unk_c = x;
        b->unk_1c = y;
    }
    fn_1_103058();
    if (((Fn9A7BCA *)(((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0)))->idx > 0 && (fn_1_9D260(), fn_1_9D230() == 0)) {
        c = (Fn9A7BCC *)(((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2ABAC.w));
        c += ((Fn9A7BCA *)(((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0)))->idx;
        c->fn();
    } else {
        fn_1_9AD88();
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_9A7BC */

/* fzgx:begin fn_1_9A864 */
/* begin game/main_rel/burner_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_BURNER_TYPES_H
#define GAME_MAIN_REL_BURNER_TYPES_H

// Types (and the externs that name them) of burner.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).



typedef struct fn_1_984F0_BurnerNode fn_1_984F0_BurnerNode;

struct fn_1_984F0_BurnerNode {
    u8 pad_0[0x4];
    fn_1_984F0_BurnerNode *next;
    u32 index;
    u8 pad_C[0x3C];
    u32 key;
};



typedef struct {
    u8 pad0[0x4c];
    fn_1_98E18_Vec dir;
    fn_1_98E18_Vec pos;
    u8 pad64[0x10];
    f32 radius;
} fn_1_98E18_Burner;

typedef struct {
    u8 pad0[0x4];
    void (*callback)(void);
    fn_1_98E18_Burner *entry;
} fn_1_98E18_Event;









#endif  // GAME_MAIN_REL_BURNER_TYPES_H

/* end game/main_rel/burner_types.h */

extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);

/* game/main_rel/burner_types.h: inlined above */



#if FZGX_RETAIL_LAYOUT
#define BURNS_PAD0 0x36
#define BURNS_PAD1 0x38
#else
#define BURNS_PAD0 (__builtin_offsetof(Obj_1_data_2A7E0, unk_38) - 2)
#define BURNS_PAD1 (__builtin_offsetof(Obj_1_data_2A7E0, unk_78) - __builtin_offsetof(Obj_1_data_2A7E0, unk_3C) - sizeof(void *))
#endif
typedef struct {
    s16 idx;
    u8 pad0[BURNS_PAD0];
    uptr f38;
    void *f3c;
    u8 pad1[BURNS_PAD1];
    void *f78;
} BurnS;

typedef struct {
    u8 pad[4 * sizeof(void *)];
    void (*fn)(void);
    u8 pad2[4 * sizeof(void *)];
} Ent;

static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[20]; void *p_50[1]; u32 w_54[1]; void *p_58[1]; u32 w_5C[1]; void *p_60[1];
        u32 w_64[1]; void *p_68[1]; u32 w_6C[1]; void *p_70[1]; u32 w_74[31]; void *p_F0[1];
        u32 w_F4[1]; void *p_F8[1]; u32 w_FC[1]; void *p_100[1]; u32 w_104[1]; void *p_108[1];
        u32 w_10C[1]; void *p_110[1]; u32 w_114[1]; void *p_118[1]; u32 w_11C[1]; void *p_120[1];
        u32 w_124[1]; void *p_128[1]; u32 w_12C[1]; void *p_130[1]; u32 w_134[4]; void *p_144[1];
        u32 w_148[42]; void *p_1F0[1]; u32 w_1F4[1]; void *p_1F8[1]; u32 w_1FC[1]; void *p_200[1];
        u32 w_204[1]; void *p_208[1]; u32 w_20C[1]; void *p_210[1]; u32 w_214[1]; void *p_218[1];
        u32 w_21C[1]; void *p_220[1]; u32 w_224[1]; void *p_228[1]; u32 w_22C[1]; void *p_230[1];
        u32 w_234[1]; void *p_238[1]; u32 w_23C[1]; void *p_240[1]; u32 w_244[7]; void *p_260[1];
        u32 w_264[15]; void *p_2A0[1]; u32 w_2A4[1]; void *p_2A8[1]; u32 w_2AC[1]; void *p_2B0[1];
        u32 w_2B4[5]; void *p_2C8[1]; u32 w_2CC[1]; void *p_2D0[1]; u32 w_2D4[1]; void *p_2D8[1];
        u32 w_2DC[1]; void *p_2E0[1]; u32 w_2E4[1]; void *p_2E8[1]; u32 w_2EC[3]; void *p_2F8[1];
        u32 w_2FC[5]; void *p_310[1]; u32 w_314[19]; void *p_360[1]; u32 w_364[1]; void *p_368[1];
        u32 w_36C[1]; void *p_370[1]; u32 w_374[1]; void *p_378[1]; u32 w_37C[3]; void *p_388[1];
        u32 w_38C[1]; void *p_390[1]; u32 w_394[1]; void *p_398[1]; u32 w_39C[1]; void *p_3A0[1];
        u32 w_3A4[9]; void *p_3C8[1]; u32 w_3CC[5]; void *p_3E0[1]; u32 w_3E4[1]; void *p_3E8[1];
        u32 w_3EC[16]; void *p_42C[1]; u32 w_430[1]; void *p_434[1]; u32 w_438[1]; void *p_43C[1];
        u32 w_440[7]; void *p_45C[1]; u32 w_460[25]; void *p_4C4[1]; u32 w_4C8[1]; void *p_4CC[1];
        u32 w_4D0[1]; void *p_4D4[1]; u32 w_4D8[1]; void *p_4DC[1]; u32 w_4E0[1]; void *p_4E4[1];
        u32 w_4E8[1]; void *p_4EC[1]; u32 w_4F0[1]; void *p_4F4[1]; u32 w_4F8[1]; void *p_4FC[1];
        u32 w_500[1]; void *p_504[1]; u32 w_508[6]; void *p_520[1]; u32 w_524[19]; void *p_570[1];
        u32 w_574[1]; void *p_578[1]; u32 w_57C[1]; void *p_580[1]; u32 w_584[1]; void *p_588[1];
        u32 w_58C[1]; void *p_590[1]; u32 w_594[1]; void *p_598[1]; u32 w_59C[7]; void *p_5B8[1];
        u32 w_5BC[18]; void *p_604[1]; u32 w_608[1]; void *p_60C[1]; u32 w_610[1]; void *p_614[1];
        u32 w_618[1]; void *p_61C[1]; u32 w_620[1]; void *p_624[1]; u32 w_628[36]; void *p_6B8[1];
        u32 w_6BC[1]; void *p_6C0[1]; u32 w_6C4[1]; void *p_6C8[1]; u32 w_6CC[1]; void *p_6D0[1];
        u32 w_6D4[1]; void *p_6D8[1]; u32 w_6DC[1]; void *p_6E0[1]; u32 w_6E4[1]; void *p_6E8[1];
        u32 w_6EC[1]; void *p_6F0[1]; u32 w_6F4[1]; void *p_6F8[1]; u32 w_6FC[1]; void *p_700[1];
        u32 w_704[1]; void *p_708[1]; u32 w_70C[5];
    } r;
    u32 w[456];
} fn_1_9A864_fzgx_pool_data_lbl_1_data_2A0C0 = {{
    {0x4F43455F, 0x4C494748, 0x544D4150, 0x5F410000, 0x4F43455F, 0x57415645, 0x5F504154, 0x5F420000,
    0x4F43455F, 0x4E414D49, 0x5F000000, 0x4F434E5F, 0x504F4F4C, 0x0, 0x42494742, 0x4C55455F,
    0x52454E5A, 0x5F465245, 0x41303100, 0x1}, {lbl_1_data_2A0C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A0D0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A0E0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0F8__fzgx_offset_0}, {0x3, 0x0, 0x5F6C746D,
    0x70000000, 0x5F6C746D, 0x70320000, 0x4F43455F, 0x43415343, 0x4144455F, 0x0, 0x4F43455F,
    0x4332375F, 0x43415343, 0x41444500, 0x43554245, 0x5F474154, 0x455F415F, 0x4C4F4400, 0x43554245,
    0x5F425F41, 0x5F4C4F44, 0x0, 0x43554245, 0x5F445F41, 0x5F4C4F44, 0x0, 0x42494742,
    0x4C55455F, 0x53554E30, 0x31000000, 0x2}, {lbl_1_data_2A13C__fzgx_offset_0}, {0x2}, {lbl_1_data_2A144__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A14C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A15C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A16C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A17C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A18C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A19C__fzgx_offset_0}, {0x3, 0x0, 0x5F5F5F00,
    0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3, 0x0, 0x5041544C, 0x414D505F, 0x41000000, 0x5041544C,
    0x414D505F, 0x42000000, 0x5041544C, 0x414D505F, 0x43000000, 0x5041544C, 0x414D505F, 0x44000000,
    0x424E535F, 0x534B595F, 0x4B554D4F, 0x5F000000, 0x4C49475F, 0x47524F55, 0x4E445F41, 0x0,
    0x4330385F, 0x5241494E, 0x524F4144, 0x0, 0x4330395F, 0x5241494E, 0x524F4144, 0x0,
    0x4332335F, 0x5241494E, 0x524F4144, 0x0, 0x4333345F, 0x5241494E, 0x524F4144, 0x0,
    0x52455041, 0x4952504F, 0x494E5400, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x0}, {lbl_1_data_2A240__fzgx_offset_0}, {0x0}, {lbl_1_data_2A250__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A260__fzgx_offset_0}, {0x0}, {lbl_1_data_2A270__fzgx_offset_0}, {0x0}, {lbl_1_data_2A280__fzgx_offset_0}, {0x0}, {lbl_1_data_2A290__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A2A0__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x464C4147, 0x0, 0x0},
    {lbl_1_data_2A314__fzgx_offset_0}, {0x3, 0x0, 0x464F525F, 0x4546465F, 0x48413031, 0x0, 0x464F525F,
    0x52454E5A, 0x5F465245, 0x41000000, 0x464F525F, 0x4546465F, 0x47524E4C, 0x49470000, 0x1},
    {lbl_1_data_2A32C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A33C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A34C__fzgx_offset_0}, {0x3, 0x0, 0x464F525F,
    0x53554E00, 0x0}, {lbl_1_data_2A37C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3,
    0x0, 0x535F5348, 0x49500000, 0x0}, {lbl_1_data_2A3C4__fzgx_offset_0}, {0x3, 0x0, 0x53414E5F,
    0x57415645, 0x5F504154, 0x5F4D0000, 0x53414E5F, 0x57415645, 0x5F504154, 0x5F530000, 0x474F524F,
    0x46524147, 0x5F767478, 0x0, 0x474F524F, 0x46524147, 0x325F7674, 0x78000000, 0x1},
    {lbl_1_data_2A3DC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3EC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3FC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A40C__fzgx_offset_0}, {0x3,
    0x0, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x3, 0x0, 0x44494345,
    0x0, 0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x434F494E, 0x0, 0x0},
    {lbl_1_data_2A494__fzgx_offset_0}, {0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x4D45545F, 0x434F4D45, 0x54303200,
    0x4546465F, 0x524F434B, 0x46495245, 0x5F415F52, 0x32533100, 0x4546465F, 0x524F434B, 0x46495245,
    0x5F425F52, 0x32533100, 0x1}, {lbl_1_data_2A4B4__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4D4__fzgx_offset_0},
    {0x3, 0x0, 0x4D45545F, 0x42494753, 0x54415230, 0x31000000, 0x0}, {lbl_1_data_2A508__fzgx_offset_0},
    {0x3, 0x0, 0x3, 0x0, 0x454C565F, 0x544F5000, 0x454C565F, 0x434F4C4F,
    0x4E590000, 0x454C565F, 0x544F5745, 0x52424153, 0x4530315F, 0x415F4C4F, 0x44000000, 0x454C565F,
    0x43415247, 0x4F30315F, 0x415F4C4F, 0x44000000, 0x454C565F, 0x424F5830, 0x315F415F, 0x4C4F4400,
    0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A530__fzgx_offset_0}, {0x0}, {lbl_1_data_2A538__fzgx_offset_0}, {0x0}, {lbl_1_data_2A544__fzgx_offset_0}, {0x0}, {lbl_1_data_2A55C__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A570__fzgx_offset_0}, {0x3, 0x0, 0x57494E44, 0x4F573031, 0x0, 0x0},
    {lbl_1_data_2A5D0__fzgx_offset_0}, {0x3, 0x0, 0x53454152, 0x43483031, 0x0, 0x53454152, 0x43485F41,
    0x524D3031, 0x0, 0x53454152, 0x43485F41, 0x524D3032, 0x0, 0x5343414D, 0x504F494E,
    0x54303100, 0x464C4153, 0x48303100, 0x0}, {lbl_1_data_2A5D0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A5EC__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A5F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A608__fzgx_offset_0}, {0x0}, {lbl_1_data_2A618__fzgx_offset_0}, {0x0}, {lbl_1_data_2A624__fzgx_offset_0}, {0x3,
    0x0, 0x3, 0x0, 0x43554245, 0x0, 0x0}, {lbl_1_data_2A66C__fzgx_offset_0}, {0x3,
    0x0, 0x4654565F, 0x4C4F474F, 0x0, 0x4654565F, 0x52494E47, 0x0, 0x4654565F,
    0x52494E47, 0x5F460000, 0x4654565F, 0x45415254, 0x48000000, 0x4654565F, 0x52494E47, 0x5F540000,
    0x0}, {lbl_1_data_2A684__fzgx_offset_0}, {0x1}, {lbl_1_data_2A690__fzgx_offset_0}, {0x1}, {lbl_1_data_2A69C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A6A8__fzgx_offset_0},
    {0x1}, {lbl_1_data_2A6B4__fzgx_offset_0}, {0x3, 0x0, 0x43415244, 0x49535000, 0x47414C44, 0x49535000,
    0x57494E4E, 0x45523031, 0x0, 0x57494E4E, 0x45523032, 0x0, 0x57494E4E, 0x45523033,
    0x0, 0x57494E4E, 0x45523034, 0x0, 0x48594F55, 0x53594F55, 0x53504F54, 0x0,
    0x48594F55, 0x53594F55, 0x0, 0x4D55545F, 0x47524F55, 0x4E440000, 0x4D55545F, 0x53544152,
    0x53000000, 0x4D55545F, 0x43495459, 0x5F4C4947, 0x48545300, 0x0}, {lbl_1_data_2A6F0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A6F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A700__fzgx_offset_0}, {0x0}, {lbl_1_data_2A70C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A718__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A724__fzgx_offset_0}, {0x0}, {lbl_1_data_2A730__fzgx_offset_0}, {0x0}, {lbl_1_data_2A740__fzgx_offset_0}, {0x0}, {lbl_1_data_2A74C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A758__fzgx_offset_0}, {0x0}, {lbl_1_data_2A764__fzgx_offset_0}, {0x3, 0x0, 0x0, 0x0, 0x0}
}};
#ifdef __MWERKS__
static u32 fn_1_9A864_fzgx_pool_data_lbl_1_data_2A7E0[62] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x8080, 0x80000000, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
#else
/* a copy would not see the stage state the other units write */
#define fn_1_9A864_fzgx_pool_data_lbl_1_data_2A7E0 ((u32 *)&lbl_1_data_2A7E0)
#endif
static union { struct { void *p_0[42]; u32 w_A8[41]; void *p_14C[21]; u32 w_1A0[55]; void *p_27C[21]; u32 w_2D0[1]; } r; u32 w[181]; } fn_1_9A864_fzgx_pool_data_lbl_1_data_2A8D8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {lbl_1_data_1E968__fzgx_offset_0, lbl_1_data_1E974__fzgx_offset_0, lbl_1_data_1E980__fzgx_offset_0, lbl_1_data_1E98C__fzgx_offset_0, lbl_1_data_1E998__fzgx_offset_0, lbl_1_data_1E9A4__fzgx_offset_0, lbl_1_data_1E9B0__fzgx_offset_0, lbl_1_data_1E9BC__fzgx_offset_0,
    lbl_1_data_1E9C8__fzgx_offset_0, lbl_1_data_1E9D4__fzgx_offset_0, lbl_1_data_1E9E0__fzgx_offset_0, lbl_1_data_1E9EC__fzgx_offset_0, lbl_1_data_1E9F8__fzgx_offset_0, lbl_1_data_1EA04__fzgx_offset_0, lbl_1_data_1EA10__fzgx_offset_0, lbl_1_data_1EA1C__fzgx_offset_0,
    lbl_1_data_1EA34__fzgx_offset_0, lbl_1_data_1EA40__fzgx_offset_0, lbl_1_data_1EA4C__fzgx_offset_0, lbl_1_data_1EA58__fzgx_offset_0, lbl_1_data_1EA64__fzgx_offset_0, lbl_1_data_1ED48__fzgx_offset_0, lbl_1_data_1ED54__fzgx_offset_0, lbl_1_data_1ED60__fzgx_offset_0,
    lbl_1_data_1ED6C__fzgx_offset_0, lbl_1_data_1ED78__fzgx_offset_0, lbl_1_data_1ED84__fzgx_offset_0, lbl_1_data_1ED90__fzgx_offset_0, lbl_1_data_1ED9C__fzgx_offset_0, lbl_1_data_1EDA8__fzgx_offset_0, lbl_1_data_1EDB4__fzgx_offset_0, lbl_1_data_1EDC0__fzgx_offset_0,
    lbl_1_data_1EDCC__fzgx_offset_0, lbl_1_data_1EDD8__fzgx_offset_0, lbl_1_data_1EDE4__fzgx_offset_0, lbl_1_data_1EDF0__fzgx_offset_0, lbl_1_data_1EDFC__fzgx_offset_0, lbl_1_data_1EE08__fzgx_offset_0, lbl_1_data_1EE14__fzgx_offset_0, lbl_1_data_1EE20__fzgx_offset_0,
    lbl_1_data_1EE2C__fzgx_offset_0, lbl_1_data_1EE38__fzgx_offset_0}, {0x4E554C4C, 0x0, 0x4D555445, 0x20434954, 0x59000000, 0x504F5254,
    0x20544F57, 0x4E000000, 0x42494720, 0x424C5545, 0x0, 0x4C494748, 0x544E494E, 0x47000000,
    0x53414E44, 0x204F4345, 0x414E0000, 0x47524545, 0x4E20504C, 0x414E5400, 0x46495245, 0x20464945,
    0x4C440000, 0x43415349, 0x4E4F2050, 0x414C4143, 0x45000000, 0x4F555445, 0x52205350, 0x41434500,
    0x4145524F, 0x504F4C49, 0x53000000, 0x434F534D, 0x4F205445, 0x524D494E, 0x414C0000, 0x5048414E,
    0x544F4D20, 0x524F4144, 0x0}, {lbl_1_data_2A980__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A9A0__fzgx_offset_0,
    lbl_1_data_2A9A0__fzgx_offset_0, lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9C4__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0,
    lbl_1_data_2A9DC__fzgx_offset_0, lbl_1_data_2A9EC__fzgx_offset_0, lbl_1_data_2A9F8__fzgx_offset_0, lbl_1_data_2AA04__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2AA14__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0},
    {0x0, 0x837E8385, 0x815B8367, 0x20835683, 0x65834200, 0x837C815B, 0x83672083, 0x5E834583, /* fzgx-allow: A1 retail data bytes */
    0x93000000, 0x83728362, 0x834F2083, 0x75838B81, 0x5B000000, 0x83898343, 0x8367836A, 0x8393834F,
    0x0, 0x83548393, 0x83682083, 0x49815B83, 0x56838383, 0x93000000, 0x834F838A, 0x815B8393, /* fzgx-allow: A1 retail data bytes */
    0x20837683, 0x89839383, 0x67000000, 0x83748340, 0x83438341, 0x20837483, 0x42815B83, 0x8B836800,
    0x834A8357, 0x836D2083, 0x70838C83, 0x58000000, 0x83418345, 0x835E815B, 0x20835883, 0x79815B83,
    0x58000000, 0x83478341, 0x838D837C, 0x838A8358, 0x0, 0x83528358, 0x83822083, 0x5E815B83,
    0x7E836983, 0x8B000000, 0x83748340, 0x83938367, 0x83802083, 0x8D815B83, 0x68000000}, {lbl_1_data_2A980__fzgx_offset_0,
    lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AABC__fzgx_offset_0,
    lbl_1_data_2AABC__fzgx_offset_0, lbl_1_data_2AAD0__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAF8__fzgx_offset_0, lbl_1_data_2AB08__fzgx_offset_0, lbl_1_data_2AB1C__fzgx_offset_0, lbl_1_data_2AB2C__fzgx_offset_0,
    lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AB40__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0}, {0x0}
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[9]; void *p_24[180]; u32 w_2F4[9]; } r; u32 w[198]; } fn_1_9A864_fzgx_pool_data_lbl_1_data_2ABAC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0}, {fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0,
    fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0, fn_1_DAEFC__fzgx_offset_0,
    fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0,
    fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0,
    fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0, fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0,
    fn_1_DAA34__fzgx_offset_0, fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0, fn_1_D3C04__fzgx_offset_0,
    fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0,
    fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0,
    fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0, fn_1_D8F4C__fzgx_offset_0,
    fn_1_D8FC4__fzgx_offset_0, fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0,
    fn_1_D8F4C__fzgx_offset_0, fn_1_D8FC4__fzgx_offset_0, fn_1_DC204__fzgx_offset_0, fn_1_DC208__fzgx_offset_0, fn_1_DC264__fzgx_offset_0, fn_1_DC268__fzgx_offset_0, fn_1_DC2F8__fzgx_offset_0, fn_1_DC33C__fzgx_offset_0,
    fn_1_DC3A0__fzgx_offset_0, fn_1_DCB9C__fzgx_offset_0, fn_1_DCBF4__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0, fn_1_F5B38__fzgx_offset_0,
    fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0,
    fn_1_F5B38__fzgx_offset_0, fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0, fn_1_FA6C0__fzgx_offset_0, fn_1_FA75C__fzgx_offset_0, fn_1_FA82C__fzgx_offset_0,
    fn_1_FA830__fzgx_offset_0, fn_1_FA854__fzgx_offset_0, fn_1_FA878__fzgx_offset_0, fn_1_FA898__fzgx_offset_0, fn_1_FB770__fzgx_offset_0, fn_1_FB798__fzgx_offset_0, fn_1_FE5E0__fzgx_offset_0, fn_1_FE5E4__fzgx_offset_0,
    fn_1_FE640__fzgx_offset_0, fn_1_FE644__fzgx_offset_0, fn_1_FE780__fzgx_offset_0, fn_1_FE784__fzgx_offset_0, fn_1_FE7D4__fzgx_offset_0, fn_1_101348__fzgx_offset_0, fn_1_1013A0__fzgx_offset_0, fn_1_153988__fzgx_offset_0,
    fn_1_15398C__fzgx_offset_0, fn_1_1539D0__fzgx_offset_0, fn_1_153A28__fzgx_offset_0, fn_1_153AAC__fzgx_offset_0, fn_1_153AB0__fzgx_offset_0, fn_1_153AF4__fzgx_offset_0, fn_1_1543E8__fzgx_offset_0, fn_1_154410__fzgx_offset_0,
    fn_1_150500__fzgx_offset_0, fn_1_150518__fzgx_offset_0, fn_1_150570__fzgx_offset_0, fn_1_1505B4__fzgx_offset_0, fn_1_150574__fzgx_offset_0, fn_1_150608__fzgx_offset_0, fn_1_150650__fzgx_offset_0, fn_1_151764__fzgx_offset_0,
    fn_1_15176C__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0,
    fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0,
    fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1586A8__fzgx_offset_0, fn_1_1586AC__fzgx_offset_0, fn_1_158980__fzgx_offset_0, fn_1_158984__fzgx_offset_0, fn_1_15903C__fzgx_offset_0,
    fn_1_159040__fzgx_offset_0, fn_1_159060__fzgx_offset_0, fn_1_159064__fzgx_offset_0, fn_1_15906C__fzgx_offset_0, fn_1_15B428__fzgx_offset_0, fn_1_15B42C__fzgx_offset_0, fn_1_15B4F8__fzgx_offset_0, fn_1_15B4FC__fzgx_offset_0,
    fn_1_15B51C__fzgx_offset_0, fn_1_15B520__fzgx_offset_0, fn_1_15B540__fzgx_offset_0, fn_1_15B698__fzgx_offset_0, fn_1_15B70C__fzgx_offset_0}, {0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0}
}};
#else
/* fn_1_9A864 reads the hook table through the copy: see fn_1_9A770's */
FZGX_OWNER(lbl_1_data_2ABAC);
#define fn_1_9A864_fzgx_pool_data_lbl_1_data_2ABAC (*(union { u32 w[1]; } *)lbl_1_data_2ABAC__fzgx_owner) /* Fn9A770PoolWords, not in scope in a unit of this block alone */
#endif
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[45]; void *p_B4[20]; u32 w_104[24]; void *p_164[20]; u32 w_1B4[2]; void *p_1BC[20];
        u32 w_20C[122]; void *p_3F4[111]; u32 w_5B0[568]; void *p_E90[666]; u32 w_18F8[29]; void *p_196C[1];
        u32 w_1970[1]; void *p_1974[2]; u32 w_197C[1]; void *p_1980[2]; u32 w_1988[1]; void *p_198C[2];
        u32 w_1994[1]; void *p_1998[2]; u32 w_19A0[1]; void *p_19A4[1]; u32 w_19A8[2]; void *p_19B0[1];
        u32 w_19B4[4]; void *p_19C4[1]; u32 w_19C8[2]; void *p_19D0[1]; u32 w_19D4[4]; void *p_19E4[1];
        u32 w_19E8[2]; void *p_19F0[1]; u32 w_19F4[4]; void *p_1A04[1]; u32 w_1A08[2]; void *p_1A10[1];
        u32 w_1A14[3]; void *p_1A20[1]; u32 w_1A24[4]; void *p_1A34[1]; u32 w_1A38[153];
    } r;
    u32 w[1831];
} fn_1_9A864_fzgx_pool_data_lbl_1_data_2AEC4 = {{
    {0x62675F6D, 0x75740000, 0x62675F70, 0x6F720000, 0x62675F70, 0x6F725F73, 0x0, 0x62675F62,
    0x69670000, 0x62675F62, 0x69675F73, 0x0, 0x62675F6C, 0x69670000, 0x62675F73, 0x616E0000,
    0x62675F73, 0x616E5F73, 0x0, 0x62675F66, 0x6F720000, 0x62675F66, 0x69720000, 0x62675F66,
    0x69725F73, 0x0, 0x62675F63, 0x61730000, 0x62675F6D, 0x65740000, 0x62675F74, 0x6F770000,
    0x62675F65, 0x6C650000, 0x62675F63, 0x6F6D0000, 0x62675F63, 0x6F6D5F73, 0x0, 0x62675F72,
    0x61690000, 0x62675F77, 0x696E5F67, 0x78000000, 0x0}, {lbl_1_data_2AEC4__fzgx_offset_0, lbl_1_data_2AECC__fzgx_offset_0, lbl_1_data_2AED4__fzgx_offset_0,
    lbl_1_data_2AEE0__fzgx_offset_0, lbl_1_data_2AEE8__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEFC__fzgx_offset_0, lbl_1_data_2AF04__fzgx_offset_0, lbl_1_data_2AF10__fzgx_offset_0, lbl_1_data_2AF18__fzgx_offset_0,
    lbl_1_data_2AF20__fzgx_offset_0, lbl_1_data_2AF2C__fzgx_offset_0, lbl_1_data_2AF34__fzgx_offset_0, lbl_1_data_2AF3C__fzgx_offset_0, lbl_1_data_2AF44__fzgx_offset_0, lbl_1_data_2AF4C__fzgx_offset_0, lbl_1_data_2AF54__fzgx_offset_0, lbl_1_data_2AF60__fzgx_offset_0,
    lbl_1_data_2AF68__fzgx_offset_0}, {0x0, 0x0, 0x4, 0x202C0, 0x202C0, 0x18B0, 0x18B0,
    0xFD80, 0xFD80, 0x1C60, 0x1C60, 0x226C, 0x764, 0x764, 0x174,
    0x1B1E8, 0x1704, 0x2748, 0x4, 0x4, 0x157CC, 0x128, 0x0,
    0x0}, {lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0,
    lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A35C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A484__fzgx_offset_0, lbl_1_data_2A4E8__fzgx_offset_0, lbl_1_data_2A5DC__fzgx_offset_0,
    lbl_1_data_2A528__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A664__fzgx_offset_0, lbl_1_data_2A6C0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2A31C__fzgx_offset_0,
    lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A444__fzgx_offset_0, lbl_1_data_2A444__fzgx_offset_0,
    lbl_1_data_2A384__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A49C__fzgx_offset_0, lbl_1_data_2A518__fzgx_offset_0, lbl_1_data_2A62C__fzgx_offset_0, lbl_1_data_2A580__fzgx_offset_0, lbl_1_data_2A31C__fzgx_offset_0,
    lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A674__fzgx_offset_0, lbl_1_data_2A774__fzgx_offset_0}, {0x0, 0x8010101, 0x10F0202, 0x6060A0A, 0x602040B,
    0xD0B0B0E, 0xE0F1006, 0x10080804, 0x130D080F, 0xE02060A, 0x1112090D, 0x5070301, 0xC130000,
    0x141400, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x10202, 0x3030404, 0x5050607, 0x708090A, 0xB0C0C0D, 0x1000000, 0x2D2D2D00, 0x54776973,
    0x7420526F, 0x61640000, 0x53657269, 0x616C2047, 0x61707300, 0x4D756C74, 0x69706C65, 0x78000000,
    0x4165726F, 0x20446976, 0x65000000, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x48616C66, 0x20506970,
    0x65000000, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x4D6F6269, 0x75732052, 0x696E6700,
    0x4C6F6E67, 0x20506970, 0x65000000, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x43796C69,
    0x6E646572, 0x204B6E6F, 0x74000000, 0x53706C69, 0x74204F76, 0x616C0000, 0x556E6475, 0x6C617469,
    0x6F6E0000, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x54726964, 0x656E7400, 0x4C617465,
    0x72616C20, 0x53686966, 0x74000000, 0x53757266, 0x61636520, 0x536C6964, 0x65000000, 0x4F726465,
    0x616C0000, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x446F7562, 0x6C652042, 0x72616E63,
    0x68657300, 0x53637265, 0x77204472, 0x69766500, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000,
    0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x5468756E, 0x64657220, 0x526F6164, 0x0,
    0x53706972, 0x616C0000, 0x536F6E69, 0x63204F76, 0x616C0000}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B16C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0, lbl_1_data_2B1A8__fzgx_offset_0,
    lbl_1_data_2B1B8__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0, lbl_1_data_2B230__fzgx_offset_0,
    lbl_1_data_2B240__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0, lbl_1_data_2B294__fzgx_offset_0,
    lbl_1_data_2B2A4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0}, {0x96A292E8, 0x0, 0x47455220, 0x54776973,
    0x7420526F, 0x61640000, 0x46524520, 0x54776973, 0x7420526F, 0x61640000, 0x53504120, 0x54776973,
    0x7420526F, 0x61640000, 0x49544120, 0x54776973, 0x7420526F, 0x61640000, 0x83638343, 0x83588367,
    0x838D815B, 0x83680000, 0x47455220, 0x53657269, 0x616C2047, 0x61707300, 0x46524520, 0x53657269,
    0x616C2047, 0x61707300, 0x53504120, 0x53657269, 0x616C2047, 0x61707300, 0x49544120, 0x53657269,
    0x616C2047, 0x61707300, 0x8356838A, 0x8341838B, 0x834D8383, 0x83628376, 0x0, 0x47455220,
    0x4D756C74, 0x69706C65, 0x78000000, 0x46524520, 0x4D756C74, 0x69706C65, 0x78000000, 0x53504120,
    0x4D756C74, 0x69706C65, 0x78000000, 0x49544120, 0x4D756C74, 0x69706C65, 0x78000000, 0x837D838B,
    0x83608376, 0x838C8362, 0x834E8358, 0x0, 0x47455220, 0x4165726F, 0x20446976, 0x65000000,
    0x46524520, 0x4165726F, 0x20446976, 0x65000000, 0x53504120, 0x4165726F, 0x20446976, 0x65000000,
    0x49544120, 0x4165726F, 0x20446976, 0x65000000, 0x83478341, 0x838D835F, 0x83438375, 0x0,
    0x47455220, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x46524520, 0x4C6F6F70, 0x2043726F, 0x73730000,
    0x53504120, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x49544120, 0x4C6F6F70, 0x2043726F, 0x73730000,
    0x838B815B, 0x8376834E, 0x838D8358, 0x0, 0x47455220, 0x48616C66, 0x20506970, 0x65000000,
    0x46524520, 0x48616C66, 0x20506970, 0x65000000, 0x53504120, 0x48616C66, 0x20506970, 0x65000000,
    0x49544120, 0x48616C66, 0x20506970, 0x65000000, 0x836E815B, 0x83748370, 0x83438376, 0x0,
    0x47455220, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x46524520, 0x496E7465, 0x72736563,
    0x74696F6E, 0x0, 0x53504120, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x49544120,
    0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x83438393, 0x835E815B, 0x835A834E, 0x83568387,
    0x83930000, 0x47455220, 0x4D6F6269, 0x75732052, 0x696E6700, 0x46524520, 0x4D6F6269, 0x75732052,
    0x696E6700, 0x53504120, 0x4D6F6269, 0x75732052, 0x696E6700, 0x49544120, 0x4D6F6269, 0x75732052,
    0x696E6700, 0x83818372, 0x83458358, 0x838A8393, 0x834F0000, 0x47455220, 0x4C6F6E67, 0x20506970,
    0x65000000, 0x46524520, 0x4C6F6E67, 0x20506970, 0x65000000, 0x53504120, 0x4C6F6E67, 0x20506970,
    0x65000000, 0x49544120, 0x4C6F6E67, 0x20506970, 0x65000000, 0x838D8393, 0x834F8370, 0x83438376,
    0x0, 0x47455220, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x46524520, 0x44726966,
    0x74204869, 0x67687761, 0x79000000, 0x53504120, 0x44726966, 0x74204869, 0x67687761, 0x79000000,
    0x49544120, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x8368838A, 0x83748367, 0x836E8343,
    0x83458346, 0x83430000, 0x47455220, 0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x46524520,
    0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x53504120, 0x43796C69, 0x6E646572, 0x204B6E6F,
    0x74000000, 0x49544120, 0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x8356838A, 0x8393835F,
    0x815B836D, 0x83628367, 0x0, 0x47455220, 0x53706C69, 0x74204F76, 0x616C0000, 0x46524520, /* fzgx-allow: A1 retail data bytes */
    0x53706C69, 0x74204F76, 0x616C0000, 0x53504120, 0x53706C69, 0x74204F76, 0x616C0000, 0x49544120,
    0x53706C69, 0x74206F76, 0x616C0000, 0x83588376, 0x838A8362, 0x83678349, 0x815B836F, 0x838B0000, /* fzgx-allow: A1 retail data bytes */
    0x47455220, 0x556E6475, 0x6C617469, 0x6F6E0000, 0x46524520, 0x556E6475, 0x6C617469, 0x6F6E0000,
    0x53504120, 0x556E6475, 0x6C617469, 0x6F6E0000, 0x49544120, 0x556E6475, 0x6C617469, 0x6F6E0000,
    0x83418393, 0x83668385, 0x838C815B, 0x83568387, 0x83930000, 0x47455220, 0x44726167, 0x6F6E2053,
    0x6C6F7065, 0x0, 0x46524520, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x53504120,
    0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x49544120, 0x44726167, 0x6F6E2053, 0x6C6F7065,
    0x0, 0x83688389, 0x83538393, 0x8358838D, 0x815B8376, 0x0, 0x47455220, 0x54726964, /* fzgx-allow: A1 retail data bytes */
    0x656E7400, 0x46524520, 0x54726964, 0x656E7400, 0x53504120, 0x54726964, 0x656E7400, 0x49544120,
    0x54726964, 0x656E7400, 0x83678389, 0x83438366, 0x83938367, 0x0, 0x47455220, 0x4C617465,
    0x72616C20, 0x53686966, 0x74000000, 0x46524520, 0x4C617465, 0x72616C20, 0x53686966, 0x74000000,
    0x53504120, 0x4C617465, 0x72616C20, 0x53686966, 0x74000000, 0x49544120, 0x4C617465, 0x72616C20,
    0x53686966, 0x74000000, 0x83898365, 0x8389838B, 0x83568374, 0x83670000, 0x47455220, 0x53757266,
    0x61636520, 0x536C6964, 0x65000000, 0x46524520, 0x53757266, 0x61636520, 0x536C6964, 0x65000000,
    0x53504120, 0x53757266, 0x61636520, 0x536C6964, 0x65000000, 0x49544120, 0x53757266, 0x61636520,
    0x536C6964, 0x65000000, 0x8354815B, 0x83748346, 0x83588358, 0x83898343, 0x83680000, 0x47455220,
    0x4F726465, 0x616C0000, 0x46524520, 0x4F726465, 0x616C0000, 0x53504120, 0x4F726465, 0x616C0000,
    0x49544120, 0x4F726465, 0x616C0000, 0x8349815B, 0x83668342, 0x815B838B, 0x0, 0x47455220, /* fzgx-allow: A1 retail data bytes */
    0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x46524520, 0x536C696D, 0x2D6C696E, 0x6520536C,
    0x69747300, 0x53504120, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x49544120, 0x536C696D,
    0x2D6C696E, 0x6520536C, 0x69747300, 0x8358838A, 0x83808389, 0x83438393, 0x8358838A, 0x83628367,
    0x0, 0x47455220, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300, 0x46524520, 0x446F7562,
    0x6C652042, 0x72616E63, 0x68657300, 0x53504120, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300,
    0x49544120, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300, 0x835F8375, 0x838B8375, 0x83898393,
    0x83600000, 0x47455220, 0x53637265, 0x77204472, 0x69766500, 0x46524520, 0x53637265, 0x77204472,
    0x69766500, 0x53504120, 0x53637265, 0x77204472, 0x69766500, 0x49544120, 0x53637265, 0x77204472,
    0x69766500, 0x8358834E, 0x838A8385, 0x815B8368, 0x83898343, 0x83750000, 0x47455220, 0x4D657465, /* fzgx-allow: A1 retail data bytes */
    0x6F722053, 0x74726561, 0x6D000000, 0x46524520, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000,
    0x53504120, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000, 0x49544120, 0x4D657465, 0x6F722053,
    0x74726561, 0x6D000000, 0x83818365, 0x83498358, 0x8367838A, 0x815B8380, 0x0, 0x47455220, /* fzgx-allow: A1 retail data bytes */
    0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x46524520, 0x43796C69, 0x6E646572, 0x20576176,
    0x65000000, 0x53504120, 0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x49544120, 0x43796C69,
    0x6E646572, 0x20576176, 0x65000000, 0x8356838A, 0x8393835F, 0x815B8345, 0x8346815B, 0x83750000, /* fzgx-allow: A1 retail data bytes */
    0x47455220, 0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x46524520, 0x5468756E, 0x64657220,
    0x526F6164, 0x0, 0x53504120, 0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x49544120,
    0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x83548393, 0x835F815B, 0x838D815B, 0x83680000,
    0x47455220, 0x53706972, 0x616C0000, 0x46524520, 0x53706972, 0x616C0000, 0x53504120, 0x53706972,
    0x616C0000, 0x49544120, 0x53706972, 0x616C0000, 0x83588370, 0x83438389, 0x838B0000, 0x47455220,
    0x536F6E69, 0x63204F76, 0x616C0000, 0x46524520, 0x536F6E69, 0x63204F76, 0x616C0000, 0x53504120,
    0x536F6E69, 0x63204F76, 0x616C0000, 0x49544120, 0x536F6E69, 0x63204F76, 0x616C0000, 0x835C836A,
    0x8362834E, 0x8349815B, 0x836F838B, 0x0}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0, lbl_1_data_2B47C__fzgx_offset_0, lbl_1_data_2B48C__fzgx_offset_0, lbl_1_data_2B49C__fzgx_offset_0, lbl_1_data_2B4AC__fzgx_offset_0, lbl_1_data_2B4BC__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B16C__fzgx_offset_0, lbl_1_data_2B4CC__fzgx_offset_0,
    lbl_1_data_2B4DC__fzgx_offset_0, lbl_1_data_2B4EC__fzgx_offset_0, lbl_1_data_2B4FC__fzgx_offset_0, lbl_1_data_2B50C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B520__fzgx_offset_0, lbl_1_data_2B530__fzgx_offset_0, lbl_1_data_2B540__fzgx_offset_0, lbl_1_data_2B550__fzgx_offset_0, lbl_1_data_2B560__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0, lbl_1_data_2B574__fzgx_offset_0,
    lbl_1_data_2B584__fzgx_offset_0, lbl_1_data_2B594__fzgx_offset_0, lbl_1_data_2B5A4__fzgx_offset_0, lbl_1_data_2B5B4__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B5C4__fzgx_offset_0, lbl_1_data_2B5D4__fzgx_offset_0, lbl_1_data_2B5E4__fzgx_offset_0,
    lbl_1_data_2B5F4__fzgx_offset_0, lbl_1_data_2B604__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0, lbl_1_data_2B614__fzgx_offset_0, lbl_1_data_2B624__fzgx_offset_0, lbl_1_data_2B634__fzgx_offset_0, lbl_1_data_2B644__fzgx_offset_0, lbl_1_data_2B654__fzgx_offset_0,
    lbl_1_data_2B1A8__fzgx_offset_0, lbl_1_data_2B664__fzgx_offset_0, lbl_1_data_2B678__fzgx_offset_0, lbl_1_data_2B68C__fzgx_offset_0, lbl_1_data_2B6A0__fzgx_offset_0, lbl_1_data_2B6B4__fzgx_offset_0, lbl_1_data_2B1B8__fzgx_offset_0, lbl_1_data_2B6C8__fzgx_offset_0,
    lbl_1_data_2B6D8__fzgx_offset_0, lbl_1_data_2B6E8__fzgx_offset_0, lbl_1_data_2B6F8__fzgx_offset_0, lbl_1_data_2B708__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B718__fzgx_offset_0, lbl_1_data_2B728__fzgx_offset_0, lbl_1_data_2B738__fzgx_offset_0, lbl_1_data_2B748__fzgx_offset_0, lbl_1_data_2B758__fzgx_offset_0,
    lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B768__fzgx_offset_0, lbl_1_data_2B77C__fzgx_offset_0, lbl_1_data_2B790__fzgx_offset_0, lbl_1_data_2B7A4__fzgx_offset_0, lbl_1_data_2B7B8__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0, lbl_1_data_2B7CC__fzgx_offset_0,
    lbl_1_data_2B7E0__fzgx_offset_0, lbl_1_data_2B7F4__fzgx_offset_0, lbl_1_data_2B808__fzgx_offset_0, lbl_1_data_2B81C__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B830__fzgx_offset_0, lbl_1_data_2B840__fzgx_offset_0, lbl_1_data_2B850__fzgx_offset_0,
    lbl_1_data_2B860__fzgx_offset_0, lbl_1_data_2B870__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0, lbl_1_data_2B884__fzgx_offset_0, lbl_1_data_2B894__fzgx_offset_0, lbl_1_data_2B8A4__fzgx_offset_0, lbl_1_data_2B8B4__fzgx_offset_0, lbl_1_data_2B8C4__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B8D8__fzgx_offset_0, lbl_1_data_2B8EC__fzgx_offset_0, lbl_1_data_2B900__fzgx_offset_0, lbl_1_data_2B914__fzgx_offset_0, lbl_1_data_2B928__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B93C__fzgx_offset_0, lbl_1_data_2B948__fzgx_offset_0, lbl_1_data_2B954__fzgx_offset_0,
    lbl_1_data_2B960__fzgx_offset_0, lbl_1_data_2B96C__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0, lbl_1_data_2B97C__fzgx_offset_0, lbl_1_data_2B990__fzgx_offset_0, lbl_1_data_2B9A4__fzgx_offset_0, lbl_1_data_2B9B8__fzgx_offset_0, lbl_1_data_2B9CC__fzgx_offset_0,
    lbl_1_data_2B230__fzgx_offset_0, lbl_1_data_2B9DC__fzgx_offset_0, lbl_1_data_2B9F0__fzgx_offset_0, lbl_1_data_2BA04__fzgx_offset_0, lbl_1_data_2BA18__fzgx_offset_0, lbl_1_data_2BA2C__fzgx_offset_0, lbl_1_data_2B240__fzgx_offset_0, lbl_1_data_2BA40__fzgx_offset_0,
    lbl_1_data_2BA4C__fzgx_offset_0, lbl_1_data_2BA58__fzgx_offset_0, lbl_1_data_2BA64__fzgx_offset_0, lbl_1_data_2BA70__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2BA80__fzgx_offset_0, lbl_1_data_2BA94__fzgx_offset_0, lbl_1_data_2BAA8__fzgx_offset_0,
    lbl_1_data_2BABC__fzgx_offset_0, lbl_1_data_2BAD0__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2BAE8__fzgx_offset_0, lbl_1_data_2BAFC__fzgx_offset_0, lbl_1_data_2BB10__fzgx_offset_0, lbl_1_data_2BB24__fzgx_offset_0, lbl_1_data_2BB38__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0, lbl_1_data_2BB48__fzgx_offset_0,
    lbl_1_data_2BB58__fzgx_offset_0, lbl_1_data_2BB68__fzgx_offset_0, lbl_1_data_2BB78__fzgx_offset_0, lbl_1_data_2BB88__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2BB9C__fzgx_offset_0, lbl_1_data_2BBB0__fzgx_offset_0, lbl_1_data_2BBC4__fzgx_offset_0,
    lbl_1_data_2BBD8__fzgx_offset_0, lbl_1_data_2BBEC__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0, lbl_1_data_2BC00__fzgx_offset_0, lbl_1_data_2BC14__fzgx_offset_0, lbl_1_data_2BC28__fzgx_offset_0, lbl_1_data_2BC3C__fzgx_offset_0, lbl_1_data_2BC50__fzgx_offset_0,
    lbl_1_data_2B294__fzgx_offset_0, lbl_1_data_2BC64__fzgx_offset_0, lbl_1_data_2BC78__fzgx_offset_0, lbl_1_data_2BC8C__fzgx_offset_0, lbl_1_data_2BCA0__fzgx_offset_0, lbl_1_data_2BCB4__fzgx_offset_0, lbl_1_data_2B2A4__fzgx_offset_0, lbl_1_data_2BCC4__fzgx_offset_0,
    lbl_1_data_2BCD0__fzgx_offset_0, lbl_1_data_2BCDC__fzgx_offset_0, lbl_1_data_2BCE8__fzgx_offset_0, lbl_1_data_2BCF4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0, lbl_1_data_2BD20__fzgx_offset_0,
    lbl_1_data_2BD30__fzgx_offset_0, lbl_1_data_2BD40__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0, lbl_1_data_2BD20__fzgx_offset_0, lbl_1_data_2BD30__fzgx_offset_0, lbl_1_data_2BD40__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0}, {0x1020304, 0x10203,
    0x4050607, 0x8090A0B, 0xC0D0E0F, 0x10111213, 0x14151617, 0x18191A1B, 0x1C1D1E1F, 0x20212223,
    0x10200, 0x10203, 0x4050600, 0x10203, 0x4050607, 0x42494746, 0x49534830, 0x31000000,
    0x574F524D, 0x0, 0x4B494E47, 0x5F434F42, 0x52410000, 0x53414E44, 0x5F464953, 0x48000000,
    0x53414E44, 0x5F424952, 0x44000000}, {lbl_1_data_2C7F8__fzgx_offset_0}, {0x3}, {lbl_1_data_2C7BC__fzgx_offset_0, lbl_1_data_2C804__fzgx_offset_0}, {0x9},
    {lbl_1_data_2C7C0__fzgx_offset_0, lbl_1_data_2C80C__fzgx_offset_0}, {0x0}, {lbl_1_data_2C7E4__fzgx_offset_0, lbl_1_data_2C818__fzgx_offset_0}, {0x1}, {lbl_1_data_2C7E8__fzgx_offset_0, lbl_1_data_2C824__fzgx_offset_0},
    {0x1}, {lbl_1_data_2C7F0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x44610000, 0x102,
    0x1}, {lbl_1_data_2C870__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43C80000, 0x102,
    0x1}, {lbl_1_data_2C890__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43480000, 0x102,
    0x1}, {lbl_1_data_2C8B0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x447A0000, 0x0},
    {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x43FA0000, 0x3, 0x2}, {lbl_1_data_2C8D0__fzgx_offset_0}, {0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x43480000, 0x43960000, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x43480000, 0x43C80000, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x42C80000, 0x43480000, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x1, 0x447A0000, 0x44BB8000, 0x0, 0x1, 0x43960000, 0x44160000, 0x1,
    0x1, 0x43FA0000, 0x447A0000, 0x1, 0x1, 0x43480000, 0x43C80000, 0x1,
    0x1, 0x43480000, 0x43C80000, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x43FA0000, 0x442F0000, 0x1, 0x1, 0x43C80000, 0x44480000, 0x0,
    0x1, 0x44BB8000, 0x451C4000, 0x0, 0x1, 0x447A0000, 0x44BB8000, 0x0,
    0x1, 0x447A0000, 0x44BB8000, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x42C80000, 0x43480000, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x43FA0000, 0x447A0000, 0x0,
    0x1, 0x43480000, 0x43C80000, 0x0, 0x1, 0x43FA0000, 0x447A0000, 0x1,
    0x1, 0x447A0000, 0x44BB8000, 0x0, 0x1, 0x42C80000, 0x43480000, 0x1,
    0x1, 0x42C80000, 0x43960000, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x43480000, 0x43FA0000, 0x1, 0x1, 0x43FA0000, 0x447A0000, 0x0,
    0x1, 0x451C4000, 0x453B8000, 0x1, 0x1, 0x43960000, 0x44160000, 0x1,
    0x1, 0x43480000, 0x43960000, 0x0, 0x1, 0x447A0000, 0x44FA0000}
}};
#ifdef __MWERKS__
static u32 fn_1_9A864__fzgx_pool_data_lbl_1_data_2CB60[11] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x6261636B, 0x67726F75, 0x6E642E63, 0x0, 0x25732573, 0x2E74706C, 0x2E6C7A00, 0x62672F00,
    0x25732573, 0x2E676D61, 0x2E6C7A00
};
#else
FZGX_OWNER(lbl_1_data_2CB60);
#define fn_1_9A864__fzgx_pool_data_lbl_1_data_2CB60 ((u32 *)(lbl_1_data_2CB60__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
static void fn_1_9A864_fzgx_data_layout_lbl_1_data_2A0C0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2A0C0.w;
    s = *(u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2A7E0;
    s = *(u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2A8D8.w;
    s = *(u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2ABAC.w;
    s = *(u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2AEC4.w;
    s = *(u8 *)fn_1_9A864__fzgx_pool_data_lbl_1_data_2CB60;
}
#pragma section code_type ".text"

void fn_1_9A864(void)
{
    
    BurnS *s = (BurnS *)(((u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2A7E0));

    if (s->f78 != 0) {
        fn_1_46B4(lbl_801A6410, s->f78, (const char *)(((u8 *)fn_1_9A864__fzgx_pool_data_lbl_1_data_2CB60)), 0x281);
        s->f78 = 0;
    }
    fn_1_103054();
    if (((BurnS *)(((u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2A7E0)))->idx > 0) {
        Ent *e = (Ent *)(((u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2ABAC.w));
        e += ((BurnS *)(((u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2A7E0)))->idx;
        e->fn();
    }
    s = (BurnS *)(((u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2A7E0));
    if (s->f3c != 0) {
        fn_1_46B4(lbl_801A6410, s->f3c, (const char *)(((u8 *)fn_1_9A864__fzgx_pool_data_lbl_1_data_2CB60)), 0x28f);
        s->f3c = 0;
    }
    if (lbl_1_bss_384B8 != 0 || lbl_1_bss_384B4 != 0) {
        fn_1_9D2EC();
    }
    s = (BurnS *)(((u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2A7E0));
    s->f38 = 0;
    ((BurnS *)(((u8 *)fn_1_9A864_fzgx_pool_data_lbl_1_data_2A7E0)))->idx = -1;
}
/* fzgx:end fn_1_9A864 */

/* fzgx:begin fn_1_9A958 */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: the 0x10-byte string lbl_1_data_2A0C0 viewed as
   the whole .data block up to the format strings; the objects it reaches are the background state
   lbl_1_data_2A7E0, the background name table (lbl_1_data_2AF68 + 0xC), the course-to-background
   indices (lbl_1_data_2B0D4) and the strings of lbl_1_data_2CB60. Other compilers read those objects. */
struct fn_1_9A958_data {
    u8 pad0[0x720];
    s16 current;
    u8 pad1[0x792];
    void *entries[0x58];
    u8 indices[1];
    u8 pad2[0x1A9B];
    char string_a[0xC];
    char string_b[0x4];
    char string_c[0x4];
};

#pragma opt_propagation off
void fn_1_9A958(int index, int flag) {
    struct fn_1_9A958_data *data = &(*((struct fn_1_9A958_data *)&lbl_1_data_2A0C0));
    u8 *indices = data->indices;
    u8 buffer_a[0x20];
    u8 buffer_b[0x20];
    int idx = indices[index];
    void *entry;
    void ** table;

    if (data->current != idx) {
        int offset = idx * 4;
        table = data->entries;
        entry = *(void **)((u8 *)table + offset);
        if (entry != 0) {
            sprintf((char *)buffer_a, data->string_a, data->string_b, entry);
            sprintf((char *)buffer_b, data->string_c, data->string_b, entry);
            if (flag != 0) {
                fn_1_465D0((char *)buffer_a, 2);
                fn_1_465D0((char *)buffer_b, 2);
            } else {
                fn_1_465D0((char *)buffer_a, 1);
                fn_1_465D0((char *)buffer_b, 1);
            }
        }
    }
}
#else
#include "rel/main_rel/data/lbl_1_data_2AF68.h"

/* Name of background i: lbl_1_data_2AF68.at_C (0: none) for i == 0, then at_10, at_14, ... */
static const char *fn_1_9A958_name(u8 i) {
    if (i == 0) {
        return (const char *)(uptr)lbl_1_data_2AF68.at_C;
    }
    return *(const char **)((u8 *)&lbl_1_data_2AF68 + __builtin_offsetof(Data_lbl_1_data_2AF68, at_10) +
                            (i - 1) * sizeof(u8 *));
}

void fn_1_9A958(int index, int flag) {
    const char *strings = (const char *)lbl_1_data_2CB60;
    int idx = ((const u8 *)&lbl_1_data_2B0D4)[index];
    u8 buffer_a[0x20];
    u8 buffer_b[0x20];
    const char *entry;

    if (lbl_1_data_2A7E0.unk_0 != idx) {
        entry = fn_1_9A958_name(idx);
        if (entry != 0) {
            sprintf((char *)buffer_a, strings + 0x10, strings + 0x1C, entry);
            sprintf((char *)buffer_b, strings + 0x20, strings + 0x1C, entry);
            if (flag != 0) {
                fn_1_465D0((char *)buffer_a, 2);
                fn_1_465D0((char *)buffer_b, 2);
            } else {
                fn_1_465D0((char *)buffer_a, 1);
                fn_1_465D0((char *)buffer_b, 1);
            }
        }
    }
}
#endif
#pragma opt_propagation reset
/* fzgx:end fn_1_9A958 */

/* fzgx:begin fn_1_9AA2C */
struct fn_1_9AA2C_data {
    u8 pad0[0xEB4];
    void *entries[0x58];
    u8 indices[1];
    u8 pad1[0x1A9B];
    char string_a[0xC];
    char string_b[0x4];
    char string_c[0x4];
};

#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: the 0x10-byte string lbl_1_data_2A0C0 viewed as
   the whole .data block up to the format strings (pool key binds it); the objects it reaches are the
   background name table (lbl_1_data_2AF68 + 0xC), the course-to-background indices
   (lbl_1_data_2B0D4) and the strings of lbl_1_data_2CB60. Other compilers read those objects. */
extern struct fn_1_9AA2C_data fn_1_9AA2C__lbl_1_data_2A0C0;

#pragma opt_dead_assignments off
static inline void * * fn_1_9AA2C_read_pointer(struct fn_1_9AA2C_data * owner) { return owner->entries; }
void fn_1_9AA2C(int index) {
    struct fn_1_9AA2C_data *data = &fn_1_9AA2C__lbl_1_data_2A0C0;
    u8 *indices = data->indices;
    void *entry = fn_1_9AA2C_read_pointer(data)[indices[index]];
    u8 buffer_b[0x20];
    u8 buffer_a[0x20];

    if (entry != 0) {
        sprintf((char *)buffer_b, data->string_a, data->string_b, entry);
        sprintf((char *)buffer_a, data->string_c, data->string_b, entry);
        fn_1_46DC4((char *)buffer_b);
        fn_1_46DC4((char *)buffer_a);
    }
}
#pragma opt_dead_assignments reset
#else
#include "rel/main_rel/data/lbl_1_data_2AF68.h"

/* Name of background i: lbl_1_data_2AF68.at_C (0: none) for i == 0, then at_10, at_14, ... */
static const char *fn_1_9AA2C_name(u8 i) {
    if (i == 0) {
        return (const char *)(uptr)lbl_1_data_2AF68.at_C;
    }
    return *(const char **)((u8 *)&lbl_1_data_2AF68 + __builtin_offsetof(Data_lbl_1_data_2AF68, at_10) +
                            (i - 1) * sizeof(u8 *));
}

void fn_1_9AA2C(int index) {
    const char *strings = (const char *)lbl_1_data_2CB60;
    const char *entry = fn_1_9AA2C_name(((const u8 *)&lbl_1_data_2B0D4)[index]);
    u8 buffer_b[0x20];
    u8 buffer_a[0x20];

    if (entry != 0) {
        sprintf((char *)buffer_b, strings + 0x10, strings + 0x1C, entry);
        sprintf((char *)buffer_a, strings + 0x20, strings + 0x1C, entry);
        fn_1_46DC4((char *)buffer_b);
        fn_1_46DC4((char *)buffer_a);
    }
}
#endif
/* fzgx:end fn_1_9AA2C */

/* fzgx:begin fn_1_9AABC */
/* nine code addresses per stage; the slots between enter, leave and filter are other stage hooks */
typedef struct fn_1_9AABC_mode {
    void (*enter)(void);
    void *unk4[3];
    void (*leave)(void);
    void *unk14[2];
    FilterCallback filter;
    void *unk20;
} fn_1_9AABC_mode;

#if FZGX_RETAIL_LAYOUT
typedef struct fn_1_9AABC_state {
    s16 current;
    u8 pad2[0x36];
    u32 unk38;
    void *work;
    u8 pad40[0x38];
    void *buffer;
} fn_1_9AABC_state;
#else
/* lbl_1_data_2A7E0 (current = unk_0, unk38 = unk_38, work = unk_3C, buffer = unk_78) at its host offsets */
typedef struct fn_1_9AABC_state {
    s16 current;
    u8 pad2[__builtin_offsetof(Obj_1_data_2A7E0, unk_38) - 2];
    uptr unk38;
    void *work;
    u8 pad40[__builtin_offsetof(Obj_1_data_2A7E0, unk_78) - __builtin_offsetof(Obj_1_data_2A7E0, unk_3C) - sizeof(void *)];
    void *buffer;
} fn_1_9AABC_state;
#endif

/* burner.c's .data block, addressed off one section base */
extern u8 fn_1_101348__fzgx_offset_0[];
extern u8 fn_1_1013A0__fzgx_offset_0[];
extern u8 fn_1_1013C0__fzgx_offset_0[];
extern u8 fn_1_1013C4__fzgx_offset_0[];
extern u8 fn_1_101400__fzgx_offset_0[];
extern u8 fn_1_101404__fzgx_offset_0[];
extern u8 fn_1_101424__fzgx_offset_0[];
extern u8 fn_1_101428__fzgx_offset_0[];
extern u8 fn_1_101448__fzgx_offset_0[];
extern u8 fn_1_10144C__fzgx_offset_0[];
extern u8 fn_1_101454__fzgx_offset_0[];
extern u8 fn_1_150500__fzgx_offset_0[];
extern u8 fn_1_150518__fzgx_offset_0[];
extern u8 fn_1_150570__fzgx_offset_0[];
extern u8 fn_1_150574__fzgx_offset_0[];
extern u8 fn_1_1505B4__fzgx_offset_0[];
extern u8 fn_1_150608__fzgx_offset_0[];
extern u8 fn_1_150650__fzgx_offset_0[];
extern u8 fn_1_151764__fzgx_offset_0[];
extern u8 fn_1_15176C__fzgx_offset_0[];
extern u8 fn_1_153988__fzgx_offset_0[];
extern u8 fn_1_15398C__fzgx_offset_0[];
extern u8 fn_1_1539D0__fzgx_offset_0[];
extern u8 fn_1_153A28__fzgx_offset_0[];
extern u8 fn_1_153AAC__fzgx_offset_0[];
extern u8 fn_1_153AB0__fzgx_offset_0[];
extern u8 fn_1_153AF4__fzgx_offset_0[];
extern u8 fn_1_1543E8__fzgx_offset_0[];
extern u8 fn_1_154410__fzgx_offset_0[];
extern u8 fn_1_1586A8__fzgx_offset_0[];
extern u8 fn_1_1586AC__fzgx_offset_0[];
extern u8 fn_1_158980__fzgx_offset_0[];
extern u8 fn_1_158984__fzgx_offset_0[];
extern u8 fn_1_15903C__fzgx_offset_0[];
extern u8 fn_1_159040__fzgx_offset_0[];
extern u8 fn_1_159060__fzgx_offset_0[];
extern u8 fn_1_159064__fzgx_offset_0[];
extern u8 fn_1_15906C__fzgx_offset_0[];
extern u8 fn_1_15B428__fzgx_offset_0[];
extern u8 fn_1_15B42C__fzgx_offset_0[];
extern u8 fn_1_15B4F8__fzgx_offset_0[];
extern u8 fn_1_15B4FC__fzgx_offset_0[];
extern u8 fn_1_15B51C__fzgx_offset_0[];
extern u8 fn_1_15B520__fzgx_offset_0[];
extern u8 fn_1_15B540__fzgx_offset_0[];
extern u8 fn_1_15B698__fzgx_offset_0[];
extern u8 fn_1_15B70C__fzgx_offset_0[];
extern u8 fn_1_D3C00__fzgx_offset_0[];
extern u8 fn_1_D3C04__fzgx_offset_0[];
extern u8 fn_1_D3C58__fzgx_offset_0[];
extern u8 fn_1_D3CF4__fzgx_offset_0[];
extern u8 fn_1_D3DDC__fzgx_offset_0[];
extern u8 fn_1_D3E08__fzgx_offset_0[];
extern u8 fn_1_D3E8C__fzgx_offset_0[];
extern u8 fn_1_D5C68__fzgx_offset_0[];
extern u8 fn_1_D5C70__fzgx_offset_0[];
extern u8 fn_1_D720C__fzgx_offset_0[];
extern u8 fn_1_D7274__fzgx_offset_0[];
extern u8 fn_1_D744C__fzgx_offset_0[];
extern u8 fn_1_D74C4__fzgx_offset_0[];
extern u8 fn_1_D75CC__fzgx_offset_0[];
extern u8 fn_1_D7688__fzgx_offset_0[];
extern u8 fn_1_D76EC__fzgx_offset_0[];
extern u8 fn_1_D8F4C__fzgx_offset_0[];
extern u8 fn_1_D8FC4__fzgx_offset_0[];
extern u8 fn_1_DA7B8__fzgx_offset_0[];
extern u8 fn_1_DA7E4__fzgx_offset_0[];
extern u8 fn_1_DA9F0__fzgx_offset_0[];
extern u8 fn_1_DAA34__fzgx_offset_0[];
extern u8 fn_1_DAA58__fzgx_offset_0[];
extern u8 fn_1_DAAC4__fzgx_offset_0[];
extern u8 fn_1_DAAF8__fzgx_offset_0[];
extern u8 fn_1_DAB5C__fzgx_offset_0[];
extern u8 fn_1_DABB4__fzgx_offset_0[];
extern u8 fn_1_DAD68__fzgx_offset_0[];
extern u8 fn_1_DAD6C__fzgx_offset_0[];
extern u8 fn_1_DADA8__fzgx_offset_0[];
extern u8 fn_1_DAE24__fzgx_offset_0[];
extern u8 fn_1_DAEF8__fzgx_offset_0[];
extern u8 fn_1_DAEFC__fzgx_offset_0[];
extern u8 fn_1_DAF90__fzgx_offset_0[];
extern u8 fn_1_DC1B8__fzgx_offset_0[];
extern u8 fn_1_DC1C0__fzgx_offset_0[];
extern u8 fn_1_DC204__fzgx_offset_0[];
extern u8 fn_1_DC208__fzgx_offset_0[];
extern u8 fn_1_DC264__fzgx_offset_0[];
extern u8 fn_1_DC268__fzgx_offset_0[];
extern u8 fn_1_DC2F8__fzgx_offset_0[];
extern u8 fn_1_DC33C__fzgx_offset_0[];
extern u8 fn_1_DC3A0__fzgx_offset_0[];
extern u8 fn_1_DCB9C__fzgx_offset_0[];
extern u8 fn_1_DCBF4__fzgx_offset_0[];
extern u8 fn_1_F5AAC__fzgx_offset_0[];
extern u8 fn_1_F5AB0__fzgx_offset_0[];
extern u8 fn_1_F5AEC__fzgx_offset_0[];
extern u8 fn_1_F5AF0__fzgx_offset_0[];
extern u8 fn_1_F5B38__fzgx_offset_0[];
extern u8 fn_1_F5B3C__fzgx_offset_0[];
extern u8 fn_1_F5B84__fzgx_offset_0[];
extern u8 fn_1_F70C0__fzgx_offset_0[];
extern u8 fn_1_F70C8__fzgx_offset_0[];
extern u8 fn_1_FA6C0__fzgx_offset_0[];
extern u8 fn_1_FA75C__fzgx_offset_0[];
extern u8 fn_1_FA82C__fzgx_offset_0[];
extern u8 fn_1_FA830__fzgx_offset_0[];
extern u8 fn_1_FA854__fzgx_offset_0[];
extern u8 fn_1_FA878__fzgx_offset_0[];
extern u8 fn_1_FA898__fzgx_offset_0[];
extern u8 fn_1_FB770__fzgx_offset_0[];
extern u8 fn_1_FB798__fzgx_offset_0[];
extern u8 fn_1_FE5E0__fzgx_offset_0[];
extern u8 fn_1_FE5E4__fzgx_offset_0[];
extern u8 fn_1_FE640__fzgx_offset_0[];
extern u8 fn_1_FE644__fzgx_offset_0[];
extern u8 fn_1_FE780__fzgx_offset_0[];
extern u8 fn_1_FE784__fzgx_offset_0[];
extern u8 fn_1_FE7D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E968__fzgx_offset_0[];
extern u8 lbl_1_data_1E974__fzgx_offset_0[];
extern u8 lbl_1_data_1E980__fzgx_offset_0[];
extern u8 lbl_1_data_1E98C__fzgx_offset_0[];
extern u8 lbl_1_data_1E998__fzgx_offset_0[];
extern u8 lbl_1_data_1E9A4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9B0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9BC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9C8__fzgx_offset_0[];
extern u8 lbl_1_data_1E9D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9E0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9EC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9F8__fzgx_offset_0[];
extern u8 lbl_1_data_1EA04__fzgx_offset_0[];
extern u8 lbl_1_data_1EA10__fzgx_offset_0[];
extern u8 lbl_1_data_1EA1C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA34__fzgx_offset_0[];
extern u8 lbl_1_data_1EA40__fzgx_offset_0[];
extern u8 lbl_1_data_1EA4C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA58__fzgx_offset_0[];
extern u8 lbl_1_data_1EA64__fzgx_offset_0[];
extern u8 lbl_1_data_1ED48__fzgx_offset_0[];
extern u8 lbl_1_data_1ED54__fzgx_offset_0[];
extern u8 lbl_1_data_1ED60__fzgx_offset_0[];
extern u8 lbl_1_data_1ED6C__fzgx_offset_0[];
extern u8 lbl_1_data_1ED78__fzgx_offset_0[];
extern u8 lbl_1_data_1ED84__fzgx_offset_0[];
extern u8 lbl_1_data_1ED90__fzgx_offset_0[];
extern u8 lbl_1_data_1ED9C__fzgx_offset_0[];
extern u8 lbl_1_data_1EDA8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDB4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDC0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDCC__fzgx_offset_0[];
extern u8 lbl_1_data_1EDD8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDE4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDF0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDFC__fzgx_offset_0[];
extern u8 lbl_1_data_1EE08__fzgx_offset_0[];
extern u8 lbl_1_data_1EE14__fzgx_offset_0[];
extern u8 lbl_1_data_1EE20__fzgx_offset_0[];
extern u8 lbl_1_data_1EE2C__fzgx_offset_0[];
extern u8 lbl_1_data_1EE38__fzgx_offset_0[];
extern u8 lbl_1_data_2A0C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0E0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A0F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A10C__fzgx_offset_0[];
extern u8 lbl_1_data_2A13C__fzgx_offset_0[];
extern u8 lbl_1_data_2A144__fzgx_offset_0[];
extern u8 lbl_1_data_2A14C__fzgx_offset_0[];
extern u8 lbl_1_data_2A15C__fzgx_offset_0[];
extern u8 lbl_1_data_2A16C__fzgx_offset_0[];
extern u8 lbl_1_data_2A17C__fzgx_offset_0[];
extern u8 lbl_1_data_2A18C__fzgx_offset_0[];
extern u8 lbl_1_data_2A19C__fzgx_offset_0[];
extern u8 lbl_1_data_2A1AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A200__fzgx_offset_0[];
extern u8 lbl_1_data_2A210__fzgx_offset_0[];
extern u8 lbl_1_data_2A21C__fzgx_offset_0[];
extern u8 lbl_1_data_2A228__fzgx_offset_0[];
extern u8 lbl_1_data_2A234__fzgx_offset_0[];
extern u8 lbl_1_data_2A240__fzgx_offset_0[];
extern u8 lbl_1_data_2A250__fzgx_offset_0[];
extern u8 lbl_1_data_2A260__fzgx_offset_0[];
extern u8 lbl_1_data_2A270__fzgx_offset_0[];
extern u8 lbl_1_data_2A280__fzgx_offset_0[];
extern u8 lbl_1_data_2A290__fzgx_offset_0[];
extern u8 lbl_1_data_2A2A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A30C__fzgx_offset_0[];
extern u8 lbl_1_data_2A314__fzgx_offset_0[];
extern u8 lbl_1_data_2A31C__fzgx_offset_0[];
extern u8 lbl_1_data_2A32C__fzgx_offset_0[];
extern u8 lbl_1_data_2A33C__fzgx_offset_0[];
extern u8 lbl_1_data_2A34C__fzgx_offset_0[];
extern u8 lbl_1_data_2A35C__fzgx_offset_0[];
extern u8 lbl_1_data_2A37C__fzgx_offset_0[];
extern u8 lbl_1_data_2A384__fzgx_offset_0[];
extern u8 lbl_1_data_2A3B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3CC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A40C__fzgx_offset_0[];
extern u8 lbl_1_data_2A41C__fzgx_offset_0[];
extern u8 lbl_1_data_2A444__fzgx_offset_0[];
extern u8 lbl_1_data_2A46C__fzgx_offset_0[];
extern u8 lbl_1_data_2A474__fzgx_offset_0[];
extern u8 lbl_1_data_2A47C__fzgx_offset_0[];
extern u8 lbl_1_data_2A484__fzgx_offset_0[];
extern u8 lbl_1_data_2A494__fzgx_offset_0[];
extern u8 lbl_1_data_2A49C__fzgx_offset_0[];
extern u8 lbl_1_data_2A4B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A4D4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4E8__fzgx_offset_0[];
extern u8 lbl_1_data_2A508__fzgx_offset_0[];
extern u8 lbl_1_data_2A518__fzgx_offset_0[];
extern u8 lbl_1_data_2A528__fzgx_offset_0[];
extern u8 lbl_1_data_2A530__fzgx_offset_0[];
extern u8 lbl_1_data_2A538__fzgx_offset_0[];
extern u8 lbl_1_data_2A544__fzgx_offset_0[];
extern u8 lbl_1_data_2A55C__fzgx_offset_0[];
extern u8 lbl_1_data_2A570__fzgx_offset_0[];
extern u8 lbl_1_data_2A580__fzgx_offset_0[];
extern u8 lbl_1_data_2A5D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A5DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A608__fzgx_offset_0[];
extern u8 lbl_1_data_2A618__fzgx_offset_0[];
extern u8 lbl_1_data_2A624__fzgx_offset_0[];
extern u8 lbl_1_data_2A62C__fzgx_offset_0[];
extern u8 lbl_1_data_2A664__fzgx_offset_0[];
extern u8 lbl_1_data_2A66C__fzgx_offset_0[];
extern u8 lbl_1_data_2A674__fzgx_offset_0[];
extern u8 lbl_1_data_2A684__fzgx_offset_0[];
extern u8 lbl_1_data_2A690__fzgx_offset_0[];
extern u8 lbl_1_data_2A69C__fzgx_offset_0[];
extern u8 lbl_1_data_2A6A8__fzgx_offset_0[];
extern u8 lbl_1_data_2A6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A6C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A700__fzgx_offset_0[];
extern u8 lbl_1_data_2A70C__fzgx_offset_0[];
extern u8 lbl_1_data_2A718__fzgx_offset_0[];
extern u8 lbl_1_data_2A724__fzgx_offset_0[];
extern u8 lbl_1_data_2A730__fzgx_offset_0[];
extern u8 lbl_1_data_2A740__fzgx_offset_0[];
extern u8 lbl_1_data_2A74C__fzgx_offset_0[];
extern u8 lbl_1_data_2A758__fzgx_offset_0[];
extern u8 lbl_1_data_2A764__fzgx_offset_0[];
extern u8 lbl_1_data_2A774__fzgx_offset_0[];
extern u8 lbl_1_data_2A980__fzgx_offset_0[];
extern u8 lbl_1_data_2A988__fzgx_offset_0[];
extern u8 lbl_1_data_2A994__fzgx_offset_0[];
extern u8 lbl_1_data_2A9A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2A9C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A9D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9F8__fzgx_offset_0[];
extern u8 lbl_1_data_2AA04__fzgx_offset_0[];
extern u8 lbl_1_data_2AA14__fzgx_offset_0[];
extern u8 lbl_1_data_2AA7C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA8C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA9C__fzgx_offset_0[];
extern u8 lbl_1_data_2AAAC__fzgx_offset_0[];
extern u8 lbl_1_data_2AABC__fzgx_offset_0[];
extern u8 lbl_1_data_2AAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2AAE4__fzgx_offset_0[];
extern u8 lbl_1_data_2AAF8__fzgx_offset_0[];
extern u8 lbl_1_data_2AB08__fzgx_offset_0[];
extern u8 lbl_1_data_2AB1C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB40__fzgx_offset_0[];
extern u8 lbl_1_data_2AEC4__fzgx_offset_0[];
extern u8 lbl_1_data_2AECC__fzgx_offset_0[];
extern u8 lbl_1_data_2AED4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE0__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE8__fzgx_offset_0[];
extern u8 lbl_1_data_2AEF4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEFC__fzgx_offset_0[];
extern u8 lbl_1_data_2AF04__fzgx_offset_0[];
extern u8 lbl_1_data_2AF10__fzgx_offset_0[];
extern u8 lbl_1_data_2AF18__fzgx_offset_0[];
extern u8 lbl_1_data_2AF20__fzgx_offset_0[];
extern u8 lbl_1_data_2AF2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF34__fzgx_offset_0[];
extern u8 lbl_1_data_2AF3C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF44__fzgx_offset_0[];
extern u8 lbl_1_data_2AF4C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF54__fzgx_offset_0[];
extern u8 lbl_1_data_2AF60__fzgx_offset_0[];
extern u8 lbl_1_data_2AF68__fzgx_offset_0[];
extern u8 lbl_1_data_2B15C__fzgx_offset_0[];
extern u8 lbl_1_data_2B160__fzgx_offset_0[];
extern u8 lbl_1_data_2B16C__fzgx_offset_0[];
extern u8 lbl_1_data_2B178__fzgx_offset_0[];
extern u8 lbl_1_data_2B184__fzgx_offset_0[];
extern u8 lbl_1_data_2B190__fzgx_offset_0[];
extern u8 lbl_1_data_2B19C__fzgx_offset_0[];
extern u8 lbl_1_data_2B1A8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B1D0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1F0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B208__fzgx_offset_0[];
extern u8 lbl_1_data_2B218__fzgx_offset_0[];
extern u8 lbl_1_data_2B220__fzgx_offset_0[];
extern u8 lbl_1_data_2B230__fzgx_offset_0[];
extern u8 lbl_1_data_2B240__fzgx_offset_0[];
extern u8 lbl_1_data_2B248__fzgx_offset_0[];
extern u8 lbl_1_data_2B258__fzgx_offset_0[];
extern u8 lbl_1_data_2B268__fzgx_offset_0[];
extern u8 lbl_1_data_2B274__fzgx_offset_0[];
extern u8 lbl_1_data_2B284__fzgx_offset_0[];
extern u8 lbl_1_data_2B294__fzgx_offset_0[];
extern u8 lbl_1_data_2B2A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B474__fzgx_offset_0[];
extern u8 lbl_1_data_2B47C__fzgx_offset_0[];
extern u8 lbl_1_data_2B48C__fzgx_offset_0[];
extern u8 lbl_1_data_2B49C__fzgx_offset_0[];
extern u8 lbl_1_data_2B4AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4BC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B50C__fzgx_offset_0[];
extern u8 lbl_1_data_2B520__fzgx_offset_0[];
extern u8 lbl_1_data_2B530__fzgx_offset_0[];
extern u8 lbl_1_data_2B540__fzgx_offset_0[];
extern u8 lbl_1_data_2B550__fzgx_offset_0[];
extern u8 lbl_1_data_2B560__fzgx_offset_0[];
extern u8 lbl_1_data_2B574__fzgx_offset_0[];
extern u8 lbl_1_data_2B584__fzgx_offset_0[];
extern u8 lbl_1_data_2B594__fzgx_offset_0[];
extern u8 lbl_1_data_2B5A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5D4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5E4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B604__fzgx_offset_0[];
extern u8 lbl_1_data_2B614__fzgx_offset_0[];
extern u8 lbl_1_data_2B624__fzgx_offset_0[];
extern u8 lbl_1_data_2B634__fzgx_offset_0[];
extern u8 lbl_1_data_2B644__fzgx_offset_0[];
extern u8 lbl_1_data_2B654__fzgx_offset_0[];
extern u8 lbl_1_data_2B664__fzgx_offset_0[];
extern u8 lbl_1_data_2B678__fzgx_offset_0[];
extern u8 lbl_1_data_2B68C__fzgx_offset_0[];
extern u8 lbl_1_data_2B6A0__fzgx_offset_0[];
extern u8 lbl_1_data_2B6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B6C8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6E8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2B708__fzgx_offset_0[];
extern u8 lbl_1_data_2B718__fzgx_offset_0[];
extern u8 lbl_1_data_2B728__fzgx_offset_0[];
extern u8 lbl_1_data_2B738__fzgx_offset_0[];
extern u8 lbl_1_data_2B748__fzgx_offset_0[];
extern u8 lbl_1_data_2B758__fzgx_offset_0[];
extern u8 lbl_1_data_2B768__fzgx_offset_0[];
extern u8 lbl_1_data_2B77C__fzgx_offset_0[];
extern u8 lbl_1_data_2B790__fzgx_offset_0[];
extern u8 lbl_1_data_2B7A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B7B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B7CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B7E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B7F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B808__fzgx_offset_0[];
extern u8 lbl_1_data_2B81C__fzgx_offset_0[];
extern u8 lbl_1_data_2B830__fzgx_offset_0[];
extern u8 lbl_1_data_2B840__fzgx_offset_0[];
extern u8 lbl_1_data_2B850__fzgx_offset_0[];
extern u8 lbl_1_data_2B860__fzgx_offset_0[];
extern u8 lbl_1_data_2B870__fzgx_offset_0[];
extern u8 lbl_1_data_2B884__fzgx_offset_0[];
extern u8 lbl_1_data_2B894__fzgx_offset_0[];
extern u8 lbl_1_data_2B8A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B8EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B900__fzgx_offset_0[];
extern u8 lbl_1_data_2B914__fzgx_offset_0[];
extern u8 lbl_1_data_2B928__fzgx_offset_0[];
extern u8 lbl_1_data_2B93C__fzgx_offset_0[];
extern u8 lbl_1_data_2B948__fzgx_offset_0[];
extern u8 lbl_1_data_2B954__fzgx_offset_0[];
extern u8 lbl_1_data_2B960__fzgx_offset_0[];
extern u8 lbl_1_data_2B96C__fzgx_offset_0[];
extern u8 lbl_1_data_2B97C__fzgx_offset_0[];
extern u8 lbl_1_data_2B990__fzgx_offset_0[];
extern u8 lbl_1_data_2B9A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B9CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9F0__fzgx_offset_0[];
extern u8 lbl_1_data_2BA04__fzgx_offset_0[];
extern u8 lbl_1_data_2BA18__fzgx_offset_0[];
extern u8 lbl_1_data_2BA2C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA40__fzgx_offset_0[];
extern u8 lbl_1_data_2BA4C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA58__fzgx_offset_0[];
extern u8 lbl_1_data_2BA64__fzgx_offset_0[];
extern u8 lbl_1_data_2BA70__fzgx_offset_0[];
extern u8 lbl_1_data_2BA80__fzgx_offset_0[];
extern u8 lbl_1_data_2BA94__fzgx_offset_0[];
extern u8 lbl_1_data_2BAA8__fzgx_offset_0[];
extern u8 lbl_1_data_2BABC__fzgx_offset_0[];
extern u8 lbl_1_data_2BAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BAE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BAFC__fzgx_offset_0[];
extern u8 lbl_1_data_2BB10__fzgx_offset_0[];
extern u8 lbl_1_data_2BB24__fzgx_offset_0[];
extern u8 lbl_1_data_2BB38__fzgx_offset_0[];
extern u8 lbl_1_data_2BB48__fzgx_offset_0[];
extern u8 lbl_1_data_2BB58__fzgx_offset_0[];
extern u8 lbl_1_data_2BB68__fzgx_offset_0[];
extern u8 lbl_1_data_2BB78__fzgx_offset_0[];
extern u8 lbl_1_data_2BB88__fzgx_offset_0[];
extern u8 lbl_1_data_2BB9C__fzgx_offset_0[];
extern u8 lbl_1_data_2BBB0__fzgx_offset_0[];
extern u8 lbl_1_data_2BBC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BBD8__fzgx_offset_0[];
extern u8 lbl_1_data_2BBEC__fzgx_offset_0[];
extern u8 lbl_1_data_2BC00__fzgx_offset_0[];
extern u8 lbl_1_data_2BC14__fzgx_offset_0[];
extern u8 lbl_1_data_2BC28__fzgx_offset_0[];
extern u8 lbl_1_data_2BC3C__fzgx_offset_0[];
extern u8 lbl_1_data_2BC50__fzgx_offset_0[];
extern u8 lbl_1_data_2BC64__fzgx_offset_0[];
extern u8 lbl_1_data_2BC78__fzgx_offset_0[];
extern u8 lbl_1_data_2BC8C__fzgx_offset_0[];
extern u8 lbl_1_data_2BCA0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCB4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCDC__fzgx_offset_0[];
extern u8 lbl_1_data_2BCE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BCF4__fzgx_offset_0[];
extern u8 lbl_1_data_2BD00__fzgx_offset_0[];
extern u8 lbl_1_data_2BD10__fzgx_offset_0[];
extern u8 lbl_1_data_2BD20__fzgx_offset_0[];
extern u8 lbl_1_data_2BD30__fzgx_offset_0[];
extern u8 lbl_1_data_2BD40__fzgx_offset_0[];
extern u8 lbl_1_data_2C7BC__fzgx_offset_0[];
extern u8 lbl_1_data_2C7C0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E4__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E8__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F8__fzgx_offset_0[];
extern u8 lbl_1_data_2C804__fzgx_offset_0[];
extern u8 lbl_1_data_2C80C__fzgx_offset_0[];
extern u8 lbl_1_data_2C818__fzgx_offset_0[];
extern u8 lbl_1_data_2C824__fzgx_offset_0[];
extern u8 lbl_1_data_2C86C__fzgx_offset_0[];
extern u8 lbl_1_data_2C870__fzgx_offset_0[];
extern u8 lbl_1_data_2C890__fzgx_offset_0[];
extern u8 lbl_1_data_2C8B0__fzgx_offset_0[];
extern u8 lbl_1_data_2C8D0__fzgx_offset_0[];
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[20]; void *p_50[1]; u32 w_54[1]; void *p_58[1]; u32 w_5C[1]; void *p_60[1];
        u32 w_64[1]; void *p_68[1]; u32 w_6C[1]; void *p_70[1]; u32 w_74[31]; void *p_F0[1];
        u32 w_F4[1]; void *p_F8[1]; u32 w_FC[1]; void *p_100[1]; u32 w_104[1]; void *p_108[1];
        u32 w_10C[1]; void *p_110[1]; u32 w_114[1]; void *p_118[1]; u32 w_11C[1]; void *p_120[1];
        u32 w_124[1]; void *p_128[1]; u32 w_12C[1]; void *p_130[1]; u32 w_134[4]; void *p_144[1];
        u32 w_148[42]; void *p_1F0[1]; u32 w_1F4[1]; void *p_1F8[1]; u32 w_1FC[1]; void *p_200[1];
        u32 w_204[1]; void *p_208[1]; u32 w_20C[1]; void *p_210[1]; u32 w_214[1]; void *p_218[1];
        u32 w_21C[1]; void *p_220[1]; u32 w_224[1]; void *p_228[1]; u32 w_22C[1]; void *p_230[1];
        u32 w_234[1]; void *p_238[1]; u32 w_23C[1]; void *p_240[1]; u32 w_244[7]; void *p_260[1];
        u32 w_264[15]; void *p_2A0[1]; u32 w_2A4[1]; void *p_2A8[1]; u32 w_2AC[1]; void *p_2B0[1];
        u32 w_2B4[5]; void *p_2C8[1]; u32 w_2CC[1]; void *p_2D0[1]; u32 w_2D4[1]; void *p_2D8[1];
        u32 w_2DC[1]; void *p_2E0[1]; u32 w_2E4[1]; void *p_2E8[1]; u32 w_2EC[3]; void *p_2F8[1];
        u32 w_2FC[5]; void *p_310[1]; u32 w_314[19]; void *p_360[1]; u32 w_364[1]; void *p_368[1];
        u32 w_36C[1]; void *p_370[1]; u32 w_374[1]; void *p_378[1]; u32 w_37C[3]; void *p_388[1];
        u32 w_38C[1]; void *p_390[1]; u32 w_394[1]; void *p_398[1]; u32 w_39C[1]; void *p_3A0[1];
        u32 w_3A4[9]; void *p_3C8[1]; u32 w_3CC[5]; void *p_3E0[1]; u32 w_3E4[1]; void *p_3E8[1];
        u32 w_3EC[16]; void *p_42C[1]; u32 w_430[1]; void *p_434[1]; u32 w_438[1]; void *p_43C[1];
        u32 w_440[7]; void *p_45C[1]; u32 w_460[25]; void *p_4C4[1]; u32 w_4C8[1]; void *p_4CC[1];
        u32 w_4D0[1]; void *p_4D4[1]; u32 w_4D8[1]; void *p_4DC[1]; u32 w_4E0[1]; void *p_4E4[1];
        u32 w_4E8[1]; void *p_4EC[1]; u32 w_4F0[1]; void *p_4F4[1]; u32 w_4F8[1]; void *p_4FC[1];
        u32 w_500[1]; void *p_504[1]; u32 w_508[6]; void *p_520[1]; u32 w_524[19]; void *p_570[1];
        u32 w_574[1]; void *p_578[1]; u32 w_57C[1]; void *p_580[1]; u32 w_584[1]; void *p_588[1];
        u32 w_58C[1]; void *p_590[1]; u32 w_594[1]; void *p_598[1]; u32 w_59C[7]; void *p_5B8[1];
        u32 w_5BC[18]; void *p_604[1]; u32 w_608[1]; void *p_60C[1]; u32 w_610[1]; void *p_614[1];
        u32 w_618[1]; void *p_61C[1]; u32 w_620[1]; void *p_624[1]; u32 w_628[36]; void *p_6B8[1];
        u32 w_6BC[1]; void *p_6C0[1]; u32 w_6C4[1]; void *p_6C8[1]; u32 w_6CC[1]; void *p_6D0[1];
        u32 w_6D4[1]; void *p_6D8[1]; u32 w_6DC[1]; void *p_6E0[1]; u32 w_6E4[1]; void *p_6E8[1];
        u32 w_6EC[1]; void *p_6F0[1]; u32 w_6F4[1]; void *p_6F8[1]; u32 w_6FC[1]; void *p_700[1];
        u32 w_704[1]; void *p_708[1]; u32 w_70C[5];
    } r;
    u32 w[456]; u8 v[0x720];
} fzgx_pool_init_lbl_1_data_2A0C0 = {{
    {0x4F43455F, 0x4C494748, 0x544D4150, 0x5F410000, 0x4F43455F, 0x57415645, 0x5F504154, 0x5F420000,
    0x4F43455F, 0x4E414D49, 0x5F000000, 0x4F434E5F, 0x504F4F4C, 0x0, 0x42494742, 0x4C55455F,
    0x52454E5A, 0x5F465245, 0x41303100, 0x1}, {lbl_1_data_2A0C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A0D0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A0E0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0F8__fzgx_offset_0}, {0x3, 0x0, 0x5F6C746D,
    0x70000000, 0x5F6C746D, 0x70320000, 0x4F43455F, 0x43415343, 0x4144455F, 0x0, 0x4F43455F,
    0x4332375F, 0x43415343, 0x41444500, 0x43554245, 0x5F474154, 0x455F415F, 0x4C4F4400, 0x43554245,
    0x5F425F41, 0x5F4C4F44, 0x0, 0x43554245, 0x5F445F41, 0x5F4C4F44, 0x0, 0x42494742,
    0x4C55455F, 0x53554E30, 0x31000000, 0x2}, {lbl_1_data_2A13C__fzgx_offset_0}, {0x2}, {lbl_1_data_2A144__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A14C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A15C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A16C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A17C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A18C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A19C__fzgx_offset_0}, {0x3, 0x0, 0x5F5F5F00,
    0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3, 0x0, 0x5041544C, 0x414D505F, 0x41000000, 0x5041544C,
    0x414D505F, 0x42000000, 0x5041544C, 0x414D505F, 0x43000000, 0x5041544C, 0x414D505F, 0x44000000,
    0x424E535F, 0x534B595F, 0x4B554D4F, 0x5F000000, 0x4C49475F, 0x47524F55, 0x4E445F41, 0x0,
    0x4330385F, 0x5241494E, 0x524F4144, 0x0, 0x4330395F, 0x5241494E, 0x524F4144, 0x0,
    0x4332335F, 0x5241494E, 0x524F4144, 0x0, 0x4333345F, 0x5241494E, 0x524F4144, 0x0,
    0x52455041, 0x4952504F, 0x494E5400, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x0}, {lbl_1_data_2A240__fzgx_offset_0}, {0x0}, {lbl_1_data_2A250__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A260__fzgx_offset_0}, {0x0}, {lbl_1_data_2A270__fzgx_offset_0}, {0x0}, {lbl_1_data_2A280__fzgx_offset_0}, {0x0}, {lbl_1_data_2A290__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A2A0__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x464C4147, 0x0, 0x0},
    {lbl_1_data_2A314__fzgx_offset_0}, {0x3, 0x0, 0x464F525F, 0x4546465F, 0x48413031, 0x0, 0x464F525F,
    0x52454E5A, 0x5F465245, 0x41000000, 0x464F525F, 0x4546465F, 0x47524E4C, 0x49470000, 0x1},
    {lbl_1_data_2A32C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A33C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A34C__fzgx_offset_0}, {0x3, 0x0, 0x464F525F,
    0x53554E00, 0x0}, {lbl_1_data_2A37C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3,
    0x0, 0x535F5348, 0x49500000, 0x0}, {lbl_1_data_2A3C4__fzgx_offset_0}, {0x3, 0x0, 0x53414E5F,
    0x57415645, 0x5F504154, 0x5F4D0000, 0x53414E5F, 0x57415645, 0x5F504154, 0x5F530000, 0x474F524F,
    0x46524147, 0x5F767478, 0x0, 0x474F524F, 0x46524147, 0x325F7674, 0x78000000, 0x1},
    {lbl_1_data_2A3DC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3EC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3FC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A40C__fzgx_offset_0}, {0x3,
    0x0, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x3, 0x0, 0x44494345,
    0x0, 0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x434F494E, 0x0, 0x0},
    {lbl_1_data_2A494__fzgx_offset_0}, {0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x4D45545F, 0x434F4D45, 0x54303200,
    0x4546465F, 0x524F434B, 0x46495245, 0x5F415F52, 0x32533100, 0x4546465F, 0x524F434B, 0x46495245,
    0x5F425F52, 0x32533100, 0x1}, {lbl_1_data_2A4B4__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4D4__fzgx_offset_0},
    {0x3, 0x0, 0x4D45545F, 0x42494753, 0x54415230, 0x31000000, 0x0}, {lbl_1_data_2A508__fzgx_offset_0},
    {0x3, 0x0, 0x3, 0x0, 0x454C565F, 0x544F5000, 0x454C565F, 0x434F4C4F,
    0x4E590000, 0x454C565F, 0x544F5745, 0x52424153, 0x4530315F, 0x415F4C4F, 0x44000000, 0x454C565F,
    0x43415247, 0x4F30315F, 0x415F4C4F, 0x44000000, 0x454C565F, 0x424F5830, 0x315F415F, 0x4C4F4400,
    0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A530__fzgx_offset_0}, {0x0}, {lbl_1_data_2A538__fzgx_offset_0}, {0x0}, {lbl_1_data_2A544__fzgx_offset_0}, {0x0}, {lbl_1_data_2A55C__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A570__fzgx_offset_0}, {0x3, 0x0, 0x57494E44, 0x4F573031, 0x0, 0x0},
    {lbl_1_data_2A5D0__fzgx_offset_0}, {0x3, 0x0, 0x53454152, 0x43483031, 0x0, 0x53454152, 0x43485F41,
    0x524D3031, 0x0, 0x53454152, 0x43485F41, 0x524D3032, 0x0, 0x5343414D, 0x504F494E,
    0x54303100, 0x464C4153, 0x48303100, 0x0}, {lbl_1_data_2A5D0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A5EC__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A5F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A608__fzgx_offset_0}, {0x0}, {lbl_1_data_2A618__fzgx_offset_0}, {0x0}, {lbl_1_data_2A624__fzgx_offset_0}, {0x3,
    0x0, 0x3, 0x0, 0x43554245, 0x0, 0x0}, {lbl_1_data_2A66C__fzgx_offset_0}, {0x3,
    0x0, 0x4654565F, 0x4C4F474F, 0x0, 0x4654565F, 0x52494E47, 0x0, 0x4654565F,
    0x52494E47, 0x5F460000, 0x4654565F, 0x45415254, 0x48000000, 0x4654565F, 0x52494E47, 0x5F540000,
    0x0}, {lbl_1_data_2A684__fzgx_offset_0}, {0x1}, {lbl_1_data_2A690__fzgx_offset_0}, {0x1}, {lbl_1_data_2A69C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A6A8__fzgx_offset_0},
    {0x1}, {lbl_1_data_2A6B4__fzgx_offset_0}, {0x3, 0x0, 0x43415244, 0x49535000, 0x47414C44, 0x49535000,
    0x57494E4E, 0x45523031, 0x0, 0x57494E4E, 0x45523032, 0x0, 0x57494E4E, 0x45523033,
    0x0, 0x57494E4E, 0x45523034, 0x0, 0x48594F55, 0x53594F55, 0x53504F54, 0x0,
    0x48594F55, 0x53594F55, 0x0, 0x4D55545F, 0x47524F55, 0x4E440000, 0x4D55545F, 0x53544152,
    0x53000000, 0x4D55545F, 0x43495459, 0x5F4C4947, 0x48545300, 0x0}, {lbl_1_data_2A6F0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A6F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A700__fzgx_offset_0}, {0x0}, {lbl_1_data_2A70C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A718__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A724__fzgx_offset_0}, {0x0}, {lbl_1_data_2A730__fzgx_offset_0}, {0x0}, {lbl_1_data_2A740__fzgx_offset_0}, {0x0}, {lbl_1_data_2A74C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A758__fzgx_offset_0}, {0x0}, {lbl_1_data_2A764__fzgx_offset_0}, {0x3, 0x0, 0x0, 0x0, 0x0}
}};
#ifdef __MWERKS__
static union { u32 w[31]; fn_1_9AABC_state v; } fzgx_pool_init_fzgx_burner_state = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    FZGX_BE32_WORD(0x8080), FZGX_BE32_WORD(0x80000000), 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0
}};
#else
/* retail lbl_1_data_2A7E0 itself: the stage work block (unk_3C) and the rest are read by every bg_*.c */
#define fzgx_pool_init_fzgx_burner_state (*(union { fn_1_9AABC_state v; } *)&lbl_1_data_2A7E0)
#endif
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[31]; void *p_7C[42]; u32 w_124[41]; void *p_1C8[21]; u32 w_21C[55]; void *p_2F8[21];
        u32 w_34C[1];
    } r;
    u32 w[212]; u8 v[0xAEC - 0x79C];
} fzgx_pool_init_fzgx_burner_pad79C = {{
    {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}, {lbl_1_data_1E968__fzgx_offset_0,
    lbl_1_data_1E974__fzgx_offset_0, lbl_1_data_1E980__fzgx_offset_0, lbl_1_data_1E98C__fzgx_offset_0, lbl_1_data_1E998__fzgx_offset_0, lbl_1_data_1E9A4__fzgx_offset_0, lbl_1_data_1E9B0__fzgx_offset_0, lbl_1_data_1E9BC__fzgx_offset_0, lbl_1_data_1E9C8__fzgx_offset_0,
    lbl_1_data_1E9D4__fzgx_offset_0, lbl_1_data_1E9E0__fzgx_offset_0, lbl_1_data_1E9EC__fzgx_offset_0, lbl_1_data_1E9F8__fzgx_offset_0, lbl_1_data_1EA04__fzgx_offset_0, lbl_1_data_1EA10__fzgx_offset_0, lbl_1_data_1EA1C__fzgx_offset_0, lbl_1_data_1EA34__fzgx_offset_0,
    lbl_1_data_1EA40__fzgx_offset_0, lbl_1_data_1EA4C__fzgx_offset_0, lbl_1_data_1EA58__fzgx_offset_0, lbl_1_data_1EA64__fzgx_offset_0, lbl_1_data_1ED48__fzgx_offset_0, lbl_1_data_1ED54__fzgx_offset_0, lbl_1_data_1ED60__fzgx_offset_0, lbl_1_data_1ED6C__fzgx_offset_0,
    lbl_1_data_1ED78__fzgx_offset_0, lbl_1_data_1ED84__fzgx_offset_0, lbl_1_data_1ED90__fzgx_offset_0, lbl_1_data_1ED9C__fzgx_offset_0, lbl_1_data_1EDA8__fzgx_offset_0, lbl_1_data_1EDB4__fzgx_offset_0, lbl_1_data_1EDC0__fzgx_offset_0, lbl_1_data_1EDCC__fzgx_offset_0,
    lbl_1_data_1EDD8__fzgx_offset_0, lbl_1_data_1EDE4__fzgx_offset_0, lbl_1_data_1EDF0__fzgx_offset_0, lbl_1_data_1EDFC__fzgx_offset_0, lbl_1_data_1EE08__fzgx_offset_0, lbl_1_data_1EE14__fzgx_offset_0, lbl_1_data_1EE20__fzgx_offset_0, lbl_1_data_1EE2C__fzgx_offset_0,
    lbl_1_data_1EE38__fzgx_offset_0}, {0x4E554C4C, 0x0, 0x4D555445, 0x20434954, 0x59000000, 0x504F5254, 0x20544F57,
    0x4E000000, 0x42494720, 0x424C5545, 0x0, 0x4C494748, 0x544E494E, 0x47000000, 0x53414E44,
    0x204F4345, 0x414E0000, 0x47524545, 0x4E20504C, 0x414E5400, 0x46495245, 0x20464945, 0x4C440000,
    0x43415349, 0x4E4F2050, 0x414C4143, 0x45000000, 0x4F555445, 0x52205350, 0x41434500, 0x4145524F,
    0x504F4C49, 0x53000000, 0x434F534D, 0x4F205445, 0x524D494E, 0x414C0000, 0x5048414E, 0x544F4D20,
    0x524F4144, 0x0}, {lbl_1_data_2A980__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A9A0__fzgx_offset_0, lbl_1_data_2A9A0__fzgx_offset_0,
    lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9C4__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0, lbl_1_data_2A9DC__fzgx_offset_0,
    lbl_1_data_2A9EC__fzgx_offset_0, lbl_1_data_2A9F8__fzgx_offset_0, lbl_1_data_2AA04__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2AA14__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0}, {0x0,
    0x837E8385, 0x815B8367, 0x20835683, 0x65834200, 0x837C815B, 0x83672083, 0x5E834583, 0x93000000, /* fzgx-allow: A1 retail data bytes */
    0x83728362, 0x834F2083, 0x75838B81, 0x5B000000, 0x83898343, 0x8367836A, 0x8393834F, 0x0,
    0x83548393, 0x83682083, 0x49815B83, 0x56838383, 0x93000000, 0x834F838A, 0x815B8393, 0x20837683, /* fzgx-allow: A1 retail data bytes */
    0x89839383, 0x67000000, 0x83748340, 0x83438341, 0x20837483, 0x42815B83, 0x8B836800, 0x834A8357,
    0x836D2083, 0x70838C83, 0x58000000, 0x83418345, 0x835E815B, 0x20835883, 0x79815B83, 0x58000000,
    0x83478341, 0x838D837C, 0x838A8358, 0x0, 0x83528358, 0x83822083, 0x5E815B83, 0x7E836983,
    0x8B000000, 0x83748340, 0x83938367, 0x83802083, 0x8D815B83, 0x68000000}, {lbl_1_data_2A980__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0,
    lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AABC__fzgx_offset_0, lbl_1_data_2AABC__fzgx_offset_0,
    lbl_1_data_2AAD0__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAF8__fzgx_offset_0, lbl_1_data_2AB08__fzgx_offset_0, lbl_1_data_2AB1C__fzgx_offset_0, lbl_1_data_2AB2C__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0,
    lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AB40__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0}, {0x0}
}};
static union { fn_1_9AABC_mode v[0x16]; struct { u32 w_0[9]; void *p_24[180]; u32 w_2F4[9]; } r; u32 w[198]; } fzgx_pool_init_fzgx_burner_modes = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0},
    {(void (*)(void))fn_1_1013C0__fzgx_offset_0, {fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0}, (void (*)(void))fn_1_101424__fzgx_offset_0, {fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0}, (FilterCallback)fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0},
    {(void (*)(void))fn_1_DAD68__fzgx_offset_0, {fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0}, (void (*)(void))fn_1_DAEF8__fzgx_offset_0, {fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0}, (FilterCallback)fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0},
    {(void (*)(void))fn_1_DAD68__fzgx_offset_0, {fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0}, (void (*)(void))fn_1_DAEF8__fzgx_offset_0, {fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0}, (FilterCallback)fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0},
    {(void (*)(void))fn_1_DA7B8__fzgx_offset_0, {fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0}, (void (*)(void))fn_1_DAA58__fzgx_offset_0, {fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0}, (FilterCallback)fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0},
    {(void (*)(void))fn_1_DA7B8__fzgx_offset_0, {fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0}, (void (*)(void))fn_1_DAA58__fzgx_offset_0, {fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0}, (FilterCallback)fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0},
    {(void (*)(void))fn_1_D3C00__fzgx_offset_0, {fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0}, (void (*)(void))fn_1_D3DDC__fzgx_offset_0, {fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0}, (FilterCallback)fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0},
    {(void (*)(void))fn_1_D3C00__fzgx_offset_0, {fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0}, (void (*)(void))fn_1_D3DDC__fzgx_offset_0, {fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0}, (FilterCallback)fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0},
    {(void (*)(void))fn_1_D720C__fzgx_offset_0, {fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0}, (void (*)(void))fn_1_D75CC__fzgx_offset_0, {fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0}, (FilterCallback)fn_1_D8F4C__fzgx_offset_0, fn_1_D8FC4__fzgx_offset_0},
    {(void (*)(void))fn_1_D720C__fzgx_offset_0, {fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0}, (void (*)(void))fn_1_D75CC__fzgx_offset_0, {fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0}, (FilterCallback)fn_1_D8F4C__fzgx_offset_0, fn_1_D8FC4__fzgx_offset_0},
    {(void (*)(void))fn_1_DC204__fzgx_offset_0, {fn_1_DC208__fzgx_offset_0, fn_1_DC264__fzgx_offset_0, fn_1_DC268__fzgx_offset_0}, (void (*)(void))fn_1_DC2F8__fzgx_offset_0, {fn_1_DC33C__fzgx_offset_0, fn_1_DC3A0__fzgx_offset_0}, (FilterCallback)fn_1_DCB9C__fzgx_offset_0, fn_1_DCBF4__fzgx_offset_0},
    {(void (*)(void))fn_1_F5AAC__fzgx_offset_0, {fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0}, (void (*)(void))fn_1_F5B38__fzgx_offset_0, {fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0}, (FilterCallback)fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0},
    {(void (*)(void))fn_1_F5AAC__fzgx_offset_0, {fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0}, (void (*)(void))fn_1_F5B38__fzgx_offset_0, {fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0}, (FilterCallback)fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0},
    {(void (*)(void))fn_1_FA6C0__fzgx_offset_0, {fn_1_FA75C__fzgx_offset_0, fn_1_FA82C__fzgx_offset_0, fn_1_FA830__fzgx_offset_0}, (void (*)(void))fn_1_FA854__fzgx_offset_0, {fn_1_FA878__fzgx_offset_0, fn_1_FA898__fzgx_offset_0}, (FilterCallback)fn_1_FB770__fzgx_offset_0, fn_1_FB798__fzgx_offset_0},
    {(void (*)(void))fn_1_FE5E0__fzgx_offset_0, {fn_1_FE5E4__fzgx_offset_0, fn_1_FE640__fzgx_offset_0, fn_1_FE644__fzgx_offset_0}, (void (*)(void))fn_1_FE780__fzgx_offset_0, {fn_1_FE784__fzgx_offset_0, fn_1_FE7D4__fzgx_offset_0}, (FilterCallback)fn_1_101348__fzgx_offset_0, fn_1_1013A0__fzgx_offset_0},
    {(void (*)(void))fn_1_153988__fzgx_offset_0, {fn_1_15398C__fzgx_offset_0, fn_1_1539D0__fzgx_offset_0, fn_1_153A28__fzgx_offset_0}, (void (*)(void))fn_1_153AAC__fzgx_offset_0, {fn_1_153AB0__fzgx_offset_0, fn_1_153AF4__fzgx_offset_0}, (FilterCallback)fn_1_1543E8__fzgx_offset_0, fn_1_154410__fzgx_offset_0},
    {(void (*)(void))fn_1_150500__fzgx_offset_0, {fn_1_150518__fzgx_offset_0, fn_1_150570__fzgx_offset_0, fn_1_1505B4__fzgx_offset_0}, (void (*)(void))fn_1_150574__fzgx_offset_0, {fn_1_150608__fzgx_offset_0, fn_1_150650__fzgx_offset_0}, (FilterCallback)fn_1_151764__fzgx_offset_0, fn_1_15176C__fzgx_offset_0},
    {(void (*)(void))fn_1_1013C0__fzgx_offset_0, {fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0}, (void (*)(void))fn_1_101424__fzgx_offset_0, {fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0}, (FilterCallback)fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0},
    {(void (*)(void))fn_1_1013C0__fzgx_offset_0, {fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0}, (void (*)(void))fn_1_101424__fzgx_offset_0, {fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0}, (FilterCallback)fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0},
    {(void (*)(void))fn_1_1586A8__fzgx_offset_0, {fn_1_1586AC__fzgx_offset_0, fn_1_158980__fzgx_offset_0, fn_1_158984__fzgx_offset_0}, (void (*)(void))fn_1_15903C__fzgx_offset_0, {fn_1_159040__fzgx_offset_0, fn_1_159060__fzgx_offset_0}, (FilterCallback)fn_1_159064__fzgx_offset_0, fn_1_15906C__fzgx_offset_0},
    {(void (*)(void))fn_1_15B428__fzgx_offset_0, {fn_1_15B42C__fzgx_offset_0, fn_1_15B4F8__fzgx_offset_0, fn_1_15B4FC__fzgx_offset_0}, (void (*)(void))fn_1_15B51C__fzgx_offset_0, {fn_1_15B520__fzgx_offset_0, fn_1_15B540__fzgx_offset_0}, (FilterCallback)fn_1_15B698__fzgx_offset_0, fn_1_15B70C__fzgx_offset_0},
    {0}
}};
static union { u8 v[0xEB4 - 0xE04]; u32 w[44]; } fzgx_pool_init_fzgx_burner_padE04 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x62, 0x67, 0x5F, 0x6D, 0x75, 0x74, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x70, 0x6F, 0x72, 0x00, 0x00,
    0x62, 0x67, 0x5F, 0x70, 0x6F, 0x72, 0x5F, 0x73, 0x00, 0x00, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x62,
    0x69, 0x67, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x62, 0x69, 0x67, 0x5F, 0x73, 0x00, 0x00, 0x00, 0x00,
    0x62, 0x67, 0x5F, 0x6C, 0x69, 0x67, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x73, 0x61, 0x6E, 0x00, 0x00,
    0x62, 0x67, 0x5F, 0x73, 0x61, 0x6E, 0x5F, 0x73, 0x00, 0x00, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x66,
    0x6F, 0x72, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x66, 0x69, 0x72, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x66,
    0x69, 0x72, 0x5F, 0x73, 0x00, 0x00, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x63, 0x61, 0x73, 0x00, 0x00,
    0x62, 0x67, 0x5F, 0x6D, 0x65, 0x74, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x74, 0x6F, 0x77, 0x00, 0x00,
    0x62, 0x67, 0x5F, 0x65, 0x6C, 0x65, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x63, 0x6F, 0x6D, 0x00, 0x00,
    0x62, 0x67, 0x5F, 0x63, 0x6F, 0x6D, 0x5F, 0x73, 0x00, 0x00, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x72,
    0x61, 0x69, 0x00, 0x00, 0x62, 0x67, 0x5F, 0x77, 0x69, 0x6E, 0x5F, 0x67, 0x78
}};
static union { struct { u32 w_0[1]; void *p_4[20]; u32 w_54[1]; } r; u32 w[22]; void *v[0x16]; } fzgx_pool_init_fzgx_burner_entries = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0}, {lbl_1_data_2AEC4__fzgx_offset_0, lbl_1_data_2AECC__fzgx_offset_0, lbl_1_data_2AED4__fzgx_offset_0, lbl_1_data_2AEE0__fzgx_offset_0, lbl_1_data_2AEE8__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0,
    lbl_1_data_2AEFC__fzgx_offset_0, lbl_1_data_2AF04__fzgx_offset_0, lbl_1_data_2AF10__fzgx_offset_0, lbl_1_data_2AF18__fzgx_offset_0, lbl_1_data_2AF20__fzgx_offset_0, lbl_1_data_2AF2C__fzgx_offset_0, lbl_1_data_2AF34__fzgx_offset_0, lbl_1_data_2AF3C__fzgx_offset_0,
    lbl_1_data_2AF44__fzgx_offset_0, lbl_1_data_2AF4C__fzgx_offset_0, lbl_1_data_2AF54__fzgx_offset_0, lbl_1_data_2AF60__fzgx_offset_0, lbl_1_data_2AF68__fzgx_offset_0}, {0x0}
}};
/* Retail sizes of the per-stage objects behind lbl_1_data_2A7E0.unk_3C (the table below). Their
   members widen with pointers, so with wider pointers the size is that of the type each stage
   stores there: burner_work_size() names it per stage index. */
#if FZGX_RETAIL_LAYOUT
#define BURNER_WORK_SIZE(index, size) (size)
#else
extern const u32 fzgx_stage_size_cas;   /* bg_cas.c: BgCasWork */
extern const u32 fzgx_stage_size_tow;   /* bg_tow.c: BgTowWork */
extern const u32 fzgx_stage_size_spline;  /* spline.c: SplineEffect */
extern const u32 fzgx_stage_size_rai;   /* ranking_c.c: RankingWork */
static u32 burner_work_size(s32 index) {
    switch (index) {
    case 1: case 17: case 18:  /* fn_1_1013C4 and fn_1_101454 write only BgCasDWork::unk_0 */
        return sizeof(u32);
    case 2: case 3: return sizeof(BgSanCWork);
    case 4: case 5: return sizeof(BgSanBWork);
    case 6: case 7: return sizeof(SceneLightState);
    case 8: case 9: return sizeof(BgSanWork);
    case 10: return sizeof(BgSanDWork);
    case 11: case 12: return fzgx_stage_size_spline;
    case 13: return fzgx_stage_size_cas;
    case 14: return sizeof(BgCasDWork);
    case 15: return fzgx_stage_size_tow;
    case 16: return sizeof(SelStaticDispWork);
    case 19: return fzgx_stage_size_rai;
    case 20: return sizeof(StageObject);
    default: return 0;
    }
}
#define BURNER_WORK_SIZE(index, size) burner_work_size(index)
#endif
static union { u32 w[22]; u32 v[0x16]; } fzgx_pool_init_fzgx_burner_work_sizes = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x4, 0x202C0, 0x202C0, 0x18B0, 0x18B0, 0xFD80, 0xFD80,
    0x1C60, 0x1C60, 0x226C, 0x764, 0x764, 0x174, 0x1B1E8, 0x1704,
    0x2748, 0x4, 0x4, 0x157CC, 0x128, 0x0
}};
static union { struct { u32 w_0[1]; void *p_4[20]; u32 w_54[1]; } r; u32 w[22]; void *v[0x16]; } fzgx_pool_init_fzgx_burner_filters = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0}, {lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0,
    lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A35C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A484__fzgx_offset_0, lbl_1_data_2A4E8__fzgx_offset_0, lbl_1_data_2A5DC__fzgx_offset_0,
    lbl_1_data_2A528__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A664__fzgx_offset_0, lbl_1_data_2A6C0__fzgx_offset_0}, {0x0}
}};
static union { struct { u32 w_0[1]; void *p_4[20]; u32 w_54[1]; } r; u32 w[22]; u32 v[0x16]; } fzgx_pool_init_fzgx_burner_padFBC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0}, {lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0,
    lbl_1_data_2A444__fzgx_offset_0, lbl_1_data_2A444__fzgx_offset_0, lbl_1_data_2A384__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A49C__fzgx_offset_0, lbl_1_data_2A518__fzgx_offset_0, lbl_1_data_2A62C__fzgx_offset_0,
    lbl_1_data_2A580__fzgx_offset_0, lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A674__fzgx_offset_0, lbl_1_data_2A774__fzgx_offset_0}, {0x0}
}};
static union { u8 v[0x70]; u32 w[28]; } fzgx_pool_init_fzgx_burner_indices = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x08, 0x01, 0x01, 0x01, 0x01, 0x0F, 0x02, 0x02, 0x06, 0x06, 0x0A, 0x0A, 0x06, 0x02, 0x04, 0x0B,
    0x0D, 0x0B, 0x0B, 0x0E, 0x0E, 0x0F, 0x10, 0x06, 0x10, 0x08, 0x08, 0x04, 0x13, 0x0D, 0x08, 0x0F,
    0x0E, 0x02, 0x06, 0x0A, 0x11, 0x12, 0x09, 0x0D, 0x05, 0x07, 0x03, 0x01, 0x0C, 0x13, 0x00, 0x00,
    0x00, 0x14, 0x14
}};
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[93]; void *p_174[111]; u32 w_330[568]; void *p_C10[666]; u32 w_1678[29]; void *p_16EC[1];
        u32 w_16F0[1]; void *p_16F4[2]; u32 w_16FC[1]; void *p_1700[2]; u32 w_1708[1]; void *p_170C[2];
        u32 w_1714[1]; void *p_1718[2]; u32 w_1720[1]; void *p_1724[1]; u32 w_1728[2]; void *p_1730[1];
        u32 w_1734[4]; void *p_1744[1]; u32 w_1748[2]; void *p_1750[1]; u32 w_1754[4]; void *p_1764[1];
        u32 w_1768[2]; void *p_1770[1]; u32 w_1774[4]; void *p_1784[1]; u32 w_1788[2]; void *p_1790[1];
        u32 w_1794[3]; void *p_17A0[1]; u32 w_17A4[4]; void *p_17B4[1]; u32 w_17B8[153];
    } r;
    u32 w[1671]; u8 v[0x2AA0 - 0x1084];
} fzgx_pool_init_fzgx_burner_pad1084 = {{
    {0x10202, 0x3030404, 0x5050607, 0x708090A, 0xB0C0C0D, 0x1000000, 0x2D2D2D00, 0x54776973,
    0x7420526F, 0x61640000, 0x53657269, 0x616C2047, 0x61707300, 0x4D756C74, 0x69706C65, 0x78000000,
    0x4165726F, 0x20446976, 0x65000000, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x48616C66, 0x20506970,
    0x65000000, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x4D6F6269, 0x75732052, 0x696E6700,
    0x4C6F6E67, 0x20506970, 0x65000000, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x43796C69,
    0x6E646572, 0x204B6E6F, 0x74000000, 0x53706C69, 0x74204F76, 0x616C0000, 0x556E6475, 0x6C617469,
    0x6F6E0000, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x54726964, 0x656E7400, 0x4C617465,
    0x72616C20, 0x53686966, 0x74000000, 0x53757266, 0x61636520, 0x536C6964, 0x65000000, 0x4F726465,
    0x616C0000, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x446F7562, 0x6C652042, 0x72616E63,
    0x68657300, 0x53637265, 0x77204472, 0x69766500, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000,
    0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x5468756E, 0x64657220, 0x526F6164, 0x0,
    0x53706972, 0x616C0000, 0x536F6E69, 0x63204F76, 0x616C0000}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B16C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0, lbl_1_data_2B1A8__fzgx_offset_0,
    lbl_1_data_2B1B8__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0, lbl_1_data_2B230__fzgx_offset_0,
    lbl_1_data_2B240__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0, lbl_1_data_2B294__fzgx_offset_0,
    lbl_1_data_2B2A4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0}, {0x96A292E8, 0x0, 0x47455220, 0x54776973,
    0x7420526F, 0x61640000, 0x46524520, 0x54776973, 0x7420526F, 0x61640000, 0x53504120, 0x54776973,
    0x7420526F, 0x61640000, 0x49544120, 0x54776973, 0x7420526F, 0x61640000, 0x83638343, 0x83588367,
    0x838D815B, 0x83680000, 0x47455220, 0x53657269, 0x616C2047, 0x61707300, 0x46524520, 0x53657269,
    0x616C2047, 0x61707300, 0x53504120, 0x53657269, 0x616C2047, 0x61707300, 0x49544120, 0x53657269,
    0x616C2047, 0x61707300, 0x8356838A, 0x8341838B, 0x834D8383, 0x83628376, 0x0, 0x47455220,
    0x4D756C74, 0x69706C65, 0x78000000, 0x46524520, 0x4D756C74, 0x69706C65, 0x78000000, 0x53504120,
    0x4D756C74, 0x69706C65, 0x78000000, 0x49544120, 0x4D756C74, 0x69706C65, 0x78000000, 0x837D838B,
    0x83608376, 0x838C8362, 0x834E8358, 0x0, 0x47455220, 0x4165726F, 0x20446976, 0x65000000,
    0x46524520, 0x4165726F, 0x20446976, 0x65000000, 0x53504120, 0x4165726F, 0x20446976, 0x65000000,
    0x49544120, 0x4165726F, 0x20446976, 0x65000000, 0x83478341, 0x838D835F, 0x83438375, 0x0,
    0x47455220, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x46524520, 0x4C6F6F70, 0x2043726F, 0x73730000,
    0x53504120, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x49544120, 0x4C6F6F70, 0x2043726F, 0x73730000,
    0x838B815B, 0x8376834E, 0x838D8358, 0x0, 0x47455220, 0x48616C66, 0x20506970, 0x65000000,
    0x46524520, 0x48616C66, 0x20506970, 0x65000000, 0x53504120, 0x48616C66, 0x20506970, 0x65000000,
    0x49544120, 0x48616C66, 0x20506970, 0x65000000, 0x836E815B, 0x83748370, 0x83438376, 0x0,
    0x47455220, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x46524520, 0x496E7465, 0x72736563,
    0x74696F6E, 0x0, 0x53504120, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x49544120,
    0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x83438393, 0x835E815B, 0x835A834E, 0x83568387,
    0x83930000, 0x47455220, 0x4D6F6269, 0x75732052, 0x696E6700, 0x46524520, 0x4D6F6269, 0x75732052,
    0x696E6700, 0x53504120, 0x4D6F6269, 0x75732052, 0x696E6700, 0x49544120, 0x4D6F6269, 0x75732052,
    0x696E6700, 0x83818372, 0x83458358, 0x838A8393, 0x834F0000, 0x47455220, 0x4C6F6E67, 0x20506970,
    0x65000000, 0x46524520, 0x4C6F6E67, 0x20506970, 0x65000000, 0x53504120, 0x4C6F6E67, 0x20506970,
    0x65000000, 0x49544120, 0x4C6F6E67, 0x20506970, 0x65000000, 0x838D8393, 0x834F8370, 0x83438376,
    0x0, 0x47455220, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x46524520, 0x44726966,
    0x74204869, 0x67687761, 0x79000000, 0x53504120, 0x44726966, 0x74204869, 0x67687761, 0x79000000,
    0x49544120, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x8368838A, 0x83748367, 0x836E8343,
    0x83458346, 0x83430000, 0x47455220, 0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x46524520,
    0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x53504120, 0x43796C69, 0x6E646572, 0x204B6E6F,
    0x74000000, 0x49544120, 0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x8356838A, 0x8393835F,
    0x815B836D, 0x83628367, 0x0, 0x47455220, 0x53706C69, 0x74204F76, 0x616C0000, 0x46524520, /* fzgx-allow: A1 retail data bytes */
    0x53706C69, 0x74204F76, 0x616C0000, 0x53504120, 0x53706C69, 0x74204F76, 0x616C0000, 0x49544120,
    0x53706C69, 0x74206F76, 0x616C0000, 0x83588376, 0x838A8362, 0x83678349, 0x815B836F, 0x838B0000, /* fzgx-allow: A1 retail data bytes */
    0x47455220, 0x556E6475, 0x6C617469, 0x6F6E0000, 0x46524520, 0x556E6475, 0x6C617469, 0x6F6E0000,
    0x53504120, 0x556E6475, 0x6C617469, 0x6F6E0000, 0x49544120, 0x556E6475, 0x6C617469, 0x6F6E0000,
    0x83418393, 0x83668385, 0x838C815B, 0x83568387, 0x83930000, 0x47455220, 0x44726167, 0x6F6E2053,
    0x6C6F7065, 0x0, 0x46524520, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x53504120,
    0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x49544120, 0x44726167, 0x6F6E2053, 0x6C6F7065,
    0x0, 0x83688389, 0x83538393, 0x8358838D, 0x815B8376, 0x0, 0x47455220, 0x54726964, /* fzgx-allow: A1 retail data bytes */
    0x656E7400, 0x46524520, 0x54726964, 0x656E7400, 0x53504120, 0x54726964, 0x656E7400, 0x49544120,
    0x54726964, 0x656E7400, 0x83678389, 0x83438366, 0x83938367, 0x0, 0x47455220, 0x4C617465,
    0x72616C20, 0x53686966, 0x74000000, 0x46524520, 0x4C617465, 0x72616C20, 0x53686966, 0x74000000,
    0x53504120, 0x4C617465, 0x72616C20, 0x53686966, 0x74000000, 0x49544120, 0x4C617465, 0x72616C20,
    0x53686966, 0x74000000, 0x83898365, 0x8389838B, 0x83568374, 0x83670000, 0x47455220, 0x53757266,
    0x61636520, 0x536C6964, 0x65000000, 0x46524520, 0x53757266, 0x61636520, 0x536C6964, 0x65000000,
    0x53504120, 0x53757266, 0x61636520, 0x536C6964, 0x65000000, 0x49544120, 0x53757266, 0x61636520,
    0x536C6964, 0x65000000, 0x8354815B, 0x83748346, 0x83588358, 0x83898343, 0x83680000, 0x47455220,
    0x4F726465, 0x616C0000, 0x46524520, 0x4F726465, 0x616C0000, 0x53504120, 0x4F726465, 0x616C0000,
    0x49544120, 0x4F726465, 0x616C0000, 0x8349815B, 0x83668342, 0x815B838B, 0x0, 0x47455220, /* fzgx-allow: A1 retail data bytes */
    0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x46524520, 0x536C696D, 0x2D6C696E, 0x6520536C,
    0x69747300, 0x53504120, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x49544120, 0x536C696D,
    0x2D6C696E, 0x6520536C, 0x69747300, 0x8358838A, 0x83808389, 0x83438393, 0x8358838A, 0x83628367,
    0x0, 0x47455220, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300, 0x46524520, 0x446F7562,
    0x6C652042, 0x72616E63, 0x68657300, 0x53504120, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300,
    0x49544120, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300, 0x835F8375, 0x838B8375, 0x83898393,
    0x83600000, 0x47455220, 0x53637265, 0x77204472, 0x69766500, 0x46524520, 0x53637265, 0x77204472,
    0x69766500, 0x53504120, 0x53637265, 0x77204472, 0x69766500, 0x49544120, 0x53637265, 0x77204472,
    0x69766500, 0x8358834E, 0x838A8385, 0x815B8368, 0x83898343, 0x83750000, 0x47455220, 0x4D657465, /* fzgx-allow: A1 retail data bytes */
    0x6F722053, 0x74726561, 0x6D000000, 0x46524520, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000,
    0x53504120, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000, 0x49544120, 0x4D657465, 0x6F722053,
    0x74726561, 0x6D000000, 0x83818365, 0x83498358, 0x8367838A, 0x815B8380, 0x0, 0x47455220, /* fzgx-allow: A1 retail data bytes */
    0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x46524520, 0x43796C69, 0x6E646572, 0x20576176,
    0x65000000, 0x53504120, 0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x49544120, 0x43796C69,
    0x6E646572, 0x20576176, 0x65000000, 0x8356838A, 0x8393835F, 0x815B8345, 0x8346815B, 0x83750000, /* fzgx-allow: A1 retail data bytes */
    0x47455220, 0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x46524520, 0x5468756E, 0x64657220,
    0x526F6164, 0x0, 0x53504120, 0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x49544120,
    0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x83548393, 0x835F815B, 0x838D815B, 0x83680000,
    0x47455220, 0x53706972, 0x616C0000, 0x46524520, 0x53706972, 0x616C0000, 0x53504120, 0x53706972,
    0x616C0000, 0x49544120, 0x53706972, 0x616C0000, 0x83588370, 0x83438389, 0x838B0000, 0x47455220,
    0x536F6E69, 0x63204F76, 0x616C0000, 0x46524520, 0x536F6E69, 0x63204F76, 0x616C0000, 0x53504120,
    0x536F6E69, 0x63204F76, 0x616C0000, 0x49544120, 0x536F6E69, 0x63204F76, 0x616C0000, 0x835C836A,
    0x8362834E, 0x8349815B, 0x836F838B, 0x0}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0, lbl_1_data_2B47C__fzgx_offset_0, lbl_1_data_2B48C__fzgx_offset_0, lbl_1_data_2B49C__fzgx_offset_0, lbl_1_data_2B4AC__fzgx_offset_0, lbl_1_data_2B4BC__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B16C__fzgx_offset_0, lbl_1_data_2B4CC__fzgx_offset_0,
    lbl_1_data_2B4DC__fzgx_offset_0, lbl_1_data_2B4EC__fzgx_offset_0, lbl_1_data_2B4FC__fzgx_offset_0, lbl_1_data_2B50C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B520__fzgx_offset_0, lbl_1_data_2B530__fzgx_offset_0, lbl_1_data_2B540__fzgx_offset_0, lbl_1_data_2B550__fzgx_offset_0, lbl_1_data_2B560__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0, lbl_1_data_2B574__fzgx_offset_0,
    lbl_1_data_2B584__fzgx_offset_0, lbl_1_data_2B594__fzgx_offset_0, lbl_1_data_2B5A4__fzgx_offset_0, lbl_1_data_2B5B4__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B5C4__fzgx_offset_0, lbl_1_data_2B5D4__fzgx_offset_0, lbl_1_data_2B5E4__fzgx_offset_0,
    lbl_1_data_2B5F4__fzgx_offset_0, lbl_1_data_2B604__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0, lbl_1_data_2B614__fzgx_offset_0, lbl_1_data_2B624__fzgx_offset_0, lbl_1_data_2B634__fzgx_offset_0, lbl_1_data_2B644__fzgx_offset_0, lbl_1_data_2B654__fzgx_offset_0,
    lbl_1_data_2B1A8__fzgx_offset_0, lbl_1_data_2B664__fzgx_offset_0, lbl_1_data_2B678__fzgx_offset_0, lbl_1_data_2B68C__fzgx_offset_0, lbl_1_data_2B6A0__fzgx_offset_0, lbl_1_data_2B6B4__fzgx_offset_0, lbl_1_data_2B1B8__fzgx_offset_0, lbl_1_data_2B6C8__fzgx_offset_0,
    lbl_1_data_2B6D8__fzgx_offset_0, lbl_1_data_2B6E8__fzgx_offset_0, lbl_1_data_2B6F8__fzgx_offset_0, lbl_1_data_2B708__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B718__fzgx_offset_0, lbl_1_data_2B728__fzgx_offset_0, lbl_1_data_2B738__fzgx_offset_0, lbl_1_data_2B748__fzgx_offset_0, lbl_1_data_2B758__fzgx_offset_0,
    lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B768__fzgx_offset_0, lbl_1_data_2B77C__fzgx_offset_0, lbl_1_data_2B790__fzgx_offset_0, lbl_1_data_2B7A4__fzgx_offset_0, lbl_1_data_2B7B8__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0, lbl_1_data_2B7CC__fzgx_offset_0,
    lbl_1_data_2B7E0__fzgx_offset_0, lbl_1_data_2B7F4__fzgx_offset_0, lbl_1_data_2B808__fzgx_offset_0, lbl_1_data_2B81C__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B830__fzgx_offset_0, lbl_1_data_2B840__fzgx_offset_0, lbl_1_data_2B850__fzgx_offset_0,
    lbl_1_data_2B860__fzgx_offset_0, lbl_1_data_2B870__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0, lbl_1_data_2B884__fzgx_offset_0, lbl_1_data_2B894__fzgx_offset_0, lbl_1_data_2B8A4__fzgx_offset_0, lbl_1_data_2B8B4__fzgx_offset_0, lbl_1_data_2B8C4__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B8D8__fzgx_offset_0, lbl_1_data_2B8EC__fzgx_offset_0, lbl_1_data_2B900__fzgx_offset_0, lbl_1_data_2B914__fzgx_offset_0, lbl_1_data_2B928__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B93C__fzgx_offset_0, lbl_1_data_2B948__fzgx_offset_0, lbl_1_data_2B954__fzgx_offset_0,
    lbl_1_data_2B960__fzgx_offset_0, lbl_1_data_2B96C__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0, lbl_1_data_2B97C__fzgx_offset_0, lbl_1_data_2B990__fzgx_offset_0, lbl_1_data_2B9A4__fzgx_offset_0, lbl_1_data_2B9B8__fzgx_offset_0, lbl_1_data_2B9CC__fzgx_offset_0,
    lbl_1_data_2B230__fzgx_offset_0, lbl_1_data_2B9DC__fzgx_offset_0, lbl_1_data_2B9F0__fzgx_offset_0, lbl_1_data_2BA04__fzgx_offset_0, lbl_1_data_2BA18__fzgx_offset_0, lbl_1_data_2BA2C__fzgx_offset_0, lbl_1_data_2B240__fzgx_offset_0, lbl_1_data_2BA40__fzgx_offset_0,
    lbl_1_data_2BA4C__fzgx_offset_0, lbl_1_data_2BA58__fzgx_offset_0, lbl_1_data_2BA64__fzgx_offset_0, lbl_1_data_2BA70__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2BA80__fzgx_offset_0, lbl_1_data_2BA94__fzgx_offset_0, lbl_1_data_2BAA8__fzgx_offset_0,
    lbl_1_data_2BABC__fzgx_offset_0, lbl_1_data_2BAD0__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2BAE8__fzgx_offset_0, lbl_1_data_2BAFC__fzgx_offset_0, lbl_1_data_2BB10__fzgx_offset_0, lbl_1_data_2BB24__fzgx_offset_0, lbl_1_data_2BB38__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0, lbl_1_data_2BB48__fzgx_offset_0,
    lbl_1_data_2BB58__fzgx_offset_0, lbl_1_data_2BB68__fzgx_offset_0, lbl_1_data_2BB78__fzgx_offset_0, lbl_1_data_2BB88__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2BB9C__fzgx_offset_0, lbl_1_data_2BBB0__fzgx_offset_0, lbl_1_data_2BBC4__fzgx_offset_0,
    lbl_1_data_2BBD8__fzgx_offset_0, lbl_1_data_2BBEC__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0, lbl_1_data_2BC00__fzgx_offset_0, lbl_1_data_2BC14__fzgx_offset_0, lbl_1_data_2BC28__fzgx_offset_0, lbl_1_data_2BC3C__fzgx_offset_0, lbl_1_data_2BC50__fzgx_offset_0,
    lbl_1_data_2B294__fzgx_offset_0, lbl_1_data_2BC64__fzgx_offset_0, lbl_1_data_2BC78__fzgx_offset_0, lbl_1_data_2BC8C__fzgx_offset_0, lbl_1_data_2BCA0__fzgx_offset_0, lbl_1_data_2BCB4__fzgx_offset_0, lbl_1_data_2B2A4__fzgx_offset_0, lbl_1_data_2BCC4__fzgx_offset_0,
    lbl_1_data_2BCD0__fzgx_offset_0, lbl_1_data_2BCDC__fzgx_offset_0, lbl_1_data_2BCE8__fzgx_offset_0, lbl_1_data_2BCF4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0, lbl_1_data_2BD20__fzgx_offset_0,
    lbl_1_data_2BD30__fzgx_offset_0, lbl_1_data_2BD40__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0, lbl_1_data_2BD20__fzgx_offset_0, lbl_1_data_2BD30__fzgx_offset_0, lbl_1_data_2BD40__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0}, {0x1020304, 0x10203,
    0x4050607, 0x8090A0B, 0xC0D0E0F, 0x10111213, 0x14151617, 0x18191A1B, 0x1C1D1E1F, 0x20212223,
    0x10200, 0x10203, 0x4050600, 0x10203, 0x4050607, 0x42494746, 0x49534830, 0x31000000,
    0x574F524D, 0x0, 0x4B494E47, 0x5F434F42, 0x52410000, 0x53414E44, 0x5F464953, 0x48000000,
    0x53414E44, 0x5F424952, 0x44000000}, {lbl_1_data_2C7F8__fzgx_offset_0}, {0x3}, {lbl_1_data_2C7BC__fzgx_offset_0, lbl_1_data_2C804__fzgx_offset_0}, {0x9},
    {lbl_1_data_2C7C0__fzgx_offset_0, lbl_1_data_2C80C__fzgx_offset_0}, {0x0}, {lbl_1_data_2C7E4__fzgx_offset_0, lbl_1_data_2C818__fzgx_offset_0}, {0x1}, {lbl_1_data_2C7E8__fzgx_offset_0, lbl_1_data_2C824__fzgx_offset_0},
    {0x1}, {lbl_1_data_2C7F0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x44610000, 0x102,
    0x1}, {lbl_1_data_2C870__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43C80000, 0x102,
    0x1}, {lbl_1_data_2C890__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43480000, 0x102,
    0x1}, {lbl_1_data_2C8B0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x447A0000, 0x0},
    {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x43FA0000, 0x3, 0x2}, {lbl_1_data_2C8D0__fzgx_offset_0}, {0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x43480000, 0x43960000, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x43480000, 0x43C80000, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x42C80000, 0x43480000, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x1, 0x447A0000, 0x44BB8000, 0x0, 0x1, 0x43960000, 0x44160000, 0x1,
    0x1, 0x43FA0000, 0x447A0000, 0x1, 0x1, 0x43480000, 0x43C80000, 0x1,
    0x1, 0x43480000, 0x43C80000, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x43FA0000, 0x442F0000, 0x1, 0x1, 0x43C80000, 0x44480000, 0x0,
    0x1, 0x44BB8000, 0x451C4000, 0x0, 0x1, 0x447A0000, 0x44BB8000, 0x0,
    0x1, 0x447A0000, 0x44BB8000, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x42C80000, 0x43480000, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x43FA0000, 0x447A0000, 0x0,
    0x1, 0x43480000, 0x43C80000, 0x0, 0x1, 0x43FA0000, 0x447A0000, 0x1,
    0x1, 0x447A0000, 0x44BB8000, 0x0, 0x1, 0x42C80000, 0x43480000, 0x1,
    0x1, 0x42C80000, 0x43960000, 0x0, 0x0, 0x0, 0x0, 0x1,
    0x1, 0x43480000, 0x43FA0000, 0x1, 0x1, 0x43FA0000, 0x447A0000, 0x0,
    0x1, 0x451C4000, 0x453B8000, 0x1, 0x1, 0x43960000, 0x44160000, 0x1,
    0x1, 0x43480000, 0x43960000, 0x0, 0x1, 0x447A0000, 0x44FA0000}
}};
static union { char v[0x10]; u32 w[4]; } fzgx_pool_init_fzgx_burner_file = {"background.c"};  /* fzgx-allow: A1 retail data bytes and bindings */
static union { char v[0xC]; u32 w[3]; } fzgx_pool_init_fzgx_burner_string_a = {"%s%s.tpl.lz"};  /* fzgx-allow: A1 retail data bytes and bindings */
static union { char v[0x4]; u32 w[1]; } fzgx_pool_init_fzgx_burner_string_b = {"bg/"};  /* fzgx-allow: A1 retail data bytes and bindings */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: the pool copy stops at the next measured
   object; retail's string runs on to ".gma.lz" and its NUL (main.rel .data, after "bg/") */
static union { char v[0x4]; u32 w[1]; } fzgx_pool_init_fzgx_burner_string_c = {"%s%s"};  /* fzgx-allow: A1 retail data bytes and bindings */
#else
static union { char v[0xC]; u32 w[3]; } fzgx_pool_init_fzgx_burner_string_c = {"%s%s.gma.lz"};
#endif

void fn_1_9AABC(int mode) {
    s32 index = fzgx_pool_init_fzgx_burner_indices.v[mode];
    void *entry;
    u8 buffer_b[0x20];
    u8 buffer_a[0x20];

    if (fzgx_pool_init_fzgx_burner_state.v.current == index) {
        return;
    }

    if (fzgx_pool_init_fzgx_burner_state.v.buffer != 0) {
        fn_1_46B4(lbl_801A6410, fzgx_pool_init_fzgx_burner_state.v.buffer, fzgx_pool_init_fzgx_burner_file.v, 0x281);
        fzgx_pool_init_fzgx_burner_state.v.buffer = 0;
    }
    fn_1_103054();
    if (fzgx_pool_init_fzgx_burner_state.v.current > 0) {
        fzgx_pool_init_fzgx_burner_modes.v[fzgx_pool_init_fzgx_burner_state.v.current].leave();
    }
    if (fzgx_pool_init_fzgx_burner_state.v.work != 0) {
        fn_1_46B4(lbl_801A6410, fzgx_pool_init_fzgx_burner_state.v.work, fzgx_pool_init_fzgx_burner_file.v, 0x28F);
        fzgx_pool_init_fzgx_burner_state.v.work = 0;
    }
    if (lbl_1_bss_384B8 != 0 || lbl_1_bss_384B4 != 0) {
        fn_1_9D2EC();
    }
    fzgx_pool_init_fzgx_burner_state.v.unk38 = 0;
    fzgx_pool_init_fzgx_burner_state.v.current = -1;

    if (index > 0 && (entry = fzgx_pool_init_fzgx_burner_entries.v[index]) != 0 && !fn_1_7B074()) {
        sprintf((char *)buffer_b, fzgx_pool_init_fzgx_burner_string_a.v, fzgx_pool_init_fzgx_burner_string_b.v, entry);
        sprintf((char *)buffer_a, fzgx_pool_init_fzgx_burner_string_c.v, fzgx_pool_init_fzgx_burner_string_b.v, entry);
        lbl_1_bss_6EA50 = (u32)fn_80077D40((void *)(lbl_1_bss_384B8 = (uptr)fn_1_D3A4C(buffer_b)));
        lbl_1_bss_6EA54 = fn_80077BD4((void *)(lbl_1_bss_384B4 = (uptr)fn_1_D3768(buffer_a, (void *)lbl_1_bss_384B8)));
        if (lbl_1_bss_384B8 == 0 || lbl_1_bss_384B4 == 0) {
            fn_1_9D2EC();
            index = 0;
        }
    }

    if (index > 0) {
        if (fzgx_pool_init_fzgx_burner_work_sizes.v[index] != 0) {
            fzgx_pool_init_fzgx_burner_state.v.work = fn_1_4630(lbl_801A6410, BURNER_WORK_SIZE(index, fzgx_pool_init_fzgx_burner_work_sizes.v[index]), fzgx_pool_init_fzgx_burner_file.v, 0x26E);
            fn_1_9CF78(fzgx_pool_init_fzgx_burner_filters.v[index], fzgx_pool_init_fzgx_burner_modes.v[index].filter);
        }
        fzgx_pool_init_fzgx_burner_modes.v[index].enter();
    }
    fzgx_pool_init_fzgx_burner_state.v.buffer = fn_1_45D0(lbl_801A6410, 0x5A0, fzgx_pool_init_fzgx_burner_file.v, 0x278);
    fn_1_9D994(mode);
    fzgx_pool_init_fzgx_burner_state.v.current = index;
}
/* fzgx:end fn_1_9AABC */

/* fzgx:begin fn_1_9AD20 */
void fn_1_9AD20(void) {
#ifndef __MWERKS__
    if (COLI_HDR == NULL) {
        return;
    }
#endif
    fn_1_9AF80( (fn_1_9AF80_Obj *)(uptr)(COLI_HDR->sub54), COLI_HDR->sub54Count, 1);
}
/* fzgx:end fn_1_9AD20 */

/* fzgx:begin fn_1_9AD54 */
void fn_1_9AD54(void) {
#ifndef __MWERKS__
    if (COLI_HDR == NULL) {
        return;
    }
#endif
    fn_1_9AF80( (fn_1_9AF80_Obj *)(uptr)(COLI_HDR->sub54), COLI_HDR->sub54Count, 0);
}
/* fzgx:end fn_1_9AD54 */

/* fzgx:begin fn_1_9AD88 */
// Seed the temporary value, then notify the active burner using its shared state.
void fn_1_9AD88(void) {
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code */
    u32 value = lbl_1_rodata_4210;

    fn_80007AB4(&value);
#else
    fn_80007AB4(*(GXColor *)&lbl_1_rodata_4210);
#endif
#ifndef __MWERKS__
    if (COLI_HDR == NULL) {
        return;
    }
#endif
    fn_1_9CC6C((void *)COLI_HDR->sub54, COLI_HDR->sub54Count);
}
/* fzgx:end fn_1_9AD88 */

/* fzgx:begin fn_1_9ADCC */
typedef struct {
    u8 pad_0[0x8];
    u8 unk_8;
    u8 unk_9;
    u8 pad_A;
    s8 unk_B;
    s32 slots[4];
} BurnerEntry;

/* the list owner is a skeleton: its motion pointer (retail 0x24) moves where pointers widen */
typedef MotaSkel BurnerParent;

void fn_1_9ADCC(Obj_1_data_2A7E0_At3C *arg0, s32 arg1) {
    s32 i;
    BurnerEntry *entry;
    s32 *slotp;
    s32 value;
    u32 temp_word[3];  /* fn_1_862D4 stores a whole Vec3 */
    u8 temp[3];
    u32 ret;
    BurnerParent *parent;

    entry = (BurnerEntry *)arg0->unk_C;
    i = 0;
    while (i < (s32)arg0->unk_8) {
        if ((entry->unk_9 & lbl_1_data_2A7E0.unk_48) != 0 &&
            (arg1 == 0 || entry->unk_B >= 0)) {
            slotp = &entry->slots[lbl_1_data_2A7E0.unk_60];
            if (*slotp == -1) {
                if (arg1 == 0) {
                    if (entry->unk_B < 0) {
                        value = 1;
                    } else {
                        value = 0;
                    }
                } else {
                    fn_1_862D4(lbl_1_data_2A7E0.unk_5C, temp_word);
                    if ((1 << (entry->unk_B + 0x10)) & fn_1_1FB80(temp_word, -65536)) {
                        value = 1;
                    } else {
                        value = 0;
                    }
                }
                if (value) {
                    s32 j;
                    BurnerEntry *scan;
                    s32 slot;
                    u8 c;

                    scan = (BurnerEntry *)arg0->unk_C;
                    j = 0;
                    while (j < (s32)arg0->unk_8) {
                        slot = lbl_1_data_2A7E0.unk_60;
                        if (scan->slots[slot] >= 0) {
                            if ((scan->unk_9 & 1) != 0) {
                                scan->slots[slot] = -2;
                            } else {
                                scan->slots[slot] = -1;
                            }
                        }
                        j++;
                        scan = (BurnerEntry *)((u8 *)scan + 0x1c);
                    }
                    *slotp = 0;
                    parent = (BurnerParent *)arg0->unk_4;
                    c = entry->unk_8;
                    temp[0] = 0x4d;
                    temp[1] = (c + 0x30);
                    temp[2] = 0;
                    ret = fn_1_41488(parent->motion, (const char *)temp);
                    if (ret == 0xffffffff) {
                        ret = 0;
                    }
                    fn_1_4270C(parent, NULL, ret & 0xffff);
                    return;
                }
            }
        }
        i++;
        entry = (BurnerEntry *)((u8 *)entry + 0x1c);
    }
}
/* fzgx:end fn_1_9ADCC */

/* fzgx:begin fn_1_9AF80 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_9AF80_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_1_9AD20__fzgx_pool_table2[3] = {0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_9AD20__fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 6885000.0f;
}
static const u32 fn_1_9AD20__fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_9AD20__fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_1_9AD20__fzgx_pool_table6[2] = {0x000000FF, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_9AD20__fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
    s = 60.0f;
}
static const u32 fn_1_9AD20__fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_9AD20__fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.5;
    d = 1.0;
    s = 182.04444885253906f;
}
static const u32 fn_1_9AD20__fzgx_pool_table10[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_9AD20__fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"


/* one keyframe track: a cursor per player slot, then the key list */










static inline void fn_1_9AF80_tick(s32 *frame, s32 start, s32 end, s32 hold, s32 wrap) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (frame[i] != -1 && frame[i] != -2) {
            frame[i]++;
            if (frame[i] >= end) {
                if (wrap) {
                    frame[i] = -2;
                } else if (hold) {
                    frame[i] = -1;
                } else {
                    frame[i] = start;
                }
            }
        }
    }
}

static inline s32 fn_1_9AF80_restart(fn_1_9AF80_List *list) {
    s32 found = 0;
    s32 j = 0;
    fn_1_9AF80_Entry *entry = list->entries;
    fn_1_9AF80_Owner *owner = list->owner;
    s32 *frame;

    for (; j < list->count; j++, entry++) {
        frame = &entry->frame[lbl_1_data_2A7E0.unk_60];
        if (*frame >= 0) {
            owner->anim.position = (f32)entry->lo + (*frame % (entry->hi - entry->lo));
            fn_1_42E74(owner);
            found = 1;
            break;
        }
    }
    return found;
}

static inline void fn_1_9AF80_copy(fn_1_9AF80_Obj *obj) {
    fn_1_9AF80_Dest *dest = obj->dest;

    dest->pos = obj->pos;
    dest->rot[0] = obj->rot[0];
    dest->rot[1] = obj->rot[1];
    dest->rot[2] = obj->rot[2];
    dest->scale = obj->scale;
}

void fn_1_9AF80(fn_1_9AF80_Obj *obj, s32 count, s32 reset) {
    s32 j;
    fn_1_9AF80_Obj *first;
    fn_1_9AF80_Anim *anim;
    fn_1_9AF80_List *list;
    fn_1_9AF80_Entry *entry;
    u32 *flags;
    u32 mask;
    u32 bit;
    u32 slot;
    s32 player;
    s32 player2;
    s32 i;
    s32 done;
    s32 frame;
    s32 *cur;
    u32 loc[3];
    f32 t;
    f32 len;
    f32 now;

    if (!obj) {
        return;
    }
    first = obj;
    mask = fn_1_9D260();
    if (reset) {
        s32 n;

        for (n = 0; n < count; n++) {
            obj->flags &= ~0x60000000;
            anim = obj->anim;
            if (anim && (obj->flags & 0x40000)) {
                anim->frame[0] = anim->frame[1] = anim->frame[2] = anim->frame[3] = -1;
            }
            list = obj->list;
            if (list) {
                entry = list->entries;
                for (j = 0; j < list->count; j++, entry++) {
                    if (entry->hold >= 0) {
                        entry->frame[0] = entry->frame[1] = entry->frame[2] = entry->frame[3] = -1;
                    }
                }
            }
            obj++;
        }
        obj = first;
    }

    for (i = 0; i < count; i++, obj++) {
        if (count != 1 && (obj->flags & 0x20000)) {
            flags = obj->model->flags;
            fn_1_9AF80_copy(obj);
            if (obj->flags & 0x20000000) {
                obj->flags &= ~0x20000000;
                obj->flags |= 0x40000000;
            }
            if (flags && (*flags & 0x4000) && !(obj->mode & lbl_1_data_2A7E0.unk_A0)) {
                continue;
            }
        }
        obj->flags &= ~0x800000;
        if (!(obj->flags & mask)) {
            continue;
        }
        bit = (obj->model->sub->unk_8 != 0) ? 0x800000 : 0;
        if (bit == 0 && !obj->model->flags) {
            continue;
        }
        anim = obj->anim;
        list = obj->list;
        if (count != 1) {
            done = 0;
            if (obj->flags & 0x40000) {
                if (lbl_1_data_2A7E0.pad_3[((obj->mode >> 14) & 3) + 3] != 0) {
                    fn_1_9AF80_tick(anim->frame, anim->start, anim->end, 1, obj->mode & 1);
                }
                done = 1;
            }
            if (list) {
                entry = list->entries;
                for (j = 0; j < list->count; j++, entry++) {
                    if (lbl_1_data_2A7E0.pad_3[((obj->mode >> 14) & 3) + 3] != 0) {
                        if (list->entries->lo == 0 && list->entries->hi == 0) {
                            if (list->owner) {
                                frame = (s32)list->owner->anim.position + 1;
                                entry->frame[0] = entry->frame[1] = entry->frame[2] = entry->frame[3] = frame;
                            }
                        } else if (anim) {
                            fn_1_9AF80_tick(entry->frame, anim->start, anim->end, entry->hold, obj->mode & 1);
                        } else {
                            fn_1_9AF80_tick(entry->frame, entry->lo, entry->hi, entry->hold, obj->mode & 1);
                        }
                    }
                }
                done = 1;
            }
            if (done) {
                continue;
            }
        }
        obj->flags |= bit;
        slot = lbl_1_data_2A7E0.unk_60;
        if (list && list->owner) {
            player = lbl_1_data_2A7E0.unk_5C;
            if (player >= 0 && player < fn_1_86624() && slot < 4) {
                obj->flags &= ~0x800000;
                fn_1_9ADCC((Obj_1_data_2A7E0_At3C *)list, 1);
                if (fn_1_9AF80_restart(list)) {
                    obj->flags |= 0x800000;
                } else {
                    fn_1_9ADCC((Obj_1_data_2A7E0_At3C *)list, 0);
                    if (fn_1_9AF80_restart(list)) {
                        obj->flags |= 0x800000;
                    }
                }
            }
        }
        if (!anim) {
            continue;
        }
        if (obj->flags & 0x40000) {
            player2 = lbl_1_data_2A7E0.unk_5C;
            if ((obj->flags & 0xE0) && !(obj->flags & lbl_1_data_2A7E0.unk_48)) {
                obj->flags &= ~0x800000;
            } else if (player2 >= 0 && player2 < fn_1_86624() && slot < 4) {
                cur = &anim->frame[slot];
                if (*cur == -1) {
                    fn_1_862D4(player2, loc);
                    if (anim->mask & fn_1_1FB80(loc, 0xFFFF0000)) {
                        *cur = 0;
                    }
                }
                if (*cur < 0) {
                    obj->flags &= ~0x800000;
                } else {
                    now = *cur;
                }
            } else {
                obj->flags &= ~0x800000;
            }
            if (!(obj->flags & 0x800000)) {
                continue;
            }
        } else {
            now = (&lbl_1_data_2A7E0.unk_1C)[(obj->mode >> 14) & 3];
        }
        t = now - anim->start;
        len = anim->end - anim->start;
        if (obj->mode & 1) {
            if (t > len) {
                t = len;
            }
        } else {
            t -= FZGX_FMULS_CAST(len, fpscr_floor(t / len));
        }
        t += anim->start;
        t /= 60.0f;
        if (obj->mode & 0x80) {
            if (lbl_1_bss_960 == 9 && lbl_1_bss_84.unk_14 != 0) {
                lbl_1_data_2A7E0.unk_9C -= *(f32 *)lbl_1_bss_84.unk_14;
                lbl_1_bss_84.unk_14 = 0;
            }
            t -= lbl_1_data_2A7E0.unk_9C;
        }
        if (anim->visible.keys &&
            fn_1_9E170(anim->visible.count, (const BackgroundCurveKey *)(void *)(anim->visible.keys), &anim->visible.cursor[slot], t) < 0.5) {
            obj->flags &= ~0x800000;
            continue;
        }
        if (anim->alpha.keys) {
            obj->alpha = fn_1_9E170(anim->alpha.count, (const BackgroundCurveKey *)(void *)(anim->alpha.keys), &anim->alpha.cursor[slot], t);
            if (obj->alpha >= 1.0) {
                obj->flags &= ~0x800000;
                continue;
            }
        }
        if (anim->scale[0].keys) {
            obj->scale.x = fn_1_9E170(anim->scale[0].count, (const BackgroundCurveKey *)(void *)(anim->scale[0].keys), &anim->scale[0].cursor[slot], t);
        }
        if (anim->scale[1].keys) {
            obj->scale.y = fn_1_9E170(anim->scale[1].count, (const BackgroundCurveKey *)(void *)(anim->scale[1].keys), &anim->scale[1].cursor[slot], t);
        }
        if (anim->scale[2].keys) {
            obj->scale.z = fn_1_9E170(anim->scale[2].count, (const BackgroundCurveKey *)(void *)(anim->scale[2].keys), &anim->scale[2].cursor[slot], t);
        }
        if (anim->rot[0].keys) {
            obj->rot[0] = 182.04444885253906f * fn_1_9E170(anim->rot[0].count, (const BackgroundCurveKey *)(void *)(anim->rot[0].keys), &anim->rot[0].cursor[slot], t);
        }
        if (anim->rot[1].keys) {
            obj->rot[1] = 182.04444885253906f * fn_1_9E170(anim->rot[1].count, (const BackgroundCurveKey *)(void *)(anim->rot[1].keys), &anim->rot[1].cursor[slot], t);
        }
        if (anim->rot[2].keys) {
            obj->rot[2] = 182.04444885253906f * fn_1_9E170(anim->rot[2].count, (const BackgroundCurveKey *)(void *)(anim->rot[2].keys), &anim->rot[2].cursor[slot], t);
        }
        if (anim->pos[0].keys) {
            obj->pos.x = fn_1_9E170(anim->pos[0].count, (const BackgroundCurveKey *)(void *)(anim->pos[0].keys), &anim->pos[0].cursor[slot], t);
        }
        if (anim->pos[1].keys) {
            obj->pos.y = fn_1_9E170(anim->pos[1].count, (const BackgroundCurveKey *)(void *)(anim->pos[1].keys), &anim->pos[1].cursor[slot], t);
        }
        if (anim->pos[2].keys) {
            obj->pos.z = fn_1_9E170(anim->pos[2].count, (const BackgroundCurveKey *)(void *)(anim->pos[2].keys), &anim->pos[2].cursor[slot], t);
        }
    }

    if (reset) {
        obj = first;
        for (i = 0; i < count; i++) {
            if (obj->flags & 0x20000) {
                fn_1_9AF80_copy(obj);
            }
            obj++;
        }
    }
}
/* fzgx:end fn_1_9AF80 */

/* fzgx:begin fn_1_9BBE4 */
typedef struct fn_1_11544_LiveCamVec fn_1_11544_LiveCamVec;

/* burner.c's .data block, defined in retail order so that every object is
   addressed off the section base the way the retail TU addresses it. */
#if FZGX_RETAIL_LAYOUT
typedef struct {
    u8 pad_0[0x2];
    u8 color[0x1A];
    f32 unk_1C;
    u8 pad_20[0xC];
    uptr lights[3];
    u8 pad_38[0xC];
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    s32 unk_58;
    u8 pad_5C[0x8];
    s32 unk_64;
    u8 pad_68[0x20];
    u32 unk_88;
    u32 unk_8C;
    s32 unk_90;
    u8 pad_94[0x2050 - 0x94];
} BurnerState;
#else
/* the head of lbl_1_data_2A7E0 at its host offsets (lights = unk_2C/unk_30/unk_34, material hooks) */
typedef struct {
    u8 pad_0[0x2];
    u8 color[0x1A];
    f32 unk_1C;
    u8 pad_20[__builtin_offsetof(Obj_1_data_2A7E0, unk_2C) - 0x20];
    uptr lights[3];
    u8 pad_38[__builtin_offsetof(Obj_1_data_2A7E0, unk_44) - __builtin_offsetof(Obj_1_data_2A7E0, unk_34) - sizeof(uptr)];
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    s32 unk_58;
    u8 pad_5C[0x8];
    s32 unk_64;
    u8 pad_68[__builtin_offsetof(Obj_1_data_2A7E0, unk_88) - __builtin_offsetof(Obj_1_data_2A7E0, unk_64) - sizeof(s32)];
    u32 unk_88;
    u32 unk_8C;
    s32 unk_90;
} BurnerState;
#endif
typedef struct { uptr unk_0; u32 unk_4; uptr unk_8; } BurnerTypeEntry;

static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[20]; void *p_50[1]; u32 w_54[1]; void *p_58[1]; u32 w_5C[1]; void *p_60[1];
        u32 w_64[1]; void *p_68[1]; u32 w_6C[1]; void *p_70[1]; u32 w_74[31]; void *p_F0[1];
        u32 w_F4[1]; void *p_F8[1]; u32 w_FC[1]; void *p_100[1]; u32 w_104[1]; void *p_108[1];
        u32 w_10C[1]; void *p_110[1]; u32 w_114[1]; void *p_118[1]; u32 w_11C[1]; void *p_120[1];
        u32 w_124[1]; void *p_128[1]; u32 w_12C[1]; void *p_130[1]; u32 w_134[4]; void *p_144[1];
        u32 w_148[42]; void *p_1F0[1]; u32 w_1F4[1]; void *p_1F8[1]; u32 w_1FC[1]; void *p_200[1];
        u32 w_204[1]; void *p_208[1]; u32 w_20C[1]; void *p_210[1]; u32 w_214[1]; void *p_218[1];
        u32 w_21C[1]; void *p_220[1]; u32 w_224[1]; void *p_228[1]; u32 w_22C[1]; void *p_230[1];
        u32 w_234[1]; void *p_238[1]; u32 w_23C[1]; void *p_240[1]; u32 w_244[7]; void *p_260[1];
        u32 w_264[15]; void *p_2A0[1]; u32 w_2A4[1]; void *p_2A8[1]; u32 w_2AC[1]; void *p_2B0[1];
        u32 w_2B4[5]; void *p_2C8[1]; u32 w_2CC[1]; void *p_2D0[1]; u32 w_2D4[1]; void *p_2D8[1];
        u32 w_2DC[1]; void *p_2E0[1]; u32 w_2E4[1]; void *p_2E8[1]; u32 w_2EC[3]; void *p_2F8[1];
        u32 w_2FC[5]; void *p_310[1]; u32 w_314[19]; void *p_360[1]; u32 w_364[1]; void *p_368[1];
        u32 w_36C[1]; void *p_370[1]; u32 w_374[1]; void *p_378[1]; u32 w_37C[3]; void *p_388[1];
        u32 w_38C[1]; void *p_390[1]; u32 w_394[1]; void *p_398[1]; u32 w_39C[1]; void *p_3A0[1];
        u32 w_3A4[9]; void *p_3C8[1]; u32 w_3CC[5]; void *p_3E0[1]; u32 w_3E4[1]; void *p_3E8[1];
        u32 w_3EC[16]; void *p_42C[1]; u32 w_430[1]; void *p_434[1]; u32 w_438[1]; void *p_43C[1];
        u32 w_440[7]; void *p_45C[1]; u32 w_460[25]; void *p_4C4[1]; u32 w_4C8[1]; void *p_4CC[1];
        u32 w_4D0[1]; void *p_4D4[1]; u32 w_4D8[1]; void *p_4DC[1]; u32 w_4E0[1]; void *p_4E4[1];
        u32 w_4E8[1]; void *p_4EC[1]; u32 w_4F0[1]; void *p_4F4[1]; u32 w_4F8[1]; void *p_4FC[1];
        u32 w_500[1]; void *p_504[1]; u32 w_508[6]; void *p_520[1]; u32 w_524[19]; void *p_570[1];
        u32 w_574[1]; void *p_578[1]; u32 w_57C[1]; void *p_580[1]; u32 w_584[1]; void *p_588[1];
        u32 w_58C[1]; void *p_590[1]; u32 w_594[1]; void *p_598[1]; u32 w_59C[7]; void *p_5B8[1];
        u32 w_5BC[18]; void *p_604[1]; u32 w_608[1]; void *p_60C[1]; u32 w_610[1]; void *p_614[1];
        u32 w_618[1]; void *p_61C[1]; u32 w_620[1]; void *p_624[1]; u32 w_628[36]; void *p_6B8[1];
        u32 w_6BC[1]; void *p_6C0[1]; u32 w_6C4[1]; void *p_6C8[1]; u32 w_6CC[1]; void *p_6D0[1];
        u32 w_6D4[1]; void *p_6D8[1]; u32 w_6DC[1]; void *p_6E0[1]; u32 w_6E4[1]; void *p_6E8[1];
        u32 w_6EC[1]; void *p_6F0[1]; u32 w_6F4[1]; void *p_6F8[1]; u32 w_6FC[1]; void *p_700[1];
        u32 w_704[1]; void *p_708[1]; u32 w_70C[5];
    } r;
    u32 w[456]; u8 v[0x720];
} fzgx_pool_init_fzgx_obj_lbl_1_data_2A0C0 = {{
    {0x4F43455F, 0x4C494748, 0x544D4150, 0x5F410000, 0x4F43455F, 0x57415645, 0x5F504154, 0x5F420000,
    0x4F43455F, 0x4E414D49, 0x5F000000, 0x4F434E5F, 0x504F4F4C, 0x0, 0x42494742, 0x4C55455F,
    0x52454E5A, 0x5F465245, 0x41303100, 0x1}, {lbl_1_data_2A0C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A0D0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A0E0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0F8__fzgx_offset_0}, {0x3, 0x0, 0x5F6C746D,
    0x70000000, 0x5F6C746D, 0x70320000, 0x4F43455F, 0x43415343, 0x4144455F, 0x0, 0x4F43455F,
    0x4332375F, 0x43415343, 0x41444500, 0x43554245, 0x5F474154, 0x455F415F, 0x4C4F4400, 0x43554245,
    0x5F425F41, 0x5F4C4F44, 0x0, 0x43554245, 0x5F445F41, 0x5F4C4F44, 0x0, 0x42494742,
    0x4C55455F, 0x53554E30, 0x31000000, 0x2}, {lbl_1_data_2A13C__fzgx_offset_0}, {0x2}, {lbl_1_data_2A144__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A14C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A15C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A16C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A17C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A18C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A19C__fzgx_offset_0}, {0x3, 0x0, 0x5F5F5F00,
    0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3, 0x0, 0x5041544C, 0x414D505F, 0x41000000, 0x5041544C,
    0x414D505F, 0x42000000, 0x5041544C, 0x414D505F, 0x43000000, 0x5041544C, 0x414D505F, 0x44000000,
    0x424E535F, 0x534B595F, 0x4B554D4F, 0x5F000000, 0x4C49475F, 0x47524F55, 0x4E445F41, 0x0,
    0x4330385F, 0x5241494E, 0x524F4144, 0x0, 0x4330395F, 0x5241494E, 0x524F4144, 0x0,
    0x4332335F, 0x5241494E, 0x524F4144, 0x0, 0x4333345F, 0x5241494E, 0x524F4144, 0x0,
    0x52455041, 0x4952504F, 0x494E5400, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x0}, {lbl_1_data_2A240__fzgx_offset_0}, {0x0}, {lbl_1_data_2A250__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A260__fzgx_offset_0}, {0x0}, {lbl_1_data_2A270__fzgx_offset_0}, {0x0}, {lbl_1_data_2A280__fzgx_offset_0}, {0x0}, {lbl_1_data_2A290__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A2A0__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x464C4147, 0x0, 0x0},
    {lbl_1_data_2A314__fzgx_offset_0}, {0x3, 0x0, 0x464F525F, 0x4546465F, 0x48413031, 0x0, 0x464F525F,
    0x52454E5A, 0x5F465245, 0x41000000, 0x464F525F, 0x4546465F, 0x47524E4C, 0x49470000, 0x1},
    {lbl_1_data_2A32C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A33C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A34C__fzgx_offset_0}, {0x3, 0x0, 0x464F525F,
    0x53554E00, 0x0}, {lbl_1_data_2A37C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3,
    0x0, 0x535F5348, 0x49500000, 0x0}, {lbl_1_data_2A3C4__fzgx_offset_0}, {0x3, 0x0, 0x53414E5F,
    0x57415645, 0x5F504154, 0x5F4D0000, 0x53414E5F, 0x57415645, 0x5F504154, 0x5F530000, 0x474F524F,
    0x46524147, 0x5F767478, 0x0, 0x474F524F, 0x46524147, 0x325F7674, 0x78000000, 0x1},
    {lbl_1_data_2A3DC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3EC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3FC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A40C__fzgx_offset_0}, {0x3,
    0x0, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x3, 0x0, 0x44494345,
    0x0, 0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x434F494E, 0x0, 0x0},
    {lbl_1_data_2A494__fzgx_offset_0}, {0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x4D45545F, 0x434F4D45, 0x54303200,
    0x4546465F, 0x524F434B, 0x46495245, 0x5F415F52, 0x32533100, 0x4546465F, 0x524F434B, 0x46495245,
    0x5F425F52, 0x32533100, 0x1}, {lbl_1_data_2A4B4__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4D4__fzgx_offset_0},
    {0x3, 0x0, 0x4D45545F, 0x42494753, 0x54415230, 0x31000000, 0x0}, {lbl_1_data_2A508__fzgx_offset_0},
    {0x3, 0x0, 0x3, 0x0, 0x454C565F, 0x544F5000, 0x454C565F, 0x434F4C4F,
    0x4E590000, 0x454C565F, 0x544F5745, 0x52424153, 0x4530315F, 0x415F4C4F, 0x44000000, 0x454C565F,
    0x43415247, 0x4F30315F, 0x415F4C4F, 0x44000000, 0x454C565F, 0x424F5830, 0x315F415F, 0x4C4F4400,
    0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A530__fzgx_offset_0}, {0x0}, {lbl_1_data_2A538__fzgx_offset_0}, {0x0}, {lbl_1_data_2A544__fzgx_offset_0}, {0x0}, {lbl_1_data_2A55C__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A570__fzgx_offset_0}, {0x3, 0x0, 0x57494E44, 0x4F573031, 0x0, 0x0},
    {lbl_1_data_2A5D0__fzgx_offset_0}, {0x3, 0x0, 0x53454152, 0x43483031, 0x0, 0x53454152, 0x43485F41,
    0x524D3031, 0x0, 0x53454152, 0x43485F41, 0x524D3032, 0x0, 0x5343414D, 0x504F494E,
    0x54303100, 0x464C4153, 0x48303100, 0x0}, {lbl_1_data_2A5D0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A5EC__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A5F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A608__fzgx_offset_0}, {0x0}, {lbl_1_data_2A618__fzgx_offset_0}, {0x0}, {lbl_1_data_2A624__fzgx_offset_0}, {0x3,
    0x0, 0x3, 0x0, 0x43554245, 0x0, 0x0}, {lbl_1_data_2A66C__fzgx_offset_0}, {0x3,
    0x0, 0x4654565F, 0x4C4F474F, 0x0, 0x4654565F, 0x52494E47, 0x0, 0x4654565F,
    0x52494E47, 0x5F460000, 0x4654565F, 0x45415254, 0x48000000, 0x4654565F, 0x52494E47, 0x5F540000,
    0x0}, {lbl_1_data_2A684__fzgx_offset_0}, {0x1}, {lbl_1_data_2A690__fzgx_offset_0}, {0x1}, {lbl_1_data_2A69C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A6A8__fzgx_offset_0},
    {0x1}, {lbl_1_data_2A6B4__fzgx_offset_0}, {0x3, 0x0, 0x43415244, 0x49535000, 0x47414C44, 0x49535000,
    0x57494E4E, 0x45523031, 0x0, 0x57494E4E, 0x45523032, 0x0, 0x57494E4E, 0x45523033,
    0x0, 0x57494E4E, 0x45523034, 0x0, 0x48594F55, 0x53594F55, 0x53504F54, 0x0,
    0x48594F55, 0x53594F55, 0x0, 0x4D55545F, 0x47524F55, 0x4E440000, 0x4D55545F, 0x53544152,
    0x53000000, 0x4D55545F, 0x43495459, 0x5F4C4947, 0x48545300, 0x0}, {lbl_1_data_2A6F0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A6F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A700__fzgx_offset_0}, {0x0}, {lbl_1_data_2A70C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A718__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A724__fzgx_offset_0}, {0x0}, {lbl_1_data_2A730__fzgx_offset_0}, {0x0}, {lbl_1_data_2A740__fzgx_offset_0}, {0x0}, {lbl_1_data_2A74C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A758__fzgx_offset_0}, {0x0}, {lbl_1_data_2A764__fzgx_offset_0}, {0x3, 0x0, 0x0, 0x0, 0x0}
}};
#ifdef __MWERKS__
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[62]; void *p_F8[42]; u32 w_1A0[41]; void *p_244[21]; u32 w_298[55]; void *p_374[21];
        u32 w_3C8[10]; void *p_3F0[180]; u32 w_6C0[54]; void *p_798[20]; u32 w_7E8[24]; void *p_848[20];
        u32 w_898[2]; void *p_8A0[20]; u32 w_8F0[122]; void *p_AD8[111]; u32 w_C94[568]; void *p_1574[666];
        u32 w_1FDC[29];
    } r;
    u32 w[2068]; BurnerState v;
} fzgx_pool_init_fzgx_obj_burner_state = {{
    {FZGX_BE32_WORD(0x8080), FZGX_BE32_WORD(0x80000000), 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}, {lbl_1_data_1E968__fzgx_offset_0, lbl_1_data_1E974__fzgx_offset_0,
    lbl_1_data_1E980__fzgx_offset_0, lbl_1_data_1E98C__fzgx_offset_0, lbl_1_data_1E998__fzgx_offset_0, lbl_1_data_1E9A4__fzgx_offset_0, lbl_1_data_1E9B0__fzgx_offset_0, lbl_1_data_1E9BC__fzgx_offset_0, lbl_1_data_1E9C8__fzgx_offset_0, lbl_1_data_1E9D4__fzgx_offset_0,
    lbl_1_data_1E9E0__fzgx_offset_0, lbl_1_data_1E9EC__fzgx_offset_0, lbl_1_data_1E9F8__fzgx_offset_0, lbl_1_data_1EA04__fzgx_offset_0, lbl_1_data_1EA10__fzgx_offset_0, lbl_1_data_1EA1C__fzgx_offset_0, lbl_1_data_1EA34__fzgx_offset_0, lbl_1_data_1EA40__fzgx_offset_0,
    lbl_1_data_1EA4C__fzgx_offset_0, lbl_1_data_1EA58__fzgx_offset_0, lbl_1_data_1EA64__fzgx_offset_0, lbl_1_data_1ED48__fzgx_offset_0, lbl_1_data_1ED54__fzgx_offset_0, lbl_1_data_1ED60__fzgx_offset_0, lbl_1_data_1ED6C__fzgx_offset_0, lbl_1_data_1ED78__fzgx_offset_0,
    lbl_1_data_1ED84__fzgx_offset_0, lbl_1_data_1ED90__fzgx_offset_0, lbl_1_data_1ED9C__fzgx_offset_0, lbl_1_data_1EDA8__fzgx_offset_0, lbl_1_data_1EDB4__fzgx_offset_0, lbl_1_data_1EDC0__fzgx_offset_0, lbl_1_data_1EDCC__fzgx_offset_0, lbl_1_data_1EDD8__fzgx_offset_0,
    lbl_1_data_1EDE4__fzgx_offset_0, lbl_1_data_1EDF0__fzgx_offset_0, lbl_1_data_1EDFC__fzgx_offset_0, lbl_1_data_1EE08__fzgx_offset_0, lbl_1_data_1EE14__fzgx_offset_0, lbl_1_data_1EE20__fzgx_offset_0, lbl_1_data_1EE2C__fzgx_offset_0, lbl_1_data_1EE38__fzgx_offset_0},
    {0x4E554C4C, 0x0, 0x4D555445, 0x20434954, 0x59000000, 0x504F5254, 0x20544F57, 0x4E000000,
    0x42494720, 0x424C5545, 0x0, 0x4C494748, 0x544E494E, 0x47000000, 0x53414E44, 0x204F4345,
    0x414E0000, 0x47524545, 0x4E20504C, 0x414E5400, 0x46495245, 0x20464945, 0x4C440000, 0x43415349,
    0x4E4F2050, 0x414C4143, 0x45000000, 0x4F555445, 0x52205350, 0x41434500, 0x4145524F, 0x504F4C49,
    0x53000000, 0x434F534D, 0x4F205445, 0x524D494E, 0x414C0000, 0x5048414E, 0x544F4D20, 0x524F4144,
    0x0}, {lbl_1_data_2A980__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A9A0__fzgx_offset_0, lbl_1_data_2A9A0__fzgx_offset_0, lbl_1_data_2A9AC__fzgx_offset_0,
    lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9C4__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0, lbl_1_data_2A9DC__fzgx_offset_0, lbl_1_data_2A9EC__fzgx_offset_0,
    lbl_1_data_2A9F8__fzgx_offset_0, lbl_1_data_2AA04__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2AA14__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0}, {0x0, 0x837E8385,
    0x815B8367, 0x20835683, 0x65834200, 0x837C815B, 0x83672083, 0x5E834583, 0x93000000, 0x83728362, /* fzgx-allow: A1 retail data bytes */
    0x834F2083, 0x75838B81, 0x5B000000, 0x83898343, 0x8367836A, 0x8393834F, 0x0, 0x83548393,
    0x83682083, 0x49815B83, 0x56838383, 0x93000000, 0x834F838A, 0x815B8393, 0x20837683, 0x89839383, /* fzgx-allow: A1 retail data bytes */
    0x67000000, 0x83748340, 0x83438341, 0x20837483, 0x42815B83, 0x8B836800, 0x834A8357, 0x836D2083,
    0x70838C83, 0x58000000, 0x83418345, 0x835E815B, 0x20835883, 0x79815B83, 0x58000000, 0x83478341,
    0x838D837C, 0x838A8358, 0x0, 0x83528358, 0x83822083, 0x5E815B83, 0x7E836983, 0x8B000000,
    0x83748340, 0x83938367, 0x83802083, 0x8D815B83, 0x68000000}, {lbl_1_data_2A980__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA8C__fzgx_offset_0,
    lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AABC__fzgx_offset_0, lbl_1_data_2AABC__fzgx_offset_0, lbl_1_data_2AAD0__fzgx_offset_0,
    lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAF8__fzgx_offset_0, lbl_1_data_2AB08__fzgx_offset_0, lbl_1_data_2AB1C__fzgx_offset_0, lbl_1_data_2AB2C__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0,
    lbl_1_data_2AB40__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0}, {0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0}, {fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0,
    fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0,
    fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0, fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0,
    fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0, fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DA7B8__fzgx_offset_0,
    fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0, fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0,
    fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0, fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0,
    fn_1_DABB4__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0, fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0,
    fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0, fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0,
    fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0, fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0,
    fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0, fn_1_D8F4C__fzgx_offset_0, fn_1_D8FC4__fzgx_offset_0, fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0,
    fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0, fn_1_D8F4C__fzgx_offset_0, fn_1_D8FC4__fzgx_offset_0, fn_1_DC204__fzgx_offset_0, fn_1_DC208__fzgx_offset_0, fn_1_DC264__fzgx_offset_0,
    fn_1_DC268__fzgx_offset_0, fn_1_DC2F8__fzgx_offset_0, fn_1_DC33C__fzgx_offset_0, fn_1_DC3A0__fzgx_offset_0, fn_1_DCB9C__fzgx_offset_0, fn_1_DCBF4__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0,
    fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0, fn_1_F5B38__fzgx_offset_0, fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0,
    fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0, fn_1_F5B38__fzgx_offset_0, fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0,
    fn_1_FA6C0__fzgx_offset_0, fn_1_FA75C__fzgx_offset_0, fn_1_FA82C__fzgx_offset_0, fn_1_FA830__fzgx_offset_0, fn_1_FA854__fzgx_offset_0, fn_1_FA878__fzgx_offset_0, fn_1_FA898__fzgx_offset_0, fn_1_FB770__fzgx_offset_0,
    fn_1_FB798__fzgx_offset_0, fn_1_FE5E0__fzgx_offset_0, fn_1_FE5E4__fzgx_offset_0, fn_1_FE640__fzgx_offset_0, fn_1_FE644__fzgx_offset_0, fn_1_FE780__fzgx_offset_0, fn_1_FE784__fzgx_offset_0, fn_1_FE7D4__fzgx_offset_0,
    fn_1_101348__fzgx_offset_0, fn_1_1013A0__fzgx_offset_0, fn_1_153988__fzgx_offset_0, fn_1_15398C__fzgx_offset_0, fn_1_1539D0__fzgx_offset_0, fn_1_153A28__fzgx_offset_0, fn_1_153AAC__fzgx_offset_0, fn_1_153AB0__fzgx_offset_0,
    fn_1_153AF4__fzgx_offset_0, fn_1_1543E8__fzgx_offset_0, fn_1_154410__fzgx_offset_0, fn_1_150500__fzgx_offset_0, fn_1_150518__fzgx_offset_0, fn_1_150570__fzgx_offset_0, fn_1_1505B4__fzgx_offset_0, fn_1_150574__fzgx_offset_0,
    fn_1_150608__fzgx_offset_0, fn_1_150650__fzgx_offset_0, fn_1_151764__fzgx_offset_0, fn_1_15176C__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0,
    fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0,
    fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1586A8__fzgx_offset_0, fn_1_1586AC__fzgx_offset_0,
    fn_1_158980__fzgx_offset_0, fn_1_158984__fzgx_offset_0, fn_1_15903C__fzgx_offset_0, fn_1_159040__fzgx_offset_0, fn_1_159060__fzgx_offset_0, fn_1_159064__fzgx_offset_0, fn_1_15906C__fzgx_offset_0, fn_1_15B428__fzgx_offset_0,
    fn_1_15B42C__fzgx_offset_0, fn_1_15B4F8__fzgx_offset_0, fn_1_15B4FC__fzgx_offset_0, fn_1_15B51C__fzgx_offset_0, fn_1_15B520__fzgx_offset_0, fn_1_15B540__fzgx_offset_0, fn_1_15B698__fzgx_offset_0, fn_1_15B70C__fzgx_offset_0},
    {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x62675F6D, 0x75740000, 0x62675F70, 0x6F720000, 0x62675F70, 0x6F725F73, 0x0,
    0x62675F62, 0x69670000, 0x62675F62, 0x69675F73, 0x0, 0x62675F6C, 0x69670000, 0x62675F73,
    0x616E0000, 0x62675F73, 0x616E5F73, 0x0, 0x62675F66, 0x6F720000, 0x62675F66, 0x69720000,
    0x62675F66, 0x69725F73, 0x0, 0x62675F63, 0x61730000, 0x62675F6D, 0x65740000, 0x62675F74,
    0x6F770000, 0x62675F65, 0x6C650000, 0x62675F63, 0x6F6D0000, 0x62675F63, 0x6F6D5F73, 0x0,
    0x62675F72, 0x61690000, 0x62675F77, 0x696E5F67, 0x78000000, 0x0}, {lbl_1_data_2AEC4__fzgx_offset_0, lbl_1_data_2AECC__fzgx_offset_0,
    lbl_1_data_2AED4__fzgx_offset_0, lbl_1_data_2AEE0__fzgx_offset_0, lbl_1_data_2AEE8__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEFC__fzgx_offset_0, lbl_1_data_2AF04__fzgx_offset_0, lbl_1_data_2AF10__fzgx_offset_0,
    lbl_1_data_2AF18__fzgx_offset_0, lbl_1_data_2AF20__fzgx_offset_0, lbl_1_data_2AF2C__fzgx_offset_0, lbl_1_data_2AF34__fzgx_offset_0, lbl_1_data_2AF3C__fzgx_offset_0, lbl_1_data_2AF44__fzgx_offset_0, lbl_1_data_2AF4C__fzgx_offset_0, lbl_1_data_2AF54__fzgx_offset_0,
    lbl_1_data_2AF60__fzgx_offset_0, lbl_1_data_2AF68__fzgx_offset_0}, {0x0, 0x0, 0x4, 0x202C0, 0x202C0, 0x18B0,
    0x18B0, 0xFD80, 0xFD80, 0x1C60, 0x1C60, 0x226C, 0x764, 0x764,
    0x174, 0x1B1E8, 0x1704, 0x2748, 0x4, 0x4, 0x157CC, 0x128,
    0x0, 0x0}, {lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0,
    lbl_1_data_2A200__fzgx_offset_0, lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A35C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A484__fzgx_offset_0, lbl_1_data_2A4E8__fzgx_offset_0,
    lbl_1_data_2A5DC__fzgx_offset_0, lbl_1_data_2A528__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A664__fzgx_offset_0, lbl_1_data_2A6C0__fzgx_offset_0}, {0x0, 0x0},
    {lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A444__fzgx_offset_0,
    lbl_1_data_2A444__fzgx_offset_0, lbl_1_data_2A384__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A49C__fzgx_offset_0, lbl_1_data_2A518__fzgx_offset_0, lbl_1_data_2A62C__fzgx_offset_0, lbl_1_data_2A580__fzgx_offset_0,
    lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A674__fzgx_offset_0, lbl_1_data_2A774__fzgx_offset_0}, {0x0, 0x8010101, 0x10F0202, 0x6060A0A,
    0x602040B, 0xD0B0B0E, 0xE0F1006, 0x10080804, 0x130D080F, 0xE02060A, 0x1112090D, 0x5070301,
    0xC130000, 0x141400, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x10202, 0x3030404, 0x5050607, 0x708090A, 0xB0C0C0D, 0x1000000, 0x2D2D2D00,
    0x54776973, 0x7420526F, 0x61640000, 0x53657269, 0x616C2047, 0x61707300, 0x4D756C74, 0x69706C65,
    0x78000000, 0x4165726F, 0x20446976, 0x65000000, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x48616C66,
    0x20506970, 0x65000000, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x4D6F6269, 0x75732052,
    0x696E6700, 0x4C6F6E67, 0x20506970, 0x65000000, 0x44726966, 0x74204869, 0x67687761, 0x79000000,
    0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x53706C69, 0x74204F76, 0x616C0000, 0x556E6475,
    0x6C617469, 0x6F6E0000, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x54726964, 0x656E7400,
    0x4C617465, 0x72616C20, 0x53686966, 0x74000000, 0x53757266, 0x61636520, 0x536C6964, 0x65000000,
    0x4F726465, 0x616C0000, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x446F7562, 0x6C652042,
    0x72616E63, 0x68657300, 0x53637265, 0x77204472, 0x69766500, 0x4D657465, 0x6F722053, 0x74726561,
    0x6D000000, 0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x5468756E, 0x64657220, 0x526F6164,
    0x0, 0x53706972, 0x616C0000, 0x536F6E69, 0x63204F76, 0x616C0000}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B16C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0,
    lbl_1_data_2B1A8__fzgx_offset_0, lbl_1_data_2B1B8__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0,
    lbl_1_data_2B230__fzgx_offset_0, lbl_1_data_2B240__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0,
    lbl_1_data_2B294__fzgx_offset_0, lbl_1_data_2B2A4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0}, {0x96A292E8, 0x0, 0x47455220,
    0x54776973, 0x7420526F, 0x61640000, 0x46524520, 0x54776973, 0x7420526F, 0x61640000, 0x53504120,
    0x54776973, 0x7420526F, 0x61640000, 0x49544120, 0x54776973, 0x7420526F, 0x61640000, 0x83638343,
    0x83588367, 0x838D815B, 0x83680000, 0x47455220, 0x53657269, 0x616C2047, 0x61707300, 0x46524520,
    0x53657269, 0x616C2047, 0x61707300, 0x53504120, 0x53657269, 0x616C2047, 0x61707300, 0x49544120,
    0x53657269, 0x616C2047, 0x61707300, 0x8356838A, 0x8341838B, 0x834D8383, 0x83628376, 0x0,
    0x47455220, 0x4D756C74, 0x69706C65, 0x78000000, 0x46524520, 0x4D756C74, 0x69706C65, 0x78000000,
    0x53504120, 0x4D756C74, 0x69706C65, 0x78000000, 0x49544120, 0x4D756C74, 0x69706C65, 0x78000000,
    0x837D838B, 0x83608376, 0x838C8362, 0x834E8358, 0x0, 0x47455220, 0x4165726F, 0x20446976,
    0x65000000, 0x46524520, 0x4165726F, 0x20446976, 0x65000000, 0x53504120, 0x4165726F, 0x20446976,
    0x65000000, 0x49544120, 0x4165726F, 0x20446976, 0x65000000, 0x83478341, 0x838D835F, 0x83438375,
    0x0, 0x47455220, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x46524520, 0x4C6F6F70, 0x2043726F,
    0x73730000, 0x53504120, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x49544120, 0x4C6F6F70, 0x2043726F,
    0x73730000, 0x838B815B, 0x8376834E, 0x838D8358, 0x0, 0x47455220, 0x48616C66, 0x20506970,
    0x65000000, 0x46524520, 0x48616C66, 0x20506970, 0x65000000, 0x53504120, 0x48616C66, 0x20506970,
    0x65000000, 0x49544120, 0x48616C66, 0x20506970, 0x65000000, 0x836E815B, 0x83748370, 0x83438376,
    0x0, 0x47455220, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x46524520, 0x496E7465,
    0x72736563, 0x74696F6E, 0x0, 0x53504120, 0x496E7465, 0x72736563, 0x74696F6E, 0x0,
    0x49544120, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x83438393, 0x835E815B, 0x835A834E,
    0x83568387, 0x83930000, 0x47455220, 0x4D6F6269, 0x75732052, 0x696E6700, 0x46524520, 0x4D6F6269,
    0x75732052, 0x696E6700, 0x53504120, 0x4D6F6269, 0x75732052, 0x696E6700, 0x49544120, 0x4D6F6269,
    0x75732052, 0x696E6700, 0x83818372, 0x83458358, 0x838A8393, 0x834F0000, 0x47455220, 0x4C6F6E67,
    0x20506970, 0x65000000, 0x46524520, 0x4C6F6E67, 0x20506970, 0x65000000, 0x53504120, 0x4C6F6E67,
    0x20506970, 0x65000000, 0x49544120, 0x4C6F6E67, 0x20506970, 0x65000000, 0x838D8393, 0x834F8370,
    0x83438376, 0x0, 0x47455220, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x46524520,
    0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x53504120, 0x44726966, 0x74204869, 0x67687761,
    0x79000000, 0x49544120, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x8368838A, 0x83748367,
    0x836E8343, 0x83458346, 0x83430000, 0x47455220, 0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000,
    0x46524520, 0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x53504120, 0x43796C69, 0x6E646572,
    0x204B6E6F, 0x74000000, 0x49544120, 0x43796C69, 0x6E646572, 0x204B6E6F, 0x74000000, 0x8356838A,
    0x8393835F, 0x815B836D, 0x83628367, 0x0, 0x47455220, 0x53706C69, 0x74204F76, 0x616C0000, /* fzgx-allow: A1 retail data bytes */
    0x46524520, 0x53706C69, 0x74204F76, 0x616C0000, 0x53504120, 0x53706C69, 0x74204F76, 0x616C0000,
    0x49544120, 0x53706C69, 0x74206F76, 0x616C0000, 0x83588376, 0x838A8362, 0x83678349, 0x815B836F, /* fzgx-allow: A1 retail data bytes */
    0x838B0000, 0x47455220, 0x556E6475, 0x6C617469, 0x6F6E0000, 0x46524520, 0x556E6475, 0x6C617469,
    0x6F6E0000, 0x53504120, 0x556E6475, 0x6C617469, 0x6F6E0000, 0x49544120, 0x556E6475, 0x6C617469,
    0x6F6E0000, 0x83418393, 0x83668385, 0x838C815B, 0x83568387, 0x83930000, 0x47455220, 0x44726167,
    0x6F6E2053, 0x6C6F7065, 0x0, 0x46524520, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0,
    0x53504120, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x49544120, 0x44726167, 0x6F6E2053,
    0x6C6F7065, 0x0, 0x83688389, 0x83538393, 0x8358838D, 0x815B8376, 0x0, 0x47455220, /* fzgx-allow: A1 retail data bytes */
    0x54726964, 0x656E7400, 0x46524520, 0x54726964, 0x656E7400, 0x53504120, 0x54726964, 0x656E7400,
    0x49544120, 0x54726964, 0x656E7400, 0x83678389, 0x83438366, 0x83938367, 0x0, 0x47455220,
    0x4C617465, 0x72616C20, 0x53686966, 0x74000000, 0x46524520, 0x4C617465, 0x72616C20, 0x53686966,
    0x74000000, 0x53504120, 0x4C617465, 0x72616C20, 0x53686966, 0x74000000, 0x49544120, 0x4C617465,
    0x72616C20, 0x53686966, 0x74000000, 0x83898365, 0x8389838B, 0x83568374, 0x83670000, 0x47455220,
    0x53757266, 0x61636520, 0x536C6964, 0x65000000, 0x46524520, 0x53757266, 0x61636520, 0x536C6964,
    0x65000000, 0x53504120, 0x53757266, 0x61636520, 0x536C6964, 0x65000000, 0x49544120, 0x53757266,
    0x61636520, 0x536C6964, 0x65000000, 0x8354815B, 0x83748346, 0x83588358, 0x83898343, 0x83680000,
    0x47455220, 0x4F726465, 0x616C0000, 0x46524520, 0x4F726465, 0x616C0000, 0x53504120, 0x4F726465,
    0x616C0000, 0x49544120, 0x4F726465, 0x616C0000, 0x8349815B, 0x83668342, 0x815B838B, 0x0, /* fzgx-allow: A1 retail data bytes */
    0x47455220, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x46524520, 0x536C696D, 0x2D6C696E,
    0x6520536C, 0x69747300, 0x53504120, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x49544120,
    0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x8358838A, 0x83808389, 0x83438393, 0x8358838A,
    0x83628367, 0x0, 0x47455220, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300, 0x46524520,
    0x446F7562, 0x6C652042, 0x72616E63, 0x68657300, 0x53504120, 0x446F7562, 0x6C652042, 0x72616E63,
    0x68657300, 0x49544120, 0x446F7562, 0x6C652042, 0x72616E63, 0x68657300, 0x835F8375, 0x838B8375,
    0x83898393, 0x83600000, 0x47455220, 0x53637265, 0x77204472, 0x69766500, 0x46524520, 0x53637265,
    0x77204472, 0x69766500, 0x53504120, 0x53637265, 0x77204472, 0x69766500, 0x49544120, 0x53637265,
    0x77204472, 0x69766500, 0x8358834E, 0x838A8385, 0x815B8368, 0x83898343, 0x83750000, 0x47455220, /* fzgx-allow: A1 retail data bytes */
    0x4D657465, 0x6F722053, 0x74726561, 0x6D000000, 0x46524520, 0x4D657465, 0x6F722053, 0x74726561,
    0x6D000000, 0x53504120, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000, 0x49544120, 0x4D657465,
    0x6F722053, 0x74726561, 0x6D000000, 0x83818365, 0x83498358, 0x8367838A, 0x815B8380, 0x0, /* fzgx-allow: A1 retail data bytes */
    0x47455220, 0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x46524520, 0x43796C69, 0x6E646572,
    0x20576176, 0x65000000, 0x53504120, 0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x49544120,
    0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x8356838A, 0x8393835F, 0x815B8345, 0x8346815B, /* fzgx-allow: A1 retail data bytes */
    0x83750000, 0x47455220, 0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x46524520, 0x5468756E,
    0x64657220, 0x526F6164, 0x0, 0x53504120, 0x5468756E, 0x64657220, 0x526F6164, 0x0,
    0x49544120, 0x5468756E, 0x64657220, 0x526F6164, 0x0, 0x83548393, 0x835F815B, 0x838D815B,
    0x83680000, 0x47455220, 0x53706972, 0x616C0000, 0x46524520, 0x53706972, 0x616C0000, 0x53504120,
    0x53706972, 0x616C0000, 0x49544120, 0x53706972, 0x616C0000, 0x83588370, 0x83438389, 0x838B0000,
    0x47455220, 0x536F6E69, 0x63204F76, 0x616C0000, 0x46524520, 0x536F6E69, 0x63204F76, 0x616C0000,
    0x53504120, 0x536F6E69, 0x63204F76, 0x616C0000, 0x49544120, 0x536F6E69, 0x63204F76, 0x616C0000,
    0x835C836A, 0x8362834E, 0x8349815B, 0x836F838B, 0x0}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0, lbl_1_data_2B47C__fzgx_offset_0, lbl_1_data_2B48C__fzgx_offset_0, lbl_1_data_2B49C__fzgx_offset_0, lbl_1_data_2B4AC__fzgx_offset_0,
    lbl_1_data_2B4BC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B16C__fzgx_offset_0,
    lbl_1_data_2B4CC__fzgx_offset_0, lbl_1_data_2B4DC__fzgx_offset_0, lbl_1_data_2B4EC__fzgx_offset_0, lbl_1_data_2B4FC__fzgx_offset_0, lbl_1_data_2B50C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B520__fzgx_offset_0, lbl_1_data_2B530__fzgx_offset_0, lbl_1_data_2B540__fzgx_offset_0, lbl_1_data_2B550__fzgx_offset_0,
    lbl_1_data_2B560__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0,
    lbl_1_data_2B574__fzgx_offset_0, lbl_1_data_2B584__fzgx_offset_0, lbl_1_data_2B594__fzgx_offset_0, lbl_1_data_2B5A4__fzgx_offset_0, lbl_1_data_2B5B4__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B5C4__fzgx_offset_0, lbl_1_data_2B5D4__fzgx_offset_0,
    lbl_1_data_2B5E4__fzgx_offset_0, lbl_1_data_2B5F4__fzgx_offset_0, lbl_1_data_2B604__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0, lbl_1_data_2B614__fzgx_offset_0, lbl_1_data_2B624__fzgx_offset_0, lbl_1_data_2B634__fzgx_offset_0, lbl_1_data_2B644__fzgx_offset_0,
    lbl_1_data_2B654__fzgx_offset_0, lbl_1_data_2B1A8__fzgx_offset_0, lbl_1_data_2B664__fzgx_offset_0, lbl_1_data_2B678__fzgx_offset_0, lbl_1_data_2B68C__fzgx_offset_0, lbl_1_data_2B6A0__fzgx_offset_0, lbl_1_data_2B6B4__fzgx_offset_0, lbl_1_data_2B1B8__fzgx_offset_0,
    lbl_1_data_2B6C8__fzgx_offset_0, lbl_1_data_2B6D8__fzgx_offset_0, lbl_1_data_2B6E8__fzgx_offset_0, lbl_1_data_2B6F8__fzgx_offset_0, lbl_1_data_2B708__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B718__fzgx_offset_0, lbl_1_data_2B728__fzgx_offset_0, lbl_1_data_2B738__fzgx_offset_0, lbl_1_data_2B748__fzgx_offset_0,
    lbl_1_data_2B758__fzgx_offset_0, lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B768__fzgx_offset_0, lbl_1_data_2B77C__fzgx_offset_0, lbl_1_data_2B790__fzgx_offset_0, lbl_1_data_2B7A4__fzgx_offset_0, lbl_1_data_2B7B8__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0,
    lbl_1_data_2B7CC__fzgx_offset_0, lbl_1_data_2B7E0__fzgx_offset_0, lbl_1_data_2B7F4__fzgx_offset_0, lbl_1_data_2B808__fzgx_offset_0, lbl_1_data_2B81C__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B830__fzgx_offset_0, lbl_1_data_2B840__fzgx_offset_0,
    lbl_1_data_2B850__fzgx_offset_0, lbl_1_data_2B860__fzgx_offset_0, lbl_1_data_2B870__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0, lbl_1_data_2B884__fzgx_offset_0, lbl_1_data_2B894__fzgx_offset_0, lbl_1_data_2B8A4__fzgx_offset_0, lbl_1_data_2B8B4__fzgx_offset_0,
    lbl_1_data_2B8C4__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B8D8__fzgx_offset_0, lbl_1_data_2B8EC__fzgx_offset_0, lbl_1_data_2B900__fzgx_offset_0, lbl_1_data_2B914__fzgx_offset_0,
    lbl_1_data_2B928__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B93C__fzgx_offset_0, lbl_1_data_2B948__fzgx_offset_0,
    lbl_1_data_2B954__fzgx_offset_0, lbl_1_data_2B960__fzgx_offset_0, lbl_1_data_2B96C__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0, lbl_1_data_2B97C__fzgx_offset_0, lbl_1_data_2B990__fzgx_offset_0, lbl_1_data_2B9A4__fzgx_offset_0, lbl_1_data_2B9B8__fzgx_offset_0,
    lbl_1_data_2B9CC__fzgx_offset_0, lbl_1_data_2B230__fzgx_offset_0, lbl_1_data_2B9DC__fzgx_offset_0, lbl_1_data_2B9F0__fzgx_offset_0, lbl_1_data_2BA04__fzgx_offset_0, lbl_1_data_2BA18__fzgx_offset_0, lbl_1_data_2BA2C__fzgx_offset_0, lbl_1_data_2B240__fzgx_offset_0,
    lbl_1_data_2BA40__fzgx_offset_0, lbl_1_data_2BA4C__fzgx_offset_0, lbl_1_data_2BA58__fzgx_offset_0, lbl_1_data_2BA64__fzgx_offset_0, lbl_1_data_2BA70__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2BA80__fzgx_offset_0, lbl_1_data_2BA94__fzgx_offset_0,
    lbl_1_data_2BAA8__fzgx_offset_0, lbl_1_data_2BABC__fzgx_offset_0, lbl_1_data_2BAD0__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2BAE8__fzgx_offset_0, lbl_1_data_2BAFC__fzgx_offset_0, lbl_1_data_2BB10__fzgx_offset_0, lbl_1_data_2BB24__fzgx_offset_0,
    lbl_1_data_2BB38__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0,
    lbl_1_data_2BB48__fzgx_offset_0, lbl_1_data_2BB58__fzgx_offset_0, lbl_1_data_2BB68__fzgx_offset_0, lbl_1_data_2BB78__fzgx_offset_0, lbl_1_data_2BB88__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2BB9C__fzgx_offset_0, lbl_1_data_2BBB0__fzgx_offset_0,
    lbl_1_data_2BBC4__fzgx_offset_0, lbl_1_data_2BBD8__fzgx_offset_0, lbl_1_data_2BBEC__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0, lbl_1_data_2BC00__fzgx_offset_0, lbl_1_data_2BC14__fzgx_offset_0, lbl_1_data_2BC28__fzgx_offset_0, lbl_1_data_2BC3C__fzgx_offset_0,
    lbl_1_data_2BC50__fzgx_offset_0, lbl_1_data_2B294__fzgx_offset_0, lbl_1_data_2BC64__fzgx_offset_0, lbl_1_data_2BC78__fzgx_offset_0, lbl_1_data_2BC8C__fzgx_offset_0, lbl_1_data_2BCA0__fzgx_offset_0, lbl_1_data_2BCB4__fzgx_offset_0, lbl_1_data_2B2A4__fzgx_offset_0,
    lbl_1_data_2BCC4__fzgx_offset_0, lbl_1_data_2BCD0__fzgx_offset_0, lbl_1_data_2BCDC__fzgx_offset_0, lbl_1_data_2BCE8__fzgx_offset_0, lbl_1_data_2BCF4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0,
    lbl_1_data_2BD20__fzgx_offset_0, lbl_1_data_2BD30__fzgx_offset_0, lbl_1_data_2BD40__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0, lbl_1_data_2BD20__fzgx_offset_0, lbl_1_data_2BD30__fzgx_offset_0,
    lbl_1_data_2BD40__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0}, {0x1020304,
    0x10203, 0x4050607, 0x8090A0B, 0xC0D0E0F, 0x10111213, 0x14151617, 0x18191A1B, 0x1C1D1E1F,
    0x20212223, 0x10200, 0x10203, 0x4050600, 0x10203, 0x4050607, 0x42494746, 0x49534830,
    0x31000000, 0x574F524D, 0x0, 0x4B494E47, 0x5F434F42, 0x52410000, 0x53414E44, 0x5F464953,
    0x48000000, 0x53414E44, 0x5F424952, 0x44000000}
}};
#else
/* retail lbl_1_data_2A7E0 itself: fn_1_9BBE4 reads the stores the stage code makes to it */
#define fzgx_pool_init_fzgx_obj_burner_state (*(union { BurnerState v; } *)&lbl_1_data_2A7E0)
#endif
#if FZGX_RETAIL_LAYOUT
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        void *p_0[1]; u32 w_4[1]; void *p_8[2]; u32 w_10[1]; void *p_14[2]; u32 w_1C[1];
        void *p_20[2]; u32 w_28[1]; void *p_2C[2]; u32 w_34[1]; void *p_38[1]; u32 w_3C[2];
        void *p_44[1];
    } r;
    u32 w[18]; BurnerTypeEntry v[6];
} fzgx_pool_init_fzgx_obj_burner_types = {{
    {lbl_1_data_2C7F8__fzgx_offset_0}, {0x3}, {lbl_1_data_2C7BC__fzgx_offset_0, lbl_1_data_2C804__fzgx_offset_0}, {0x9}, {lbl_1_data_2C7C0__fzgx_offset_0, lbl_1_data_2C80C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2C7E4__fzgx_offset_0, lbl_1_data_2C818__fzgx_offset_0}, {0x1}, {lbl_1_data_2C7E8__fzgx_offset_0, lbl_1_data_2C824__fzgx_offset_0}, {0x1}, {lbl_1_data_2C7F0__fzgx_offset_0}, {0x0,
    0x0}, {lbl_1_data_2C86C__fzgx_offset_0}
}};
#else
/* the five {name, count, index list} entries are the tail of lbl_1_data_2C824 (fn_1_9D420 walks them the same
   way); a pointer-widened copy of the retail words made every entry read a pointer half as its count */
#include "rel/main_rel/data/lbl_1_data_2C824.h"
_Static_assert(sizeof(Data_lbl_1_data_2C824) == 0x10 + 5 * sizeof(BurnerTypeEntry), "lbl_1_data_2C824 entries");
#define fzgx_pool_init_fzgx_obj_burner_types (*(union { BurnerTypeEntry v[5]; } *)&lbl_1_data_2C824.at_C)
#endif
static union { u8 v[0x8]; u32 w[2]; } fzgx_pool_init_fzgx_obj_burner_pad_27B8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x00, 0x00, 0x00, 0x01, 0x44, 0x61
}};
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[2]; void *p_14[1]; u32 w_18[2]; } r; u32 w[8]; u8 v[0x20]; } fzgx_pool_init_fzgx_obj_burner_fx_27C0 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x102, 0x1}, {lbl_1_data_2C870__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43C80000}
}};
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[2]; void *p_14[1]; u32 w_18[2]; } r; u32 w[8]; u8 v[0x20]; } fzgx_pool_init_fzgx_obj_burner_fx_27E0 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x102, 0x1}, {lbl_1_data_2C890__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43480000}
}};
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[2]; void *p_8[1]; u32 w_C[2]; void *p_14[1]; u32 w_18[3]; void *p_24[1];
        u32 w_28[2];
    } r;
    u32 w[12]; u8 v[0x30];
} fzgx_pool_init_fzgx_obj_burner_fx_2800 = {{
    {0x102, 0x1}, {lbl_1_data_2C8B0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x447A0000,
    0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x43FA0000}
}};
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[164]; } r; u32 w[167]; u8 v[0x29C]; } fzgx_pool_init_fzgx_obj_burner_fx_2830 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x3, 0x2}, {lbl_1_data_2C8D0__fzgx_offset_0}, {0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43960000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x42C80000, 0x43480000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x1, 0x43960000, 0x44160000, 0x1, 0x1, 0x43FA0000, 0x447A0000,
    0x1, 0x1, 0x43480000, 0x43C80000, 0x1, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43FA0000, 0x442F0000,
    0x1, 0x1, 0x43C80000, 0x44480000, 0x0, 0x1, 0x44BB8000, 0x451C4000,
    0x0, 0x1, 0x447A0000, 0x44BB8000, 0x0, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x42C80000, 0x43480000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x1, 0x43FA0000, 0x447A0000, 0x0, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x1, 0x43FA0000, 0x447A0000, 0x1, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x1, 0x42C80000, 0x43480000, 0x1, 0x1, 0x42C80000, 0x43960000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43FA0000,
    0x1, 0x1, 0x43FA0000, 0x447A0000, 0x0, 0x1, 0x451C4000, 0x453B8000,
    0x1, 0x1, 0x43960000, 0x44160000, 0x1, 0x1, 0x43480000, 0x43960000,
    0x0, 0x1, 0x447A0000, 0x44FA0000, FZGX_BE32_WORD(0x6261636B), FZGX_BE32_WORD(0x67726F75), FZGX_BE32_WORD(0x6E642E63), 0x0,
    FZGX_BE32_WORD(0x25732573), FZGX_BE32_WORD(0x2E74706C), FZGX_BE32_WORD(0x2E6C7A00), FZGX_BE32_WORD(0x62672F00), FZGX_BE32_WORD(0x25732573), FZGX_BE32_WORD(0x2E676D61), FZGX_BE32_WORD(0x2E6C7A00)}
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[1]; void *p_4[1]; u32 w_8[1]; } r; u32 w[3]; BurnerResourceData v; } fzgx_pool_init_fzgx_obj_burner_res_a = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0}
}};
#else
/* element 0 of the owner's course elements: the host pointer width gives it its own stride */
#define fzgx_pool_init_fzgx_obj_burner_res_a (*(BurnerResourceView *)&lbl_1_data_2CB8C.elems[0])
#endif
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[2]; void *p_8[1]; u32 w_C[3]; void *p_18[1]; u32 w_1C[3]; void *p_28[1];
        u32 w_2C[2];
    } r;
    u32 w[13]; u8 v[0x34];
} fzgx_pool_init_fzgx_obj_burner_pad_2AD8 = {{
    {0x43700000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x43960000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0,
    0x443B8000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x447A0000}
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[1]; } r; u32 w[4]; BurnerSavedResource v; } fzgx_pool_init_fzgx_obj_burner_saved_a = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x41, 0x4}, {lbl_1_data_2CB8C__fzgx_offset_0}, {0x0}
}};
#else
#define fzgx_pool_init_fzgx_obj_burner_saved_a (*(BurnerSavedView *)&lbl_1_data_2CB8C.group)
#endif
#ifdef __MWERKS__
static union { struct { u32 w_0[1]; void *p_4[1]; u32 w_8[1]; } r; u32 w[3]; BurnerResourceData v; } fzgx_pool_init_fzgx_obj_burner_res_b = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0}
}};
#else
/* element 0 of the owner's course elements: the host pointer width gives it its own stride */
#define fzgx_pool_init_fzgx_obj_burner_res_b (*(BurnerResourceView *)&lbl_1_data_2CBDC.elems[0])
#endif
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[2]; void *p_8[1]; u32 w_C[3]; void *p_18[1]; u32 w_1C[3]; void *p_28[1];
        u32 w_2C[2];
    } r;
    u32 w[13]; u8 v[0x34];
} fzgx_pool_init_fzgx_obj_burner_pad_2B28 = {{
    {0x43160000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x437A0000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0,
    0x43FA0000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x442F0000}
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[1]; } r; u32 w[4]; BurnerSavedResource v; } fzgx_pool_init_fzgx_obj_burner_saved_b = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x41, 0x4}, {lbl_1_data_2CBDC__fzgx_offset_0}, {0x0}
}};
#else
#define fzgx_pool_init_fzgx_obj_burner_saved_b (*(BurnerSavedView *)&lbl_1_data_2CBDC.group)
#endif

#define BURNER_GROUP_A 25
#define BURNER_GROUP_B 42

extern s32 fn_1_15578(void *, fn_1_11544_LiveCamVec *, void *, void *, u32, void *, s32, sptr, sptr, void *);

static const union { u32 w[3]; const u32 v[3]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x0, 0x0
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41FC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0
}};
static const u32 fn_1_9BBE4__fzgx_pool_rodata_lbl_1_rodata_4200[12] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4AD21D10, 0x0, 0x43300000, 0x0, 0xFF, 0x0, 0x43300000, 0x80000000,  /* fzgx-allow: A1 retail data bytes */
    0x42700000, 0x0, 0x3FE00000, 0x0
};
static const union { u32 w[3]; const u32 v[3]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_40 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FF00000, 0x0, 0x43360B61
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_4C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_50 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_4244 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3F800000
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_58 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3ECCCCCD
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_5C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3C888889
}};
static const union { u32 w[4]; const u32 v[4]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_60 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0xC7AFC800, 0x42C80000, 0xC3C88000, 0xBDCCCCCD
}};
#pragma section code_type ".fzgxpool"
static void fzgx_data_layout_lbl_1_data_2A0C0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: data section reaches three references first */
    s = fzgx_pool_init_fzgx_obj_lbl_1_data_2A0C0.v[0];
    s = *(u8 *)&fzgx_pool_init_fzgx_obj_burner_state.v;
    s = *(u8 *)fzgx_pool_init_fzgx_obj_burner_types.v;
}
static void fzgx_data_layout_lbl_1_rodata_41F0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41FC.v;
    s = *(u8 *)fn_1_9BBE4__fzgx_pool_rodata_lbl_1_rodata_4200;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_40.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_4C.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_50.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_4244.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_58.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_5C.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_60.v;
}
#pragma section code_type ".text"

#define K_ONE (*(f32 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_4244.v)
#define K_ZERO (*(f32 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41FC.v)
#define STATE (*state)
#define BURNER_MAX(a, b) ((a) > (b) ? (a) : (b))

void fn_1_9BBE4(void *arg0, uptr arg1, u32 arg2, Fn183D28Vec3 *arg3) {
    s32 v0;
    u32 v16;
    BurnerState *state;
    u32 v15;
    s32 texture_active;
    s16 v14;
    s32 light_active;
    uptr previous;
    s32 v33;
    uptr v31;
    uptr v32;
    s32 v18;
#define v19 arg1
    void *v10;
    u32 v12;
#define v13 arg0
    u32 v17;
    f32 v20;
    uptr v21;
    u32 v26; uptr v27; u32 v29;
    void *v30;
#define v28 v31
#define v34 arg1
    uptr v35; uptr v36;
    void *v37;
    uptr *light_table;
    u8 *color;
    Vec3f loc_48;
    Sig_fn_1_D7724_Vec3Bits loc_3C;
    u32 loc_30[3];
    f32 loc_2C;
    u32 loc_28;
    f32 loc_24;
    f32 loc_20;
    u32 loc_1C;
    u32 loc_18;
    u32 loc_14;
    u32 loc_10;
    s32 loc_54;
    uptr *light;

#ifndef __MWERKS__
    /* the only COLI_HDR uses are under `arg3 == 0` (the bg_tow draws pass a matrix and never reach them) */
    if (arg3 == 0 && COLI_HDR == NULL) {
        return;
    }
    /* phys.c passes COLI_HDR->sub54, which is NULL for a course without placed objects */
    if (arg0 == NULL) {
        return;
    }
#endif
    previous = 0;
    texture_active = 0;
    v14 = 0;
    v0 = 0;
    if (fzgx_pool_init_fzgx_obj_burner_state.v.unk_90 != 0 && FN_1_9D230_ARG(*(u32 *)arg0) != 0) {
        v0 = 1;
    }
    loc_54 = 0;
    fn_1_566EC(1, 255);
    fn_800720B0(0);
    if (arg3 == 0) {
        GXInvalidateTexAll();
        if (fn_1_7B054() == 17 && fn_1_6F84() != 0
#ifndef __MWERKS__
            && COLI_HDR != NULL
#endif
            ) {
            /* the pointer is re-read after the first struct store (it may alias) */
            loc_54 = 1;
            fzgx_pool_init_fzgx_obj_burner_res_a.v.c = COLI_HDR->groups[BURNER_GROUP_A].elems->unk_8;
            fzgx_pool_init_fzgx_obj_burner_res_b.v.c = COLI_HDR->groups[BURNER_GROUP_B].elems->unk_8;
            lbl_1_bss_6EA58 = COLI_HDR->groups[BURNER_GROUP_A];
            lbl_1_bss_6EA68 = COLI_HDR->groups[BURNER_GROUP_B];
            COLI_HDR->groups[BURNER_GROUP_A] = fzgx_pool_init_fzgx_obj_burner_saved_a.v;
            COLI_HDR->groups[BURNER_GROUP_B] = fzgx_pool_init_fzgx_obj_burner_saved_b.v;
        }
    }
    v10 = (u8 *)arg0 + arg1 * BO_SIZE;
    state = &fzgx_pool_init_fzgx_obj_burner_state.v;
    light_table = state->lights;
    color = state->color;
    v12 = (u32)(arg1 << 12);
    v13 = v10;
    v15 = (u32)arg1;
    v16 = v12;
    while ((s32)v15 <= (s32)arg2) {
        if ((*(u32 *)v13 & 0x40000) != 0 || *(uptr *)((u8 *)v13 + BO_LIST) != 0)
            fn_1_9AF80((fn_1_9AF80_Obj *)v13, 1, 0);
        v17 = *(u32 *)v13;
        if ((v17 & 0x800000) == 0) goto next; /* Keep the verified branch to next. */
        if ((*(u32 *)((u8 *)v13 + BO_MASK) & STATE.unk_50) == 0) goto next; /* Keep the verified branch to next. */
        if ((v17 & 0xE0) != 0 && (v17 & STATE.unk_48) == 0) goto next; /* Keep the verified branch to next. */
        if ((v17 & 0x80000000) != 0) goto next; /* Keep the verified branch to next. */
        if (arg3 != 0) {
            lbl_8006DFE8(arg3);
            v20 = K_ONE;
        } else {
            if ((v17 & 0x100000) != 0) {
                lbl_8006D1BC((v16 + (STATE.unk_44 << 8)), &loc_24, &loc_20);
                lbl_8006D9E8(loc_24, K_ZERO, loc_20);
            } else {
                lbl_8006DCA4();
            }
            v21 = *(uptr *)((u8 *)v13 + BO_MTX);
            if (v21 != 0) {
                lbl_8006DFC4((void *)v21);
            } else {
                lbl_8006E0A4((u8 *)v13 + BO_POS);
                mathutil_mtxA_rotate_z(*(s16 *)((u8 *)v13 + BO_ROT + 4));
                mathutil_mtxA_rotate_y(*(s16 *)((u8 *)v13 + BO_ROT + 2));
                mathutil_mtxA_rotate_x(*(s16 *)((u8 *)v13 + BO_ROT));
                lbl_8006E13C((u8 *)v13 + BO_SCALE);
            }
            /* the field reads stay expression temporaries (CSE'd by the
               compiler) so the conditional result is copied into v20 */
#define SCALE_X (*(f32 *)((u8 *)v13 + BO_SCALE))
#define SCALE_Y (*(f32 *)((u8 *)v13 + BO_SCALE + 4))
#define SCALE_Z (*(f32 *)((u8 *)v13 + BO_SCALE + 8))
            v20 = BURNER_MAX(BURNER_MAX(SCALE_X, SCALE_Y), SCALE_Z);
            v26 = *(u32 *)v13;
            if ((v26 & 0x300) != 0) fn_1_9CCE8((v26 >> 8) & 3);
        }
        v27 = *(uptr *)((u8 *)v13 + BO_MODEL);
        if ((*(u32 *)v27 & 0x100) != 0) {
            v29 = STATE.unk_88;
            if (v29 == 1) v30 = fzgx_pool_init_fzgx_obj_burner_fx_27C0.v;
            else {
                v30 = fzgx_pool_init_fzgx_obj_burner_fx_2800.v;
                if (v29 == 2) v30 = fzgx_pool_init_fzgx_obj_burner_fx_27E0.v;
            }
            v28 = (uptr)fn_1_7A240((void *)v27, &loc_28, &loc_2C, v30, v20);
        } else if (STATE.unk_88 >= 3) {
            if (v0 != 0 && (*(u32 *)v13 & 0x200000) == 0 && (*(u32 *)v27 & 0x40) == 0) {
                v28 = (uptr)fn_1_7A240((void *)v27, &loc_28, &loc_2C, fzgx_pool_init_fzgx_obj_burner_fx_2830.v, v20);
            } else if ((*(u32 *)v27 & 0x41) != 0) {
                v28 = (uptr)fn_1_79E54((void *)v27, &loc_28, &loc_2C, STATE.unk_54, v20);
            } else {
                v28 = fn_1_79C88((EffectManager *)v27, &loc_28, STATE.unk_54, v20);
                loc_2C = K_ONE;
            }
        } else if ((*(u32 *)v27 & 0x41) != 0) {
            v28 = (uptr)fn_1_79E54((void *)v27, &loc_28, &loc_2C, STATE.unk_54, v20);
        } else {
            v28 = fn_1_79C88((EffectManager *)v27, &loc_28, STATE.unk_54, v20);
            loc_2C = K_ONE;
        }
        v31 = v28;
        if ((*(u32 *)v13 & 0x40000000) != 0)
            v31 = FZGX_MMU_ADDR(*(u32 *)(*(uptr *)(lbl_1_bss_38460[2] + 8) + 0x100));
        if (v31 == 0) goto next; /* Keep the verified branch to next. */
        loc_2C = (f32)(loc_2C * (BURNER_POOL_F64(fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_40.v) - *(f32 *)((u8 *)v13 + BO_ALPHA)));
        if ((*(u32 *)v13 & 0x400) != 0)
            fn_1_9CD6C(GCMF_CENTER(v31), GCMF_RADIUS(v31) * v20);
        v32 = *(uptr *)((u8 *)v13 + BO_DEST);
        v33 = FZGX_BE32_LOAD((u8 *)v31 + 4) & 0xC;
        if (v33 != 0) {
            v35 = *(uptr *)((u8 *)v13 + BO_LIST);
#ifndef __MWERKS__
            /* a model whose flags want a bone list on a record that has none: retail reads low memory. The later reads of the slot
               (v36, the entries[] lookups) name the member again, so each path is tested as it is read */
            if (v35 == 0) goto next; /* host-only skip to next, like the retail owner test below */
            if (*(uptr *)((u8 *)v13 + BO_LIST) == 0) goto next; /* host-only skip to next */
            if (((fn_1_9AF80_List *)*(uptr *)((u8 *)v13 + BO_LIST))->owner == 0) goto next; /* host-only skip to next */
            if (((fn_1_9AF80_List *)*(uptr *)((u8 *)v13 + BO_LIST))->owner->entries == 0) goto next; /* host-only skip to next */
#endif
            if (((fn_1_9AF80_List *)v35)->owner == 0) goto next; /* Keep the verified branch to next. */
#ifndef __MWERKS__
            if (((fn_1_9AF80_List *)v35)->owner->entries == 0) goto next; /* host-only skip to next */
#endif
            lbl_8006DAEC();
            v36 = *(uptr *)((u8 *)v13 + BO_LIST);
            if (*(s32 *)v36 == 1) {
                if (v14 < 4) {
                    lbl_8006DAEC();
                    lbl_8006DFC4(((fn_1_9AF80_List *)*(uptr *)((u8 *)v13 + BO_LIST))->owner->entries[29].mtx);
                    psvec_set(&loc_48, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                    lbl_8006DCA4();
                    v37 = &loc_48;
                    fn_8006E250((Vec3f *)v37, (Vec3f *)v37);
                    fn_1_D7724(&loc_3C, v14);
                    loc_18 = fn_1_20A5C(&loc_48, &loc_1C);
                    if (fn_1_15578(&loc_48, (fn_1_11544_LiveCamVec *)&loc_3C, &loc_1C, loc_30, 0x440200, &loc_18, 1, 0, 0, 0) != 0)
                        fn_1_D7758((Vec *)&loc_48, K_ONE);
                    fn_1_D76F0((f32 *)&loc_48, v14);
                    v14++;
                    lbl_8006DB30();
                }
            } else if (*(s32 *)v36 == 3) {
                if (v14 < 4) {
                    lbl_8006DAEC();
                    lbl_8006DFC4(((fn_1_9AF80_List *)*(uptr *)((u8 *)v13 + BO_LIST))->owner->entries[5].mtx);
                    psvec_set(&loc_48, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                    lbl_8006DCA4();
                    fn_8006E250(&loc_48, &loc_48);
                    fn_1_D7724(&loc_3C, v14);
                    loc_18 = fn_1_20A5C(&loc_48, &loc_1C);
                    if (fn_1_15578(&loc_48, (fn_1_11544_LiveCamVec *)&loc_3C, &loc_1C, loc_30, 0x440200, &loc_18, 1, 0, 0, 0) != 0)
                        fn_1_D7758((Vec *)&loc_48, (*(f32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_58.v))));
                    fn_1_D76F0((f32 *)&loc_48, v14);
                    v14++;
                    lbl_8006DB30();
                }
            }
            v35 = *(uptr *)((u8 *)v13 + BO_LIST);
            /* the scratch pointer walks from the model table to the entry; the
               in-place advance keeps the member offset out of the index product */
            v37 = ((fn_1_9AF80_List *)v35)->owner->entries;
            v37 = (MotaBone *)v37 + fzgx_pool_init_fzgx_obj_burner_types.v[*(u32 *)v35].unk_4;
            lbl_8006DFC4(((MotaBone *)v37)->mtx);
            v34 = fn_1_54F5C(GCMF_CENTER(v31), GCMF_RADIUS(v31), v20);
            lbl_8006DB30();
        } else {
            v34 = fn_1_54F5C(GCMF_CENTER(v31), GCMF_RADIUS(v31), v20);
        }
        if ((s32)v34 == 0) goto next; /* Keep the verified branch to next. */
        fn_80072558();
        light_active = 0;
        if ((*(u32 *)v13 & 0xE000000) != 0) {
            for (v18 = 0, light = light_table; v18 < 3; v18++, light++) {
                if (*light != 0 && ((__rlwnm(*(u32 *)v13, (32 - (v18 + 25)) & 31, 31, 31))) != 0) {
                    fn_1_5638C(*light);
                    light_active = 1;
                }
            }
        }
        { const u32 *c;
        if ((*(u32 *)v13 & 0x1000000) != 0) {
            c = (const u32 *)color;
        } else {
            loc_14 = (*(u32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_4C.v)));
            c = &loc_14;
        }
        fn_1_5631C(c);
        }
        if (v32 != 0 && (*(u32 *)v13 & 0x1E000) != 0) {
            f32 factor = (*(f32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_5C.v)));
            for (v19 = v32, v18 = 0; v18 < 4; v18++, v19 += sizeof(uptr)) {
                uptr p = *(uptr *)v19;
                if (p != 0) {
                    f32 t = factor * STATE.unk_1C;
                    fn_1_5616C(v18, *(f32 *)p * t, *(f32 *)(p + 4) * t);
                }
            }
            texture_active = 1;
        } else if (texture_active != 0) {
            texture_active = 0;
            fn_1_56018(0);
        }
        if ((*(u32 *)v13 & 0x800) != 0) fn_1_56000(1, 3, 0);
        fn_1_55FC4(v20);
        fn_1_55FF0(loc_2C);
        v17 = *(u32 *)v13;
        if ((v17 & 0x400000) != 0) {
            fn_1_56000(1, 3, 0);
            if (v33 == 0) fn_1_556B8((void *)v31);
            fn_1_56000(1, 3, 1);
            fn_1_55FC4(v20);
            fn_1_55FF0(loc_2C);
            if (STATE.unk_64 != 0)
                fn_1_553C4((void *)v31, STATE.unk_58);
            else {
                lbl_801A66CC->depthOffset = K_ZERO;
                fn_1_55210((void *)v31);
            }
            previous = 0;
        } else if ((v17 & 0x80010) != 0) {
            fn_1_566EC(1, 128);
            if (STATE.unk_64 != 0)
                lbl_801A66CC->depthOffset = (*(f32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_60.v)));
            if (v33 != 0) {
                v35 = *(uptr *)((u8 *)v13 + BO_LIST);
                fn_1_9D3E8((void *)v31, ((fn_1_9AF80_List *)v35)->owner, (void *)fzgx_pool_init_fzgx_obj_burner_types.v[*(u32 *)v35].unk_8);
            } else fn_1_55210((void *)v31);
            fn_1_566EC(1, 255);
            previous = 0;
        } else {
            if (STATE.unk_64 != 0)
                lbl_801A66CC->depthOffset = K_ZERO;
            if (FZGX_BE16_LOAD((u8 *)v31 + 0x1C) == 0 && (loc_28 & 0x18) != 0 && K_ONE == loc_2C) {
                if (previous != v31) fn_80077E0C((void *)v31);
                if ((loc_28 & 0x10) != 0) fn_80076134();
                fn_1_55678((void *)v31);
                previous = v31;
            } else if (v33 != 0) {
                v35 = *(uptr *)((u8 *)v13 + BO_LIST);
                fn_1_9D3E8((void *)v31, ((fn_1_9AF80_List *)v35)->owner, (void *)fzgx_pool_init_fzgx_obj_burner_types.v[*(u32 *)v35].unk_8);
                previous = 0;
            } else if ((*(u32 *)v13 & 0x200000) != 0) {
                fn_1_556B8((void *)v31);
                previous = 0;
            } else if ((**(u32 **)((u8 *)v13 + BO_MODEL) & 0x20) != 0) {
                fn_80077E7C((void *)v31);
                previous = 0;
            } else {
                fn_1_55210((void *)v31);
                previous = 0;
            }
        }
        if ((*(u32 *)v13 & 0x1000000) != 0) {
            loc_10 = (*(u32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_50.v)));
            fn_1_5631C(&loc_10);
        }
        if ((*(u32 *)v13 & 0x800) != 0) fn_1_56000(1, 3, 1);
        if (light_active != 0) fn_1_5638C(0);
next:
        v16 += 0x1000;
        v15++;
        v13 = (u8 *)v13 + BO_SIZE;
    }
    if (texture_active != 0) fn_1_56018(0);
    if (STATE.unk_64 != 0)
        lbl_801A66CC->depthOffset = K_ZERO;
    fn_1_566EC(0, 0);
    if (loc_54 != 0
#ifndef __MWERKS__
        && COLI_HDR != NULL
#endif
        ) {
        COLI_HDR->groups[BURNER_GROUP_A] = lbl_1_bss_6EA58;
        COLI_HDR->groups[BURNER_GROUP_B] = lbl_1_bss_6EA68;
    }
}
#undef K_ONE
#undef K_ZERO
#undef STATE
#undef BURNER_MAX
#undef v19
#undef v13
#undef v28
#undef v34
#undef SCALE_X
#undef SCALE_Y
#undef SCALE_Z
/* fzgx:end fn_1_9BBE4 */

/* fzgx:begin fn_1_9C724 */
/* ColiNode.pad_38 is the u32 draw-group word retail reads at +0x38 (stcoli.c stores it host-endian). */
#define NODE_GROUP_9C724(n) (*(u32 *)(n)->pad_38)


#pragma opt_propagation off

/* Builds the draw-group mask placed objects are tested against (Big Blue swaps its above- and under-water
 * groups by camera height) and records the followed machine and viewport slot for this frame. */
typedef struct {
    u8 pad_0[0xC];
    f32 zero;       /* 0x00C */
    u8 pad_10[0x44];
    f32 one;        /* 0x054 */
    u8 pad_58[0xC];
    f32 hundred;    /* 0x064: 100.0f */
    f32 neg_401;    /* 0x068: -401.0f */
    f32 neg_tenth;  /* 0x06C: -0.1f */
} BurnerPool9C724;

#ifdef __MWERKS__
#define BURNER_POOL_9C724(member) (pool->member)
#else
/* the members of the pool view are these retail literals */
#define BURNER_POOL_9C724_zero lbl_1_rodata_41FC
#define BURNER_POOL_9C724_one lbl_1_rodata_4244[0]
#define BURNER_POOL_9C724_hundred lbl_1_rodata_4244[4]
#define BURNER_POOL_9C724_neg_401 lbl_1_rodata_4244[5]
#define BURNER_POOL_9C724_neg_tenth lbl_1_rodata_4244[6]
#define BURNER_POOL_9C724(member) (BURNER_POOL_9C724_##member)
#endif

void fn_1_9C724(void) {
#ifdef __MWERKS__
    const BurnerPool9C724 *pool = (const BurnerPool9C724 *)&lbl_1_rodata_41F0;
#endif

    fn_1_9C724_Vec eye;
    fn_1_9C724_Vec pos;
    fn_1_9C724_Progress *progress;
    fn_1_9C724_Car *car;
    Obj_1_data_2A7E0 *data;
    u32 viewports;
    s32 slot;
    s32 bits;
    u32 group;
    u32 stored;
    s32 underwater;
    s32 target;
    u32 draw_mask;
    u32 flags;
    u16 car_flag;
    s32 use_alt;
    s32 index;
    ColiModelRef *table;
    ColiNode *part;
    s32 t;
    u32 off;
    u32 root_group;
    f32 z;

    viewports = fn_1_58C4();
    slot = ((s32)fn_1_5910());
    target = camera_get_mode();
    lbl_1_data_2CC2C = target;
    if (target == 0xFF) {
        target = -1;
    }
    underwater = 0;
    if (lbl_1_data_2A7E0.unk_0 == 4) {
        lbl_8006DAEC();
        lbl_8006DCA4();
        fn_8006E294( (fn_1_9CCE8_Vec3 *)(fn_1_9C724_Vec *)(&eye));
        lbl_8006DB30();
        if ((fn_1_7B054() == 14 && eye.y < BURNER_POOL_9C724(hundred)) || (fn_1_7B054() == 27 && eye.y < BURNER_POOL_9C724(neg_401))) {
            underwater = 1;
        }
    }
    bits = 0x80;
    if (target >= 0 && target < fn_1_86624()) {
        t = ((s32)fn_1_8C5DC(target)) + 1;
        if (t <= 1) {
            bits = 0x20;
        } else if (t == 2) {
            bits = 0x40;
        }
    }
    stored = 0;
    group = 0;
    draw_mask = 0;
    if (((s32)lbl_1_data_2A7E0.unk_8C == 0 && lbl_1_data_2A7E0.unk_88 >= 3) || fn_1_7000() != 0 || target == -1) {
        draw_mask = 0x80000000;
    } else if (lbl_1_bss_3BE0 != NULL && target >= 0) {
        car = ((fn_1_9C724_Car *)fn_1_86254(target));
        progress = ((fn_1_9C724_Progress *)fn_1_8627C(target));
        fn_1_862D4(target, (void *)(fn_1_9C724_Vec *)(&pos));
        flags = fn_1_864E8(target);
        car_flag = car != NULL ? car->unk_214 : 0;
        if (progress != NULL && progress->unk_B8[0] >= 0) {
            table = COLI_HDR->models;
            use_alt = 0;
            if (car_flag != 0 && progress->unk_140 >= 0) {
                use_alt = 1;
            }
            index = use_alt ? progress->unk_140 : progress->unk_B8[0];
#ifndef __MWERKS__
            /* a course without a model table (stcoli.c tests ->models): retail reads low memory */
            part = NULL;
            if (table != NULL)
#endif
            part = ((ColiNode **)table)[index * (sizeof(ColiModelRef) / sizeof(void *)) + 2];
            if (part != NULL) {
                group = NODE_GROUP_9C724(part);
            }
        }
        if (fn_1_6F84() != 0) {
            if (camera_forward_status() & 0x80000000) {
                (((fn_1_9C724_Vec *)&lbl_1_bss_6EA10))[slot] = pos;
                lbl_1_bss_6EA40[slot] = group;
            } else if (fn_1_12850() == 3) {
                pos = (((fn_1_9C724_Vec *)&lbl_1_bss_6EA10))[slot];
                group = lbl_1_bss_6EA40[slot];
            } else {
                lbl_1_bss_6EA40[slot] |= fn_1_1FC98( (void *)(fn_1_9C724_Vec *)(&pos), 0x7FFFFFFF);
                lbl_1_bss_6EA40[slot] |= group;
                stored = lbl_1_bss_6EA40[slot];
            }
        } else if (((s32)camera_is_mode_0x0b()) != 0) {
            z = BURNER_POOL_9C724(neg_tenth);
            pos.y = BURNER_POOL_9C724(one);
            pos.x = BURNER_POOL_9C724(zero);
            pos.z = z;
#ifndef __MWERKS__
            part = NULL;
            if (COLI_HDR->models != NULL)
#endif
            part = (ColiNode *)COLI_HDR->models->unk_8;
            root_group = part != NULL ? NODE_GROUP_9C724(part) : 0;
            group = root_group;
        } else if (car_flag == 0 && (flags & 0x800)) {
            pos = (((fn_1_9C724_Vec *)&lbl_1_bss_6EA10))[slot];
            group = lbl_1_bss_6EA40[slot];
        } else {
            (((fn_1_9C724_Vec *)&lbl_1_bss_6EA10))[slot] = pos;
            lbl_1_bss_6EA40[slot] = group;
        }
        draw_mask = fn_1_1FC98( (void *)(fn_1_9C724_Vec *)(&pos), 0x7FFFFFFF);
        if (lbl_1_data_2A7E0.unk_0 == 4) {
            if (fn_1_7B054() == 27) {
                draw_mask &= 0x7FFFFFF9;
                draw_mask |= underwater ? 4 : 2;
            } else {
                draw_mask &= 0x7FFFFFCF;
                draw_mask |= underwater ? 0x10 : 0x20;
            }
        }
    }
    draw_mask |= group;
    draw_mask |= stored;
    if (draw_mask == 0) {
        draw_mask = 0x80000000;
    }
    lbl_1_data_2A7E0.unk_48 = bits;
    lbl_1_data_2A7E0.unk_4C = (u32)fn_1_9D260();
    data = &lbl_1_data_2A7E0;
    data->unk_50 = draw_mask;
    data->unk_54 = data->unk_88 > 1;
    data->unk_58 = underwater;
    data->unk_5C = target;
    data->unk_60 = slot;
    off = fn_1_6F84() == 0;
    lbl_1_data_2A7E0.unk_64 = off;
    /* the depth order table (ord_tbl_work.h): split in two halves for the second pass, restored by fn_1_9CC40 */
    lbl_1_data_2A7E0.unk_68 = (uptr)lbl_801A66CC->entries;
    lbl_1_data_2A7E0.unk_6C = lbl_801A66CC->maxEntries;
    if (off) {
        lbl_801A66CC->maxEntries = lbl_801A66CC->maxEntries >> 1;
        lbl_801A66CC->entries += lbl_801A66CC->maxEntries;
    }
    if (viewports == 1 && fn_1_3F0C8() == 42) {
        data->unk_54 = 1;
    }
}

#pragma opt_propagation reset
/* fzgx:end fn_1_9C724 */

/* fzgx:begin fn_1_9CC40 */
void fn_1_9CC40(void) {
    lbl_801A66CC->entries = (OrdTblNode *)lbl_1_data_2A7E0.unk_68;
    lbl_801A66CC->maxEntries = lbl_1_data_2A7E0.unk_6C;
}
/* fzgx:end fn_1_9CC40 */

/* fzgx:begin fn_1_9CC6C */
// Initializes the burner state and copies the current burner position into the global state.
void fn_1_9CC6C(void *arg0, s32 arg1) {
    if (arg0 != 0) {
        fn_1_9DB04();
        fn_1_9C724();
        fn_1_9BBE4(arg0, 0, arg1 - 1, 0);
        lbl_801A66CC->entries = (OrdTblNode *)lbl_1_data_2A7E0.unk_68;
        lbl_801A66CC->maxEntries = lbl_1_data_2A7E0.unk_6C;
    }
}
/* fzgx:end fn_1_9CC6C */

/* fzgx:begin fn_1_9CCE8 */

void fn_1_9CCE8(s32 arg0) {
    fn_1_9CCE8_Vec3 value;
    s32 result;

    switch (arg0) {
    case 1:
        lbl_8006D7B0();
        break;
    case 2:
        fn_8006E294(&value);
        result = lbl_8006D24C(value.z, value.y);
        mathutil_mtxA_rotate_x((result - 0x4000));
        break;
    case 3:
        fn_8006E294(&value);
        result = lbl_8006D24C(value.x, value.z);
        mathutil_mtxA_rotate_y(result);
        break;
    default:
        break;
    }
}
/* fzgx:end fn_1_9CCE8 */

/* fzgx:begin fn_1_9CD6C */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CD6C_Vec3;


#pragma opt_common_subs off
void fn_1_9CD6C(void *arg0, f32 arg1) {
    fn_1_9CD6C_Vec3 value;
    f32 squared;
    f32 length;

    lbl_8006E1B0(arg0, &value);
    squared = value.x * value.x;
    squared = FZGX_FMADDS(value.y, value.y, squared);
    squared = FZGX_FMADDS(value.z, value.z, squared);
    length = lbl_8006D0B4(squared);

    if (length > lbl_1_rodata_4260[0] + arg1) {
        lbl_8006DB74((u8 *)lbl_801A6D00 + 0x60);
        lbl_8006D848((length - arg1) / length);
        lbl_8006DFC4((u8 *)lbl_801A6D00 + 0x60);
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_9CD6C */

/* fzgx:begin fn_1_9CE1C */
typedef struct {
    u32 unk_00; /* 32-bit resource handle */
    u32 name;   /* 32-bit handle of the name string, see FZGX_MMU_ADDR */
} fn_1_9CE1C_BurnerEntry;

typedef struct {
    s32 count;
    u32 unk_04;
    fn_1_9CE1C_BurnerEntry *entries;
} fn_1_9CE1C_BurnerTable;

void *fn_1_9CE1C(const char *arg0, s32 arg1) {
    fn_1_9CE1C_BurnerTable *table;
    fn_1_9CE1C_BurnerEntry *entries;
    s32 found;
    s32 count;
    const char *entry;
    s32 input_length;
    s32 entry_length;

    table = *(fn_1_9CE1C_BurnerTable **)&lbl_1_bss_384B4;
    if (table == 0) {
        return 0;
    }

    entries = table->entries;
    found = 0;

    switch (arg1) {
    case 0:
        count = table->count;
        while (count > 0) {
            entry = (const char *)FZGX_MMU_ADDR(entries->name);
            if (fn_8006FC5C(entry, arg0, (s32)strlen(arg0)) != 0) {
                found = 1;
                break;
            }
            count--;
            entries++;
        }
        break;
    case 1:
        count = table->count;
        while (count > 0) {
            if (fn_8006FC1C((const char *)FZGX_MMU_ADDR(entries->name), arg0) != 0) {
                found = 1;
                break;
            }
            count--;
            entries++;
        }
        break;
    default:
        count = table->count;
        while (count > 0) {
            entry = (const char *)FZGX_MMU_ADDR(entries->name);
            entry_length = (s32)strlen(entry);
            input_length = (s32)strlen(arg0);
            if (input_length <= entry_length &&
                fn_8006FC5C(entry + (entry_length - input_length), arg0, input_length) != 0) {
                found = 1;
                break;
            }
            count--;
            entries++;
        }
        break;
    }

    if (found != 0) {
        return entries;
    }
    return 0;
}
/* fzgx:end fn_1_9CE1C */

/* fzgx:begin fn_1_9CF78 */




typedef struct {
    s32 type;
    const char *str;
} TblEntry;

/* a loaded model's object record (8 bytes in the file): the object, then its name as a 32-bit handle */
typedef struct {
    u32 object;
    u32 name;
} TblObject;

typedef struct {
    s32 count;
    u32 unk4;
    TblObject *entries;
} TblGroup;

void fn_1_9CF78(void *arg0, FilterCallback arg1) {
    s32 n;
    u32 idx;
    TblObject *e;
    TblGroup ***p;
    s32 slen;
    TblEntry *q;
    const char *s;
    s32 ok;
    TblGroup *g;
    s32 res;

    p = (TblGroup ***)&lbl_1_data_2CC30;
    ok = 1;
    while (*p != 0) {
        g = **p;
        if (g == 0) {
            p++;
            continue;
        }
        e = g->entries;
        n = g->count;
        for (; n > 0; n--, e++) {
            s = (const char *)FZGX_MMU_ADDR(e->name);
            slen = (s32)strlen(s);
            q = (TblEntry *)arg0;
            for (idx = 0; q->str != 0; idx++, q++) {
                switch (q->type) {
                case 0:
                    res = fn_8006FC5C(s, q->str, (s32)strlen(q->str));
                    break;
                case 1:
                    res = fn_8006FC1C(s, q->str);
                    break;
                case 2: {
                    s32 len = (s32)strlen(q->str);
                    if (len > slen) {
                        res = 0;
                    } else {
                        res = fn_8006FC5C(s + (slen - len), q->str, len);
                    }
                    break;
                }
                default:
                    res = 0;
                    break;
                }
                if (res != 0) {
                    ok = arg1(idx, e);
                }
                if (ok == 0) {
                    break;
                }
            }
            if (ok == 0) {
                break;
            }
        }
        if (ok == 0) {
            break;
        }
        p++;
    }
}
/* fzgx:end fn_1_9CF78 */

/* fzgx:begin fn_1_9D0EC */
void fn_1_9D0EC(NameEntry *arg0, s32 arg1, NameRule *arg2, s32 (*arg3)(s32, NameEntry *)) {
    s32 len;
    s32 (*cb)(s32, NameEntry *) = arg3;
    NameRule *rules = arg2;
    s32 count = arg1;
    s32 i;
    s32 result;
    NameRule *r;
    char *name;

    result = 1;
    while (count > 0) {
#ifndef __MWERKS__
        if (arg0->link == NULL || arg0->link->holder == NULL) {
            count--;
            arg0++;
            continue;
        }
#endif
        name = (arg0->link)->holder->name;
        len = (s32)strlen(name);
        r = rules;
        i = 0;
        while (r->str != NULL) {
            s32 ok;
            switch (r->type) {
            case 0:
                ok = fn_8006FC5C(name, r->str, (s32)strlen(r->str));
                break;
            case 1:
                ok = fn_8006FC1C(name, r->str);
                break;
            case 2: {
                s32 l = (s32)strlen(r->str);
                if (l > len) {
                    ok = 0;
                } else {
                    ok = fn_8006FC5C(name + (len - l), r->str, l);
                }
                break;
            }
            default:
                ok = 0;
                break;
            }
            if (ok) {
                result = cb(i, arg0);
                if (!result) {
                    break;
                }
            }
            if (!result) {
                break;
            }
            i++;
            r++;
        }
        if (!result) {
            break;
        }
        count--;
        arg0++;
    }
}
/* fzgx:end fn_1_9D0EC */

/* fzgx:begin fn_1_9D230 */
s32 fn_1_9D230(void) {
    return (fn_1_9D260() & 0xC) != 0;
}
/* fzgx:end fn_1_9D230 */

/* fzgx:begin fn_1_9D260 */
u32 fn_1_9D260(void) {
    u32 mode;
    u32 result;

    mode = lbl_1_data_2A7E0.unk_88;
    if (mode >= 1 && mode <= 4) {
        result = 1 << (mode - 1);
    } else {
        result = 1;
    }

    if (mode == 1 && (s16)fn_1_3F0C8() == 0x2a &&
        lbl_1_bss_8E51D != 0xa && lbl_1_bss_8E51D != 0x8) {
        result = 2;
    }

    return result;
}
/* fzgx:end fn_1_9D260 */

/* fzgx:begin fn_1_9D2EC */
void fn_1_9D2EC(void) {
    if (!fn_1_7B074()) {
        fn_8006FDEC();
        if (lbl_1_bss_384B8 != 0) {
            fn_80071718((void *)lbl_1_bss_384B8);
            lbl_1_bss_384B8 = 0;
        }
        if (lbl_1_bss_384B4 != 0) {
            fn_800711A8((void *)lbl_1_bss_384B4);
            lbl_1_bss_384B4 = 0;
        }
    }
}
/* fzgx:end fn_1_9D2EC */

/* fzgx:begin fn_1_9D360 */
// Builds the burner's entry pointers from its index list, then finalizes it.
void fn_1_9D360(Burner *burner, MotaSkel *table, u8 *indices) {
    void **out;
    s32 i;

    out = (void **)fn_80077A18();
    i = 0;
    while (i < burner->count) {
        *out = &table->entries[indices[i]].mtx;
        out++;
        i++;
    }
    fn_80077F8C(burner);
}
/* fzgx:end fn_1_9D360 */

/* fzgx:begin fn_1_9D3E8 */
void fn_1_9D3E8(void *arg0, void *arg1, void *arg2) {
    fn_1_55A84((void (*)(void))fn_1_9D360, arg0, arg1, arg2);
}
/* fzgx:end fn_1_9D3E8 */

/* fzgx:begin fn_1_9D420 */

typedef struct {
    char *unk_0;
    u32 unk_4;
    void *unk_8;
} fn_1_9D420_Entry;

typedef struct {
    u8 pad_0[0x24];
    void *unk_24;
} fn_1_9D420_Skeleton;


/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base (lbl_1_data_2A0C0); the fzgx_pool_gap_ objects span the retail objects in between, and the
 * last gap ends where retail's string literals for this function start (0x2CC38) */
#ifdef __MWERKS__
u32 fn_1_9D420__fzgx_obj_lbl_1_data_2A0C0[4] = {1};
#else
FZGX_OWNER(lbl_1_data_2A0C0);
#define fn_1_9D420__fzgx_obj_lbl_1_data_2A0C0 (*(u32 (*)[4])(lbl_1_data_2A0C0__fzgx_owner + 0x0))
#endif
u8 fn_1_9D420__fzgx_pool_gap_2A0D0[0x2C824 - 0x2A0D0] = {1};
#ifdef __MWERKS__
u8 fn_1_9D420__fzgx_obj_lbl_1_data_2C824[0xC] = {1};
fn_1_9D420_Entry fn_1_9D420__lbl_1_data_2C824__fzgx_offset_C[5] = {{NULL, 1}};
#else
/* the owner's at_C..at_44 members are the five entries; on LP64 they start at 0x10 and are 24 bytes each */
#include "rel/main_rel/data/lbl_1_data_2C824.h"
#define fn_1_9D420__lbl_1_data_2C824__fzgx_offset_C ((fn_1_9D420_Entry *)&lbl_1_data_2C824.at_C)
#if !FZGX_RETAIL_LAYOUT
_Static_assert(sizeof(Data_lbl_1_data_2C824) == 0x10 + 5 * sizeof(fn_1_9D420_Entry), "lbl_1_data_2C824 entries");
#endif
#endif
u8 fn_1_9D420__fzgx_pool_gap_2C86C[0x2CB60 - 0x2C86C] = {1};
#ifdef __MWERKS__
char fn_1_9D420__fzgx_obj_lbl_1_data_2CB60[0x2C] = "background.c";
#else
FZGX_OWNER(lbl_1_data_2CB60);
#define fn_1_9D420__fzgx_obj_lbl_1_data_2CB60 (*(char (*)[44])(lbl_1_data_2CB60__fzgx_owner + 0x0))
#endif
u8 fn_1_9D420__fzgx_pool_gap_2CB8C[0x2CC38 - 0x2CB8C] = {1};

/* looks up the entry named "M<n>" (n from byte 8 of the animator's +0xC record) in its skeleton's +0x24 table
 * and passes its index to fn_1_4270C, index 0 when there is no such entry */
static inline void fn_1_9D420_motion(ColiSub54C *anim) {
    fn_1_9D420_Skeleton *skel;
    char key[3];
    u32 index;
    u8 c;

    c = ((u8 *)anim->unk_C)[8];
    skel = anim->unk_4;
    key[0] = 'M';
    key[1] = c + '0';
    key[2] = 0;
    index = fn_1_41488(skel->unk_24, key);
    if (index == 0xFFFFFFFF) {
        index = 0;
    }
    fn_1_4270C(skel, NULL, index & 0xFFFF);
}

void fn_1_9D420(ColiSub54 *obj, s32 count) {
    s32 skl_size;
    s32 mta_size;
    LoadFile info;
    char path[0x80];
    s32 i;
    s32 j;
    char *name;
    u32 diff;
    u32 nlen;
    u32 mlen;
    char *model;
    void **skl;
    void **mta;

    fn_80006E10("motion");
    lbl_1_bss_6EA78 = (uptr)fn_1_4630(lbl_801A6410, 5 * sizeof(void *), fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x8D3);
    lbl_1_bss_6EA7C = (uptr)fn_1_4630(lbl_801A6410, 5 * sizeof(void *), fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x8D4);
    for (i = 0; i < count; i++, obj++) {
        if ((obj->flags & 0x1000) && obj->unk_38 != NULL) {
            for (j = 0; j < 5; j++) {
                name = fn_1_9D420__lbl_1_data_2C824__fzgx_offset_C[j].unk_0;
#ifndef __MWERKS__
                /* a record whose model entry or frame names the host builder could not read (stcoli.c coli_build_model_entry /
                 * coli_build_frames return NULL for an offset outside the file) */
                if (obj->unk_8 == NULL || obj->unk_8->frames == NULL || obj->unk_8->frames->name == NULL) {
                    break;
                }
#endif
                model = obj->unk_8->frames->name;
                nlen = (u32)strlen(name);
                mlen = (u32)strlen(model);
                diff = mlen - nlen;
                if (((diff == 5 && fn_8006FC5C(&model[mlen - 5], "_SKL0", (s32)strlen("_SKL0")) != 0) ||
                     (diff == 4 && fn_8006FC5C(&model[mlen - 4], "_SKL", (s32)strlen("_SKL")) != 0)) &&
                    fn_8006FC5C(name, model, nlen) != 0) {
                    skl = (void **)lbl_1_bss_6EA7C;
                    if (skl[j] == NULL) {
                        sprintf(path, "%s.skl", name);
                        if (fn_1_45730(path, &info) != 0) {
                            skl_size = fn_1_45B2C(&info);
                            skl_size = (skl_size + 0x1F) & ~0x1F;
                            skl[j] = fn_1_45D0(lbl_801A6410, skl_size, fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x8F5);
                            fn_1_458A0(&info, skl[j], skl_size, 0);
                            fn_1_45850(&info);
#if !FZGX_RETAIL_LAYOUT
                            fzgx_mota_note_block(skl[j], (u32)skl_size); /* bounds the bone count and fn_1_4247C's parse */
#endif
                        }
                    }
                    if (skl[j] != NULL) {
                        obj->unk_38->unk_0 = j;
                        obj->unk_38->unk_4 =
                            fn_1_45D0(lbl_801A6410, SKL_BONE_COUNT(skl[j]) * sizeof(MotaBone) + sizeof(MotaSkel), fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x8FC);
                        fn_1_4247C(obj->unk_38->unk_4, (u8 *)obj->unk_38->unk_4 + sizeof(MotaSkel), skl[j]);
                    }
                    mta = (void **)lbl_1_bss_6EA78;
                    if (mta[j] == NULL) {
                        sprintf(path, "%s_test.mta", name);
                        if (fn_1_45730(path, &info) != 0) {
                            mta_size = fn_1_45B2C(&info);
                            mta_size = (mta_size + 0x1F) & ~0x1F;
                            mta[j] = fn_1_45D0(lbl_801A6410, mta_size, fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x907);
                            fn_1_458A0(&info, mta[j], mta_size, 0);
                            fn_1_45850(&info);
#if !FZGX_RETAIL_LAYOUT
                            fzgx_mota_note_block(mta[j], (u32)mta_size); /* bounds fn_1_41328's host conversion */
#endif
                        }
                    }
                    if (mta[j] != NULL) {
                        fn_1_426E4(obj->unk_38->unk_4, mta[j]);
                        fn_1_9D420_motion(obj->unk_38);
                    }
                    break;
                }
            }
        }
    }
    fn_80006E10("..");
}
/* fzgx:end fn_1_9D420 */

/* fzgx:begin fn_1_9D77C */
/* this unit is built with -fp_contract off (units.json); the rest of the file keeps the module default */
#pragma fp_contract off


/* The items are ColiSub54 records: where pointers widen the pads grow so `link` (unk_38) and the
 * stride match. */
#if FZGX_RETAIL_LAYOUT
#define FN1_9D77C_PAD 0x34
#define FN1_9D77C_TAIL 4
#else
#define FN1_9D77C_PAD 0x44
#define FN1_9D77C_TAIL 8
#endif
typedef struct {
    u32 flags;
    u8 _pad[FN1_9D77C_PAD];
    void *link;
    u8 _tail[FN1_9D77C_TAIL];
} Fn1_9D77C_Item;
#if !FZGX_RETAIL_LAYOUT
typedef char Fn1_9D77C_Item_size_check[sizeof(Fn1_9D77C_Item) == sizeof(ColiSub54) ? 1 : -1];
typedef char Fn1_9D77C_Item_link_check[__builtin_offsetof(Fn1_9D77C_Item, link) == __builtin_offsetof(ColiSub54, unk_38) ? 1 : -1];
#endif

typedef struct {
    u8 _pad[4];
    void *value;
} Fn1_9D77C_Link;

void fn_1_9D77C(Fn1_9D77C_Item *items, s32 count) {
    s32 i;
    void **first;
    void **second;

    first = (void **)lbl_1_bss_6EA78;
    second = (void **)lbl_1_bss_6EA7C;

    for (i = 0; i < 5; i++) {
        if (lbl_1_bss_6EA78 != 0 && first != 0 && *first != 0) {
            fn_1_46B4(lbl_801A6410, *first, (const char *)lbl_1_data_2CB60, 0x922);
            *first = 0;
        }
        if (lbl_1_bss_6EA7C != 0 && second != 0 && *second != 0) {
            fn_1_46B4(lbl_801A6410, *second, (const char *)lbl_1_data_2CB60, 0x923);
            *second = 0;
        }
        first++;
        second++;
    }

    i = 0;
    while (i < count) {
        if ((items->flags & 0x1000) != 0 &&
            items->link != 0 &&
            ((Fn1_9D77C_Link *)items->link)->value != 0) {
            fn_1_46B4(lbl_801A6410,
                       ((Fn1_9D77C_Link *)items->link)->value,
                       (const char *)lbl_1_data_2CB60, 0x92b);
            ((Fn1_9D77C_Link *)items->link)->value = 0;
        }
        i++;
        items++;
    }

    if (lbl_1_bss_6EA78 != 0) {
        fn_1_46B4(lbl_801A6410, (void *)lbl_1_bss_6EA78, (const char *)lbl_1_data_2CB60, 0x92e);
        lbl_1_bss_6EA78 = 0;
    }
    if (lbl_1_bss_6EA7C != 0) {
        fn_1_46B4(lbl_801A6410, (void *)lbl_1_bss_6EA7C, (const char *)lbl_1_data_2CB60, 0x92f);
        lbl_1_bss_6EA7C = 0;
    }
}
/* fzgx:end fn_1_9D77C */

/* fzgx:begin fn_1_9D93C */
s32 fn_1_9D93C(s32 arg0, u32 *arg1) {
    /* *arg1 is the stage object's 32-bit handle in its record; the readers dereference unk_7C/unk_80 */
    if (arg0 == 0) {
        lbl_1_data_2A7E0.unk_80 = FZGX_MMU_ADDR(*arg1);
    } else {
        lbl_1_data_2A7E0.unk_7C = FZGX_MMU_ADDR(*arg1);
    }
    {
        s32 result;
        result = 0;
        if (lbl_1_data_2A7E0.unk_80 == 0 ||
            lbl_1_data_2A7E0.unk_7C == 0) {
            result = 1;
        }
        return result;
    }
}
/* fzgx:end fn_1_9D93C */

/* fzgx:begin fn_1_9D994 */


/* Retail TU .data objects in retail order: MWCC addresses them off one section base
   lbl_1_data_2A0C0, so the unit defines them; its copy is dropped at integration. */
#ifdef __MWERKS__
u32 fn_1_9D77C__fzgx_obj_lbl_1_data_2A0C0[4] = {1};
#else
FZGX_OWNER(lbl_1_data_2A0C0);
#define fn_1_9D77C__fzgx_obj_lbl_1_data_2A0C0 (*(u32 (*)[4])(lbl_1_data_2A0C0__fzgx_owner + 0x0))
#endif
u8 fn_1_9D77C__fzgx_pool_fzgx_gap_2A0D0[0x2A7E0 - 0x2A0D0] = {1};
#ifdef __MWERKS__
Obj_1_data_2A7E0 fn_1_9D77C__fzgx_obj_lbl_1_data_2A7E0 = {0};
#else
#define fn_1_9D77C__fzgx_obj_lbl_1_data_2A7E0 lbl_1_data_2A7E0
#endif
u8 fn_1_9D77C__fzgx_pool_fzgx_gap_2A8D8[0x2CC70 - 0x2A8D8] = {1};
#ifdef __MWERKS__
u8 fn_1_9D77C__fzgx_obj_lbl_1_data_2CC70[0x8] = {1};
#endif
#ifdef __MWERKS__
u8 fn_1_9D77C__fzgx_pool_fzgx_obj_lbl_1_data_2CC78[0x18] = {1};
#else
/* retail's {type, str} entries at lbl_1_data_2CC70 + 8, rebuilt with pointer members (the owner keeps 32-bit words) */
#include "rel/main_rel/data/lbl_1_data_2CC70.h"
#include "rel/main_rel/data/lbl_1_data_2CC9C.h"
extern char lbl_1_data_2CC68[8];
extern char lbl_1_data_2CC90[9];
static TblEntry fn_1_9D77C__fzgx_tbl_2CC78[3] = {{1, lbl_1_data_2CC68}, {1, (const char *)&lbl_1_data_2CC70}, {3, NULL}};
static TblEntry fn_1_9D77C__fzgx_tbl_2CCA4[3] = {{1, lbl_1_data_2CC90}, {1, (const char *)&lbl_1_data_2CC9C}, {3, NULL}};
#define fn_1_9D77C__fzgx_pool_fzgx_obj_lbl_1_data_2CC78 fn_1_9D77C__fzgx_tbl_2CC78
#endif
u8 fn_1_9D77C__fzgx_pool_fzgx_gap_2CC90[0xC] = {1};
#ifdef __MWERKS__
u8 fn_1_9D77C__fzgx_obj_lbl_1_data_2CC9C[0x8] = {1};
#endif
#ifdef __MWERKS__
u8 fn_1_9D77C__fzgx_pool_fzgx_obj_lbl_1_data_2CCA4[0x18] = {1};
#else
#define fn_1_9D77C__fzgx_pool_fzgx_obj_lbl_1_data_2CCA4 fn_1_9D77C__fzgx_tbl_2CCA4
#endif

void fn_1_9D994(s32 arg0) {
    void *table;

    fn_1_9D77C__fzgx_obj_lbl_1_data_2A7E0.unk_80 = 0;
    fn_1_9D77C__fzgx_obj_lbl_1_data_2A7E0.unk_7C = 0;
    table = fn_1_9D77C__fzgx_pool_fzgx_obj_lbl_1_data_2CC78;
    if (arg0 == 0x2b) {
        table = fn_1_9D77C__fzgx_pool_fzgx_obj_lbl_1_data_2CCA4;
    }
    fn_1_9CF78(table, (FilterCallback)fn_1_9D93C);
}
/* fzgx:end fn_1_9D994 */

/* fzgx:begin fn_1_9D9E4 */
#include "rel/main_rel/coli_work.h"

typedef ColiArea Fn14F04Result;

void fn_1_9D9E4(void) {
    f32 value;
    s32 offset;
    s32 i;
    s32 count;
    Fn14F04Result *result;

    value = lbl_1_rodata_41FC;
    lbl_1_data_2A7E0.unk_74 = 1;
    if (lbl_1_bss_960 == 9) {
        lbl_1_data_2A7E0.unk_70 = fn_1_86624();
    } else {
        lbl_1_data_2A7E0.unk_70 = 0x1e;
    }

    if (lbl_1_bss_3BE0 != 0) {
        result = (Fn14F04Result *)fn_1_14F04();
        count = COLI_HDR->modelCount;
        if (count > 0) {
            count--;
        } else {
            count = 0;
        }
        fn_1_17920(count, lbl_1_rodata_4244[0], NULL);
        value = result->probes[0].d0;
    }

    i = 0;
    offset = 0;
    while (i < (s8)lbl_1_data_2A7E0.unk_70) {
        fn_1_85C58(i, value);
        lbl_8006DB74((u8 *)lbl_1_data_2A7E0.unk_78 + offset);
        offset += 0x30;
        i++;
    }
}
/* fzgx:end fn_1_9D9E4 */

/* fzgx:begin fn_1_9DB04 */

#pragma section code_type ".fzgxpool"
static const u32 fn_1_9D77C__fzgx_pool_table1[3] = {0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_1_9D77C__fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 6885000.0f;
}
static const u32 fn_1_9D77C__fzgx_pool_table3[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_1_9D77C__fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_1_9D77C__fzgx_pool_table5[2] = {0x000000FF, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_1_9D77C__fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
    s = 60.0f;
}
static const u32 fn_1_9D77C__fzgx_pool_table7[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_1_9D77C__fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.5;
    d = 1.0;
    s = 182.04444885253906f;
}
static const u32 fn_1_9D77C__fzgx_pool_table9[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static inline void fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_1_9D77C__fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.4000000059604645f;
    s = 0.01666666753590107f;
    s = -90000.0f;
    s = 100.0f;
    s = -401.0f;
    s = -0.10000000149011612f;
    s = 0.009999999776482582f;
}
static const u32 fn_1_9D77C__fzgx_pool_table11[7] = {0x00FF00FF, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_1_9D77C__fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 60.0;
    d = 3.0;
    s = 400.0f;
    s = 0.05000000074505806f;
    s = 2.75f;
}
static const u32 fn_1_9D77C__fzgx_pool_table13[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fn_1_9D77C__fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

const u8 fn_1_9D77C__fzgx_pool_lbl_1_rodata_41F0[12] = {0};
const f32 fn_1_9D77C__fzgx_pool_lbl_1_rodata_41FC = 0.0f;
const u8 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4200[4] = {0x4A,0xD2,0x1D,0x10};
const u8 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4208[8] = {0x43,0x30,0x00,0x00,0x00,0x00,0x00,0x00};
const u8 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4210[40] = {0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x43,0x30,0x00,0x00,0x80,0x00,0x00,0x00,0x42,0x70,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0xE0,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0xF0,0x00,0x00,0x00,0x00,0x00,0x00};
const f32 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4210__fzgx_offset_28 = 182.044449f;
const u8 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4210__fzgx_offset_2C[8] = {0};
const f32 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4244 = 1.0f;
const u8 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4244__fzgx_offset_4[12] = {0x3E,0xCC,0xCC,0xCD,0x3C,0x88,0x88,0x89,0xC7,0xAF,0xC8,0x00};
const f32 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4244__fzgx_offset_10 = 100.0f;
const u8 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4244__fzgx_offset_14[8] = {0xC3,0xC8,0x80,0x00,0xBD,0xCC,0xCC,0xCD};
const u8 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260[32] = {0x3C,0x23,0xD7,0x0A,0x00,0xFF,0x00,0xFF};
const f64 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_20 = 60.0;
const f64 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_28 = 3.0;
const f32 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_30 = 400.0f;
const f32 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_34 = 0.0500000007f;
const f32 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_38 = 2.75f;
const u8 fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_3C[4] = {0};

void fn_1_9DB04(void) {
    f32 v[3];
    f32 arr[30];
    s16 angle;
    s32 i;
    struct { s32 value; } j;
    f32 zero;
    f32 x;

    if ((s32)lbl_1_data_2A7E0.unk_74 != 0) {
        x = (f32)((f64)lbl_1_data_2A7E0.unk_1C / fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_20);
        if (x > lbl_1_data_2CCBC[4].time) {
            lbl_1_data_2A7E0.unk_74 = 0;
        }
        angle = (s16)(fn_1_9E14C(5, lbl_1_data_2CCBC, x) * fn_1_9D77C__fzgx_pool_lbl_1_rodata_4210__fzgx_offset_28);
#if VERSION == VERSION_JPN /* GFZJ01 does not ask fn_1_3FC48 */
        if (fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_28 == x && (s16)fn_1_3F0C8() == 0x28) {
#else
        if (fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_28 == x && (s16)fn_1_3F0C8() == 0x28 && fn_1_3FC48() == 0) {
#endif
            fn_1_A2D84(0xa9091700);
        }
    } else {
        angle = 0;
    }

    for (i = 0; i < (s8)lbl_1_data_2A7E0.unk_70; i++) {
        f32 cmp;
        lbl_8006DFE8((Fn183D28Vec3 *)(lbl_1_data_2A7E0.unk_78 + i * 0x30));
        if (lbl_1_data_2A7E0.unk_7C != 0) {
            lbl_8006E1B0(GCMF_CENTER(lbl_1_data_2A7E0.unk_7C), v);
            cmp = GCMF_RADIUS(lbl_1_data_2A7E0.unk_7C);
        } else {
            cmp = fn_1_9D77C__fzgx_pool_lbl_1_rodata_41FC;
            psvec_set(v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
                mathutilData->mtxA[0][3]);
        }
        if (v[2] > cmp) {
            arr[i] = fn_1_9D77C__fzgx_pool_lbl_1_rodata_41FC;
        } else {
            arr[i] = (fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_30 + ((2)[v])) / fn_1_9D77C__fzgx_pool_lbl_1_rodata_4244__fzgx_offset_10;
            if (arr[i] <= fn_1_9D77C__fzgx_pool_lbl_1_rodata_41FC) {
                continue;
            }
            if (arr[i] > fn_1_9D77C__fzgx_pool_lbl_1_rodata_4244) {
                arr[i] = fn_1_9D77C__fzgx_pool_lbl_1_rodata_4244;
            }
            if (lbl_1_data_2A7E0.unk_7C != 0) {
                fn_1_55FF0(arr[i]);
                fn_1_566EC(1, 0x80);
                fn_1_555D0((Sig_fn_1_555D0_Object *)lbl_1_data_2A7E0.unk_7C);
                fn_1_566EC(0, 0);
            }
        }
    }

    zero = fn_1_9D77C__fzgx_pool_lbl_1_rodata_41FC;
    if (lbl_1_data_2A7E0.unk_80 != 0 && (s32)lbl_1_data_2A7E0.unk_74 != 0) {
        for (j.value = 0; j.value < (s8)lbl_1_data_2A7E0.unk_70; j.value++) {
            if (arr[j.value] <= zero) {
                continue;
            }
            lbl_8006DFE8((Fn183D28Vec3 *)(lbl_1_data_2A7E0.unk_78 + ((0x30) * j.value)));
            lbl_8006E0B4(fn_1_9D77C__fzgx_pool_lbl_1_rodata_41FC, fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_34, fn_1_9D77C__fzgx_pool_lbl_1_rodata_4260__fzgx_offset_38);
            mathutil_mtxA_rotate_x(angle);
            fn_1_55FF0(arr[j.value]);
            fn_1_555D0((Sig_fn_1_555D0_Object *)lbl_1_data_2A7E0.unk_80);
        }
    }
}
#pragma fp_contract reset
/* fzgx:end fn_1_9DB04 */

#if !FZGX_RETAIL_LAYOUT
/* every local view of lbl_1_data_2A7E0 reads the owner at its host offsets */
#define BG_SAME_OFFSET(T, m, om) _Static_assert(__builtin_offsetof(T, m) == __builtin_offsetof(Obj_1_data_2A7E0, om), #T "." #m)
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_2C, unk_2C);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_34, unk_34);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_38, unk_38);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_3C, unk_3C);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_40, unk_40);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_44, unk_44);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_70, unk_70);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_78, unk_78);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_80, unk_80);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_84, unk_84);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_88, unk_88);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_8C, unk_8C);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_9C, unk_9C);
BG_SAME_OFFSET(fn_1_9A1E8_BurnerState, unk_A0, unk_A0);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_2C, unk_2C);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_34, unk_34);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_38, unk_38);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_3C, unk_3C);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_44, unk_44);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_78, unk_78);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_80, unk_80);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_84, unk_84);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_88, unk_88);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_94, unk_94);
BG_SAME_OFFSET(fn_1_9A5CC_Data2A7E0, unk_98, unk_98);
BG_SAME_OFFSET(fn_1_9AABC_state, unk38, unk_38);
BG_SAME_OFFSET(fn_1_9AABC_state, work, unk_3C);
BG_SAME_OFFSET(fn_1_9AABC_state, buffer, unk_78);
BG_SAME_OFFSET(BurnS, f38, unk_38);
BG_SAME_OFFSET(BurnS, f3c, unk_3C);
BG_SAME_OFFSET(BurnS, f78, unk_78);
BG_SAME_OFFSET(Fn9A7BCA, unk_84, unk_84);
BG_SAME_OFFSET(Fn9A7BCA, unk_88, unk_88);
BG_SAME_OFFSET(Fn9A7BCA, unk_94, unk_94);
BG_SAME_OFFSET(Fn9A7BCA, unk_98, unk_98);
BG_SAME_OFFSET(BurnerState, unk_1C, unk_1C);
BG_SAME_OFFSET(BurnerState, lights, unk_2C);
BG_SAME_OFFSET(BurnerState, unk_44, unk_44);
BG_SAME_OFFSET(BurnerState, unk_58, unk_58);
BG_SAME_OFFSET(BurnerState, unk_64, unk_64);
BG_SAME_OFFSET(BurnerState, unk_88, unk_88);
BG_SAME_OFFSET(BurnerState, unk_90, unk_90);
_Static_assert(__builtin_offsetof(Obj_1_data_2A7E0, unk_34) == __builtin_offsetof(Obj_1_data_2A7E0, unk_2C) + 2 * sizeof(uptr), "lights");
/* fn_1_9A1E8 clears sizeof(view) bytes: that must stop where the stage parameter table (retail +0xA4) starts */
_Static_assert(sizeof(fn_1_9A1E8_BurnerState) == __builtin_offsetof(Obj_1_data_2A7E0, pad_A2) + 2, "stage state clear");
_Static_assert(__builtin_offsetof(fn_1_9A1E8_BurnerState, pad_A2) + 2 == __builtin_offsetof(Obj_1_data_2A7E0, pad_A2) + 2, "stage parameter tail");

/* the placed-object views (fn_1_9AF80, fn_1_9BBE4, fn_1_9D420, fn_1_9D77C) against the canonical records of coli_course.h */
#define BG_SAME_COLI(T, m, C, cm) _Static_assert(__builtin_offsetof(T, m) == __builtin_offsetof(C, cm), #T "." #m)
_Static_assert(sizeof(fn_1_9AF80_Obj) == sizeof(ColiSub54), "placed object stride");
BG_SAME_COLI(fn_1_9AF80_Obj, flags, ColiSub54, flags);
BG_SAME_COLI(fn_1_9AF80_Obj, unk_4, ColiSub54, unk_4);
BG_SAME_COLI(fn_1_9AF80_Obj, model, ColiSub54, unk_8);
BG_SAME_COLI(fn_1_9AF80_Obj, pos, ColiSub54, pos);
BG_SAME_COLI(fn_1_9AF80_Obj, rot, ColiSub54, rx);
BG_SAME_COLI(fn_1_9AF80_Obj, mode, ColiSub54, mask);
BG_SAME_COLI(fn_1_9AF80_Obj, scale, ColiSub54, scale);
BG_SAME_COLI(fn_1_9AF80_Obj, alpha, ColiSub54, pad_2C);
BG_SAME_COLI(fn_1_9AF80_Obj, anim, ColiSub54, unk_30);
BG_SAME_COLI(fn_1_9AF80_Obj, dest, ColiSub54, unk_34);
BG_SAME_COLI(fn_1_9AF80_Obj, list, ColiSub54, unk_38);
BG_SAME_COLI(fn_1_9AF80_Obj, unk_3C, ColiSub54, unk_3C);
BG_SAME_COLI(fn_1_9AF80_Model, sub, ColiModelEntry, frames);
BG_SAME_COLI(fn_1_9AF80_Model, flags, ColiModelEntry, model);
BG_SAME_COLI(fn_1_9AF80_Sub, unk_8, ColiModelFrame, object);
BG_SAME_COLI(fn_1_9AF80_Dest, pos, ColiSub54Ptrs, pos);
BG_SAME_COLI(fn_1_9AF80_Dest, rot, ColiSub54Ptrs, rx);
BG_SAME_COLI(fn_1_9AF80_Dest, scale, ColiSub54Ptrs, scale);
BG_SAME_COLI(fn_1_9AF80_List, owner, ColiSub54C, unk_4);
BG_SAME_COLI(fn_1_9AF80_List, count, ColiSub54C, unk_8);
BG_SAME_COLI(fn_1_9AF80_List, entries, ColiSub54C, unk_C);
BG_SAME_COLI(Fn1_9D77C_Link, value, ColiSub54C, unk_4);
/* selection by model name (fn_1_9D0EC over the placed objects, fn_1_9CF78 over the loaded model lists) */
#include "rel/main_rel/bg_name_rule.h"
_Static_assert(sizeof(NameEntry) == sizeof(ColiSub54), "NameEntry stride");
BG_SAME_COLI(NameEntry, link, ColiSub54, unk_8);
BG_SAME_COLI(NameLink, holder, ColiModelEntry, frames);
BG_SAME_COLI(NameHolder, name, ColiModelFrame, name);
_Static_assert(sizeof(NameRule) == sizeof(BgNameRule) && sizeof(TblEntry) == sizeof(BgNameRule), "name rule stride");
_Static_assert(__builtin_offsetof(NameRule, str) == __builtin_offsetof(BgNameRule, str) &&
               __builtin_offsetof(TblEntry, str) == __builtin_offsetof(BgNameRule, str) &&
               __builtin_offsetof(NameRule, type) == __builtin_offsetof(BgNameRule, type), "name rule members");
/* the model list header: count, a word, the entry table at +8 on both layouts (mdlload.c MdlModelTable) */
_Static_assert(__builtin_offsetof(TblGroup, entries) == 8 && sizeof(TblObject) == 8, "model list view");
/* fn_1_9ADCC reads a placed object's list (ColiSub54C) through the generic stage-object view */
BG_SAME_COLI(Obj_1_data_2A7E0_At3C, unk_4, ColiSub54C, unk_4);
BG_SAME_COLI(Obj_1_data_2A7E0_At3C, unk_8, ColiSub54C, unk_8);
BG_SAME_COLI(Obj_1_data_2A7E0_At3C, unk_C, ColiSub54C, unk_C);
BG_SAME_COLI(fn_1_9D420_Skeleton, unk_24, MotaSkel, motion);
BG_SAME_COLI(fn_1_9AF80_Anim, mask, ColiSub54Anim, mask);
BG_SAME_COLI(fn_1_9AF80_Anim, frame, ColiSub54Anim, frame);
/* a track view holds the cursors of its own track in front of count/keys; the canonical track keeps those of the next one behind */
#define BG_SAME_TRACK(m, i) _Static_assert(__builtin_offsetof(fn_1_9AF80_Anim, m) + __builtin_offsetof(fn_1_9AF80_Track, count) == \
    __builtin_offsetof(ColiSub54Anim, tracks[i]) + __builtin_offsetof(ColiSub54Track, count) \
    && __builtin_offsetof(fn_1_9AF80_Anim, m) + __builtin_offsetof(fn_1_9AF80_Track, keys) == \
    __builtin_offsetof(ColiSub54Anim, tracks[i]) + __builtin_offsetof(ColiSub54Track, keys), "track " #m)
BG_SAME_TRACK(scale[0], 0);
BG_SAME_TRACK(scale[1], 1);
BG_SAME_TRACK(scale[2], 2);
BG_SAME_TRACK(rot[0], 3);
BG_SAME_TRACK(rot[1], 4);
BG_SAME_TRACK(rot[2], 5);
BG_SAME_TRACK(pos[0], 6);
BG_SAME_TRACK(pos[1], 7);
BG_SAME_TRACK(pos[2], 8);
BG_SAME_TRACK(visible, 9);
BG_SAME_TRACK(alpha, 10);
#endif

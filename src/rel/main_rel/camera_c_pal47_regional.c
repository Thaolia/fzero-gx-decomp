/* PAL (GFZP01) code-only regional fragments of rel/main_rel/camera_c.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "mmu_addr.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "fzgx_ppcfp.h"
typedef struct {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    f32 unk_C;
} Bss_104C;
typedef struct { u8 r, g, b, a; } fn_1_CC5C_Color;
extern f32 lbl_8006D0B4(f32);
extern void fn_1_BD54(void);
extern void fn_1_B870(void);
extern u8* camera_get_extended_state_storage(void);
extern void OSReport(const char *msg, ...);
extern void fn_1_C770(void);
extern void fn_8006EDBC(Vec3 *, Vec3 *, s16 *, s16 *);
extern void lbl_8006D7DC(Vec3 *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_z(s16);
extern void lbl_8006E1B0(Vec3 *, Vec3 *);
extern void fn_8006E250(Vec3 *, Vec3 *);
extern f32 lbl_8006D0E8(f32);
extern u32 fn_1_10780C(Vec3 *, Vec3 *, Vec3 *, f32 *);
extern u32 fn_80008C20(void *, void *, void *);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_8006FB20(f32 arg0, uptr arg1);
extern void lbl_8006DB74(void *);
extern void fn_8006F3E4(s16 *arg0, s16 *arg1, s16 *arg2);
extern void lbl_8006DF44(void);
extern void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern f32 lbl_1_bss_BF0[32];
extern void camera_save_slot(u8 index);
extern void fn_1_C038(f32 start, f32 end, s32 value);
extern void camera_snapshot(void);
extern void fn_1_C10C(u8 idx);
extern void fn_1_C178(void *self);
extern void camera_report_position(void);
extern void fn_1_C268(const char *arg);
extern void fn_1_C304(const char *arg);
extern void fn_1_C3B8(void);
extern void fn_1_49410(void);
extern void fn_1_49514(fn_1_CC5C_Color);
extern void fn_1_4954C(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_495FC(void);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4A0D8(const char *s);
extern void fn_1_4AE0C(const char* format, ...);
extern void fn_1_CC5C(void);
extern void lbl_8006D9D8(void *);
extern void lbl_8006E14C(f32);
extern void fn_1_55FC4(f32 scale);
extern void fn_80072558(void);
extern void fn_1_55FF0(f32 scale);
extern u32 lbl_801A6CE0;
extern uptr lbl_1_bss_38454;
extern void fn_1_55210(void *value);
/* The objects of this TU, in retail order. MWCC puts zero initialised scalars first, in definition order, and the
 * uninitialised ones after them in the order the code first uses them: retail has 1010, 1014 and 1015 before
 * camera_state, so those three (and only they) carry `= 0`. 0x1015 is a byte the code writes (stb) that dtk named
 * nothing at; lbl_1_bss_105C, 1120 and 1144 were views of 104C and 10D8 in the per-function scaffolding. */
extern f32 lbl_1_bss_1010;
extern u8 lbl_1_bss_1014;
extern u8 lbl_1_bss_1015;
extern CameraState camera_state;
extern f32 lbl_1_bss_103C;
extern f32 lbl_1_bss_1040;
extern f32 lbl_1_bss_1044;
extern u8 camera_flag_0;
extern u8 camera_flag_1;
extern Bss_104C lbl_1_bss_104C;
extern u8 lbl_1_bss_105C[0x30];
extern u8 lbl_1_bss_108C[52];
extern f32 lbl_1_bss_10C0[6];
extern CameraState lbl_1_bss_10D8[2];
extern CameraState lbl_1_bss_1120;
extern u32 lbl_1_bss_1144; /* .data: the camera editor's state (BD54 turns by lbl_1_data_4068; 406A is the cursor, 406B the selected item) */
extern u16 lbl_1_data_4068;
extern u8 lbl_1_data_406A;
extern u8 lbl_1_data_406B;

void fn_1_B724(Vec3 *pos, Vec3 *at, s16 roll, f32 fov);
struct fn_1_B81C_Copy12 { u32 a[3]; };
void fn_1_B81C(struct fn_1_B81C_Copy12 *first, struct fn_1_B81C_Copy12 *second, u32 value);
void camera_save_parameters(f32 first_parameter, f32 second_parameter);
typedef struct {
    u8 pad_0[0x8];
    u16 unk_8;
} B870Bss_D58;
typedef struct {
    s8 stick[4];
    u8 unk_4;
} B870Bss_A48;
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 unk_8;
} B870Bss_9F8;
static void camera_reset_view(void);
void fn_1_B870(void);
#define MTXA ((f32(*)[4])LC_BASE)
static inline void track_follow(Vec3 *t, Vec3 *a); /* retail multiplies and adds in separate fmul/fadd steps; with contraction MWCC fuses them into fmadd */
void fn_1_BD54(void);
#undef MTXA
static inline void update_camera_transform(u8 *value);
void fn_1_BFA0(void);
void fn_1_C038(f32 start, f32 end, s32 value);
void camera_save_slot(u8 index);
void fn_1_C10C(u8 idx);
void fn_1_C178(void *self);
void camera_report_position(void);
static f32 camera_sway_half(f32 v);
void fn_1_C268(const char *arg);
void fn_1_C304(const char *arg);
void camera_snapshot(void);
#define C3B8_B10C0 (*(CamSway *)&lbl_1_bss_10C0)
typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
} CamSway;
void fn_1_C3B8(void);
#undef C3B8_B10C0
#define WRAP(v, lo, hi) ((v) > (hi) ? (lo) : ((v) < (lo) ? (hi) : (v)))
static inline s32 menu_prev(s32 item);
static inline s32 menu_next(s32 item); /* The camera editor's input: up/down picks an item, left/right edits or runs it. */
void fn_1_C770(void);
#undef WRAP
#define END_ADDR ((uptr)&lbl_1_bss_1144)
#define ADVANCE(off) p = (uptr)((u8 *)p + (off))
#define FIELD(type) (*(type *)p)
#define SELECT_COLOR(n) \
    if ((s32)lbl_1_data_406B == (n)) fn_1_49514(colors[0]); else fn_1_49514(colors[2])
#define PRINT_VALUE(fmt, val) \
    if (p != END_ADDR) fn_1_4AE0C(fmt, val); else fn_1_4A0D8(fmt)
#define PRINT_VALUE2(fmt, val) \
    if (p != END_ADDR) { \
        if (p == END_ADDR) fn_1_4AE0C(fmt, val); else fn_1_4AE0C(fmt, val); \
    } else fn_1_4A0D8(fmt)
void fn_1_CC5C(void);
#undef END_ADDR
#undef ADVANCE
#undef FIELD
#undef SELECT_COLOR
#undef PRINT_VALUE
#undef PRINT_VALUE2
CameraState* camera_get_state_object(void);
u32* camera_get_state_field_0x4(void);
u32* camera_get_state_field_0x8(void);
u32* camera_get_state_field_0xc(void);
u32* camera_get_state_field_0x10(void);
u32* camera_get_state_field_0x14(void);
u32* camera_get_state_field_0x18(void);
u8* camera_get_state_storage(void);
u8* camera_get_extended_state_storage(void);
int camera_get_state_flag(void);
void camera_enable_flags(void);
void camera_disable_flags(void);
BOOL camera_are_flags_enabled(void);

/* fzgx:begin fn_1_C038 */
void fn_1_C038(f32 start, f32 end, s32 value) {
    f32 difference;
    f32 ratio;
    f32 converted;

    difference = end - start;
    ratio = difference / (((u32)(value * value)) >> 2);

    lbl_1_bss_10C0[0] = start;
    lbl_1_bss_10C0[1] = end;
    lbl_1_bss_10C0[4] = 0.0f;

    lbl_1_bss_10C0[5] = ratio;
    converted = (u32)value;
    lbl_1_bss_10C0[3] = converted;
    lbl_1_bss_10C0[2] = converted;
}
/* fzgx:end fn_1_C038 */

/* fzgx:begin camera_save_slot */
void camera_save_slot(u8 index) {
    lbl_1_bss_10D8[index] = camera_state;
}
/* fzgx:end camera_save_slot */

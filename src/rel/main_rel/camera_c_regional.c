/* Previously matched Japan/PAL units of camera_c.c, retained until that TU matches those releases as one unit. */
#include "types.h"
/* lbl_1_bss_1010 starts the camera snapshot .bss cluster: the generated camera.h declares it as one object for this file only */
#define FZGX_HEAD_lbl_1_bss_1010
#include "mmu_addr.h"
#include "fzgx_interior.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "fzgx_ppcfp.h"

typedef struct {
    f32 x, y, z;
} CamVec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BD54Vec;

typedef struct { u8 pad_0[0x4]; f32 unk_4; u32 unk_8; f32 unk_C; } Bss_104C;

typedef struct { u8 r, g, b, a; } fn_1_CC5C_Color;
extern f32 lbl_8006D0B4(f32);
extern void fn_1_BD54(void);
extern void fn_1_B870(void);
extern u8* camera_get_extended_state_storage(void);
extern f32 lbl_1_bss_1040;
extern f32 lbl_1_bss_1044;
extern void OSReport(const char *msg, ...);
extern u8 lbl_1_bss_103C[4];
extern u8 lbl_1_bss_108C[52];
extern u8 lbl_1_bss_1014;
extern f32 lbl_1_rodata_49C;
extern f32 lbl_1_bss_10C0[6];
extern void fn_1_C770(void);
extern void fn_8006EDBC(Vec3f *, Vec3f *, s16 *, s16 *);
extern void lbl_8006D7DC(Vec3f *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_z(s16);
extern void lbl_8006E1B0(Vec3f *, Vec3f *);
extern void fn_8006E250(Vec3f *, Vec3f *);
extern f32 lbl_8006D0E8(f32);
#ifdef __MWERKS__
extern void fzgx_touch_f(f32);
#endif
#ifdef __MWERKS__
extern void fzgx_touch(void *);
#endif
extern u32 fn_1_10780C(BD54Vec *, BD54Vec *, BD54Vec *, f32 *);
extern u32 fn_80008C20(void *, void *, void *);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_8006FB20(f32 arg0, uptr arg1);
extern void lbl_8006DB74(void *);
extern void fn_8006F3E4(s16 *arg0, s16 *arg1, s16 *arg2);
extern void lbl_8006DF44(void);
extern Bss_104C lbl_1_bss_104C;
extern void lbl_8006D5A4(CamVec *a, CamVec *b, CamVec *out, f32 t);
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

#if !defined(__MWERKS__) && defined(VERSION_GFZP01)
/* PAL retail text of the OSReport format strings (.data 0x410C/0x4168/0x41C8/0x41E4/0x4238); the USA build
 * holds the same text as literals in camera_c.c. camera.h declares these names as u8 arrays, so the host
 * texts get their own names and the macros redirect the uses below. */
static const char fzgx_pal_text_406C[] = "\t{ %3d, %1.3f, {  0,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f },  %5.1f, %5d, 0,},\n";
static const char fzgx_pal_text_40C8[] = "\t              {  0,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f },  %5.1f, %5d, 0,}, %s},\n";
static const char fzgx_pal_text_4128[] = "\t{  %8.3f, %8.3f, %8.3f },\n";
static const char fzgx_pal_text_4144[] = "\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  PERS_DEGREE, %s},\n";
/* Retail's object is 0x220 bytes: this string then the unrelated EASE/STATIC_MOVE name strings of other users. */
static const char fzgx_pal_text_4198[] = "\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  %11.3f, %s},\n";
#define lbl_1_data_406C fzgx_pal_text_406C
#define lbl_1_data_40C8 fzgx_pal_text_40C8
#define lbl_1_data_4128 fzgx_pal_text_4128
#define lbl_1_data_4144 fzgx_pal_text_4144
#define lbl_1_data_4198 fzgx_pal_text_4198
#endif

/* fzgx:begin fn_1_B81C */
struct fn_1_B81C_Copy12 { u32 a[3]; };

void fn_1_B81C(struct fn_1_B81C_Copy12 *first, struct fn_1_B81C_Copy12 *second, u32 value) {
    *(struct fn_1_B81C_Copy12 *)((u8 *)&camera_state + 4) = *first;
    *(struct fn_1_B81C_Copy12 *)((u8 *)&camera_state + 16) = *second;
    camera_state.unk_20 = value;
}
/* fzgx:end fn_1_B81C */

/* fzgx:begin camera_save_parameters */
// Saves the two current camera parameters for later processing.
void camera_save_parameters(f32 first_parameter, f32 second_parameter) {
    lbl_1_bss_1040 = first_parameter;
    lbl_1_bss_1044 = second_parameter;
}
/* fzgx:end camera_save_parameters */

/* fzgx:begin fn_1_C178 */
void fn_1_C178(void *self) {
    OSReport((char *)lbl_1_data_406C, lbl_1_bss_104C.unk_8, lbl_1_bss_104C.unk_C,
        lbl_1_bss_10D8[0].unk_4.x, lbl_1_bss_10D8[0].unk_4.y, lbl_1_bss_10D8[0].unk_4.z,
        lbl_1_bss_10D8[0].unk_10.x, lbl_1_bss_10D8[0].unk_10.y, lbl_1_bss_10D8[0].unk_10.z,
        lbl_1_bss_10D8[0].unk_1C, lbl_1_bss_10D8[0].unk_20);
    OSReport((char *)lbl_1_data_40C8, lbl_1_bss_10D8[1].unk_4.x, lbl_1_bss_10D8[1].unk_4.y,
        lbl_1_bss_10D8[1].unk_4.z, lbl_1_bss_10D8[1].unk_10.x, lbl_1_bss_10D8[1].unk_10.y,
        lbl_1_bss_10D8[1].unk_10.z, lbl_1_bss_10D8[1].unk_1C, lbl_1_bss_10D8[1].unk_20,
        self);
}
/* fzgx:end fn_1_C178 */

/* fzgx:begin camera_report_position */
// Reports the camera's current position values for debugging.
void camera_report_position(void) {
    OSReport((char *)lbl_1_data_4128, lbl_1_bss_10D8[0].unk_10.x,
             lbl_1_bss_10D8[0].unk_10.y, lbl_1_bss_10D8[0].unk_10.z);
}
/* fzgx:end camera_report_position */

/* fzgx:begin fn_1_C268 */
void fn_1_C268(const char *arg) {
    if ((55.0) == lbl_1_bss_10D8[0].unk_1C) {
        OSReport((char *)lbl_1_data_4144, lbl_1_bss_10D8[0].unk_4.x,
                 lbl_1_bss_10D8[0].unk_4.y, lbl_1_bss_10D8[0].unk_4.z,
                 lbl_1_bss_10D8[1].unk_4.x, lbl_1_bss_10D8[1].unk_4.y,
                 lbl_1_bss_10D8[1].unk_4.z, lbl_1_bss_10D8[0].unk_20, arg,
                 lbl_1_bss_10D8[0].unk_1C);
    } else {
        OSReport((char *)lbl_1_data_4198, lbl_1_bss_10D8[0].unk_4.x,
                 lbl_1_bss_10D8[0].unk_4.y, lbl_1_bss_10D8[0].unk_4.z,
                 lbl_1_bss_10D8[1].unk_4.x, lbl_1_bss_10D8[1].unk_4.y,
                 lbl_1_bss_10D8[1].unk_4.z, lbl_1_bss_10D8[0].unk_20, arg,
                 lbl_1_bss_10D8[0].unk_1C);
    }
}
/* fzgx:end fn_1_C268 */

/* fzgx:begin fn_1_C304 */
// Reports the camera parameters and caller-supplied value for debugging.
void fn_1_C304(const char *arg) {
    OSReport((char *)lbl_1_data_4198,
             lbl_1_bss_10D8[0].unk_4.x, lbl_1_bss_10D8[0].unk_4.y,
             lbl_1_bss_10D8[0].unk_4.z, lbl_1_bss_10D8[0].unk_10.x,
             lbl_1_bss_10D8[0].unk_10.y, lbl_1_bss_10D8[0].unk_10.z,
             lbl_1_bss_10D8[0].unk_20, arg,
             lbl_1_bss_10D8[0].unk_1C);
}
/* fzgx:end fn_1_C304 */

/* fzgx:begin camera_snapshot noprologue */
#include "types.h"

#ifdef __MWERKS__
#define FZGX_HEAD_lbl_1_bss_1010
#include "rel/main_rel/camera.h"

// Copies the live camera state into its snapshot and resets the snapshot flag.
void camera_snapshot(void) {
    lbl_1_bss_1010.unk_8 = lbl_1_bss_1010.unk_C8;
    lbl_1_bss_1010.unk_C = lbl_1_bss_1010.unk_CC;
    lbl_1_bss_1010.unk_10 = lbl_1_bss_1010.unk_D0;
    lbl_1_bss_1010.unk_14 = lbl_1_bss_1010.unk_D4;
    lbl_1_bss_1010.unk_18 = lbl_1_bss_1010.unk_D8;
    lbl_1_bss_1010.unk_1C = lbl_1_bss_1010.unk_DC;
    lbl_1_bss_1010.unk_20 = lbl_1_bss_1010.unk_E0;
    lbl_1_bss_1010.unk_24 = lbl_1_bss_1010.unk_E4;
    lbl_1_bss_1010.unk_28 = lbl_1_bss_1010.unk_E8;
    lbl_1_bss_1010.unk_3C = 0;
}
#else
#include "fzgx_interior.h"
/* The cluster members are separate objects here: cluster offsets 0x08, 0x3C and 0xC8 are
 * camera_state, lbl_1_bss_104C and lbl_1_bss_10D8. */
FZGX_OWNER(camera_state);
FZGX_OWNER(lbl_1_bss_104C);
FZGX_OWNER(lbl_1_bss_10D8);

// Copies the live camera state into its snapshot and resets the snapshot flag.
void camera_snapshot(void) {
    u32 *dst = (u32 *)camera_state__fzgx_owner;
    const u32 *src = (const u32 *)lbl_1_bss_10D8__fzgx_owner;
    s32 i;

    for (i = 0; i < 9; i++) {
        dst[i] = src[i];
    }
    *(u32 *)lbl_1_bss_104C__fzgx_owner = 0;
}
#endif
/* fzgx:end camera_snapshot */

/* fzgx:begin camera_get_state_object */
// Returns the camera state object's base address.
CameraState* camera_get_state_object(void) {
    return &camera_state;
}
/* fzgx:end camera_get_state_object */

/* fzgx:begin camera_get_state_field_0x4 */
// Returns the address of the camera state field at offset 4.
u32* camera_get_state_field_0x4(void) {
    return (u32 *)&camera_state.unk_4.x;
}
/* fzgx:end camera_get_state_field_0x4 */

/* fzgx:begin camera_get_state_field_0x8 */
// Returns the address of the camera state field at offset 0x8.
u32* camera_get_state_field_0x8(void) {
    return (u32 *)&camera_state.unk_4.y;
}
/* fzgx:end camera_get_state_field_0x8 */

/* fzgx:begin camera_get_state_field_0xc */
// Returns a pointer to the camera object's field at offset 0xC.
u32* camera_get_state_field_0xc(void) {
    return (u32 *)&camera_state.unk_4.z;
}
/* fzgx:end camera_get_state_field_0xc */

/* fzgx:begin camera_get_state_field_0x10 */
// Returns a pointer to the camera object's state field.
u32* camera_get_state_field_0x10(void) {
    return (u32 *)&camera_state.unk_10.x;
}
/* fzgx:end camera_get_state_field_0x10 */

/* fzgx:begin camera_get_state_field_0x14 */
// Returns a pointer to the camera object's field at offset 0x14.
u32* camera_get_state_field_0x14(void) {
    return (u32 *)&camera_state.unk_10.y;
}
/* fzgx:end camera_get_state_field_0x14 */

/* fzgx:begin camera_get_state_field_0x18 */
// Returns a pointer to the camera object's state field at offset 0x18.
u32* camera_get_state_field_0x18(void) {
    return (u32 *)&camera_state.unk_10.z;
}
/* fzgx:end camera_get_state_field_0x18 */

/* fzgx:begin camera_get_state_storage */
// Returns the camera state storage used by the surrounding camera code.
u8* camera_get_state_storage(void) {
    return lbl_1_bss_103C;
}
/* fzgx:end camera_get_state_storage */

/* fzgx:begin camera_get_extended_state_storage */
// Returns the storage reserved for the camera's extended state.
u8* camera_get_extended_state_storage(void) {
    return lbl_1_bss_108C;
}
/* fzgx:end camera_get_extended_state_storage */

/* fzgx:begin camera_get_state_flag */
// Returns the current camera state flag.
int camera_get_state_flag(void) {
    return lbl_1_bss_1014;
}
/* fzgx:end camera_get_state_flag */

/* fzgx:begin camera_enable_flags */
// Enables the camera state flags.
void camera_enable_flags(void) {
    camera_flag_1 = 1;
    camera_flag_0 = 1;
}
/* fzgx:end camera_enable_flags */

/* fzgx:begin camera_disable_flags */
// Clears the camera state flags.
void camera_disable_flags(void) {
    camera_flag_1 = 0;
    camera_flag_0 = 0;
}
/* fzgx:end camera_disable_flags */

/* fzgx:begin camera_are_flags_enabled */
// Returns whether the camera state flag is set.
BOOL camera_are_flags_enabled(void) {
    return camera_flag_1;
}
/* fzgx:end camera_are_flags_enabled */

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
f32 lbl_1_bss_1010 = 0.0f;
u8 lbl_1_bss_1014 = 0;
u8 lbl_1_bss_1015 = 0;
CameraState camera_state;
f32 lbl_1_bss_103C;
f32 lbl_1_bss_1040;
f32 lbl_1_bss_1044;
u8 camera_flag_0;
u8 camera_flag_1;
Bss_104C lbl_1_bss_104C;
u8 lbl_1_bss_105C[0x30];
u8 lbl_1_bss_108C[52];
f32 lbl_1_bss_10C0[6];
CameraState lbl_1_bss_10D8[2];
CameraState lbl_1_bss_1120;
u32 lbl_1_bss_1144;

/* .data: the camera editor's state (BD54 turns by lbl_1_data_4068; 406A is the cursor, 406B the selected item) */
u16 lbl_1_data_4068 = 0xF000;
u8 lbl_1_data_406A = 9;
u8 lbl_1_data_406B = 3;

/* fzgx:begin fn_1_B724 */

void fn_1_B724(Vec3 *pos, Vec3 *at, s16 roll, f32 fov) {
    f32 dz, dy, dx;

    camera_state.unk_4 = *pos;
    camera_state.unk_10 = *at;
    dx = camera_state.unk_4.x;
    dy = camera_state.unk_4.y;
    dz = camera_state.unk_4.z;
    dx -= camera_state.unk_10.x;
    dy -= camera_state.unk_10.y;
    dz -= camera_state.unk_10.z;
    dx *= dx;
    FZGX_MADD_EQ(dx, dy, dy);
    FZGX_MADD_EQ(dx, dz, dz);
    camera_state.unk_1C = fov;
    camera_state.unk_20 = roll;
    lbl_1_bss_103C = lbl_8006D0B4(dx);
    lbl_1_bss_1040 = 1.0f;
    lbl_1_bss_1044 = 0.1f;
    camera_flag_0 = 1;
    camera_flag_1 = 1;
    lbl_1_bss_1014 = 0;
    lbl_1_bss_1015 = 0;
    lbl_1_bss_104C.unk_0 = 0;
    lbl_1_bss_104C.unk_4 = 0;
    lbl_1_bss_104C.unk_8 = 200;
    lbl_1_bss_104C.unk_C = 0.01f;
}
/* fzgx:end fn_1_B724 */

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

/* fzgx:begin fn_1_B870 */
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

/* WARNING: compiler-diff device, not original code: retail pools 55.0f at .rodata 0x40C, before the zero images of
 * fn_1_B870's Vec3 locals; spelled inline it lands at 0x478 and 4 functions (fn_1_B870, fn_1_BD54, fn_1_C770,
 * fn_1_CC5C) differ in .rodata displacements. A plain static helper pools its literal where it is defined; the
 * pragma makes MWCC expand it (the unit is -inline on,noauto). The out-of-line copy is link-stripped. */
#pragma auto_inline on
static void camera_reset_view(void) {
    camera_state.unk_20 = 0;
    camera_state.unk_1C = 55.0f;
}
#pragma auto_inline reset

#pragma opt_lifetimes off
void fn_1_B870(void) {
    f32 speed;
    f32 clamped;
    f32 scale;
    s32 rot;
    s32 zoom;
    u32 buttons;
    s16 rotX;
    s16 rotY;

    if ((((B870Bss_D58 *)&lbl_1_bss_D58)->unk_8 >> 10) & 1) {
        camera_flag_0 ^= 1;
    }
    if (lbl_1_bss_1014 != 0) {
        fn_1_C770();
        return;
    }
    fn_8006EDBC(&camera_state.unk_4, &camera_state.unk_10, &rotX, &rotY);
    speed = lbl_1_bss_103C;
    speed = 0.040000000000000008 * speed;
    speed = speed * (1.0 + 4.0 * ((B870Bss_A48 *)&lbl_1_bss_A48)->unk_4 / 140.0);
    clamped = (speed > 50.0) ? 50.0 : speed;
    {
        Vec3 offsetA = {0.0f, 0.0f, 0.0f};
        Vec3 offsetB = {0.0f, 0.0f, 0.0f};
        Vec3 tmp;

        if (camera_flag_1 != 0 && !((((B870Bss_9F8 *)&lbl_1_bss_9F8)->unk_0 >> 6) & 1)) {
            offsetA.x = speed * (*((0) + (((B870Bss_A48 *)&lbl_1_bss_A48)->stick))) / 60.0;
            if ((((B870Bss_9F8 *)&lbl_1_bss_9F8)->unk_2 >> 9) & 1) {
                offsetA.y = clamped * (*((1) + (((B870Bss_A48 *)&lbl_1_bss_A48)->stick))) / 60.0;
            } else {
                offsetA.z = -clamped * (*((1) + (((B870Bss_A48 *)&lbl_1_bss_A48)->stick))) / 60.0;
            }
            offsetB.x = speed * (*((2) + (((B870Bss_A48 *)&lbl_1_bss_A48)->stick))) / 60.0;
            if (((*&((B870Bss_9F8 *)&lbl_1_bss_9F8)->unk_2) >> 9) & 1) {
                offsetB.y = clamped * (*((3) + (((B870Bss_A48 *)&lbl_1_bss_A48)->stick))) / 60.0;
            } else {
                offsetB.z = -clamped * (*((3) + (((B870Bss_A48 *)&lbl_1_bss_A48)->stick))) / 60.0;
            }
        }
        lbl_8006D7DC(&camera_state.unk_4);
        mathutil_mtxA_rotate_y(rotY);
        mathutil_mtxA_rotate_x(rotX);
        mathutil_mtxA_rotate_z(camera_state.unk_20);
        lbl_8006E1B0(&offsetA, &camera_state.unk_4);
        fn_8006E250(&camera_state.unk_10, &tmp);
        tmp.x += offsetB.x;
        tmp.y += offsetB.y;
        tmp.z += offsetB.z;
        lbl_8006E1B0(&tmp, &camera_state.unk_10);
        tmp.x = camera_state.unk_10.x - camera_state.unk_4.x;
        tmp.y = camera_state.unk_10.y - camera_state.unk_4.y;
        tmp.z = camera_state.unk_10.z - camera_state.unk_4.z;
        if (__fmadds(tmp.z, tmp.z, __fmadds(tmp.y, tmp.y, tmp.x * tmp.x)) < 0.09) {
            scale = 0.3 * lbl_8006D0E8(__fmadds(tmp.z, tmp.z, __fmadds(tmp.y, tmp.y, tmp.x * tmp.x)));
            camera_state.unk_10.x = camera_state.unk_4.x + (f32)FZGX_FMULS(tmp.x, scale);
            camera_state.unk_10.y = camera_state.unk_4.y + (f32)FZGX_FMULS(tmp.y, scale);
            camera_state.unk_10.z = camera_state.unk_4.z + (f32)FZGX_FMULS(tmp.z, scale);
        }
    }
    {
        Vec3 *pos = &camera_state.unk_4;
        Vec3 *lookAt = &camera_state.unk_10;
        f32 dx = pos->x;
        f32 dz = pos->z;
        f32 dy = pos->y;
        dx -= lookAt->x;
        dy -= lookAt->y;
        dz -= lookAt->z;
        dx = dx * dx;
        FZGX_MADD_EQ(dx, dy, dy);
        FZGX_MADD_EQ(dx, dz, dz);
        lbl_1_bss_103C = lbl_8006D0B4(dx);
    }
    if (((((B870Bss_9F8 *)&lbl_1_bss_9F8)->unk_2 >> 9) & 1) && camera_flag_1 != 0) {
        buttons = (*&(((B870Bss_9F8 *)&lbl_1_bss_9F8)->unk_0));
        if (buttons & 1) {
            rot = 0x800;
        } else {
            rot = ((buttons >> 1) & 1) ? -0x800 : 0;
        }
{
    CameraState *cam = &camera_state;
        cam->unk_20 += rot;
}
        buttons = ((B870Bss_9F8 *)&lbl_1_bss_9F8)->unk_0;
        if ((buttons >> 2) & 1) {
            zoom = 1;
        } else {
            zoom = ((buttons >> 3) & 1) ? -1 : 0;
        }
        camera_state.unk_1C += zoom;
        camera_state.unk_1C = (camera_state.unk_1C < 0.1) ? 0.1
                           : (camera_state.unk_1C > 90000.0) ? 90000.0 : camera_state.unk_1C;
        if ((((B870Bss_9F8 *)&lbl_1_bss_9F8)->unk_8 >> 9) & 1) {
            camera_reset_view();
        }
    }
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_B870 */

/* fzgx:begin fn_1_BD54 */
/* the camera TU's .rodata pool in retail order, ahead of this function's constants */

#define MTXA ((f32(*)[4])LC_BASE)

static inline void track_follow(Vec3 *t, Vec3 *a) {
    f32 (*src)[4];
    f32 (*dst)[4];
    f32 x;
    f32 z;
    f32 y;

    /* one name for the reads, one for the writes: as a chained pair the locked-cache matrix address stays a
     * real local, which gives retail's saved-register order (.bss base r29, flags r30) */
    dst = src = MTXA;
    psvec_set(t, src[2][3], src[1][3], src[0][3]);
    x = camera_state.unk_4.x += 0.1 * (t->x - camera_state.unk_4.x);
    y = camera_state.unk_4.y += 0.1 * (t->y - camera_state.unk_4.y);
    z = camera_state.unk_4.z += 0.1 * (t->z - camera_state.unk_4.z);
    camera_state.unk_10.x += 0.1 * (a->x - camera_state.unk_10.x);
    camera_state.unk_10.y += 0.1 * (a->y - camera_state.unk_10.y);
    camera_state.unk_10.z += 0.1 * (a->z - camera_state.unk_10.z);
    dst[0][3] = x;
    dst[1][3] = y;
    dst[2][3] = z;
}

/* retail multiplies and adds in separate fmul/fadd steps; with contraction MWCC fuses them into fmadd */
#pragma fp_contract off
void fn_1_BD54(void) {
    s16 rotY;
    s16 rotX;
    Vec3 t;
    Vec3 a;
    Vec3 b;
    Vec3 c;
    f32 value;
    u32 flags;

    lbl_1_data_4068 += (s8)lbl_1_bss_A48.unk_3 * 2;
    lbl_1_bss_1010 += 0.02 * (s8)lbl_1_bss_A48.unk_2;
    flags = fn_1_10780C(&a, &b, &c, &value);
    fn_80008C20(&a, &b, &c);
    if ((flags & 0x1400000) && !(flags & 1)) {
        lbl_8006E0B4(lbl_1_bss_1010, value, 60.0f);
    } else {
        lbl_8006E0B4(lbl_1_bss_1010, 15.0f, 60.0f);
    }
    mathutil_mtxA_rotate_x(lbl_1_data_4068);
    track_follow(&t, &a);
    fn_8006FB20(0.9f, (uptr)lbl_1_bss_105C);
    lbl_8006DB74(lbl_1_bss_105C);
    fn_8006F3E4(&rotX, &rotY, &camera_state.unk_20);
    lbl_8006DF44();
    lbl_8006DB74(lbl_1_bss_108C);
}
#pragma fp_contract reset
#undef MTXA
/* fzgx:end fn_1_BD54 */

/* fzgx:begin fn_1_BFA0 */

static inline void update_camera_transform(u8 *value) {
    lbl_8006D9D8(value + 0x10);
}

void fn_1_BFA0(void) {
    
    if (lbl_1_bss_1014 != 0) {
        fn_1_CC5C();
    }
    if (camera_flag_0 != 0) {
        update_camera_transform((u8 *)&camera_state);
        lbl_8006E14C(lbl_1_bss_1044);
        fn_1_55FC4(lbl_1_bss_1044);
        fn_80072558();
        fn_1_55FF0(lbl_1_bss_1040);
        if (lbl_801A6CE0 & 1) {
            fn_1_55210( (void *)FZGX_MMU_ADDR(*(u32 *)(*(uptr *)(lbl_1_bss_38454 + 8) + 0x20)));
        }
    }
}
/* fzgx:end fn_1_BFA0 */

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
// Copies the current camera parameters into the selected camera slot.
void camera_save_slot(u8 index) {
    lbl_1_bss_10D8[index] = camera_state;
}
/* fzgx:end camera_save_slot */

/* fzgx:begin fn_1_C10C */

void fn_1_C10C(u8 idx) {
    lbl_1_bss_1015 = 0;
    camera_state = lbl_1_bss_10D8[idx];
}
/* fzgx:end fn_1_C10C */

/* fzgx:begin fn_1_C178 */
void fn_1_C178(void *self) {
    OSReport("\t{ %3d, %1.3f, {  0,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f },  %5.1f, %5d, 0,},\n", lbl_1_bss_104C.unk_8, lbl_1_bss_104C.unk_C,
        lbl_1_bss_10D8[0].unk_4.x, lbl_1_bss_10D8[0].unk_4.y, lbl_1_bss_10D8[0].unk_4.z,
        lbl_1_bss_10D8[0].unk_10.x, lbl_1_bss_10D8[0].unk_10.y, lbl_1_bss_10D8[0].unk_10.z,
        lbl_1_bss_10D8[0].unk_1C, lbl_1_bss_10D8[0].unk_20);
    OSReport("\t              {  0,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f },  %5.1f, %5d, 0,}, %s},\n", lbl_1_bss_10D8[1].unk_4.x, lbl_1_bss_10D8[1].unk_4.y,
        lbl_1_bss_10D8[1].unk_4.z, lbl_1_bss_10D8[1].unk_10.x, lbl_1_bss_10D8[1].unk_10.y,
        lbl_1_bss_10D8[1].unk_10.z, lbl_1_bss_10D8[1].unk_1C, lbl_1_bss_10D8[1].unk_20,
        self);
}
/* fzgx:end fn_1_C178 */

/* fzgx:begin camera_report_position */
// Reports the camera's current position values for debugging.
void camera_report_position(void) {
    OSReport("\t{  %8.3f, %8.3f, %8.3f },\n", lbl_1_bss_10D8[0].unk_10.x,
             lbl_1_bss_10D8[0].unk_10.y, lbl_1_bss_10D8[0].unk_10.z);
}
/* fzgx:end camera_report_position */

/* fzgx:begin fn_1_C268 */
/* WARNING: compiler-diff device, not original code: retail pools 0.5f (the reciprocal of fn_1_C3B8's `/ 2.0f`) at .rodata
 * 0x4A0, before fn_1_C268's 55.0 at 0x4A8; spelled inline it lands after it and the displacements of fn_1_C3B8,
 * fn_1_C770 and fn_1_CC5C differ. Same mechanism as camera_reset_view. */
#pragma auto_inline on
static f32 camera_sway_half(f32 v) {
    return v / 2.0f;
}
#pragma auto_inline reset

void fn_1_C268(const char *arg) {
    if ((55.0) == lbl_1_bss_10D8[0].unk_1C) {
        OSReport("\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  PERS_DEGREE, %s},\n", lbl_1_bss_10D8[0].unk_4.x,
                 lbl_1_bss_10D8[0].unk_4.y, lbl_1_bss_10D8[0].unk_4.z,
                 lbl_1_bss_10D8[1].unk_4.x, lbl_1_bss_10D8[1].unk_4.y,
                 lbl_1_bss_10D8[1].unk_4.z, lbl_1_bss_10D8[0].unk_20, arg,
                 lbl_1_bss_10D8[0].unk_1C);
    } else {
        OSReport("\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  %11.3f, %s},\n", lbl_1_bss_10D8[0].unk_4.x,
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
    OSReport("\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  %11.3f, %s},\n",
             lbl_1_bss_10D8[0].unk_4.x, lbl_1_bss_10D8[0].unk_4.y,
             lbl_1_bss_10D8[0].unk_4.z, lbl_1_bss_10D8[0].unk_10.x,
             lbl_1_bss_10D8[0].unk_10.y, lbl_1_bss_10D8[0].unk_10.z,
             lbl_1_bss_10D8[0].unk_20, arg,
             lbl_1_bss_10D8[0].unk_1C);
}
/* fzgx:end fn_1_C304 */

/* fzgx:begin camera_snapshot noprologue */
// Copies the live camera state into its snapshot and resets the snapshot flag.
void camera_snapshot(void) {
    camera_state = lbl_1_bss_10D8[0];
    lbl_1_bss_104C.unk_0 = 0;
}
/* fzgx:end camera_snapshot */

/* fzgx:begin fn_1_C3B8 */
#define C3B8_B10C0 (*(CamSway *)&lbl_1_bss_10C0)
typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
} CamSway;

void fn_1_C3B8(void) {
    CameraState from = lbl_1_bss_10D8[0];
    CameraState to = lbl_1_bss_10D8[1];
    f32 t;

    switch (lbl_1_bss_104C.unk_4) {
    case 0:
        t = (f32)lbl_1_bss_104C.unk_0 / lbl_1_bss_104C.unk_8;
        lbl_8006D5A4(&from.unk_4, &to.unk_4, &camera_state.unk_4, t);
        lbl_8006D5A4(&from.unk_10, &to.unk_10, &camera_state.unk_10, t);
        camera_state.unk_1C = from.unk_1C + (f32)(t * (to.unk_1C - from.unk_1C));
        camera_state.unk_20 = from.unk_20 + (s16)(t * (to.unk_20 - from.unk_20));
        if (lbl_1_bss_104C.unk_0 >= lbl_1_bss_104C.unk_8) {
            lbl_1_bss_1015 = 0;
        }
        break;
    case 3:
        C3B8_B10C0.unk_8 -= 1.0f;
        if (C3B8_B10C0.unk_8 < camera_sway_half(C3B8_B10C0.unk_C)) {
            C3B8_B10C0.unk_10 -= C3B8_B10C0.unk_14;
        } else {
            C3B8_B10C0.unk_10 += C3B8_B10C0.unk_14;
        }
        t = C3B8_B10C0.unk_0 + C3B8_B10C0.unk_10;
        C3B8_B10C0.unk_0 = t;
        lbl_8006D5A4(&from.unk_4, &to.unk_4, &camera_state.unk_4, t);
        lbl_8006D5A4(&from.unk_10, &to.unk_10, &camera_state.unk_10, t);
        camera_state.unk_1C = from.unk_1C + (f32)(t * (to.unk_1C - from.unk_1C));
        camera_state.unk_20 = from.unk_20 + (s16)(t * (to.unk_20 - from.unk_20));
        if (lbl_1_bss_104C.unk_0 >= lbl_1_bss_104C.unk_8) {
            lbl_1_bss_1015 = 0;
        }
        break;
    case 2:
        lbl_8006D5A4(&camera_state.unk_4, &to.unk_4, &camera_state.unk_4, lbl_1_bss_104C.unk_C);
        lbl_8006D5A4(&camera_state.unk_10, &to.unk_10, &camera_state.unk_10, lbl_1_bss_104C.unk_C);
        camera_state.unk_1C += (f32)(lbl_1_bss_104C.unk_C * (to.unk_1C - camera_state.unk_1C));
        camera_state.unk_20 += (s32)(lbl_1_bss_104C.unk_C * (to.unk_20 - camera_state.unk_20));
        break;
    }
    lbl_1_bss_104C.unk_0++;
}
#undef C3B8_B10C0
/* fzgx:end fn_1_C3B8 */

/* fzgx:begin fn_1_C770 */

/* a value stepped past one end of [lo, hi] restarts from the other */
#define WRAP(v, lo, hi) ((v) > (hi) ? (lo) : ((v) < (lo) ? (hi) : (v)))

static inline s32 menu_prev(s32 item) {
    if (item - 1 > 38) return 0;
    return --item < 0 ? 38 : item;
}
static inline s32 menu_next(s32 item) {
    if (item + 1 > 38) return 0;
    return ++item < 0 ? 38 : item;
}

/* The camera editor's input: up/down picks an item, left/right edits or runs it. */
void fn_1_C770(void) {
    Obj_1_bss_D58 *pad = &lbl_1_bss_D58;
    s32 item;
    s32 dir;
    s32 step;
    s32 n;
    s32 v;
    f64 d;

    dir = 0;
    step = 1;
    if ((pad->unk_10 >> 8) & 1) {
        dir = 1;
    } else if ((pad->unk_10 >> 9) & 1) {
        dir = -1;
    }
    if (lbl_1_bss_BF0[5]) {
        step = 10.0f * lbl_1_bss_BF0[5];
    }

    item = lbl_1_data_406B;
    if (item == 1) {
        n = lbl_1_data_406A;
        n += dir * step;
        if (n > 15) {
            v = 0;
        } else {
            v = n < 0 ? 15 : n;
        }
        lbl_1_data_406A = v;
    }
    if (item == 2 && dir != 0) {
        lbl_1_bss_1014 = 0;
    }
    if (item == 3 && dir != 0) {
        camera_save_slot(0);
    }
    if ((s32)lbl_1_data_406B == 4 && dir != 0) {
        camera_save_slot(1);
    }
    if ((s32)lbl_1_data_406B == 5) {
        d = 0.0001 * dir * step;
        lbl_1_bss_104C.unk_C = WRAP(lbl_1_bss_104C.unk_C + d, 0.0, 0.5);
    }
    if ((s32)lbl_1_data_406B == 6) {
        v = lbl_1_bss_104C.unk_8 + dir * step;
        lbl_1_bss_104C.unk_8 = WRAP(v, 0, 1000);
    }
    if ((s32)lbl_1_data_406B == 7 && dir != 0) {
        lbl_1_bss_1015 = 1;
        lbl_1_bss_1120 = camera_state;
        lbl_1_bss_104C.unk_4 = 0;  /* NORMAL */
        camera_snapshot();
    }
    if ((s32)lbl_1_data_406B == 8 && dir != 0) {
        lbl_1_bss_1015 = 1;
        lbl_1_bss_1120 = camera_state;
        lbl_1_bss_104C.unk_4 = 3;  /* EASE_IN_OUT */
        fn_1_C038(0.0f, 1.0f, lbl_1_bss_104C.unk_8);
        camera_snapshot();
    }
    if ((s32)lbl_1_data_406B == 9 && dir != 0) {
        lbl_1_bss_1015 = 1;
        lbl_1_bss_1120 = camera_state;
        lbl_1_bss_104C.unk_4 = 2;  /* EASE_OUT */
        camera_snapshot();
    }
    if ((s32)lbl_1_data_406B == 10 && dir != 0) {
        fn_1_C10C(0);
    }
    if ((s32)lbl_1_data_406B == 11 && dir != 0) {
        fn_1_C10C(1);
    }
    if ((s32)lbl_1_data_406B == 12 && dir != 0) {
        lbl_1_bss_1014 = 0;
    }
    if ((s32)lbl_1_data_406B == 13 && dir != 0) {
        fn_1_C178("NORMAL");
    }
    if ((s32)lbl_1_data_406B == 14 && dir != 0) {
        fn_1_C178("EASE_OUT");
    }
    if ((s32)lbl_1_data_406B == 15 && dir != 0) {
        fn_1_C178("EASE_IN_OUT");
    }
    if ((s32)lbl_1_data_406B == 16 && dir != 0) {
        camera_report_position();
    }
    if ((s32)lbl_1_data_406B == 17 && dir != 0) {
        fn_1_C268("STATIC_MOVE_PERS");
    }
    if ((s32)lbl_1_data_406B == 18 && dir != 0) {
        fn_1_C304("STATIC_FIX");
    }

    if ((pad->unk_10 >> 3) & 1) {
        lbl_1_data_406B = menu_prev(lbl_1_data_406B);
    } else if ((pad->unk_10 >> 2) & 1) {
        lbl_1_data_406B = menu_next(lbl_1_data_406B);
    }

    if (lbl_1_bss_1015 != 0) {
        fn_1_C3B8();
    }
    if (((lbl_1_bss_D58.unk_0 >> 10) & 1) && ((lbl_1_bss_D58.unk_8 >> 11) & 1)) {
        lbl_1_bss_1015 = 0;
        lbl_1_bss_1014 = 0;
    }
}
#undef WRAP
/* fzgx:end fn_1_C770 */

/* fzgx:begin fn_1_CC5C */

#pragma opt_common_subs off

/* one past the camera state block: a field address equal to it has no value to show */
#define END_ADDR ((uptr)&lbl_1_bss_1144)

/* the field address is advanced through a pointer cast so the offset stays on the
 * address variable (retail: addi r3, r3, 0xc; lfs f1, 0x0(r3)) */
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

void fn_1_CC5C(void) {
    fn_1_CC5C_Color colors[3] = { { 0x00, 0xFF, 0x00, 0xFF }, { 0x80, 0x80, 0x80, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF } };
    u8 idx;
    u16 x;
    u16 y;
    uptr p;

    idx = lbl_1_data_406A;
    x = (idx % 4) * 150;
    y = ((idx >> 2) & 0x3F) * 60;
    if (((lbl_1_bss_D58.unk_2 >> 8) & 1) == 0) {
        fn_1_49410();
        fn_1_4954C(2.0f);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_495FC();
        fn_1_496FC(x, y);

        SELECT_COLOR(0);
        fn_1_4A0D8("CAM\203G\203f\203B\203^\n");
        SELECT_COLOR(1);
        p = (uptr)&lbl_1_data_406A;
        PRINT_VALUE("\202\242\202\307\202\244 ", lbl_1_data_406A);
        SELECT_COLOR(2);
        fn_1_4A0D8("\202\306\202\266\202\351\n");
        SELECT_COLOR(3);
        fn_1_4A0D8("\203Z\203b\203g \203J\203\201\203\211A\n");
        SELECT_COLOR(4);
        fn_1_4A0D8("\203Z\203b\203g \203J\203\201\203\211B\n");
        SELECT_COLOR(5);
        p = (uptr)&lbl_1_bss_104C;
        ADVANCE(12);
        PRINT_VALUE2("\221\254\223x %1.3f\n", FIELD(f32));
        SELECT_COLOR(6);
        p = (uptr)&lbl_1_bss_104C;
        ADVANCE(8);
        PRINT_VALUE2("\203R\203} %3d\n", FIELD(u32));
        SELECT_COLOR(7);
        fn_1_4A0D8("NORMAL      : PLAY\n");
        SELECT_COLOR(8);
        fn_1_4A0D8("EASE_IN_OUT : PLAY\n");
        SELECT_COLOR(9);
        fn_1_4A0D8("EASE_OUT    : PLAY\n");
        SELECT_COLOR(10);
        fn_1_4A0D8("\203J\203\201\203\211A\202\311\210\332\223\256\n");
        SELECT_COLOR(11);
        fn_1_4A0D8("\203J\203\201\203\211B\202\311\210\332\223\256\n");
        SELECT_COLOR(12);
        fn_1_4A0D8("\202\306\202\266\202\351\n\n");
        SELECT_COLOR(13);
        fn_1_4A0D8(" NORMAL");
        SELECT_COLOR(14);
        fn_1_4A0D8(" OUT");
        SELECT_COLOR(15);
        fn_1_4A0D8(" IN_OUT\n");
        SELECT_COLOR(16);
        fn_1_4A0D8(" CAM_B");
        SELECT_COLOR(17);
        fn_1_4A0D8(" STATIC");
        SELECT_COLOR(18);
        fn_1_4A0D8(" STATIC_FIX\n");
        SELECT_COLOR(19);
        fn_1_4A0D8("\n");
        SELECT_COLOR(20);
        p = (uptr)&lbl_1_bss_104C;
        PRINT_VALUE("TIMER:%d\n", lbl_1_bss_104C.unk_0);
        SELECT_COLOR(21);
        p = (uptr)&camera_state;
        ADVANCE(28);
        PRINT_VALUE(" pers:%5.3f", FIELD(f32));
        SELECT_COLOR(22);
        p = (uptr)&camera_state;
        ADVANCE(32);
        PRINT_VALUE(" zang:%04hx\n", FIELD(s16));
        SELECT_COLOR(23);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(4);
        PRINT_VALUE("\203J\203\201\203\211A x:%5.3f", FIELD(f32));
        SELECT_COLOR(24);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(8);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(25);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(12);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(26);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(16);
        PRINT_VALUE("\201@\201@\201@  x:%5.3f", FIELD(f32));
        SELECT_COLOR(27);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(20);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(28);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(24);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(29);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(28);
        PRINT_VALUE("  pers:%5.3f\n", FIELD(f32));
        SELECT_COLOR(30);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(32);
        PRINT_VALUE("  zang:%04hx\n", FIELD(s16));
        SELECT_COLOR(31);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(40);
        PRINT_VALUE("\203J\203\201\203\211B x:%5.3f", FIELD(f32));
        SELECT_COLOR(32);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(44);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(33);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(48);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(34);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(52);
        PRINT_VALUE("\201@\201@\201@  x:%5.3f", FIELD(f32));
        SELECT_COLOR(35);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(56);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(36);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(60);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(37);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(64);
        PRINT_VALUE("  pers:%5.3f\n", FIELD(f32));
        SELECT_COLOR(38);
        p = (uptr)&lbl_1_bss_10D8;
        ADVANCE(68);
        PRINT_VALUE("  zang:%04hx\n", FIELD(s16));
    }
}
#pragma opt_common_subs reset
#undef END_ADDR
#undef ADVANCE
#undef FIELD
#undef SELECT_COLOR
#undef PRINT_VALUE
#undef PRINT_VALUE2
/* fzgx:end fn_1_CC5C */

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
    return (u8 *)&lbl_1_bss_103C;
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

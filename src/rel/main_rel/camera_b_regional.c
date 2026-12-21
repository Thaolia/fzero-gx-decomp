/* Previously matched Japan/PAL units of camera_b.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/car.h"
#include "rel/main_rel/driver_model.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "game/main_rel/car_types.h"





typedef signed short s16;

typedef unsigned char u8;



typedef float f32;

typedef struct camera_update_transition_Camera {
u8 pad_00[0x78];
s16 unk_78;
u8 pad_7A[0x2A];
s16 unk_A4;
} camera_update_transition_Camera;

typedef Car CameraTarget;

typedef struct {
    f32 x, y, z;
} CamVec;

typedef struct fn_1_8B10_CameraObject {
    s16 pad_00;
    s16 kind;
    u8 pad_04[0xA0];
    s16 index;
} fn_1_8B10_CameraObject;

typedef struct CameraOutput {
    f32 x0;
    f32 y0;
    s16 flags0;
    u8 pad_0A[2];
    f32 x1;
    f32 y1;
    s16 flags1;
    u8 pad_16[2];
    f32 x2;
    f32 y2;
    s16 flags2;
} CameraOutput;

typedef struct { f32 x, y, z; } Vec;

typedef struct {
u8 pad_0[0x8];
f32 unk_8;
u8 pad_C[0x6C];
s16 unk_78;
u8 pad_7A[0x12];
Vec unk_8C;
Vec unk_98;
s16 unk_A4;
u8 pad_A6[0x13E];
Vec unk_1E4;
f32 unk_1F0;
f32 unk_1F4;
u8 pad_1F8[2];
s16 unk_1FA;
} fn_1_AEB8_Camera;

typedef struct {
    u8 pad_0[0x2];
    s16 unk_2;
    u8 pad_4[0x4];
    f32 unk_8;
    u8 pad_C[0x4];
    CamVec unk_10;
    u8 pad_1C[0xC];
    CamVec unk_28;
    f32 unk_34[3][4];
    u8 pad_64[0x14];
    s16 unk_78;
    u8 pad_7A[0x12];
    CamVec unk_8C;
    CamVec unk_98;
    s16 unk_A4;
    u8 pad_A6[0x14A];
    f32 unk_1F0;
    f32 unk_1F4;
    u8 pad_1F8[0x2];
    s16 unk_1FA;
} fn_1_AFC8_Camera;

extern void *fn_1_868C0(s8 index);
extern s8 fn_1_A5DC4(void);
extern const f32 lbl_1_rodata_200;
extern const f32 lbl_1_rodata_204;
extern void fn_1_8B10(fn_1_8B10_CameraObject *camera, CameraOutput *output);
extern void camera_update_transition(camera_update_transition_Camera *);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_x__fzgx_offset_C(f32,f32);
#else
#include "mathutil_entry.h"
#include "rel/main_rel/game_mode.h"
#define mathutil_mtxA_rotate_x__fzgx_offset_C mathutil_mtxA_rotate_x_s_c
#endif
extern void fn_1_AEB8(fn_1_AEB8_Camera *camera);
extern void fn_1_AFC8(fn_1_AFC8_Camera *cam);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL scales frame counts written for 60 Hz to the 50 Hz display (render_util_pal42_r1.c) */
extern u32 fn_80008E30(u32 value);
#endif

/* fzgx:begin fn_1_8B10 */
typedef DriverModel CameraData;  /* retail 0x118/0x11C are unk_114.y/.z: the pad view broke on LP64 (as M-120) */

typedef struct fn_1_8B10_CameraEntry {
    f32 x;
    f32 y;
    s16 flags0;
    u8 pad_0A[2];
    f32 x1;
    f32 y1;
    s16 flags1;
    u8 pad_16[2];
    f32 x2;
    f32 y2;
    s16 flags2;
    u8 pad_22[2];
} fn_1_8B10_CameraEntry;





void fn_1_8B10(fn_1_8B10_CameraObject *camera, CameraOutput *output) {
    CameraTarget *target;
    CameraData *data;

    target = ((CameraTarget *)fn_1_868C0(camera->kind));
    if (camera->index == 0 && target != 0 && (data = (CameraData *)target->unk_394) != 0) {
        output->x0 = lbl_1_rodata_200 + data->unk_114.y;
        output->y0 = data->unk_114.z;
        output->flags0 = 0;
        output->x1 = lbl_1_rodata_200 + data->unk_114.y;
        output->y1 = data->unk_114.z;
        output->flags1 = 0;
        output->x2 = lbl_1_rodata_200 + data->unk_114.y;
        output->y2 = data->unk_114.z;
        output->flags2 = 0x1AAA;
    } else {
        output->x0 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].x;
        output->y0 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].y;
        output->flags0 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].flags0;
        output->x1 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].x1;
        output->y1 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].y1;
        output->flags1 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].flags1;
        output->x2 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].x2;
        output->y2 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].y2;
        output->flags2 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].flags2;

        if (fn_1_A5DC4() != 0) {
            f32 adjust;
            switch (camera->index) {
            case 1:
                adjust = lbl_1_rodata_200;
                break;
            case 2:
                adjust = lbl_1_rodata_204;
                break;
            case 3:
                adjust = lbl_1_rodata_204;
                break;
            default:
                adjust = lbl_1_rodata_200;
                break;
            }
            output->x0 -= adjust;
            output->x1 -= adjust;
            output->x2 -= adjust;
        }
    }
}
/* fzgx:end fn_1_8B10 */

/* fzgx:begin camera_update_transition */
// Advances the camera's transition state and updates its active view.
void camera_update_transition(camera_update_transition_Camera *camera) {
    if (camera->unk_78 == 0) {
        camera->unk_A4++;
        if (camera->unk_A4 >= camera_transition_count) {
            camera->unk_A4 = 0;
        }
        fn_1_AEB8( (fn_1_AEB8_Camera *)(camera_update_transition_Camera *)(camera));
    }

    fn_1_AFC8( (fn_1_AFC8_Camera *)(camera_update_transition_Camera *)(camera));

    if (camera->unk_78 != 0) {
        camera->unk_78--;
    }
}
/* fzgx:end camera_update_transition */

/* fzgx:begin fn_1_AEB8 */


typedef struct {
u32 unk_0;
Vec position;
Vec target;
f32 value;
s16 count;
s16 pad;
} TransitionConfig;
typedef struct {
s32 mode;
f32 unk_4;
TransitionConfig config;
u8 pad_2C[0x28];
} TransitionPreset;
void fn_1_AEB8(fn_1_AEB8_Camera *camera) {
TransitionPreset *preset;
TransitionConfig config;
Vec position;
s32 index = camera->unk_A4;
if (lbl_1_bss_960 == 14) {
camera_transition_count = 14;
preset = &((TransitionPreset *)&lbl_1_data_3BD0)[index];
} else {
camera_transition_count = 5;
preset = &((TransitionPreset *)&lbl_1_data_3A2C)[index];
}
config = preset->config;
position = config.position;
camera->unk_1E4 = position;
camera->unk_1F0 = 0.0f;
camera->unk_1F4 = 0.0f;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
camera->unk_78 = fn_80008E30(preset->mode);
#else
camera->unk_78 = preset->mode;
#endif
camera->unk_8C = config.position;
camera->unk_98 = config.target;
camera->unk_1FA = config.count;
camera->unk_8 = config.value;
camera->unk_1FA = config.count;
}
/* fzgx:end fn_1_AEB8 */

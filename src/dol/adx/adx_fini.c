#include "types.h"

/* WARNING: compiler-diff device, not original code. Under MWCC the ADXF state is one view from
 * lbl_80186630 to lbl_80186FA8, so both functions address every part off one base as retail does.
 * The parts are separate objects (dol/data), and the tables hold pointers (include/adx/adxf.h):
 * elsewhere the functions use those objects and clear them by their own size. */
#ifdef __MWERKS__
typedef struct {
    s32 counter;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    u8 field_14[0x20];
    u8 field_34[0x100];
    s32 field_134;
    u8 field_138[0x400];
    u8 field_538[0x440];
} AdxfState;

extern AdxfState lbl_80186630;
#else
#include "adx/adxf.h"

extern s32 lbl_80186630[4];
extern s32 lbl_80186640;
extern u16 lbl_80186644[ADXF_COMMAND_HISTORY];
extern ADXFCommandRecord lbl_80186664[ADXF_COMMAND_HISTORY];
extern s32 lbl_80186764;
extern uptr lbl_80186768[ADXF_MAX_PARTITIONS];
extern ADXFFile lbl_80186B68[ADXF_MAX_FILES];
#endif

// CRI build stamp: volatile keeps the pointer and its string in the image (ADXF_Init reads it).
const char *const volatile lbl_80091250 = "\nADXF/GC Ver.7.07 Build:May  9 2003 17:10:05\n";
extern void ADXF_CloseAll(void);
extern void *memset(void *, int, u32);

#ifdef __MWERKS__
void ADXF_Finish(void) {
    AdxfState *state = &lbl_80186630;

    if (--state->counter == 0) {
        ADXF_CloseAll();
        state->field_04 = -1;
        state->field_08 = 0;
        state->field_0c = 0;
        state->field_134 = 0;
        state->field_10 = 0;
        memset(state->field_14, 0, 0x20);
        memset(state->field_34, 0xff, 0x100);
        memset(state->field_138, 0, 0x400);
        memset(state->field_538, 0, 0x440);
    }
}

void ADXF_Init(void) {
    AdxfState *state = &lbl_80186630;

    lbl_80091250;
    if (state->counter == 0) {
        memset(state->field_538, 0, 0x440);
        memset(state->field_138, 0, 0x400);
        memset(state->field_34, 0xff, 0x100);
        memset(state->field_14, 0, 0x20);
        state->field_10 = 0;
        state->field_134 = 0;
        state->field_0c = 0;
        state->field_08 = 0;
        state->field_04 = -1;
    }
    state->counter++;
}
#else
void ADXF_Finish(void) {
    if (--lbl_80186630[0] == 0) {
        ADXF_CloseAll();
        lbl_80186630[1] = -1;
        lbl_80186630[2] = 0;
        lbl_80186630[3] = 0;
        lbl_80186764 = 0;
        lbl_80186640 = 0;
        memset(lbl_80186644, 0, sizeof(lbl_80186644));
        memset(lbl_80186664, 0xff, sizeof(lbl_80186664));
        memset(lbl_80186768, 0, sizeof(lbl_80186768));
        memset(lbl_80186B68, 0, sizeof(lbl_80186B68));
    }
}

void ADXF_Init(void) {
    lbl_80091250;
    if (lbl_80186630[0] == 0) {
        memset(lbl_80186B68, 0, sizeof(lbl_80186B68));
        memset(lbl_80186768, 0, sizeof(lbl_80186768));
        memset(lbl_80186664, 0xff, sizeof(lbl_80186664));
        memset(lbl_80186644, 0, sizeof(lbl_80186644));
        lbl_80186640 = 0;
        lbl_80186764 = 0;
        lbl_80186630[3] = 0;
        lbl_80186630[2] = 0;
        lbl_80186630[1] = -1;
    }
    lbl_80186630[0]++;
}
#endif

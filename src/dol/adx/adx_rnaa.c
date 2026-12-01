#include "types.h"

extern void AXRNA_SetAdjsfreqFlg(void *, u32);
extern int AXRNA_SetStmHdInfo(void);
extern int AXRNA_DiscardData(void);
extern void AXRNA_SetBitPerSmpl(void *, u32);
extern void AXRNA_SetOutPan(void *, int, int);
struct AXRNAHandle;
extern void AXRNA_SetOutVol(struct AXRNAHandle *, s32);
extern void AXRNA_SetSfreq(void *, s32);
extern void AXRNA_SetNumChan(u8 *, s32);
extern void AXRNA_ExecServer(void);
extern u32 AXRNA_GetNumRoom(uptr);
extern s32 AXRNA_GetNumData(uptr);
extern void AXRNA_SetPlaySw(void *, int);
extern void AXRNA_SetTransSw(void *, int);
extern void AXRNA_Destroy(uptr);
extern struct AXRNAHandle *AXRNA_Create(void **, long);
extern void AXRNA_EntryErrFunc(void (*callback)(void *object, const char *message), void *object);
extern void AXRNA_Finish(void);
extern void AXRNA_Init(void);

void fn_8004ED3C(void *rna, u32 flag) {
    AXRNA_SetAdjsfreqFlg(rna, flag);
}

s32 fn_8004ED5C(void *rna, void *info) {
    AXRNA_SetStmHdInfo();
    return 0;
}

// fn_8004ED80: empty in retail (single blr).
void fn_8004ED80(void *rna, s32 value) {
}

s32 fn_8004ED84(struct AXRNAHandle *rna, s32 samples) {
    return AXRNA_DiscardData();
}

void fn_8004EDA4(void *rna, s32 bits) {
    AXRNA_SetBitPerSmpl(rna, bits);
}

void fn_8004EDC4(void *rna, s32 channel, s32 pan) {
    AXRNA_SetOutPan(rna, channel, pan);
}

void fn_8004EDE4(struct AXRNAHandle *handle, s32 value) {
    AXRNA_SetOutVol(handle, value);
}

void fn_8004EE04(void *rna, s32 rate) {
    AXRNA_SetSfreq(rna, rate);
}

void fn_8004EE24(void *rna, s32 count) {
    AXRNA_SetNumChan(rna, count);
}

void fn_8004EE44(void) {
    AXRNA_ExecServer();
}

s32 fn_8004EE64(void *rna) {
    return AXRNA_GetNumRoom((uptr)rna);
}

s32 fn_8004EE84(void *rna) {
    return AXRNA_GetNumData((uptr)rna);
}

void fn_8004EEA4(void *rna, s32 enabled) {
    AXRNA_SetPlaySw(rna, enabled);
}

void fn_8004EEC4(void *rna, s32 enabled) {
    AXRNA_SetTransSw(rna, enabled);
}

void fn_8004EEE4(struct AXRNAHandle *rna) {
    AXRNA_SetPlaySw(rna, 0);
    AXRNA_SetTransSw(rna, 0);
    AXRNA_Destroy((uptr)rna);
}

struct AXRNAHandle *fn_8004EF28(void **inputs, s32 max_channels, void *work) {
    return AXRNA_Create(inputs, max_channels);
}

void fn_8004EF48(void (*callback)(void *object, const char *message), void *object) {
    AXRNA_EntryErrFunc(callback, object);
}

void fn_8004EF68(void) {
    AXRNA_Finish();
}

void fn_8004EF88(void) {
    AXRNA_Init();
}

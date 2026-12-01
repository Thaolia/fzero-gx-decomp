#ifndef REL_PROFILE_PROFILE_SCENE_H
#define REL_PROFILE_PROFILE_SCENE_H

#include "types.h"

/* Hand-owned: one entry of lbl_16_data_82C1C, the profile module's scene table (name, then three
 * handlers; fn_16_910 reads the entry for the current scene). Retail's entries are 0x2C bytes; the
 * data unit (data/lbl_16_data_82BF8.c) defines the table with this type outside MWCC, where the
 * handlers widen and the entries are 0x38 bytes. Members are named by their retail offset. */
typedef struct ProfileScene {
    char name[0x20];
    void (*unk_20)(void);
    void (*unk_24)(void);
    void (*unk_28)(void);
} ProfileScene;

#endif  // REL_PROFILE_PROFILE_SCENE_H

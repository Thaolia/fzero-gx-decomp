#ifndef REL_MAIN_REL_BURNER_FX_ENTRY_H
#define REL_MAIN_REL_BURNER_FX_ENTRY_H

#include "types.h"
#include "fzgx_layout.h"

/* One element of an effect table (Sig_fn_1_7A67C_EffectTable.entries): retail is {id, pointer, third
 * word, time}, 0x10 bytes. The third word is 1 in the lbl_1_data_2C870/2C890/2C8B0/2C8D0 tables and a
 * pointer in the model tables fn_1_7A67C reads. Outside the 32-bit layout the pointer at +4 widens like
 * the typed data units (pointer at +8, third word and time after it), and the third word stays 32 bits
 * as there; readers convert it with BURNER_FX_SLOT_PTR. */
#if FZGX_RETAIL_LAYOUT
typedef void *BurnerFxSlot;
#define BURNER_FX_SLOT_PTR(x) (x)
#else
typedef u32 BurnerFxSlot;
#define BURNER_FX_SLOT_PTR(x) ((void *)(uptr)(x))
#endif

typedef struct {
    u32 id;
    u8 *unk_4;
    BurnerFxSlot unk_8;
    f32 time;
} BurnerFxEntry;

#endif

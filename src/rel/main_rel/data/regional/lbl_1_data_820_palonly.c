/* PAL fragment (M-164, pal_split): the PAL submode table lbl_1_data_7C0 (PAL .data 0x820, 201 entries of 0x2C bytes = 0x228C) and the
   text object lbl_1_data_2A20 after it (0x2AAC, the 0x1B zero bytes up to the unit end 0x2AE0 belong to it), PAL retail bytes as typed C.
   Placed by `pal_split` (explicit PAL addresses): the USA table (200 entries, .data 0x7C0) is not this table. Against the USA one the PAL
   table has SMD_OPTION_LANGUAGE (index 80) and SMD_TITLE_SEL50_60 (index 165) inserted and SMD_OPTION_DMY1 (USA 85) removed, so every
   submode from 80 on moves (port request M-164): the PAL index IS the submode value fn_1_ECC receives. Hand-typed, not
   generated: pal2c.py would write the names as u32 words, which the little-endian host reads reversed. MWCC: the retail bytes
   (objdiff / `dtk shasum` are the check). Host: the same entries; the two PILOTPOINT stubs are named by their PAL addresses in the
   retail link (fn_1_3E83C, fn_1_3E880: one blr each, as the USA fn_1_3E628 / fn_1_3E66C), the host defines them under the USA names. */
#include "types.h"

typedef void (*PalSubmodeFn)(void);
typedef struct {
    char name[0x20];
    PalSubmodeFn f20;
    PalSubmodeFn f24;
    PalSubmodeFn f28;
} PalSubmodeEntry;

extern void fn_1_12B4(void);
extern void fn_1_12FC(void);
extern void fn_1_1300(void);
extern void fn_1_382C4(void);
extern void fn_1_384E8(void);
extern void fn_1_385A4(void);
extern void fn_1_3867C(void);
extern void fn_1_38BBC(void);
extern void fn_1_38CF4(void);
extern void fn_1_3908C(void);
extern void fn_1_391F0(void);
extern void fn_1_39420(void);
extern void fn_1_395CC(void);
extern void fn_1_39C60(void);
extern void fn_1_3A044(void);
extern void fn_1_3A2C4(void);
extern void fn_1_3A330(void);
extern void fn_1_3AEC4(void);
extern void fn_1_3B11C(void);
extern void fn_1_3B7D4(void);
extern void fn_1_3C880(void);
extern void fn_1_3CDB0(void);
extern void fn_1_3CE94(void);
extern void fn_1_3DB9C(void);
extern void fn_1_3DDAC(void);
extern void fn_1_3DE80(void);
extern void fn_1_3E5D0(void);
extern void fn_1_3E62C(void);
extern void fn_1_3E670(void);
extern void fn_1_3E6D8(void);
extern void fn_1_3EA70(void);
extern void fn_1_A97E4(void);
extern void fn_1_A9810(void);
extern void fn_1_A983C(void);
extern void fn_1_156554(void);
extern void fn_1_156558(void);
extern void fn_1_15655C(void);
extern void fn_1_156560(void);
extern void fn_1_156564(void);
extern void fn_1_156568(void);
extern void fn_1_15656C(void);
extern void fn_1_15657C(void);
extern void fn_1_156580(void);
extern void fn_1_156584(void);
extern void fn_1_156588(void);
extern void fn_1_15658C(void);
extern void fn_1_156590(void);
extern void fn_1_156594(void);
extern void fn_1_156598(void);
#ifdef __MWERKS__
extern void fn_1_3E83C(void);
extern void fn_1_3E880(void);
#define PAL_PILOTPOINT_F20 fn_1_3E83C
#define PAL_PILOTPOINT_F28 fn_1_3E880
#else
extern void fn_1_3E628(void);
extern void fn_1_3E66C(void);
#define PAL_PILOTPOINT_F20 fn_1_3E628
#define PAL_PILOTPOINT_F28 fn_1_3E66C
#endif

extern PalSubmodeEntry lbl_1_data_7C0[201];
extern char lbl_1_data_2A20[0x34];

#pragma explicit_zero_data on
__declspec(section ".data") PalSubmodeEntry lbl_1_data_7C0[201] __attribute__((aligned(8))) = {
    {"SMD_ADV_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ADV_PROG", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_ADV_LOGO", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_ADV_DEMO", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_ADV_MEMCARD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_ADV_DMY2", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ADV_DMY3", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ADV_DMY4", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ADV_DMY5", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ADV_DMY6", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ADV_DMY7", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ADV_DMY8", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ADV_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_SEL_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_SEL_MODE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_COURSE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_MACHINE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_COM", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_CONFIG", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_MAGCARD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_CUST_LOAD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_CHALLENGER_STANDBY", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_CHALLENGER_WAIT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_MAGCARD_BUY", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_MAG_NAME_INPUT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_MAGCARD_DATA", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_CAUTION", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_MEMCARD_CHECK", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_GAMEDATA_LOAD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_CUSTDATA_LOAD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_MAGCARD_SUCCEED", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_CARD_ALL", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_SINGLECHECK", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_RECORD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_START_YOUR_ENGINE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_SEL_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_GAME_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_GAME_COURSE_INTRO", fn_1_382C4, fn_1_384E8, fn_1_385A4},
    {"SMD_GAME_CUSTOMIZE", fn_1_3867C, fn_1_38BBC, fn_1_38CF4},
    {"SMD_GAME_COURSE_VIEW", fn_1_3908C, fn_1_391F0, fn_1_39420},
    {"SMD_GAME_RACE_START", fn_1_395CC, fn_1_39C60, fn_1_3A044},
    {"SMD_GAME_RACE", fn_1_3A2C4, fn_1_3A330, fn_1_3AEC4},
    {"SMD_GAME_RACE_RESULT", fn_1_3B11C, fn_1_3B7D4, fn_1_3C880},
    {"SMD_GAME_FAIL_RESULT", fn_1_3CDB0, fn_1_3CE94, fn_1_3DB9C},
    {"SMD_GAME_PILOTPOINT", PAL_PILOTPOINT_F20, fn_1_3E62C, PAL_PILOTPOINT_F28},
    {"SMD_GAME_OVER", fn_1_3DDAC, fn_1_3DE80, fn_1_3E5D0},
    {"SMD_GAME_TICKET", fn_1_3E670, fn_1_3E6D8, fn_1_3EA70},
    {"SMD_GAME_DMY2", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_GAME_DMY3", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_GAME_DMY4", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_GAME_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TEST_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TEST_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_INPUT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_DIP", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_MOTION", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_BITMAP", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_ARAMFONT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_STGCHK", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_CARCHK", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_MODEL", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_SOUND", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_PHYS", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_CLOTH", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_PARTS", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_NAME_ENTRY", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_RUN", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TEST_DMY2", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TEST_DMY3", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TEST_DMY4", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TEST_DMY5", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TEST_DMY6", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TEST_DMY7", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TEST_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_OPTION_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_OPTION_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_SAVE_WAIT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_CTRL_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_CARD_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_WIDE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_LANGUAGE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_CALIB", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_RUMBLE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_PCUST", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_CARD_MANAGE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_CARD_GDATA", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_OPTION_DMY2", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_OPTION_DMY3", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_OPTION_DMY4", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_OPTION_DMY5", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_OPTION_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_CUST_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_CUST_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_MEMCARD_SAVE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_MEMCARD_LOAD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_GARAGE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_FZCAR_SEL", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_GARAGE_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_EMB_TOPMENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_EMB_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_EMB_MAKER", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_EMB_PRO", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_EMB_MEM", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_SHOP_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_PASTE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_MACHINE_NAME", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_PILOT_SEL", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_PARTS_CUST", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_COLCH_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_CAR_SHOP_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_SHOP_TOP", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_ITEM_SHOP", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CUST_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_CARCOLCHG_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_CARCOLCHG_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CARCOLCHG_SELCAR", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CARCOLCHG_LOAD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CARCOLCHG_SAVE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CARCOLCHG_SELMATE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CARCOLCHG_CHGCOL", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CARCOLCHG_EZSEL", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_CARCOLCHG_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ACSETUP_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_ACSETUP_MOTOR", fn_1_156554, fn_1_156558, fn_1_15655C},
    {"SMD_ACSETUP_COM", fn_1_156560, fn_1_156564, fn_1_156568},
    {"SMD_ACSETUP_MAGCARD", fn_1_15656C, fn_1_15657C, fn_1_156580},
    {"SMD_ACSETUP_DIMMCLEAR", fn_1_156584, fn_1_156588, fn_1_15658C},
    {"SMD_ACSETUP_CALIBRATION", fn_1_156590, fn_1_156594, fn_1_156598},
    {"SMD_ACSETUP_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_MOVIE_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_MOVIE_TEST", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_MOVIE_MPEG", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_MOVIE_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_STORY_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_STORY_START", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_SEL_SCN", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_OPENING", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_MISSION", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_CAR_SETTING", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_RACE_START", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_RACE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_RACE_RESULT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_RACE_FALLOUT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_RACE_BROKEN", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_NEXT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_FAIL", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_MOVIE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_ENDING", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_AFT_ENDING", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_GAMEOVER", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_STORY_DMY1", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_STORY_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TITLE_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_TITLE_PROG", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_MEMCARD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_MAIN", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_DEMO", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_LOGO", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_WARNING", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_OPERATION", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_RATING", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_CARD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_RANKING", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_MOVIE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_SEL50_60", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_TITLE_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_REPLAY_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_REPLAY_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_REPLAY_WATCH", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_REPLAY_WAIT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_REPLAY_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_PP_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_PP_PREPARE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_PP_RESULT_POINT", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_PP_GARAGE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_PP_PASSWORD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_PP_MACHINE_GET", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_PP_MEMCARD", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_PP_GAMEOVER", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_PP_DEST", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_PP_DMY4", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_PP_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_WIN_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_WIN_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_WIN_WINNING", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_WIN_INTERVIEW", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_WIN_RUNNING", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_WIN_PODIUM", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_WIN_DEST", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_WIN_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_PROFILE_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_PROFILE_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_DRIVER_PROFILE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_MACHINE_PROFILE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_MOVIE_PROFILE", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_PROFILE_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_INT_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300},
    {"SMD_INT_MENU", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_INT_INTERVIEW", fn_1_A97E4, fn_1_A9810, fn_1_A983C},
    {"SMD_INT_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_2A20[0x34] __attribute__((aligned(4))) = "sub  mode: error %d:%s.\n";
#pragma explicit_zero_data reset

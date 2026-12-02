#ifndef SOFDEC_MWS_PLAYER_H
#define SOFDEC_MWS_PLAYER_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#include "sofdec/mwsst.h"
#include "sofdec/mwsfdlib_state.h"

/* Hand-owned: the MWSFD player (MWPLY), 0x228 bytes in retail, 0x338 where pointers are 8 bytes
 * (MWS_PLAYER_SIZE, mwsfdlib_state.h). One definition for every file that reads or writes a
 * player: the members that hold addresses are pointers, so no raw offset is needed and the
 * layout is the compiler's on every target. Members are named by their retail offset where no
 * name is known. The library work that holds eight of them is mwsfdcre.c's MwsLibraryWork. */
typedef struct SfdHandle SfdHandle;
typedef struct ADXStream ADXStream;
typedef struct LSC LSC;

typedef struct MwsPictureUserConfig {
    void *buffer;
    int buffer_size;
    int element_size;
} MwsPictureUserConfig;

typedef struct MwsCreateParams {
    int file_type;
    int maximum_bps;
    int width;
    int height;
    int frame_count;
    int decoder_count;
    void *work;
    int work_size;
    int composition_mode;
    int buffer_format;
    int field_28;
    int field_2C;
} MwsCreateParams;

typedef struct MwsPlayer {
    const void *interface;
    int active;
    int status;
    MwsCreateParams create;
    int playback_mode;
    SfdHandle *sfd;
    ADXStream *stream;
    void *transport;
    LSC *loader;
    int field_050;
    int field_054;
    int flow_limit;
    int sleeping_server;
    int in_mwply_server;
    int in_sfd_server;
    int decoder_server_active;
    int field_06C;
    signed char concat_play;
    signed char concat_stopped;
    signed char paused;
    unsigned char field_073;
    int entry_count;
    int field_078;
    int field_07C;
    int field_080;
    int field_084;
    int picture_structure;
    int chroma_format;
    int field_090;
    int field_094;
    int field_098;
    int chroma_position_0;
    int chroma_position_1;
    unsigned char reserved_0A4[4];
    struct SfxHandle *sfx;
    void *composition_work;
    int composition_work_size;
    unsigned char reserved_0B4[8];
    MwsPictureUserConfig internal_picture_user;
    unsigned char reserved_0C8[12];
    MwsPictureUserConfig *picture_user;
    void *picture_user_work;
    int picture_user_header_size;
    int picture_user_write;
    int picture_user_read;
    SJ *additional_info_sj;
    void *additional_info_buffer;
    int additional_info_buffer_size;
    /* The tag state of the additional information (mwsftag_GetAinfFromSj): retail's words in
     * order; elsewhere the two addresses are 8-byte members packed into the same 0x1C bytes. */
#if FZGX_RETAIL_LAYOUT
    void *additional_info_copy;
    unsigned char reserved_0F8[4];
    int previous_tag_number;
    int tag_state;
    unsigned char *tag_data;
    int tag_size;
    unsigned char reserved_10C[4];
#else
    int previous_tag_number;
    void *additional_info_copy;
    int tag_state;
    int tag_size;
    unsigned char *tag_data;
#endif
    char *filename;
    int filename_capacity;
    int start_requested;
    int file_offset;
    int file_length;
    int file_end_position;
    SJ *supply_sj;
    SJ *input_sj;
    void *input_buffer;
    int input_buffer_size;
    int input_buffer_extra_size;
    int supply_mode;
    void *supply_buffer;
    int supply_buffer_size;
    int supply_buffer_extra_size;
    SJ *memory_sj;
    void *memory_buffer;
    int memory_buffer_size;
    void *arena;
    unsigned int arena_size;
    unsigned char *arena_cursor;
    unsigned int arena_used;
    int allocation_count;
    void *allocations[32];
    MwsStHandle sound;
    unsigned char reserved_204[0x20];
    int sound_state;
} MwsPlayer;

typedef char mws_player_size_check[sizeof(MwsPlayer) == MWS_PLAYER_SIZE ? 1 : -1];
CHECK_OFFSET(MwsPlayer, playback_mode, 0x3C);
CHECK_OFFSET(MwsPlayer, sfd, 0x40);
CHECK_OFFSET(MwsPlayer, loader, 0x4C);
CHECK_OFFSET(MwsPlayer, paused, 0x72);
CHECK_OFFSET(MwsPlayer, picture_structure, 0x88);
CHECK_OFFSET(MwsPlayer, chroma_position_1, 0xA0);
CHECK_OFFSET(MwsPlayer, sfx, 0xA8);
CHECK_OFFSET(MwsPlayer, additional_info_sj, 0xE8);
CHECK_OFFSET(MwsPlayer, additional_info_copy, 0xF4);
CHECK_OFFSET(MwsPlayer, previous_tag_number, 0xFC);
CHECK_OFFSET(MwsPlayer, tag_state, 0x100);
CHECK_OFFSET(MwsPlayer, tag_data, 0x104);
CHECK_OFFSET(MwsPlayer, tag_size, 0x108);
CHECK_OFFSET(MwsPlayer, supply_sj, 0x128);
CHECK_OFFSET(MwsPlayer, input_sj, 0x12C);
CHECK_OFFSET(MwsPlayer, entry_count, 0x74);
CHECK_OFFSET(MwsPlayer, concat_play, 0x70);
CHECK_OFFSET(MwsPlayer, filename, 0x110);
CHECK_OFFSET(MwsPlayer, allocations, 0x16C);
CHECK_OFFSET(MwsPlayer, sound, 0x1EC);

#endif

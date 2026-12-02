#ifndef SOFDEC_SFLIB_H
#define SOFDEC_SFLIB_H

#include "types.h"

/* SFLIB_libwork (lbl_12_bss_7C64, defined in sfd_lib.c): the Sofdec library's global work area. */

/* The transport interfaces the application registers (mwsfd_trentry), copied here by
 * fn_12_2F7AC: pointers, 15 of them. */
typedef struct SfdTransportRegistry {
    const void *entries[15];
} SfdTransportRegistry;

typedef void (*SfdErrorCallback)(void *object, int error);

typedef struct SfdErrorInfo {
    SfdErrorCallback callback;
    void *callback_object;
    int first_error;
    int field_0C;
    int field_10;
} SfdErrorInfo;

typedef struct SfdTimerLibraryWork {
    int fields[3];
} SfdTimerLibraryWork;

typedef struct SfdLibraryWork {
    int default_conditions[100];
    const SfdTransportRegistry *transport_registry_source;
    int timer_source;
    int field_0198;
    SfdErrorInfo error_info;
    SfdTimerLibraryWork timer_work;
    int buffer_work;
    SfdTransportRegistry transport_registry;
    int reset_in_progress;
    void *retained_adxt; /* the ADXT movie sfd_adxt.c keeps across a reset */
    struct SfdHandle *handles[8];
} SfdLibraryWork;

#endif

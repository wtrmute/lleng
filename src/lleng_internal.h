#ifndef LLENG_INTERNAL_H
#define LLENG_INTERNAL_H

#include <lleng.h>
#include <stdckdint.h>

/*
 * 1. Constant definitions
 */

constexpr size_t LLENG_MAX_REGISTERED_SLOTS = 64;

/*
 * 2. Type definitions
 */

// Do not confuse with lleng_status!
typedef enum lleng_state {
    LLENG_STATE_READY = 0,
    LLENG_STATE_PROFILE_OPEN,
    LLENG_STATE_COURSE_MOUNTED,
#ifdef LLENG_ENABLE_AUTHORING
    LLENG_STATE_AUTHOR_EDIT,
    LLENG_STATE_AUTHOR_PREVIEW
#endif
} lleng_state;

typedef struct lleng_blob_slot {
    size_t          len;
    uint8_t const * ptr;
} lleng_blob_slot;

struct lleng_engine {
    lleng_os_services os;
    lleng_state       state;

    int64_t           last_now_utc;
    uint64_t          used_slots;
    lleng_blob_slot   blob_slots[LLENG_MAX_REGISTERED_SLOTS];

#ifdef LLENG_THREADSAFE
    uintptr_t         engine_mtx;
#endif
};

/*
 * 3. Internal subsystem prototypes
 */

#endif

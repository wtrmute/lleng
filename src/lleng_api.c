/*
 * This file contains the implementation of the seven API functions,
 * and a few static functions for support.
 * 
 * Note that, unlike the public header where backwards compatibility
 * must be maintained, here we can use idiomatic C23.
 */

#include "lleng_internal.h"
#include <string.h>
// <stdbit.h> support is still kind of sparse, so we provide a polyfill
#if defined(__has_include) && __has_include(<stdbit.h>)
#    include <stdbit.h>
#else
#    include <limits.h>
static inline uint32_t
lleng_first_trailing_zero_u32(uint32_t bitmap) {
    if (bitmap == UINT32_MAX) {
         // all bits set to 1, return 0
         return 0;
    }
#    if defined(__GNUC__) || defined(__clang__)
    // gcc and Clang have a builtin for this
    return (uint32_t) __builtin_ctz(~bitmap) + 1UL; // C23 counts from 1, not 0.
#    else
    // we have to fall back on counting and shifting
    uint32_t pos = 1UL;
    while (bitmap & 1UL) {
        bitmap >>= 1;
        ++ pos;
    }
    return pos;
#    endif
}

static inline uint32_t
lleng_first_trailing_zero_u64(uint64_t bitmap) {
    if (bitmap == UINT64_MAX) {
        return 0;
    }
#    if defined(__GNUC__) || defined(__clang__)
    return (uint32_t) __builtin_ctzll(~bitmap) + 1UL;
#    else
    uint32_t pos = 1UL;
    while (bitmap & 1UL) {
        bitmap >>= 1;
        ++ pos;
    }
    return pos;
#    endif
}

#    define stdc_first_trailing_zero(bitmap) _Generic((bitmap), \
        uint32_t: lleng_first_trailing_zero_u32,                \
        uint64_t: lleng_first_trailing_zero_u64                 \
    )
#endif

LLENG_API [[nodiscard("leaks initialized engine instance")]]
lleng_engine *
lleng_init(
    lleng_os_services const os[static const 1]
) {
    // 1. Check whether os is present and has all required callbacks
    if (!(os && os->mem.alloc && os->mem.realloc && os->mem.dealloc)) return nullptr;

    // 2. Allocate and initialize engine state.
    lleng_engine * engine = os->mem.alloc(os->mem.ctx, sizeof(struct lleng_engine));
    if (!engine) return nullptr;
    // Fields that are not explicitly initialized receive a value of 0.
    *engine = (lleng_engine) {
        .os = (lleng_os_services) {
            .mem = (lleng_mem_ops) {
                .ctx     = os->mem.ctx    ,
                .alloc   = os->mem.alloc  ,
                .realloc = os->mem.realloc,
                .dealloc = os->mem.dealloc
            }
        },
    };

    return engine;
}

LLENG_API [[nodiscard("leaks allocated JSON response; free with lleng_free_result()")]]
char *
lleng_request(
    lleng_engine engine[static const 1],
    size_t       json_len,
    char const   json_in[static const restrict json_len] 
) {
    (void) json_len; (void) json_in;
    char const prototype[] = "{\"ok\":true,\"data\":null}";
    constexpr size_t result_len = sizeof(prototype) / sizeof(prototype[0]); // also  counts the terminating '\0'
    if (!(engine && engine->os.mem.alloc)) return nullptr;
    char * result = engine->os.mem.alloc(engine->os.mem.ctx, result_len);
    if (!result) return nullptr;
    memcpy(result, prototype, result_len);

    return result;
}

LLENG_API
void
lleng_free_result(
    lleng_engine    engine[static const 1],
    char * restrict result
) {
    if (engine && engine->os.mem.dealloc && result) {
        engine->os.mem.dealloc(engine->os.mem.ctx, result);
    }
    return;
}

LLENG_API [[nodiscard("check returned status for errors")]]
lleng_status
lleng_get_blob_size(
    lleng_engine            engine[static const 1],
    char const   * restrict media_id,
    char const   * restrict target_mime,
    size_t                  out_size[static const 1]
) {
    (void) engine; (void) media_id; (void) target_mime;
    if (out_size) *out_size = 0;

    return LLENG_OK;
}

LLENG_API [[nodiscard("check returned status for errors")]]
lleng_status
lleng_get_blob(
    lleng_engine            engine[static const 1],
    char const   * restrict media_id,
    char const   * restrict target_mime,
    size_t                  buf_len,
    uint8_t                 out_buf[static const restrict buf_len],
    size_t                  out_written[static const 1]
) {
    (void) engine; (void) media_id, (void) target_mime; (void) buf_len, (void) out_buf;
    if (out_written) *out_written = 0;
    return LLENG_OK;
}

LLENG_API [[nodiscard("returns 0 on failure or handle needed for lleng_request()")]]
uint64_t
lleng_register_blob(
    lleng_engine  engine[static const 1],
    size_t        buf_len,
    uint8_t const buf[static const restrict buf_len]
) {
    // engine must exist, the buffer must exist and have a non-zero length
    if (!(engine && buf_len && buf)) return LLENG_ERR_INVALID_ARG;
#ifdef LLENG_THREADSAFE
    // acquire lock
#endif
    uint64_t handle = (uint64_t) stdc_first_trailing_zero(engine->used_slots);
    if (!handle) {
#ifdef LLENG_THREADSAFE
        // release lock
#endif
        return handle; //  == 0: slot exhaustion
    }
    size_t idx = handle - 1;
    engine->used_slots &= (1 << idx); // mark slot as used
#ifdef LLENG_THREADSAFE
    // release lock
#endif
    engine->blob_slots[idx].len = buf_len;
    engine->blob_slots[idx].ptr = buf;

    return handle;
}

LLENG_API
void
lleng_finish(
    lleng_engine engine[static const 1]
) {
    if (!engine) return;
    // deinit everything else first
    // last thing: deallocate engine itself, losing access to engine->os for good
    engine->os.mem.dealloc(engine->os.mem.ctx, engine);
    return;
}

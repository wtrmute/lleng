#ifndef LLENG_H
#define LLENG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * 1. Symbol visibility and calling conventions
 */
#if defined(LLENG_STATIC)
#    define LLENG_API
#elif defined(_WIN32) || defined(__CYGWIN__)
#    if defined(LLENG_EXPORTS)
#        define LLENG_API __declspec(dllexport)
#    else
#        define LLENG_API __declspec(dllimport)
#    endif
#elif defined(__GNUC__) || defined(__clang__)
#    define LLENG_API __attribute__((visibility("default")))
#else
#    define LLENG_API
#endif

/*
 * 2. C23 / C++17 attribute portability
 */
#if defined(__cplusplus) && defined(__has_cpp_attribute)
#    if __has_cpp_attribute(nodiscard) > 201907L
#        define LLENG_NODISCARD(msg) [[nodiscard(msg)]]
#    elif __has_cpp_attribute(nodiscard)
#        define LLENG_NODISCARD(msg) [[nodiscard]]
#    endif
#elif !defined(__cplusplus) && defined(__has_c_attribute)
#    if __has_c_attribute(nodiscard)
#        define LLENG_NODISCARD(msg) [[nodiscard(msg)]]
#    endif
#endif
#ifndef LLENG_NODISCARD
#    define LLENG_NODISCARD(msg)
#endif

/*
 * 3. C / C++ pointer argument interop & Gustedt's pointer taxonomy
 */
#ifdef __cplusplus
#    define LLENG_EXTERN_C_BEGIN extern "C" {
#    define LLENG_EXTERN_C_END   }
#    if defined(__GNUC__) || defined(__clang__) || defined(_MSC_VER)
#        define LLENG_RESTRICT __restrict
#    else
#        define LLENG_RESTRICT
#    endif
#    define LLENG_NOEXCEPT noexcept
#    define LLENG_OPT_OBJ(name, ...)         * __VA_ARGS__ name
#    define LLENG_OBJ(name, ...)             * __VA_ARGS__ name
#    define LLENG_ARRAY(name, len, ...)      * __VA_ARGS__ name
#    define LLENG_DYN_BUFFER(name, len, ...) * __VA_ARGS__ name
#else
#    define LLENG_EXTERN_C_BEGIN
#    define LLENG_EXTERN_C_END
#    define LLENG_RESTRICT restrict
#    define LLENG_NOEXCEPT
#    define LLENG_OPT_OBJ(name, ...)         * __VA_ARGS__ name
#    define LLENG_OBJ(name, ...)             name[static __VA_ARGS__ 1]
#    define LLENG_ARRAY(name, len, ...)      name[static __VA_ARGS__ (len)]
#    define LLENG_DYN_BUFFER(name, len, ...) name[__VA_ARGS__ (len)]
#endif

LLENG_EXTERN_C_BEGIN

/*
 * 4. Type definitions
 */

/// @brief Opaque type for representing an engine's state.
///
typedef struct lleng_engine lleng_engine;

/// @brief An enum for describing the status of several operations
///
typedef enum lleng_status {
    LLENG_OK                     =  0,
    LLENG_ERR_INVALID_ARG        = -1,
    LLENG_ERR_NO_MEMORY          = -2,
    LLENG_ERR_IO                 = -3,
    LLENG_ERR_NOT_FOUND          = -4,
    LLENG_ERR_BUFFER_TOO_SMALL   = -5,
    LLENG_ERR_CRYPTO             = -6,
    LLENG_ERR_BUSY               = -7,
    LLENG_ERR_UNSUPPORTED_FORMAT = -8
} lleng_status;

/// @brief Hooks for allocating memory.
///
typedef struct lleng_mem_ops {
    void * ctx;
    void * (*  alloc)(void * ctx, size_t size);
    void * (*realloc)(void * ctx, void * ptr, size_t new_size);
    void   (*dealloc)(void * ctx, void * ptr);
} lleng_mem_ops;

/// @brief The struct containing all operating system hooks for the engine's use.
///
typedef struct lleng_os_services {
    lleng_mem_ops mem;
} lleng_os_services;

/*
 * 5. API functions
 */

/// @brief Initializes a new engine innstance using caller-supplied OS services.
/// 
/// @param os a pointer to an instance of @c lleng_os_services with the required callbacks supplied.
/// @returns a pointer to the new instance, or @c NULL on allocation failure or missing required callbacks.
LLENG_API LLENG_NODISCARD("leaks initialized engine instance")
lleng_engine *
lleng_init(
    lleng_os_services const LLENG_OBJ(os)
) LLENG_NOEXCEPT;

/// @brief Executes a synchronous JSON RPC command/query against the engine.
/// @param engine a ponter to an instance of @a lleng_engine.
/// @param json_len the size of the @a json_in string in bytes.
/// @param json_in a pointer to a caller-owned UTF-8 string containing a valid JSON request. It need not be zero-terminated.
/// @returns a caller-owned, zero-terminated UTF-8 string containing the JSON response to the request.
///          This result string must be released using @a lleng_free_result.
LLENG_API LLENG_NODISCARD("leaks allocated JSON response; free with lleng_free_result()")
char *
lleng_request(
    lleng_engine * engine,
    size_t         json_len,
    char const     LLENG_DYN_BUFFER(json_in, json_len, LLENG_RESTRICT)
) LLENG_NOEXCEPT;

/// @brief Frees a JSON response string returned by lleng_request().
/// @param engiine a pointer to an instance of @a lleng_engine.
/// @param result a pointer to the result string to be freed.
LLENG_API
void
lleng_free_result(
    lleng_engine *                engine,
    char         * LLENG_RESTRICT result
) LLENG_NOEXCEPT;

/// @brief Queries the exact byte size of a media asset in the mounted course.
/// @param engine a ponter to an instance of @a lleng_engine.
/// @param media_id a caller-owned, zero-terminated UTF8 string containing the ID of the asset being queried.
/// @param target_mime a caller-owned, zero-terminated UTF-8 string containing the MIME type of the desired asset format. See notes.
/// @param out_size a pointer to an @a usize_t object to hold the length of the string.
/// @returns a status code describing whether the operation succeeded or whether there was an error.
/// @note If @a target_mime is @c NULL, returns the raw stored size.
/// @note If @a target_mime is "audio/wav" for an "audio/qoa" asset, returns decoded WAV size.
LLENG_API LLENG_NODISCARD("check returned status for errors")
lleng_status
lleng_get_blob_size(
    lleng_engine *               engine,
    char const * LLENG_RESTRICT media_id,
    char const * LLENG_RESTRICT target_mime,
    size_t                      LLENG_OBJ(out_size)
) LLENG_NOEXCEPT;

/// @brief Copies (and optionally transcodes, e.g. QOA -> WAV) a media asset into out_buf.
/// @param engine a pointer to an instance of @a lleng_engine.
/// @param media_id a caller-owned, zero-terminated UTF-8 string containing the ID of the asset being queried.
/// @param target_mime a caller-owned, zero-terminated UTF-8 string containing the MIME type of the desired asset format. See notes.
/// @param buf_len the size of the @a out_buf buffer in bytes.
/// @param out_buf a ponter to a region of memory the engine will write the asset to.
/// @param out_written a pointer to an @a usize_t object where the number of bytes actually written to @a out_buf will be stored.
/// @returns a status code describing whether the operation succeeded or whether there was an error.
/// @note If @a target_mime is @c NULL, the asset will be written in its native format.
/// @note If @a target_mime is "audio/wav" for an "audio/qoa" asset, returns asseet in uncompressed WAV format.
LLENG_API LLENG_NODISCARD("check returned status for errors")
lleng_status
lleng_get_blob(
    lleng_engine *                engine,
    char const   * LLENG_RESTRICT media_id,
    char const   * LLENG_RESTRICT target_mime,
    size_t                        buf_len,
    uint8_t                       LLENG_DYN_BUFFER(out_buf, buf_len, LLENG_RESTRICT),
    size_t                        LLENG_OBJ(out_written)
) LLENG_NOEXCEPT;

/// @brief Registers an external caller-owned binary buffer (e.g. recorded WAV audio or media upload) for use in the next lleng_request() call.
/// @param engine a pointer to an instance of @a lleng_engine.
/// @param buf_len the size of the @a buf in bytes.
/// @param buf a pointer to a a region of memory of at least @a buf_len bytes containing the asset in question.
/// @returns a non-zero handle (1..64) to pass in JSON, or 0 on failure/exhaustion.
/// @note Caller must keep buffer alive until lleng_request() consumes/releases it.
LLENG_API LLENG_NODISCARD("returns 0 on failure or handle needed for lleng_request()")
uint64_t
lleng_register_blob(
    lleng_engine * engine,
    size_t         buf_len,
    uint8_t const  LLENG_ARRAY(buf, buf_len, LLENG_RESTRICT)
) LLENG_NOEXCEPT;

/// @brief Closes databases, releases internal resources, and destroys the instance.
/// @param engine a pointer to an instance of @a lleng_engine.
LLENG_API
void
lleng_finish(
    lleng_engine * engine
) LLENG_NOEXCEPT;

LLENG_EXTERN_C_END
#endif

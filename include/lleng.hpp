// C++20 convenience header
#ifndef LLENG_HPP
#define LLENG_HPP

#include "lleng.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace lleng {

    class LLEng {
        public:
            // Custom deleter that routes response string cleanup through lleng_free_result()
            struct ResultDeleter {
                lleng_engine * owner = nullptr;

                void operator()(char * ptr) const noexcept {
                    if (owner != nullptr && ptr != nullptr) {
                        lleng_free_result(owner, ptr);
                    }
                }
            };

            using Result = std::unique_ptr<char, ResultDeleter>;

            // Factory method: returns std::nullopt if lleng_init() fails
            [[nodiscard]] static std::optional<LLEng> create(const lleng_os_services & os) noexcept {
                lleng_engine * raw = lleng_init(&os);
                if (raw == nullptr) {
                    return std::nullopt;
                }
                return LLEng(raw);
            }

            ~LLEng() noexcept {
                reset();
            }

            // non-copyable
            LLEng(const LLEng & other) = delete;
            LLEng & operator=(const LLEng &) = delete;

            // movable
            LLEng(LLEng && other) noexcept
                : handle_(std::exchange(other.handle_, nullptr)) {}
            
            LLEng & operator=(LLEng && other) noexcept {
                if (this != &other) {
                    reset();
                    handle_ = std::exchange(other.handle_, nullptr);
                }
                return *this;
            }

            void reset() noexcept {
                if (handle_ != nullptr) {
                    lleng_finish(handle_);
                    handle_ = nullptr;
                }
            }

            [[nodiscard]] explicit operator bool() const noexcept {
                return handle_ != nullptr;
            }

            [[nodiscard]] lleng_engine * native_handle() const noexcept {
                return handle_;
            }

            /*
             * JSON request (zero-copy RAII result + std::string convenience)
             */
            [[nodiscard]] Result request(const char * json_in) const noexcept {
                char * raw_out = lleng_request(handle_, std::strlen(json_in), json_in);
                return Result(raw_out, ResultDeleter{handle_});
            }
            [[nodiscard]] Result request(const std::string & json_in) const noexcept {
                return request(json_in.c_str());
            }

            /*
             * BLOB retrieval
             */
            [[nodiscard]] lleng_status blob_size(const char * media_id,
                                                 const char * target_mime,
                                                 std::size_t & out_size) noexcept {
                return lleng_get_blob_size(handle_, media_id, target_mime, & out_size);
            }
            [[nodiscard]] lleng_status blob_size(std::string & media_id,
                                                 std::string & target_mime,
                                                 std::size_t & out_size) {
                return blob_size(media_id.c_str(), target_mime.c_str(), out_size);
            }
            [[nodiscard]] lleng_status read_blob(const char * media_id, const char * target_mime, std::span<std::byte> out_buf, std::size_t & out_written) const noexcept {
                return lleng_get_blob(
                    handle_,
                    media_id,
                    target_mime,
                    out_buf.size(),
                    reinterpret_cast<uint8_t *>(out_buf.data()),
                    & out_written
                );
            }

            // Convenience overload: allocates an exact-sized std::vector<std::byte>
            [[nodiscard]] std::optional<std::vector<std::byte>> fetch_blob(const char * media_id, const char * target_mime) const {
                std::size_t size = 0ULL;
                lleng_status st = lleng_get_blob_size(handle_, media_id, target_mime, &size);
                if (st != LLENG_OK || size == 0) {
                    return std::nullopt;
                }
                std::vector<std::byte> data(size);
                std::size_t written = 0ULL;
                st = lleng_get_blob(
                    handle_,
                    media_id,
                    target_mime,
                    size,
                    reinterpret_cast<uint8_t *>(data.data()),
                    & written
                );
                if (st != LLENG_OK || written != size) {
                    return std::nullopt;
                }
                return data;
            }

            /*
             * Input BLOB registration
             */
            [[nodiscard]] uint32_t register_blob(std::span<std::byte> data) const noexcept {
                return lleng_register_blob(
                    handle_,
                    data.size(),
                    reinterpret_cast<const uint8_t *>(data.data())
                );
            }

            // Accepts std::span<const uint8_t>, std::string_view, etc. as values via std::as_bytes
            template <typename T>
                requires std::is_trivially_copyable_v<T>
            [[nodiscard]] uint32_t register_blob(std::span<const T> data) const noexcept {
                return register_blob(std::as_bytes(data));
            }

        private:
            explicit LLEng(lleng_engine * raw) noexcept : handle_(raw) {}

            lleng_engine * handle_ = nullptr;
    }; // class LLEng

} // namespace lleng

#endif // LLENG_HPP

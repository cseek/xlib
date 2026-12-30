
/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-30 09:39:57
 * @Description:
 * Copyright (c) 2025 by Aurson, All Rights Reserved.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef INTERNAL_LOGGER_H
#define INTERNAL_LOGGER_H

#include "aurson_updater_sdk.h"
#include "fmt/format.h"
#include <cstdint>
#include <limits>
#include <utility>

namespace aurson_sdk {
class Logger {
public:
    explicit Logger(
        // clang-format off
        AursonUpdaterLogLevel log_level,
        decltype(AursonUpdaterCallback::log_callback) log_callback = nullptr,
        void *context = nullptr) noexcept
        // clang-format on
        : _log_level(log_level),
          _log_callback(log_callback),
          _context(context) {
    }

    ~Logger() = default;

    template <typename... Args>
    void info(fmt::format_string<Args...> format, Args &&...args) const noexcept {
        log(AursonUpdaterLogLevelInfo, format, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void debug(fmt::format_string<Args...> format, Args &&...args) const noexcept {
        log(AursonUpdaterLogLevelDebug, format, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void warn(fmt::format_string<Args...> format, Args &&...args) const noexcept {
        log(AursonUpdaterLogLevelWarn, format, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void error(fmt::format_string<Args...> format, Args &&...args) const noexcept {
        log(AursonUpdaterLogLevelError, format, std::forward<Args>(args)...);
    }

private:
    template <typename... Args>
    void log(
        AursonUpdaterLogLevel       level,
        fmt::format_string<Args...> format,
        Args &&...args) const noexcept {
        if(_log_callback == nullptr || _log_level == AursonUpdaterLogLevelOff || level > _log_level) {
            return;
        }
        try {
            fmt::basic_memory_buffer<char, 1024> buffer;
            fmt::format_to(std::back_inserter(buffer), format, std::forward<Args>(args)...);
            if(buffer.size() > (std::numeric_limits<uint32_t>::max)()) {
                return;
            }
            const auto message_len = static_cast<uint32_t>(buffer.size());
            buffer.push_back('\0');
            _log_callback(_context, level, buffer.data(), message_len);
        } catch(...) {
            // Logging must not interfere with business logic.
        }
    }

private:
    AursonUpdaterLogLevel                         _log_level;
    decltype(AursonUpdaterCallback::log_callback) _log_callback;
    void                                         *_context;
};

}  // namespace aurson_sdk

#endif  // INTERNAL_LOGGER_H

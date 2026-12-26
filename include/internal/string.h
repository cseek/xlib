/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 11:19:52
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 17:00:30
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

#ifndef INTERNAL_STRING_H
#define INTERNAL_STRING_H

#include <cstddef>
#include <cstring>

namespace aurson_sdk {
/// @brief Copies a string into a fixed-capacity buffer.
/// @param dest The destination buffer.
/// @param capacity The destination buffer capacity in bytes.
/// @param src The source string.
/// @return The number of bytes copied, excluding the null terminator.
inline std::size_t copy_string_truncated(
    char*       dest,
    std::size_t capacity,
    const char* src) {
    if(dest == nullptr || capacity == 0) {
        return 0;
    }

    if(src == nullptr) {
        dest[0] = '\0';
        return 0;
    }

    std::size_t length = 0;

    while(length < capacity - 1 && src[length] != '\0') {
        ++length;
    }

    std::memmove(dest, src, length);
    dest[length] = '\0';

    return length;
}

/// @brief Copies a string into a fixed-size character array.
/// @tparam N The destination array capacity.
/// @param dest The destination array.
/// @param src The source string.
/// @return The number of bytes copied, excluding the null terminator.
template <std::size_t N>
inline std::size_t copy_string_truncated(
    char (&dest)[N],
    const char* src) {
    return copy_string_truncated(dest, N, src);
}

}  // namespace aurson_sdk

#endif  // INTERNAL_STRING_H

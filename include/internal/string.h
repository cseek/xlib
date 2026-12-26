/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 11:19:52
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 11:32:00
 * @Description:
 * Copyright (c) 2026 by Aurson, All Rights Reserved.
 */
#ifndef INTERNAL_STRING_H
#define INTERNAL_STRING_H

#include <cstring>

namespace aurson_sdk {
/// @brief Copies a string from src to dest, truncating if necessary to fit in dest.
/// @param dest The destination buffer.
/// @param src The source string.
/// @return void
inline void copy_string_truncated(char* dest, const char* src) {
    int dest_len = strlen(dest) + 1;  // Include space for null terminator
    int copy_len = strlen(src) < dest_len - 1 ? strlen(src) : dest_len - 1;
    memcpy(dest, src, copy_len);
    dest[copy_len] = '\0';
}
}  // namespace aurson_sdk
#endif  // INTERNAL_STRING_H
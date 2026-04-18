/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-04-18 17:41:01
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
#ifndef MACRO_H
#define MACRO_H

#include <cstring>

#define CHECK_TRUE(condition, return_value) \
    do {                                    \
        if(!(condition)) {                  \
            return return_value;            \
        }                                   \
    } while(0)

#define SAFE_DELETE(ptr)   \
    do {                   \
        if(ptr) {          \
            delete ptr;    \
            ptr = nullptr; \
        }                  \
    } while(0)

#define SAFE_MEMCPY(dest, src)                                                  \
    do {                                                                        \
        int dest_len = sizeof(dest);                                            \
        int copy_len = strlen(src) < dest_len - 1 ? strlen(src) : dest_len - 1; \
        memcpy(dest, src, copy_len);                                            \
        dest[copy_len] = '\0';                                                  \
    } while(0)

#endif  // MACRO_H
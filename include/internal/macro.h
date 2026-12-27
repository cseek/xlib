/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 19:11:01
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

#ifndef INTERNAL_MACRO_H
#define INTERNAL_MACRO_H

#include <cstdio>
#include <utility>

/// @brief Returns from the current function if the condition is false.
/// @param condition The condition to evaluate.
/// @note Prints an error message to stderr before returning.
#define RETURN_IF_FALSE(condition)                             \
    do {                                                       \
        if(!(condition)) {                                     \
            fprintf(stderr, "Check failed: %s\n", #condition); \
            return;                                            \
        }                                                      \
    } while(0)

/// @brief Returns a specified value if the condition is false.
/// @param condition The condition to evaluate.
/// @param return_value The value to return.
/// @note Prints an error message to stderr before returning.
#define RETURN_VALUE_IF_FALSE(condition, return_value)                       \
    do {                                                                     \
        if(!(condition)) {                                                   \
            fprintf(stderr, "Failed: expected %s to be true\n", #condition); \
            return return_value;                                             \
        }                                                                    \
    } while(0)

/// @brief Evaluates the callback once and evaluates arguments only if it is set.
/// @param callback The callback function to invoke.
/// @param ... The arguments to pass to the callback.
#define INVOKE_IF_NOT_NULL(callback, ...)                                                    \
    do {                                                                                     \
        if(auto &&aurson_sdk_callback_ = (callback)) {                                       \
            std::forward<decltype(aurson_sdk_callback_)>(aurson_sdk_callback_)(__VA_ARGS__); \
        }                                                                                    \
    } while(0)

/// @brief Invokes a callback and returns an error code if the condition is false.
/// @param condition The condition to evaluate.
/// @param err_code The error code to return.
/// @param callback The callback function to invoke.
/// @param ... The arguments to pass to the callback.
#define CALLBACK_RETURN_IF_FALSE(condition, err_code, callback, ...) \
    do {                                                             \
        if(!(condition)) {                                           \
            INVOKE_IF_NOT_NULL(callback, __VA_ARGS__);               \
            return err_code;                                         \
        }                                                            \
    } while(0)

#endif  // INTERNAL_MACRO_H

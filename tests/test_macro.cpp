/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 16:30:02
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 16:40:17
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
#include <functional>
#include "doctest/doctest.h"
#include "internal/macro.h"

TEST_SUITE("TestMacro") {
    TEST_CASE("TestMacro::RETURN_IF_FALSE") {
        bool reached = false;

        auto func = [&reached](int x) {
            RETURN_IF_FALSE(x != 0);
            reached = true;
        };

        SUBCASE("Condition is false") {
            func(0);
            CHECK_FALSE(reached);
        }

        SUBCASE("Condition is true") {
            func(1);
            CHECK(reached);
        }
    }

    TEST_CASE("TestMacro::RETURN_VALUE_IF_FALSE") {
        auto func = [](int x) -> int {
            RETURN_VALUE_IF_FALSE(x != 0, -1);
            return 0;
        };

        SUBCASE("Condition is false") {
            CHECK(func(0) == -1);
        }

        SUBCASE("Condition is true") {
            CHECK(func(1) == 0);
        }
    }

    TEST_CASE("TestMacro::INVOKE_IF_NOT_NULL") {
        int result = 0;

        std::function<void(int, int)> callback;

        SUBCASE("Callback is valid") {
            callback = [&result](int a, int b) {
                result = a + b;
            };

            INVOKE_IF_NOT_NULL(callback, 2, 3);

            CHECK(result == 5);
        }

        SUBCASE("Callback is null") {
            INVOKE_IF_NOT_NULL(callback, 2, 3);

            CHECK(result == 0);
        }

        SUBCASE("Arguments are not evaluated when callback is null") {
            int value = 0;

            INVOKE_IF_NOT_NULL(callback, ++value, 3);

            CHECK(value == 0);
        }
    }

    TEST_CASE("TestMacro::CallbackExpressionEvaluatedOnce") {
        int  lookups      = 0;
        int  result       = 0;
        auto get_callback = [&]() -> std::function<void(int)> {
            ++lookups;
            return [&](int value) {
                result += value;
            };
        };

        INVOKE_IF_NOT_NULL(get_callback(), 2);
        CHECK(lookups == 1);
        CHECK(result == 2);

        auto check = [&](bool ok) {
            CALLBACK_RETURN_IF_FALSE(ok, -1, get_callback(), 3);
            return 0;
        };
        CHECK(check(true) == 0);
        CHECK(lookups == 1);
        CHECK(check(false) == -1);
        CHECK(lookups == 2);
        CHECK(result == 5);
    }

    TEST_CASE("TestMacro::CALLBACK_RETURN_IF_FALSE") {
        int callback_count = 0;
        int callback_value = 0;

        std::function<void(int)> callback =
            [&](int value) {
                ++callback_count;
                callback_value = value;
            };

        auto func = [&](int x) -> int {
            CALLBACK_RETURN_IF_FALSE(
                x != 0,
                -1,
                callback,
                -100);

            return 0;
        };

        SUBCASE("Condition is false and callback is valid") {
            CHECK(func(0) == -1);
            CHECK(callback_count == 1);
            CHECK(callback_value == -100);
        }

        SUBCASE("Condition is true") {
            CHECK(func(1) == 0);
            CHECK(callback_count == 0);
            CHECK(callback_value == 0);
        }

        SUBCASE("Condition is false and callback is null") {
            callback = nullptr;

            CHECK(func(0) == -1);
            CHECK(callback_count == 0);
            CHECK(callback_value == 0);
        }
    }
}

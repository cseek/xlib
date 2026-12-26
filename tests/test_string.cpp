/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 16:30:02
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 17:01:26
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
#include "doctest/doctest.h"
#include "internal/string.h"
#include <string>

#include "doctest/doctest.h"
#include "internal/string.h"

using aurson_sdk::copy_string_truncated;

TEST_SUITE("TestString") {
    TEST_CASE("TestString::CopyStringTruncated") {
        SUBCASE("Source is shorter than destination capacity") {
            char dest[16] = {};
            copy_string_truncated(dest, "Hello");
            CHECK(std::strcmp(dest, "Hello") == 0);
        }

        SUBCASE("Source exactly fits destination capacity") {
            char dest[6] = {};
            copy_string_truncated(dest, "Hello");
            CHECK(std::strcmp(dest, "Hello") == 0);
            CHECK(dest[5] == '\0');
        }

        SUBCASE("Source exceeds destination capacity") {
            char dest[6] = {};
            copy_string_truncated(dest, "Hello World");
            CHECK(std::strcmp(dest, "Hello") == 0);
            CHECK(dest[5] == '\0');
        }

        SUBCASE("Source is empty") {
            char dest[16] = "Hello";
            copy_string_truncated(dest, "");
            CHECK(std::strcmp(dest, "") == 0);
            CHECK(dest[0] == '\0');
        }

        SUBCASE("Source and destination are empty") {
            char dest[16] = {};
            copy_string_truncated(dest, "");
            CHECK(dest[0] == '\0');
        }

        SUBCASE("Destination capacity is one") {
            char dest[1] = {};
            copy_string_truncated(dest, "Hello");
            CHECK(dest[0] == '\0');
        }

        SUBCASE("Overwrite an existing string") {
            char dest[16] = "Hello World";
            copy_string_truncated(dest, "Hi");
            CHECK(std::strcmp(dest, "Hi") == 0);
            CHECK(dest[2] == '\0');
        }

        SUBCASE("Overwrite with a longer string") {
            char dest[16] = "Hi";
            copy_string_truncated(dest, "Hello World");
            CHECK(std::strcmp(dest, "Hello World") == 0);
        }

        SUBCASE("Repeated string copying") {
            char dest[16] = "Initial";
            copy_string_truncated(dest, "Hi");
            CHECK(std::strcmp(dest, "Hi") == 0);
            copy_string_truncated(dest, "Hello");
            CHECK(std::strcmp(dest, "Hello") == 0);
        }

        SUBCASE("Null terminator is preserved") {
            char dest[6] = "12345";
            copy_string_truncated(dest, "ABCDEFGHIJ");
            CHECK(std::strcmp(dest, "ABCDE") == 0);
            CHECK(dest[5] == '\0');
        }
    }
    TEST_CASE("TestString::CopyStringTruncatedEdgeCases") {
        SUBCASE("Uninitialized destination") {
            char dest[16];

            CHECK(copy_string_truncated(dest, "Hello") == 5);
            CHECK(std::strcmp(dest, "Hello") == 0);
        }

        SUBCASE("Null source") {
            char dest[16] = "Hello";

            CHECK(copy_string_truncated(dest, nullptr) == 0);
            CHECK(dest[0] == '\0');
        }

        SUBCASE("Null destination") {
            CHECK(
                copy_string_truncated(nullptr, 16, "Hello") == 0);
        }

        SUBCASE("Zero capacity") {
            char dest[8] = "Hello";

            CHECK(copy_string_truncated(dest, 0, "World") == 0);
            CHECK(std::strcmp(dest, "Hello") == 0);
        }

        SUBCASE("Dynamic destination buffer") {
            char* dest = new char[6];

            const auto length = copy_string_truncated(dest, 6, "Hello World");

            CHECK(length == 5);
            CHECK(std::strcmp(dest, "Hello") == 0);

            delete[] dest;
        }

        SUBCASE("Overlapping memory - forward") {
            char dest[16] = "Hello World";

            CHECK(copy_string_truncated(dest, dest + 6) == 5);
            CHECK(std::strcmp(dest, "World") == 0);
        }

        SUBCASE("Overlapping memory - backward") {
            char dest[16] = "Hello";

            CHECK(
                copy_string_truncated(dest + 1, 15, dest) == 5);

            CHECK(std::strcmp(dest, "HHello") == 0);
        }

        SUBCASE("Copy to itself") {
            char dest[16] = "Hello";

            CHECK(copy_string_truncated(dest, dest) == 5);
            CHECK(std::strcmp(dest, "Hello") == 0);
        }

        SUBCASE("Return value after truncation") {
            char dest[4];

            CHECK(copy_string_truncated(dest, "Hello") == 3);
            CHECK(std::strcmp(dest, "Hel") == 0);
        }

        SUBCASE("Buffer overflow protection") {
            struct {
                char dest[4];
                char guard[4];
            } data = {
                {},
                {'A', 'B', 'C', 'D'}
            };

            CHECK(
                copy_string_truncated(data.dest, "Hello World") == 3);

            CHECK(std::strcmp(data.dest, "Hel") == 0);
            CHECK(std::memcmp(data.guard, "ABCD", 4) == 0);
        }
    }
}

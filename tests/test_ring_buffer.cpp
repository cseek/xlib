/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 16:30:02
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 16:56:18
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
#include "internal/ring_buffer.h"
#include <memory>
#include <stdexcept>
#include <utility>

using aurson_sdk::RingBuffer;

TEST_SUITE("TestRingBuffer") {
    TEST_CASE("TestRingBuffer::Constructor") {
        RingBuffer<int> buffer(8);

        CHECK(buffer.capacity() == 8);
        CHECK(buffer.size() == 0);
        CHECK(buffer.available() == 8);
        CHECK(buffer.empty());
        CHECK_FALSE(buffer.full());

        CHECK_THROWS_AS(RingBuffer<int>(0), std::invalid_argument);
    }

    TEST_CASE("TestRingBuffer::Push") {
        RingBuffer<int> buffer(2);

        CHECK(buffer.push(100));
        CHECK(buffer.push(200));
        CHECK_FALSE(buffer.push(300));

        CHECK(buffer.full());
        CHECK(buffer.size() == 2);
        CHECK(buffer.available() == 0);
    }

    TEST_CASE("TestRingBuffer::Pop") {
        RingBuffer<int> buffer(2);

        int value = -1;

        CHECK_FALSE(buffer.pop(value));
        CHECK(value == -1);

        REQUIRE(buffer.push(100));
        REQUIRE(buffer.push(200));

        REQUIRE(buffer.pop(value));
        CHECK(value == 100);

        REQUIRE(buffer.pop(value));
        CHECK(value == 200);

        CHECK_FALSE(buffer.pop(value));
        CHECK(buffer.empty());
    }

    TEST_CASE("TestRingBuffer::Discard") {
        RingBuffer<int> buffer(2);

        REQUIRE(buffer.push(100));
        REQUIRE(buffer.push(200));

        REQUIRE(buffer.pop());

        REQUIRE(buffer.front() != nullptr);
        CHECK(*buffer.front() == 200);

        CHECK(buffer.pop());
        CHECK_FALSE(buffer.pop());
    }

    TEST_CASE("TestRingBuffer::FrontAndBack") {
        RingBuffer<int> buffer(3);

        CHECK(buffer.front() == nullptr);
        CHECK(buffer.back() == nullptr);

        REQUIRE(buffer.push(100));
        REQUIRE(buffer.push(200));

        REQUIRE(buffer.front() != nullptr);
        REQUIRE(buffer.back() != nullptr);

        CHECK(*buffer.front() == 100);
        CHECK(*buffer.back() == 200);
        CHECK(buffer.size() == 2);
    }

    TEST_CASE("TestRingBuffer::Wraparound") {
        RingBuffer<int> buffer(3);

        REQUIRE(buffer.push(1));
        REQUIRE(buffer.push(2));
        REQUIRE(buffer.push(3));

        int value = 0;

        REQUIRE(buffer.pop(value));
        CHECK(value == 1);

        REQUIRE(buffer.push(4));

        REQUIRE(buffer.front() != nullptr);
        REQUIRE(buffer.back() != nullptr);

        CHECK(*buffer.front() == 2);
        CHECK(*buffer.back() == 4);

        for(int expected = 2; expected <= 4; ++expected) {
            REQUIRE(buffer.pop(value));
            CHECK(value == expected);
        }

        CHECK(buffer.empty());
    }

    TEST_CASE("TestRingBuffer::RepeatedWraparound") {
        RingBuffer<int> buffer(7);

        int value = 0;

        for(int i = 0; i < 10000; ++i) {
            REQUIRE(buffer.push(i));
            REQUIRE(buffer.pop(value));
            CHECK(value == i);
        }

        CHECK(buffer.empty());
    }

    TEST_CASE("TestRingBuffer::SingleCapacity") {
        RingBuffer<int> buffer(1);

        int value = 0;

        REQUIRE(buffer.push(100));
        CHECK(buffer.full());
        CHECK_FALSE(buffer.push(200));

        REQUIRE(buffer.pop(value));
        CHECK(value == 100);
        CHECK(buffer.empty());

        CHECK(buffer.push(300));
    }

    TEST_CASE("TestRingBuffer::Clear") {
        RingBuffer<int> buffer(3);

        REQUIRE(buffer.push(100));
        REQUIRE(buffer.push(200));

        buffer.clear();

        CHECK(buffer.empty());
        CHECK(buffer.size() == 0);
        CHECK(buffer.capacity() == 3);
        CHECK(buffer.available() == 3);

        CHECK(buffer.push(300));
    }

    TEST_CASE("TestRingBuffer::Emplace") {
        struct Message {
            int id;
            int type;

            Message(int id, int type)
                : id(id), type(type) {
            }
        };

        RingBuffer<Message> buffer(2);

        REQUIRE(buffer.emplace(100, 1));
        REQUIRE(buffer.front() != nullptr);

        CHECK(buffer.front()->id == 100);
        CHECK(buffer.front()->type == 1);
    }

    TEST_CASE("TestRingBuffer::MoveOnlyType") {
        RingBuffer<std::unique_ptr<int>> buffer(1);

        std::unique_ptr<int> first(new int(100));
        std::unique_ptr<int> second(new int(200));

        REQUIRE(buffer.push(std::move(first)));
        CHECK(first == nullptr);

        CHECK_FALSE(buffer.push(std::move(second)));
        REQUIRE(second != nullptr);
        CHECK(*second == 200);

        std::unique_ptr<int> result;

        REQUIRE(buffer.pop(result));
        REQUIRE(result != nullptr);
        CHECK(*result == 100);
    }

    TEST_CASE("TestRingBuffer::RetryAfterAssignmentFailure") {
        struct Message {
            int  id;
            bool fail_copy = false;

            explicit Message(int id) : id(id) {
            }

            Message &operator=(Message &&other) {
                other.id = -1;
                throw std::runtime_error("destructive move");
            }

            Message &operator=(const Message &other) {
                if(fail_copy) {
                    throw std::runtime_error("copy failed");
                }
                id = other.id;
                return *this;
            }
        };

        RingBuffer<Message> buffer(2);
        REQUIRE(buffer.emplace(10));
        REQUIRE(buffer.emplace(20));
        Message output(0);
        output.fail_copy = true;
        CHECK_THROWS_AS(buffer.pop(output), std::runtime_error);
        REQUIRE(buffer.size() == 2);
        CHECK(buffer.front()->id == 10);

        output.fail_copy = false;
        REQUIRE(buffer.pop(output));
        CHECK(output.id == 10);
        REQUIRE(buffer.pop(output));
        CHECK(output.id == 20);
        CHECK(buffer.empty());
    }

    TEST_CASE("TestRingBuffer::ObjectLifetime") {
        struct Object {
            int &alive;

            explicit Object(int &count)
                : alive(count) {
                ++alive;
            }

            ~Object() {
                --alive;
            }
        };

        int alive = 0;

        {
            RingBuffer<Object> buffer(3);

            CHECK(alive == 0);

            REQUIRE(buffer.emplace(alive));
            REQUIRE(buffer.emplace(alive));

            CHECK(alive == 2);

            REQUIRE(buffer.pop());
            CHECK(alive == 1);

            buffer.clear();
            CHECK(alive == 0);

            REQUIRE(buffer.emplace(alive));
            CHECK(alive == 1);
        }

        CHECK(alive == 0);
    }
}

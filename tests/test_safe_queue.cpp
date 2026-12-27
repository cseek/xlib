/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 16:30:02
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 16:50:14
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
#include <chrono>
#include <future>
#include <memory>
#include <thread>

#include "doctest/doctest.h"
#include "internal/safe_queue.h"

using aurson_sdk::SafeQueue;

TEST_SUITE("TestSafeQueue") {
    TEST_CASE("TestSafeQueue::Constructor") {
        SafeQueue<int> queue(3);

        CHECK(queue.capacity() == 3);
        CHECK(queue.size() == 0);
        CHECK(queue.empty());
        CHECK_FALSE(queue.full());
        CHECK_FALSE(queue.closed());

        CHECK_THROWS_AS(
            SafeQueue<int>(0),
            std::invalid_argument);
    }

    TEST_CASE("TestSafeQueue::Push") {
        SafeQueue<int> queue(2);

        CHECK(queue.push(100));
        CHECK(queue.push(200));
        CHECK(queue.full());
        CHECK_FALSE(queue.push(300));
        CHECK(queue.size() == 2);
    }

    TEST_CASE("TestSafeQueue::FIFO") {
        SafeQueue<int> queue(3);

        REQUIRE(queue.push(100));
        REQUIRE(queue.push(200));
        REQUIRE(queue.push(300));

        int value = 0;

        REQUIRE(queue.try_pop(value));
        CHECK(value == 100);

        REQUIRE(queue.try_pop(value));
        CHECK(value == 200);

        REQUIRE(queue.try_pop(value));
        CHECK(value == 300);

        CHECK(queue.empty());
    }

    TEST_CASE("TestSafeQueue::RingBuffer") {
        SafeQueue<int> queue(2);

        int value = 0;

        for(int i = 0; i < 10000; ++i) {
            REQUIRE(queue.push(i));
            REQUIRE(queue.try_pop(value));
            CHECK(value == i);
        }

        CHECK(queue.empty());
    }

    TEST_CASE("TestSafeQueue::TryPop") {
        SafeQueue<int> queue(2);

        int value = -1;

        CHECK_FALSE(queue.try_pop(value));
        CHECK(value == -1);

        REQUIRE(queue.push(100));
        REQUIRE(queue.try_pop(value));
        CHECK(value == 100);
    }

    TEST_CASE("TestSafeQueue::BlockingPop") {
        SafeQueue<int> queue(2);

        auto future = std::async(
            std::launch::async,
            [&queue] {
                int value = -1;
                return queue.pop(value) ? value : -1;
            });

        CHECK(
            future.wait_for(std::chrono::milliseconds(20))
            == std::future_status::timeout);

        CHECK(queue.push(100));
        queue.close();

        CHECK(future.get() == 100);
    }

    TEST_CASE("TestSafeQueue::TryPopTimeout") {
        SafeQueue<int> queue(2);

        int value = -1;

        SUBCASE("Queue is empty") {
            CHECK_FALSE(queue.try_pop_timeout(value, 50));
            CHECK(value == -1);
            CHECK(queue.waiting_consumers() == 0);
        }

        SUBCASE("Queue contains data") {
            REQUIRE(queue.push(100));
            REQUIRE(queue.try_pop_timeout(value, 50));
            CHECK(value == 100);
        }

        SUBCASE("Producer provides data") {
            std::thread producer([&queue] {
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(20));

                queue.push(200);
            });

            bool result = queue.try_pop_timeout(value, 1000);

            producer.join();

            CHECK(result);
            CHECK(value == 200);
        }
    }

    TEST_CASE("TestSafeQueue::Clear") {
        SafeQueue<int> queue(2);

        REQUIRE(queue.push(100));
        REQUIRE(queue.push(200));

        queue.clear();

        CHECK(queue.empty());
        CHECK(queue.size() == 0);
        CHECK(queue.push(300));
    }

    TEST_CASE("TestSafeQueue::Close") {
        SafeQueue<int> queue(2);

        REQUIRE(queue.push(100));

        queue.close();

        CHECK(queue.closed());
        CHECK_FALSE(queue.push(200));

        int value = 0;

        REQUIRE(queue.pop(value));
        CHECK(value == 100);

        CHECK_FALSE(queue.pop(value));
        CHECK_FALSE(queue.try_pop(value));
        CHECK_FALSE(queue.try_pop_timeout(value, 100));
    }

    TEST_CASE("TestSafeQueue::CloseWakesConsumer") {
        SafeQueue<int> queue(2);

        auto future = std::async(
            std::launch::async,
            [&queue] {
                int value = 0;
                return queue.pop(value);
            });

        CHECK(
            future.wait_for(std::chrono::milliseconds(20))
            == std::future_status::timeout);

        queue.close();

        CHECK_FALSE(future.get());
    }

    TEST_CASE("TestSafeQueue::DestructionWakesWaitingConsumers") {
        using namespace std::chrono_literals;
        auto queue    = std::make_unique<SafeQueue<int>>(1);
        auto blocking = std::async(std::launch::async, [ptr = queue.get()] {
            int value = 0;
            return ptr->pop(value);
        });
        auto timed    = std::async(std::launch::async, [ptr = queue.get()] {
            int value = 0;
            return ptr->try_pop_timeout(value, 30s);
        });

        // Only release the owner once both one-shot calls have entered the wait.
        const auto deadline = std::chrono::steady_clock::now() + 5s;
        while(queue->waiting_consumers() != 2 && std::chrono::steady_clock::now() < deadline) {
            std::this_thread::yield();
        }
        if(queue->waiting_consumers() != 2) {
            queue->close();
            FAIL("Consumers did not enter the wait in time");
        }

        queue.reset();
        CHECK_FALSE(blocking.get());
        CHECK_FALSE(timed.get());
    }

    TEST_CASE("TestSafeQueue::MoveOnlyType") {
        SafeQueue<std::unique_ptr<int>> queue(1);

        std::unique_ptr<int> first(new int(100));
        std::unique_ptr<int> second(new int(200));

        REQUIRE(queue.push(std::move(first)));
        CHECK(first == nullptr);

        CHECK_FALSE(queue.push(std::move(second)));
        REQUIRE(second != nullptr);
        CHECK(*second == 200);

        std::unique_ptr<int> result;

        REQUIRE(queue.try_pop(result));
        REQUIRE(result != nullptr);
        CHECK(*result == 100);
    }
}

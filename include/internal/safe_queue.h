/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 16:30:36
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 16:55:14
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

#ifndef INTERNAL_SAFE_QUEUE_H
#define INTERNAL_SAFE_QUEUE_H

#include "internal/ring_buffer.h"
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <utility>

namespace aurson_sdk {
/// @brief Fixed-capacity thread-safe MPMC queue.
/// @tparam T The element type.
/// @note For worker loops, call close() and join all workers before destruction.
///       Destruction wakes consumers already waiting in pop or try_pop_timeout.
///       The owner must prevent new calls and finish all other operations first.
template <typename T>
class SafeQueue {
public:
    using value_type = T;
    using size_type  = std::size_t;

    explicit SafeQueue(size_type capacity)
        : _buffer(capacity) {
    }

    ~SafeQueue() {
        close();
        std::unique_lock<std::mutex> lock(_mutex);
        _not_empty.wait(lock, [this] {
            return _waiting_consumers == 0;
        });
    }

    SafeQueue(const SafeQueue &)            = delete;
    SafeQueue &operator=(const SafeQueue &) = delete;
    SafeQueue(SafeQueue &&)                 = delete;
    SafeQueue &operator=(SafeQueue &&)      = delete;

    bool push(const T &value) {
        return emplace(value);
    }

    bool push(T &&value) {
        return emplace(std::move(value));
    }

    template <typename... Args>
    bool emplace(Args &&...args) {
        {
            std::lock_guard<std::mutex> lock(_mutex);

            if(_closed) {
                return false;
            }

            if(!_buffer.emplace(
                   std::forward<Args>(args)...)) {
                return false;
            }
        }

        _not_empty.notify_one();

        return true;
    }

    bool pop(T &value) {
        std::unique_lock<std::mutex> lock(_mutex);

        if(!_closed && _buffer.empty()) {
            WaitGuard guard(*this);
            _not_empty.wait(lock, [this] {
                return _closed || !_buffer.empty();
            });
        }

        return pop_unlocked(value);
    }

    bool try_pop(T &value) {
        std::lock_guard<std::mutex> lock(_mutex);

        return pop_unlocked(value);
    }

    template <typename Rep, typename Period>
    bool try_pop_timeout(
        T                                        &value,
        const std::chrono::duration<Rep, Period> &timeout) {
        std::unique_lock<std::mutex> lock(_mutex);

        if(!_closed && _buffer.empty()) {
            WaitGuard guard(*this);
            if(!_not_empty.wait_for(lock, timeout, [this] {
                   return _closed || !_buffer.empty();
               })) {
                return false;
            }
        }

        return pop_unlocked(value);
    }

    bool try_pop_timeout(
        T                             &value,
        std::chrono::milliseconds::rep timeout_ms) {
        return try_pop_timeout(
            value,
            std::chrono::milliseconds(timeout_ms));
    }

    size_type size() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _buffer.size();
    }

    size_type capacity() const noexcept {
        return _buffer.capacity();
    }

    size_type available() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _buffer.available();
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _buffer.empty();
    }

    bool full() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _buffer.full();
    }

    void clear() {
        std::lock_guard<std::mutex> lock(_mutex);
        _buffer.clear();
    }

    void close() {
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _closed = true;
        }

        _not_empty.notify_all();
    }

    bool closed() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _closed;
    }

    /// @brief Returns a snapshot of the number of consumers waiting for data.
    size_type waiting_consumers() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _waiting_consumers;
    }

private:
    // Both changes to the count occur under the consumer's lock. The destructor
    // cannot reacquire that lock until the consumer finishes accessing the queue.
    class WaitGuard {
    public:
        explicit WaitGuard(SafeQueue &queue) : _queue(queue) {
            ++_queue._waiting_consumers;
        }

        ~WaitGuard() {
            if(--_queue._waiting_consumers == 0 && _queue._closed) {
                _queue._not_empty.notify_all();
            }
        }

        WaitGuard(const WaitGuard &)            = delete;
        WaitGuard &operator=(const WaitGuard &) = delete;

    private:
        SafeQueue &_queue;
    };

    bool pop_unlocked(T &value) {
        try {
            return _buffer.pop(value);
        } catch(...) {
            _not_empty.notify_one();
            throw;
        }
    }

private:
    RingBuffer<T>           _buffer;
    mutable std::mutex      _mutex;
    std::condition_variable _not_empty;
    size_type               _waiting_consumers = 0;
    bool                    _closed            = false;
};

}  // namespace aurson_sdk

#endif  // INTERNAL_SAFE_QUEUE_H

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
        : buffer_(capacity) {
    }

    ~SafeQueue() {
        close();
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_.wait(lock, [this] {
            return waiting_consumers_ == 0;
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
            std::lock_guard<std::mutex> lock(mutex_);

            if(closed_) {
                return false;
            }

            if(!buffer_.emplace(
                   std::forward<Args>(args)...)) {
                return false;
            }
        }

        not_empty_.notify_one();

        return true;
    }

    bool pop(T &value) {
        std::unique_lock<std::mutex> lock(mutex_);

        if(!closed_ && buffer_.empty()) {
            WaitGuard guard(*this);
            not_empty_.wait(lock, [this] {
                return closed_ || !buffer_.empty();
            });
        }

        return pop_unlocked(value);
    }

    bool try_pop(T &value) {
        std::lock_guard<std::mutex> lock(mutex_);

        return pop_unlocked(value);
    }

    template <typename Rep, typename Period>
    bool try_pop_timeout(
        T                                        &value,
        const std::chrono::duration<Rep, Period> &timeout) {
        std::unique_lock<std::mutex> lock(mutex_);

        if(!closed_ && buffer_.empty()) {
            WaitGuard guard(*this);
            if(!not_empty_.wait_for(lock, timeout, [this] {
                   return closed_ || !buffer_.empty();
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
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.size();
    }

    size_type capacity() const noexcept {
        return buffer_.capacity();
    }

    size_type available() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.available();
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.empty();
    }

    bool full() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.full();
    }

    void clear() {
        std::lock_guard<std::mutex> lock(mutex_);
        buffer_.clear();
    }

    void close() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            closed_ = true;
        }

        not_empty_.notify_all();
    }

    bool closed() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return closed_;
    }

    /// @brief Returns a snapshot of the number of consumers waiting for data.
    size_type waiting_consumers() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return waiting_consumers_;
    }

private:
    // Both changes to the count occur under the consumer's lock. The destructor
    // cannot reacquire that lock until the consumer finishes accessing the queue.
    class WaitGuard {
    public:
        explicit WaitGuard(SafeQueue &queue) : queue_(queue) {
            ++queue_.waiting_consumers_;
        }

        ~WaitGuard() {
            if(--queue_.waiting_consumers_ == 0 && queue_.closed_) {
                queue_.not_empty_.notify_all();
            }
        }

        WaitGuard(const WaitGuard &)            = delete;
        WaitGuard &operator=(const WaitGuard &) = delete;

    private:
        SafeQueue &queue_;
    };

    bool pop_unlocked(T &value) {
        try {
            return buffer_.pop(value);
        } catch(...) {
            not_empty_.notify_one();
            throw;
        }
    }

private:
    RingBuffer<T>           buffer_;
    mutable std::mutex      mutex_;
    std::condition_variable not_empty_;
    size_type               waiting_consumers_ = 0;
    bool                    closed_            = false;
};

}  // namespace aurson_sdk

#endif  // INTERNAL_SAFE_QUEUE_H

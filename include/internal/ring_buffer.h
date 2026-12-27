/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 16:30:36
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 16:53:40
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

#ifndef INTERNAL_RING_BUFFER_H
#define INTERNAL_RING_BUFFER_H

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace aurson_sdk {
/// @brief Fixed-capacity circular buffer.
/// @tparam T The element type.
/// @note This class is not thread-safe.
template <typename T>
class RingBuffer {
public:
    using value_type    = T;
    using size_type     = std::size_t;
    using pointer       = T *;
    using const_pointer = const T *;

    /// @brief Constructs a ring buffer with a fixed capacity.
    /// @param capacity Maximum number of elements.
    explicit RingBuffer(size_type capacity)
        : capacity_(validate_capacity(capacity)),
          buffer_(allocator_traits::allocate(
              allocator_,
              capacity_)) {
    }

    /// @brief Destroys all elements and releases storage.
    ~RingBuffer() {
        clear();
        allocator_traits::deallocate(
            allocator_,
            buffer_,
            capacity_);
    }

    RingBuffer(const RingBuffer &)            = delete;
    RingBuffer &operator=(const RingBuffer &) = delete;

    RingBuffer(RingBuffer &&)            = delete;
    RingBuffer &operator=(RingBuffer &&) = delete;

    /// @brief Copies an element into the buffer.
    /// @return False if the buffer is full.
    bool push(const T &value) {
        return emplace(value);
    }

    /// @brief Moves an element into the buffer.
    /// @return False if the buffer is full.
    bool push(T &&value) {
        return emplace(std::move(value));
    }

    /// @brief Constructs an element directly in the buffer.
    /// @return False if the buffer is full.
    template <typename... Args>
    bool emplace(Args &&...args) {
        if(full()) {
            return false;
        }

        allocator_traits::construct(allocator_, buffer_ + tail_, std::forward<Args>(args)...);
        tail_ = next_index(tail_);
        ++size_;

        return true;
    }

    /// @brief Moves the first element if assignment is noexcept, otherwise copies it.
    /// @note If copy assignment throws, the element stays queued. The output may change.
    /// @return False if the buffer is empty.
    bool pop(T &value) {
        if(empty()) {
            return false;
        }
        if constexpr(std::is_nothrow_move_assignable_v<T>) {
            value = std::move(buffer_[head_]);
        } else if constexpr(std::is_copy_assignable_v<T>) {
            value = std::as_const(buffer_[head_]);
        } else {
            static_assert(std::is_copy_assignable_v<T>,
                          "pop(T&) requires noexcept move assignment or copy assignment");
        }
        destroy_front();
        return true;
    }

    /// @brief Removes the first element without retrieving it.
    /// @return False if the buffer is empty.
    bool pop() {
        if(empty()) {
            return false;
        }
        destroy_front();
        return true;
    }

    /// @brief Returns a pointer to the first element.
    /// @return nullptr if the buffer is empty.
    pointer front() noexcept {
        return empty() ? nullptr : buffer_ + head_;
    }

    /// @brief Returns a const pointer to the first element.
    const_pointer front() const noexcept {
        return empty() ? nullptr : buffer_ + head_;
    }

    /// @brief Returns a pointer to the last element.
    /// @return nullptr if the buffer is empty.
    pointer back() noexcept {
        return empty() ? nullptr : buffer_ + previous_index(tail_);
    }

    /// @brief Returns a const pointer to the last element.
    const_pointer back() const noexcept {
        return empty() ? nullptr : buffer_ + previous_index(tail_);
    }

    /// @brief Returns the number of stored elements.
    size_type size() const noexcept {
        return size_;
    }

    /// @brief Returns the maximum number of elements.
    size_type capacity() const noexcept {
        return capacity_;
    }

    /// @brief Returns the remaining available capacity.
    size_type available() const noexcept {
        return capacity_ - size_;
    }

    /// @brief Checks whether the buffer is empty.
    bool empty() const noexcept {
        return size_ == 0;
    }

    /// @brief Checks whether the buffer is full.
    bool full() const noexcept {
        return size_ == capacity_;
    }

    /// @brief Destroys all stored elements.
    void clear() {
        while(!empty()) {
            destroy_front();
        }
        head_ = 0;
        tail_ = 0;
    }

private:
    using allocator_type   = std::allocator<T>;
    using allocator_traits = std::allocator_traits<allocator_type>;

    /// @brief Validates the requested capacity.
    static size_type validate_capacity(size_type capacity) {
        if(capacity == 0) {
            throw std::invalid_argument(
                "RingBuffer capacity must be greater than zero");
        }

        return capacity;
    }

    /// @brief Advances an index with wraparound.
    size_type next_index(size_type index) const noexcept {
        ++index;
        return index == capacity_ ? 0 : index;
    }

    /// @brief Moves an index backward with wraparound.
    size_type previous_index(size_type index) const noexcept {
        return index == 0 ? capacity_ - 1 : index - 1;
    }

    /// @brief Destroys the first element.
    /// @pre The buffer must not be empty.
    void destroy_front() {
        allocator_traits::destroy(allocator_, buffer_ + head_);
        head_ = next_index(head_);
        --size_;
    }

private:
    allocator_type  allocator_;
    const size_type capacity_;
    pointer const   buffer_;
    size_type       head_ = 0;
    size_type       tail_ = 0;
    size_type       size_ = 0;
};

}  // namespace aurson_sdk

#endif  // INTERNAL_RING_BUFFER_H

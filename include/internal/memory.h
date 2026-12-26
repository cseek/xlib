/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 11:27:20
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 11:30:29
 * @Description:
 * Copyright (c) 2026 by Aurson, All Rights Reserved.
 */
#ifndef INTERNAL_MEMORY_H
#define INTERNAL_MEMORY_H

namespace aurson_sdk {
/// @brief Deletes an object and sets its pointer to nullptr
/// @param ptr The pointer to delete.
/// @return void
template <typename T>
void delete_and_null(T *&ptr) {
    if(ptr) {
        delete ptr;
        ptr = nullptr;
    }
}

}  // namespace aurson_sdk
#endif  // INTERNAL_MEMORY_H
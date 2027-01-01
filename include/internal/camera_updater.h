/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-31 10:12:35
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
#ifndef INTERNAL_CAMERA_UPDATER_H
#define INTERNAL_CAMERA_UPDATER_H

#include "internal/iupdater.h"
#include "internal/string.h"
#include <mutex>

namespace aurson_sdk {
class CameraUpdater : public IUpdater {
public:
    using IUpdater::IUpdater;

    ~CameraUpdater() noexcept override {
        deinit();
    }
    auto init() -> AursonUpdaterErrCode override {
        std::lock_guard<std::recursive_mutex> lock(_life_cycle_mutex);
        deinit();
        return AursonUpdaterErrCodeSuccess;
    }
    auto get_mod_info(AursonUpdaterModInfo *module_info) -> AursonUpdaterErrCode override {
        copy_string_truncated(module_info->version, "0.1.0");
        copy_string_truncated(module_info->sn, "CAMERA123456789");
        return AursonUpdaterErrCodeSuccess;
    }
    auto update(const char *package) -> AursonUpdaterErrCode override {
        return AursonUpdaterErrCodeSuccess;
    }
    auto cancel_update() -> AursonUpdaterErrCode override {
        return AursonUpdaterErrCodeSuccess;
    }
    auto deinit() noexcept -> AursonUpdaterErrCode override {
        std::lock_guard<std::recursive_mutex> lock(_life_cycle_mutex);
        return AursonUpdaterErrCodeSuccess;
    }

private:
    std::recursive_mutex _life_cycle_mutex;
};
}  // namespace aurson_sdk

#endif  // INTERNAL_CAMERA_UPDATER_H
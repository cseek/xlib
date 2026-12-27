/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-27 23:01:31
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

namespace aurson_sdk {
class CameraUpdater : public IUpdater {
public:
    using IUpdater::IUpdater;

    ~CameraUpdater() noexcept override {
        deinit();
    }
    auto init() -> AursonUpdaterSdkErrCode override {
        return AursonUpdaterSdkErrCodeSuccess;
    }
    auto get_module_info(AursonUpdaterSdkModuleInfo *module_info) -> AursonUpdaterSdkErrCode override {
        copy_string_truncated(module_info->version, "0.1.0");
        copy_string_truncated(module_info->sn, "CAMERA123456789");
        return AursonUpdaterSdkErrCodeSuccess;
    }
    auto update(const char *package) -> AursonUpdaterSdkErrCode override {
        return AursonUpdaterSdkErrCodeSuccess;
    }
    auto cancel_update() -> AursonUpdaterSdkErrCode override {
        return AursonUpdaterSdkErrCodeSuccess;
    }
    auto deinit() noexcept -> AursonUpdaterSdkErrCode override {
        return AursonUpdaterSdkErrCodeSuccess;
    }
};
}  // namespace aurson_sdk

#endif  // INTERNAL_CAMERA_UPDATER_H
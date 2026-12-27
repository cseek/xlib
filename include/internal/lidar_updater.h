/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-27 09:43:40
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
#ifndef INTERNAL_LIDAR_UPDATER_H
#define INTERNAL_LIDAR_UPDATER_H

#include "internal/iupdater.h"
#include "internal/string.h"

namespace aurson_sdk {
class LidarUpdater : public IUpdater {
public:
    LidarUpdater(
        const std::shared_ptr<Logger>                        &logger,
        decltype(AursonUpdaterSdkCallback::error_callback)    error_callback,
        decltype(AursonUpdaterSdkCallback::progress_callback) progress_callback,
        void                                                 *context = nullptr)
        : IUpdater(logger, error_callback, progress_callback, context) {
    }
    ~LidarUpdater() noexcept override {
        deinit();
    }
    bool init() override {
        return true;
    }
    bool get_module_info(AursonUpdaterSdkModuleInfo *module_info) override {
        copy_string_truncated(module_info->version, "0.2.0");
        copy_string_truncated(module_info->sn, "LIDAR123456789");
        return true;
    }
    bool update(const char *package) override {
        return true;
    }
    void cancel_update() override {
        // Implementation for canceling update
    }
    void deinit() override {
        // Implementation for deinitializing the updater
    }
};
}  // namespace aurson_sdk

#endif  // INTERNAL_LIDAR_UPDATER_H
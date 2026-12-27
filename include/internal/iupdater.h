/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-27 23:00:22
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
#ifndef INTERNAL_IUPDATER_H
#define INTERNAL_IUPDATER_H

#include "aurson_updater_sdk_api.h"
#include "internal/logger.h"
#include <memory>

namespace aurson_sdk {
class IUpdater {
public:
    IUpdater(
        const std::shared_ptr<Logger>                        &logger,
        decltype(AursonUpdaterSdkCallback::progress_callback) progress_callback,
        void                                                 *context = nullptr)
        : _logger(logger),
          _progress_callback(progress_callback),
          _context(context) {
    }
    virtual ~IUpdater() noexcept = default;

    /// @brief Initializes the updater
    /// @param void
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    virtual auto init() -> AursonUpdaterSdkErrCode = 0;

    /// @brief Gets the module information
    /// @param module_info A pointer to the AursonUpdaterSdkModuleInfo structure where the module information will be stored
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    virtual auto get_module_info(AursonUpdaterSdkModuleInfo *module_info) -> AursonUpdaterSdkErrCode = 0;

    /// @brief Updates the module with the specified package
    /// @param package A string representing the path to the update package
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    virtual auto update(const char *package) -> AursonUpdaterSdkErrCode = 0;

    /// @brief Cancels the ongoing update process
    /// @param void
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    virtual auto cancel_update() -> AursonUpdaterSdkErrCode = 0;

    /// @brief Deinitializes the updater
    /// @param void
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    /// @note This function must support repeated calls
    virtual auto deinit() noexcept -> AursonUpdaterSdkErrCode = 0;

protected:
    std::shared_ptr<Logger>                               _logger;
    decltype(AursonUpdaterSdkCallback::progress_callback) _progress_callback;
    void                                                 *_context;
};
}  // namespace aurson_sdk

#endif  // INTERNAL_IUPDATER_H
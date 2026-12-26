/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 18:59:50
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
#ifndef IUPDATER_H
#define IUPDATER_H

#include "aurson_updater_sdk_api.h"

namespace aurson_sdk {
class IUpdater {
public:
    virtual ~IUpdater() = default;

    /// @brief Initializes the updater
    /// @param config A reference to the AursonUpdaterSdkConfig structure containing the configuration for the updater
    /// @return true if initialization is successful, false otherwise
    virtual bool init(const AursonUpdaterSdkConfig &config) = 0;

    /// @brief Gets the module information
    /// @param module_info A pointer to the AursonUpdaterSdkModuleInfo structure where the module information will be stored
    /// @return true if the module information is successfully retrieved, false otherwise
    virtual bool get_module_info(AursonUpdaterSdkModuleInfo *module_info) = 0;

    /// @brief Updates the module with the specified package
    /// @param package A string representing the path to the update package
    /// @return true if the update is successful, false otherwise
    virtual bool update(const char *package) = 0;

    /// @brief Cancels the ongoing update process
    /// @param void
    /// @return void
    virtual void cancel_update() = 0;

    /// @brief Deinitializes the updater
    /// @param void
    /// @return true if deinitialization is successful, false otherwise
    virtual bool deinit() = 0;
};
}  // namespace aurson_sdk

#endif  // IUPDATER_H
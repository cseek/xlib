/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-04-19 23:46:58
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
#ifndef CAMERA_UPDATER_H
#define CAMERA_UPDATER_H

#include "iupdater.h"
#include "macro.h"

namespace Aurson {
class CameraUpdater : public IUpdater {
public:
    CameraUpdater()           = default;
    ~CameraUpdater() override = default;
    bool Init() override {
        return true;
    }
    bool GetModuleInfo(AURSON_UPDATER_SDK_ModuleInfo *module_info) override {
        SAFE_MEMCPY(module_info->version, "0.1.0");
        SAFE_MEMCPY(module_info->sn, "CAMERA123456789");
        return true;
    }
    bool Update(const char *package) override {
        return true;
    }
    bool Deinit() override {
        return true;
    }
};
}  // namespace Aurson

#endif  // CAMERA_UPDATER_H
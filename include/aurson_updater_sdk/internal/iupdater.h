/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-04-19 23:43:55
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

#include "aurson_updater_sdk/aurson_updater_sdk_api.h"
namespace Aurson {
class IUpdater {
public:
    virtual ~IUpdater()                                                    = default;
    virtual bool Init()                                                    = 0;
    virtual bool GetModuleInfo(AURSON_UPDATER_SDK_ModuleInfo *module_info) = 0;
    virtual bool Update(const char *package)                               = 0;
    virtual bool Deinit()                                                  = 0;
};
}  // namespace Aurson

#endif  // IUPDATER_H
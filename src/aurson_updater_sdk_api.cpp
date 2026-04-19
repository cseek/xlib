/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-04-19 23:47:19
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
#include "aurson_updater_sdk/aurson_updater_sdk_api.h"
#include "aurson_updater_sdk/internal/macro.h"
#include "aurson_updater_sdk/internal/iupdater.h"
#include "aurson_updater_sdk/internal/camera_updater.h"
#include "aurson_updater_sdk/internal/lidar_updater.h"
#include "aurson_updater_sdk/internal/gnss_updater.h"
#include <cstring>

static bool Init(AURSON_UPDATER_SDK_Updater *self, AURSON_UPDATER_SDK_Callback *callback) {
    CHECK_TRUE(self, AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL);
    CHECK_TRUE(self->_private, AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL);
    return static_cast<Aurson::IUpdater *>(self->_private)->Init();
}

static bool GetSdkInfo(AURSON_UPDATER_SDK_Updater *self, AURSON_UPDATER_SDK_SdkInfo *sdk_info) {
    CHECK_TRUE(sdk_info, AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL);
#ifdef SDK_VERSION
    SAFE_MEMCPY(sdk_info->version, SDK_VERSION);
#else
    SAFE_MEMCPY(sdk_info->version, "unknown");
#endif
#ifdef BUILD_DATE
    SAFE_MEMCPY(sdk_info->build_date, BUILD_DATE);
#else
    SAFE_MEMCPY(sdk_info->build_date, "unknown");
#endif
#ifdef GIT_HASH
    SAFE_MEMCPY(sdk_info->git_hash, GIT_HASH);
#else
    SAFE_MEMCPY(sdk_info->git_hash, "unknown");
#endif
    return true;
}

static bool GetModuleInfo(AURSON_UPDATER_SDK_Updater *self, AURSON_UPDATER_SDK_ModuleInfo *module_info) {
    CHECK_TRUE(self, AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL);
    CHECK_TRUE(self->_private, AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL);
    return static_cast<Aurson::IUpdater *>(self->_private)->GetModuleInfo(module_info);
}

static bool Update(AURSON_UPDATER_SDK_Updater *self, const char *package) {
    CHECK_TRUE(self, AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL);
    CHECK_TRUE(self->_private, AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL);
    return static_cast<Aurson::IUpdater *>(self->_private)->Update(package);
}

static bool Deinit(AURSON_UPDATER_SDK_Updater *self) {
    CHECK_TRUE(self, AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL);
    CHECK_TRUE(self->_private, AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL);
    return static_cast<Aurson::IUpdater *>(self->_private)->Deinit();
}

AURSON_UPDATER_SDK_EXPORT auto AURSON_UPDATER_SDK_CreateUpdater(AURSON_UPDATER_SDK_ModuleType module_type) -> AURSON_UPDATER_SDK_Updater * {
    AURSON_UPDATER_SDK_Updater *updater = new AURSON_UPDATER_SDK_Updater(
        {
            .Init          = Init,
            .GetSdkInfo    = GetSdkInfo,
            .GetModuleInfo = GetModuleInfo,
            .Update        = Update,
            .Deinit        = Deinit,
            ._private      = nullptr,
        });
    if(!updater) {
        return nullptr;
    }
    if(module_type == AURSON_UPDATER_SDK_MODULE_TYPE_CAMERA) {
        updater->_private = new Aurson::CameraUpdater();
    } else if(module_type == AURSON_UPDATER_SDK_MODULE_TYPE_LIDAR) {
        updater->_private = new Aurson::LidarUpdater();
    } else if(module_type == AURSON_UPDATER_SDK_MODULE_TYPE_GNSS) {
        updater->_private = new Aurson::GnssUpdater();
    } else {
        delete updater;
        return nullptr;
    }

    return updater;
}

AURSON_UPDATER_SDK_EXPORT void AURSON_UPDATER_SDK_DestroyUpdater(AURSON_UPDATER_SDK_Updater **updater) {
    if(!updater || !*updater) {
        return;
    }
    if((*updater)->_private) {
        delete static_cast<Aurson::IUpdater *>((*updater)->_private);
        (*updater)->_private = nullptr;
    }
    delete *updater;
    *updater = nullptr;
}

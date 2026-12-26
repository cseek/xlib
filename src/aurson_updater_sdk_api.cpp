/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 19:32:39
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
#include "aurson_updater_sdk_api.h"
#include "internal/macro.h"
#include "internal/string.h"
#include "internal/memory.h"
#include "internal/iupdater.h"
#include "internal/camera_updater.h"
#include "internal/lidar_updater.h"
#include "internal/gnss_updater.h"

namespace {
bool init(AursonUpdaterSdkUpdater *self, AursonUpdaterSdkConfig *config) {
    RETURN_VALUE_IF_FALSE(self, false);
    RETURN_VALUE_IF_FALSE(config, false);
    RETURN_VALUE_IF_FALSE(self->_private, false);
    return static_cast<aurson_sdk::IUpdater *>(self->_private)->init(*config);
}

bool get_sdk_info(AursonUpdaterSdkUpdater *self, AursonUpdaterSdkSdkInfo *sdk_info) {
    RETURN_VALUE_IF_FALSE(self, false);
    RETURN_VALUE_IF_FALSE(sdk_info, false);
#if defined(SDK_VERSION)
    aurson_sdk::copy_string_truncated(sdk_info->version, SDK_VERSION);
#else
    aurson_sdk::copy_string_truncated(sdk_info->version, "unknown");
#endif
#if defined(BUILD_DATE)
    aurson_sdk::copy_string_truncated(sdk_info->build_date, BUILD_DATE);
#else
    aurson_sdk::copy_string_truncated(sdk_info->build_date, "unknown");
#endif
#if defined(GIT_HASH)
    aurson_sdk::copy_string_truncated(sdk_info->git_hash, GIT_HASH);
#else
    aurson_sdk::copy_string_truncated(sdk_info->git_hash, "unknown");
#endif
    return true;
}

bool get_module_info(AursonUpdaterSdkUpdater *self, AursonUpdaterSdkModuleInfo *module_info) {
    RETURN_VALUE_IF_FALSE(self, false);
    RETURN_VALUE_IF_FALSE(self->_private, false);
    RETURN_VALUE_IF_FALSE(module_info, false);
    return static_cast<aurson_sdk::IUpdater *>(self->_private)->get_module_info(module_info);
}

bool update(AursonUpdaterSdkUpdater *self, const char *package) {
    RETURN_VALUE_IF_FALSE(self, false);
    RETURN_VALUE_IF_FALSE(self->_private, false);
    RETURN_VALUE_IF_FALSE(package, false);
    return static_cast<aurson_sdk::IUpdater *>(self->_private)->update(package);
}

void cancel_update(AursonUpdaterSdkUpdater *self) {
    RETURN_IF_FALSE(self);
    RETURN_IF_FALSE(self->_private);
    static_cast<aurson_sdk::IUpdater *>(self->_private)->cancel_update();
}

static void deinit(AursonUpdaterSdkUpdater *self) {
    RETURN_IF_FALSE(self);
    RETURN_IF_FALSE(self->_private);
    static_cast<aurson_sdk::IUpdater *>(self->_private)->deinit();
}
}  // namespace

AURSON_UPDATER_SDK_API auto aurson_updater_sdk_create_updater(AursonUpdaterSdkModuleType module_type) -> AursonUpdaterSdkUpdater * {
    AursonUpdaterSdkUpdater *updater = new AursonUpdaterSdkUpdater(
        {
            .init            = init,
            .get_sdk_info    = get_sdk_info,
            .get_module_info = get_module_info,
            .update          = update,
            .cancel_update   = cancel_update,
            .deinit          = deinit,
            ._private        = nullptr,
        });
    RETURN_VALUE_IF_FALSE(updater, nullptr);
    if(module_type == AursonUpdaterSdkModuleTypeCamera) {
        updater->_private = new aurson_sdk::CameraUpdater();
    } else if(module_type == AursonUpdaterSdkModuleTypeLidar) {
        updater->_private = new aurson_sdk::LidarUpdater();
    } else if(module_type == AursonUpdaterSdkModuleTypeGnss) {
        updater->_private = new aurson_sdk::GnssUpdater();
    } else {
        delete updater;
        return nullptr;
    }

    return updater;
}

AURSON_UPDATER_SDK_API void aurson_updater_sdk_destroy_updater(AursonUpdaterSdkUpdater **updater) {
    RETURN_IF_FALSE(updater);
    RETURN_IF_FALSE(*updater);
    RETURN_IF_FALSE((*updater)->_private);
    auto pri = static_cast<aurson_sdk::IUpdater *>((*updater)->_private);
    aurson_sdk::delete_and_null(pri);
    aurson_sdk::delete_and_null(*updater);
}

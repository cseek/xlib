/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-27 00:27:42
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
#include "internal/logger.h"
#include "internal/macro.h"
#include "internal/string.h"
#include "internal/memory.h"
#include "internal/iupdater.h"
#include "internal/camera_updater.h"
#include "internal/lidar_updater.h"
#include "internal/gnss_updater.h"
#include <memory>
#include <cstdio>
#include <exception>

namespace {
using namespace aurson_sdk;
bool init(AursonUpdaterSdkUpdater *self) {
    RETURN_VALUE_IF_FALSE(self, false);
    RETURN_VALUE_IF_FALSE(self->_private, false);
    try {
        return static_cast<IUpdater *>(self->_private)->init();
    } catch(const std::exception &e) {
        std::fprintf(stderr, "Exception occurred in %s: %s\n", __func__, e.what());
        return false;
    } catch(...) {
        std::fprintf(stderr, "Unknown exception occurred in %s\n", __func__);
        return false;
    }
}

bool get_sdk_info(AursonUpdaterSdkUpdater *self, AursonUpdaterSdkSdkInfo *sdk_info) {
    RETURN_VALUE_IF_FALSE(self, false);
    RETURN_VALUE_IF_FALSE(sdk_info, false);
#if defined(SDK_VERSION)
    copy_string_truncated(sdk_info->version, SDK_VERSION);
#else
    copy_string_truncated(sdk_info->version, "unknown");
#endif
#if defined(BUILD_DATE)
    copy_string_truncated(sdk_info->build_date, BUILD_DATE);
#else
    copy_string_truncated(sdk_info->build_date, "unknown");
#endif
#if defined(GIT_HASH)
    copy_string_truncated(sdk_info->git_hash, GIT_HASH);
#else
    copy_string_truncated(sdk_info->git_hash, "unknown");
#endif
    return true;
}

bool get_module_info(AursonUpdaterSdkUpdater *self, AursonUpdaterSdkModuleInfo *module_info) {
    RETURN_VALUE_IF_FALSE(self, false);
    RETURN_VALUE_IF_FALSE(self->_private, false);
    RETURN_VALUE_IF_FALSE(module_info, false);
    try {
        return static_cast<IUpdater *>(self->_private)->get_module_info(module_info);
    } catch(const std::exception &e) {
        std::fprintf(stderr, "Exception occurred in %s: %s\n", __func__, e.what());
        return false;
    } catch(...) {
        std::fprintf(stderr, "Unknown exception occurred in %s\n", __func__);
        return false;
    }
}

bool update(AursonUpdaterSdkUpdater *self, const char *package) {
    RETURN_VALUE_IF_FALSE(self, false);
    RETURN_VALUE_IF_FALSE(self->_private, false);
    RETURN_VALUE_IF_FALSE(package, false);
    try {
        return static_cast<IUpdater *>(self->_private)->update(package);
    } catch(const std::exception &e) {
        std::fprintf(stderr, "Exception occurred in %s: %s\n", __func__, e.what());
        return false;
    } catch(...) {
        std::fprintf(stderr, "Unknown exception occurred in %s\n", __func__);
        return false;
    }
}

void cancel_update(AursonUpdaterSdkUpdater *self) {
    RETURN_IF_FALSE(self);
    RETURN_IF_FALSE(self->_private);
    try {
        static_cast<IUpdater *>(self->_private)->cancel_update();
    } catch(const std::exception &e) {
        std::fprintf(stderr, "Exception occurred in %s: %s\n", __func__, e.what());
    } catch(...) {
        std::fprintf(stderr, "Unknown exception occurred in %s\n", __func__);
    }
}

void deinit(AursonUpdaterSdkUpdater *self) {
    RETURN_IF_FALSE(self);
    RETURN_IF_FALSE(self->_private);
    try {
        static_cast<IUpdater *>(self->_private)->deinit();
    } catch(const std::exception &e) {
        std::fprintf(stderr, "Exception occurred in %s: %s\n", __func__, e.what());
    } catch(...) {
        std::fprintf(stderr, "Unknown exception occurred in %s\n", __func__);
    }
}
}  // namespace

AURSON_UPDATER_SDK_API auto aurson_updater_sdk_create_updater(const AursonUpdaterSdkConfig *config) -> AursonUpdaterSdkUpdater * {
    RETURN_VALUE_IF_FALSE(config, nullptr);
    try {
        // clang-format off
        std::unique_ptr<IUpdater> impl;
        auto log_level         = config->log_level;
        auto log_callback      = config->callback.log_callback;
        auto error_callback    = config->callback.error_callback;
        auto progress_callback = config->callback.progress_callback;
        auto context           = config->callback.context;
        // clang-format on
        auto logger = std::make_shared<Logger>(log_level, log_callback, context);
        if(config->module_type == AursonUpdaterSdkModuleTypeCamera) {
            impl.reset(new CameraUpdater(logger, error_callback, progress_callback, context));
        } else if(config->module_type == AursonUpdaterSdkModuleTypeLidar) {
            impl.reset(new LidarUpdater(logger, error_callback, progress_callback, context));
        } else if(config->module_type == AursonUpdaterSdkModuleTypeGnss) {
            impl.reset(new GnssUpdater(logger, error_callback, progress_callback, context));
        }
        RETURN_VALUE_IF_FALSE(impl, nullptr);
        auto updater             = new AursonUpdaterSdkUpdater{};
        updater->init            = init;
        updater->get_sdk_info    = get_sdk_info;
        updater->get_module_info = get_module_info;
        updater->update          = update;
        updater->cancel_update   = cancel_update;
        updater->deinit          = deinit;
        updater->_private        = impl.get();
        impl.release();  // Transfer ownership to updater.
        return updater;
    } catch(const std::exception &e) {
        std::fprintf(stderr, "Exception occurred in %s: %s\n", __func__, e.what());
        return nullptr;
    } catch(...) {
        std::fprintf(stderr, "Unknown exception occurred in %s\n", __func__);
        return nullptr;
    }
}

AURSON_UPDATER_SDK_API void aurson_updater_sdk_destroy_updater(AursonUpdaterSdkUpdater **updater) {
    RETURN_IF_FALSE(updater);
    RETURN_IF_FALSE(*updater);
    deinit(*updater);
    delete static_cast<IUpdater *>((*updater)->_private);
    delete_and_null(*updater);
}

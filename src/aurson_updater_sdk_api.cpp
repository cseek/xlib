/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-27 22:58:03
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
#include <sys/stat.h>
#include <cerrno>
#include <memory>
#include <cstdio>
#include <exception>

namespace {
using namespace aurson_sdk;

template <typename F>
auto invoke_safely(AursonUpdaterSdkUpdater *self, F func) noexcept -> AursonUpdaterSdkErrCode {
    if(!self) {
        return AursonUpdaterSdkErrCodeNullPointer;
    }
    if(!self->_private) {
        return AursonUpdaterSdkErrCodeModuleInvalid;
    }
    try {
        return func(*static_cast<IUpdater *>(self->_private));
    } catch(const std::exception &e) {
        std::fprintf(stderr, "%s\n", e.what());
    } catch(...) {
        std::fprintf(stderr, "Unknown exception\n");
    }
    return AursonUpdaterSdkErrCodeFail;
}

auto init(AursonUpdaterSdkUpdater *self) noexcept -> AursonUpdaterSdkErrCode {
    return invoke_safely(self, [](IUpdater &impl) {
        return impl.init();
    });
}

auto get_sdk_info(AursonUpdaterSdkUpdater *self, AursonUpdaterSdkSdkInfo *sdk_info) noexcept -> AursonUpdaterSdkErrCode {
    if(!sdk_info) {
        return AursonUpdaterSdkErrCodeNullPointer;
    }
    return invoke_safely(self, [sdk_info](IUpdater &) {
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
        return AursonUpdaterSdkErrCodeSuccess;
    });
}

auto get_module_info(AursonUpdaterSdkUpdater *self, AursonUpdaterSdkModuleInfo *module_info) noexcept -> AursonUpdaterSdkErrCode {
    if(!module_info) {
        return AursonUpdaterSdkErrCodeNullPointer;
    }
    return invoke_safely(self, [module_info](IUpdater &impl) {
        return impl.get_module_info(module_info);
    });
}

auto update(AursonUpdaterSdkUpdater *self, const char *package) noexcept -> AursonUpdaterSdkErrCode {
    if(!package) {
        return AursonUpdaterSdkErrCodeNullPointer;
    }
    return invoke_safely(self, [package](IUpdater &impl) -> AursonUpdaterSdkErrCode {
        struct stat info{};
        if(stat(package, &info) != 0) {
            return errno == ENOENT || errno == ENOTDIR ? AursonUpdaterSdkErrCodeFileNotFound : AursonUpdaterSdkErrCodeFail;
        }
        if(!S_ISREG(info.st_mode)) {
            return AursonUpdaterSdkErrCodeFail;
        }
        return impl.update(package);
    });
}

auto cancel_update(AursonUpdaterSdkUpdater *self) noexcept -> AursonUpdaterSdkErrCode {
    return invoke_safely(self, [](IUpdater &impl) {
        return impl.cancel_update();
    });
}

auto deinit(AursonUpdaterSdkUpdater *self) noexcept -> AursonUpdaterSdkErrCode {
    return invoke_safely(self, [](IUpdater &impl) {
        return impl.deinit();
    });
}
}  // namespace

AURSON_UPDATER_SDK_API auto aurson_updater_sdk_create_updater(const AursonUpdaterSdkConfig *config) -> AursonUpdaterSdkUpdater * {
    RETURN_VALUE_IF_FALSE(config, nullptr);
    RETURN_VALUE_IF_FALSE(config->struct_size >= sizeof(AursonUpdaterSdkConfig), nullptr);
    if(config->log_level < AursonUpdaterSdkLogLevelOff
       || config->log_level > AursonUpdaterSdkLogLevelDebug) {
        return nullptr;
    }
    try {
        std::unique_ptr<IUpdater> impl;
        // clang-format off
        const auto &callback = config->callback;
        auto        logger   = std::make_shared<Logger>(config->log_level, callback.log_callback, callback.context);
        // clang-format on
        switch(config->module_type) {
        case AursonUpdaterSdkModuleTypeCamera:
            impl = std::make_unique<CameraUpdater>(logger, callback.progress_callback, callback.context);
            break;
        case AursonUpdaterSdkModuleTypeLidar:
            impl = std::make_unique<LidarUpdater>(logger, callback.progress_callback, callback.context);
            break;
        case AursonUpdaterSdkModuleTypeGnss:
            impl = std::make_unique<GnssUpdater>(logger, callback.progress_callback, callback.context);
            break;
        default:
            return nullptr;
        }
        auto updater             = std::make_unique<AursonUpdaterSdkUpdater>();
        updater->init            = init;
        updater->get_sdk_info    = get_sdk_info;
        updater->get_module_info = get_module_info;
        updater->update          = update;
        updater->cancel_update   = cancel_update;
        updater->deinit          = deinit;
        updater->_private        = impl.release();
        return updater.release();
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
    delete static_cast<IUpdater *>((*updater)->_private);
    delete_and_null(*updater);
}

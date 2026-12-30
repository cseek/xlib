/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-30 09:49:25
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
#include "aurson_updater_sdk.h"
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
auto invoke_safely(AursonUpdater *self, F func) noexcept -> AursonUpdaterErrCode {
    RETURN_VALUE_IF_FALSE(self, AursonUpdaterErrCodeNullPointer);
    RETURN_VALUE_IF_FALSE(self->_private, AursonUpdaterErrCodeModuleInvalid);
    try {
        return func(*static_cast<IUpdater *>(self->_private));
    } catch(const std::exception &e) {
        std::fprintf(stderr, "%s\n", e.what());
    } catch(...) {
        std::fprintf(stderr, "Unknown exception\n");
    }
    return AursonUpdaterErrCodeFail;
}

auto init(AursonUpdater *self) noexcept -> AursonUpdaterErrCode {
    return invoke_safely(self, [](IUpdater &impl) {
        return impl.init();
    });
}

auto get_sdk_info(AursonUpdater *self, AursonUpdaterSdkInfo *sdk_info) noexcept -> AursonUpdaterErrCode {
    RETURN_VALUE_IF_FALSE(sdk_info, AursonUpdaterErrCodeNullPointer);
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
        return AursonUpdaterErrCodeSuccess;
    });
}

auto get_mod_info(AursonUpdater *self, AursonUpdaterModInfo *mod_info) noexcept -> AursonUpdaterErrCode {
    RETURN_VALUE_IF_FALSE(mod_info, AursonUpdaterErrCodeNullPointer);
    return invoke_safely(self, [mod_info](IUpdater &impl) {
        return impl.get_mod_info(mod_info);
    });
}

auto update(AursonUpdater *self, const char *package) noexcept -> AursonUpdaterErrCode {
    RETURN_VALUE_IF_FALSE(package, AursonUpdaterErrCodeNullPointer);
    return invoke_safely(self, [package](IUpdater &impl) -> AursonUpdaterErrCode {
        struct stat info{};
        if(stat(package, &info) != 0) {
            return errno == ENOENT || errno == ENOTDIR ? AursonUpdaterErrCodeFileNotFound : AursonUpdaterErrCodeFail;
        }
        if(!S_ISREG(info.st_mode)) {
            return AursonUpdaterErrCodeFail;
        }
        return impl.update(package);
    });
}

auto cancel_update(AursonUpdater *self) noexcept -> AursonUpdaterErrCode {
    return invoke_safely(self, [](IUpdater &impl) {
        return impl.cancel_update();
    });
}

auto deinit(AursonUpdater *self) noexcept -> AursonUpdaterErrCode {
    return invoke_safely(self, [](IUpdater &impl) {
        return impl.deinit();
    });
}
}  // namespace

AURSON_UPDATER_API auto aurson_updater_create(const AursonUpdaterConfig *config) -> AursonUpdater * {
    RETURN_VALUE_IF_FALSE(config, nullptr);
    RETURN_VALUE_IF_FALSE(config->struct_size >= sizeof(AursonUpdaterConfig), nullptr);
    if(config->log_level < AursonUpdaterLogLevelOff
       || config->log_level > AursonUpdaterLogLevelDebug) {
        return nullptr;
    }
    try {
        std::unique_ptr<IUpdater> impl;
        // clang-format off
        const auto &callback = config->callback;
        auto        logger   = std::make_shared<Logger>(config->log_level, callback.log_callback, callback.context);
        // clang-format on
        switch(config->mod_type) {
        case AursonUpdaterModTypeCamera:
            impl = std::make_unique<CameraUpdater>(logger, callback.progress_callback, callback.context);
            break;
        case AursonUpdaterModTypeLidar:
            impl = std::make_unique<LidarUpdater>(logger, callback.progress_callback, callback.context);
            break;
        case AursonUpdaterModTypeGnss:
            impl = std::make_unique<GnssUpdater>(logger, callback.progress_callback, callback.context);
            break;
        default:
            return nullptr;
        }
        auto updater           = std::make_unique<AursonUpdater>();
        updater->init          = init;
        updater->get_sdk_info  = get_sdk_info;
        updater->get_mod_info  = get_mod_info;
        updater->update        = update;
        updater->cancel_update = cancel_update;
        updater->deinit        = deinit;
        updater->_private      = impl.release();
        return updater.release();
    } catch(const std::exception &e) {
        std::fprintf(stderr, "Exception occurred in %s: %s\n", __func__, e.what());
        return nullptr;
    } catch(...) {
        std::fprintf(stderr, "Unknown exception occurred in %s\n", __func__);
        return nullptr;
    }
}

AURSON_UPDATER_API void aurson_updater_destroy(AursonUpdater **updater) {
    RETURN_IF_FALSE(updater);
    RETURN_IF_FALSE(*updater);
    delete static_cast<IUpdater *>((*updater)->_private);
    delete_and_null(*updater);
}

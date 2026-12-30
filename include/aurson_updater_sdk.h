/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-30 09:51:36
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
#ifndef AURSON_UPDATER_SDK_H
#define AURSON_UPDATER_SDK_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

#define AURSON_UPDATER_API __attribute__((visibility("default")))

typedef int32_t AursonUpdaterErrCode;
enum {
    AursonUpdaterErrCodeSuccess       = 0,      ///< Success
    AursonUpdaterErrCodeFail          = -1001,  ///< General failure
    AursonUpdaterErrCodeNullPointer   = -1002,  ///< Null pointer
    AursonUpdaterErrCodeFileNotFound  = -1003,  ///< File not found
    AursonUpdaterErrCodeModuleInvalid = -1004,  ///< Module invalid
};

typedef int32_t AursonUpdaterModType;
enum {
    AursonUpdaterModTypeCamera = 0,  ///< Camera module
    AursonUpdaterModTypeLidar  = 1,  ///< Lidar module
    AursonUpdaterModTypeGnss   = 2,  ///< GNSS module
};

typedef int32_t AursonUpdaterLogLevel;
enum {
    AursonUpdaterLogLevelOff   = 0,  ///< No logs
    AursonUpdaterLogLevelError = 1,  ///< Error logs only
    AursonUpdaterLogLevelWarn  = 2,  ///< Warning logs
    AursonUpdaterLogLevelInfo  = 3,  ///< Informational logs
    AursonUpdaterLogLevelDebug = 4,  ///< Debug logs
};

typedef struct {
    char version[128];  ///< Version of the module
    char sn[128];       ///< Serial number of the module
} AursonUpdaterModInfo;

typedef struct {
    char version[128];     ///< Version of the SDK
    char git_hash[128];    ///< Git hash of the SDK
    char build_date[128];  ///< Build date of the SDK
} AursonUpdaterSdkInfo;

typedef struct {
    /// @brief User-defined context pointer for callbacks.
    /// @note This pointer can be used to pass user-defined data to the callbacks.
    void *context;
    /// @brief Callback function for progress updates.
    /// @param progress A float value representing the progress (0.0 to 1.0).
    /// @return void
    void (*progress_callback)(void *context, float progress);
    /// @brief Callback function for logging messages.
    /// @param level The log level of the message.
    /// @param message The log message.
    /// @param message_len The length of the log message.
    /// @return void
    void (*log_callback)(void *context, AursonUpdaterLogLevel level, const char *message, uint32_t message_len);
} AursonUpdaterCallback;

typedef struct {
    uint32_t              struct_size;  ///< Set to sizeof(AursonUpdaterConfig) before creation.
    AursonUpdaterModType  mod_type;     ///< Type of the module to be updated
    AursonUpdaterLogLevel log_level;    ///< Log level for the SDK
    AursonUpdaterCallback callback;     ///< Callback structure for the SDK
} AursonUpdaterConfig;

/// Updater structure for the Aurson Updater SDK.
/// Methods return AursonUpdaterErrCodeNullPointer for null arguments and
/// AursonUpdaterErrCodeModuleInvalid for a missing device implementation.
typedef struct AursonUpdater AursonUpdater;
struct AursonUpdater {
    /// @brief Private data pointer
    void *_private;
    /// @brief Initializes the updater instance.
    /// @param self A pointer to the updater instance.
    /// @return AursonUpdaterErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterErrCode (*init)(AursonUpdater *self);
    /// @brief Retrieves SDK information.
    /// @param self A pointer to the updater instance.
    /// @param sdk_info A pointer to the structure where SDK information will be stored.
    /// @return AursonUpdaterErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterErrCode (*get_sdk_info)(AursonUpdater *self, AursonUpdaterSdkInfo *sdk_info);
    /// @brief Retrieves module information.
    /// @param self A pointer to the updater instance.
    /// @param module_info A pointer to the structure where module information will be stored.
    /// @return AursonUpdaterErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterErrCode (*get_mod_info)(AursonUpdater *self, AursonUpdaterModInfo *mod_info);
    /// @brief Updates the module with the specified package.
    /// @param self A pointer to the updater instance.
    /// @param package Path to a regular file. Empty or missing paths return AursonUpdaterErrCodeFileNotFound.
    /// @return AursonUpdaterErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterErrCode (*update)(AursonUpdater *self, const char *package);
    /// @brief Cancels the ongoing update process.
    /// @param self A pointer to the updater instance.
    /// @return AursonUpdaterErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterErrCode (*cancel_update)(AursonUpdater *self);
    /// @brief Deinitializes the updater instance.
    /// @param self A pointer to the updater instance.
    /// @return AursonUpdaterErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterErrCode (*deinit)(AursonUpdater *self);
};

/// @brief Creates an updater instance for the specified module type.
/// @param config A pointer to the configuration structure for the updater.
/// @note The SDK rejects configurations smaller than sizeof(AursonUpdaterConfig) and ignores any extra bytes in larger configurations.
/// @return A pointer to the created updater instance, or NULL on failure.
AURSON_UPDATER_API AursonUpdater *aurson_updater_create(const AursonUpdaterConfig *config);
/// @brief Destroys an updater instance.
/// @param updater A pointer to the updater instance to destroy.
/// @return void
AURSON_UPDATER_API void aurson_updater_destroy(AursonUpdater **updater);

#ifdef __cplusplus
}
#endif  // __cplusplus
#endif  // AURSON_UPDATER_SDK_API_H

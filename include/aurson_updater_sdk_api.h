/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-27 22:54:10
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
#ifndef AURSON_UPDATER_SDK_API_H
#define AURSON_UPDATER_SDK_API_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

#define AURSON_UPDATER_SDK_API __attribute__((visibility("default")))

/// Error codes for the Aurson Updater SDK.
typedef int32_t AursonUpdaterSdkErrCode;
enum {
    AursonUpdaterSdkErrCodeSuccess       = 0,      ///< Success
    AursonUpdaterSdkErrCodeFail          = -1001,  ///< General failure
    AursonUpdaterSdkErrCodeNullPointer   = -1002,  ///< Null pointer
    AursonUpdaterSdkErrCodeFileNotFound  = -1003,  ///< File not found
    AursonUpdaterSdkErrCodeModuleInvalid = -1004,  ///< Module invalid
};

/// Module types for the Aurson Updater SDK.
typedef int32_t AursonUpdaterSdkModuleType;
enum {
    AursonUpdaterSdkModuleTypeCamera = 0,  ///< Camera module
    AursonUpdaterSdkModuleTypeLidar  = 1,  ///< Lidar module
    AursonUpdaterSdkModuleTypeGnss   = 2,  ///< GNSS module
};

/// Log levels for the Aurson Updater SDK.
typedef int32_t AursonUpdaterSdkLogLevel;
enum {
    AursonUpdaterSdkLogLevelOff   = 0,  ///< No logs
    AursonUpdaterSdkLogLevelError = 1,  ///< Error logs only
    AursonUpdaterSdkLogLevelWarn  = 2,  ///< Warning logs
    AursonUpdaterSdkLogLevelInfo  = 3,  ///< Informational logs
    AursonUpdaterSdkLogLevelDebug = 4,  ///< Debug logs
};

/// Module information for the Aurson Updater SDK.
typedef struct {
    char version[128];  ///< Version of the module
    char sn[128];       ///< Serial number of the module
} AursonUpdaterSdkModuleInfo;

/// SDK information for the Aurson Updater SDK.
typedef struct {
    char version[128];     ///< Version of the SDK
    char git_hash[128];    ///< Git hash of the SDK
    char build_date[128];  ///< Build date of the SDK
} AursonUpdaterSdkSdkInfo;

/// Callback structure for the Aurson Updater SDK.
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
    void (*log_callback)(void *context, AursonUpdaterSdkLogLevel level, const char *message, uint32_t message_len);
} AursonUpdaterSdkCallback;

/// SDK configuration for the Aurson Updater SDK.
typedef struct {
    uint32_t                   struct_size;  ///< Set to sizeof(AursonUpdaterSdkConfig) before creation.
    AursonUpdaterSdkModuleType module_type;  ///< Type of the module to be updated
    AursonUpdaterSdkLogLevel   log_level;    ///< Log level for the SDK
    AursonUpdaterSdkCallback   callback;     ///< Callback structure for the SDK
} AursonUpdaterSdkConfig;

/// Updater structure for the Aurson Updater SDK.
/// Methods return AursonUpdaterSdkErrCodeNullPointer for null arguments and
/// AursonUpdaterSdkErrCodeModuleInvalid for a missing device implementation.
typedef struct AursonUpdaterSdkUpdater AursonUpdaterSdkUpdater;
struct AursonUpdaterSdkUpdater {
    /// @brief Private data pointer
    void *_private;
    /// @brief Initializes the updater instance.
    /// @param self A pointer to the updater instance.
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterSdkErrCode (*init)(AursonUpdaterSdkUpdater *self);
    /// @brief Retrieves SDK information.
    /// @param self A pointer to the updater instance.
    /// @param sdk_info A pointer to the structure where SDK information will be stored.
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterSdkErrCode (*get_sdk_info)(AursonUpdaterSdkUpdater *self, AursonUpdaterSdkSdkInfo *sdk_info);
    /// @brief Retrieves module information.
    /// @param self A pointer to the updater instance.
    /// @param module_info A pointer to the structure where module information will be stored.
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterSdkErrCode (*get_module_info)(AursonUpdaterSdkUpdater *self, AursonUpdaterSdkModuleInfo *module_info);
    /// @brief Updates the module with the specified package.
    /// @param self A pointer to the updater instance.
    /// @param package Path to a regular file. Empty or missing paths return AursonUpdaterSdkErrCodeFileNotFound.
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterSdkErrCode (*update)(AursonUpdaterSdkUpdater *self, const char *package);
    /// @brief Cancels the ongoing update process.
    /// @param self A pointer to the updater instance.
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterSdkErrCode (*cancel_update)(AursonUpdaterSdkUpdater *self);
    /// @brief Deinitializes the updater instance.
    /// @param self A pointer to the updater instance.
    /// @return AursonUpdaterSdkErrCodeSuccess on success, otherwise a negative error code.
    AursonUpdaterSdkErrCode (*deinit)(AursonUpdaterSdkUpdater *self);
};

/// @brief Creates an updater instance for the specified module type.
/// @param config A pointer to the configuration structure for the updater.
/// @note The SDK rejects configurations smaller than sizeof(AursonUpdaterSdkConfig)
///       and ignores any extra bytes in larger configurations.
/// @return A pointer to the created updater instance, or NULL on failure.
AURSON_UPDATER_SDK_API AursonUpdaterSdkUpdater *aurson_updater_sdk_create_updater(const AursonUpdaterSdkConfig *config);
/// @brief Destroys an updater instance.
/// @param updater A pointer to the updater instance to destroy.
/// @return void
AURSON_UPDATER_SDK_API void aurson_updater_sdk_destroy_updater(AursonUpdaterSdkUpdater **updater);

#ifdef __cplusplus
}
#endif  // __cplusplus
#endif  // AURSON_UPDATER_SDK_API_H

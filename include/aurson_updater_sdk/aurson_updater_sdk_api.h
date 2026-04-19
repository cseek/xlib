/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-04-19 01:12:06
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

#define AURSON_UPDATER_SDK_PACKED __attribute__((packed))
#define AURSON_UPDATER_SDK_EXPORT __attribute__((visibility("default")))

typedef void                              AURSON_UPDATER_SDK_Private;
typedef struct AURSON_UPDATER_SDK_Updater AURSON_UPDATER_SDK_Updater;

typedef enum {
    AURSON_UPDATER_SDK_ERRCODE_OK             = 0,   // Success
    AURSON_UPDATER_SDK_ERRCODE_FAIL           = -1,  // General failure
    AURSON_UPDATER_SDK_ERRCODE_POINTER_NULL   = -2,  // Null pointer
    AURSON_UPDATER_SDK_ERRCODE_FILE_NOT_FOUND = -3,  // File not found
    AURSON_UPDATER_SDK_ERRCODE_MODULE_INVALID = -4,  // Module invalid
} AURSON_UPDATER_SDK_ErrCode;

typedef enum {
    AURSON_UPDATER_SDK_MODULE_TYPE_CAMERA = 0,  // Camera module
    AURSON_UPDATER_SDK_MODULE_TYPE_LIDAR  = 1,  // Lidar module
    AURSON_UPDATER_SDK_MODULE_TYPE_GNSS   = 2,  // GNSS module
} AURSON_UPDATER_SDK_ModuleType;

typedef enum {
    AURSON_UPDATER_SDK_LOG_LEVEL_OFF   = 0,  // No logs
    AURSON_UPDATER_SDK_LOG_LEVEL_ERROR = 1,  // Error logs only
    AURSON_UPDATER_SDK_LOG_LEVEL_WARN  = 2,  // Warning logs
    AURSON_UPDATER_SDK_LOG_LEVEL_INFO  = 3,  // Informational logs
    AURSON_UPDATER_SDK_LOG_LEVEL_DEBUG = 4,  // Debug logs
} AURSON_UPDATER_SDK_LOG_LEVEL;

typedef struct AURSON_UPDATER_SDK_PACKED {
    char version[128];
    char sn[128];
} AURSON_UPDATER_SDK_ModuleInfo;

typedef struct AURSON_UPDATER_SDK_PACKED {
    char version[128];
    char git_hash[128];
    char build_date[128];
} AURSON_UPDATER_SDK_SdkInfo;

typedef struct AURSON_UPDATER_SDK_PACKED {
    void (*ProgressCallback)(float progress);
    void (*LogCallback)(AURSON_UPDATER_SDK_LOG_LEVEL level, const char *message);
    void (*CodeCallback)(AURSON_UPDATER_SDK_ErrCode code, const char *message);
} AURSON_UPDATER_SDK_Callback;

struct AURSON_UPDATER_SDK_Updater {
    bool (*Init)(AURSON_UPDATER_SDK_Updater *self, AURSON_UPDATER_SDK_Callback *callback);
    bool (*GetSdkInfo)(AURSON_UPDATER_SDK_Updater *self, AURSON_UPDATER_SDK_SdkInfo *sdk_info);
    bool (*GetModuleInfo)(AURSON_UPDATER_SDK_Updater *self, AURSON_UPDATER_SDK_ModuleInfo *module_info);
    bool (*Update)(AURSON_UPDATER_SDK_Updater *self, const char *package);
    bool (*Deinit)(AURSON_UPDATER_SDK_Updater *self);
    AURSON_UPDATER_SDK_Private *_private;
};

AURSON_UPDATER_SDK_EXPORT AURSON_UPDATER_SDK_Updater *AURSON_UPDATER_SDK_CreateUpdater(AURSON_UPDATER_SDK_ModuleType module_type);
AURSON_UPDATER_SDK_EXPORT void                        AURSON_UPDATER_SDK_DestroyUpdater(AURSON_UPDATER_SDK_Updater **updater);

#ifdef __cplusplus
}
#endif  // __cplusplus
#endif  // AURSON_UPDATER_SDK_API_H
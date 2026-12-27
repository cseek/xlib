/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-27 23:08:19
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
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static const char *error_code_to_string(AursonUpdaterSdkErrCode code) {
    switch(code) {
    case AursonUpdaterSdkErrCodeSuccess:
        return "AursonUpdaterSdkErrCodeSuccess";
    case AursonUpdaterSdkErrCodeFail:
        return "AursonUpdaterSdkErrCodeFail";
    case AursonUpdaterSdkErrCodeNullPointer:
        return "AursonUpdaterSdkErrCodeNullPointer";
    case AursonUpdaterSdkErrCodeFileNotFound:
        return "AursonUpdaterSdkErrCodeFileNotFound";
    case AursonUpdaterSdkErrCodeModuleInvalid:
        return "AursonUpdaterSdkErrCodeModuleInvalid";
    default:
        return "Unknown";
    }
}

static void progress_callback(void *context, float progress) {
    (void)context;
    printf("[PROGRESS]: %.2f%%\n", progress * 100);
}

static void log_callback(void *context, AursonUpdaterSdkLogLevel level, const char *message, uint32_t message_len) {
    (void)context;
    const int precision = message_len > INT_MAX ? INT_MAX : (int)message_len;
    printf("[LEVEL][%d]: %.*s\n", (int)level, precision, message);
}

int main() {
    const char                *firmware_path = "/tmp/package/example.zip";
    AursonUpdaterSdkErrCode    result        = AursonUpdaterSdkErrCodeSuccess;
    AursonUpdaterSdkUpdater   *updater       = NULL;
    AursonUpdaterSdkSdkInfo    sdk_info      = {0};
    AursonUpdaterSdkModuleInfo module_info   = {0};
    AursonUpdaterSdkConfig     config        = {0};
    config.struct_size                       = sizeof(config);
    config.module_type                       = AursonUpdaterSdkModuleTypeGnss;
    config.log_level                         = AursonUpdaterSdkLogLevelDebug;
    config.callback.progress_callback        = progress_callback;
    config.callback.log_callback             = log_callback;
    config.callback.context                  = NULL;  /// If you want to pass user-defined data to the callbacks, you can set this pointer to your data

    /// Create an updater instance for the Camera module
    updater = aurson_updater_sdk_create_updater(&config);
    if(!updater) {
        fprintf(stderr, "Failed to create updater\n");
        return EXIT_FAILURE;
    }
    /// Initialize the updater
    result = updater->init(updater);
    if(result != AursonUpdaterSdkErrCodeSuccess) {
        fprintf(stderr, "Failed to initialize updater: %s\n", error_code_to_string(result));
        goto exit;
    }
    /// Retrieve SDK information
    result = updater->get_sdk_info(updater, &sdk_info);
    if(result != AursonUpdaterSdkErrCodeSuccess) {
        fprintf(stderr, "Failed to get SDK info: %s\n", error_code_to_string(result));
        goto exit;
    }
    /// Retrieve module information
    result = updater->get_module_info(updater, &module_info);
    if(result != AursonUpdaterSdkErrCodeSuccess) {
        fprintf(stderr, "Failed to get module info: %s\n", error_code_to_string(result));
        goto exit;
    }
    /// Print SDK and module information
    printf("SDK Version   : %s\n", sdk_info.version);
    printf("SDK Build Date: %s\n", sdk_info.build_date);
    printf("SDK Git Hash  : %s\n", sdk_info.git_hash);
    printf("Module Version: %s\n", module_info.version);
    printf("Module SN     : %s\n", module_info.sn);
    /// Update the module with a specified package
    result = updater->update(updater, firmware_path);
    if(result != AursonUpdaterSdkErrCodeSuccess) {
        fprintf(stderr, "Failed to update module: %s\n", error_code_to_string(result));
        goto exit;
    }
    printf("Module updated successfully\n");
exit:
    /// Deinitialize and destroy the updater instance
    result |= updater->deinit(updater);
    aurson_updater_sdk_destroy_updater(&updater);

    return (result == AursonUpdaterSdkErrCodeSuccess) ? EXIT_SUCCESS : EXIT_FAILURE;
}

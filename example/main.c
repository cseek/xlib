/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-27 21:06:51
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
#include <stdio.h>

static void progress_callback(void *context, float progress) {
    printf("[PROGRESS]: %.2f%%\n", progress * 100);
}

static void log_callback(void *context, AursonUpdaterSdkLogLevel level, const char *message, uint32_t message_len) {
    printf("[LEVEL][%d]: %.*s\n", level, message_len, message);
}

static void error_callback(void *context, AursonUpdaterSdkErrCode code, const char *message, uint32_t message_len) {
    printf("[ERROR][%d]: %.*s\n", code, message_len, message);
}

int main() {
    const char                *firmware_path = "/tmp/package/example.zip";
    AursonUpdaterSdkUpdater   *updater       = NULL;
    AursonUpdaterSdkSdkInfo    sdk_info      = {0};
    AursonUpdaterSdkModuleInfo module_info   = {0};
    AursonUpdaterSdkConfig     config        = {0};
    config.module_type                       = AursonUpdaterSdkModuleTypeCamera;
    config.log_level                         = AursonUpdaterSdkLogLevelDebug;
    config.callback.progress_callback        = progress_callback;
    config.callback.log_callback             = log_callback;
    config.callback.error_callback           = error_callback;
    config.callback.context                  = NULL;  /// If you want to pass user-defined data to the callbacks, you can set this pointer to your data

    /// Create an updater instance for the Camera module
    updater = aurson_updater_sdk_create_updater(&config);
    if(!updater) {
        fprintf(stderr, "Failed to create updater\n");
        return -1;
    }
    /// Initialize the updater
    if(!updater->init(updater)) {
        fprintf(stderr, "Failed to initialize updater\n");
        goto exit;
    }
    /// Retrieve SDK information
    if(!updater->get_sdk_info(updater, &sdk_info)) {
        fprintf(stderr, "Failed to get SDK info\n");
        goto exit;
    }
    /// Retrieve module information
    if(!updater->get_module_info(updater, &module_info)) {
        fprintf(stderr, "Failed to get module info\n");
        goto exit;
    }
    /// Print SDK and module information
    printf("SDK Version   : %s\n", sdk_info.version);
    printf("SDK Build Date: %s\n", sdk_info.build_date);
    printf("SDK Git Hash  : %s\n", sdk_info.git_hash);
    printf("Module Version: %s\n", module_info.version);
    printf("Module SN     : %s\n", module_info.sn);
    /// Update the module with a specified package
    if(!updater->update(updater, firmware_path)) {
        fprintf(stderr, "Failed to update module\n");
        goto exit;
    }
    printf("Module updated successfully\n");
exit:
    /// Deinitialize and destroy the updater instance
    updater->deinit(updater);
    aurson_updater_sdk_destroy_updater(&updater);

    return 0;
}
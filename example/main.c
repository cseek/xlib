/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2027-01-01 20:59:11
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
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static const char *log_level_to_string(AursonUpdaterLogLevel level) {
    switch(level) {
    case AursonUpdaterLogLevelOff:
        return "AursonUpdaterLogLevelOff";
    case AursonUpdaterLogLevelDebug:
        return "AursonUpdaterLogLevelDebug";
    case AursonUpdaterLogLevelInfo:
        return "AursonUpdaterLogLevelInfo";
    case AursonUpdaterLogLevelWarn:
        return "AursonUpdaterLogLevelWarn";
    case AursonUpdaterLogLevelError:
        return "AursonUpdaterLogLevelError";
    default:
        break;
    }
}

static const char *error_code_to_string(AursonUpdaterErrCode code) {
    switch(code) {
    case AursonUpdaterErrCodeSuccess:
        return "AursonUpdaterErrCodeSuccess";
    case AursonUpdaterErrCodeFail:
        return "AursonUpdaterErrCodeFail";
    case AursonUpdaterErrCodeNullPointer:
        return "AursonUpdaterErrCodeNullPointer";
    case AursonUpdaterErrCodeFileNotFound:
        return "AursonUpdaterErrCodeFileNotFound";
    case AursonUpdaterErrCodeModuleInvalid:
        return "AursonUpdaterErrCodeModuleInvalid";
    default:
        return "Unknown";
    }
}

static int min(int a, int b) {
    return (a < b) ? a : b;
}

static void progress_callback(void *context, float progress) {
    (void)context;
    printf("[PROGRESS]: %.2f%%\n", progress * 100);
}

static void log_callback(void *context, AursonUpdaterLogLevel level, const char *message, uint32_t message_len) {
    (void)context;
    printf("[%s][%d]: %.*s\n", log_level_to_string(level), min(message_len, (uint32_t)INT_MAX), message);
}

int main() {
    const char          *firmware_path = "/tmp/package/example.zip";
    AursonUpdater       *updater       = NULL;
    AursonUpdaterErrCode result        = AursonUpdaterErrCodeSuccess;
    AursonUpdaterSdkInfo sdk_info      = {0};
    AursonUpdaterModInfo module_info   = {0};
    AursonUpdaterConfig  config        = {0};
    config.struct_size                 = sizeof(config);
    config.mod_type                    = AursonUpdaterModTypeGnss;
    config.log_level                   = AursonUpdaterLogLevelDebug;
    config.callback.progress_callback  = progress_callback;
    config.callback.log_callback       = log_callback;
    config.callback.context            = NULL;  /// If you want to pass user-defined data to the callbacks, you can set this pointer to your data

    /// Create an updater instance for the Camera module
    updater = aurson_updater_create(&config);
    if(!updater) {
        fprintf(stderr, "Failed to create updater\n");
        return EXIT_FAILURE;
    }
    /// Initialize the updater
    result = updater->init(updater);
    if(result != AursonUpdaterErrCodeSuccess) {
        fprintf(stderr, "Failed to initialize updater: %s\n", error_code_to_string(result));
        goto exit;
    }
    /// Retrieve SDK information
    result = updater->get_sdk_info(updater, &sdk_info);
    if(result != AursonUpdaterErrCodeSuccess) {
        fprintf(stderr, "Failed to get SDK info: %s\n", error_code_to_string(result));
        goto exit;
    }
    /// Retrieve module information
    result = updater->get_mod_info(updater, &module_info);
    if(result != AursonUpdaterErrCodeSuccess) {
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
    if(result != AursonUpdaterErrCodeSuccess) {
        fprintf(stderr, "Failed to update module: %s\n", error_code_to_string(result));
        goto exit;
    }
    printf("Module updated successfully\n");
exit:
    /// Deinitialize and destroy the updater instance
    result |= updater->deinit(updater);
    aurson_updater_destroy(&updater);

    return (result == AursonUpdaterErrCodeSuccess) ? EXIT_SUCCESS : EXIT_FAILURE;
}

/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 12:54:10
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

static void progress_callback(float progress) {
    printf("[PROGRESS]: %.2f%%\n", progress * 100);
}

static void log_callback(AursonUpdaterSdkLogLevel level, const char *message, uint32_t message_len) {
    printf("[LEVEL][%d]: %.*s\n", level, message_len, message);
}

static void error_callback(AursonUpdaterSdkErrCode code, const char *message, uint32_t message_len) {
    printf("[ERROR][%d]: %.*s\n", code, message_len, message);
}

int main() {
    AursonUpdaterSdkModuleInfo module_info = {0};
    AursonUpdaterSdkSdkInfo    sdk_info    = {0};
    AursonUpdaterSdkUpdater   *updater     = NULL;
    AursonUpdaterSdkCallback   callback    = {
             .progress_callback = progress_callback,
             .log_callback      = log_callback,
             .error_callback    = error_callback,
    };
    updater = aurson_updater_sdk_create_updater(AursonUpdaterSdkModuleTypeCamera);
    updater->init(updater, &callback);
    updater->get_sdk_info(updater, &sdk_info);
    updater->get_module_info(updater, &module_info);
    printf("SDK Version   : %s\n", sdk_info.version);
    printf("SDK Build Date: %s\n", sdk_info.build_date);
    printf("SDK Git Hash  : %s\n", sdk_info.git_hash);
    printf("Module Version: %s\n", module_info.version);
    printf("Module SN     : %s\n", module_info.sn);
    updater->update(updater, "/tmp/package/example.zip");
    updater->deinit(updater);
    aurson_updater_sdk_destroy_updater(&updater);

    return 0;
}
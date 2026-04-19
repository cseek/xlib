/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2025-09-14 17:33:37
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-04-19 23:49:27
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
#include "aurson_updater_sdk/aurson_updater_sdk_api.h"
#include <stdio.h>

static void ProgressCallback(float progress) {
    printf("[PROGRESS]: %.2f%%\n", progress * 100);
}

static void LogCallback(AURSON_UPDATER_SDK_LOG_LEVEL level, const char *message) {
    printf("[LEVEL][%d]: %s\n", level, message);
}

static void CodeCallback(AURSON_UPDATER_SDK_ErrCode code, const char *message) {
    printf("[CODE][%d]: %s\n", code, message);
}

int main() {
    AURSON_UPDATER_SDK_ModuleInfo module_info = {0};
    AURSON_UPDATER_SDK_SdkInfo    sdk_info    = {0};
    AURSON_UPDATER_SDK_Updater   *updater     = NULL;
    AURSON_UPDATER_SDK_Callback   callback    = {
             .ProgressCallback = ProgressCallback,
             .LogCallback      = LogCallback,
             .CodeCallback     = CodeCallback,
    };
    updater = AURSON_UPDATER_SDK_CreateUpdater(AURSON_UPDATER_SDK_MODULE_TYPE_CAMERA);
    updater->Init(updater, &callback);
    updater->GetSdkInfo(updater, &sdk_info);
    updater->GetModuleInfo(updater, &module_info);
    printf("SDK Version   : %s\n", sdk_info.version);
    printf("SDK Build Date: %s\n", sdk_info.build_date);
    printf("SDK Git Hash  : %s\n", sdk_info.git_hash);
    printf("Module Version: %s\n", module_info.version);
    printf("Module SN     : %s\n", module_info.sn);
    updater->Update(updater, "/tmp/package/example.zip");
    updater->Deinit(updater);
    AURSON_UPDATER_SDK_DestroyUpdater(&updater);

    return 0;
}
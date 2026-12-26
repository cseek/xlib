/*
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 11:44:34
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 12:55:01
 * @Description:
 * Copyright (c) 2026 by Aurson, All Rights Reserved.
 */
#ifndef ERROR_CODE_TO_STRING_H
#define ERROR_CODE_TO_STRING_H

#include "aurson_updater_sdk_api.h"

namespace aurson_sdk {
/// @brief Converts an error code to a human-readable string.
/// @param code The error code to convert.
/// @return A string representation of the error code.
inline constexpr const char* error_code_to_string(AursonUpdaterSdkErrCode code) {
    switch(code) {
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
}  // namespace aurson_sdk

#endif  // ERROR_CODE_TO_STRING_H
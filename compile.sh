#!/bin/bash
 # @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 # @Date: 2025-09-14 17:33:37
 # @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 # @LastEditTime: 2026-04-18 11:58:50
 # @Description: 编译脚本
 # Copyright (c) 2025 by 熊昱卿(Aurson), All Rights Reserved.
 # Licensed under the Apache License, Version 2.0 (the "License");
 # you may not use this file except in compliance with the License.
 # You may obtain a copy of the License at
 #
 #     http://www.apache.org/licenses/LICENSE-2.0
 #
 # Unless required by applicable law or agreed to in writing, software
 # distributed under the License is distributed on an "AS IS" BASIS,
 # WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 # See the License for the specific language governing permissions and
 # limitations under the License.
set -e

########## 默认构建配置 ##########

# 默认构建类型
DEFAULT_BUILD_TYPE="Release"
# 默认构建目录
DEFAULT_BUILD_DIR="build"
# 默认并行构建线程数
DEFAULT_BUILD_JOBS=8
# 项目根目录
CMAKE_SOURCE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

##################################

# 支持的 PROJECT 列表
declare -A SUPPORTED_PROJECTS=(
    ["AURSON"]="Aurson项目"
    ["GOOGLE"]="Google项目"
    ["TEST"]="测试项目"
    ["UAV"]="无人机项目"
)

# 支持的 PLATFORM 列表
declare -A SUPPORTED_PLATFORMS=(
    ["RASP4B"]="树莓派4B平台"
    ["X64"]="X86_64平台"
    ["ROCKCHIP"]="Rockchip平台"
    ["NVIDIA"]="NVIDIA平台"
    ["STM32"]="STM32平台"
)

# 显示帮助信息
show_help() {
    echo "用法:"
    echo "  $0 <PROJECT> <PLATFORM>   编译指定项目和平台"
    echo "  $0 -c | --clean           清理所有构建目录"
    echo "  $0 -h | --help            显示此帮助信息"
    echo ""
    echo "参数:"
    echo "  PROJECT   项目名称"
    echo "  PLATFORM  目标平台"
    echo ""
    echo "支持的PROJECT:"

    for project in "${!SUPPORTED_PROJECTS[@]}"; do
        printf "  %-15s %s\n" "$project" "${SUPPORTED_PROJECTS[$project]}"
    done | sort

    echo ""
    echo "支持的PLATFORM:"

    for platform in "${!SUPPORTED_PLATFORMS[@]}"; do
        printf "  %-15s %s\n" "$platform" "${SUPPORTED_PLATFORMS[$platform]}"
    done | sort

    echo ""
    echo "示例:"
    echo "  $0 AURSON RASP4B"
    echo "  $0 GOOGLE X64"
    echo "  $0 --clean"

    exit 0
}

# 清理所有构建目录
clean_build() {
    local build_root="${CMAKE_SOURCE_DIR}/${DEFAULT_BUILD_DIR}"
    if [[ -d "$build_root" ]]; then
        echo "正在删除构建目录: $build_root"
        rm -rf -- "$build_root"
        echo "清理完成!"
    else
        echo "构建目录不存在: $build_root"
        echo "无需清理"
    fi
    exit 0
}

# 检查参数是否在支持的列表中
check_supported() {
    local value="$1"
    local -n supported_list="$2"
    local list_name="$3"

    if [[ -z "$value" ]]; then
        echo "错误: ${list_name}不能为空" >&2
        exit 1
    fi

    if [[ -z "${supported_list[$value]}" ]]; then
        echo "错误: 不支持的${list_name} '$value'" >&2
        echo "可用的${list_name}: ${!supported_list[*]}" >&2
        exit 1
    fi
}

# 获取构建目录路径
get_build_dir() {
    local project="$1"
    local platform="$2"

    echo "${CMAKE_SOURCE_DIR}/${DEFAULT_BUILD_DIR}/${project}_${platform}"
}

# 执行 CMake 配置、构建、安装和打包
execute_build() {
    local project="$1"
    local platform="$2"
    local build_dir="$3"

    local install_dir="${build_dir}/install"
    local toolchain_file="${CMAKE_SOURCE_DIR}/cmake/toolchain/Toolchain${platform}.cmake"

    if [[ ! -f "$toolchain_file" ]]; then
        echo "错误: 工具链文件不存在: $toolchain_file" >&2
        return 1
    fi

    echo "========================================"
    echo "构建项目: $project (${SUPPORTED_PROJECTS[$project]})"
    echo "构建平台: $platform (${SUPPORTED_PLATFORMS[$platform]})"
    echo "构建类型: $DEFAULT_BUILD_TYPE"
    echo "构建目录: $build_dir"
    echo "安装目录: $install_dir"
    echo "并行线程: $DEFAULT_BUILD_JOBS"
    echo "========================================"

    # 1. 配置项目
    echo "[1/4] 正在配置项目..."

    cmake -B "$build_dir" \
        -S "$CMAKE_SOURCE_DIR" \
        -DPROJECT="$project" \
        -DPLATFORM="$platform" \
        -DCMAKE_TOOLCHAIN_FILE="$toolchain_file" \
        -DCMAKE_BUILD_TYPE="$DEFAULT_BUILD_TYPE" \
        -DCMAKE_INSTALL_PREFIX="$install_dir" \
        || return 1

    # 2. 编译项目
    echo "[2/4] 正在编译项目..."

    cmake --build "$build_dir" \
        --config "$DEFAULT_BUILD_TYPE" \
        --parallel "$DEFAULT_BUILD_JOBS" \
        || return 1

    # 3. 清理旧安装目录
    echo "[3/4] 正在清理旧安装目录..."

    if [[ -d "$install_dir" ]]; then
        rm -rf -- "$install_dir" || return 1
    fi

    # 4. 安装并自动打包
    echo "[4/4] 正在安装并打包..."

    cmake --build "$build_dir" \
        --config "$DEFAULT_BUILD_TYPE" \
        --target install \
        || return 1

    echo "构建及打包完成!"
    echo "输出目录: $install_dir"
}

# 处理特殊选项
case "${1:-}" in
    -h|--help)
        show_help
        ;;
    -c|--clean)
        clean_build
        ;;
esac

# 检查参数数量
if [[ $# -ne 2 ]]; then
    echo "错误: 需要2个参数" >&2
    echo ""
    echo "用法: $0 <PROJECT> <PLATFORM>"
    echo "       $0 -c 清理所有构建"
    echo "       $0 -h 查看帮助"
    exit 1
fi

# 获取参数
PROJECT="$1"
PLATFORM="$2"

# 检查 PROJECT 是否支持
check_supported "$PROJECT" SUPPORTED_PROJECTS "项目"

# 检查 PLATFORM 是否支持
check_supported "$PLATFORM" SUPPORTED_PLATFORMS "平台"

# 获取构建目录
BUILD_DIR=$(get_build_dir "$PROJECT" "$PLATFORM")

# 执行构建
execute_build "$PROJECT" "$PLATFORM" "$BUILD_DIR"
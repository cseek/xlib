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

set -euo pipefail

# ============================================================
# Color
# ============================================================

if [[ -t 2 && "${TERM:-dumb}" != "dumb" && -z "${NO_COLOR+x}" ]]; then
    RED=$'\033[31m'
    GREEN=$'\033[32m'
    YELLOW=$'\033[33m'
    BLUE=$'\033[34m'
    RESET=$'\033[0m'
else
    RED=""
    GREEN=""
    YELLOW=""
    BLUE=""
    RESET=""
fi

# ============================================================
# Logging
# ============================================================

log_info() {
    printf '%s[INFO] %s%s\n' "$BLUE" "$*" "$RESET" >&2
}

log_success() {
    printf '%s[ OK ] %s%s\n' "$GREEN" "$*" "$RESET" >&2
}

log_warn() {
    printf '%s[WARN] %s%s\n' "$YELLOW" "$*" "$RESET" >&2
}

log_error() {
    printf '%s[FAIL] %s%s\n' "$RED" "$*" "$RESET" >&2
}

# ============================================================
# Check environment
# ============================================================

if ! command -v git >/dev/null 2>&1; then
    log_error "未找到 Git，请先安装 Git"
    exit 1
fi

if ! REPO_ROOT=$(git rev-parse --show-toplevel 2>/dev/null); then
    log_error "当前目录不属于有效的 Git 工作区"
    exit 1
fi

cd "$REPO_ROOT"

# Resolve the actual Git hooks directory.
HOOK_DIR=$(git rev-parse --git-path hooks)

mkdir -p -- "$HOOK_DIR"

HOOK_DIR=$(cd "$HOOK_DIR" && pwd -P)
HOOK_FILE="$HOOK_DIR/commit-msg"

log_info "Git 仓库：$REPO_ROOT"
log_info "钩子目录：$HOOK_DIR"

# ============================================================
# Create temporary hook
# ============================================================

TEMP_FILE=$(mktemp "$HOOK_DIR/.commit-msg.XXXXXX")

cleanup() {
    rm -f -- "$TEMP_FILE"
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

cat > "$TEMP_FILE" <<'EOF'
#!/bin/bash
#
# Managed by install_hooks.sh
# Conventional Commits validation hook.

set -euo pipefail

# ============================================================
# Color
# ============================================================

if [[ -t 2 && "${TERM:-dumb}" != "dumb" && -z "${NO_COLOR+x}" ]]; then
    RED=$'\033[31m'
    BLUE=$'\033[34m'
    YELLOW=$'\033[33m'
    RESET=$'\033[0m'
else
    RED=""
    BLUE=""
    YELLOW=""
    RESET=""
fi

# ============================================================
# Read commit message
# ============================================================

if [[ $# -ne 1 || ! -r "$1" ]]; then
    printf '%s无法读取提交信息文件%s\n' \
        "$RED" "$RESET" >&2
    exit 1
fi

# Only validate the commit subject.
commit_message=""
IFS= read -r commit_message < "$1" || true

# Remove trailing CR for CRLF compatibility.
commit_message=${commit_message%$'\r'}

# ============================================================
# Commit rules
# ============================================================

# Supported commit types.
types="feat|fix|docs|style|refactor|test|chore|perf|revert|build|ci"

# Supported scope characters:
# letters, digits, underscores, hyphens, dots and slashes.
scope='[a-zA-Z0-9][a-zA-Z0-9_./-]*'

# Format:
# <type>[(<scope>)][!]: <description>
#
# Require an ASCII space after the colon.
# Require a non-whitespace description.
regex="^(${types})(\(${scope}\))?!?:[ ]+[^[:space:]].*$"

# ============================================================
# Validate commit message
# ============================================================

if [[ "$commit_message" =~ $regex ]]; then
    exit 0
fi

# Allow Git-generated merge, revert and autosquash messages.
case "$commit_message" in
    "Merge "*?* | \
    "Revert \""*\" | \
    "fixup! "*?* | \
    "squash! "*?* | \
    "amend! "*?*)
        exit 0
        ;;
esac

# ============================================================
# Error message
# ============================================================

printf '\n' >&2

printf '%s提交信息不符合规范！%s\n' \
    "$RED" "$RESET" >&2

printf '\n' >&2

printf '%s当前提交信息：%s\n' \
    "$YELLOW" "$RESET" >&2

printf '  %s\n\n' "$commit_message" >&2

printf '%s提交格式：%s\n' \
    "$BLUE" "$RESET" >&2

cat >&2 <<'HELP'
  <type>[(<scope>)][!]: <description>

  type         必填，提交类型
  scope        可选，影响范围
  !            可选，表示破坏性变更
  description  必填，提交描述

支持的提交类型：

  feat         新功能
  fix          Bug 修复
  docs         文档变更
  style        代码格式调整
  refactor     代码重构
  test         测试相关
  chore        杂项维护
  perf         性能优化
  revert       回退提交
  build        构建系统或依赖变更
  ci           持续集成配置变更

────────────────────────────────────────

正确示例：

  feat: 新增固件升级功能
  fix(uart): 修复串口丢包问题
  perf(ring-buffer): 优化环形缓冲区性能
  refactor(safe_queue): 重构线程安全队列
  test(logger): 添加日志模块测试
  build(cmake): 更新交叉编译工具链
  ci(github): 添加自动化测试
  feat(api)!: 修改公共接口

温馨提示：

  1. 提交类型必须使用小写字母。
  2. 必须使用英文冒号。
  3. 冒号后必须有空格。
  4. 提交描述不能为空。
  5. 影响范围可以省略。

HELP

exit 1
EOF

# ============================================================
# Validate hook syntax
# ============================================================

if ! bash -n "$TEMP_FILE"; then
    log_error "钩子脚本语法检查失败"
    exit 1
fi

chmod +x "$TEMP_FILE"

# ============================================================
# Check existing hook
# ============================================================

if [[ -L "$HOOK_FILE" ]]; then
    log_error "现有钩子是符号链接，为避免破坏原有配置，停止安装"
    exit 1
fi

if [[ -e "$HOOK_FILE" ]]; then
    if [[ ! -f "$HOOK_FILE" ]]; then
        log_error "目标钩子不是普通文件"
        exit 1
    fi

    if cmp -s "$TEMP_FILE" "$HOOK_FILE"; then
        chmod +x "$HOOK_FILE"
        log_success "钩子已经是最新版本，无需重复安装"
        exit 0
    fi

    BACKUP_FILE=$(mktemp "$HOOK_FILE.bak.XXXXXX")

    cp -p -- "$HOOK_FILE" "$BACKUP_FILE"

    log_warn "检测到已有 commit-msg 钩子"
    log_info "原钩子已备份至：$BACKUP_FILE"
fi

# ============================================================
# Install hook
# ============================================================

mv -f -- "$TEMP_FILE" "$HOOK_FILE"

if [[ ! -f "$HOOK_FILE" || ! -x "$HOOK_FILE" ]]; then
    log_error "钩子安装失败，请检查文件权限"
    exit 1
fi

log_success "Git commit-msg 钩子安装成功"
log_info "安装路径：$HOOK_FILE"

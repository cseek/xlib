<!--
 * @Author: aurson jassimxiong@gmail.com
 * @Date: 2025-09-12 19:19:25
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 17:05:06
 * @Description: 
 * Copyright (c) 2025 by Aurson, All Rights Reserved. 
-->
```text
        ___ __ 
 __ __ / (_) / 
 \ \ // / / _ \
/_\_\/_/_/_.__/
```

***

# Index

[📑 1. Project Introduction](#project-introduction)

[📒 2. Directory Structure](#directory-structure)

[💻 3. Development Environment](#development-environment)

[🔨 4. Compiling the Code](#compiling-the-code)

[💯 5. Unit Testing](#unit-testing)

[🖥️ 6. Development Guide](#development-guide)

***

## Project Introduction
This is a <font color = green>C/C++ SDK demo</font>.

## Directory Structure

```bash
.
├── cmake         # cmake
├── deps          # Dependencies
├── example       # Example
├── include       # Include
├── src           # Source Code
└── tests         # Test case
```

## Development Environment
```bash
sudo apt update
sudo apt install cmake make git
```
+ Build System: Ubuntu 20.04 or higher;
+ Build System: CMake 3.16 or higher;
+ Cross-Compiler: <font color = red>Specified in cmake/toolchain</font>.

## Compiling the Code
```bash
./compile.sh -h
```

## Unit Testing
After running `./compile.sh AURSON X64`, run the doctest commands from the repository root.

```bash
./build/AURSON_X64/tests/aurson_updater_sdk_test --help                   # View all options
./build/AURSON_X64/tests/aurson_updater_sdk_test -ltc                     # List test cases
./build/AURSON_X64/tests/aurson_updater_sdk_test -lts                     # List test suites
./build/AURSON_X64/tests/aurson_updater_sdk_test -ts=TestRingBuffer       # Run one suite
./build/AURSON_X64/tests/aurson_updater_sdk_test -tc=TestRingBuffer::Push # Run one case
./build/AURSON_X64/tests/aurson_updater_sdk_test                          # Run all tests
```

## Development Guide
+ [wiki](todo)
+ After cloning the code locally, please run the following command to install the mandatory commit message guidelines.

```bash
./.install_hook.sh
```

## Completion Status
+ TODO
***
👩‍💻 <font color = red> Issue Reporting: </font> jassimxiong@gmail.com

<p align="lift"> Copyright (c) 2025 by Aurson, All Rights Reserved.<p>

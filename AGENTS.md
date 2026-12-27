# Repository Guidelines

## Project Structure

The Aurson Updater SDK exposes a C API through `include/aurson_updater_sdk_api.h`. Implement exported functions in `src/aurson_updater_sdk_api.cpp`. Keep device updaters and C++ utilities in `include/internal/`, which CMake excludes from the installed headers.

- `example/main.c` demonstrates the updater lifecycle using the shared library.
- `tests/` contains doctest cases linked against the static library.
- `deps/` contains vendored JSON and doctest dependencies.
- `cmake/` contains packaging helpers and toolchains for X64 and RASP4B.

## Build and Run

Run these commands from the repository root. The X64 build uses Linux, Bash, CMake, Make, GCC, and G++ with C++17 support.

- `./compile.sh AURSON X64` builds in Release mode and writes the SDK package to `build/AURSON_X64/install/`.
- `cmake --build build/AURSON_X64 --parallel` rebuilds after edits. Rerun the build script after adding source or test files so CMake discovers them.
- `./build/AURSON_X64/example/aurson_updater_sdk_example` runs the camera example. It attempts an update using `/tmp/package/example.zip`. Check the target and package before running it.
- `./compile.sh --clean` removes the entire `build/` tree for all platforms.

## Coding Style

Follow `.clang-format` with four spaces, no tabs, and attached braces. Format changed files with commands such as `clang-format -i include/internal/safe_queue.h`.

Use PascalCase for C++ types (`SafeQueue`), snake_case for files and functions, and leading underscores for private and protected fields (`_mutex`, `_logger`). Prefix exported C functions with `aurson_updater_sdk_`.

## Testing

Add cases in `tests/test_<component>.cpp`. Follow the existing suite and case names, such as `TestRingBuffer` and `TestRingBuffer::Push`. Cover normal behavior, boundary conditions, and errors. No coverage threshold is configured.

Run a focused suite, then all tests before submitting.

```sh
./build/AURSON_X64/tests/aurson_updater_sdk_test -ts=TestRingBuffer
./build/AURSON_X64/tests/aurson_updater_sdk_test
```

## Commits and Pull Requests

Run `./.install_hook.sh` after cloning to install the commit message hook. Recent commits use `feat:`, `fix:`, and `docs:` prefixes. Use a space after the colon and describe the change, as in `fix(queue): wake waiting consumers on shutdown`.

In pull requests, explain the behavior change, link related issues, list platforms and tests run, and flag any public API or ABI changes.

<!--
 * @Author: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @Date: 2026-12-26 12:51:36
 * @LastEditors: 熊昱卿(Aurson) jassimxiong@gmail.com
 * @LastEditTime: 2026-12-26 15:52:20
 * @Description: 
 * Copyright (c) 2026 by Aurson, All Rights Reserved. 
-->
# Build

```bash
make
```

# Clean

```bash
make clean
```

# Usage

Use `-h` or `--help` to display help without initializing the camera updater.

```bash
./bin/aurson_updater_sdk_example --help
```

Running the example without arguments attempts a camera update using `/tmp/package/example.zip`.
Check the target camera and package first. Unsupported arguments exit with an error.

GCC=/usr/bin/gcc
INCLUDE_DIR=include
SRC_DIR=example
LIB_DIR=lib
LIB_NAME=libaurson_updater_sdk.so
SRC_FILES=$(wildcard $(SRC_DIR)/*.cpp)
INC_FILES=$(wildcard $(INCLUDE_DIR)/*.h)
CFLAGS=-Wall -Wextra -fPIC -I$(INCLUDE_DIR)
LDFLAGS=-shared -L$(LIB_DIR) -laurson_updater_sdk
TARGET=aurson_updater_sdk_example
OUTPUT_DIR=bin

all:
	$(GCC) $(CFLAGS) $(SRC_FILES) -o $(OUTPUT_DIR)/$(TARGET) $(LDFLAGS)

clean:
	rm -f $(OUTPUT_DIR)/$(TARGET)
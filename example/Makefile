CFLAGS ?= -Wall -Wextra

TARGET := bin/aurson_updater_sdk_example
SOURCE := example/main.c
SDK_LIB := lib/libaurson_updater_sdk.so

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCE) include/aurson_updater_sdk_api.h $(SDK_LIB) Makefile
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) -Iinclude $(CFLAGS) $(SOURCE) -o $@ \
		$(LDFLAGS) -Llib -Wl,-rpath,'$$ORIGIN/../lib' -laurson_updater_sdk $(LDLIBS)

clean:
	$(RM) $(TARGET)

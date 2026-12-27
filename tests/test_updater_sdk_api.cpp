#include "aurson_updater_sdk_api.h"
#include "doctest/doctest.h"
#include <cstring>
#include <type_traits>

static_assert(std::is_same_v<AursonUpdaterSdkErrCode, int32_t>);
static_assert(std::is_same_v<AursonUpdaterSdkModuleType, int32_t>);
static_assert(std::is_same_v<AursonUpdaterSdkLogLevel, int32_t>);

TEST_SUITE("TestUpdaterSdkApi") {
    TEST_CASE("TestUpdaterSdkApi::RejectInvalidConfig") {
        CHECK(aurson_updater_sdk_create_updater(nullptr) == nullptr);

        AursonUpdaterSdkConfig config{};
        CHECK(aurson_updater_sdk_create_updater(&config) == nullptr);

        config.struct_size = sizeof(config) - 1;
        CHECK(aurson_updater_sdk_create_updater(&config) == nullptr);

        config.struct_size = sizeof(config);
        config.module_type = 99;
        CHECK(aurson_updater_sdk_create_updater(&config) == nullptr);

        config.module_type = AursonUpdaterSdkModuleTypeCamera;
        config.log_level   = -1;
        CHECK(aurson_updater_sdk_create_updater(&config) == nullptr);
        config.log_level = AursonUpdaterSdkLogLevelDebug + 1;
        CHECK(aurson_updater_sdk_create_updater(&config) == nullptr);
    }

    TEST_CASE("TestUpdaterSdkApi::CreateWithCurrentConfig") {
        int                    context = 42;
        AursonUpdaterSdkConfig config{};
        config.struct_size      = sizeof(config);
        config.module_type      = AursonUpdaterSdkModuleTypeCamera;
        config.callback.context = &context;

        auto *updater = aurson_updater_sdk_create_updater(&config);
        REQUIRE(updater != nullptr);
        aurson_updater_sdk_destroy_updater(&updater);
        CHECK(updater == nullptr);
    }

    TEST_CASE("TestUpdaterSdkApi::AcceptExtendedConfig") {
        struct ExtendedConfig {
            AursonUpdaterSdkConfig base;
            uint32_t               extra;
        };
        ExtendedConfig config{};
        config.base.struct_size = sizeof(config);
        config.base.module_type = AursonUpdaterSdkModuleTypeLidar;

        auto *updater = aurson_updater_sdk_create_updater(&config.base);
        REQUIRE(updater != nullptr);
        aurson_updater_sdk_destroy_updater(&updater);
        CHECK(updater == nullptr);
    }

    TEST_CASE("TestUpdaterSdkApi::ModuleLifecycle") {
        const struct {
            AursonUpdaterSdkModuleType type;
            const char                *serial;
        } modules[] = {
            {AursonUpdaterSdkModuleTypeCamera, "CAMERA123456789"},
            {AursonUpdaterSdkModuleTypeLidar,  "LIDAR123456789" },
            {AursonUpdaterSdkModuleTypeGnss,   "GNSS123456789"  },
        };
        for(const auto &module : modules) {
            CAPTURE(module.type);
            AursonUpdaterSdkConfig config{};
            config.struct_size = sizeof(config);
            config.module_type = module.type;
            auto *updater      = aurson_updater_sdk_create_updater(&config);
            REQUIRE(updater != nullptr);

            AursonUpdaterSdkSdkInfo    sdk_info{};
            AursonUpdaterSdkModuleInfo module_info{};
            CHECK(updater->init(updater) == AursonUpdaterSdkErrCodeSuccess);
            CHECK(updater->get_sdk_info(updater, &sdk_info) == AursonUpdaterSdkErrCodeSuccess);
            CHECK(sdk_info.version[0] != '\0');
            CHECK(updater->get_module_info(updater, &module_info) == AursonUpdaterSdkErrCodeSuccess);
            CHECK(std::strcmp(module_info.sn, module.serial) == 0);
            CHECK(updater->update(updater, "") == AursonUpdaterSdkErrCodeFileNotFound);
            CHECK(updater->update(updater, "/dev/null/missing.zip") == AursonUpdaterSdkErrCodeFileNotFound);
            CHECK(updater->update(updater, ".") == AursonUpdaterSdkErrCodeFail);
            CHECK(updater->cancel_update(updater) == AursonUpdaterSdkErrCodeSuccess);
            CHECK(updater->deinit(updater) == AursonUpdaterSdkErrCodeSuccess);
            CHECK(updater->deinit(updater) == AursonUpdaterSdkErrCodeSuccess);
            aurson_updater_sdk_destroy_updater(&updater);
            CHECK(updater == nullptr);
        }
    }

    TEST_CASE("TestUpdaterSdkApi::InvalidArguments") {
        AursonUpdaterSdkConfig config{};
        config.struct_size = sizeof(config);
        auto *updater      = aurson_updater_sdk_create_updater(&config);
        REQUIRE(updater != nullptr);

        AursonUpdaterSdkSdkInfo    sdk_info{};
        AursonUpdaterSdkModuleInfo module_info{};
        CHECK(updater->init(nullptr) == AursonUpdaterSdkErrCodeNullPointer);
        CHECK(updater->get_sdk_info(nullptr, &sdk_info) == AursonUpdaterSdkErrCodeNullPointer);
        CHECK(updater->get_sdk_info(updater, nullptr) == AursonUpdaterSdkErrCodeNullPointer);
        CHECK(updater->get_module_info(nullptr, &module_info) == AursonUpdaterSdkErrCodeNullPointer);
        CHECK(updater->get_module_info(updater, nullptr) == AursonUpdaterSdkErrCodeNullPointer);
        CHECK(updater->update(nullptr, "") == AursonUpdaterSdkErrCodeNullPointer);
        CHECK(updater->update(updater, nullptr) == AursonUpdaterSdkErrCodeNullPointer);
        CHECK(updater->cancel_update(nullptr) == AursonUpdaterSdkErrCodeNullPointer);
        CHECK(updater->deinit(nullptr) == AursonUpdaterSdkErrCodeNullPointer);

        AursonUpdaterSdkUpdater invalid{};
        CHECK(updater->init(&invalid) == AursonUpdaterSdkErrCodeModuleInvalid);
        CHECK(updater->update(&invalid, "") == AursonUpdaterSdkErrCodeModuleInvalid);
        aurson_updater_sdk_destroy_updater(&updater);
    }
}

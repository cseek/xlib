#include "aurson_updater_sdk.h"
#include "doctest/doctest.h"
#include <cstring>
#include <type_traits>

static_assert(std::is_same_v<AursonUpdaterErrCode, int32_t>);
static_assert(std::is_same_v<AursonUpdaterModType, int32_t>);
static_assert(std::is_same_v<AursonUpdaterLogLevel, int32_t>);

TEST_SUITE("TestUpdaterSdkApi") {
    TEST_CASE("TestUpdaterSdkApi::RejectInvalidConfig") {
        CHECK(aurson_updater_create(nullptr) == nullptr);

        AursonUpdaterConfig config{};
        CHECK(aurson_updater_create(&config) == nullptr);

        config.struct_size = sizeof(config) - 1;
        CHECK(aurson_updater_create(&config) == nullptr);

        config.struct_size = sizeof(config);
        config.mod_type    = 99;
        CHECK(aurson_updater_create(&config) == nullptr);

        config.mod_type  = AursonUpdaterModTypeCamera;
        config.log_level = -1;
        CHECK(aurson_updater_create(&config) == nullptr);
        config.log_level = AursonUpdaterLogLevelDebug + 1;
        CHECK(aurson_updater_create(&config) == nullptr);
    }

    TEST_CASE("TestUpdaterSdkApi::CreateWithCurrentConfig") {
        int                 context = 42;
        AursonUpdaterConfig config{};
        config.struct_size      = sizeof(config);
        config.mod_type         = AursonUpdaterModTypeCamera;
        config.callback.context = &context;
        auto *updater           = aurson_updater_create(&config);
        REQUIRE(updater != nullptr);
        aurson_updater_destroy(&updater);
        CHECK(updater == nullptr);
    }

    TEST_CASE("TestUpdaterSdkApi::AcceptExtendedConfig") {
        struct ExtendedConfig {
            AursonUpdaterConfig base;
            uint32_t            extra;
        };
        ExtendedConfig config{};
        config.base.struct_size = sizeof(config);
        config.base.mod_type    = AursonUpdaterModTypeLidar;

        auto *updater = aurson_updater_create(&config.base);
        REQUIRE(updater != nullptr);
        aurson_updater_destroy(&updater);
        CHECK(updater == nullptr);
    }

    TEST_CASE("TestUpdaterSdkApi::ModuleLifecycle") {
        const struct {
            AursonUpdaterModType type;
            const char          *serial;
        } modules[] = {
            {AursonUpdaterModTypeCamera, "CAMERA123456789"},
            {AursonUpdaterModTypeLidar,  "LIDAR123456789" },
            {AursonUpdaterModTypeGnss,   "GNSS123456789"  },
        };
        for(const auto &module : modules) {
            CAPTURE(module.type);
            AursonUpdaterConfig config{};
            config.struct_size = sizeof(config);
            config.mod_type    = module.type;
            auto *updater      = aurson_updater_create(&config);
            REQUIRE(updater != nullptr);

            AursonUpdaterSdkInfo sdk_info{};
            AursonUpdaterModInfo module_info{};
            CHECK(updater->init(updater) == AursonUpdaterErrCodeSuccess);
            CHECK(updater->get_sdk_info(updater, &sdk_info) == AursonUpdaterErrCodeSuccess);
            CHECK(sdk_info.version[0] != '\0');
            CHECK(updater->get_mod_info(updater, &module_info) == AursonUpdaterErrCodeSuccess);
            CHECK(std::strcmp(module_info.sn, module.serial) == 0);
            CHECK(updater->update(updater, "") == AursonUpdaterErrCodeFileNotFound);
            CHECK(updater->update(updater, "/dev/null/missing.zip") == AursonUpdaterErrCodeFileNotFound);
            CHECK(updater->update(updater, ".") == AursonUpdaterErrCodeFail);
            CHECK(updater->cancel_update(updater) == AursonUpdaterErrCodeSuccess);
            CHECK(updater->deinit(updater) == AursonUpdaterErrCodeSuccess);
            CHECK(updater->deinit(updater) == AursonUpdaterErrCodeSuccess);
            aurson_updater_destroy(&updater);
            CHECK(updater == nullptr);
        }
    }

    TEST_CASE("TestUpdaterSdkApi::InvalidArguments") {
        AursonUpdaterConfig config{};
        config.struct_size = sizeof(config);
        auto *updater      = aurson_updater_create(&config);
        REQUIRE(updater != nullptr);

        AursonUpdaterSdkInfo sdk_info{};
        AursonUpdaterModInfo module_info{};
        CHECK(updater->init(nullptr) == AursonUpdaterErrCodeNullPointer);
        CHECK(updater->get_sdk_info(nullptr, &sdk_info) == AursonUpdaterErrCodeNullPointer);
        CHECK(updater->get_sdk_info(updater, nullptr) == AursonUpdaterErrCodeNullPointer);
        CHECK(updater->get_mod_info(nullptr, &module_info) == AursonUpdaterErrCodeNullPointer);
        CHECK(updater->get_mod_info(updater, nullptr) == AursonUpdaterErrCodeNullPointer);
        CHECK(updater->update(nullptr, "") == AursonUpdaterErrCodeNullPointer);
        CHECK(updater->update(updater, nullptr) == AursonUpdaterErrCodeNullPointer);
        CHECK(updater->cancel_update(nullptr) == AursonUpdaterErrCodeNullPointer);
        CHECK(updater->deinit(nullptr) == AursonUpdaterErrCodeNullPointer);

        AursonUpdater invalid{};
        CHECK(updater->init(&invalid) == AursonUpdaterErrCodeModuleInvalid);
        CHECK(updater->update(&invalid, "") == AursonUpdaterErrCodeModuleInvalid);
        aurson_updater_destroy(&updater);
    }
}

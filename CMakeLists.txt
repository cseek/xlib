cmake_minimum_required(VERSION 3.10)

########## Project Configuration ##########
set(SDK_VERSION "0.1.0")

project(
    aurson_updater_sdk
    VERSION ${SDK_VERSION}
    LANGUAGES C CXX
)

set(TOP "${CMAKE_CURRENT_SOURCE_DIR}")
string(TIMESTAMP BUILD_DATE "%Y%m%d")
string(TIMESTAMP BUILD_TIME "%Y%m%d%H%M%S")
set(PKG_NAME "SDK.${PROJECT}.${PLATFORM}-${SDK_VERSION}-${BUILD_TIME}")

########## Dependencies ##########
add_subdirectory(deps/fmt)
add_subdirectory(deps/json)
add_subdirectory(deps/doctest)

########## Modules ##########
add_subdirectory(tests)
add_subdirectory(example)
add_subdirectory(src)

########## Scripts ##########
include(cmake/GitHash.cmake)
include(cmake/Pack.cmake)
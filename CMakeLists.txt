cmake_minimum_required(VERSION 3.10)
string(TIMESTAMP BUILD_DATE "%Y%m%d")
string(TIMESTAMP BUILD_TIME "%Y%m%d%H%M%S")
set(TOP ${CMAKE_CURRENT_SOURCE_DIR})
########## Project Configuration ##########
set(SDK_VERSION "0.1.0")
set(PKG_NAME "${PROJECT}.${PLATFORM}-${SDK_VERSION}-${BUILD_TIME}")
###########################################

project(
    "aurson_updater_sdk"
    LANGUAGES C CXX
    VERSION "${SDK_VERSION}"
)

include(${TOP}/cmake/GitHash.cmake)
include(${TOP}/cmake/Pack.cmake)

########## Dependencies ##########
add_subdirectory(deps/json)
add_subdirectory(deps/spdlog)
add_subdirectory(deps/doctest)

########## Project Modules ##########
add_subdirectory(tests)
add_subdirectory(example)
add_subdirectory(src)

########## Installation ##########
install(
    TARGETS ${PROJECT_NAME}_example
    RUNTIME DESTINATION ${PKG_NAME}/bin
)
install(
    TARGETS ${PROJECT_NAME}_test
    RUNTIME DESTINATION ${PKG_NAME}/bin
)
install(
    TARGETS ${PROJECT_NAME}_shared
    LIBRARY DESTINATION ${PKG_NAME}/lib
)
install(
    DIRECTORY ${TOP}/include
    DESTINATION ${PKG_NAME}
    FILES_MATCHING
    PATTERN "*.h"
    PATTERN "internal" EXCLUDE
)
install(
    DIRECTORY ${TOP}/example
    DESTINATION ${PKG_NAME}
    FILES_MATCHING
    PATTERN "*.c"
    PATTERN "*.cpp"
)
install(
    FILES
    ${TOP}/example/README.md
    ${TOP}/example/Makefile
    DESTINATION ${PKG_NAME}
)

########## Packaging ##########
pack_install_package("${PKG_NAME}")
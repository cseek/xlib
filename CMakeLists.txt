cmake_minimum_required(VERSION 3.10)
string(TIMESTAMP BUILD_DATE "%Y%m%d")
set(TOP ${CMAKE_CURRENT_SOURCE_DIR})
########## Project Configuration ##########
set(SDK_VERSION "0.1.0")
set(PKG_NAME "${PROJECT}.${PLATFORM}-${SDK_VERSION}-${BUILD_DATE}-${CMAKE_BUILD_TYPE}")
###########################################
project("aurson_updater_sdk" LANGUAGES C CXX VERSION "${SDK_VERSION}")
option(ENABLE_CPPCHECK "Enable static analysis with Cppcheck." OFF)
include(${TOP}/cmake/StaticAnalyzer.cmake)
include(${TOP}/cmake/GitHash.cmake)
include(${TOP}/cmake/Pack.cmake)
add_subdirectory(deps/json)
add_subdirectory(deps/spdlog)
add_subdirectory(deps/doctest)
add_subdirectory(tests/unittest)
add_subdirectory(tests/regression)
add_subdirectory(example)
add_subdirectory(src)

install(
    TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${PKG_NAME}/bin
)
install(
    TARGETS ${PROJECT_NAME}_shared
    LIBRARY DESTINATION ${PKG_NAME}/lib
)
install(
    DIRECTORY ${TOP}/include/${PROJECT_NAME}
    DESTINATION ${PKG_NAME}/include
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
    TARGETS ${PROJECT_NAME}_unittest
    RUNTIME DESTINATION ${PKG_NAME}/test
)
install(
    TARGETS ${PROJECT_NAME}_regression
    RUNTIME DESTINATION ${PKG_NAME}/test
)


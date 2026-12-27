project(fmt LANGUAGES CXX)

add_library(
    ${PROJECT_NAME} STATIC
    src/format.cc
    src/os.cc
)

add_library(
    deps::${PROJECT_NAME} ALIAS
    ${PROJECT_NAME}
)

target_include_directories(
    ${PROJECT_NAME} SYSTEM PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

set_target_properties(
    ${PROJECT_NAME} PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)
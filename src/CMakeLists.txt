file(
    GLOB_RECURSE SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/*.c
)

set(
    DEFINITIONS
    GIT_HASH="${GIT_HASH}"
    BUILD_DATE="${BUILD_DATE}"
    SDK_VERSION="${SDK_VERSION}"
)

set(
    DEPENDS
    deps::fmt
    deps::json
    pthread
)

set(
    INCLUDES
    ${TOP}/include
)

########### Shared Library ###########
add_library(
    ${PROJECT_NAME}_shared SHARED
    ${SRCS}
)
target_include_directories(
    ${PROJECT_NAME}_shared PRIVATE
    ${INCLUDES}
)
set_target_properties(
    ${PROJECT_NAME}_shared PROPERTIES
    OUTPUT_NAME ${PROJECT_NAME}
    C_VISIBILITY_PRESET hidden
    CXX_VISIBILITY_PRESET hidden
)
target_compile_options(
    ${PROJECT_NAME}_shared PRIVATE
    $<$<CONFIG:Debug>:-O0 -g -fvisibility=hidden>
    $<$<CONFIG:Release>:-O2 -DNDEBUG -fvisibility=hidden>
)
target_compile_definitions(
    ${PROJECT_NAME}_shared PRIVATE
    ${DEFINITIONS}
)
target_link_libraries(
    ${PROJECT_NAME}_shared PRIVATE
    ${DEPENDS}
)
########### Static Library ###########
add_library(
    ${PROJECT_NAME}_static STATIC
    ${SRCS}
)
target_include_directories(
    ${PROJECT_NAME}_static PUBLIC
    ${INCLUDES}
)
set_target_properties(
    ${PROJECT_NAME}_static PROPERTIES
    OUTPUT_NAME ${PROJECT_NAME}
)
target_compile_options(
    ${PROJECT_NAME}_static PUBLIC
    $<$<CONFIG:Debug>:-O0 -g>
    $<$<CONFIG:Release>:-O2 -DNDEBUG>
)
target_link_libraries(
    ${PROJECT_NAME}_static PUBLIC
    ${DEPENDS}
)
target_compile_definitions(
    ${PROJECT_NAME}_static PUBLIC
    ${DEFINITIONS}
)

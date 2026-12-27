file(
    GLOB_RECURSE SRCS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
)

set(
    DEFINITIONS
    GIT_HASH="${GIT_HASH}"
    BUILD_DATE="${BUILD_DATE}"
    SDK_VERSION="${SDK_VERSION}"
)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

set(
    DEPENDS
    deps::fmt
    deps::json
    Threads::Threads
)

set(
    INCLUDES
    "${TOP}/include"
)

########### Libraries ###########
add_library(${PROJECT_NAME}_shared SHARED ${SRCS})
add_library(${PROJECT_NAME}_static STATIC ${SRCS})

########### Common Configuration ###########
foreach(TARGET IN ITEMS
    ${PROJECT_NAME}_shared
    ${PROJECT_NAME}_static
)
    set_target_properties(
        ${TARGET} PROPERTIES
        OUTPUT_NAME ${PROJECT_NAME}
    )

    target_include_directories(
        ${TARGET} PUBLIC
        ${INCLUDES}
    )

    target_compile_definitions(
        ${TARGET} PRIVATE
        ${DEFINITIONS}
    )

    target_compile_options(
        ${TARGET} PRIVATE
        "$<$<CONFIG:Debug>:-O0;-g>"
        "$<$<CONFIG:Release>:-O2>"
    )

    target_link_libraries(
        ${TARGET} PRIVATE
        ${DEPENDS}
    )
endforeach()

########### Shared Library Configuration ###########
set_target_properties(
    ${PROJECT_NAME}_shared PROPERTIES
    C_VISIBILITY_PRESET hidden
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)
file(
    GLOB_RECURSE TEST_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)
add_executable(
    ${PROJECT_NAME}_test
    ${TEST_SRCS}
)
target_link_libraries(
    ${PROJECT_NAME}_test PRIVATE
    deps::doctest
    ${PROJECT_NAME}_static
)
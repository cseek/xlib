set(EXE ${PROJECT_NAME}_example)
add_executable(
    ${EXE}
    main.c
)
target_link_libraries(
    ${EXE} PRIVATE 
    ${PROJECT_NAME}_shared
)
target_include_directories(
    ${EXE} PRIVATE
    ${TOP}/include
)
set_target_properties(
    ${EXE} PROPERTIES
    INSTALL_RPATH "$ORIGIN/../lib"
)

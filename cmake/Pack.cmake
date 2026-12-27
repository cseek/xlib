########## Installation ##########
install(
    TARGETS
        ${PROJECT_NAME}_example
        ${PROJECT_NAME}_test
        ${PROJECT_NAME}_shared
    RUNTIME DESTINATION "${PKG_NAME}/bin"
    LIBRARY DESTINATION "${PKG_NAME}/lib"
    ARCHIVE DESTINATION "${PKG_NAME}/lib"
)

# 将 include 目录安装到压缩包根目录，排除指定的子目录
install(
    DIRECTORY "${TOP}/include"
    DESTINATION "${PKG_NAME}"
    FILES_MATCHING
    PATTERN "*.h"
    PATTERN "internal" EXCLUDE
)

# 将 example 目录下的指定文件安装到压缩包根目录
install(
    DIRECTORY "${TOP}/example/"
    DESTINATION "${PKG_NAME}"
    FILES_MATCHING
    PATTERN "*.c"
    PATTERN "*.cpp"
    PATTERN "README.md"
    PATTERN "Makefile"
)

########## Packaging ##########
install(CODE "set(PKG_NAME \"${PKG_NAME}\")")

install(CODE [=[
    set(PKG_ROOT "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}")
    set(PKG_DIR "${PKG_ROOT}/${PKG_NAME}")
    set(PKG_FILE "${PKG_DIR}.tar.gz")

    if(PKG_NAME STREQUAL "" OR NOT IS_DIRECTORY "${PKG_DIR}")
        message(FATAL_ERROR "Invalid package directory: ${PKG_DIR}")
    endif()

    ########## Generate MD5 Manifest ##########
    file(GLOB_RECURSE FILES
        LIST_DIRECTORIES FALSE
        RELATIVE "${PKG_DIR}"
        "${PKG_DIR}/*"
    )
    list(REMOVE_ITEM FILES "LIST.md5")

    set(MANIFEST "")
    foreach(FILE IN LISTS FILES)
        if(IS_SYMLINK "${PKG_DIR}/${FILE}")
            continue()
        endif()

        file(MD5 "${PKG_DIR}/${FILE}" HASH)
        string(APPEND MANIFEST "${HASH}  ${FILE}\n")
    endforeach()

    file(WRITE "${PKG_DIR}/LIST.md5" "${MANIFEST}")

    ########## Create Archive ##########
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E tar
            czf "${PKG_FILE}" "${PKG_NAME}"
        WORKING_DIRECTORY "${PKG_ROOT}"
        RESULT_VARIABLE RESULT
        ERROR_VARIABLE ERROR
    )

    if(NOT "${RESULT}" STREQUAL "0")
        file(REMOVE "${PKG_FILE}")
        message(FATAL_ERROR "Failed to create package: ${ERROR}")
    endif()

    message(STATUS "Package created: ${PKG_FILE}")
]=])
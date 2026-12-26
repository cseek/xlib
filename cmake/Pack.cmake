include_guard(GLOBAL)

# Registers an installation-time packaging rule.
#
# @param package_name The name of the installed package directory.
function(pack_install_package package_name)
    if("${package_name}" STREQUAL "")
        message(FATAL_ERROR "Package name cannot be empty")
    endif()

    set(PACKAGE_NAME "${package_name}")

    set(PACK_SCRIPT [=[
        set(PACKAGE_ROOT "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}")
        set(PACKAGE_DIR "${PACKAGE_ROOT}/@PACKAGE_NAME@")
        set(PACKAGE_FILE "${PACKAGE_ROOT}/@PACKAGE_NAME@.tar.gz")
        set(MD5_FILE "${PACKAGE_DIR}/LIST.md5")

        message(STATUS "========================================")
        message(STATUS "Packaging: @PACKAGE_NAME@")
        message(STATUS "Package directory: ${PACKAGE_DIR}")

        if(NOT IS_DIRECTORY "${PACKAGE_DIR}")
            message(FATAL_ERROR
                "Package directory does not exist: ${PACKAGE_DIR}"
            )
        endif()

        # Remove the previous MD5 manifest.
        file(REMOVE "${MD5_FILE}")

        # Recursively collect all files in the package directory.
        file(GLOB_RECURSE PACKAGE_FILES
            LIST_DIRECTORIES false
            RELATIVE "${PACKAGE_DIR}"
            "${PACKAGE_DIR}/*"
        )

        # Sort files to produce a deterministic manifest.
        list(SORT PACKAGE_FILES)

        # Create the MD5 manifest.
        file(WRITE "${MD5_FILE}" "")

        set(FILE_COUNT 0)

        foreach(PACKAGE_ENTRY IN LISTS PACKAGE_FILES)
            set(FILE_PATH "${PACKAGE_DIR}/${PACKAGE_ENTRY}")

            if(IS_DIRECTORY "${FILE_PATH}")
                continue()
            endif()

            if("${PACKAGE_ENTRY}" STREQUAL "md5")
                continue()
            endif()

            file(MD5 "${FILE_PATH}" FILE_MD5)

            file(APPEND "${MD5_FILE}"
                "${FILE_MD5}  ${PACKAGE_ENTRY}\n"
            )

            math(EXPR FILE_COUNT "${FILE_COUNT} + 1")
        endforeach()

        message(STATUS "MD5 manifest: ${MD5_FILE}")
        message(STATUS "Total files: ${FILE_COUNT}")

        # Remove the previous archive.
        file(REMOVE "${PACKAGE_FILE}")

        # Create the compressed archive.
        execute_process(
            COMMAND "${CMAKE_COMMAND}" -E tar
                czf "${PACKAGE_FILE}"
                "@PACKAGE_NAME@"
            WORKING_DIRECTORY "${PACKAGE_ROOT}"
            RESULT_VARIABLE PACK_RESULT
            ERROR_VARIABLE PACK_ERROR
        )

        if(NOT "${PACK_RESULT}" STREQUAL "0")
            file(REMOVE "${PACKAGE_FILE}")

            message(FATAL_ERROR
                "Failed to create package: ${PACK_ERROR}"
            )
        endif()

        message(STATUS "Package created: ${PACKAGE_FILE}")
        message(STATUS "Packaging completed successfully")
        message(STATUS "========================================")
    ]=])

    string(CONFIGURE "${PACK_SCRIPT}" PACK_SCRIPT @ONLY)

    install(CODE "${PACK_SCRIPT}")
endfunction()

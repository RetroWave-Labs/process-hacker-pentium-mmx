# Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
# SPDX-License-Identifier: GPL-3.0-or-later

cmake_minimum_required(VERSION 3.24)
project(ProcessHacker VERSION 2.39 LANGUAGES C ASM RC)

if(NOT MINGW OR NOT CMAKE_C_COMPILER_ID STREQUAL "GNU" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Use 32-bit MinGW GCC with cmake/mingw-pentium-mmx.cmake.")
endif()
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

find_package(Python3 REQUIRED COMPONENTS Interpreter)
include(cmake/mingw.cmake)
include(cmake/phlib-sources.cmake)
include(cmake/phapp-sources.cmake)

add_library(pseh STATIC
    third_party/pseh/i386/framebased-gcchack.c
    third_party/pseh/i386/framebased-gcchack-asm.S)
target_link_libraries(pseh PRIVATE ph_build_options)
# Source options follow inherited options: these helpers require cdecl.
set_source_files_properties(third_party/pseh/i386/framebased-gcchack.c PROPERTIES
    COMPILE_OPTIONS "-mno-rtd;-fno-omit-frame-pointer")
set_source_files_properties(cmake/mingw/libgcc-rtd.c PROPERTIES
    COMPILE_OPTIONS -mno-rtd COMPILE_DEFINITIONS PH_NO_LIBGCC_ALIASES)

add_library(phlib STATIC ${PHLIB_SOURCES}
    cmake/mingw/xpcrt.c
    cmake/mingw/libgcc-rtd.c)
target_link_libraries(phlib PUBLIC ph_build_options pseh ph_windows)
add_dependencies(phlib mingw_crt)

add_executable(ProcessHacker WIN32 ${PHAPP_SOURCES}
    ProcessHacker/ProcessHacker.rc
    ProcessHacker/version.rc
    ProcessHacker/ProcessHacker.def)
target_include_directories(ProcessHacker PRIVATE ProcessHacker/include ProcessHacker)
target_compile_definitions(ProcessHacker PRIVATE _PHAPP_)
target_link_options(ProcessHacker PRIVATE -municode -Wl,--kill-at)
target_link_libraries(ProcessHacker PRIVATE phlib)

set(PH_XP_DLL_DIR "" CACHE PATH "Directory of original XP SP3 x86 DLLs for import verification")
set(PH_XP_AUDIT_ARGS)
if(PH_XP_DLL_DIR)
    list(APPEND PH_XP_AUDIT_ARGS --xp-dll-dir "${PH_XP_DLL_DIR}")
endif()
add_custom_target(check-pentium-mmx
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/verify-xp.py"
        --binary "$<TARGET_FILE:ProcessHacker>" --objdump "${CMAKE_OBJDUMP}"
        ${PH_XP_AUDIT_ARGS}
    DEPENDS ProcessHacker VERBATIM)

install(TARGETS ProcessHacker RUNTIME DESTINATION .)
install(FILES LICENSE.txt COPYRIGHT.txt THIRD-PARTY-NOTICES.txt
    README.md README.original.md HACKING.md RELEASING.md DESTINATION .)

set(PH_ISCC "" CACHE FILEPATH "Path to Inno Setup 5.6.1 Unicode ISCC.exe")
if(PH_ISCC)
    set(PH_INSTALLER_RUNNER)
    if(NOT CMAKE_HOST_WIN32)
        find_program(PH_WINE wine REQUIRED)
        list(APPEND PH_INSTALLER_RUNNER --wine "${PH_WINE}")
    endif()
    add_custom_target(installer
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/make-installer.py"
            ${PH_INSTALLER_RUNNER} --iscc "${PH_ISCC}" --source "${CMAKE_SOURCE_DIR}"
            --bin "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}" --output "${CMAKE_BINARY_DIR}/installer"
        DEPENDS ProcessHacker VERBATIM)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(phlib-test
        tests/phlib-test/main.c
        tests/phlib-test/t_avltree.c
        tests/phlib-test/t_basesup.c
        tests/phlib-test/t_format.c
        tests/phlib-test/t_util.c)
    target_compile_options(phlib-test PRIVATE -UNDEBUG)
    target_link_options(phlib-test PRIVATE -municode)
    target_link_libraries(phlib-test PRIVATE phlib)
    add_test(NAME phlib COMMAND phlib-test)

    add_executable(mingw-compat-test tests/mingw-compat.c)
    target_compile_options(mingw-compat-test PRIVATE -UNDEBUG)
    target_link_libraries(mingw-compat-test PRIVATE phlib)
    add_test(NAME mingw-compat COMMAND mingw-compat-test)
endif()

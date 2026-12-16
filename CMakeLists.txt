# -----------------------------------------------------------------------------
# DO NOT EDIT! Automatically generated from template file:
# xcdl-package.jsonc
#
# This file is part of the µOS++ project (https://micro-os-plus.github.io/).
# Copyright (c) 2021-2026 Liviu Ionescu. All rights reserved.
#
# Permission to use, copy, modify, and/or distribute this software for any
# purpose is hereby granted, under the terms of the MIT license.
#
# If a copy of the license was not distributed with this file, it can be
# obtained from https://opensource.org/licenses/mit.
#
# -----------------------------------------------------------------------------

# This file is intended to be used by applications via:
#
# `add_subdirectory("xpacks/@xpack-3rd-party/arm-cmsis-rtos-validator")`
#
# This creates libraries that can be linked to a target with:
#
# ~~~
# target_link_libraries(your-target PUBLIC xpack-3rd-party::arm-cmsis-rtos-validator)
# ~~~

# -----------------------------------------------------------------------------

# To access the optional functions, include the
# `cmake/micro-os-plus-build-helper.cmake` file from the
# `@micro-os-plus/build-helper` package.

if (COMMAND xpack_get_package_name_and_version)
  xpack_get_package_name_and_version (
    "${CMAKE_CURRENT_SOURCE_DIR}/package.json"
  )
  message (
    VERBOSE
    "Processing xpm package ${PACKAGE_JSON_NAME}@${PACKAGE_JSON_VERSION}..."
  )
endif ()

# -----------------------------------------------------------------------------

if (CMAKE_VERSION VERSION_LESS 3.20)
  message (
    FATAL_ERROR
      "xpack-3rd-party-arm-cmsis-rtos-validator requires CMake 3.20 or later;"
      "found ${CMAKE_VERSION}"
  )
endif ()

# -----------------------------------------------------------------------------

# https://cmake.org/cmake/help/v3.20/command/add_library.html?highlight=interface#interface-libraries
# Interface libraries are the main targets, which consumers (like embedded
# applications) link against. It defines the public API and properties of the
# library; sources are propagated to and compiled by each consumer.

# Visibility keywords: PRIVATE applies to the target itself; INTERFACE passes
# properties up to targets that link against it; PUBLIC does both.

# -----------------------------------------------------------------------------

# Arm CMSIS RTOS Validator.

# The XCDL definitions are split into two libraries, one public and one private.

# The public part.
add_library (
  xpack-3rd-party-arm-cmsis-rtos-validator-public-interface INTERFACE
  EXCLUDE_FROM_ALL
)

target_include_directories (
  xpack-3rd-party-arm-cmsis-rtos-validator-public-interface
  INTERFACE "Include" "cmsis-plus/include"
)

# The private part.
add_library (
  xpack-3rd-party-arm-cmsis-rtos-validator-private-interface INTERFACE
  EXCLUDE_FROM_ALL
)

target_sources (
  xpack-3rd-party-arm-cmsis-rtos-validator-private-interface
  INTERFACE "cmsis-plus/src/main.c"
            "Source/RV_Framework.c"
            "Source/cmsis_rv.c"
            "Source/RV_Signal.c"
            "Source/RV_Report.c"
            "Source/RV_Thread.c"
            "Source/RV_MailQueue.c"
            "Source/RV_Timer.c"
            "Source/RV_GenWait.c"
            "Source/RV_WaitFunc.c"
            "Source/RV_MemoryPool.c"
            "Source/RV_MsgQueue.c"
            "Source/RV_Mutex.c"
            "Source/RV_Semaphore.c"
)

# The full interface library.
add_library (
  xpack-3rd-party-arm-cmsis-rtos-validator-interface INTERFACE EXCLUDE_FROM_ALL
)

target_link_libraries (
  xpack-3rd-party-arm-cmsis-rtos-validator-interface
  INTERFACE xpack-3rd-party-arm-cmsis-rtos-validator-public-interface
            xpack-3rd-party-arm-cmsis-rtos-validator-private-interface
)

if (COMMAND xpack_display_target_lists)
  xpack_display_target_lists (
    xpack-3rd-party-arm-cmsis-rtos-validator-public-interface
  )
  xpack_display_target_lists (
    xpack-3rd-party-arm-cmsis-rtos-validator-private-interface
  )
  xpack_display_target_lists (
    xpack-3rd-party-arm-cmsis-rtos-validator-interface
  )
endif ()

# -----------------------------------------------------------------------------
# Alias.

# Export an alias target using namespaced syntax (Project::Target). This is the
# canonical pattern for consumption via target_link_libraries(), whether the
# dependency is added via add_subdirectory(), FetchContent, or an installed
# package via find_package(). Using "::" lets CMake detect an invalid or
# misspelled target name at configure time, rather than silently passing it
# through to the linker as a plain string or flag. Note: alias targets are
# read-only; properties must be set on the underlying target, not on the alias
# itself.
# https://cmake.org/cmake/help/v3.20/command/add_library.html#alias-libraries
add_library (
  xpack-3rd-party::arm-cmsis-rtos-validator ALIAS
  xpack-3rd-party-arm-cmsis-rtos-validator-interface
)
message (
  VERBOSE
  "> xpack-3rd-party::arm-cmsis-rtos-validator -> xpack-3rd-party-arm-cmsis-rtos-validator-interface"
)

# -----------------------------------------------------------------------------

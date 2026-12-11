# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.19)

project(toyexp_core
    VERSION 0.1.0
    DESCRIPTION "Toy Example Experiment - core libraries"
    LANGUAGES CXX
)

# Usually we get Gaudi as a dependency via `find_package(Gaudi)`,
# but this example code might be built as part of the Gaudi project,
# so we check if the targets we need are already defined before trying
# a lookup.
if(NOT TARGET Gaudi::GaudiKernel)
    find_package(Gaudi REQUIRED)
endif()

# enable tests
include(CTest)

# delegate configuration of subdirectories to their CMakeLists.txt files
add_subdirectory(EventModel)
add_subdirectory(Geometry)

# When built on its own (not as part of Gaudi) we install a CMake configuration
# file so that the other projects of the experiment can use it with
# `find_package(toyexp_core)`.
if(PROJECT_NAME STREQUAL CMAKE_PROJECT_NAME)
    include(CMakePackageConfigHelpers)
    configure_package_config_file(toyexp_coreConfig.cmake.in toyexp_coreConfig.cmake
        INSTALL_DESTINATION "${GAUDI_INSTALL_CONFIGDIR}"
        PATH_VARS CMAKE_INSTALL_LIBDIR CMAKE_INSTALL_INCLUDEDIR
    )
    write_basic_package_version_file(toyexp_coreConfigVersion.cmake
        COMPATIBILITY AnyNewerVersion
    )
    install(EXPORT ${PROJECT_NAME} NAMESPACE ${PROJECT_NAME}::
        FILE "${PROJECT_NAME}Targets.cmake"
        DESTINATION "${GAUDI_INSTALL_CONFIGDIR}"
    )
    gaudi_install(CMAKE
        "${CMAKE_CURRENT_BINARY_DIR}/toyexp_coreConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/toyexp_coreConfigVersion.cmake"
    )
endif()

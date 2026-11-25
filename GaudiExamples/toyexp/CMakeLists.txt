#####################################################################################
# (c) Copyright 2024-2026 CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
# The example is not meant to be installed, only built and tested in place.
# CMake does not install the targets of directories added with EXCLUDE_FROM_ALL,
# so we use that and add an explicit target, part of "all", to build them.
add_subdirectory(Core EXCLUDE_FROM_ALL)
add_subdirectory(Sim EXCLUDE_FROM_ALL)
add_subdirectory(Reco EXCLUDE_FROM_ALL)
add_subdirectory(Ana EXCLUDE_FROM_ALL)

function(toyexp_collect_targets var dir)
    get_property(targets DIRECTORY ${dir} PROPERTY BUILDSYSTEM_TARGETS)
    get_property(subdirs DIRECTORY ${dir} PROPERTY SUBDIRECTORIES)
    foreach(subdir IN LISTS subdirs)
        toyexp_collect_targets(sub_targets ${subdir})
        list(APPEND targets ${sub_targets})
    endforeach()
    set(${var} ${targets} PARENT_SCOPE)
endfunction()
toyexp_collect_targets(toyexp_targets ${CMAKE_CURRENT_SOURCE_DIR})
add_custom_target(toyexp ALL DEPENDS ${toyexp_targets})

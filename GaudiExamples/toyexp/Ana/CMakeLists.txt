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
cmake_minimum_required(VERSION 3.19)

project(toyexp_ana
    VERSION 0.1.0
    DESCRIPTION "Toy Example Experiment - analysis application"
    LANGUAGES CXX
)

# Usually we get Gaudi as a dependency via `find_package(Gaudi)`,
# but this example code might be built as part of the Gaudi project,
# so we check if the targets we need are already defined before trying
# a lookup. The same applies to the toyexp_core project.
if(NOT TARGET Gaudi::GaudiKernel)
    find_package(Gaudi REQUIRED)
endif()
if(NOT TARGET toyexp_core::toyexp_em)
    find_package(toyexp_core REQUIRED)
endif()

include(CTest)

gaudi_add_module(toyexp_ana_components
    SOURCES
        src/track_counter.cpp
    LINK
        Gaudi::Functional
        toyexp_core::toyexp_em
)

gaudi_add_pytest(tests/pytest)

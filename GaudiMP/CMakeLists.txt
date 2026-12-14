# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# GaudiMP subdirectory

# Build the library
gaudi_add_library(GaudiMPLib
                  SOURCES src/Lib/TESSerializer.cpp
                  LINK
                     PUBLIC GaudiKernel
                            ROOT::Core)

# Build the plugin
gaudi_add_module(GaudiMP
                 SOURCES
                     src/component/IoComponentMgr.cpp
                     src/component/RecordOutputStream.cpp
                     src/component/ReplayOutputStream.cpp
                 LINK GaudiKernel)

# ROOT dictionaries
gaudi_add_dictionary(GaudiMPDict
                     HEADERFILES dict/gaudimp_dict.h
                     SELECTION dict/selection.xml
                     LINK GaudiMPLib
                          Python::Module)

# Install python modules
gaudi_install(PYTHON)
# Install other scripts
gaudi_install(SCRIPTS)

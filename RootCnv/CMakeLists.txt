# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# RootCnv subdirectory

# Build the library
gaudi_add_library(RootCnvLib
                  SOURCES src/RootCnvSvc.cpp
                          src/RootDataConnection.cpp
                          src/RootEvtSelector.cpp
                          src/RootNTupleCnv.cpp
                          src/RootStatCnv.cpp
                          src/RootDatabaseCnv.cpp
                          src/RootDirectoryCnv.cpp
                          src/RootIOHandler.cpp
                          src/RootPerfMonSvc.cpp
                          src/SysProcStat.cpp
                  LINK
                    PUBLIC GaudiKernel
                           $<COMPILE_ONLY:GaudiUtilsLib>
                           ROOT::RIO
                           ROOT::Tree
                           ROOT::TreePlayer)

# Build the plugin
gaudi_add_module(RootCnv
                 SOURCES components/Components.cpp
                 LINK RootCnvLib)

# Build executable
gaudi_add_executable(gaudi_merge
                     SOURCES merge/merge.cpp
                     LINK ROOT::RIO ROOT::Tree)
gaudi_add_executable(extract_event
                     SOURCES merge/extractEvt.cpp
                     LINK ROOT::RIO ROOT::Tree)

# ROOT dictionaries
gaudi_add_dictionary(RootCnvDict
                     HEADERFILES dict/RootCnv_dict.h
                     SELECTION dict/RootCnv_dict.xml
                     LINK $<COMPILE_ONLY:RootCnvLib>)

# Install other scripts
gaudi_install(SCRIPTS)

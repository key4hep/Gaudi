# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# RootHistCnv subdirectory

# If AIDA is missing, don't build this module:
if(NOT GAUDI_USE_AIDA)
   message(AUTHOR_WARNING "RootHistCnv is only available if AIDA is enabled")
   return()
endif()

# Build the plugin
gaudi_add_module(RootHistCnv
                 SOURCES src/DirectoryCnv.cpp
                         src/PersSvc.cpp
                         src/RConverter.cpp
                         src/RCWNTupleCnv.cpp
                         src/RDirectoryCnv.cpp
                         src/RFileCnv.cpp
                         src/RHistogramCnv.cpp
                         src/RNTupleCnv.cpp
                         src/RootCompressionSettings.cpp
                         src/RootDirFcn.cpp
                         src/RRWNTupleCnv.cpp
                 LINK GaudiKernel
                      GaudiUtilsLib
                      ROOT::RIO
                      ROOT::Hist
                      ROOT::Tree
                      Boost::headers
                      AIDA::aida)

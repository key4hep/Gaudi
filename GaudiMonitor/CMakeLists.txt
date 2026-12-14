# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# GaudiMonitor subdirectory

# Build the plugin
gaudi_add_module(GaudiMonitor
                 SOURCES src/ExceptionSvc.cpp
                         src/HistorySvc.cpp
                 LINK GaudiKernel)

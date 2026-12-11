# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# GaudiAud subdirectory

# Build the plugin
gaudi_add_module(GaudiAud
                 SOURCES src/AlgContextAuditor.cpp
                         src/AlgTimingAuditor.cpp
                         src/ChronoAuditor.cpp
                         src/MemoryAuditor.cpp
                         src/MemStatAuditor.cpp
                         src/NameAuditor.cpp
                         src/ProcStats.cpp
                 LINK GaudiKernel)

gaudi_add_pytest(tests/pytest)

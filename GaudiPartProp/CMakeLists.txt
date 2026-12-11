# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# GaudiPartProp subdirectory

if(NOT GAUDI_ENABLE_GAUDIPARTPROP)
   return()
endif()

gaudi_add_library(GaudiPartProp
    SOURCES
        src/CC.cpp
        src/Decay.cpp
        src/IParticlePropertySvc.cpp
        src/NodePIDs.cpp
        src/Nodes.cpp
        src/ParticleID.cpp
        src/ParticleProperty.cpp
        src/Symbols.cpp
        src/TrackDefaultParticles.cpp
        src/iNode.cpp
    LINK
        PUBLIC
            Gaudi::GaudiKernel
)

gaudi_add_module(GaudiPartPropModule
    SOURCES
        src/Module/ParticlePropertySvc.cpp
    LINK
        GaudiPartProp
)

gaudi_add_dictionary(GaudiPartPropDict
    HEADERFILES dict/PartPropDict.h
    SELECTION dict/PartProp.xml
    LINK
        GaudiPartProp
)

gaudi_install(PYTHON)

gaudi_install(SCRIPTS)

gaudi_add_pytest(tests/pytest)

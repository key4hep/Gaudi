# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0

# Build the module for TinyExperiment example
gaudi_add_module(GaudiExampleTinyExperiment
                  SOURCES src/GeneratorAlg.cpp
                          src/SimulationAlg.cpp
                          src/DigitizationAlg.cpp
                          src/TrackingAlg.cpp
                          src/CheckerAlg.cpp
                          src/RandomGenSvc.cpp
                  LINK PUBLIC GaudiKernel
                              Gaudi::Functional)

gaudi_install(PYTHON)
gaudi_add_pytest(tests/pytest)

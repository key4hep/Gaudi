# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# GaudiHive subdirectory

# Build the plugin
gaudi_add_module(GaudiHive
                 SOURCES src/AlgResourcePool.cpp
                         src/AlgsExecutionStates.cpp
                         src/AvalancheSchedulerSvc.cpp
                         src/ContextEventCounter.cpp
                         src/CPUCruncher.cpp
                         src/FetchDataFromFile.cpp
                         src/FetchLeavesFromFile.cpp
                         src/FiberManager.cpp
                         src/GraphDumper.cpp
                         src/HiveDataBroker.cpp
                         src/HiveNumbers.cpp
                         src/HiveReadAlgorithm.cpp
                         src/HiveSlimEventLoopMgr.cpp
                         src/HiveTestAlgorithm.cpp
                         src/HiveWhiteBoard.cpp
                         src/PrecedenceSvc.cpp
                         src/PRGraph/PrecedenceRulesGraph.cpp
                         src/PRGraph/Visitors/Promoters.cpp
                         src/PRGraph/Visitors/Rankers.cpp
                         src/PRGraph/Visitors/Validators.cpp
                         src/ThreadInitTask.cpp
                         src/ThreadPoolSvc.cpp
                         src/TimelineSvc.cpp
                         src/ViewTester.cpp
                 LINK GaudiKernel
                      Gaudi::Functional
                      Boost::headers
                      Boost::fiber
                      Boost::graph
                      TBB::tbb
                      ${GAUDI_ATOMIC_LIBS})

# Build executable
gaudi_add_executable(concurrentRun
                     SOURCES src/bin/concurrentRun.cpp
                     LINK GaudiKernel
                          Boost::headers
                          Boost::program_options)

# Install python modules
gaudi_install(PYTHON)
# Install other scripts
gaudi_install(SCRIPTS)

gaudi_add_pytest(tests/pytest)

if(BUILD_TESTING)

	gaudi_add_executable(test_GraphDumper SOURCES src/GraphDumper.cpp tests/src/test_GraphDumper.cpp LINK Boost::unit_test_framework TEST)

endif()

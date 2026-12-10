#####################################################################################
# (c) Copyright 1998-2026 CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
# GaudiTestSuite subdirectory
if(NOT BUILD_TESTING)
    return()
endif()

# Build the library
gaudi_add_library(GaudiTestSuiteLib
                  SOURCES src/Lib/Counter.cpp
                          src/Lib/Event.cpp
                          src/Lib/MyTrack.cpp
                          src/Lib/MyVertex.cpp
                  LINK PUBLIC GaudiKernel)

# Build the plugin
# Files with special include order requirements for unity builds
set_source_files_properties(
    src/ExtendedProperties/BoostArrayProperties.cpp
    src/ExtendedProperties/ExtendedProperties2.cpp
    PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON)
gaudi_add_module(GaudiTestSuiteComponents
                 SOURCES src/AbortEvent/AbortEventAlg.cpp
                         src/AlgSequencer/HelloWorld.cpp
                         src/AlgSequencer/ParentAlg.cpp
                         src/AlgSequencer/StopperAlg.cpp
                         src/AlgSequencer/SubAlg.cpp
                         src/AlgSequencer/TemplatedAlg.cpp
                         src/AlgTools/MyAlgorithm.cpp
                         src/AlgTools/MyServiceWithTool.cpp
                         src/AlgTools/MyTool.cpp
                         src/AlgTools/TestTool.cpp
                         src/AlgTools/TestToolAlg.cpp
                         src/AlgTools/TestToolAlgFailure.cpp
                         src/AlgTools/TestToolFailing.cpp
                         src/AnyData/AnyDataAlgorithm.cpp
                         src/AnyData/AnyViewAlgorithm.cpp
                         src/AsyncAlgorithms/AsyncSleeperAlg.cpp
                         src/Auditors/AuditorTestAlg.cpp
                         src/Auditors/LoggingAuditor.cpp
                         src/bug_34121/bug34121_MyAlgorithm.cpp
                         src/bug_34121/bug34121_Tool.cpp
                         src/ColorMsg/ColorMsgAlg.cpp
                         src/ConditionAccessor/Backend.cpp
                         src/ConditionAccessor/CondSvc.cpp
                         src/ConditionAccessor/User.cpp
                         src/CounterEx/CounterAlg.cpp
                         src/CounterEx/CounterSvcAlg.cpp
                         src/CounterEx/StatSvcAlg.cpp
                         src/DataOnDemand/DataCreator.cpp
                         src/DataOnDemand/MyDataAlgorithm.cpp
                         src/ExtendedProperties/BoostArrayProperties.cpp
                         src/ExtendedProperties/ExtendedProperties.cpp
                         src/ExtendedProperties/ExtendedProperties2.cpp
                         src/FileMgr/FileMgrTest.cpp
                         src/FileSvc/HistogramWriterAlg.cpp
                         src/FileSvc/NTupleWriterAlg.cpp
                         src/FSMCallback/FSMCallbackTestAlgo.cpp
                         src/FunctionalAlgorithms/EventCounter.cpp
                         src/FunctionalAlgorithms/MakeAndConsume.cpp
                         src/FunctionalAlgorithms/ConfigurableProviders.cpp
                         src/FunctionalAlgorithms/merging_transformer.cpp
                         src/FunctionalAlgorithms/Prescaler.cpp
                         src/FunctionalAlgorithms/selector.cpp
                         src/FunctionalAlgorithms/TestObjectVersion.cpp
                         src/FunctionalAlgorithms/transformer.cpp
                         src/Histograms/CounterHistos.cpp
                         src/Histograms/HistoProps.cpp
                         src/History/History.cpp
                         src/IncidentSvc/IncidentAsyncTestAlg.cpp
                         src/IncidentSvc/IncidentAsyncTestSvc.cpp
                         src/IncidentSvc/IncidentListenerTest.cpp
                         src/IncidentSvc/IncidentListenerTestAlg.cpp
                         src/IO/EvtCollectionSelector.cpp
                         src/IO/EvtCollectionWrite.cpp
                         src/IO/EvtExtCollectionSelector.cpp
                         src/IO/ReadAlg.cpp
                         src/IO/ReadHandleAlg.cpp
                         src/IO/ReadTES.cpp
                         src/IO/WriteAlg.cpp
                         src/IO/WriteHandleAlg.cpp
                         src/Maps/MapAlg.cpp
                         src/MultipleLogStreams/QotdAlg.cpp
                         src/NTuples/NTupleAlgorithm.cpp
                         src/NTuples/WideNTupleAlgorithm.cpp
                         src/PluginService/BackwardCompatibleAliases.cpp
                         src/PluginService/SpecialCustomFactory.cpp
                         src/Properties/CustomPropertiesAlg.cpp
                         src/Properties/DeclaredEnumPropertyAlg.cpp
                         src/Properties/JSONPropertyAlg.cpp
                         src/Properties/PropertyAlg.cpp
                         src/Properties/PropertyProxy.cpp
                         src/QueueingEventProcessor/QueueingEventLoopMgr.cpp
                         src/QueueingEventProcessor/QueueingApplication.cpp
                         src/RandomNumber/ConfiguredRandomConsumer.cpp
                         src/RandomNumber/RandomServiceConsumer.cpp
                         src/RandomNumber/RandomPoolChecks.cpp
                         src/ReEntAlg/ReEntAlg.cpp
                         src/StringKeys/StringKeyEx.cpp
                         src/SvcInitLoop/LoopAlg.cpp
                         src/SvcInitLoop/ServiceA.cpp
                         src/SvcInitLoop/ServiceB.cpp
                         src/testing/GAUDI-1185.cpp
                         src/testing/HistogramsTests.cpp
                         src/testing/TestingAlgs.cpp
                         src/testing/TestingSvcs.cpp
                         src/testing/HistogramsTests.cpp
                         src/THist/THistRead.cpp
                         src/THist/THistWrite.cpp
                         src/Timing/TimingAlg.cpp
                         src/ToolHandles/Algorithms.cpp
                         src/ToolHandles/FloatTool.cpp
                         src/NTuple/NTupleReaderConsumers.cpp
                         src/NTuple/NTupleWriterProducers.cpp
                         src/NTuple/NTupleWriterImpls.cpp
                         src/UseSvcWithoutInterface.cpp
                 LINK GaudiKernel
                      Gaudi::Functional
                      GaudiUtilsLib
                      GaudiTestSuiteLib
                      ROOT::Tree
                      ROOT::RIO
                      ROOT::Hist
                      TBB::tbb
                      ${GAUDI_ATOMIC_LIBS})

if(GAUDI_USE_AIDA)
    target_sources(GaudiTestSuiteComponents PRIVATE
                                         src/Histograms/HistoAlgorithm.cpp
                                         src/RandomNumber/RandomNumberAlg.cpp)
    target_link_libraries(GaudiTestSuiteComponents PRIVATE AIDA::aida)
endif()
if(GAUDI_USE_HEPPDT)
    target_sources(GaudiTestSuiteComponents PRIVATE src/PartProp/PartPropExa.cpp)
    target_link_libraries(GaudiTestSuiteComponents PRIVATE HepPDT::heppdt)
endif()
if(TARGET RootCnvLib)
    target_sources(GaudiTestSuiteComponents PRIVATE src/MultiInput/DumpAddress.cpp
                                         src/MultiInput/MIReadAlg.cpp
                                         src/MultiInput/MIWriteAlg.cpp)
    target_link_libraries(GaudiTestSuiteComponents PRIVATE $<COMPILE_ONLY:RootCnvLib>)
endif()
if(GAUDI_ENABLE_GAUDIPARTPROP)
    target_sources(GaudiTestSuiteComponents PRIVATE
        src/PartProp/GaudiPPS.cpp
        src/PartProp/PartPropAlg.cpp
    )
    target_link_libraries(GaudiTestSuiteComponents PRIVATE Gaudi::GaudiPartProp)
endif()
if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    # histograms tests are just too slow when compiled with -O0
    set_source_files_properties(src/Histograms/CounterHistos.cpp PROPERTIES COMPILE_OPTIONS "-Og")
endif()

gaudi_add_executable(testAppMgrStateMachine
                     SOURCES src/testing/TestAppMgrStateMachine.cpp
                     LINK GaudiKernel)
gaudi_add_executable(QueueingEventProcessorExample
                     SOURCES src/QueueingEventProcessor/main.cpp
                     LINK GaudiKernel)

gaudi_add_executable(ToolVisitorTest_test
                     SOURCES src/ToolVisitorTest/ToolVisitorTest_test.cpp
                             src/ToolVisitorTest/ToolVisitorTestLib.cpp
                     LINK GaudiKernel
                     TEST)

set_target_properties(ToolVisitorTest_test PROPERTIES ENABLE_EXPORTS TRUE)

# Generate GaudiTestSuite_user.confdb
gaudi_generate_confuserdb()

# Tests
gaudi_add_executable(FunctionalTraits_test
                    SOURCES src/FunctionalAlgorithms/Traits_test.cpp
                    LINK Gaudi::Functional GaudiKernel
                    TEST)
gaudi_add_pytest(tests/pytest)

# Reuse the positive control's compiler command for the negative tests, without
# invoking the build tool or writing into the build tree during CTest.
add_library(FunctionalTraits_compile_control OBJECT src/FunctionalAlgorithms/Traits_compile_test.cpp)
target_link_libraries(FunctionalTraits_compile_control PRIVATE Gaudi::Functional GaudiKernel)
target_compile_definitions(FunctionalTraits_compile_control PRIVATE TRAIT_FAILURE=0)
foreach(case RANGE 0 8)
    if(case EQUAL 0)
        set(diagnostic "")
    elseif(case LESS 5)
        set(diagnostic "Conflicting functional trait selections")
    else()
        set(descriptors BaseClass InputHandle OutputHandle SelfDerivedType)
        math(EXPR index "${case} - 5")
        list(GET descriptors ${index} descriptor)
        set(diagnostic "Invalid or ambiguous functional ${descriptor} trait")
    endif()
    add_test(NAME GaudiTestSuite.FunctionalTraits.compile_${case}
             COMMAND Python::Interpreter
                     ${CMAKE_CURRENT_SOURCE_DIR}/tests/functional_traits_compile_test.py
                     ${CMAKE_BINARY_DIR}/compile_commands.json
                     $<TARGET_OBJECTS:FunctionalTraits_compile_control>
                     ${case} "${diagnostic}")
endforeach()

# Some tests depend on configuration options
set(tests_to_disable)
if(NOT GAUDI_ENABLE_GAUDIPARTPROP)
    list(APPEND tests_to_disable
        GaudiTestSuite.pytest.test_particlepropsvc
    )
endif()

if(GAUDI_USE_CUDA)
   find_program(NVSMI_EXECUTABLE nvidia-smi)
   if( NVSMI_EXECUTABLE )
      execute_process( COMMAND ${NVSMI_EXECUTABLE} -L
         RESULT_VARIABLE _nvsmi_code
         OUTPUT_QUIET ERROR_QUIET )
   endif()
endif()

# Disable GPU tests if there is no GPU installed
if(NOT GAUDI_USE_CUDA OR NOT _nvsmi_code EQUAL 0)
   list(APPEND tests_to_disable
       GaudiTestSuite.pytest.test_cuda
       GaudiTestSuite.pytest.test_nvtx_auditor
       GaudiTestSuite.pytest.test_nvtx_auditor_hive
     )
endif()

if(NOT GAUDI_USE_CLHEP)
    list(APPEND tests_to_disable
        GaudiTestSuite.pytest.functional_algorithms.test_service_random_provider
    )
endif()

if(NOT GAUDI_USE_AIDA)
    list(APPEND tests_to_disable
        GaudiTestSuite.pytest.bug.test_71216
        GaudiTestSuite.pytest.gaudiconfig2.test_histograms
        GaudiTestSuite.pytest.gaudiconfig2.test_histograms_with_global
        GaudiTestSuite.pytest.test_randomnumber
        GaudiTestSuite.pytest.test_ntuples
        GaudiTestSuite.pytest.test_metadatasvc
        GaudiTestSuite.pytest.ntuple_diskbuffer.test_write_columnar
        GaudiTestSuite.pytest.ntuple_diskbuffer.test_write_buffered
        GaudiTestSuite.pytest.test_histograms_py
        GaudiTestSuite.pytest.test_histograms_opts
    )
endif()
if(NOT CMAKE_BUILD_TYPE MATCHES "Debug" AND NOT CMAKE_BUILD_TYPE STREQUAL "")
    # the messages expected by this test are printed only if NDEBUG is not defined
    # (i.e. in release builds or with empty build type)
    list(APPEND tests_to_disable
        GaudiTestSuite.pytest.jira.test_gaudi_1174
    )
endif()

if(tests_to_disable)
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/disable_tests.cmake
        "set_tests_properties(${tests_to_disable} PROPERTIES DISABLED TRUE)"
    )
    set_property(DIRECTORY APPEND PROPERTY
        TEST_INCLUDE_FILES ${CMAKE_CURRENT_BINARY_DIR}/disable_tests.cmake)
endif()

# Compiled python module
gaudi_add_python_module(PyExample
                        SOURCES src/PythonModule/Functions.cpp
                                src/PythonModule/PyExample.cpp
                        LINK Python::Python
                             Boost::python)

# ROOT dictionaries
gaudi_add_dictionary(GaudiTestSuiteDict
                     HEADERFILES src/IO/dict.h
                     SELECTION src/IO/dict.xml
                     LINK GaudiTestSuiteLib)

# Install python modules
gaudi_install(PYTHON)

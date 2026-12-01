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
# GaudiKernel subdirectory

# Decouple the build of parsers from GaudiKernel to use a more
# localized precompiled header and to constrain the use of a build
# pool to the files that actually need it.
add_library(GaudiCommonParsers OBJECT EXCLUDE_FROM_ALL
    src/Lib/ParsersCollections.cpp
    src/Lib/ParsersHistograms.cpp
    src/Lib/ParsersStandardList1.cpp
    src/Lib/ParsersStandardList2.cpp
    src/Lib/ParsersStandardList3.cpp
    src/Lib/ParsersStandardList4.cpp
    src/Lib/ParsersStandardSet.cpp
    src/Lib/ParsersStandardMisc1.cpp
    src/Lib/ParsersStandardMisc2.cpp
    src/Lib/ParsersStandardMisc3.cpp
    src/Lib/ParsersStandardMisc4.cpp
    src/Lib/ParsersStandardMisc5.cpp
    src/Lib/ParsersStandardMisc6.cpp
    src/Lib/ParsersStandardSingle.cpp
    src/Lib/ParsersVct.cpp
)
target_include_directories(GaudiCommonParsers PRIVATE include)
target_link_libraries(GaudiCommonParsers
    PRIVATE
        Boost::headers
        nlohmann_json::nlohmann_json
        ROOT::Core
)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  # workaround for a warning in a Boost spirit header (see 77ed99477)
  target_compile_options(GaudiCommonParsers PRIVATE -Wno-maybe-uninitialized)
endif()
set_target_properties(GaudiCommonParsers PROPERTIES POSITION_INDEPENDENT_CODE TRUE)
target_precompile_headers(GaudiCommonParsers
    PRIVATE
        include/Gaudi/Parsers/CommonParsers.h
        include/Gaudi/Parsers/Factory.h
        include/GaudiKernel/ToStream.h
        include/GaudiKernel/VectorsAsProperty.h
        include/GaudiKernel/VectorMap.h
)
# Limit number of parallel builds (Ninja only)
set_target_properties(GaudiCommonParsers PROPERTIES JOB_POOL_COMPILE GAUDI_HIGH_MEM_JOB_POOL)

# Build the main library
gaudi_add_library(GaudiKernel
  SOURCES src/Lib/AlgContext.cpp
          src/Lib/Algorithm.cpp
          src/Lib/AlgorithmHistory.cpp
          src/Lib/AlgTool.cpp
          src/Lib/AlgToolHistory.cpp
          src/Lib/AllocatorPool.cpp
          src/Lib/Application.cpp
          src/Lib/AsynchronousAlgorithm.cpp
          src/Lib/Auditor.cpp
          src/Lib/Bootstrap.cpp
          src/Lib/ChronoEntity.cpp
          src/Lib/ComponentManager.cpp
          src/Lib/ConcurrencyFlags.cpp
          src/Lib/ContainedObject.cpp
          src/Lib/ConversionSvc.cpp
          src/Lib/Converter.cpp
          src/Lib/CounterArray.cpp
          src/Lib/DataHandle.cpp
          src/Lib/DataHandleFinder.cpp
          src/Lib/DataHandleHolderVisitor.cpp
          src/Lib/DataHistory.cpp
          src/Lib/DataObject.cpp
          src/Lib/DataObjectHandleBase.cpp
          src/Lib/DataHandleProperty.cpp
          src/Lib/DataObjID.cpp
          src/Lib/DataStreamTool.cpp
          src/Lib/DataSvc.cpp
          src/Lib/DataTypeInfo.cpp
          src/Lib/Dictionary.cpp
          src/Lib/DirSearchPath.cpp
          src/Lib/Environment.cpp
          src/Lib/EventContext.cpp
          src/Lib/EventIDBase.cpp
          src/Lib/EventIDRange.cpp
          src/Lib/EventSelectorDataStream.cpp
          src/Lib/FunctionalFilterDecision.cpp
          src/Lib/GaudiException.cpp
          src/Lib/GaudiHandle.cpp
          src/Lib/GaudiMain.cpp
          src/Lib/Guards.cpp
          src/Lib/HistoDef.cpp
          src/Lib/HistoryObj.cpp
          src/Lib/IAuditor.cpp
          src/Lib/IConversionSvc.cpp
          src/Lib/IDataProviderSvc.cpp
          src/Lib/IInterface.cpp
          src/Lib/Incident.cpp
          src/Lib/ISvcLocator.cpp
          src/Lib/ITimelineSvc.cpp
          src/Lib/JobHistory.cpp
          src/Lib/KeyedObjectManager.cpp
          src/Lib/LegacyAlgorithm.cpp
          src/Lib/LinkManager.cpp
          src/Lib/MapBase.cpp
          src/Lib/Memory.cpp
          src/Lib/Message.cpp
          src/Lib/MinimalEventLoopMgr.cpp
          src/Lib/ModuleInfo.cpp
          src/Lib/MsgStream.cpp
          src/Lib/NTupleImplementation.cpp
          src/Lib/NTupleItems.cpp
          src/Lib/PathResolver.cpp
          src/Lib/PrintAlgsSequences.cpp
          src/Lib/ProcessDescriptor.cpp
          src/Lib/Property.cpp
          src/Lib/Range.cpp
          src/Lib/RegistryEntry.cpp
          src/Lib/RenounceToolInputsVisitor.cpp
          src/Lib/ReplaceAll.cpp
          src/Lib/RndmGenerators.cpp
          src/Lib/RndmTypeInfos.cpp
          src/Lib/Selector.cpp
          src/Lib/Sequence.cpp
          src/Lib/Sequencer.cpp
          src/Lib/Service.cpp
          src/Lib/ServiceHistory.cpp
          src/Lib/ServiceLocatorHelper.cpp
          src/Lib/Sleep.cpp
          src/Lib/SmartDataObjectPtr.cpp
          src/Lib/SmartRefBase.cpp
          src/Lib/SmartRefVector.cpp
          src/Lib/Stat.cpp
          src/Lib/StateMachine.cpp
          src/Lib/StatusCode.cpp
          src/Lib/StringKey.cpp
          src/Lib/System.cpp
          src/Lib/ThreadLocalContext.cpp
          src/Lib/Time.cpp
          src/Lib/Timing.cpp
          src/Lib/ToolVisitor.cpp
          src/Lib/TsDataSvc.cpp
          src/Lib/VirtualDestructors.cpp
          src/Lib/StatEntity.cpp
  LINK
    PUBLIC GaudiPluginService
           Boost::headers
           Boost::fiber
           Boost::filesystem
           Boost::thread
           Boost::regex
           Boost::chrono
           TBB::tbb
           ${CMAKE_DL_LIBS}
           ROOT::Core
           cppgsl::cppgsl
           fmt::fmt
           nlohmann_json::nlohmann_json
           ${GAUDI_ATOMIC_LIBS}
    PRIVATE Python::Python
            GaudiCommonParsers
)
gaudi_generate_version_header_file(GaudiKernel)
target_include_directories(GaudiKernel
  PUBLIC $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/include>  # for GAUDI_VERSION.h
  )

if(APPLE)
  target_sources(GaudiKernel PRIVATE src/Lib/Platform/SystemMacOS.h
                                     src/Lib/Platform/SystemMacOS.mm)
  set_source_files_properties(src/Lib/Platform/SystemMacOS.mm PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON)
  target_link_libraries(GaudiKernel PUBLIC "-framework Foundation -framework CoreFoundation")
elseif(UNIX)
  target_sources(GaudiKernel PRIVATE src/Lib/Platform/SystemLinux.h
                                     src/Lib/Platform/SystemLinux.cpp)
endif()
if(CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")
  target_include_directories(GaudiKernel
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include-x86_64>  # for RtdscClock.h
  )
  install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include-x86_64/Gaudi TYPE INCLUDE)
endif()
# Genconf
gaudi_add_executable(genconf
  SOURCES src/Util/genconf.cpp
  LINK GaudiKernel
       GaudiPluginService
       Boost::headers
       Boost::program_options
       Boost::regex
       Boost::log
       Boost::log_setup
       ROOT::Core)
target_compile_definitions(genconf PRIVATE BOOST_LOG_DYN_LINK)
set_target_properties(genconf PROPERTIES ENABLE_EXPORTS TRUE)

# ROOT dictionaries
gaudi_add_dictionary(GaudiKernelDict
                     HEADERFILES dict/dictionary.h
                     SELECTION dict/dictionary.xml
                     LINK GaudiKernel)

# Install python modules
gaudi_install(PYTHON)

# Install other scripts
gaudi_install(SCRIPTS)

# Check that a debugger can be used for stack traces
if(APPLE)
  find_program(debugger_cmd lldb)
else()
  find_program(debugger_cmd gdb)
endif()
mark_as_advanced(debugger_cmd)
if(debugger_cmd)
  get_filename_component(debugger_dir "${debugger_cmd}" DIRECTORY)
  file(TO_CMAKE_PATH "$ENV{PATH}" envpath)
  if(NOT debugger_dir IN_LIST envpath)
    set_property(TARGET target_runtime_paths APPEND
      PROPERTY runtime_path $<SHELL_PATH:${debugger_dir}>)
  endif()
else()
  if(APPLE)
    message(WARNING "lldb not found, you will not be able to have stack traces for problems")
  else()
    message(WARNING "gdb not found, you will not be able to have stack traces for problems")
  endif()
endif()

if(BUILD_TESTING)
  gaudi_add_executable(profile_Property
                      SOURCES tests/src/profile_Property.cpp
                      LINK GaudiKernel)

  # Build and register tests
  get_filename_component(package_name ${CMAKE_CURRENT_SOURCE_DIR} NAME)
  gaudi_add_executable(DirSearchPath_test
                      SOURCES tests/src/DirSearchPath_test.cpp
                      LINK GaudiKernel
                      TEST)

  gaudi_add_executable(PathResolver_test SOURCES tests/src/PathResolver_test.cpp
    LINK GaudiKernel TEST)
  set_property(TEST ${package_name}.PathResolver_test
    PROPERTY WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/tests)

  gaudi_add_executable(Parsers_test SOURCES tests/src/parsers.cpp
    LINK GaudiKernel TEST)

  gaudi_add_executable(Memory_test SOURCES tests/src/Memory_test.cpp
    LINK GaudiKernel TEST)

  gaudi_add_executable(test_GaudiHandle SOURCES tests/src/test_GaudiHandle.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(ContextSpecificPtrTest SOURCES tests/src/test_ContextSpecificPtr.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_StringKey SOURCES tests/src/test_StringKey.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_VectorMap SOURCES tests/src/test_VectorMap.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_PropertyHolder SOURCES tests/src/test_PropertyHolder.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_Property SOURCES tests/src/test_Property.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_EnumDeclaration SOURCES tests/src/test_EnumDeclaration.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_EnumRegistration SOURCES tests/src/test_EnumRegistration.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_DataObjID SOURCES tests/src/test_DataObjID.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_WeakPropertyRef SOURCES tests/src/test_WeakPropertyRef.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_StatusCode SOURCES tests/src/test_StatusCode.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_EventIDBase SOURCES tests/src/test_EventIDBase.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_EventIDRange SOURCES tests/src/test_EventIDRange.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_SystemTypeinfoName SOURCES tests/src/test_SystemTypeinfoName.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_SystemCmdLineArgs SOURCES tests/src/test_SystemCmdLineArgs.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_compose SOURCES tests/src/test_compose.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_reverse SOURCES tests/src/test_reverse.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_Counters SOURCES tests/src/CountersUnitTest.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_CounterArray SOURCES tests/src/CounterArrayUnitTest.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_CounterHistos SOURCES tests/src/CounterHistosUnitTest.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_CounterHistoArray SOURCES tests/src/CounterHistoArrayUnitTest.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_CounterHistoMap SOURCES tests/src/CounterHistoMapUnitTest.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_ProfileHistoSpeed SOURCES tests/src/ProfileHistoSpeedTest.cpp
    LINK GaudiKernel Boost::unit_test_framework ROOT::Hist TEST)

  gaudi_add_executable(test_GenericSink SOURCES tests/src/GenericSinkUnitTest.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_BaseSink SOURCES tests/src/BaseSinkUnitTest.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(AttribStringParser_test SOURCES tests/src/test_AttribStringParser.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_MonotonicArena SOURCES tests/src/test_MonotonicArena.cpp
    LINK GaudiKernel Boost::unit_test_framework)
  # This test defines its own operator new and delete, which conflicts with
  # the Leak and Address sanitizers
  target_compile_options(test_MonotonicArena PRIVATE -fno-sanitize=leak,address)
  target_link_options(test_MonotonicArena PRIVATE -fno-sanitize=leak,address)
  # On sanitizer builds, LD_PRELOAD is set ambiently (outside this checkout,
  # before ctest itself runs) for every test, but this binary isn't compiled
  # with ASan/LSan support (see above) -- preloading those runtimes into it
  # aborts immediately with "ASan runtime does not come first in initial
  # library list", not a real test failure. Registered manually here (instead
  # of via gaudi_add_executable's TEST keyword, which just runs the executable
  # directly), routed through strip_sanitizer_preload.sh to strip only
  # libasan.so/liblsan.so out of LD_PRELOAD: neither the ENVIRONMENT nor
  # ENVIRONMENT_MODIFICATION test property can remove individual entries from
  # an existing environment variable, only set/append/reset it wholesale,
  # which would also drop any other preload already present (e.g. on an
  # ALUBSAN build, libubsan.so must stay, since UBSan isn't disabled for this
  # test -- only leak/address are).
  add_test(NAME GaudiKernel.test_MonotonicArena
    COMMAND sh ${CMAKE_CURRENT_SOURCE_DIR}/tests/scripts/strip_sanitizer_preload.sh
        libasan.so liblsan.so -- $<TARGET_FILE:run> $<TARGET_FILE:test_MonotonicArena>)
  set_tests_properties(GaudiKernel.test_MonotonicArena PROPERTIES LABELS "${PROJECT_NAME};GaudiKernel")

  gaudi_add_executable(test_GaudiTimer SOURCES tests/src/test_GaudiTimer.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  gaudi_add_executable(test_HistoUtils SOURCES tests/src/RootHistogramUtilsUnitTest.cpp
    LINK GaudiKernel Boost::unit_test_framework ROOT::Hist TEST)

  gaudi_add_executable(test_HistogramStatsStability SOURCES tests/src/HistogramStatsStabilityUnitTest.cpp
    LINK GaudiKernel Boost::unit_test_framework TEST)

  foreach(test_case IN ITEMS 01 02 03 04)
    add_executable(test_StatusCodeFail_case${test_case} tests/src/test_StatusCode_fail.cxx)
    target_include_directories(test_StatusCodeFail_case${test_case} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(test_StatusCodeFail_case${test_case} PRIVATE Boost::headers)
    set_target_properties(test_StatusCodeFail_case${test_case} PROPERTIES EXCLUDE_FROM_ALL TRUE EXCLUDE_FROM_DEFAULT_BUILD TRUE)
    target_compile_definitions(test_StatusCodeFail_case${test_case} PRIVATE CASE${test_case})
    add_test(NAME ${package_name}.test_StatusCodeFail.case${test_case}
            COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target test_StatusCodeFail_case${test_case})
    set_property(TEST ${package_name}.test_StatusCodeFail.case${test_case} PROPERTY PASS_REGULAR_EXPRESSION "FAIL${test_case}")
    set_property(TEST ${package_name}.test_StatusCodeFail.case${test_case} PROPERTY RESOURCE_LOCK build-system)
  endforeach()

  # add compilation failure test for Gaudihistogram usage
  add_executable(test_CounterHistoFail tests/src/CounterHistos_fail.cpp)
  target_link_libraries(test_CounterHistoFail PRIVATE
    nlohmann_json::nlohmann_json
    cppgsl::cppgsl
    Boost::headers
    ROOT::Hist
    fmt::fmt
  )
  target_include_directories(test_CounterHistoFail PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/GaudiPluginService/include
  )
  # Disable colored diagnostics to avoid ANSI escape codes breaking regex match
  target_compile_options(test_CounterHistoFail PRIVATE
    $<$<CXX_COMPILER_ID:GNU>:-fdiagnostics-color=never>
    $<$<CXX_COMPILER_ID:Clang,AppleClang>:-fno-color-diagnostics>
  )
  set_target_properties(test_CounterHistoFail PROPERTIES EXCLUDE_FROM_ALL TRUE EXCLUDE_FROM_DEFAULT_BUILD TRUE)
  add_test(NAME GaudiKernel.test_CounterHistoFail COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target test_CounterHistoFail)
  set_property(TEST GaudiKernel.test_CounterHistoFail PROPERTY PASS_REGULAR_EXPRESSION "\\+\\+h2d\\[1\\.2\\]\; // ERROR: cannot fill a 2D histogram with a single index")
  set_property(TEST GaudiKernel.test_CounterHistoFail PROPERTY RESOURCE_LOCK build-system)

  gaudi_add_executable(GaudiKernel_catch2_tests
    SOURCES
      tests/src/CounterSerializationTest.cpp
      tests/src/MonitoringEntityUnitTest.cpp
      tests/src/test_EventContextFmt.cpp
      tests/src/test_PropertyFmt.cpp
      tests/src/test_finally.cpp
      tests/src/test_Guards.cpp
      tests/src/test_SmartIF.cpp
      tests/src/test_SmartRef.cpp
      tests/src/test_SerializeSTL.cpp
      tests/src/test_AnyDataObject.cpp
      tests/src/test_SynchronizedValue.cpp
      tests/src/test_GaudiTime.cpp
      tests/src/test_GaudiTiming.cpp
      tests/src/test_LockedHandle.cpp
    LINK
      GaudiKernel
      Catch2::Catch2WithMain
      nlohmann_json::nlohmann_json
      Boost::thread
    TEST
  )
  foreach(target IN ITEMS GaudiKernel_catch2_tests test_ProfileHistoSpeed test_CounterArray test_CounterHistoMap test_CounterHistos test_CounterHistoArray test_GenericSink)
    target_include_directories(${target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests/include)
  endforeach()

  gaudi_add_pytest(tests/pytest DEPENDS GaudiPluginService)

  gaudi_add_module(test_CustomFactory
    SOURCES tests/src/custom_factory.cpp
    LINK GaudiPluginService)

  file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/custom_factory_testdir)
  add_test(NAME ${package_name}.genconf_with_custom_factory
    COMMAND run $<TARGET_FILE:genconf>
            -o ${CMAKE_CURRENT_BINARY_DIR}/custom_factory_testdir
            -p CustomFactoryTest
            -i $<TARGET_FILE:test_CustomFactory>
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/custom_factory_testdir)
endif()

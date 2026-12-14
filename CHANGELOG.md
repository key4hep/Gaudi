# Changelog
All notable changes to this project will be documented in this file.

Project Coordinators: Marco Clemencic @clemenci, Charles Leggett @leggett, Frank Winklmeier @fwinkl

The format is based on [Keep a Changelog](http://keepachangelog.com/en/1.0.0/).


## [v41r1](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v41r1) - 2026-12-14
This release modernises the code base and builds (C++20/23, clang-format 22, SPDX
copyright headers, removal of the range-v3 dependency) and brings several new
features, including strict enum property declarations, configurable input handles
with concurrent RNG support in Gaudi::Functional, nested float vector properties,
RNTuple output for the generic NTuple writer, and the `gaudiexec`/`Gaudi.Exec`
tool imported from LHCb. DataHandles now use the EventContext, with backwards
compatibility preserved, and a number of concurrency, ownership and memory bugs
are fixed. Documentation and CI were also overhauled.

A special thanks to all the people that contributed to this release:
@alperezc,
@bstanisl,
@bvandijk,
@cburr,
@clemenci,
@fwinkl,
@graven,
@jcarcell,
@jonrob,
@jzhuo,
@mafila,
@sponce,
@thmadlen.

### Changed
- Replace old copyright notices with SPDX tags using only the first copyright year (gaudi/Gaudi!2166)
- Update to clang-format 22.1.8 and reformat the code base (gaudi/Gaudi#380, gaudi/Gaudi!2136)
- Use `std::views::zip` instead of `std::ranges::zip_view` for CUDA compatibility (gaudi/Gaudi!2165)
- Clean up GaudiMP, GaudiMonitor, Hive, CommonSvc, CoreSvc, Utils, Kernel, examples and PluginService by dropping Boost and dead code, merging headers into sources and adopting modern C++ constructs (gaudi/Gaudi!2060, gaudi/Gaudi!2065, gaudi/Gaudi!2067, gaudi/Gaudi!2068, gaudi/Gaudi!2069, gaudi/Gaudi!2070, gaudi/Gaudi!2075, gaudi/Gaudi!2080, gaudi/Gaudi!2086, gaudi/Gaudi!2087, gaudi/Gaudi!2088, gaudi/Gaudi!2089, gaudi/Gaudi!2098, gaudi/Gaudi!2100, gaudi/Gaudi!2105, gaudi/Gaudi!2115)
- Allow `DataObjectReadHandle<std::span<const T>>` to read compatible vectors and arrays without copying (gaudi/Gaudi!2131)
- Modernise the code base using C++20 features such as `std::span` and `requires` expressions (gaudi/Gaudi!2125)
- Suspend cling header parsing while `RootDataConnection` opens a ROOT file (gaudi/Gaudi!2134)
- Keep `DataHandles` using `EventContext` fully backwards compatible and move code to source files (gaudi/Gaudi!2153)
- Remove unneeded link dependencies and make header-only uses compile-only (gaudi/Gaudi!2151)
- Give internal linkage to helpers used only in one source file (gaudi/Gaudi!2152)
- Remove the unused and non-thread-safe incident handler timing from `IncidentSvc` (gaudi/Gaudi!2148)
- Make `DataObjectHandle`s use `EventContext` when accessing the transient event store (gaudi/Gaudi!1888)
- Replace deprecated `RVersion.h` include with `ROOT/RVersion.hxx` in `GenericNTupleWriter` (gaudi/Gaudi!2144)
- Remove the `range-v3` dependency (gaudi/Gaudi#364, gaudi/Gaudi!2055)
- Always use `std::filesystem` in `GaudiPluginService` (gaudi/Gaudi!2109)
- Remove obsolete workarounds for GCC versions older than 13 (gaudi/Gaudi!2110)
- Skip build and test jobs when changes only affect documentation (gaudi/Gaudi!2121)
- Build Doxygen and Sphinx documentation in a single tree without CMake (gaudi/Gaudi!2120)
- Align Doxygen and Sphinx documentation styling and add dark mode support (gaudi/Gaudi!2118)
- Remove duplicated API reference entry from the Developers Guide (gaudi/Gaudi!2116)
- Remove PHP and zip support for serving the Doxygen documentation (gaudi/Gaudi#430, gaudi/Gaudi!2113)
- Publish Doxygen documentation as SquashFS images served natively by EOSWEB (gaudi/Gaudi!2112)
- Rewrite the Gaudi developer guide with modern Gaudi features (gaudi/Gaudi!2064)
- Simplify the implementation of `ProcStats` (gaudi/Gaudi!2047)
- Strip redundant leading `.*` from `LineSkipper` regexps to avoid quadratic backtracking (gaudi/Gaudi!2061)
- Remove legacy unused allocator benchmark fixture (gaudi/Gaudi!2032)
- Drop unused example scripts from GaudiTestSuite and stop installing test scripts (gaudi/Gaudi!2050)

### Added
- Allow Gaudi properties to use C++ enums with enumerator names in job options and Python (gaudi/Gaudi!2149)
- Add `gaudiexec`, a replacement for `gaudirun.py` based on LHCb's `lbexec` (gaudi/Gaudi!2126)
- Support configurable input handles in `Gaudi::Functional`, including concurrent random-number generation (gaudi/Gaudi!2033)
- Allow custom component factories in `GaudiConfig2` discovery via `ConfigurablesDB` (gaudi/Gaudi!2122)
- Add `toyexp`, an example experiment with simulation, reconstruction and analysis using generic NTuple I/O (gaudi/Gaudi!2142)
- Handle algorithm suspension in existing auditors, including active-time reporting for asynchronous algorithms (gaudi/Gaudi!2145)
- Modernise the generic NTuple writer and add RNTuple output support (gaudi/Gaudi!1942)
- Add a Doxygen documentation page to the Sphinx website and remove legacy `web_helpers` (gaudi/Gaudi!2114)
- Document the Gaudi release process in the developer guide (gaudi/Gaudi!2053)
- Allow nested `std::vector<float>` properties for algorithms (gaudi/Gaudi!2071)

### Fixed
- Escape quotes in `DartMeasurement` names so CTest XML output is well-formed (gaudi/Gaudi!2172)
- Fix duplicated owner prefixes in `GaudiConfig2` private-tool handles that caused wrong tool settings to be used (gaudi/Gaudi!2150)
- Lock event-slot stores reached through `IRegistry::dataSvc()` in `HiveWhiteBoard` (gaudi/Gaudi#424, gaudi/Gaudi!2046)
- Remove unused `this` lambda capture in `DataHandleMixin::initialize` to fix a Clang warning (gaudi/Gaudi!2158)
- Make `EventWatchdogAlg` unblock `SIGQUIT` and fall back to `std::abort()` on timeout (gaudi/Gaudi#428, gaudi/Gaudi!2085)
- Restore `gDirectory` with `TDirectory::TContext` in `RootHistCnv` to avoid dangling pointers (gaudi/Gaudi!2107)
- Export the configured plugin install directory as default for downstream builds (gaudi/Gaudi#427, gaudi/Gaudi!2155)
- Fix intermittent CI failures in `CPUCrunchSvc` scaling, shared-working-directory tests and `test_reentalg` (gaudi/Gaudi!2156)
- Restore `IncidentSvc` dispatch state and preserve exception types when listeners throw (gaudi/Gaudi!2132)
- Include the component instance name when reporting job-option binding failures (gaudi/Gaudi!2104)
- Fix GCC 16 build issues with modules by adding a missing include and adjusting declarations (gaudi/Gaudi!2108)
- Fix `EvtStoreSvc::removePreLoadItem` to remove only the requested preloaded item (gaudi/Gaudi!2124)
- Fix `EvtStoreSvc` ownership handling, slot accounting and subtree path lookups (gaudi/Gaudi!2129)
- Fix a read-after-free in `THistSvc::finalize` when freeing shared histogram vectors (gaudi/Gaudi!2139)
- Fix stale histogram indices in `THistSvc` after removing an object (gaudi/Gaudi!2137)
- Return failure from `RndmGenSvc::initialize()` when no random engine is available (gaudi/Gaudi!2138)
- Fix inverted comparison and potential overflow in `CPUCrunchSvc` calibration (gaudi/Gaudi!2140)
- Disable Clang warnings in `genreflex` to suppress false positives (gaudi/Gaudi!2111)
- Fix a possible null pointer dereference in `AlgResourcePool` when algorithm creation fails (gaudi/Gaudi!2103)
- Increase the simple avalanche scheduler test timeout to 180 seconds (gaudi/Gaudi!2102)
- Declare the whiteboard output stream's writer dependency to fix a ROOT I/O race (gaudi/Gaudi!2082)
- Filter the `ROOT_OBJECT_AUTO_REGISTRATION=0` notice from test output comparisons (gaudi/Gaudi!2096)
- Drain remaining subprocess output after process exit in `GaudiTesting` (gaudi/Gaudi!2094)
- Stop submitting and drain pending events in `HiveSlimEventLoopMgr` after an event failure (gaudi/Gaudi!2081)
- Wait for `PeriodicAction` calls instead of racing fixed sleeps in the test (gaudi/Gaudi!2062)
- Update per-slot event status atomically in `AlgExecStateSvc` to prevent races (gaudi/Gaudi#422, gaudi/Gaudi!2049)
- Make `IODataManager` own connection entries and track duplicate-FID datasets by PFN (gaudi/Gaudi#411, gaudi/Gaudi!2063)
- Register the fallback `IOpaqueAddress` for never-written NTuples to fix a memory leak (gaudi/Gaudi#418, gaudi/Gaudi!2041)
- Avoid dangling references to default `EventContext` temporaries in `AuditorGuard` (gaudi/Gaudi#421, gaudi/Gaudi!2045)
- Run `AvalancheSchedulerSvc::dumpState()` on the scheduler thread to avoid data races (gaudi/Gaudi#425, gaudi/Gaudi!2059)
- Compute histogram statistics with a numerically stable algorithm (gaudi/Gaudi!2072)
- Notify `FileSvc` output listeners after all services have initialized (gaudi/Gaudi!2078)
- Make the `reference_path` pytest fixture always yield `None` or an absolute path (gaudi/Gaudi!2051)
- Avoid initialising ROOT in `genconf` to reduce start-up time (gaudi/Gaudi!2076)
- Add a pre-commit check for git merge conflict markers and remove existing ones (gaudi/Gaudi!2074)
- Increase the default fiber stack size to 16 MiB and make it configurable (gaudi/Gaudi!2044)
- Increase timeout and reduce CPUCruncher runtime in timeout-prone GaudiHive tests (gaudi/Gaudi!2054)
- Add missing `<mutex>` includes to `H2D.h`, `H3D.h` and `P1D.h` (gaudi/Gaudi!2066)


## [v41r0](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v41r0) - 2026-09-28
This is the first release of the 41 series. It modernises the build and development setup
(native Pixi/Conda environments, ARM CI, LCG_108c/LCG_110) and adds a number of new features,
including a disk buffer for NTuple writing, a generic ROOT ntuple reader, first-class vector
data-handle properties and native nlohmann JSON properties. It also includes several
backward-incompatible changes: the minimum supported Python version is now 3.12, plugins are
installed in a dedicated directory, and a number of long-deprecated APIs have been removed.
Concurrency handling and thread safety were improved across the framework, together with the
usual set of bug fixes.

A special thanks to all the people that contributed to this release:
@abarton,
@ahennequ,
@anmorris,
@bstanisl,
@cburr,
@chrjones,
@clemenci,
@elmsheus,
@fwinkl,
@graven,
@jcarcell,
@mafila,
@sponce,
@vponce,
Lev Simbiriatin.

### Changed
- Move plugins to a dedicated directory (gaudi/Gaudi!1928)
- Update required minimum Python version to 3.12 (gaudi/Gaudi#400, gaudi/Gaudi!2035)
- Remove IOptionsSvc::readOptions (gaudi/Gaudi#185, gaudi/Gaudi!2028)
- remove duplicated implementations of synchronized value (gaudi/Gaudi!2013)
- ci: run tests only once (gaudi/Gaudi!2034)
- Rework AsynchronousAlgorithm interaction with auditors, TimelineSvc (gaudi/Gaudi!2020)
- Avoid unnecessary lambda capture (gaudi/Gaudi!2027)
- ThreadInitTask: reference ThreadPoolSvc's tool array instead of copying it (gaudi/Gaudi!1974)
- Pin pre-commit hooks to SHA rather than tag name (gaudi/Gaudi!1992)
- Replace deprecated ROOT RVersion header (gaudi/Gaudi!2030)
- Update CI to LCG_108c/gcc15 and LCG_110/gcc15 (gaudi/Gaudi!2008)
- GaudiConfig2: optimize configurable merging (gaudi/Gaudi!2002)
- merge_confdb2_parts: detect duplicates and read inputs from file (gaudi/Gaudi#416, gaudi/Gaudi!1999)
- Reduce test_multithreaded_alg runtime (gaudi/Gaudi!2024)
- simplify and explain FiberManager (gaudi/Gaudi!1995)
- remove obsolete CUDAAsynchronousAlgHelper.cuh (gaudi/Gaudi!2012)
- GaudiConfig2: avoid loading same confdb2 file twice (gaudi/Gaudi!1994)
- Clean up cruncher algorithms (gaudi/Gaudi!2011)
- GaudiHive: remove obsolete CFHEP-114 test (gaudi/Gaudi!2004)
- Fail when there are no threads to run async algorithms (gaudi/Gaudi!1996)
- Remove unused properties and members of AvalancheSchedulerSvc (gaudi/Gaudi!1993)
- Remove deprecated ErrorMax property (gaudi/Gaudi!2000)
- Migrate all typedef typename declarations to using aliases (gaudi/Gaudi!1983)
- DataObjectHandle: make type verification debug-only and remove its data race (gaudi/Gaudi!1989)
- Use python -m pytest to find tests (gaudi/Gaudi!1969)
- Allow transparent key lookups in VectorMap (gaudi/Gaudi!1838)
- Remove unused startdir param from pytest_report_header hook (gaudi/Gaudi!1963)
- Small clean up and fixes (gaudi/Gaudi!1953)
- Remove deprecated `System::instructionsetLevel()` (gaudi/Gaudi#245, gaudi/Gaudi!1954)
- Remove code that was used only by GaudiAlg (gaudi/Gaudi#350, gaudi/Gaudi!1752)
- ToolHandle: make single-argument constructors explicit (gaudi/Gaudi!1938)
- GaudiFunctional: remove zip.h from details.h (gaudi/Gaudi!1947)
- Remove files that can not be imported because they need GaudiAlg (gaudi/Gaudi!1940)
- Statuscode: rule of zero (gaudi/Gaudi!1945)
- Revert workaround for test issue with LCG views containing Gaudi < 40.0 (gaudi/Gaudi#387, gaudi/Gaudi!1862)
- Make StatusCode::ignore return void (gaudi/Gaudi!1867)
- Remove GaudiFunctional/include/Gaudi/Functional/deprecated.h (gaudi/Gaudi!1939)
- CI: switch LCG view builds to LCG_109 (gaudi/Gaudi!1935)
- remove unused ITERATOR argument from Range (gaudi/Gaudi!1936)
- Remove duplicate std::string_view conversion operator (gaudi/Gaudi!1934)
- genconf: remove deprecated option --no-init (gaudi/Gaudi!1859)
- Moved run_gaudi to the only file using it : test_opts_export (gaudi/Gaudi!1924)
- Remove RootFileHandle::setupSSL since ROOT won't provide SSL API (gaudi/Gaudi!1933)
- GaudiFunctional: refactor handle plumbing (gaudi/Gaudi!1920)
- Cleaned up POOL related code (gaudi/Gaudi!1819)

### Added
- Add configuration to allow development using Pixi/Conda environments (gaudi/Gaudi!1955)
- Add NVTXAuditor providing instrumentation for Nvidia nsight profilers (gaudi/Gaudi!2021)
- Add ARM build to CI (gaudi/Gaudi!2039)
- Add exporting timeline to chrome trace format (gaudi/Gaudi!2042)
- Add note on AI tools to contribution guide (gaudi/Gaudi!2022)
- Add first-class vector data handle properties (gaudi/Gaudi!1961)
- Support using a disk buffer for ntuple writing (gaudi/Gaudi!2023)
- Add a ConcurrencyManager base class to control who can set concurrency flags (gaudi/Gaudi!1997)
- feat(Gaudi::NTuple::GenericReader): added algorithm for generic classes reading from ROOT files (gaudi/Gaudi!1964)
- Support nlohmann JSON as a native Gaudi property (gaudi/Gaudi!1988)
- Expose message levels as a Python IntEnum (gaudi/Gaudi!1973)
- Allow to set seeds to the random number generators through the Numbers interface (gaudi/Gaudi!1948)
- Algorithm: allow integer valued resource requirements (gaudi/Gaudi!1918)
- Add ability to use Gaudi::CUDA::Stream in synchronous algorithms (gaudi/Gaudi!1941)

### Fixed
- gaudi_add_pytest: resolve PRELOAD_SANITIZER_LIB to an absolute path (gaudi/Gaudi!1971)
- Fix Linux process time resolution (gaudi/Gaudi!2043)
- Fix sanitizer-build test setup issues (gaudi/Gaudi!1972)
- fix unused variable and sign compare warnings in GaudiCUDA (gaudi/Gaudi!2040)
- Fix ref file generation of new tests (gaudi/Gaudi!2031)
- Ensure install paths are relative (gaudi/Gaudi#395, gaudi/Gaudi!2026)
- Increase test_multithreaded_alg timeout (gaudi/Gaudi!2037)
- Fix flaky current time test (gaudi/Gaudi!2038)
- Find zstd by hand because LCG views prevent use of pkg-config (gaudi/Gaudi!2036)
- Fix floating-point comparison warnings introduced by the `-Wfloat-equal` compiler flag. (gaudi/Gaudi!1984)
- Include <thread> in FiberManager.h (gaudi/Gaudi!2029)
- Work-around for a bug in the CLHEP Ranlux engine (gaudi/Gaudi!2018)
- Simplify `test_cf_bug` reference block (gaudi/Gaudi!2025)
- Tolerate timing jitter in `test_event_timeout_mt` (gaudi/Gaudi!2009)
- Enable root thread safety on application startup (gaudi/Gaudi!2017)
- gaudi_add_pytest: disable leak detection during test collection only (gaudi/Gaudi!1970)
- Remove absolute rt path (gaudi/Gaudi!1985)
- EvtStoreSvc: Fix race condition on onlyThisID by giving one to each partition (gaudi/Gaudi!1990)
- Skip timing-sensitive tests under sanitizer instrumentation (gaudi/Gaudi#410, gaudi/Gaudi!1980)
- GaudiKernel: Fix clang23 compilation problem (gaudi/Gaudi!1991)
- Fix test_iDataSvc leaking 5 DataObjects never registered in the TES (gaudi/Gaudi#404, gaudi/Gaudi!1986)
- Emit incidents for FileSvc output files (gaudi/Gaudi!1978)
- RootCnv: guard basket size before multiplication (gaudi/Gaudi#408, gaudi/Gaudi!1979)
- Fix GaudiConfig2 handle array option values (gaudi/Gaudi!1975)
- Set DYLD_LIBRARY_PATH for Mac builds to find libGaudiPluginService.dylib (gaudi/Gaudi!1932)
- fix: add dependency of GaudiKernel/pytest on GaudiPluginService (gaudi/Gaudi#401, gaudi/Gaudi!1968)
- PluginServiceV2: look first in GAUDI_PLUGIN_PATH to avoid double loading in the plugin service (gaudi/Gaudi!1951)
- Fix EvtStoreSvc's unregisterObject and implement objectLeaves() (gaudi/Gaudi!1949)
- Fix a leak in the ConversionSvc when running genconf (gaudi/Gaudi!1899)
- Fixed wrong behavior of GenericNTupleWriter when using concurrently several files (gaudi/Gaudi!1957)
- Fix unity builds on Mac (gaudi/Gaudi!1950)
- fix: resolve ps to an absolute path in kill_tree (gaudi/Gaudi!1944)
- Remove include TSSLSocket.h (gaudi/Gaudi!1937)


## [v40r6](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v40r6) - 2026-09-08
This release focuses on improvements to NTuple writing performance and ROOT thread safety.
A key feature is the optional disk buffer for ntuple writing, which can significantly reduce
memory usage for jobs with many wide ntuples.

A special thanks to all the people that contributed to this release:
@ahennequ,
@cburr,
@clemenci,
@graven.

### Added
- Support using a disk buffer for ntuple writing (gaudi/Gaudi!2010)
  - New `Gaudi::NTuple::DiskBuffer` class for spilling ntuple rows to disk during a job
  - Configurable via NTupleSvc properties: `DiskBuffer`, `DiskBufferDirectory`, `DiskBufferCompression`, `DiskBufferBlockSize`
  - Optional zstd compression for buffered rows
  - Can significantly reduce memory usage for wide ntuples

### Fixed
- Enable root thread safety on application startup (gaudi/Gaudi!2014)
- Emit incidents for FileSvc output files (gaudi/Gaudi!2005)


## [v40r5](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v40r5) - 2026-07-21
This is a minor bugfix release that includes some of backward compatible changes needed by LHCb.

A special thanks to all the people that contributed to this release:
@ahennequ,
@clemenci,
@sponce.

### Added
- Allow to seed seeds to the random number generators through the Numbers interface (gaudi/Gaudi!1960)

### Fixed
- Fix EvtStoreSvc's unregisterObject and implement objectLeaves() (gaudi/Gaudi!1952)
- Fixed wrong behavior of GenericNTupleWriter when using concurrently several files (gaudi/Gaudi!1958)
- Small clean up and fixes (gaudi/Gaudi!1959)


## [v40r4](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v40r4) - 2026-05-15
This release brings a mix of modernisation, improvements to the build and test infrastructure,
and a large number of bug fixes. Notable changes include the migration of CMake configuration tests
to gitlab-ci, better Conda support, and the drop of support for legacy algorithms in Gaudi::Functional.

A special thanks to all the people that contributed to this release:
@ahennequ,
@cburr,
@clemenci,
@fwinkl,
@graven,
@jcarcell,
@pmunozpa,
@sponce,
@thmadlen.

### Changed
- Migrate tests of CMake configuration to gitlab-ci jobs (gaudi/Gaudi!1926)
- Gaudi::Functional: drop support for legacy algorithms (except for Consumer,FilterPredicate,{Merging,Multi,}Transformer) , simplify and streamline implementation (gaudi/Gaudi!1916)
- Prevent usage of operator++ for "complex" counters (gaudi/Gaudi!1906)
- Move msgLevel into CommonMessagingBase class. (gaudi/Gaudi!1909)
- Dropped m_optional in DataObjectHandleBase as it is not used in practice (gaudi/Gaudi!1903)
- Bump version to 40.4 (gaudi/Gaudi!1894)

### Added
- Better Conda support: plugin path discovery relative to `GaudiPluginService` (gaudi/Gaudi!1925)
- Log k4FWCore commit in CI (gaudi/Gaudi!1927)
- Add support for CMAKE_UNITY_BUILD (gaudi/Gaudi!1887)
- GaudiConfig2: cache name lookup in Property getter (gaudi/Gaudi!1912)
- Iterating graph dumping tools in AvalancheSchedulerSvc and HiveDataBroker (gaudi/Gaudi!1847)
- CUDA: allow overriding CUDA C++ standard (gaudi/Gaudi!1900)
- Add interruptible to some jobs to cancel old pipelines (gaudi/Gaudi!1897)

### Fixed
- Minor fixes to GaudiToolbox.cmake (gaudi/Gaudi!1929)
- Improve use of plugins path (gaudi/Gaudi!1886)
- Fix a data race in the BaseSink unit test (gaudi/Gaudi!1919)
- Remove #include TWebFile, removed in ROOT (gaudi/Gaudi#394, gaudi/Gaudi!1921)
- Fix data races in MessageSvc and InertMessageSvc (gaudi/Gaudi!1915)
- more modern implementation of SynchronizedValue (gaudi/Gaudi!1917)
- Avoid a double unordered_map lookup in EventSlot.h (gaudi/Gaudi!1914)
- Make comparison of uuids case insensitive as it should be (gaudi/Gaudi!1911)
- Fix undefined behavior in StaticHistogram.h (gaudi/Gaudi!1910)
- Handle properly directories in Ntuple::Writer (gaudi/Gaudi!1907)
- Fix pointer to address of popped object (gaudi/Gaudi!1904)
- Make gaudiComponentHelp.py -n work again with python3 (gaudi/Gaudi!1908)
- fix: Remove std::_Bit_reference from GaudiPython dictionary selection (gaudi/Gaudi!1901)
- Fix a few leaks obtained with the Leak sanitizer (gaudi/Gaudi!1896)
- Fix leak in THistSvc.cpp (gaudi/Gaudi!1898)


## [v40r3](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v40r3) - 2026-02-12
Only a few bugfixes and some minor improvements for this release.

A special thanks to all the people that contributed to this release:
@alperezc,
@bstanisl,
@cburr,
@fwinkl,
@jcarcell,
@rmatev,
@sponce.

### Changed
- Improve dumping of job options and clean `ConfigurableAlgorithm` slots (gaudi/Gaudi!1881)
- MultiStoreSvc and related interfaces/algorithms dropped (gaudi/Gaudi!1880)

### Added
- Add `assert_objects_equal` for comparing JSON-like objects (gaudi/Gaudi!1882)
- Added a `SimpleWriter` class in `NTuple/Writer.h` (gaudi/Gaudi!1860)
- Add a workflow for building k4FWCore in CI (gaudi/Gaudi!1889)

### Fixed
- macOS libc++ compatibility (gaudi/Gaudi!1884)
- use type traits instead of function pointers in `Extremum` (gaudi/Gaudi!1875)
- Do not create output file if not connected (gaudi/Gaudi#388, gaudi/Gaudi!1892)
- Disable GCC colored diagnostics in `test_CounterHistoFail` (gaudi/Gaudi!1874)
- macOS core system support (gaudi/Gaudi!1883)
- Do not install `__pycache__` folders (gaudi/Gaudi!1891)
- Remove `-DCMAKE_C_COMPILER_LAUNCHER` from the CI options (gaudi/Gaudi!1890)
- Make CUDA dependency non-public (gaudi/Gaudi!1879)
- Disable colored tracebacks in `test_import_py_err` for Python 3.14+ (gaudi/Gaudi!1873)
- Replace deprecated `sprintf` with `snprintf` (gaudi/Gaudi!1870)
- Add fmt 11+ compatibility to PropertyFmt.h (gaudi/Gaudi#345, gaudi/Gaudi!1871)
- use bash instead of sh for generated env scripts (gaudi/Gaudi!1877)
- `GaudiConfig2`: fix conversion to option value in `DataHandleSemantics` (gaudi/Gaudi#389, gaudi/Gaudi!1869)


## [v40r2](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v40r2) - 2025-12-18
This is a minor release with a few fixes and improvements, mostly meant as a checkpoint
before the end of the year.

It's a backward compatible release with a few caveats:
- the drop of the `genconf` generated `__init__.py` is fixing an inconsistency left after gaudi/Gaudi!1607
  (from [v39r0](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v39r0)), but it may have interferences
  if there are other versions of Gaudi in the `PYTHONPATH`
- the change of the default format for messages may affect users relying on the old format

A special thanks to all the people that contributed to this release:
@bstanisl,
@clemenci,
@fwinkl,
@graven,
@jcarcell,
@mafila,
@sponce.

### Changed
- Constrain `Property` member functions (gaudi/Gaudi!1864)
- `GaudiTesting`: cleanup preprocessor patterns (gaudi/Gaudi#166, gaudi/Gaudi!1853)
- `Message`: add extra space before message level (gaudi/Gaudi#166, gaudi/Gaudi!1852)
- `genconf`: stop generating and installing `__init__.py` (gaudi/Gaudi!1858)
- Improvements to `BranchWrapper` and add documentation to `FileSvc` (gaudi/Gaudi!1837)
- Use the default of shelve (sqlite3 since Python 3.13) when possible for merge_confdb2_parts (gaudi/Gaudi#368, gaudi/Gaudi!1832)
- Bump pre-commit-hooks repo to remove deprecation warning (gaudi/Gaudi!1845)
- Extract parsers into `GaudiCommonParsers` object (gaudi/Gaudi!1840)
- Refactor Grammars (gaudi/Gaudi!1839)
- `GaudiToolbox`: add `Ninja` JOB POOL (gaudi/Gaudi#153, gaudi/Gaudi!1834)

### Added
- `CI`: add CUDA build (gaudi/Gaudi#374, gaudi/Gaudi!1801)
- `GaudiConfig2`: add `DataHandle` semantics (gaudi/Gaudi#308, gaudi/Gaudi!1856)
- `ConfDB2`: add support for `CONFIGURABLE_DB_IGNORE` and cleanup (gaudi/Gaudi!1855)
- `GaudiTestSuite`: add test for `ToolSvc.CheckedNamedToolsConfigured` (gaudi/Gaudi#260, gaudi/Gaudi!1849)
- `Parsers`: support string map properties with heterogenous lookup (gaudi/Gaudi!1841)
- `GaudiCUDA`: fix `nullptr` dereference, set `GAUDI_USE_CUDA` option for `CMake` config (gaudi/Gaudi!1846)

### Fixed
- Fixed `operator+` related to `Property` (gaudi/Gaudi!1863)
- Fixed string representation in option files (json in particular) (gaudi/Gaudi!1865)
- Delete an unused executable: `makeThesis` (gaudi/Gaudi!1857)
- `test_event_timeout_abort`: remove check on stack trace format (gaudi/Gaudi!1851)
- `GaudiKernel`: initialize cpuid output for other platforms (gaudi/Gaudi#168, gaudi/Gaudi!1848)
- remove modules and references to options related to profiling (gaudi/Gaudi!1844)


## [v40r1](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v40r1) - 2025-10-28
This is a minor release with a number of fixes and improvements, but also
cleanups, new features and the deprecation of some APIs.

Apart from some occasional compile time warning or change in the standard
output, this release is backward compatible, possibly with the only exception of
a change in `ServiceLocatorHelper` that was meant to be applied in
[v40r0](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v40r0) (gaudi/Gaudi!1800).

A special thank to all the people that contributed to this release:
@fwinkl,
@graven,
@jcarcell,
@jonrob,
@sailer,
@sponce.

### Changed
- Drop support for ROOT<6.20 (gaudi/Gaudi!1831)
- Port `CppUnit` tests to `Catch2` and improve `Catch2` support (gaudi/Gaudi#377, gaudi/Gaudi!1827)
- Refactor `Time` and `TimeSpan` for modern C++ and add includes (gaudi/Gaudi!1826)
- Deprecate direct access to `queryInterface` (gaudi/Gaudi#371, gaudi/Gaudi!1823)
- Migrate to `std::format` where possible (gaudi/Gaudi!1804)
- Avoid non conventional file extensions (gaudi/Gaudi!1825)
- Add an `AllowedPublicTools` property to the ToolSvc (gaudi/Gaudi!1820)
- Bump version to 40.1 (gaudi/Gaudi!1813)
- Prefer `std::ranges` over ranges-v3 (gaudi/Gaudi!1817)
- `[Hash]Map`: move stream operators from SerializeSTL (gaudi/Gaudi!1810)
- `AlgResourcePool`: remove usage of SmartIF for algorithms (gaudi/Gaudi#154, gaudi/Gaudi!1793)
- Require cmake >=3.29 and switch view builds to LCG_107 (gaudi/Gaudi#321, gaudi/Gaudi!1806)
- Some simplifications of `Gaudi::Functional::details` (gaudi/Gaudi!1805)
- Prefer C++20 + fmt + string_view over `boost::algorithm` (gaudi/Gaudi!1803)
- Remove Windows support from code base (gaudi/Gaudi#365, gaudi/Gaudi!1794)
- `GaudiConfig2`: raise exception if custom semantics cannot be found (gaudi/Gaudi#125, gaudi/Gaudi!1796)
- `StringKey`: modernize code and add heterogeneous lookups (gaudi/Gaudi#372, gaudi/Gaudi!1788)
- `System`: deprecate instructionsetLevel (gaudi/Gaudi#167, gaudi/Gaudi!1791)
- Remove support for Range-v3 < 0.9 (gaudi/Gaudi#363, gaudi/Gaudi!1790)
- `MsgCounter`: remove constructor from int (gaudi/Gaudi#242, gaudi/Gaudi!1792)
- Factorized out creation of graphs from `AvalancheScheduler` and reused it to dump data dependencies in `HiveDataBroker` (gaudi/Gaudi!1779)

### Added
- `ContextSpecificData`: add dereference operators (gaudi/Gaudi!1829)
- `Property`: add support for standard <format> library (gaudi/Gaudi!1807)
- `PeriodicAction`: add option for maximum number of repetitions (gaudi/Gaudi!1815)
- `GaudiConfig2`: add merge semantics for maps (gaudi/Gaudi!1783)
- `Algorithm`: release tools in finalize (gaudi/Gaudi#23, gaudi/Gaudi!1799)
- Add `KeyedContainer::insert` methods accepting `std::unique_ptr` (gaudi/Gaudi!1812)
- Implement a `replace_all` function not to pull Boost in a header (gaudi/Gaudi!1768)

### Fixed
- `RndmGenSvc`: Add mutex locks around the underlying `CLHEP::HepRandomEngine` for thread safety (gaudi/Gaudi!1824)
- More paranoid error checking in `IFileAccess::read` (gaudi/Gaudi!1835)
- `IToolSvc`: replace C-style cast with `Gaudi::Cast` (gaudi/Gaudi!1830)
- Fixed behavior of Streamers of ROOT in case EnableThreadSafety is activated (gaudi/Gaudi!1833)
- Fixes for cppcheck 2.18 (gaudi/Gaudi!1828)
- Add support for restarting when using `--gdb` (gaudi/Gaudi!1822)
- Fix compiler warnings related to `extern "C"` (gaudi/Gaudi!1778)
- Fix clang warning about unused variable (gaudi/Gaudi!1821)
- Update external dependencies documentation and remove unused profiling utilities (gaudi/Gaudi#315, gaudi/Gaudi!1816)
- `ServiceLocatorHelper`: remove methods retrieving bare service pointers (gaudi/Gaudi!1800)
- `PeriodicAction`: protect against zero duration (gaudi/Gaudi!1818)
- `GaudiToolbox`: do not install test executables (gaudi/Gaudi#244, gaudi/Gaudi!1797)
- `PeriodicAction`: use `steady_clock` (gaudi/Gaudi!1814)
- Add `#pragma once` to headers that do not have it (gaudi/Gaudi!1811)
- `HiveDataBroker` should take extra{Out,In}putDeps into account (gaudi/Gaudi!1808)
- `GaudiDependencies`: remove Boost::system, since that is header-only since 1.69 (gaudi/Gaudi!1809)
- Disable stacktrace in event timeout test (gaudi/Gaudi#349, gaudi/Gaudi!1798)
- Const correct usage of `DataObjectHandle<T>::get` (gaudi/Gaudi!1802)
- `DataSvc`: rename InhibitPathes to InhibitPaths (gaudi/Gaudi#234, gaudi/Gaudi!1789)
- CI: limit ctest load (gaudi/Gaudi!1795)
- Use dbm.gnu with Python >= 3.13 (gaudi/Gaudi#368, gaudi/Gaudi!1777)
- `GaudiExeTest`: flag test_stdout as skipped if there's no reference (gaudi/Gaudi!1780)
- Add `CMAKE_CROSSCOMPILING_EMULATOR` to the invocation of pytest (gaudi/Gaudi!1784)
- Fix ambiguity when comparing SmartRef<T> to T* (gaudi/Gaudi!1786)
- `IAuditor`: define static strings in implementation (gaudi/Gaudi!1785)
- Improve `SmartRef` comparison to pointers (gaudi/Gaudi!1776)
- `IAuditor`: replace constexpr string with const (gaudi/Gaudi!1781)


## [v40r0](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v40r0) - 2025-07-03
After a long time in the works, we are excited to announce a new major release
of Gaudi.

As often it is the case in Gaudi, this means that, rather than major changes,
there are a number of backward incompatible changes, but, in general, they are
removal of long deprecated code. A couple of notable exceptions are the
refactoring of `IAlgExecStateSvc` and `Auditor`, which could not be added
preserving backward compatibility.

A few notable features we removed are:
- compatibility with Gaudi v20 API
- the GaudiProfiling subdirectory
- Python2 support remnants
- support from QMTest test configuration files

We improved `AlgExecStateSvc`, `Auditor`, `GaudiConfig2`, `SmartIF`, histogram
counters and more, and fixed a large number of bugs.

We also fixed the build with gcc 14 and gcc 15 (with C++23 enabled).

The list of changes is long and I want to warmly thank all the people that made
this release possible:
@cburr,
@fwinkl,
@graven,
@jcarcell,
@jonrob,
@leggett,
@smh,
@sponce,
@ssnyder,
@staider,
@turra.

### Changed
- Replace include guards with `#pragma once` (gaudi/Gaudi!1747)
- Refactoring of `(I)AlgExecStateSvc` to hide internal types and optimize implementation (gaudi/Gaudi!1762)
- Update Avogardro, Plank, Boltzmann and e_SI to conform to CLHEP-2.4.4.0 (gaudi/Gaudi!1173)
- `Algorithm`+`AlgTool`+`Service`: remove deprecated service methods (gaudi/Gaudi!1765)
- Drop backward compatibilty with Gaudi v20 (gaudi/Gaudi!1764)
- Set `ENV_PROJECT_BINARY_DIR` instead of `ENV_CMAKE_BINARY_DIR` (gaudi/Gaudi!1763)
- `Property`: deprecate anonymous properties (gaudi/Gaudi#360, gaudi/Gaudi!1756)
- Remove `GaudiProfiling` (gaudi/Gaudi#358, gaudi/Gaudi!1751)
- Remove last usages of detected idiom (replace with requires) (gaudi/Gaudi!1739)
- Remove deprecated Audit properties (gaudi/Gaudi!1757)
- Modernized and evolved `Auditor`s (gaudi/Gaudi!1724)
- Cleanup remaining Python2 support (gaudi/Gaudi#145, gaudi/Gaudi!1761)
- Remove backward compatible alias `GaudiExamples` (gaudi/Gaudi#293, gaudi/Gaudi!1632)
- Remove deprecated `service_i` methods (gaudi/Gaudi!1758)
- Drop `QMTest` support (gaudi/Gaudi#333, gaudi/Gaudi!1671)
- Remove deprecated `Gaudi/Chrono/ChronoIO.h` (gaudi/Gaudi!1709, gaudi/Gaudi!1710)
- `GaudiHandle`: remove unused `setDefaultType[AndName]` methods (gaudi/Gaudi!1731)
- Remove deprecated old parsers headers (gaudi/Gaudi#339, gaudi/Gaudi!1712)
- Quiet the `EventLoopMgr` (gaudi/Gaudi!993)
- Cleaned up `Auditor` interface, removing deprecated methods (gaudi/Gaudi!1723)
- `SubprocessBaseTest`: limit recorded environment variables (gaudi/Gaudi!1722)

### Added
- `Gaudi::Histograming::Sink::Root`: use IFileSvc if possible (gaudi/Gaudi!1774)
- Add compression algorithm option to `FileSvc` configuration (gaudi/Gaudi!1677)
- Add support for `SmartIF` templated with a concrete type (gaudi/Gaudi#344, gaudi/Gaudi#20, gaudi/Gaudi!1766)
- Always search in `GAUDI_PLUGIN_PATH` before `LD_LIBRARY_PATH` (gaudi/Gaudi!1733)
- Add `FindCppcheck.cmake` module and configuration (gaudi/Gaudi!1755)
- Add information like the version to the Gaudi python module (gaudi/Gaudi!1740)
- `GaudiConfig2`: add component handle semantics (gaudi/Gaudi!1734)
- Added helper class `HistogramMap` allowing to declare maps of Histograms (gaudi/Gaudi!1728)
- Add a new `TimelineEvent.h` not to pull chrono in Algorithm.h (gaudi/Gaudi!1721)
- `GaudiHandleArray`: implement index method (gaudi/Gaudi!1735)

### Fixed
- Remove useless comments (gaudi/Gaudi!1749)
- Avoid defining a new type every time `getDefaultProperty` is called (gaudi/Gaudi!1772)
- Avoid duplicated work in `_getAllOpts_old` (gaudi/Gaudi!1771)
- Fix `compareRootHistos.py` Python3 compatibility (gaudi/Gaudi!1769)
- Fixed memory leak in `EventCollectionSelector`, reported by lsan compilation (gaudi/Gaudi!1767)
- Fix configuration problem for multiply-nested tools. (gaudi/Gaudi!1759)
- Make `DataObject` refcount atomic. (gaudi/Gaudi!1760)
- `StaticHistogram`: return labels by const-ref (cppcheck) (gaudi/Gaudi!1754)
- Fix Cppcheck defects (gaudi/Gaudi!1753)
- Remove use of `aligned_storage` from `Gaudi::Interface::Bind::Box` (gaudi/Gaudi!1742)
- `IAlgManager`: minor interface cleanup (gaudi/Gaudi!1746)
- Remove `root_map_dump.py` and a couple of Win32 batch scripts (gaudi/Gaudi!1750)
- `AlgorithmManager`: store algorithm name as string copy (gaudi/Gaudi!1744)
- `Sequence`: do not call release on sub-algorithms (gaudi/Gaudi!1745)
- Update check on LCG version to skip test_heapchecker (gaudi/Gaudi!1743)
- Fix compilation errors with gcc 15.1 and C++23 in `ScalarTransformer.h` (gaudi/Gaudi#361, gaudi/Gaudi!1741)
- `GaudiConfig2`: use dedicated `Property` type for `DefaultSemantics` test (gaudi/Gaudi!1748)
- Fix implementation of `formatName` (gaudi/Gaudi#362, gaudi/Gaudi!1738)
- `Histograming/Sink/Utils.h`: Fix machine precision issues for histograms with both positive and negative entries (gaudi/Gaudi!1732)
- `IoComponentEntry`: code cleanup (gaudi/Gaudi#26, gaudi/Gaudi!1730)
- Improve the error message when passing a wrong value for a property (gaudi/Gaudi!1729)
- Prefer concepts / requires clauses over SFINAE (gaudi/Gaudi!1726)
- `GaudiHandle`: forbid setting attributes (gaudi/Gaudi!1736)
- Add missing include (needed with gcc14) (gaudi/Gaudi!1737)
- Add a few headers that are being used but not included (gaudi/Gaudi!1720)
- Correctly set `Gaudi_VERSION` when building as a subproject (gaudi/Gaudi!1718)
- Drop request for ROOTHist component of ROOT (gaudi/Gaudi#359, gaudi/Gaudi!1727)


## [v39r4](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v39r4) - 2025-03-20
Another minor release to pick up some bug fixes and minor improvements in preparation
for 2025 data taking (for LHCb).

A special thanks to all the people that contributed to this release:
@fwinkl,
@graven,
@jcarcell,
@jonrob,
@sponce,
@staider.

### Changed
- Replace SFINAE with concepts / requires clauses (gaudi/Gaudi!1714)
- Remove checks for a version of the C++ standard lower than 20 (gaudi/Gaudi!1707)
- Histograming/Sink/Utils.h: Truncate histogram name as required during printout (gaudi/Gaudi!1704)
- Clean up a few headers, remove unused headers, add headers that are used (gaudi/Gaudi!1706)
- DataObjID: on-demand lookup of className (gaudi/Gaudi!1700)
- Remove the deprecated put with a raw pointer in DataObjectHandle.h (gaudi/Gaudi!1701)

### Fixed
- Fixed unused argument warning in local_valgrind on ARM (gaudi/Gaudi!1716)
- Allow concrete services to be used in ServiceHandle<T> (gaudi/Gaudi#344, gaudi/Gaudi!1715)
- Define BOOST_ALLOW_DEPRECATED_HEADERS when including qi.hpp (gaudi/Gaudi!1705)
- Fix CI warnings for builds without AIDA (gaudi/Gaudi#357, gaudi/Gaudi!1708)
- Fix test name when gaudi_add_pytest is passed a test file (gaudi/Gaudi#354, gaudi/Gaudi!1713)
- fix spelling of PREFETCH (gaudi/Gaudi!1711)
- Fix Histogram Summaries Parsing to Remove Empty Lines (gaudi/Gaudi!1703)
- GaudiTestSuite: fix missing definition of static member (gaudi/Gaudi!1699)


## [v39r3](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v39r3) - 2025-02-21
This is a minor release meant to pick up a few fixes and, in particular, small improvements on
the pytest helpers that are required by LHCb to start migrating from QMTest to pytest.

A special thanks to all the people that contributed to this release:
@jcarcell,
@jonrob,
@sponce,
@staider.

### Changed
- Remove the deprecated PropertyMgr (gaudi/Gaudi!1693)

### Added
- Add the `gaudi-test-run` script to run just the job from a pytest/GaudiExeTest test class (gaudi/Gaudi#332, gaudi/Gaudi!1690)
- Add support for switching between `FIXTURES_REQUIRED` and `DEPENDS` in pytest (gaudi/Gaudi#330, gaudi/Gaudi!1692)

### Fixed
- Fixed support for tuples and containers in Properties (gaudi/Gaudi!1696)
- Fix bin value determination when computing stats for int type histograms (gaudi/Gaudi!1688)
- Add code tags for stdout/stderr and correctly escape diff blocks (gaudi/Gaudi!1694)
- Prevent pytes` to hang on large stdout (gaudi/Gaudi!1695)
- Modify `test_issue_213` to test what it is supposed to test (gaudi/Gaudi!1691)
- Remove two unused includes (gaudi/Gaudi!1689)
- `FiberManager`: Remove unused lambda capture (gaudi/Gaudi!1687)


## [v39r2](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v39r2) - 2024-12-19
This is a minor update just to wrap up 2024. We have some clean up, but mostly
bug fixes.

A special thanks to all the people that contributed to this release:
@bstanisl,
@dabacher,
@fwinkl,
@jcarcell,
@jonrob,
@sailer,
@sponce.

### Changed
- New AsynchronousAlgorithms API (gaudi/Gaudi!1680)
- Histograming/Sink/Utils.h: Use double as type for internal histogram stats calculations (gaudi/Gaudi!1682)
- THistSvc: abort job in case file size is too large (gaudi/Gaudi!1681)
- CompressionSetting: replace deprecated and removed enums (gaudi/Gaudi!1678)

### Added
- Add parser for `std::map<std::string, std::pair<int, int>>` properties (!1676)

### Fixed
- `Histograming/Sink/Utils.h`: Fix calculation of stats for (profile) histograms (gaudi/Gaudi#351, gaudi/Gaudi!1684)
- Cleanup headers and imports (gaudi/Gaudi!1645)
- Fixed ROOT Sink for Profile histograms 1D (gaudi/Gaudi#347, gaudi/Gaudi!1675)
- Improve pytest coverage report modules selection (gaudi/Gaudi!1679)
- Polishing of GaudiHistoArray and its test based on #346 (gaudi/Gaudi#346, gaudi/Gaudi!1674)
- Fixes for various cppcheck defects (gaudi/Gaudi!1670, gaudi/Gaudi!1672, gaudi/Gaudi!1673)
- Fix potential overflow in sscanf usage (gaudi/Gaudi!1669)
- SmartDataObjectPtr: fix assignment operator (gaudi/Gaudi!1668)


## [v39r1](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v39r1) - 2024-10-31
Today we have a minor release collecting a number of bugfixes and improvements.
In particular there are several fixes and usability improvements for
`Accumulators::Histogram` (gaudi/Gaudi!1643, gaudi/Gaudi!1639, gaudi/Gaudi!1646,
gaudi/Gaudi!1641, gaudi/Gaudi!1652, gaudi/Gaudi!1651) and in the new `pytest`
based tests (gaudi/Gaudi!1631, gaudi/Gaudi!1659, gaudi/Gaudi!1644, gaudi/Gaudi!1660).

We have a couple of important changes worth mentioning:
- an improvement that was added to [v38r1p1](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v39r0) (gaudi/Gaudi!1648)
- a fix for the new asynchronous algorithms (gaudi/Gaudi!1653)

Please, note that a few old (deprecated) APIs noe issue deprecation warnings and
will be removes in v40r0 (gaudi/Gaudi!1637).

A special thanks to all the people that contributed to this release:
@bstanisl,
@dmagdali,
@fwinkl,
@jonrob,
@rquaglia,
@sponce,
@staider,
@jcarcell.

### Changed
- Improved usability of HistogramArray (lhcb/Lbcom#12, gaudi/Gaudi!1643)
- Print more informations about histograms in the MessageSvc (gaudi/Gaudi!1639)
- Deprecate obsolete ISvcLocator APIs (Gaudi < v22) (gaudi/Gaudi!1637)
- Use pytest_runtest_logreport instead of pytest_runtest_makereport (gaudi/Gaudi!1631)
- Make NTupleName a property of the NTupleWriter (gaudi/Gaudi!1650)
- Improvements to pytest helpers (gaudi/Gaudi!1659)
- Remove compatibility with Python 2 in genconf.cpp (gaudi/Gaudi!1642)
- Convert existing pytest tests using run_gaudi to GaudiExeTest (gaudi/Gaudi#335, gaudi/Gaudi!1644)

### Added
- Add default 'count messages' test in GaudiExeTest (gaudi/Gaudi!1660)
- Port changes in v38r1-patches to master (gaudi/Gaudi!1655)
  - Add `NTupleSvc.BasketSize` property and forward in RCWNTupleCnv Branch creation (gaudi/Gaudi!1648)
- Expose buffer type via histogram (gaudi/Gaudi!1646)
- Expose axis in the new Histogram API (gaudi/Gaudi!1641)
- Added testing for std::optional functionality of Gaudi::NamedRange (gaudi/Gaudi#340, gaudi/Gaudi!1640)

### Fixed
- Restore fix for #233 (gaudi/Gaudi!1665)
- Fix handling of env variables in options arguments (gaudi/Gaudi#343, gaudi/Gaudi!1661)
- Fixed definition of StaticWeightedProfileHistogram. The InputTransform was not correct (gaudi/Gaudi!1652)
- Fix handling of 'path/to/file:some_suffix' in test arguments (gaudi/Gaudi!1658, gaudi/Gaudi!1666)
- Add missing std::move in Buffer move constructor and add unit test for moving a histogram buffer (gaudi/Gaudi!1651)
- Asynchronous algorithm fixes (gaudi/Gaudi!1653)
- Prevent spurious failures from pre-commit in MRs from forks (gaudi/Gaudi!1662)


## [v39r0](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v39r0) - 2024-09-23
This major release of Gaudi features a number of backward incompatible changes that have been waiting
for a chance of being integrated, like

- remove the deprecated GaudiAlg (gaudi/Gaudi#322)
- replace *blocking* algorithms with *asynchronous* algorithms (gaudi/Gaudi!1553)
- allow delayed initialization of counter based histograms and configure them via properties (gaudi/Gaudi!1586)
  - note: `Gaudi::Accumulators::Histogram` etc. is now constructed at initialization time
    and implies the declaration of a property to be able to set axes properties. The old behaviour
    is available through `Gaudi::Accumulators::StaticHistogram` etc.
- update baseline version of dependencies to LCG 104 (gaudi/Gaudi#289)
  - the code is tested against, for example, Boost >= 1.82, ROOT >= 6.28/04, Python >= 3.9.12, fmtlib >= 10
  - compilation requires gcc >= 13, C++ >= 20, CMake >= 3.19
- deprecate some old APIs and headers (gaudi/Gaudi!1634, gaudi/Gaudi!761)
  - to be removed in gaudi/Gaudi%v40r0

I also want to mention that as of this release we are enforcing the convention that
the form `#include "some_header.h"` is only used for actual relative paths while for all other
includes we must use `#include <some_header.h>`. See gaudi/Gaudi#300 for the details.

Note that the fact that we do not run test builds with C++17 means that we do not
require anymore merge requests to be C++17 compatible.

These big backward incompatible changes are accompanied by some backward compatible new features

- `AvalancheSchedulerSvc` now can dump the data dependencies in a graph file (`.dot` or `.md`) (gaudi/Gaudi!1561)
- QMTest (`.qmt`) tests have been migrated to pytest thanks to new helper classes and plugins (gaudi/Gaudi!1605)

Of course, we also have a fair collection of fixes (listed below).

A special thanks to all the people that contributed to this release:
@bstanisl,
@cvarni,
@dmagdali,
@elmsheus,
@fwinkl,
@graven,
@jcarcell,
@sponce,
@staider.

### Changed
- Deprecate hacks needed to support Gaudi v20 API (gaudi/Gaudi!1634)
- Use include with quotes only for relative paths (gaudi/Gaudi#300, gaudi/Gaudi!1572)
- Remove GaudiAlg and all references to it (gaudi/Gaudi#322, gaudi/Gaudi!1628)
- Make Histograms configurable via properties (gaudi/Gaudi#206, gaudi/Gaudi!1586)
- Deprecate old parsers headers (gaudi/Gaudi!761)
- Replace the copyright check in gitlab-ci with with a pre-commit hook (gaudi/Gaudi!1635)
- Drop compatibility with fmtlib < 8 (gaudi/Gaudi#268, gaudi/Gaudi!1630)
- Reduce the visibility of operator<< and several others (gaudi/Gaudi!1623)
- HiveDataBroker: make dependency resolution deterministic (lhcb/DaVinci#215, lhcb/DaVinci#216, gaudi/Gaudi!1617)
- Delete deprecated `DataObjIDProperty.h` header (gaudi/Gaudi!1614)
- Drop `StalledEventMonitor` and `WatchdogThread` (gaudi/Gaudi#312, gaudi/Gaudi!1592)
- Remove comparison of `SmartRef` to integer (gaudi/Gaudi!1554)
- ToolSvc: replace two separate members which _must_ be in sync with a single dedicated type (gaudi/Gaudi!1547)
- ITHistSvc: remove one deprecated regHist interface (gaudi/Gaudi#319, gaudi/Gaudi!1610)
- Introduce asynchronous algorithms (gaudi/Gaudi!1553)
- Update versions of LCG (gaudi/Gaudi#289, gaudi/Gaudi!1606)
- Remove the requirement of having an `__init__.py` in every Python directory (gaudi/Gaudi#307, gaudi/Gaudi!1607)

### Added
- Added `std::optional` functionality to Gaudi::NamedRange (gaudi/Gaudi!1624)
- Parsers: instantiate property parser for vector<vector<int>> (gaudi/Gaudi!1633)
- Extend `gaudi_add_pytest` with coverage support (gaudi/Gaudi#274, gaudi/Gaudi!1551)
- Implement `GaudiExeTest` base test class and migrate QMTest tests to pytest (gaudi/Gaudi!1605)
- Declare parsers for `std::[unordered_]set` properties (gaudi/Gaudi!1613)
- Implementation of the File Service (gaudi/Gaudi!1599, gaudi/Gaudi!1615)
- Add option to dump data dependencies as `.dot` or `.md` files (gaudi/Gaudi!1561)
- genconf: add command line option to select configurable types to generate (gaudi/Gaudi!1601)
- Added callback feature in Gaudi Algorithms (gaudi/Gaudi!1585)

### Fixed
- MessageSvcSink: fix entities filter to correctly include histograms (gaudi/Gaudi!1638)
- Use report_error for newer versions of fmt (gaudi/Gaudi!1627, gaudi/Gaudi#328, gaudi/Gaudi!1622)
- Fix use of `gaudirun.py path/to/file.py:func` in case the module uses `__file__` (gaudi/Gaudi#336, gaudi/Gaudi!1629)
- Fix tests when `CMAKE_BUILD_TYPE` is not set (gaudi/Gaudi#326, gaudi/Gaudi!1626)
- Fix the `NTupleWriter` algorithm to handle `DataObject*` and `AnyDataWrapperBase*` correctly in `BranchWrapper` (gaudi/Gaudi!1625)
- THistSvc: fix object types on read-back (gaudi/Gaudi!1620)
- Fixed `nEntries` for weighted histograms (gaudi/Gaudi#325, gaudi/Gaudi!1619)
- Improvements to `gaudi_add_pytest` (gaudi/Gaudi!1621)
- Add missing fstream includes triggered by using boost 1.86 (gaudi/Gaudi!1618)
- Add missing include for clang19 (gaudi/Gaudi!1616)
- Set Service semantics to ApplicationMgr Runable and EventLoopMgr properties (gaudi/Gaudi#309, gaudi/Gaudi!1611)
- Add fmtlib support to EventContext (gaudi/Gaudi#311, gaudi/Gaudi!1597)
- Improve compiler detection for pragma directives (gaudi/Gaudi!1565)
- Fix clang warning introduced with gaudi/Gaudi!1553 (gaudi/Gaudi!1612)
- cppcheck fixes (code quality) (gaudi/Gaudi!1609)


## [v38r3p1](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v38r3p1) - 2024-10-22
This release is integrating the changes from [v38r1p1](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v38r1p1)
into v38r3.

### Added
- Add `NTupleSvc.BasketSize` property and forward in RCWNTupleCnv Branch creation (gaudi/Gaudi!1648)


## [v38r3](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v38r3) - 2024-06-28
This is a minor release to collect all pending backward compatible changes and fixes
before integrating the backward incompatible changes scheduled for v39r0.

### Changed
- Use `string_view` consistently in parse methods (gaudi/Gaudi!1594)
- Add hard limit on test stdout/err size (gaudi/Gaudi#313, gaudi/Gaudi!1595)
- Introduce a new way to check timeout on events (gaudi/Gaudi#287, gaudi/Gaudi!1589)
- Use Ruff for Python linting and formatting (gaudi/Gaudi#298, gaudi/Gaudi!1591)

### Fixed
- `listcomponents`: skip factories from other libraries (gaudi/Gaudi!1603)
- Fix building with Catch2 v3 (gaudi/Gaudi!1600)
- `GaudiTestSuite`: pre-commit fixes (gaudi/Gaudi!1602)
- Fix race condition in `PersistencySvc::addCnvService` (gaudi/Gaudi#314, gaudi/Gaudi!1598)
- Improve `BranchWrapper` implementation (gaudi/Gaudi!1596)


## [v38r2](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v38r2) - 2024-05-16
A minor release with a number of fixes and some new features.

In particular I want to highlight the addition of a new algorithm that allows
thread-safe writing of NTuples (gaudi/Gaudi!1577). For the moment it uses TTree as
backend but we plan to add RNTuple support soon. A minor issue is that it cannot
share the output file with the `HistogramSvc` or `Gaudi::Histograming::Sink::Root`,
but there are plans to address it.

Also worth noticing that we started to populate the GaudiExample directory.
It will require some structure and polishing, but it's a start.

### Added
- Implement the `NTuple::Writer` and `NTuple::GenericWriter` algorithms for thread-safe NTuple writing (gaudi/Gaudi!1577, gaudi/Gaudi!1588)
- `AvalancheSchedulerSvc`: include eventID in scheduler dump (gaudi/Gaudi!1579)
- Added a first example in GaudiExample featuring a tiny experiment code (gaudi/Gaudi!1575)
- Add `RootCnvSvc` option to write ROOT files in 'forward compatibility' mode (gaudi/Gaudi#303, gaudi/Gaudi!1573)
- Introduced extra parameter to `ThreadPoolSvc` initPool to allow increase the max allowed parallelism of TBB. (gaudi/Gaudi!1567)

### Fixed
- Fix a couple of weird method signatures in `AlgorithmNode` (gaudi/Gaudi!1590)
- Fix the `HiveSlimEventLoopMgr` exit code when there is a failure in the algorithms (gaudi/Gaudi!1576)
- Fix some includes to build against boost v1.85.0 with gcc12.3 (gaudi/Gaudi!1587)
- Resolve "`AlgContextSvc` may dereference a `nullptr`" (gaudi/Gaudi#304, gaudi/Gaudi!1583)
- Don't use the deprecated `PySys_SetArgv` (gaudi/Gaudi!1578)
- Use the value of `m_scheduledStop` instead of simply ignoring it in `HiveSlimEventLoopMgr` (gaudi/Gaudi#288, gaudi/Gaudi!1545)
- Improved performance of conversion of profile histograms to ROOT (gaudi/Gaudi#305, gaudi/Gaudi!1574)
- Add missing includes for gcc14 (gaudi/Gaudi!1580, gaudi/Gaudi!1581)
- Correctly detect and report a special case of corrupted ROOT file (gaudi/Gaudi#301, gaudi/Gaudi!1571)
- Use Boost IO State Saver to restore initial ostream flags (gaudi/Gaudi#295, gaudi/Gaudi!1570)
- Avoid implicit conversion from float to double (gaudi/Gaudi#299, gaudi/Gaudi!1569)


## [v38r1p1](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v38r1p1) - 2024-10-18
This patch release is needed by LHCb to pick up a small extension to `NTupleSvc`
so that we can fine tune the basket size of the `TTree`s we produce.

### Added
- Add `NTupleSvc.BasketSize` property and forward in RCWNTupleCnv Branch creation (gaudi/Gaudi!1648)


## [v38r1](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v38r1) - 2024-03-15
This backward compatible release of Gaudi features a few fixes and improvements, and a
major step towards some proper polishing an refreshing of the examples.

The `GaudiExamples` directory started as a place to host examples, but evolved in a
collection of tests. Examples should be tested, of course, but we ended up keeping
there tests for backward compatibility with legacy code that were not meant to be
used as examples (see gaudi/Gaudi#254). With this release `GaudiExamples` becomes
`GaudiTestSuite`, leaving the room for development of proper examples. For backward
compatibility we kept some of the exported classes, which are considered deprecated
and will be removed in v39r0 (see gaudi/Gaudi#293).

### Changed
- Rename (Gaudi)Examples to (Gaudi)TestSuite (gaudi/Gaudi!1557)
- Fix node properties in `PrecedenceGraph`, update precedence related scripts (gaudi/Gaudi!1560)
- GaudiPython: sort `set` properties before storing in catalogue (gaudi/Gaudi!1549)

### Added
- Add the possibility to have variable bin size in Monitoring histograms (gaudi/Gaudi!1564)
- Add a `.git-blame-ignore-revs` file with a few formatting commits (gaudi/Gaudi!1558)

### Fixed
- More reliable handling of `\n` in test stdout diff (gaudi/Gaudi#291, gaudi/Gaudi!1563)
- Reset `std::hex` immediately (gaudi/Gaudi!1555)
- Use `fmt::runtime` when compiling with GCC 11 (gaudi/Gaudi!1559)
- Make reproducible_write test work when `GAUDIAPPNAME` is set (gaudi/Gaudi#290, gaudi/Gaudi!1562)
- Fixed behavior of `reset` in Monitoring Hub (gaudi/Gaudi!1552)


## [v38r0](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v38r0) - 2024-01-25
This new major release includes a number of small/technical backward incompatible changes
(meaning that you may or may not be affected by them depending of which parts of Gaudi you use),
but also a couple of more visible changes:

- GaudiAlg is not built anymore by default, but still present and will be removed in a future release
- GaudiPartProp has been updated backporting the changes developed in the LHCb fork (optional and enabled by default)

This release also features a number of speed and memory improvements, fixes and some clean up.

### Changed
- Remove the code which allows to specify 'alternate' TES locations to be resolved at runtime (gaudi/Gaudi!1543)
- Reorganize Gitlab-CI jobs and update LCG baseline versions (gaudi/Gaudi!1539)
- Avoid warnings for "non-failure" exceptions in functional algorithms (gaudi/Gaudi!1523)
- Streamline MonitoringHub and Sink implementations (gaudi/Gaudi!1535)
- GaudiHandles: use dict as storage for GaudiHandleArray (gaudi/Gaudi!1532)
- Disable GaudiAlg by default (gaudi/Gaudi!1531)
- Remove deprecated OutStreamType property (gaudi/Gaudi!1528)
- Remove remaining Python2 compatibility code (gaudi/Gaudi!1527)
- Remove support of and dependency on nosetests (gaudi/Gaudi!1520)
- Add support for unordered set properties (gaudi/Gaudi!1503)

### Added
- New version of PartProp service (gaudi/Gaudi!1493)
- Add buffer method for CounterArray (gaudi/Gaudi!1544)
- GaudiHandleArray: support for slice-based access (gaudi/Gaudi!1541)
- Add `ISequencerTimerTool::scopedTimer` to get an RAII wrapper which starts&stops a timer (gaudi/Gaudi!1536)
- Implemented Root like histograms (gaudi/Gaudi#281, gaudi/Gaudi!1530)

### Fixed
- Speed up and clean up HiveDataBrokerSvc, AlgorithmMgr and ToolSvc (gaudi/Gaudi!1508)
- Fix builds with GCC 11 and C++20 (gaudi/Gaudi!1537)
- Improved interface of BaseSink to lower memory usage (gaudi/Gaudi#279, gaudi/Gaudi!1505)
- Use ROOT_CXX_STANDARD if it is already defined by ROOT, otherwise preserve previous behaviour (gaudi/Gaudi!1538)
- Add missing include mutex (gaudi/Gaudi!1534)
- Support GaudiHive in GaudiPython (gaudi/Gaudi!1526)
- Add missing include for gcc14 (gaudi/Gaudi!1533)
- PropertyProxy: fix append to empty default HandleArray (gaudi/Gaudi!1529)


## [v37r2](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v37r2) - 2023-11-28
Minor fixes in preparation for the next major release.

### Changed
- Deprecate no longer required `concat_alternatives` (gaudi/Gaudi!1513)
- Migrate tests to pytest and various fixes (gaudi/Gaudi!1517 gaudi/Gaudi!1519)

### Fixed
- `GaudiConfig2`: strict type checking for list properties (gaudi/Gaudi!1518)
- Fix booking of n-tuple columns with and without ranges (gaudi/Gaudi#282 gaudi/Gaudi!1522)
- Prefer `std::abs` over `abs` (gaudi/Gaudi!1516, gaudi/Gaudi!1524)
- Fix include for catch2 3.1 and above (gaudi/Gaudi!1515)
- Cleanup of `SmartRef` (gaudi/Gaudi!1512)
- Work around libstdc++ bug (gaudi/Gaudi!1514)


## [v37r1](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v37r1) - 2023-10-30
This is a minor release meant mostly to address issues with compilation on gcc 13, clang 16 and C++20.
It features as well a number of other fixes and improvements and some clean up.

As of this release I added machine readable citation instructions (see https://citation-file-format.github.io/).

### Changed
- Remove `FindTBB.cmake` to rely on the official `TBBConfig.cmake` (gaudi/Gaudi!1510)
- `genconf`: remove property type comment from Conf files (gaudi/Gaudi!1502)

### Added
- Add citation instructions and helper to prepare new releases (gaudi/Gaudi!1494)

### Fixed
- Work around issue with clang implicit instantiation in C++20 mode. (gaudi/Gaudi!1511)
- `JobOptionSvc`: use stringstream to read job options file (gaudi/Gaudi!1509)
- Fixes for gcc 13, clang 16 and C++20 (gaudi/Gaudi!1501)
- Remove name argument from GaudiConfig2 PropertySemantics (gaudi/Gaudi#275, gaudi/Gaudi!1492)
- Drop a Python 2 compatibility hack and fix handling of bool properties in GaudiPython (gaudi/Gaudi#276, gaudi/Gaudi!1507)
- Fixed unsafe floating point comparisons (gaudi/Gaudi!1490)
- `GaudiConfig2`: minor performance optimizations for Configurable (gaudi/Gaudi!1500)
- Fixed JSON counter dumps validation to ignore changes in order of entries (gaudi/Gaudi!1496)
- Support oneTBB (gaudi/Gaudi#270, gaudi/Gaudi!1495)


## [v37r0](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v37r0) - 2023-09-14
This is the first major release of Gaudi in a while. This was made necessary to be able to incorporate
a number of backward incompatible changes that have been kept in the backburner until now.

The main (backward incompatible) changes are:
- clean up and improvements to the new monitoring infrastructure
  - custom sinks have to be adapted
- drop of `LIKELY` and `UNLIKELY` preprocessor macros
  - they have been deprecated for long, but waiting for a major release to effectively
    remove the implementation
- make the subdirectory `GaudiAlg` optional
  - still enabled by default, it's not really backward incompatible, but the refactoring
    implies that some minor adaptations might be needed in downstream code

Since this a major release we took the occasion to update the versions of the hooks in
`pre-commit-config.yaml` and that caused some minor changes in the formatting.

In addition we have the usual batch of fixes and some new features.

### Changed
- Update versions in `pre-commit` hooks (gaudi/Gaudi!1415)
- Remove old warning message referring to `CMT` (gaudi/Gaudi!1486)
- Cleanup, fixes and new features around monitoring sinks (gaudi/Gaudi!1439)
- Reorganize files and refactor code to make GaudiAlg optional (gaudi/Gaudi!1444)
- Dropped (UN)LIKELY macro (gaudi/Gaudi!1227)
- Update and simplify gitlab-ci (gaudi/Gaudi!1476)

### Added
- Added support for the HepPDT vesion 3 (gaudi/Gaudi!1488)
- Implement helper class for arrays of counters (gaudi/Gaudi!1484)
- Fire ContextIncident `CONNECTED_NTUPLE_OUTPUT` when opening a ntuple file in RFileCnv (gaudi/Gaudi!1478)
- Check errors in histograms unit tests on top of bin content (gaudi/Gaudi!1480)
- Add `GAUDI_PGO` CMake options to enable builds with Profile Guided Optimizations (gaudi/Gaudi!1472)

### Fixed
- Fix missing Property name in error messages (gaudi/Gaudi#265  gaudi/Gaudi!1468)
- Fix TTree output reading in tests (gaudi/Gaudi#273  gaudi/Gaudi!1489)
- Use `inspect.signature` (if possible) instead of the deprecated `getargspec` (gaudi/Gaudi!1485)
- Never rely on default Gitlab Docker image in gitlab-ci (gaudi/Gaudi!1491)
- Fix performance of Counter destructor by using appropriate containers in Sink (gaudi/Gaudi!1477)
- Hide `RdtscClock.h` to non x86_64 builds, needed for aarch64 (gaudi/Gaudi!1479)
- Minor fix in a CMake error message (gaudi/Gaudi!1481)
- GaudiMP: few minor fixes for Python3 (gaudi/Gaudi!1473)
- Fixed clang12 warnings (gaudi/Gaudi!1471)
- Fix finally helper with C++20 (gaudi/Gaudi!1475)
- Fix build with GAUDI_USE_AIDA=OFF (gaudi/Gaudi!1474)


## [v36r16](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r16) - 2023-07-28
Release requested by LHCb to backport gaudi/Gaudi!1478

### Added
- Fire ContextIncident `CONNECTED_NTUPLE_OUTPUT` when opening a ntuple file in
  RFileCnv (gaudi/Gaudi!1482)


## [v36r15](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r15) - 2023-07-24
This release is needed so that LHCb can pick up a backward compatible version
of gaudi/Gaudi!1477.

### Fixed
- Fix performance of Counter destructor by using appropriate containers in Sink
  (adaptation of gaudi/Gaudi!1477)


## [v36r14](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r14) - 2023-06-19
This release features a number of minor fixes to help downstream projects
work with C++20, plus a few minor fixes.

### Changed
- Make sure `OutputStream` instances are configured with and explicit `Output`
  option (gaudi/Gaudi#262  gaudi/Gaudi!1467)

### Added
- Allow disabling of `FIXTURES_REQUIRED` for qmtests (gaudi/Gaudi!1465)
- Made more methods public in Histograms (gaudi/Gaudi!1460)
- Add support for Gaudi::Property to fmtlib (gaudi/Gaudi!1462)

### Fixed
- Fix delegation of `T == Property&lt;T&gt;` for C++20 (gaudi/Gaudi!1466)
- Fixed improper ordering of stops methods in Sinks (gaudi/Gaudi!1464)
- Fixed usage of histograms with integer Arithmetic (gaudi/Gaudi!1461)


## [v36r13](https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r13) - 2023-06-05
This is a minor bugfix release needed by LHCb to pick up some additions.

The most interesting changes in this release are:
- fixes to Python code addressing flake8 reports (now flake8 is also in the pre-commit hooks)
- fixes to be able to compile with C++20
- fixes to be able to run on macOS (some usability improvements are still needed, but no blocker left)

### Changed
- Use `GAUDI_LIBRARY_PATH` instead of `LD_LIBRARY_PATH` on macOS (gaudi/Gaudi!1452)
- Cleanup `SmartRef` (in)equality comparisons (gaudi/Gaudi!1451)
- Remove unused indirection for creating new `LinkManagers` (gaudi/Gaudi!1450)
- Avoid spurious copy of `Stream` (gaudi/Gaudi!1449)
- EventContext: make constructor explicit (gaudi/Gaudi!1446)

### Added
- Add new incident `CONNECTED_INPUT` to detect opening of ROOT files for read (gaudi/Gaudi!1456)
- Add flake8 pre-commit hook (gaudi/Gaudi#263  gaudi/Gaudi!1441)
- Add specialized function to declare pytest tests (gaudi/Gaudi!1440, gaudi/Gaudi!1448, gaudi/Gaudi!1457)
- Add move constructor/assignment to `LinkManager` (gaudi/Gaudi!1447)
- Adds the ability to show the data dependencies of AlgTools (gaudi/Gaudi!1348)

### Fixed
- C++20 fixes (gaudi/Gaudi#266  gaudi/Gaudi!1455)
- Fix compiler error with fmt 10.0.0 (gaudi/Gaudi!1454)
- Fix corner case in QMT file parsing (gaudi/Gaudi!1453)
- GaudiConfig2: fix comparison of sequence properties (gaudi/Gaudi#264  gaudi/Gaudi!1445)
- flake8 fixes (gaudi/Gaudi!1443, gaudi/Gaudi!1442, gaudi/Gaudi!1438, gaudi/Gaudi!1437)
- Fix genconf on macOS (gaudi/Gaudi!1406)


## [v36r12][] - 2023-03-20
Another minor release requested by LHCb.  The main change is that now
`OutputStream` creates the output file during the *start* transition instead of
when trying to write the first selected event.  This means that output files
might be created and left empty rather than not created.  The rationale for
this change is to have a more predictable behaviour (one that does not depend
on the job details).

### Changed
- Always write output files (gaudi/Gaudi!1432)

### Added
- GaudiConfig2: add clone for Configurable (gaudi/Gaudi!1433)

### Fixed
- GaudiKernel: flake8 fixes (gaudi/Gaudi!1434)


## [v36r11][] - 2023-02-27
Just a minor update to pick up some changes that didn't make it for v36r10.

### Added
- Adds `CheckedNamedToolsConfigured` functionality (gaudi/Gaudi!1424)

### Fixed
- Fix log file messages when using `Histograming::Sink::Base` (gaudi/Gaudi!1426)
- Remove `TWebFile` access for http(s) `TURL`s and use default `TFile::Open`
  via davix instead (gaudi/Gaudi!1427)
- Update version of `isort` used in `pre-commit` (gaudi/Gaudi!1429)


## [v36r10][] - 2023-02-14
This is a small maintenance release focusing on fixing bugs. In particular we fixed a
number of issues affecting builds on MacOS.

There are a few changes that should be mostly transparent from the code point of view,
but may produce slightly different printouts.

### Changed
- Use `python3` instead of `python` (gaudi/Gaudi!1418)
- Use MessageSvc to handle ROOT messages (gaudi/Gaudi!1412)
- Switching from histogramPersistencySvc to new Sinks (gaudi/Gaudi!1401)

### Added
- Add algorithm to programmatically enable/disable perf (gaudi/Gaudi!1408)
- PluginServiceV2: allow factories to be deprecated (gaudi/Gaudi!1395)

### Fixed
- Various fixes for MacOS (gaudi/Gaudi!1422 gaudi/Gaudi!1405 gaudi/Gaudi#249)
- Fix gcc11 anonymous namespace warnings (gaudi/Gaudi!1425)
- Fix use of Boost unit test framework in AttribStringParser_test (gaudi/Gaudi!1420)
- Fixes in preparation for LCG 103 (gaudi/Gaudi!1419)
- Fixed minimal build of Gaudi and added CI test job to validate it (gaudi/Gaudi!1417)
- ProcStats: Use mutex lock to make fetch() thread safe. (gaudi/Gaudi!1410)
- Fix fmt for StatEntity for latest fmt versions (gaudi/Gaudi!1409)
- Property: remove deprecation comment on value() (gaudi/Gaudi!1416)
- Fix issue when building Gaudi with Boost 1.81 (gaudi/Gaudi#255  gaudi/Gaudi!1413)
- Make Catch2 based test compatible with Catch2 v3 (gaudi/Gaudi#252  gaudi/Gaudi!1407)
- Fix gcc12 warnings (gaudi/Gaudi!1403)


## v36r9p1 - 2023-02-03
Strictly identical to v36r9 (except for the version number), needed by LHCb for
a special deployment.


## [v36r9][] - 2022-11-21
Just some minor bugfixes and a few (mostly backword compatible) changes in behaviour.

To be noted:
- ROOT file produced by `RootCnvSvc` are now more reproducible
  (gaudi/Gaudi!1380), thanks to a special flag from
  [TFile](https://root.cern/doc/master/classTFile.html#ae82abd48570a83d8aecb2af32eaa324ea31be021b9a54c95db15121c28b69f242),
  in case of problems or for backward compatibility the new behaviour can be
  turned off with the `RootCnvSvc` property `ProduceReproducibleFiles` (dafalt
  is `true`)
- `RootCnvSvc` improves compressibility of files by using larger basket sizes
  (see gaudi/Gaudi!1381), the side effect is that one may notice al larger use
  of VMEM from the job
- we added a few missing `const` in `LinkManager` interface (gaudi/Gaudi!1386),
  but that means that downstream code might fail to build if it was relying on
  `const` instances returning pointer to non-`const` objects
- you will get a runtime error when trying to create histograms with heading or
  trailing whitespaces in titles and labels (gaudi/Gaudi!1397)


### Changed
- Create reproducible ROOT files and clean up tests (gaudi/Gaudi!1380)
- Do not allow whitespace at front or back of histogram titles or labels (lhcb/Gaudi#3 gaudi/Gaudi!1397)
- Optimise basket sizes created by `RootCnvSvc` (gaudi/Gaudi!1381)
- Avoid unneccessary work if tests are not requested (gaudi/Gaudi!1391)
- Use Gitlab CI DAG pipelines (gaudi/Gaudi!1393)
- More const-correct `LinkManager` interface (gaudi/Gaudi!1386)

### Added
- Add test build of public headers (again) (gaudi/Gaudi!1394)
- Add support for `.json` options to `Gaudi.exe` (gaudi/Gaudi!1388)
- Add output dependency checks to `AvalancheSchedulerSvc` (gaudi/Gaudi!1384)

### Fixed
- Fixes to support builds on ARM processors (gaudi/Gaudi!1396)
- Fix use of deprecated Boost headers (gaudi/Gaudi!1400)
- Fix `UnboundLocalError` in `GaudiKernel/Configurable.py` (gaudi/Gaudi!1399)
- Fix detection of platform specific reference files (gaudi/Gaudi#236  gaudi/Gaudi!1398)
- Fix access to Python binary modules from the build tree (gaudi/Gaudi#240  gaudi/Gaudi!1392)
- Fix TProfile creation in ROOT monitoring sink when SetDefaultSumw2 is used (gaudi/Gaudi!1390)
- Use actual counter type when registering to monitoring (gaudi/Gaudi!1389)
- Release the GIL when bootstrapping with `Gaudi.Application` (gaudi/Gaudi!1387)


## [v36r8][] - 2022-10-12
Minor release to pick up some fixes for ATLAS and LHCb.

This release also features some clean up and some improvements to monitoring and testing infrastructure.

### Changed
- Separated `RootHistogramSinkBase` from `RootHistogramSink` (gaudi/Gaudi!1377)
- Avoid worse-case performance issues when computing test diffs (gaudi/Gaudi!1375)
- Remove long deprecated header `CArrayAsProperty.h` (gaudi/Gaudi!1373)

### Added
- Add method to update `Monitoring::Hub::Entity` from JSON data (gaudi/Gaudi!1379)
- Implemented `HistogramArray` class to ease the use of arrays of histograms (gaudi/Gaudi!1372)
- Add execution time of `ValidateOutput` to `BaseTest` output (gaudi/Gaudi!1360)

### Fixed
- Prevent hanging on test timeout with ASan builds (gaudi/Gaudi!1383)
- DataBroker: avoid entering the same producer multiple times as scheduling dependency (gaudi/Gaudi!1382)
- Avoid deprecated `std::iterator` (gaudi/Gaudi!1371)
- Fix race condition in `ServiceManager` (gaudi/Gaudi#237  gaudi/Gaudi!1376)
- Fix test failures when `GAUDIAPPNAME` or `GAUDIAPPVERSION` are set (gaudi/Gaudi#233  gaudi/Gaudi!1374)
- Fix deprecation warnings with Boost 1.79 (gaudi/Gaudi!1370)
- Bootstrap.cpp: Relinquish Python's GIL before calling `executeRun` to allow Python algs in MT mode (gaudi/Gaudi!1369)
- Ensure `MessageSvc` and `JobOptionsSvc` are cleaned up when terminating `ApplicationMgr` (gaudi/Gaudi!1368)


## [v36r7][] - 2022-07-29
Minor release needed by LHCb to pick up some fixes.

Note that the re-write of `Gaudi::Monitoring::JSONSink` is not backward compatible.

### Changed
- New improved `Gaudi::Monitoring::JSONSink` (with support for histograms) (gaudi/Gaudi!1362)

### Fixed
- Allow calling `init()` twice on a `DataHandle` (gaudi/Gaudi#221  gaudi/Gaudi!1366)
- Add missing include of `<utility>` (gaudi/Gaudi#235  gaudi/Gaudi!1365)
- Avoid floating point exception during printing in `EventSelector` (gaudi/Gaudi!1364)
- Forward forgotten `InhibitPathes` property from `HiveWhiteBoard` to `DataSvc` (gaudi/Gaudi!1361)
- Fix check for finding PkgConfig (gaudi/Gaudi!1363)
- Replace `std::result_of_t` with `std::invoke_result_t` following its deprecation in C++17  (gaudi/Gaudi!1359)


## [v36r6][] - 2022-07-11
Same as [v36r5][], we have several small changes and fixes in this release, as well as the removal of some deprecated and unused code.

### Changed
- Modify `FetchLeavesFromFile` to use `IDataManagerSvc::traverseSubTree` (gaudi/Gaudi#232  gaudi/Gaudi!1357)
- Accumulators: drop unused Boost includes (gaudi/Gaudi#228  gaudi/Gaudi!1349)
- Use pkgconfig to find gperftools (gaudi/Gaudi#210  gaudi/Gaudi!1354)
- Delete `StatusCodeSvc` and its interface (gaudi/Gaudi!1310)
- EventIDRange c'tor: Don't reset UNDEF values to 0 (gaudi/Gaudi!1347)
- Cleanup old, unsed and deprecated code in DataHandles (gaudi/Gaudi!1337)
- Update version of Black used in pre-commit  (gaudi/Gaudi!1334)

### Added
- Allow histograms to be saved in custom directories (gaudi/Gaudi!1353)
- Support writing ROOT files with LZ4 and ZSTD compression (gaudi/Gaudi!1346)
- Include GaudiException `tag()` strings in GaudiAlg functional warning/error messages when caught (gaudi/Gaudi!1345)
- AvalancheSchedulerSvc: Print also event number if a stall is detected (gaudi/Gaudi!1339)
- Add erase method to PluginSvc Registry class (gaudi/Gaudi!1338)
- Provide diagnostic information instead of SEGV when a bound tool is disabled (gaudi/Gaudi!1330)

### Fixed
- Resolve race conditions in tests (gaudi/Gaudi#211  gaudi/Gaudi!1356)
- Improve memory footprint of `JobOptionsSvc` (gaudi/Gaudi#194  gaudi/Gaudi!1304)
- Do not use anonymous namespaces in Histograms headers (gaudi/Gaudi!1351)
- Fix for allowing full customization of Histograms (gaudi/Gaudi!1352)
- Prevent usage of histograms with wrong number of coordinates (gaudi/Gaudi#226  gaudi/Gaudi!1350)
- Fix a possible uninitialized variable warning (gaudi/Gaudi!1344)
- Fix invalid SUCCESS in `[Ts]DataSvc::retrieveEntry` (gaudi/Gaudi!1333)
- Make `Rndm::Numbers` methods const (gaudi/Gaudi!1343)
- Fix compilation with gcc12. (gaudi/Gaudi!1341)
- Fix clang warning. (gaudi/Gaudi!1340)
- Fix and deprecate histogram filling with `operator+=` (gaudi/Gaudi!1336)
- Use ofstream from std (gaudi/Gaudi!1335)
- Change `AlgResourcePool` to obey isReEntrant() (gaudi/Gaudi!1331)


## [v36r5][] - 2022-04-04
Several small changes and fixes in this release. It also features the removal of some deprecated and unused code.

### Changed
- Suppress Initialize/Finalize (mis)balance messages (gaudi/Gaudi#215 gaudi/Gaudi!1313)
- GaudiKernel: remove deprecated `setProperties` methods (gaudi/Gaudi!1311)
- StatusCode: remove deprecated checking code (gaudi/Gaudi!1309)
- Changes for LHCb super project builds (gaudi/Gaudi!1308)
- Dropped usage of `(UN)LIKELY` macro (gaudi/Gaudi!1307)

### Added
- Add Trait to write an *OpaqueView* to the TES which makes the underlying object inaccessible (gaudi/Gaudi!1318)
- Message: cleanup and add accessors for event ID (gaudi/Gaudi!1325)
- Extend `IFileAccess` interface with a `read` function (gaudi/Gaudi!1317)
- Add another `Gaudi::Functional` transformer: `SplittingMergingTransformer` (gaudi/Gaudi!1315)

### Fixed
- Remove unused lambda captures (clang warning) (gaudi/Gaudi!1326)
- Fix compilation with nlohman_json 3.10.5 (gaudi/Gaudi#220 gaudi/Gaudi!1324)
- Fix `PluginService` segfault at initialize when `LD_LIBRARY_PATH` is not defined (gaudi/Gaudi!1316)
- Add missing `front()` and `back()` to `Functional::vector_of_const_` (gaudi/Gaudi!1323)
- Fixed computation of &quot;levels&quot; in EvtStoreSvc (gaudi/Gaudi!1322)
- Remove clearing of seed at initialization (gaudi/Gaudi!1321)
- Improvements to the `Configurable` method `merge` (gaudi/Gaudi!1319)
- Fix spurious / irrelevant data race in `DataObjectHandle` and remove unused state (gaudi/Gaudi!1314)
- Remove redundant lines from Gaudi{Tuple,Histo}Alg definition (gaudi/Gaudi!1312)


## [v36r4][] - 2022-01-20
This minor release features a few bugfixes, some usability improvements and some small backward incompatible changes
that could be as well classified as bugfixes.

### Changed
- Remove unused `LinkManager::removeLink` (gaudi/Gaudi!1294)
- {Merging,Splitting}Transformer: replace vector&lt;string&gt; property with vector&lt;DataObjID&gt; (gaudi/Gaudi!1297)
- ToolBinder: prefer function pointer in constructor over pure virtual inheritance (gaudi/Gaudi!1292)
- GaudiConfig2: apply OrderedSetSemantics to `std::[unordered_]set` (gaudi/Gaudi!1298)
- Change GaudiConfig2 default semantics to use deepcopy of the default (gaudi/Gaudi#114  gaudi/Gaudi!1296)

### Added
- Add example of consuming/producing `std::shared_ptr` with `Gaudi::Functional` (gaudi/Gaudi!1303)
- Allow use of `ConfigurableUser` specializations in configuration functions (gaudi/Gaudi#213  gaudi/Gaudi!1302)
- Record the source location of `DECLARE_COMPONENT` in Python configurables (gaudi/Gaudi#203  gaudi/Gaudi!1299)
- Extend the `gaudirun.py` `GaudiConfig2` file lookup to allow full path to modules (gaudi/Gaudi#192  gaudi/Gaudi!1301)
- Add support for multiple input arguments to Merging{,Multi}Transformer (gaudi/Gaudi!1291)

### Fixed
- Fix spurious options mismatch between old and new configurables (gaudi/Gaudi#191  gaudi/Gaudi!1300)
- `IBinder::Box` call destruct with the right pointer. (gaudi/Gaudi!1293)
- Fixes for running tests with LHCb test class (gaudi/Gaudi!1289)
- Correct conversion to Root histograms in RootHistogramSink (gaudi/Gaudi#212  gaudi/Gaudi!1290)


## [v36r3][] - 2021-12-09
This is a bugfix release with a couple of changes that technically are backward incompatible
because they fix issues that might have gone unnoticed:

- gaudi/Gaudi!1265 makes the property parser throw an exception in case of problems,
  instead of silently doing nothing (see gaudi/Gaudi#163)
- `Gaudi::Accumulators` counters were copiable but not movable, which was not correct:
  they should be neither and we fixed it, but this means you cannot use them in
  vectors and the postfix `++` operator has been removed

An interesting addition in this release is also the support for getting `AlgTool`s as
arguments to the `operator()` of `Gaudi::Functional` algorithms. Although it might seem
strange at first, it allows reducing boilerplate and opens the possibility of introducing
tool wrappers that bind a tool with event or condition data, so that the fact that a tool
needs some event data is both explicit (event data has to be passed to the tool methods)
and hidden from the end user (as the wrapper takes care of the details of data passing).

After the introduction of `pre-commit` support (gaudi/Gaudi!1261) the merge request
review became more difficult as the reformatting of changed files add too much noise,
so in this release we reformatted the code with clang-format-11 for C++ and
[Black](https://github.com/psf/black)+[isort](https://pycqa.github.io/isort/) for Python
(see gaudi/Gaudi!1286).

### Changed
- Change default parsing error policy to *Exception* (gaudi/Gaudi#163 gaudi/Gaudi!1265)
- Disable move and copy semantic for the counters (gaudi/Gaudi!1258)

### Added
- Support for binding tools to event and/or conditions data (gaudi/Gaudi!1270 gaudi/Gaudi!1285)
- Add support to retrieve Tools through `Gaudi::Functional`'s call operator (gaudi/Gaudi!1268)

### Fixed
- `THistSvc`: cache `TObject` types (gaudi/Gaudi!1284)
- Re-organize `struct THistID` to avoid padding (gaudi/Gaudi!1284)
- Do not link GaudiGoogleProfiling against tcmalloc and profiler (gaudi/Gaudi!1282)
- Make sure `WorkManager.pool` is closed at exit (gaudi/Gaudi!1279)
- Improve configurables db exclusion (gaudi/Gaudi#209  gaudi/Gaudi!1280)
- Better (and working) implementation of non mergeable objects in Sinks (gaudi/Gaudi!1278)
- `genconf`: remove NaN warning (gaudi/Gaudi!1281)
- ConfigurableService: copy private tools of services (gaudi/Gaudi#208 gaudi/Gaudi!1277)
- Fix confusing stray space in printout of HiveDataBroker (gaudi/Gaudi!1276)
- Allow writing of Gaudi::Range and Gaudi::NamedRange in Gaudi::Functional (gaudi/Gaudi!1275)
- More natural syntax for histogram constructor (gaudi/Gaudi!1273)
- Fix tests for change in NetworkX 2.4 (gaudi/Gaudi!1274)
- Avoid ConfigurableUser leak (gaudi/Gaudi!1269)
- Allow entities with internal counters not implementing mergeAndRequest (gaudi/Gaudi!1267)


## [v36r2][] - 2021-10-18
This is a minor release with a bunch of bugfixes and improvements, mostly needed for LHCb test beam.

### Changed
- Use `pre-commit` to check C++ and Python formatting (gaudi/Gaudi!1261)
- Faster alg states search (gaudi/Gaudi!1250)
- Make `Gaudi::Functional` constructors more paranoid about # of inputs/outputs (gaudi/Gaudi!1249)

### Added
- Add support dumping and loading from JSON/YAML in `gaudirun.py` (gaudi/Gaudi#200  gaudi/Gaudi!1264)
- Update `Entity` to expose `mergeAndReset` method of internal object (gaudi/Gaudi!1253)
- Add sink service to dump counter info into a JSON file (gaudi/Gaudi!1248)

### Fixed
- Fix bug in bin indexing for &gt;1D Histograms (gaudi/Gaudi!1266)
- Do not use `FeatureSummary` to report found packages (gaudi/Gaudi#181  gaudi/Gaudi!1263)
- Make `BaseTest` properly handle tests which return skipped return code (gaudi/Gaudi!1262)

## [v36r1][] - 2021-09-20
This is a minor release with a bunch of bugfixes and improvements.

### Changed
- Dropped *Updater* mode for `DataHandles` (gaudi/Gaudi!1239)
- Truncate stall output on alg error (gaudi/Gaudi!1245)
- Replaced last instances of `boost::string_ref` and `boost::optional` with `std` counterparts (gaudi/Gaudi#4, gaudi/Gaudi!1244)

### Added
- Add optional bin labels to Histogram accumulators axes (gaudi/Gaudi!1235)
- Define some additional matrix types (gaudi/Gaudi!1232)
- Added TH3 support to histo to/from string conversion (gaudi/Gaudi!1226)

### Fixed
- Fix: private tool used by public tool thinks it is public (gaudi/Gaudi!1251)
- Type fixes related to `-Wconversion` (gaudi/Gaudi!1246)
- Fixes number of entries in ROOT histograms created by RootSink (gaudi/Gaudi!1240)
- Move computation of bin id from HistoInputType to Axis (gaudi/Gaudi!1236)
- Fix `scan_dict_deps.py` to not use directories (gaudi/Gaudi!1241)
- Fix clang11 warnings (gaudi/Gaudi!1247)
- Fix memory leak in `IncidentSvc` and more (gaudi/Gaudi!1238)
- Correctly group histograms in ROOT files (gaudi/Gaudi!1234)
- Extend `GaudiConfig2` configurable to match Configurables API (gaudi/Gaudi!1230)
- Optimize `TupleObj` (gaudi/Gaudi!1228)
- Use `CTest` fixtures and `--repeat` (gaudi/Gaudi!1192)
- Fixed out of date documentation of the new Histograms (gaudi/Gaudi!1229)
- Misc fixes and improvement (gaudi/Gaudi!1252, gaudi/Gaudi!1233, gaudi/Gaudi!1231)


## [v36r0][] - 2021-06-21
This is a major release of Gaudi that introduces some backward incompatible changes (mostly clean up).

### Changed
- More use of `std::string_view` (gaudi/Gaudi!1039)
- Removed unused properties in `GaudiCommon` (gaudi/Gaudi#143, gaudi/Gaudi!1138)
- Remove obsolete `IJobOptionsSvc` (gaudi/Gaudi#140, gaudi/Gaudi!1217)
- Drop `StatusCode` checking via `StatusCodeSvc` (gaudi/Gaudi!989)
- Remove unused public interface methods from `GaudiCommon` (gaudi/Gaudi!1140, gaudi/Gaudi#186, gaudi/Gaudi!1220)
- `JobOptionSvc`: remove case insensitivity (gaudi/Gaudi#155, gaudi/Gaudi!1179)
- Use TBB task_arena to replace deprecated components (gaudi/Gaudi!1067, gaudi/Gaudi!1193)
- `IClassIDSvc`: remove set/get package information (gaudi/Gaudi!1200)

### Added
- Improve unused options report from `JobOptionsSvc` (gaudi/Gaudi!1222)
- Introduced `DeprecatedDynamicDataObjectHandle` (gaudi/Gaudi!1202)
- Added `removeEntity` interface to `MonitoringHub` (gaudi/Gaudi!1208)

### Fixed
- `gaudirun.py`: Correctly handle `--all-opts` when mixing `GaudiConfig2` with old Configurables (gaudi/Gaudi#188, gaudi/Gaudi!1224)
- Doc: Add Sphinx-based Documentation (gaudi/Gaudi!1152, gaudi/Gaudi#190, gaudi/Gaudi!1223)
- Avoid double delete in `THistSvc::finalize` (gaudi/Gaudi!1221)
- Fix spurious clang warning (gaudi/Gaudi!1219)
- `has_fetch_add_v` should take a value type, not an `atomic<>`. (gaudi/Gaudi!1167)
- Fix semantics of `Gaudi::Accumulators::Counter` (gaudi/Gaudi#144, gaudi/Gaudi!1136)
- Remove newlines within fatal message for easier log grepping (gaudi/Gaudi!1215)
- Fixes for LCG 100 (gaudi/Gaudi!1214)
- `THistSvc` threading improvement (gaudi/Gaudi#179, gaudi/Gaudi!1212)
- `IncidentSvc`: handle rethrow for asychronous incidents (gaudi/Gaudi!1198)
- Fix StatusCodeFail tests when using GNU Make instead of Ninja (gaudi/Gaudi!1213)


## [v35r4][] - 2021-05-25
Minor release including gaudi/Gaudi!1210, needed for an LHCb release.

### Added
- Add a `MultiMergingTransformerFilter` (gaudi/Gaudi!1210)

### Fixed
- Fix CMake 3.20 warnigns (gaudi/Gaudi!1211)
- Replace `sys_siglist` (deprecated) with `strsignal` to allow build with newer glibc (> 2.32) (gaudi/Gaudi!1207)
- Always set TBB_LIBRARIES when TBB_FOUND (gaudi/Gaudi!1209)
- Simplify `StatusCode` compilation failure test (gaudi/Gaudi!1206, gaudi/Gaudi!1211)


## [v35r3][] - 2021-04-20
Another minor bugfix release with more fixes for ROOT 6.22 and improvements to the CMake configuration.

Here is a summary of the changes (see the [full list of changes](https://gitlab.cern.ch/gaudi/Gaudi/compare/v35r2...v35r3)).

### Changed
- Change how optional dependencies are handled in downstream projects (gaudi/Gaudi!1194)
- Remove serial task queue (gaudi/Gaudi!1195)
- Switch to latest ATLAS task precedence scenario in a test (gaudi/Gaudi!1190)
- Change `DevBuildType` to also enable `-Wsuggest-override` on clang if version >= 11 (gaudi/Gaudi!1191)

### Added
- Test algorithm with internal multithreading (gaudi/Gaudi!1196)
- Added a cardinality setting for `AtlasMCRecoScenario` (gaudi/Gaudi!1201)
- Extend the task precedence tracer for dumping dynamic graphs (gaudi/Gaudi!1189)
- Allow use of local targets instead of imported ones (gaudi/Gaudi!1186)

### Fixed
- Allow returning void in a `MergingTransformer` (gaudi/Gaudi!1199)
- Add small test and fix for GaudiPython.Bindings.iDataSvc traversal (gaudi/Gaudi!1178)
- Fix handling of properties for tuples and arrays of size 1 (gaudi/Gaudi#21, gaudi/Gaudi!1197)
- Add dynamic dependencies scan for `genreflex` dictionaries (gaudi/Gaudi#152  gaudi/Gaudi!1183)
- Improvements on Monitoring::Hub::Entity and accumulators (gaudi/Gaudi!1185)
- Suppress warnings about `nodiscard` in dictionary generation with ROOT 6.22 (gaudi/Gaudi!1182)
- Add custom pythonization callback to SmartRefVector (gaudi/Gaudi!1180)
- Fixed bug in Histogram filling (gaudi/Gaudi!1176)
- Improve support for new style CMake projects (gaudi/Gaudi!1177)


## [v35r2][] - 2021-03-10
Just a minor bugfix release with changes required for
- ROOT 6.22 (updated PyROOT/cppyy)
- modernization of CMake configuration of LHCb projects
- use of new monitoring interfaces in LHCb Online system

Here is a summary of the changes (see the [full list of changes](https://gitlab.cern.ch/gaudi/Gaudi/compare/v35r1...v35r2)).

### Changed
- Allow use of local targets instead of imported ones (gaudi/Gaudi!1186)
- Improvements on `Monitoring::Hub::Entity` and accumulators (gaudi/Gaudi!1185)
- Improve support for new style `CMake` downstream projects (gaudi/Gaudi!1177)

### Fixed
- Add dynamic dependencies scan for `genreflex` dictionaries (gaudi/Gaudi#152, gaudi/Gaudi!1183)
- Supress warnings about `__nodiscard__` attribute in dictionary generation with ROOT 6.22 (gaudi/Gaudi!1182)
- Add custom pythonization callback to `SmartRefVector` (gaudi/Gaudi!1180)
- Fixed bug in Histogram filling (gaudi/Gaudi!1176)


## [v35r1][] - 2021-01-28
This is mostly a bugfix release, with a couple of backward incompatible changes in
Python `DataHandle` class (gaudi/Gaudi!1144, gaudi/Gaudi!1159) and deprecation warnings
from `IJobOptionsSvc`, which will be dropped in v36r0 (gaudi/Gaudi#140).

Here is a summary of the [full list of changes](https://gitlab.cern.ch/gaudi/Gaudi/compare/v35r0...v35r1).

### Changed
- DataHandle: use all members for `==` and improve unit test (gaudi/Gaudi!1159)
- Deprecate use of `IJobOptionsSvc` (gaudi/Gaudi#139, gaudi/Gaudi!1156)
- DataHandle: Remove `__add__` operators (gaudi/Gaudi#146, gaudi/Gaudi!1144)

### Added
- Add support to `DataWriteHandle` for writing (partially type erased) 'views' into the TES (gaudi/Gaudi!1151)

### Fixed
- Adapt tests to a change in TFile "file not found" error message (gaudi/Gaudi!1174)
- ARM Fixes (gaudi/Gaudi!1153)
- IncidentSvc: fix ever-growing incident map (gaudi/Gaudi!1164)
- Fix CF bug arising from empty sequence (gaudi/Gaudi#135, gaudi/Gaudi!1106)
- Re-enabled the installation of the `PartPropSvc` auxiliary files (gaudi/Gaudi!1172)
- Make iteration ordering predictable (gaudi/Gaudi!1169)
- StatusCode tweaks (gaudi/Gaudi!1171)
- GaudiToolbox: Fix generated `__init__` files to handle symlinks (gaudi/Gaudi!1170)
- Check result of `dynamic_cast<>` for null before dereferencing (gaudi/Gaudi!1168)
- Fix build instructions (gaudi/Gaudi#159, gaudi/Gaudi#161, gaudi/Gaudi!1162)
- Resolve "GAUDI_GENCONF_NO_FAIL option not working" (gaudi/Gaudi#160, gaudi/Gaudi!1161)
- Fix clang 10 warnings (gaudi/Gaudi!1166)
- Fix MacOS compilation (gaudi/Gaudi!1158)
- Do not set `Python_FIND_STRATEGY` (gaudi/Gaudi#157, gaudi/Gaudi!1157)
- Property: Catch all parsing errors (gaudi/Gaudi!1165)
- simplify `iid_cast` implementation (gaudi/Gaudi!1154)
- Monitor Algorithm instance misses (gaudi/Gaudi!1148)
- Fix GaudiPython classes (follows up gaudi/Gaudi!1116) (gaudi/Gaudi!1155)
- Fix py-formatting of exec (gaudi/Gaudi!1160)
- Fix Algorithm destructor invocation in multithreading applications (gaudi/Gaudi#150, gaudi/Gaudi!1149)

## [v35r0][] - 2020-11-10
This version features a complete rewrite of the CMake configuration. See gaudi/Gaudi!986 and gaudi/Gaudi!922 for details.

Here is a summary of the [full list of changes](https://gitlab.cern.ch/gaudi/Gaudi/compare/v34r1...v35r0).

### Changed
- Complete rewrite of CMake configuration in *modern* CMake (gaudi/Gaudi!986, gaudi/Gaudi!922)

### Fixed
- Restore use of `GENREFLEX_JOB_POOL` (gaudi/Gaudi#151, gaudi/Gaudi!1150)
- Improve resilience of CI build jobs (gaudi/Gaudi#149, gaudi/Gaudi!1146)
- Fix test checking the wrong thing (gaudi/Gaudi!1142)
- Resolve "test wrapper report logic is the wrong way around" (gaudi/Gaudi#3, gaudi/Gaudi!1132)
- Ignore relative paths when generating the run script (gaudi/Gaudi#147, gaudi/Gaudi!1145)
- Fix QMTest reference filename lookup (gaudi/Gaudi!1143)

## [v34r1][] - 2020-10-16
This is mostly a bugfix release meant as a checkpoint before the tag of [v35r0][]
(which will introduce the refactoring of the CMake configuration, gaudi/Gaudi!986, gaudi/Gaudi!922).

We anyway have some important changes:
- update of physics constants to match the current release of CLHEP (gaudi/Gaudi!1101)
- a new way of dealing with monitorable quantities like counters and histograms (gaudi/Gaudi!1112, gaudi/Gaudi!1113, gaudi/Gaudi!1129)
- `DataObjectHandleProperty` renamed to `DataHandleProperty` (gaudi/Gaudi!1091)
- allow services to *autoretrieve* tool handles (gaudi/Gaudi!1124)
- new helper class to recursively renounce inputs from all tools of an algorithm or tool (gaudi/Gaudi!1118, gaudi/Gaudi!1130, gaudi/Gaudi!1135)

Here is a summary of the [full list of changes](https://gitlab.cern.ch/gaudi/Gaudi/compare/v34r0...v34r1).

### Changed
- Autoretrieve `AlgTools` in `Services`, check for data deps (gaudi/Gaudi!1124)
- Change `DataObjectHandleProperty` to `DataHandleProperty` (gaudi/Gaudi!1091)
- Update units and constants (gaudi/Gaudi!1101)
- Deprecate `put` with a plain pointer as argument (gaudi/Gaudi!1086)

### Added
- Add helper class to renounce recursively inputs from all tools of an algorithm or tool (gaudi/Gaudi!1118, gaudi/Gaudi!1130, gaudi/Gaudi!1135)
- New monitoring facility for counters and histograms (gaudi/Gaudi!1112, gaudi/Gaudi!1113, gaudi/Gaudi!1129)
- Messages: Refine source field truncation (gaudi/Gaudi!1125)
- DataObjID: Add accessor for class name (gaudi/Gaudi!1126)

### Fixed
- Fixes for new ROOT/cppyy (gaudi/Gaudi!1116)
- Resolve "Use of (private) `ToolHandles` may trigger the configuration of spurious public tools" (#141, !1131)
- Fixes for clang builds (gaudi/Gaudi!1121)
- Add test reference files for AVX2/AVX512 builds (gaudi/Gaudi!1122)
- Avoid output file conflict in `MetaDataSvc` test (gaudi/Gaudi!1123)
- Use Boost filesystem instead of std::fs with clang 10 (gaudi/Gaudi!1120)
- Tweak leak sanitizer suppressions for Cling, XrootD and TStreamerInfo with LCG97a (gaudi/Gaudi!1104)
- IUpdateManagerSvc: do not specify unnecessary template arguments (gaudi/Gaudi!1090)
- Update some python examples to python 3 syntax (gaudi/Gaudi!1088)
- Test for the scheduler hang on alg exceptions (gaudi/Gaudi!979, gaudi/Gaudi!1078, gaudi/Gaudi!1107)
- Check build warnings in GitLab CI  (gaudi/Gaudi!1109)
- Remove deprecation warnings on old `IJobOptionsSvc` (gaudi/Gaudi!1114)
- Explicitly flush standard output in `MessageSvc::finalize()` (gaudi/Gaudi!1117)
- Use `Gaudi/Property.h` instead of `GaudiKernel/Property` (gaudi/Gaudi!1105)
- Algorithm state profiling (gaudi/Gaudi!1072)

## [v34r0][] - 2020-08-04
This is a release meant to introduce a major rewrite of the *Job Options Service*, as described in the merge request gaudi/Gaudi!577, plus, of course, some fixes.

### Changed
- Bump version to v34r0 (gaudi/Gaudi!1096)
- Redesign of job options management (gaudi/Gaudi!577, gaudi/Gaudi#105)
- Re-apply gaudi/Gaudi!1064: Isolate sub-slot data from the parent slot (gaudi/Gaudi!1095)

### Added
- Add CopyInputStream (gaudi/Gaudi!1077, gaudi/Gaudi#102)

### Fixed
- FMT Library Usage Improvement (gaudi/Gaudi!1103)
- Minor fixes for Clang 10 build, adapt BinaryTagUtils to allow compiler version >10 (gaudi/Gaudi!1097)
- Do not tinker with output file names in GaudiMP (gaudi/Gaudi!1098)
- Add support for special LCG versions (gaudi/Gaudi!1099)
- Fix Python 3 compatibility issues (gaudi/Gaudi!1102, b87519600879cde3be7694d9fd7567c6efd8db1c)
- Protect messages in event loop (gaudi/Gaudi!1100)

## [v33r2][] - 2020-06-19
This is a bugfix release with just a couple of minor backward compatible improvements.

We also updated the LCG baseline version to [LCG 97a](http://lcginfo.cern.ch/release/97a/) (ROOT 6.20/06).

This is the last release with the legacy CMake configuration. From the next release (v34r0)
we will use a modern CMake configuration (see gaudi/Gaudi!922 and gaudi/Gaudi!986 for details).

### Added
- Improve event context extension management (gaudi/Gaudi!1080)
- Introducing Set-semantics (gaudi/Gaudi!1066)
- Make gitlab use cpp syntax highlighting for icpp files (gaudi/Gaudi!1057)

### Fixed
- Fixes for ROOT master (gaudi/Gaudi!1071)
- Use fmtlib instead of `boost::format` (where possible) (gaudi/Gaudi!1046, gaudi/Gaudi#112)
- Conditions alg test, with stall debug info (gaudi/Gaudi!1092)
- Make sure the TES is cleaned by `EventLoopMgr` before finalize (gaudi/Gaudi!1082, LHCBPS-1850)
- Fix race condition between tests (gaudi/Gaudi!1074)
- Fix propagation of `StopIteration` exception (gaudi/Gaudi!1093, gaudi/Gaudi#129)
- Update HiveDataBroker to use C++20 ranges if available. (gaudi/Gaudi!1089)
- Fixes for C++20 (gaudi/Gaudi!1085)
- Fix thread-safety problem in GaudiHandle (gaudi/Gaudi!1084)
- Misc. sanitiser improvements (gaudi/Gaudi!1081)
- Make `GaudiHandleArray.__str__` consistent with `GaudiHandle.__str__` (gaudi/Gaudi!1070)
- Fix trivial typo in message (gaudi/Gaudi!1087)
- `GaudiConfig2`: fix unpickling of derived Configurables (gaudi/Gaudi!1076, gaudi/Gaudi#124)
- Remove data flow dumps or make them configurable (gaudi/Gaudi!1075)
- Change `StatusCode::orThrow` so that the return value can be ignored (gaudi/Gaudi!1073, gaudi/Gaudi#118)
- Fix bugs in `ThreadPoolSvc` (gaudi/Gaudi!1068)
- Sequence semantics update (gaudi/Gaudi!1069)
- Remove now unused `ATLAS_GAUDI_V21` and `HAVE_GAUDI_PLUGINSVC` definitions (gaudi/Gaudi!1062)
- Few fixes to `GaudiConfig2` (gaudi/Gaudi!1061)
- Fix compatibility with C++ GSL 3 (gaudi/Gaudi!1063, gaudi/Gaudi#121)
- Consolidate and optimize scheduling of blocking tasks (gaudi/Gaudi!1051)
- Do not run public headers build test on generated headers (gaudi/Gaudi!974)
- Add array `operator<<` into `SerializeSTL.h` (gaudi/Gaudi!1049)
- Dereference instead of `operator*` in `get_from_handle` to enable `Gaudi::Ranges` in `MergingTransformer`s (gaudi/Gaudi!1047)
- Fixes for `GetHostBinaryTag` (gaudi/Gaudi!1058)
- Remove unused capture of `this` in `MultiTransformerFilter` (gaudi/Gaudi!1059)
- Fix deprecated copy constructor warning in `StreamBuffer::ContainedLink` (gaudi/Gaudi!1060)
- `AlgExecStateSvc`: require minimum state size to be 1 (gaudi/Gaudi!1055)
- `IncidentSvc`: improve error reporting (gaudi/Gaudi!1054)
- Remove mention of deprecated `tbb::recursive_mutex` (gaudi/Gaudi!1053)

## [v33r1][] - 2020-03-23
This release contains multiple fixes and some ABI changes, in particular:
- `StatusCode` values not checked now produce a compile time warning.
- some interfaces have been changed to accept `std::string_view` instead of `const std::string&`

By default, Gaudi now uses LCG 97 (ROOT 6.20/02).

### Changed
- Removed `FindXercesC.cmake` now that new versions of Xerces are integrated with CMake (!1048)
- Add `[[nodiscard]]` attribute to `StatusCode` (!763)
- Use local memory pool in EvtStoreSvc (!1026)
- Deprecate use of `AnyDataHandle` (!1029)
- Cleanup some string handling & remove long deprecated functions (!1016)
- confDB2: Use 'PublicToolHandle', 'PrivateToolHandle' and 'ServiceHandle' instead of GaudiHandleBase as cpp_type (!1034)

### Added
- Add options to EvtStoreSvc to restrict registering addresses (#84, !1032)

### Fixed
- Make formatting check more stable and fast (!1050)
- Fix propagation of `GaudiSequencer` `RootInTES` (#94, !990)
- Fix handling of const vector in `DataObjectHandle` for `MergingTransformer` (!1045)
- Minor fixes to build on MacOS (!1044)
- Avoid explicit call to `EnableAutoLoading` for ROOT > 6.18 (!1036)
- Use PyROOT nullptr instead of None (1035)
- Support `DataObjectHandle<Gaudi::NamedRange_<T>>` (!1043)
- AlgExecStateSvc: Remove a fatal message and minor cleanups (!1037)
- Improve memory management in `ParticlePropertySvc` (!1040)
- JobOptionSvc: Fix DUMPFILE option (!1041)
- Resolve "GaudiConfigDB2: Fragile handling of templated components" (#115, !1042)
- Prefer `std::scoped_lock` over `lock_guard` (!1030, !1038)
- Reduce dynamic allocation in `GaudiKernel/Time.h` (!1033)
- Allow legacy algorithms to work with LHCb condition handles (!1031)
- Fix Cling warnings when using `GaudiPython::Helper` struct (!1028)
- Define a module `__spec__` for Configurables (!1027)
- clang requires -ffp-contract=fast with -mfma to actually enable FMA instructions (!1022)
- genconf: Fixing the handling of NAN (!1025)

## [v33r0][] - 2019-12-16
This major release of Gaudi contains additions, improvements and fixes, but most of all it adds
the agreed on copyright statement and license:

> © 1998-2019 CERN for the benefit of the LHCb and ATLAS collaborations,
> Apache version 2 license

Among the new features I'd like to highlight:
- new Python Configurables implementation (!721)
- experimental `Gaudi::Accumulators::Histogram<...>` (!1020)
- `StatusCode::{andThen|orElse|orThrow}` chaining functions (!988)

### Changed
- Enable sse 4.2 by default for clang >= 6.0 (!1019)
- Use gcc9 in Gilab-CI builds (!1013)
- Remove begin/endRun methods (!1008)
- Make `HistogramPersistencySvc` a little quieter (!992)
- Reorganization of Counters headers (!1006)
- Add new `StatusCode` category to return *filter passed* states from functional algorithms (!981)
- Use `xenv` 1.0.0 if not available from the system (!984)
- Remove const-incorrect `ToolHandle`s exception for ATLAS (!978)

### Added
- Set Gaudi copyright and license (!1018)
- Add experimental support for histograms as counters (!1020)
- Add detection of strongly connected components in the data flow precedence rules (!998)
- Debug output for a stall expecting conditions data (!994)
- Add PRG validators for detection of unconditional "editing" of data objects (!980)
- Prototype for a renewed Python Configurables implementation (!721)
- Add helpers to chain `StatusCode` dependent executions (!988)
- Update `THistSvc` to support `TEfficiency` (!1011)
- Support bulk increment of `BinomialAccumulator` (!999)

### Fixed
- `genconf`: fix quoting of strings containing quotes (!1023)
- Ignore unicode decode errors in test stdout (!1021)
- Do not use `xenv` from LCG (!1005)
- Properly escape strings with embedded quotes in `Gaudi::Utils::toStream` (!1012)
- Detect ROOT C++ standard from `ROOTConfig.cmake` (!985)
- Adjust clang warning suppression pragmas in `Transformer.h` (!1014)
- Improve scheduler performance with fewer calls to updateState (!870)
- `Gaudi::Functional`: Add possibility to query input/output location by type (!1009, !1015)
- Enable `Gaudi::Functional::Transformer<Result(const EventContext&)>` (!1007)
- More precise message for multiple algorithms having the same output in `HiveDataBroker` (!1003)
- Add flag to turn on/off use of `std::filesystem` (!987)
- `IoComponentMgr`: Only release components during finalize (!1004)
- Allow calling `f(std::string_view)` with a `Gaudi::Property<std::string>` (!1002)
- Specify file encoding when reading (!1000)
- Suppress printout of unused `MsgCounter` instances (!996)
- Do not print `SequencerTimerTool` header in finalize if there are no timing results (!997)
- Support for latest TBB and fixes for C++GSL and Range-v3 (!982)
- Fixes for "defects" detected by Coverity (!939)

## [v32r2][] - 2019-09-27
This is mostly a bugfix release, but there are nonetheless a couple of
important changes:
- now Gaudi can be used with Python 3 (#56)
- the `IAsyncEventProcessor`experimental interface introduced in v32r0 (!878)
  has been replaced with `IQueueingEventProcessor` (!966)
- it's now possible to get type information from Python version of `DataHandle`s

### Changed
- Replace `IAsyncEventProcessor` with `IQueueingEventProcessor` (!966)

### Added
- GaudiKernel `instructionsetLevel`: Add additional AVX512 levels (!954)
- Add Python 3 support (#56, !875, !975, #88, !976)
- Add vecwid256 microarchitecture option to enable `-mprefer-vector-width=256` (!965)
- Add type information to Python representation of `DataHandle`s (!951)

### Fixed
- Backward compatible interface of `IAlgorithm` for `GaudiPython` (#75, !977)
- Misc fixes for `GaudiMP` (#87, #75, !973)
- Remove unneeded change in refactoring of TES handling (#70, !971)
- Various ToolHandleArray bug fixes (!960)
- Functional ranges v3 0.9.x warning suppression (!968)
- Fix clang `-Wpotentially-evaluated-expression` warning (!970)
- Switch from Boost test minimal (deprecated) to single header variant (!948)
- Fixes for MacOS (!956)
- Make `ContainedObject` assignment consistent with copy construction (!967)
- `THistSvc::io_reinit`: Handle case of empty new filename (!959)
- `EventSelector` - Always set context ptr to null on release (!961)
- Minor improvements to sanitizers (!955)
- `ChronoStatSvc` - Clear maps in finalize (!958)
- Minor updates to `Gaudi::Functional` implementation (!952)
- `THistSvc`: Fix crash in MP if root file already exists (!949)
- Fix gcc9 warnings (!962)

## [v32r1][] - 2019-07-18
Bugfix release, with some backward compatible changes, mostly meant to pick up
[LCG 96](http://lcginfo.cern.ch/release/96/) and [ROOT 6.18/00](https://root.cern.ch/content/release-61800).

**Note**: Because of the updated version of Boost in LCG 96, you should use a recent version of CMake (>= 3.14).

### Changed
- Add algorithm name to warning in `HiveDataBroker` (!923)
- Make `Configurable.getGaudiType` a `classmethod` (!929)
- Prefer `xyz_v<T>` over `xyz<T>::value`, and `xyz_t<T>` over `typename xyz<T>::type` (!925)
- Prefer `std::{variant,optional}` over `boost::{variant,optional}` (!926)

### Added
- Specify `JOB_POOL` for `genreflex` custom commands (!933)
- Add an example `MergingTransformer` algorithm (!934)
- Add loop unroll hint macros to `GaudiKernel/Kernel.h` (!931)
- Add `MsgCounter` (!921)
- Introduce a `MergingMultiTransformer` (!901)

### Fixed
- Removed a few unused `.cpp` files (!945)
- Print counters in Gaudi::Algorithm::finalize (!943, !946, !947)
- Make asynceventprocessor tests more stable (!940)
- Small fixes to toolchain (!938)
- Use the `AlgContext` guard constructor without `EventContext` for single thread (!973, #72, #73)
- Hide spurious warning from `clang-8` (!941)
- Check that the `clang-format` command found can be executed (!935)
- Improve scheduler stall debug output (!930)
- Fix `CMake` modules test on special architectures (!927)
- Fix handling of strings with quotes in properties (!919)
- Remove reference to removed `gaudimain.runSerialOld` (!918)
- Restore backward compatibility after !878 (!917)
- Revert !869: *Create a queue for all schedule-able algorithms* (!924)
- Add `GaudiKernel` linkage to Counters unit test (!920)
- Misc. sanitizer fixes (!916)
- Fix `distcc`/`icecc` support (!911)
- Made the `LibLZMA` dependency in `GaudiKernel` optional (!909)
- `GaudiKernel`: check *likely* macros before defining them (!912)
- Fix `IOpaqueAddress` lifetime in `EvtStoreSvc` (!914)

## [v32r0][] - 2019-05-18
This release features many fixes and improvements, but also a few backward incompatible changes:
- removed  `GaudiGSL` package (in preparation for the licensing under Apache 2) (!879)
- change of `IEventProcessor` interface (!877)
- change (const correctness) of custom containers interfaces (!896)
- removed a few unused components: `HLTEventLoopMgr` (!876), `AlgErrorAuditor` (!874)
- drop support for Python *custom event loop* in `gaudirun.py` (!878)

Among the various additions you can find:
- `Counter`-based timers (!787)
- example of an interface for accessing conditions, which require experiment specific implementation (!838)
- a new interface (`Gaudi::Interfaces::IAsyncEventProcessor`) to allow decoupling of
  the main thread from the event processing thread(s) (!878)
- a simplified application steering class (`Gaudi::Application`) (!878)

### Changed
- Update `clang-format` to 8 (!872)
- Factor TES path related code out of `GaudiCommon` (!904)
- More explicit management of `EventContext` in `IEventProcessor` (!877)
- Small clean up in `EventLoopMgr` implementations (!876)
- Remove `GaudiGSL` (!879)
- Do not return non-const pointers to elements of const containers (!896)
- Drop backwards compatibility code (!883, !900)
- `HiveDataBroker`: throw exception in case of same output locations in two different algorithms (!858)
- Delete `AlgErrorAuditor` (!874)
- `PrecedenceSvc`: demote 'Verifying rules' message to debug (!873)
- Replace `boost::string_ref` with `std::string_view` (!859)

### Added
- Add optional extension of `EventProcessor` for asynchronous processing (!878)
- Add example of `ConditionAccessorHolder` implementation for integration in Functional (!838)
- Bits for the cross-experiment study on heterogeneous workflows (!828)
- Generalize `Gaudi::Functional` to support LHCb-style conditions handles (!899)
- Add a synthetic performance stress test for the scheduler (!865)
- New Minimal Event Store: `EvtStoreSvc` (!882)
- Add Counter-based timers (!787)
- Add support for `Gaudi::Algorithm` as base class of `Functional` algorithms (!897)
- Create a queue for all schedule-able algorithms (!869)
- Add support for specific architectures in BINARY_TAG (!853)
- Add `getIfExits` for `DataHandle`s with `AnyDataWrapper` (!854)
- Add support for `std::chrono::duration` in counters (!849)
- Add the possibility to ask for Mode in python data handle property (!845)

### Fixed
- Tweaks to `Gaudi::Functional` (!903)
- `HiveDataBroker`: Improve error message when unknown requested input (!906)
- Avoid copy of `EventContext` in `Gaudi::Utils::AlgContext` (!902)
- Reverse order of tbb `task_scheduler_init` and `global_control` (!895)
- Make `StatusCodeSvc` thread-safe (!885)
- `ThreadPoolSvc`: prefer `std::unique_ptr` (!889)
- Ensure thread termination tools only run in initialized threads (!887)
- Updates for MacOS and clang (!888, !894, !893)
- Enable `std::iterator_traits<vector_of_const_<T>::iterator>` (!855)
- Fix `MessageSvc::reinitialize` (!871)
- Fixes to `EventIDRange` (!860)
- `ApplicationMgr`: Call all state transition for `MessageSvc` and `JobOptionsSvc` (!866)
- Fix tunneling of CF decisions to inactive graph regions in multi-parent configurations (!863)
- Use `[[fallthrough]]` attribute instead of the _fallthrough_ comment (!862)
- Restructure PRG sources and add visitor for Concurrent/Prompt CF inconsistency detection (!861)
- Sort data dependencies in `HiveDataBroker` debug printout (!868)
- Avoid displaying unused Binomial counters (!830)
- Python 2 & 3 compatibility (!832, !852)

## [v29r5][] - 2019-03-06
This is a bugfix release only to fix a warning with the most recent version of
CMake (3.13), see the changes on
[Gitlab](https://gitlab.cern.ch/gaudi/Gaudi/compare/v29r4...v29r5).

## [v31r0][] - 2019-02-11
The main reason for this major release is to the change of the `Algorithm` base
class with a re-entrant `execute` method (#47, !703). For backward compatibility the
base class for algorithms is `Gaudi::Algorithm`, while the name `Algorithm` in
the top level namespace is used for a backward compatible implementation. This
change also required a backward incompatible change in the `IAlgorithm`
interface, so some code may require adaptation.

We also took the occasion to update the version of `clang-format` we use from
3.9 to 7, and to switch Python formatting from `autopep8` to `yapf` (!788).
Because of the differences (fixes and new features) in the versions of
`clang-format`, we also updated the style rules.

As of this version, Gaudi requires C++17 compatible compiler.
C++14 compatibility is not required in merge requests, nor guaranteed on the
_master_ branch.

On top of that, we have the usual collection of minor fixes and improvements.

### Changed
- Use gcc 8 instead of gcc 7, and drop gcc 6.2 in CI jobs (!836)
- Make new counters work with Gaudi::Algorithm (#57, !834, !839)
- Update clang-format version and style rules (!788)
- Make `DataObjectHandle::{put,getOrCreate}` const (!833)
- Simplify IAlgExecStateSvc interface (!775)
- Simplify Algorithm constructor (!766)
- Improve the scheduler's execution flow simulator and fix the intra-event occupancy logger (!819)
- Reentrant Algorithm base class (#47, !703)

### Added
- Introduced `CPUCrunchSvc` (!840)
- Added a boolean parameter to turn on verbose view algorithm status (!835)
- Added `MsgStream` support for counters (!826)
- Message: Add option to print full event ID (!824)
- IoComponentMgr: Add interface to retrieve all filenames of component (!823)
- Add example for `Consumer<void()>` (!797)

### Fixed
- Fix lookup/use of `nosetests` for LCG 95 (!842)
- Check coding conventions in _build_ stage of Gitlab-CI (!848)
- Make `gaudi_add_compile_test` also work for succeeding compilations (!844)
- Fix build of Gaudi with LCG 95rc1 in ATLAS context (!847)
- Explicitly define `StatusCode` constants (!841)
- Fix handling of `EventContext` in `Gaudi::Functional::Transformer` arguments (!837)
- `Extensions` to allow `EventIDRanges` limited by both time-stamps and run/LB pairs (!831)
- Improve ROOT dictionary dependency computation (!825)
- Fix issues in preparation for LCG 95 (!820)
- Improve QMT test wrapper (!812)
- Improvements for tests (!812, !817)
- Fixes/workrounds for thread-safety (!815, !829)
- Code clean up (!808, !811, !814, !809, !827, !843)
- Fixes to thread local initialization (!816, !807)


## [v30r5][] - 2018-11-15
This release is mainly to revert !462 (Reimplemenation of `DataHandle`), which
caused problems in ATLAS code.

**Supersedes [v30r4](https://gitlab.cern.ch/gaudi/Gaudi/tags/v30r4)**

### Changed
- refer error in databroker when multiple algorithms declare the same output
  and remove some error messages (!799)
- Remove redundant code from `GaudiKernel/StdArrayAsProperty.h` (!790)
- Use generic `boost::callable_traits` over hand-rolled solution (!785)
- Revert "Reimplementation of `DataHandle` (!462)" (!794)

### Added
- Added printing of Inputs/Outputs for `HiveDataBroker` in debug mode (!801)
- Support Boost >= 1.67 Python library name convention (!743)

### Fixed
- Reduce dependency on LHCb env tools in CI jobs (!805)
- Make sure algorithms managed by `AlgorithmManager` are correctly initialized and started (!804)
- `test_LBCORE_716`: Use the default linker and not the system linker (!783)
- `CountersUnitTest`: Fix C++14 compiler warning (!795)


## [v30r4][] - 2018-11-02 [YANKED]
Improvements, modernization and fixes.

### Changed
- Reorganization of Gaudi::Parsers code (!759)
- Update LCG to 94 and Gaudi version to v30r4 (!776)
- Update minimum required CMake version to 3.6 (!789)
- Remove m_event_context from `Algorithm` (!784)
- Reimplementation of `DataHandle` (!462)
- Improve extension API in `EventContext` (!770)
- Change return type of interger counters operations, like _mean_, to float (!786, #50)
- Clean up `IDataProviderSvc` and `IDataManagerSvc` interfaces (!674)
- Avoid printing empty counters (!777)
- Use `unique_ptr` for `EventContexts` (!732, #37)
- `ConcurrencyFlags`: move setting from `AvalancheScheduler` to `HiveWhiteBoard` (!726)
- Introduce a generic `IDataStoreAgent` implementation (!661)
- `MetaDataSvc`: save data for all clients of the `JobOptionsSvc` (!720)
- Adding actual type of object in data store to error messages (!715)

### Added
- Add `Gaudi::Property` constructors which accept an update handler (!769)
- Optionally capture and print exception backtrace (!653)
- Add build and runtime support for gcc/clang sanitizers (!744)
- Add debug builds to Gitlab-CI and other improvements to CI configuration (!756)
- Introduce `IDataBroker` interface, and `HiveDataBroker` implementation (!685, !739)
- Added an accumulate helper function to new counters (!717)

### Fixed
- `HiveWhiteBoard::freeStore`: check whether slot was already free (!779, #49)
- Fix segfault when scheduling `EventViews` (!781)
- Fixed bug in `BinomialCounter` when using buffer (!764)
- Clarify scalar `operator()` signature in `MultiScalarTransform` (!755)
- Fix potential race condition in `TimelineSvc` (!750)
- Implicitly convert `DataObjectHandleBase` to `str` properties (!773)
- Filter out install and build files from `make apply-formatting` (!747, )
- Fixed issues reported by gcc/clang sanitizers (!749, !757, !758, !752, !751, !746, !772, !753)
- Make sure a test fails if its reference file is not found (!734)
- Fix Floating Point Exception in `counters.h` (!760)
- Make the CMake tests more resilient to symlinks (!742)
- Add support for versioned ROOT libraries (!737)
- Make event views bookkeeping thread-safe (!729, #36)
- Avoid using a (possibly invalid) `EventContext` pointer (!727)
- Mark dependencies as required when the build requires them (!731)
- Use std::filesystem only with C++17 (!738)
- Fixed indentation of new counters to be backward compatible (!717)
- Fixed error handling of `qmt` parsing errors (!714)
- Stop profiling on finalize if needed (!713)
- `THistSvc`: fix memory corruption in `deReg(string)` (!728)
- Avoid possible memory corruption in `PluginService` (!733)
- Added correct `vector_of_const_::operator[]` and ::at (!710)

### Clean up
- Make `VectorMap` `nothrow_move_constructible` (!791)
- Fix some gcc 8 warnings (!782)
- Remove unused mutex member in `Algorithm` (!767)
- Replaced invalid `std::forward` with `std::move` in `PluginService` (!745)
- Counters: improve doxygen (!754)
- Minor code clean up (!408, !740, !774)


## [v30r3][] - 2018-08-01
Improvements, modernization and fixes.

### Deprecated
- Print warning if begin/endRun are used in serial jobs (!666)
- Fully deprecate `DeclareFactoryEntries.h` (!648)

### Changed
- Implement error detection for Hive scheduler/eventloopmgr (!706)
- Modernize memory management in `PrecedenceRulesGraph` (!684)
- Simplify `HLTEventLoopMgr` (!686)
- Rewrite of `PluginService` in modern C++ (!709)
- Sort uids map before printing the content at finalize (in DEBUG) (!702)
- Remove `NTUPLEINFO` (!688)
- Revert `IRegsitry` modification from !604 (!704)
- Move to event-wise stall detection (!690)
- Avoid superfluous visitor-to-scheduler handovers of in-view DR algorithms (!689)
- Add set-to-set lookups for faster `AlgsExecutionStates` matching (!687)
- `FileMgr`: replace integer with bitset (!667)
- Enable top-level 3T dumps for event views (!675)
- Add support for multiple CF parents to 3T (!672)
- Applied new formatting (see !651, !448)
- Remove `DataHandle::commit()` (!625)
- Modernize Registry usage in (Ts)DataSvc (!604, #5)
- Improve Gitlab-CI configuration (!651, !448)
- Implemented a new property for IoComponentMgr to hold search patterns for
  direct I/O input file names (!646)
- Allow retrieval of const services, lost with !526 (!647)
- Add renamePFN and deletePFN methods to FileCatalog (!645)
- Do string conversion in stream operator for `AlgsExecutionStates::State`
  (!643)
- Use `apply` in `Gaudi::Functional` (!622)

### Fixed
- Fixes for clang build (!724)
- Fix dependency of generated PCM files (!705)
- Fix tests in special configurations (!701)
- Fix asynchronous task scheduling (!697)
- Make sure we do not use `ninja` from LCG (!695)
- Increase timeout for event view tests (!696)
- Fix message service format in `GaudiMP` (!694)
- `CommonAuditor`: only print `CustomEventType` deprecation warning if the property is used (!691)
- Fix for crash when events are deleted while view algorithms are still running (!670)
- Fix environment for Gitlab-CI
- Unset `GIT_DIR`/`GIT_WORK_TREE` before cloning `xenv` (!669)
- Add test and fix of version propagation in KeyedContainer move (!663, #27)
- Fixed the list of files used for formatting check in Gitlab-CI (!664)
- Avoid (false positive) clang warning (!656)
- Handle incompatible values for DataObjectHandleBase props (!650)
- Fixed bug in THistSvc introduced with !594 (!652)

### Added
- Add support for `EventContext` as input to `Gaudi::Functional` algorithms (!671)
- Add `operator()` to `Property` (!679)
- Add producer for `KeyedContainer` and vector to `GaudiExamples` (!673)
- Implementation of new counters classes (!629, !676, !677)
- [Change log](CHANGELOG.md) (!649)

### Clean up
- Simplify `Property` forwarding functions (!683)
- Simplify counter implementation (!682)
- Update C++17 / lib fundamentals v2 implementations (!681)
- Modernize `GaudiPython` (!680)
- Modernize `RootCnv` (!660)
- Modernize `RootHistCnv` (!659)
- Protect logging and clean up headers in HiveSlimEventLoopMgr (!692)
- Remove unused variables in Algorithm (!668)
- Remove unreferenced code (!658)


## [v28r2p1][] - 2018-06-15
Bugfix release

### Fixed
- Add test and fix of version propagation in KeyedContainer move (!665, #27)

### Added
- Gitlab-CI configuration (!665, backport from master)


## [v29r4][] - 2018-04-17
Bugfix release.

### Fixed
- Add test and fix of version propagation in KeyedContainer move (!662, #27)
- Handle incompatible values for DataObjectHandleBase props (!654)

### Changed
- Improve Gitlab-CI configuration (!655, backport of !651)


## Old versions
Details about old versions of the project can be found in the
[ReleaseNotes](ReleaseNotes) folder and in the `release.notes` files in
[GaudiRelease/doc](GaudiRelease/doc).


[v36r12]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r12
[v36r11]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r11
[v36r10]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r10
[v36r9]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r9
[v36r8]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r8
[v36r7]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r7
[v36r6]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r6
[v36r5]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r5
[v36r4]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r4
[v36r3]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r3
[v36r2]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r2
[v36r1]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r1
[v36r0]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v36r0
[v35r4]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v35r4
[v35r3]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v35r3
[v35r2]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v35r2
[v35r1]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v35r1
[v35r0]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v35r0
[v34r1]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v34r1
[v34r0]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v34r0
[v33r2]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v33r2
[v33r1]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v33r1
[v33r0]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v33r0
[v32r2]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v32r2
[v32r1]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v32r1
[v32r0]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v32r0
[v31r0]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v31r0
[v30r5]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v30r5
[v30r4]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v30r4
[v30r3]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v30r3
[v29r5]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v29r5
[v29r4]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v29r4
[v28r2p1]: https://gitlab.cern.ch/gaudi/Gaudi/-/releases/v28r2p1

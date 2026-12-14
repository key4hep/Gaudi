// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/Sleep.h>
#include <chrono>
#include <thread>

namespace Gaudi {

  void Sleep( int sec ) { std::this_thread::sleep_for( std::chrono::seconds( sec ) ); }

  void NanoSleep( long long nsec ) { std::this_thread::sleep_for( std::chrono::nanoseconds( nsec ) ); }
} // namespace Gaudi

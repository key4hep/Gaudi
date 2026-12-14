// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Gaudi/Timers/GenericTimer.h>
#ifdef __x86_64__
#  include <Gaudi/Timers/RdtscClock.h>
#endif // __x86_64__

#include <chrono>

namespace Gaudi {
  /**
   * Default timer using a standard clock with microsecond precision
   *
   * \see Gaudi::Timers::GenericTimer
   */
  using Timer = Timers::GenericTimer<std::chrono::high_resolution_clock, std::chrono::microseconds>;

  /**
   * Fast RDTSC-based timer with microsecond precision
   *
   * \see Gaudi::Timers::GenericTimer
   * \see Gaudi::Timers::RdtscClock
   */
#ifdef __x86_64__
  using FastTimer = Timers::GenericTimer<Timers::RdtscClock<std::chrono::microseconds>, std::chrono::microseconds>;
#else
  using FastTimer = Timers::GenericTimer<std::chrono::high_resolution_clock, std::chrono::microseconds>;
#endif // __x86_64__
} // namespace Gaudi

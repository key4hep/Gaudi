// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

namespace Gaudi {

  /// Simple sleep function.
  /// @author Marco Clemencic
  void Sleep( int sec );

  /// Small variation on the sleep function for nanoseconds sleep.
  /// @author Marco Clemencic
  void NanoSleep( long long nsec );
} // namespace Gaudi

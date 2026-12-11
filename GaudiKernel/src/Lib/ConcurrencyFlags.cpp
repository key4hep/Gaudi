// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/ConcurrencyFlags.h>

namespace Gaudi {
  namespace Concurrency {

    std::size_t ConcurrencyFlags::n_threads{ 0 };
    std::size_t ConcurrencyFlags::n_concEvts{ 0 };
    std::size_t ConcurrencyFlags::n_procs{ 0 };
  } // namespace Concurrency
} // namespace Gaudi

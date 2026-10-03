/***********************************************************************************\
* (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations       *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#pragma once

// Synthetic seeding policy for examples of the public RNG handle.
#include <Gaudi/Functional/RandomServiceHandle.h>

namespace Gaudi::TestSuite::Providers {
  using namespace Gaudi::Functional::Random;
  // Test-only name retained for the examples. The seed specification is the
  // public event-context policy, so references cannot drift from it.
  template <typename Base>
  using SyntheticRandomSeeds = EventContextRandomSeeds<Base>;

} // namespace Gaudi::TestSuite::Providers

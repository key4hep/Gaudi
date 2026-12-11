// SPDX-FileCopyrightText: 2026 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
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

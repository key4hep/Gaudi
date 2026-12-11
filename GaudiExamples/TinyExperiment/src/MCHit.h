// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <vector>

namespace Gaudi::Example::TinyExperiment {

  /**
   * most simple MC Hit ever : in 2D space, and thus fully defined by x and y
   */
  struct MCHit {
    float x, y;
  };

  using MCHits = std::vector<MCHit>;

} // namespace Gaudi::Example::TinyExperiment

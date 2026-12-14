// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <vector>

namespace Gaudi::Example::TinyExperiment {

  /**
   * most simple Hit ever : in 2D space, and thus fully defined by x and y
   */
  struct Hit {
    float x, y;
  };

  using Hits = std::vector<Hit>;

} // namespace Gaudi::Example::TinyExperiment

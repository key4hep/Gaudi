// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// STL includes
#include <vector>

namespace Gaudi::Example::TinyExperiment {

  /**
   * most simple Track ever : in 2D space, starting from the origin and thus
   * fully defined by an angle theta
   */
  struct Track {
    float theta;
  };

  using Tracks = std::vector<Track>;

} // namespace Gaudi::Example::TinyExperiment

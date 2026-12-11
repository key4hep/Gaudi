// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <vector>

namespace Gaudi::Example::TinyExperiment {

  /**
   * most simple MC Track ever : in 2D space, starting from the origin and thus
   * fully defined by an angle theta
   */
  struct MCTrack {
    float theta;
  };

  using MCTracks = std::vector<MCTrack>;

} // namespace Gaudi::Example::TinyExperiment

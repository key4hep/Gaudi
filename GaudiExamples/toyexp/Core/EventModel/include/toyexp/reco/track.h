/***********************************************************************************\
* (c) Copyright 2024-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#pragma once

#include <cstdint>

namespace toyexp::reco {
  /// A reconstructed straight-line trajectory: x(z) = x0 + tx * z, y(z) = y0 + ty * z
  struct track {
    /// Position (mm) at z = 0
    double x0, y0;
    /// Slopes dx/dz and dy/dz
    double tx, ty;
    /// Number of digits (one per plane at most) used to build the track
    std::uint32_t n_digits;
  };
} // namespace toyexp::reco

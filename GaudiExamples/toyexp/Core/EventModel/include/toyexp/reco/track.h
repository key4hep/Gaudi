// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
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

// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/Point3DTypes.h>
#include <cstdint>

namespace toyexp::mc {
  /// Energy deposition of a particle in a detector sensitive volume
  struct hit {
    /// Id of the detector sensitive volume.
    std::uint32_t detector_id;
    /// Position of the hit in the global reference frame
    Gaudi::XYZPointF position;
    /// Energy deposited by the particle (in MeV)
    float energy;
  };
} // namespace toyexp::mc

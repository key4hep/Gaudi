// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/Point3DTypes.h>
#include <cstdint>
#include <vector>

namespace toyexp::mc {
  /// Details of a decay vertex
  struct vertex {
    /// Unique id of the vertex in the event
    std::uint32_t id;
    /// List of particles entering the vertex (unique ids)
    std::vector<std::uint32_t> incoming_particles;
    /// List of particles exiting the vertex (unique ids)
    std::vector<std::uint32_t> outgoing_particles;
    /// Position of the vertex in the global reference frame
    Gaudi::XYZPointF position;
  };
} // namespace toyexp::mc

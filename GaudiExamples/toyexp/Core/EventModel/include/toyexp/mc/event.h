// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "particle.h"
#include "vertex.h"
#include <cstdint>
#include <optional>
#include <vector>

namespace toyexp::mc {
  /// The Monte Carlo truth of an event. Plain data classes (no Gaudi base class
  /// needed): the dictionary of the library is all that is needed to store them.
  struct event {
    /// All vertices in the event
    std::vector<vertex> vertices;
    /// All particles in the event
    std::vector<particle> particles;

    /// Get the pointer to the vertex instance by id. Return nullptr if not found
    const vertex* get_vertex( std::uint32_t vertex_id ) const;
    /// Get the pointer to the particle instance by id. Return nullptr if not found
    const particle* get_particle( std::uint32_t particle_id ) const;

    /// Return the list of vertices without incoming particles
    std::vector<std::uint32_t> get_primary_vertices() const;
  };
} // namespace toyexp::mc

// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <algorithm>
#include <ranges>
#include <toyexp/mc/event.h>

namespace toyexp::mc {
  const vertex* event::get_vertex( std::uint32_t vertex_id ) const {
    if ( auto it = std::find_if( begin( vertices ), end( vertices ),
                                 [vertex_id]( const vertex& v ) { return v.id == vertex_id; } );
         it != end( vertices ) ) {
      return &*it;
    } else {
      return nullptr;
    }
  }

  const particle* event::get_particle( std::uint32_t particle_id ) const {
    if ( auto it = std::find_if( begin( particles ), end( particles ),
                                 [particle_id]( const particle& v ) { return v.id == particle_id; } );
         it != end( particles ) ) {
      return &*it;
    } else {
      return nullptr;
    }
  }

  std::vector<std::uint32_t> event::get_primary_vertices() const {
    namespace views = std::views;
    return vertices | views::filter( []( const vertex& v ) { return v.incoming_particles.empty(); } ) |
           views::transform( []( const vertex& v ) { return v.id; } ) | std::ranges::to<std::vector>();
  }
} // namespace toyexp::mc

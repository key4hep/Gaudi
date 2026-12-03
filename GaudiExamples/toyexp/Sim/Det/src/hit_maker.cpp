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
#include <Gaudi/Functional/Transformer.h>
#include <GaudiKernel/Point3DTypes.h>
#include <GaudiKernel/SystemOfUnits.h>
#include <cmath>
#include <toyexp/geometry.h>
#include <toyexp/mc/event.h>
#include <toyexp/mc/hit.h>
#include <vector>

namespace toyexp::mc::det {
  /// Simple detector simulation (`hit_maker` is the MC truth of what the detector sees): propagate each particle in a
  /// straight line from its origin vertex and record a hit on every plane it crosses.
  struct hit_maker : Gaudi::Functional::Transformer<std::vector<hit>( const event& )> {
    hit_maker( const std::string& name, ISvcLocator* svcLoc )
        : Transformer{ name, svcLoc, KeyValue{ "event", "gen/event" }, KeyValue{ "hits", "sim/hits" } } {}

    std::vector<hit> operator()( const event& evt ) const override {
      std::vector<hit> hits;
      for ( const auto& p : evt.particles ) {
        const auto* origin = evt.get_vertex( p.origin_vertex_id );
        if ( !origin || p.momentum.Pz() <= 0 ) continue; // only forward particles reach the detector
        for ( const auto& plane : geometry::detector ) {
          const double t = ( plane.z - origin->position.z() ) / p.momentum.Pz();
          const double x = origin->position.x() + t * p.momentum.Px();
          const double y = origin->position.y() + t * p.momentum.Py();
          if ( std::abs( x ) > plane.half_size || std::abs( y ) > plane.half_size ) continue;
          hits.push_back(
              hit{ plane.id,
                   Gaudi::XYZPointF{ static_cast<float>( x ), static_cast<float>( y ), static_cast<float>( plane.z ) },
                   static_cast<float>( m_deposit.value() ) } );
        }
      }
      return hits;
    }

    Gaudi::Property<double> m_deposit{ this, "EnergyDeposit", 0.1 * Gaudi::Units::MeV,
                                       "energy deposited in each plane crossed (MeV)" };
  };
  DECLARE_COMPONENT( hit_maker )
} // namespace toyexp::mc::det

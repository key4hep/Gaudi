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
#include <GaudiKernel/SystemOfUnits.h>
#include <GaudiKernel/Vector4DTypes.h>
#include <Math/Vector4D.h>
#include <cmath>
#include <random>
#include <toyexp/mc/event.h>
#include <toyexp/mc/gen_header.h>
#include <toyexp/mc/particle.h>
#include <toyexp/mc/vertex.h>
#include <utility>
#include <vector>

namespace toyexp::mc::gen {
  /// Generator of toy elastic proton-proton scattering events: two back-to-back
  /// protons (same energy, opposite momenta) from a vertex randomly placed near the origin.
  ///
  /// It is a Transformer: a stateless algorithm, input -> output, declared with
  /// its signature. The framework takes care of reading the input from, and
  /// registering the output in, the transient event store.
  struct elastic : Gaudi::Functional::Transformer<event( const gen_header& )> {
    elastic( const std::string& name, ISvcLocator* svcLoc )
        : Transformer{ name, svcLoc, { KeyValue{ "header", "gen/header" } }, KeyValue{ "event", "gen/event" } } {}

    event operator()( const gen_header& header ) const override {
      // Each event has its own random engine, seeded from the header: the result
      // is reproducible and does not depend on the order in which events are
      // processed, nor on the threads they run on. (The shared engine of the
      // random number service is not safe for multi-threaded jobs, until the
      // support for reproducible random numbers is added to the framework.)
      std::seed_seq                          seq( header.seeds.begin(), header.seeds.end() );
      std::mt19937_64                        engine( seq );
      std::uniform_real_distribution<double> flat{ 0., 1. };
      auto                                   shoot = [&]() { return flat( engine ); };

      namespace u = Gaudi::Units;

      event evt;

      // from flat distribution [0,1]  to [-1,1] mm
      const auto v_x = ( shoot() * 2.0 - 1.0 ) * u::mm;
      const auto v_y = ( shoot() * 2.0 - 1.0 ) * u::mm;
      const auto v_z = ( shoot() * 2.0 - 1.0 ) * u::mm;
      vertex     v;
      v.id       = 0;
      v.position = { static_cast<float>( v_x ), static_cast<float>( v_y ), static_cast<float>( v_z ) };
      evt.vertices.emplace_back( std::move( v ) );

      // flat energy distribution between 100 and 150 GeV
      const auto energy      = ( shoot() * 50.0 + 100.0 ) * u::GeV;
      const auto proton_mass = 0.938 * u::GeV;

      // outgoing 4-momentum
      const auto theta = ( shoot() * 180.0 ) * u::deg;
      const auto phi   = ( shoot() * 360.0 - 180.0 ) * u::deg;

      const auto eta = -std::log( std::tan( ( theta / 2.0 ) / u::rad ) );
      const auto pt  = std::sin( theta / u::rad ) * std::sqrt( energy * energy - proton_mass * proton_mass ); // u::GeV

      const ROOT::Math::PtEtaPhiMVector m{ pt, eta, phi, proton_mass };

      evt.particles.push_back(
          particle{ 0, 0, -1u, Gaudi::ParticleID{ 2212 }, { m.px(), m.py(), m.pz(), m.energy() } } );
      evt.particles.push_back(
          particle{ 1, 0, -1u, Gaudi::ParticleID{ 2212 }, { -m.px(), -m.py(), -m.pz(), m.energy() } } );
      evt.vertices[0].outgoing_particles = { 0, 1 };

      return evt;
    }
  };
  DECLARE_COMPONENT( elastic )
} // namespace toyexp::mc::gen

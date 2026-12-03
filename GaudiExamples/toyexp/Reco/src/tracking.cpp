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
#include <Gaudi/Property.h>
#include <algorithm>
#include <cmath>
#include <ranges>
#include <set>
#include <toyexp/geometry.h>
#include <toyexp/raw/digit.h>
#include <toyexp/reco/track.h>
#include <vector>

namespace toyexp::reco {
  /// Pattern recognition for straight tracks.
  ///
  /// The algorithm is deliberately naive: every pair of digits in two different
  /// planes defines a candidate line; the digits (in other planes) compatible with
  /// that line are collected and, if there are enough of them, the candidate
  /// becomes a track. Duplicates (the same set of digits found from different
  /// seeds) are dropped. It uses only raw data and the geometry, never MC truth.
  struct tracking : Gaudi::Functional::Transformer<std::vector<track>( const std::vector<raw::digit>& )> {
    tracking( const std::string& name, ISvcLocator* svcLoc )
        : Transformer{ name, svcLoc, KeyValue{ "digits", "raw/digits" }, KeyValue{ "tracks", "reco/tracks" } } {}

    std::vector<track> operator()( const std::vector<raw::digit>& digits ) const override {
      // position (mm) of the digits in the global reference frame
      struct point {
        double        x, y, z;
        std::uint32_t plane;
      };
      std::vector<point> pts;
      for ( const auto& d : digits ) {
        const auto& pl = geometry::detector[d.detector_id];
        pts.push_back( { geometry::pixel_center( d.ix ), geometry::pixel_center( d.iy ), pl.z, d.detector_id } );
      }

      std::vector<track>               candidates;
      std::vector<std::vector<size_t>> supports; // digit sets of the candidates
      std::set<std::vector<size_t>>    known;    // already found digit sets
      const double                     tol = m_tolerance * geometry::pixel_pitch;
      for ( size_t i = 0; i < pts.size(); ++i ) {
        for ( size_t j = 0; j < pts.size(); ++j ) {
          if ( pts[i].z >= pts[j].z ) continue; // seed: ordered pair of points in different planes
          const double tx = ( pts[j].x - pts[i].x ) / ( pts[j].z - pts[i].z );
          const double ty = ( pts[j].y - pts[i].y ) / ( pts[j].z - pts[i].z );
          const double x0 = pts[i].x - tx * pts[i].z;
          const double y0 = pts[i].y - ty * pts[i].z;
          // collect the compatible digits, at most one per plane
          std::vector<size_t>     support;
          std::set<std::uint32_t> planes;
          for ( size_t k = 0; k < pts.size(); ++k ) {
            if ( std::abs( x0 + tx * pts[k].z - pts[k].x ) < tol && std::abs( y0 + ty * pts[k].z - pts[k].y ) < tol &&
                 planes.insert( pts[k].plane ).second )
              support.push_back( k );
          }
          if ( support.size() < m_minDigits ) continue;
          if ( !known.insert( support ).second ) continue;
          candidates.push_back( track{ x0, y0, tx, ty, static_cast<std::uint32_t>( support.size() ) } );
          supports.push_back( std::move( support ) );
        }
      }
      // a candidate made of a subset of the digits of another one is not a new track
      std::vector<track> tracks;
      for ( size_t a = 0; a < candidates.size(); ++a ) {
        const bool subset = std::ranges::any_of( std::views::iota( size_t{ 0 }, candidates.size() ), [&]( size_t b ) {
          return b != a && supports[b].size() > supports[a].size() && std::ranges::includes( supports[b], supports[a] );
        } );
        if ( !subset ) tracks.push_back( candidates[a] );
      }
      return tracks;
    }

    Gaudi::Property<unsigned int> m_minDigits{ this, "MinDigits", 3, "minimum number of digits to make a track" };
    Gaudi::Property<double> m_tolerance{ this, "Tolerance", 2., "max distance of a digit from a track (in pixels)" };
  };
  DECLARE_COMPONENT( tracking )
} // namespace toyexp::reco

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

#include <array>
#include <cmath>
#include <cstdint>

namespace toyexp::geometry {
  /// The detector geometry is shared by the simulation (which needs it to compute
  /// where particles hit the detector) and the reconstruction (which needs it to
  /// interpret the signals), so it lives in the Core project, as a header-only library.

  /// A sensitive detector plane perpendicular to the beam axis (z)
  struct plane {
    /// Unique id of the plane (used as `mc::hit::detector_id`)
    std::uint32_t id;
    /// Position of the plane along the beam axis (in mm)
    double z;
    /// Half size of the (square) active area in x and y (in mm)
    double half_size;
  };

  /// Layout of the toy detector: four planes downstream of the interaction point
  inline constexpr std::array<plane, 4> detector{
      { { 0, 500., 1000. }, { 1, 1000., 1000. }, { 2, 1500., 1000. }, { 3, 2000., 1000. } } };

  /// Size of the (square) pixels of all planes (in mm)
  inline constexpr double pixel_pitch = 1.0;

  /// Index of the pixel containing the coordinate `v` (in mm) of a plane
  inline std::int32_t pixel_index( double v ) { return static_cast<std::int32_t>( std::floor( v / pixel_pitch ) ); }
  /// Coordinate (in mm) of the center of the pixel with the given index
  inline double pixel_center( std::int32_t index ) { return ( index + 0.5 ) * pixel_pitch; }
} // namespace toyexp::geometry

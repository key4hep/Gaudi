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

namespace toyexp::raw {
  /// What the readout electronics of the detector would deliver: the signal of one pixel.
  /// (The pixel is identified by plane id and integer pixel coordinates, see `toyexp/geometry.h`.)
  struct digit {
    /// Id of the plane the pixel belongs to
    std::uint32_t detector_id;
    /// Pixel indices along x and y
    std::int32_t ix, iy;
    /// Signal amplitude (ADC counts)
    std::uint16_t adc;
  };
} // namespace toyexp::raw

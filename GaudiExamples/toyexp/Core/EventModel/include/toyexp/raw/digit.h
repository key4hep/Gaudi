// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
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

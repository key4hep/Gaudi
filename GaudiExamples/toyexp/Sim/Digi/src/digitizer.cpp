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
#include <toyexp/geometry.h>
#include <toyexp/mc/hit.h>
#include <toyexp/raw/digit.h>
#include <vector>

namespace toyexp::mc::digi {
  /// Digitization: convert the simulated energy deposits (MC truth) into what the
  /// readout electronics would deliver (raw data): pixel indices and ADC counts.
  ///
  /// This is the step that separates "truth" from "measurement": from here on the
  /// reconstruction can only rely on `raw::digit`, never on the generated particles.
  struct digitizer : Gaudi::Functional::Transformer<std::vector<raw::digit>( const std::vector<hit>& )> {
    digitizer( const std::string& name, ISvcLocator* svcLoc )
        : Transformer{ name, svcLoc, KeyValue{ "hits", "sim/hits" }, KeyValue{ "digits", "raw/digits" } } {}

    std::vector<raw::digit> operator()( const std::vector<hit>& hits ) const override {
      std::vector<raw::digit> digits;
      digits.reserve( hits.size() );
      for ( const auto& h : hits ) {
        // linear response of the electronics, saturating at 8 bits
        const auto adc = std::min( 255., h.energy * m_gain );
        // signals below threshold are not recorded
        if ( adc < m_threshold ) continue;
        digits.push_back( raw::digit{ h.detector_id, geometry::pixel_index( h.position.x() ),
                                      geometry::pixel_index( h.position.y() ), static_cast<std::uint16_t>( adc ) } );
      }
      return digits;
    }

    // Properties are the way to make an algorithm configurable from Python
    Gaudi::Property<double> m_gain{ this, "Gain", 1000., "ADC counts per MeV" };
    Gaudi::Property<double> m_threshold{ this, "Threshold", 10., "minimum signal (ADC counts) to record a digit" };
  };
  DECLARE_COMPONENT( digitizer )
} // namespace toyexp::mc::digi

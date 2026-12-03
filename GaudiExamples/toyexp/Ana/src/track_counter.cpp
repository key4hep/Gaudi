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
#include <Gaudi/Accumulators.h>
#include <Gaudi/Functional/Consumer.h>
#include <toyexp/reco/track.h>
#include <vector>

namespace toyexp::ana {
  /// A (very) simple analysis: monitor the tracks reconstructed in each event.
  ///
  /// A Consumer produces no data; its results are counters, which are
  /// collected by the monitoring system and printed at the end of the job
  /// (see `Gaudi::Monitoring::MessageSvcSink` in the job options).
  struct track_counter : Gaudi::Functional::Consumer<void( const std::vector<reco::track>& )> {
    track_counter( const std::string& name, ISvcLocator* svcLoc )
        : Consumer{ name, svcLoc, KeyValue{ "tracks", "reco/tracks" } } {}

    void operator()( const std::vector<reco::track>& tracks ) const override {
      m_tracks += tracks.size();
      for ( const auto& t : tracks ) m_digits += t.n_digits;
    }

    // Counters are `mutable` because the call operator is const (algorithms must be
    // thread safe) and accumulators are thread safe themselves.
    mutable Gaudi::Accumulators::StatCounter<> m_tracks{ this, "tracks per event" };
    mutable Gaudi::Accumulators::StatCounter<> m_digits{ this, "digits per track" };
  };
  DECLARE_COMPONENT( track_counter )
} // namespace toyexp::ana

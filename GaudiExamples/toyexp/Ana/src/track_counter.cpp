// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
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

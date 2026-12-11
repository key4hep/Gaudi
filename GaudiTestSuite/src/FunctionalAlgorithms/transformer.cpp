// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Functional/Transformer.h>
#include <GaudiTestSuite/MyTrack.h>
#include <algorithm>

namespace Gaudi {
  namespace TestSuite {

    struct SelectTracks final : Functional::Transformer<Gaudi::TestSuite::MyTrack::Selection(
                                    const Gaudi::Range_<Gaudi::TestSuite::MyTrack::ConstVector>& )> {

      SelectTracks( const std::string& name, ISvcLocator* pSvc )
          : Transformer( name, pSvc, { "InputData", "MyTracks" }, { "OutputData", "MyOutTracks" } ) {}

      Gaudi::TestSuite::MyTrack::Selection
      operator()( const Gaudi::Range_<Gaudi::TestSuite::MyTrack::ConstVector>& in_tracks ) const override {
        Gaudi::TestSuite::MyTrack::Selection out_tracks;
        out_tracks.insert( in_tracks.begin(), in_tracks.end(), []( const MyTrack* t ) { return t->px() >= 10.f; } );
        return out_tracks;
      }
    };

    DECLARE_COMPONENT( SelectTracks )
  } // namespace TestSuite
} // namespace Gaudi

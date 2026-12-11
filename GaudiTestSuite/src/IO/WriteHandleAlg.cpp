// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0

#include <Gaudi/Functional/Transformer.h>
#include <GaudiKernel/DataHandle.h>
#include <GaudiKernel/DataObjectHandle.h>
#include <GaudiTestSuite/Counter.h>
#include <GaudiTestSuite/Event.h>
#include <GaudiTestSuite/MyTrack.h>

namespace Gaudi::TestSuite {
  class WriteHandleAlg : public Gaudi::Functional::Transformer<Collision( const EventContext& )> {

    Gaudi::DataHandleVector<DataObjectWriteHandle, Collision> m_additionalOutputs{ this, "AdditionalOutputs", {} };

  public:
    /// Standard constructor
    WriteHandleAlg( const std::string& name, ISvcLocator* pSvcLocator )
        : Transformer{ name, pSvcLocator, KeyValue{ "Output", "/Event/MyCollision" } } {}

    bool isClonable() const override { return true; }

    Collision operator()( const EventContext& ctx ) const override {
      info() << "Hello, I am executing" << endmsg;
      for ( const auto& output : m_additionalOutputs.handles() ) {
        output.put( ctx, std::make_unique<Collision>( ctx.evt() ) );
      }
      return Collision( ctx.evt() );
    }
  };
} // namespace Gaudi::TestSuite

DECLARE_COMPONENT( Gaudi::TestSuite::WriteHandleAlg )

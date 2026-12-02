/***********************************************************************************\
* (c) Copyright 1998-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#pragma once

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

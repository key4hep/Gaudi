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

#include <Gaudi/Functional/MergingTransformer.h>
#include <GaudiKernel/DataHandle.h>
#include <GaudiKernel/DataObjectHandle.h>
#include <GaudiTestSuite/Counter.h>
#include <GaudiTestSuite/Event.h>
#include <GaudiTestSuite/MyTrack.h>

namespace Gaudi::TestSuite {

  using Additional = Gaudi::Functional::vector_of_const_<Collision>;
  using ReadHandleAlgBase =
      Gaudi::Functional::MergingConsumer<void( const EventContext&, const Collision&, const Additional& )>;

  class ReadHandleAlg : public ReadHandleAlgBase {
  public:
    /// Standard constructor
    ReadHandleAlg( const std::string& name, ISvcLocator* pSvcLocator )
        : ReadHandleAlgBase{
              name, pSvcLocator, { KeyValue{ "Input", "/Event/MyCollision" }, KeyValues{ "AdditionalInputs", {} } } } {}

    bool isClonable() const override { return true; }

    void operator()( const EventContext& ctx, const Collision& c, const Additional& additional ) const override {
      const int evtNum = ctx.evt();
      info() << "Event " << evtNum << " Collision number " << c.collision() << endmsg;
      for ( const auto& input : additional ) {
        info() << "Event " << evtNum << " additional Collision number " << input.collision() << endmsg;
      }
    }
  };
} // namespace Gaudi::TestSuite

DECLARE_COMPONENT( Gaudi::TestSuite::ReadHandleAlg )

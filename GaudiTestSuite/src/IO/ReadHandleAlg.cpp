// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0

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

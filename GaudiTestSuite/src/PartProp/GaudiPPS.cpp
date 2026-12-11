// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Functional/Consumer.h>
#include <Gaudi/Interfaces/IParticlePropertySvc.h>

namespace GaudiTestSuite {
  /** Small algorithm using Gaudi::ParticlePropertySvc.
   *
   *  @author Marco CLEMENCIC
   *  @date   2008-05-23
   */
  struct GaudiPPS : public Gaudi::Functional::Consumer<void()> {
    using Consumer::Consumer;

    StatusCode initialize() override {
      return Consumer::initialize().andThen( [&] {
        using Gaudi::Interfaces::IParticlePropertySvc;
        if ( msgLevel( MSG::DEBUG ) ) debug() << "==> Initialize" << endmsg;
        auto pps = service<IParticlePropertySvc>( "Gaudi::ParticlePropertySvc", true );
      } );
    }
    void operator()() const override {
      if ( msgLevel( MSG::DEBUG ) ) debug() << "==> Execute" << endmsg;
    }
  };

  DECLARE_COMPONENT( GaudiPPS )
} // namespace GaudiTestSuite

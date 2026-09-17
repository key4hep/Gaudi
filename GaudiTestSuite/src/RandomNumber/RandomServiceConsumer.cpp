/***********************************************************************************\
* (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations       *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#include "FunctionalRandomProvider.h"
#include <Gaudi/Accumulators.h>
#include <Gaudi/Functional/Consumer.h>
#include <array>
#include <atomic>
#include <thread>
#include <vector>

namespace Gaudi::TestSuite::Providers {
  using namespace Gaudi::Functional;

  template <template <typename> typename Storage>
  struct RandomConsumer final
      : Consumer<void( EventContext const&, Rndm::Numbers const&, Rndm::Numbers const& ),
                 Traits::use_<Random::RandomServiceArguments, Traits::ExtendBaseClass_t<Storage>,
                              Traits::ExtendBaseClass_t<SyntheticRandomSeeds>>> {
    using Base = Consumer<void( EventContext const&, Rndm::Numbers const&, Rndm::Numbers const& ),
                          Traits::use_<Random::RandomServiceArguments, Traits::ExtendBaseClass_t<Storage>,
                                       Traits::ExtendBaseClass_t<SyntheticRandomSeeds>>>;
    using Base::getProperty;
    using Base::info;
    using Base::name;
    using Base::serviceLocator;
    static constexpr std::size_t events = 2048, draws = 128;
    using Samples = std::array<std::array<double, draws>, 2>;
    std::vector<Samples>          m_expected;
    mutable std::atomic<unsigned> m_active{ 0 }, m_peak{ 0 };

    RandomConsumer( std::string const& name, ISvcLocator* locator )
        : Base{ name,
                locator,
                { { "Uniform", Rndm::Flat{ 2., 4. } },
                  { "Other", Random::configurable<Rndm::Flat, double, double>(
                                 { "OtherLowerBound", 2, "Lower bound of the Other distribution" },
                                 { "OtherUpperBound", 4, "Upper bound of the Other distribution" } ) } } } {}

    StatusCode initialize() override {
      return Base::initialize().andThen( [this] {
        // Immutable serial reference, using a separate engine. Every concurrent
        // invocation must reproduce every draw, not merely its distribution.
        auto referenceSvc =
            serviceLocator()->template service<IRndmGenSvc>( "RndmGenSvc/" + name() + ".Reference", true );
        if ( !referenceSvc || !referenceSvc->engine() ) return StatusCode::FAILURE;
        // Independently read the registered properties for the serial reference.
        auto bound = [this]( std::string_view key ) {
          return dynamic_cast<Gaudi::Property<double> const&>( getProperty( key ) ).value();
        };
        std::array parameters{ Rndm::Flat{ 2., 4. },
                               Rndm::Flat{ bound( "OtherLowerBound" ), bound( "OtherUpperBound" ) } };
        m_expected.resize( events );
        for ( std::size_t event = 0; event < events; ++event ) {
          for ( std::size_t stream = 0; stream < 2; ++stream ) {
            referenceSvc->engine()
                ->setSeeds( { this->randomSeed( event, name(), stream == 0 ? "Uniform" : "Other" ), 0 } )
                .orThrow( "Cannot seed reference", name() );
            Rndm::Numbers reference{ referenceSvc, parameters[stream] };
            for ( auto& value : m_expected[event][stream] ) value = reference();
          }
        }
        return StatusCode::SUCCESS;
      } );
    }

    void operator()( EventContext const& ctx, Rndm::Numbers const& first, Rndm::Numbers const& second ) const override {
      struct Active {
        std::atomic<unsigned>& count;
        ~Active() { --count; }
      } active{ m_active };
      auto count = ++m_active;
      auto peak  = m_peak.load();
      while ( peak < count && !m_peak.compare_exchange_weak( peak, count ) ) {}
      auto const& expected = m_expected.at( ctx.evt() );
      for ( std::size_t i = 0; i < draws; ++i ) {
        // Interleave two independent inputs and encourage overlapping events.
        // This catches both slot sharing and argument-acquisition reseeding.
        std::this_thread::yield();
        if ( first() != expected[0][i] || second() != expected[1][i] )
          throw GaudiException{ "Service RNG differs from serial reference", name(), StatusCode::FAILURE };
      }
      ++m_events;
    }

    StatusCode finalize() override {
      info() << "Service RNG events checked: " << m_events.nEntries() << endmsg;
      info() << "Peak concurrent RNG invocations: " << m_peak.load() << endmsg;
      return Base::finalize();
    }

    mutable Gaudi::Accumulators::Counter<> m_events{ this, "Verified service RNG events" };
  };
  using RandomServiceConsumer     = RandomConsumer<Random::PooledRandom>;
  using ThreadLocalRandomConsumer = RandomConsumer<Random::ThreadLocalRandom>;
  DECLARE_COMPONENT_WITH_ID( RandomServiceConsumer, "Gaudi::TestSuite::Providers::RandomServiceConsumer" )
  DECLARE_COMPONENT_WITH_ID( ThreadLocalRandomConsumer, "Gaudi::TestSuite::Providers::ThreadLocalRandomConsumer" )

} // namespace Gaudi::TestSuite::Providers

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
#include <Gaudi/Accumulators/StaticHistogram.h>
#include <Gaudi/Functional/Consumer.h>
#include <algorithm>
#include <array>
#include <random>
#include <thread>
#include <vector>

namespace Gaudi::TestSuite::Providers {
  using namespace Gaudi::Functional;

  // Ordinary TES input plus legacy and standard-library distribution arguments,
  // histograms, and stream-aware seeds supplied by the final algorithm.
  struct ConfiguredRandomConsumer final
      : Consumer<void( EventContext const&, int const&, Rndm::Numbers const&, Rndm::Numbers const&,
                       Rndm::Numbers const&, Rndm::Numbers const&, Rndm::Numbers const&,
                       Random::Sampler<std::normal_distribution<>> const& ),
                 Traits::use_<Random::RandomServiceArguments, Traits::ExtendBaseClass_t<Random::PooledRandom>,
                              Traits::ExtendBaseClass_t<SyntheticRandomSeeds>,
                              Traits::DerivedClass_t<ConfiguredRandomConsumer>>> {
    static constexpr std::size_t events = 2048, draws = 17;
    using Samples = std::array<std::array<double, draws>, 6>;
    std::vector<Samples>                            m_expected;
    mutable Gaudi::Accumulators::Counter<>          m_events{ this, "Verified mixed RNG events" };
    mutable Gaudi::Accumulators::StaticHistogram<1> m_flat{ this, "FlatHisto", "Flat", { 10, 0., 1. } };
    mutable Gaudi::Accumulators::StaticHistogram<1> m_poisson{ this, "PoissonHisto", "Poisson", { 10, -0.5, 9.5 } };
    mutable Gaudi::Accumulators::StaticHistogram<1> m_gauss{ this, "GaussHisto", "Gauss", { 10, 0., 2. } };
    mutable Gaudi::Accumulators::StaticHistogram<1> m_exp{ this, "ExpHisto", "Exponential", { 10, 0., 2. } };

    ConfiguredRandomConsumer( std::string const& name, ISvcLocator* locator )
        : Consumer{
              name,
              locator,
              { { "Input", "/Event/RandomInput" },
                { "Flat", Rndm::Flat{ 0., 1. } },
                { "Poisson",
                  Random::configurable<Rndm::Poisson, double>( { "PoissonMean", 0.5, "Poisson expected value" } ) },
                // Demonstrates property-driven configuration: in practice,
                // shifting/scaling standard normal draws would be simpler.
                { "Gauss",
                  Random::configurable<Rndm::Gauss, double, double>(
                      { "GaussMean", 0.5, "Gaussian mean" }, { "GaussWidth", 0.2, "Gaussian standard deviation" } ) },
                { "Exponential", Rndm::Exponential{ 0.2 } },
                { "OtherFlat", Rndm::Flat{ 0., 1. } },
                { "StandardGauss", Random::configurable<std::normal_distribution<>, double, double>(
                                       { "StandardGaussMean", 0.5, "Standard Gaussian mean" },
                                       { "StandardGaussWidth", 0.2, "Standard Gaussian standard deviation" } ) } } } {}

    std::vector<long> getSeeds( EventContext const& ctx, Random::RandomStream stream ) const {
      // Deliberately distinct from SyntheticRandomSeeds: the regression checks
      // that acquisition really dispatches to the final algorithm's policy.
      return { 1 + ( randomSeed( ctx.evt(), name(), randomStreamName( stream ) ) + 12345 ) % 900000000, 0 };
    }

    StatusCode initialize() override {
      return Consumer::initialize().andThen( [this] {
        auto referenceSvc = serviceLocator()->service<IRndmGenSvc>( "RndmGenSvc/" + name() + ".Reference", true );
        if ( !referenceSvc || !referenceSvc->engine() ) return StatusCode::FAILURE;
        auto parameter = [this]( std::string_view key ) {
          return dynamic_cast<Gaudi::Property<double> const&>( getProperty( key ) ).value();
        };
        std::array<Random::detail::Distribution, 5> parameters{
            Rndm::Flat{ 0., 1. }, Rndm::Poisson{ parameter( "PoissonMean" ) },
            Rndm::Gauss{ parameter( "GaussMean" ), parameter( "GaussWidth" ) }, Rndm::Exponential{ 0.2 },
            Rndm::Flat{ 0., 1. } };
        using namespace std::string_view_literals;
        constexpr auto      streams = std::array{ "Flat"sv, "Poisson"sv, "Gauss"sv, "Exponential"sv, "OtherFlat"sv };
        std::vector<double> scratch;
        m_expected.resize( events );
        for ( std::size_t event = 0; event < events; ++event ) {
          for ( std::size_t stream = 0; stream < parameters.size(); ++stream ) {
            // Registration tokens depend on tuple construction order; derive the
            // independent reference from names, not argument positions.
            referenceSvc->engine()
                ->setSeeds( { 1 + ( randomSeed( event, name(), streams[stream] ) + 12345 ) % 900000000, 0 } )
                .orThrow( "Cannot seed mixed reference", name() );
            Rndm::Numbers reference{ referenceSvc, parameters[stream].parameter() };
            reference.shootArray( scratch, draws ).orThrow( "Cannot draw mixed reference", name() );
            std::copy_n( scratch.begin(), draws, m_expected[event][stream].begin() );
          }
          referenceSvc->engine()
              ->setSeeds( { 1 + ( randomSeed( event, name(), "StandardGauss" ) + 12345 ) % 900000000, 0 } )
              .orThrow( "Cannot seed standard-distribution reference", name() );
          std::normal_distribution<> standard{ parameter( "StandardGaussMean" ), parameter( "StandardGaussWidth" ) };
          Random::BitGenerator       generator{ *referenceSvc->engine() };
          for ( auto& value : m_expected[event][5] ) value = standard( generator );
        }
        return StatusCode::SUCCESS;
      } );
    }

    void operator()( EventContext const& ctx, int const& input, Rndm::Numbers const& flat, Rndm::Numbers const& poisson,
                     Rndm::Numbers const& gauss, Rndm::Numbers const& exponential, Rndm::Numbers const& otherFlat,
                     Random::Sampler<std::normal_distribution<>> const& standardGauss ) const override {
      if ( input != 42 ) throw GaudiException{ "Missing or incorrect TES input", name(), StatusCode::FAILURE };
      auto const& expected        = m_expected.at( ctx.evt() );
      bool        distinctStreams = false;
      for ( std::size_t i = 0; i < draws; ++i ) {
        std::this_thread::yield();
        std::array actual{ flat.shoot(),        poisson.shoot(),   gauss.shoot(),
                           exponential.shoot(), otherFlat.shoot(), standardGauss() };
        distinctStreams |= actual.front() != actual.back();
        for ( std::size_t stream = 0; stream < actual.size(); ++stream )
          if ( actual[stream] != expected[stream][i] )
            throw GaudiException{ "Mixed RNG differs from serial reference", name(), StatusCode::FAILURE };
        ++m_flat[actual[0]];
        ++m_poisson[actual[1]];
        ++m_gauss[actual[2]];
        ++m_exp[actual[3]];
      }
      // Independent of the serial reference: identical distributions must not
      // receive identical sequences merely because a custom seed policy is used.
      if ( !distinctStreams )
        throw GaudiException{ "Distinct RNG streams produced identical sequences", name(), StatusCode::FAILURE };
      ++m_events;
    }

    StatusCode finalize() override {
      info() << "Mixed RNG events checked: " << m_events.nEntries() << endmsg;
      return Consumer::finalize();
    }
  };
  DECLARE_COMPONENT( ConfiguredRandomConsumer )
} // namespace Gaudi::TestSuite::Providers

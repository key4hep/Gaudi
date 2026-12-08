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
#include <Gaudi/Functional/Consumer.h>
#include <Gaudi/Functional/RandomServiceHandle.h>
#include <array>
#include <optional>
#include <thread>

namespace Gaudi::TestSuite::Providers {
  using namespace Gaudi::Functional;

  struct EmptyRandomConsumer final
      : Consumer<void(),
                 Traits::use_<Random::RandomServiceArguments, Traits::ExtendBaseClass_t<Random::PooledRandom>>> {
    using Consumer::Consumer;
    void operator()() const override {}
  };
  DECLARE_COMPONENT( EmptyRandomConsumer )

  struct RandomPoolProbe final : Random::PooledRandom<Gaudi::Algorithm> {
    using PooledRandom::PooledRandom;
    StatusCode execute( EventContext const& ) const override { return StatusCode::SUCCESS; }
  };

  struct ThreadLocalProbe final : Random::ThreadLocalRandom<Gaudi::Algorithm> {
    using ThreadLocalRandom::ThreadLocalRandom;
    StatusCode execute( EventContext const& ) const override { return StatusCode::SUCCESS; }
  };

  // Exercise the REAL functional invocation, including a throw during argument
  // acquisition (whose evaluation order is unspecified) and from operator().
  template <template <typename> typename Storage>
  struct InvocationProbe final
      : Consumer<void( Rndm::Numbers const&, Rndm::Numbers const& ),
                 Traits::use_<Random::RandomServiceArguments, Traits::ExtendBaseClass_t<Storage>,
                              Traits::DerivedClass_t<InvocationProbe<Storage>>>> {
    using Base = Consumer<void( Rndm::Numbers const&, Rndm::Numbers const& ),
                          Traits::use_<Random::RandomServiceArguments, Traits::ExtendBaseClass_t<Storage>,
                                       Traits::DerivedClass_t<InvocationProbe<Storage>>>>;
    using Base::name;
    using EngineLease                = decltype( std::declval<Storage<Gaudi::Algorithm> const&>().acquireRandomService(
        std::declval<Random::RandomStream>() ) );
    mutable unsigned liveLeases      = 0;
    bool             failAcquisition = false, failInvocation = false;

    struct ExpectedFailure {};
    struct TrackedLease {
      EngineLease lease;
      unsigned*   live;
      TrackedLease( EngineLease l, unsigned& count ) : lease{ std::move( l ) }, live{ &count } { ++*live; }
      TrackedLease( TrackedLease&& other ) noexcept
          : lease{ std::move( other.lease ) }, live{ std::exchange( other.live, nullptr ) } {}
      ~TrackedLease() {
        if ( live ) --*live;
      }
      IRndmGenSvc* get() const { return lease.get(); }
    };
    auto acquireRandomService( Random::RandomStream stream ) const {
      return TrackedLease{ Base::acquireRandomService( stream ), liveLeases };
    }
    std::vector<long> getSeeds( EventContext const&, Random::RandomStream ) const {
      if ( failAcquisition && liveLeases == 2 ) throw ExpectedFailure{};
      return { 12345, 0 };
    }
    InvocationProbe( std::string const& name, ISvcLocator* locator )
        : Base{ name, locator, { { "First", Rndm::Flat{ 0., 1. } }, { "Second", Rndm::Flat{ 0., 1. } } } } {}
    void operator()( Rndm::Numbers const& first, Rndm::Numbers const& second ) const override {
      if ( liveLeases != 2 )
        throw GaudiException{ "RNG leases do not survive invocation", name(), StatusCode::FAILURE };
      auto a = first(), b = second();
      if ( !( a >= 0 && a < 1 && b >= 0 && b < 1 ) )
        throw GaudiException{ "RNG generators were finalized early", name(), StatusCode::FAILURE };
      if ( failInvocation ) throw ExpectedFailure{};
    }
  };

  struct RandomPoolChecks final : Consumer<void()> {
    using Consumer::Consumer;
    void       operator()() const override {}
    StatusCode initialize() override {
      return Consumer::initialize().andThen( [this] {
        auto require = [this]( bool valid, std::string const& message ) {
          if ( !valid ) throw GaudiException{ message, name(), StatusCode::FAILURE };
        };
        RandomPoolProbe first{ name() + "A.B", serviceLocator() };
        RandomPoolProbe second{ name() + "A", serviceLocator() };
        auto            firstStream       = first.registerRandomStream( "C" );
        auto            secondStream      = second.registerRandomStream( "B.C" );
        bool            duplicateRejected = false;
        try {
          first.registerRandomStream( "C" );
        } catch ( GaudiException const& ) { duplicateRejected = true; }
        require( duplicateRejected, "Duplicate RNG stream accepted" );
        first.initialize().orThrow( "Cannot initialize first probe", name() );
        second.initialize().orThrow( "Cannot initialize second probe", name() );
        auto draw = [this]( IRndmGenSvc* service ) {
          service->engine()->setSeeds( { 12345, 0 } ).orThrow( "Cannot seed probe", name() );
          return Rndm::Numbers{ service, Rndm::Flat{ 0., 1. } }();
        };
        double expected;
        {
          auto a = first.acquireRandomService( firstStream );
          auto b = second.acquireRandomService( secondStream );
          require( a.get()->engine() != b.get()->engine(), "Distinct streams share an RNG engine" );
          auto threadSafe = []( IRndmEngine* engine ) {
            auto properties = SmartIF<IProperty>{ engine };
            return dynamic_cast<Gaudi::Property<bool> const&>( properties->getProperty( "ThreadSafe" ) ).value();
          };
          require( !threadSafe( a.get()->engine() ), "Private RNG engine unnecessarily locks every draw" );
          require( threadSafe( b.get()->engine() ), "Explicit RNG locking option ignored" );
          expected = draw( a.get() );
          IRndmGenSvc* returned;
          {
            auto overlapping = first.acquireRandomService( firstStream );
            returned         = overlapping.get();
            require( returned->engine() != a.get()->engine(), "Overlapping leases share an engine" );
          }
          auto reused = first.acquireRandomService( firstStream );
          require( reused.get() == returned, "Released engine not reused" );
          bool busyRejected = false;
          try {
            first.finalize().ignore();
          } catch ( GaudiException const& ) { busyRejected = true; }
          require( busyRejected, "Pool discarded live leases" );
        }
        {
          auto  transferred = first.acquireRandomService( firstStream );
          auto* service     = transferred.get();
          std::thread{ [lease = std::move( transferred )] {
            lease.get()->engine()->setSeeds( { 42, 0 } ).ignore();
          } }.join();
          auto returned = first.acquireRandomService( firstStream );
          require( returned.get() == service, "Lease released on another thread was lost" );
        }
        bool lateRejected = false;
        try {
          first.registerRandomStream( "Late" );
        } catch ( GaudiException const& ) { lateRejected = true; }
        require( lateRejected, "Late RNG stream registration accepted" );
        // Test local pool cleanup/repopulation, not application restart:
        // services remain initialized in the service manager.
        first.finalize().orThrow( "Cannot finalize first probe", name() );
        bool released = false;
        try {
          auto unavailable = first.acquireRandomService( firstStream );
        } catch ( GaudiException const& ) { released = true; }
        require( released, "Finalized pool still allows acquisition" );
        first.initialize().orThrow( "Cannot initialize probe again", name() );
        {
          auto rebuilt = first.acquireRandomService( firstStream );
          require( draw( rebuilt.get() ) == expected, "Rebuilt pool changed reproducible draws" );
        }
        first.finalize().orThrow( "Cannot finalize first probe again", name() );
        second.finalize().orThrow( "Cannot finalize second probe", name() );

        auto checkInvocation = [&]<template <typename> typename Storage>( std::string suffix ) {
          InvocationProbe<Storage> probe{ name() + suffix, serviceLocator() };
          probe.initialize().orThrow( "Cannot initialize invocation probe", name() );
          // Even an arbitrary slot number must not select or size RNG storage.
          EventContext ctx{ 42, 987654 };
          probe.invoke( probe, ctx );
          require( probe.liveLeases == 0, "Successful invocation retained leases" );
          for ( bool acquisition : { false, true } ) {
            probe.failAcquisition = acquisition;
            probe.failInvocation  = !acquisition;
            bool threw            = false;
            try {
              probe.invoke( probe, ctx );
            } catch ( typename InvocationProbe<Storage>::ExpectedFailure const& ) { threw = true; }
            require( threw && probe.liveLeases == 0, "Exceptional invocation retained leases" );
          }
          probe.failAcquisition = probe.failInvocation = false;
          probe.invoke( probe, ctx );
          require( probe.liveLeases == 0, "Invocation after failure retained leases" );
          probe.finalize().orThrow( "Cannot finalize invocation probe", name() );
        };
        checkInvocation.template operator()<Random::PooledRandom>( "Invocation" );
        checkInvocation.template operator()<Random::ThreadLocalRandom>( "ThreadLocalInvocation" );

        // Reconstruct at the same address and reuse the same worker's TLS cache.
        // Neither an owner address nor a thread ID alone identifies live storage.
        std::optional<ThreadLocalProbe> local;
        for ( int lifetime = 0; lifetime < 2; ++lifetime ) {
          local.emplace( name() + "ThreadLocal", serviceLocator() );
          auto firstStream  = local->registerRandomStream( "First" );
          auto secondStream = local->registerRandomStream( "Second" );
          for ( int generation = 0; generation < 2; ++generation ) {
            local->initialize().orThrow( "Cannot initialize thread-local probe", name() );
            IRndmGenSvc* service;
            {
              auto a  = local->acquireRandomService( firstStream );
              auto b  = local->acquireRandomService( secondStream );
              service = a.get();
              require( a.get()->engine() != b.get()->engine(), "Thread-local streams share an engine" );
              bool nestedRejected = false, busyRejected = false;
              try {
                auto nested = local->acquireRandomService( firstStream );
              } catch ( GaudiException const& ) { nestedRejected = true; }
              try {
                local->finalize().ignore();
              } catch ( GaudiException const& ) { busyRejected = true; }
              require( nestedRejected && busyRejected, "Thread-local storage accepted live-engine reuse" );
            }
            try {
              using Lease = decltype( local->acquireRandomService( firstStream ) );
              Random::detail::Argument<Lease, Rndm::Numbers> failing{
                  local->acquireRandomService( firstStream ), []( IRndmGenSvc* ) -> Rndm::Numbers { throw 42; } };
            } catch ( int ) {}
            {
              auto reused = local->acquireRandomService( firstStream );
              require( reused.get() == service, "Thread-local engine not reused after exception" );
            }
            std::array<IRndmGenSvc*, 8>       services{};
            std::array<std::exception_ptr, 8> errors{};
            {
              std::vector<std::jthread> workers;
              for ( std::size_t i = 0; i < services.size(); ++i )
                workers.emplace_back( [&, i] {
                  try {
                    auto lease  = local->acquireRandomService( firstStream );
                    services[i] = lease.get();
                    require( draw( lease.get() ) == expected, "Thread-local engine changed seeded draws" );
                  } catch ( ... ) { errors[i] = std::current_exception(); }
                } );
            }
            for ( std::size_t i = 0; i < services.size(); ++i ) {
              if ( errors[i] ) std::rethrow_exception( errors[i] );
              require( services[i] != service, "Worker shares caller's engine" );
              for ( std::size_t j = 0; j < i; ++j )
                require( services[i] != services[j], "Different workers share a thread-local engine" );
            }
            local->finalize().orThrow( "Cannot finalize thread-local probe", name() );
            bool stopped = false;
            try {
              auto unavailable = local->acquireRandomService( firstStream );
            } catch ( GaudiException const& ) { stopped = true; }
            require( stopped, "Finalized thread-local storage still allows acquisition" );
          }
          local.reset();
        }
      } );
    }
  };
  DECLARE_COMPONENT( RandomPoolChecks )
} // namespace Gaudi::TestSuite::Providers

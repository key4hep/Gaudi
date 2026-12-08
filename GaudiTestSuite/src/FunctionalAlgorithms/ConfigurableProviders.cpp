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
#include <Gaudi/Functional/Transformer.h>
#include <concepts>
#include <random>
#include <string>
#include <tuple>
#include <type_traits>

namespace Gaudi::TestSuite::Providers {
  // Two non-TES inputs with different configuration types and lifetimes: an
  // event-local random draw and an immutable constant owned by its handle.
  struct Draw {
    double value;
  };
  struct Constant {
    double value;
  };
  struct Interval {
    double low, high;
  };

  struct RandomInput {
    using configuration_type = Interval;
    Interval interval;
    template <typename Owner>
    RandomInput( std::tuple<Owner, std::string, Interval> args ) : interval{ std::get<2>( args ) } {}
  };

  template <typename Owner>
    requires requires( Owner const& owner, EventContext const& ctx ) { owner.seed( ctx ); }
  Draw get( RandomInput const& handle, Owner const& owner, EventContext const& ctx ) {
    // All mutable generation state belongs to this invocation, not the handle.
    std::mt19937 engine{ owner.seed( ctx ) };
    return { std::uniform_real_distribution<double>{ handle.interval.low, handle.interval.high }( engine ) };
  }

  struct ConstantInput {
    using configuration_type = double;
    Constant value;
    template <typename Owner>
    ConstantInput( std::tuple<Owner, std::string, double> args ) : value{ std::get<2>( args ) } {}
    Constant const* get( EventContext const& ) const { return &value; }
  };

  struct Inputs {
    template <typename T>
      requires( std::same_as<T, Draw> || std::same_as<T, Constant> )
    using InputHandle = std::conditional_t<std::same_as<T, Draw>, RandomInput, ConstantInput>;
  };

  // The same value type has a DIFFERENT configuration on the output side.
  struct CheckedOutput {
    using configuration_type = double;
    double expected;
    template <typename Owner>
    CheckedOutput( std::tuple<Owner, std::string, double> args ) : expected{ std::get<2>( args ) } {}
  };
  void put( EventContext const&, CheckedOutput const& handle, Draw result ) {
    if ( result.value != handle.expected )
      throw GaudiException{ "Incorrect provider result", "CheckedOutput", StatusCode::FAILURE };
  }
  struct Outputs {
    template <std::same_as<Draw> T>
    using OutputHandle = CheckedOutput;
  };

  template <typename Base>
  struct Seeded : Base {
    using Base::Base;
    unsigned seed( EventContext const& ctx ) const { return 123U + static_cast<unsigned>( ctx.evt() ); }
  };

  using namespace Gaudi::Functional;
  using Policies = Traits::use_<Inputs, Outputs, Traits::ExtendBaseClass_t<Seeded>>;

  // No derived-algorithm access is needed: providers see the selected base's
  // capabilities through the ordinary get(handle, algorithm, context) interface.
  struct ConfigurableProviders final
      : Transformer<Draw( EventContext const&, Draw const&, Constant const& ), Policies> {
    ConfigurableProviders( std::string const& name, ISvcLocator* locator )
        : Transformer{
              name, locator,
              std::tuple{ std::tuple<>{}, std::pair{ "Random", Interval{ 2., 4. } }, std::pair{ "Constant", 7. } },
              std::pair{ "Checked", 7. } } {}
    Draw operator()( EventContext const& ctx, Draw const& draw, Constant const& constant ) const override {
      std::mt19937 engine{ seed( ctx ) };
      auto         expected = std::uniform_real_distribution<double>{ 2., 4. }( engine );
      if ( draw.value != expected )
        throw GaudiException{ "Wrong event seed or distribution", name(), StatusCode::FAILURE };
      return { constant.value };
    }
  };
  DECLARE_COMPONENT( ConfigurableProviders )

  struct FinalOwner;
  struct FinalOwner final : Consumer<void( Draw const& ), Traits::use_<Inputs, Traits::DerivedClass_t<FinalOwner>>> {
    FinalOwner( std::string const& name, ISvcLocator* locator )
        : Consumer{ name, locator, std::pair{ "Random", Interval{ 0., 1. } } } {}
    unsigned seed( EventContext const& ) const { return 42; }
    void     operator()( Draw const& draw ) const override {
      std::mt19937 engine{ 42 };
      if ( draw.value != std::uniform_real_distribution<double>{ 0., 1. }( engine ) )
        throw GaudiException{ "Final owner not used", name(), StatusCode::FAILURE };
    }
  };
  DECLARE_COMPONENT( FinalOwner )

  // Same functional base, but naming a sibling instead of this algorithm.
  // The static inheritance check passes; initialization must reject it.
  struct MismatchedOwner final
      : Consumer<void( Draw const& ), Traits::use_<Inputs, Traits::DerivedClass_t<FinalOwner>>> {
    MismatchedOwner( std::string const& name, ISvcLocator* locator )
        : Consumer{ name, locator, std::pair{ "Random", Interval{ 0., 1. } } } {}
    void operator()( Draw const& ) const override {
      throw GaudiException{ "MismatchedOwner must not execute", name(), StatusCode::FAILURE };
    }
  };
  DECLARE_COMPONENT( MismatchedOwner )
} // namespace Gaudi::TestSuite::Providers

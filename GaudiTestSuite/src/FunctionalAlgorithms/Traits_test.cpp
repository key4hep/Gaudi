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
#include <Gaudi/Functional/RandomServiceHandle.h>
#include <Gaudi/Functional/ToolBinder.h>
#include <Gaudi/Functional/Transformer.h>

namespace fd = Gaudi::Functional::details;

namespace {
  // Cover every alternative of !1956's GenericParam. The clone-based adapter
  // also accepts experiment-defined Param subclasses without editing this list.
  static_assert( []<typename... T>( std::type_identity<T>... ) {
    return ( std::constructible_from<Gaudi::Functional::Random::detail::Distribution, T const&> && ... );
  }( std::type_identity<Rndm::Gauss>{}, std::type_identity<Rndm::Exponential>{}, std::type_identity<Rndm::Chi2>{},
                 std::type_identity<Rndm::BreitWigner>{}, std::type_identity<Rndm::Landau>{},
                 std::type_identity<Rndm::BreitWignerCutOff>{}, std::type_identity<Rndm::StudentT>{},
                 std::type_identity<Rndm::Gamma>{}, std::type_identity<Rndm::Poisson>{},
                 std::type_identity<Rndm::Binomial>{}, std::type_identity<Rndm::Flat>{},
                 std::type_identity<Rndm::Bit>{}, std::type_identity<Rndm::DefinedPdf>{},
                 std::type_identity<Rndm::GaussianTail>{} ) );
  using namespace Gaudi::Functional;
  template <typename D, typename... T>
  concept ConfigurableDistribution =
      requires( Random::detail::PropertyBuilder<T>... properties ) { Random::configurable<D, T...>( properties... ); };
  static_assert( ConfigurableDistribution<Rndm::Flat, double, double> );
  static_assert( ConfigurableDistribution<Rndm::Poisson, double> );
  static_assert( !ConfigurableDistribution<Rndm::Flat, double> );
  static_assert( !ConfigurableDistribution<Rndm::Flat, double, double, double> );
  static_assert( !ConfigurableDistribution<Rndm::Flat, std::string, double> );
  static_assert( !ConfigurableDistribution<int, double> );
  static_assert( std::same_as<decltype( Random::detail::PropertyBuilder<double>{ "Value", 0 }.value ), double> );
  template <typename T>
  struct CustomInput {};
  template <typename T>
  struct CustomOutput {};
  struct Base : Gaudi::Algorithm {
    using Algorithm::Algorithm;
  };
  struct Legacy : Traits::BaseClass_t<Base> {
    template <typename T>
    using InputHandle                       = CustomInput<T>;
    static constexpr int experiment_feature = 42;
  };
  using Combined = Traits::use_<Legacy, Traits::OutputHandle_t<CustomOutput>>;
  static_assert( std::same_as<fd::BaseClass_t<Combined>, Base> );
  static_assert( std::same_as<fd::InputHandle_t<Combined, int>, CustomInput<int>> );
  static_assert( Combined::experiment_feature == 42 );
  static_assert( !std::derived_from<Combined, Gaudi::Algorithm> );
  static_assert( std::is_empty_v<Combined> );

  template <typename T>
  concept HasBase = requires { typename T::BaseClass; };
  static_assert( !HasBase<Traits::useDefaults> ); // downstream default-base detection
  using LateBase = Traits::use_<Traits::InputHandle_t<CustomInput>, Traits::BaseClass_t<Base>>;
  static_assert( std::same_as<fd::BaseClass_t<LateBase>, Base> );
  using RepeatedBase = Traits::use_<Legacy, Traits::BaseClass_t<Base>, Traits::BaseClass_t<Base>>;
  static_assert( std::same_as<fd::BaseClass_t<RepeatedBase>, Base> );
  using Repeated =
      Traits::use_<Combined, Combined, Traits::InputHandle_t<CustomInput>, Traits::OutputHandle_t<CustomOutput>>;
  static_assert( std::same_as<fd::InputHandle_t<Repeated, int>, CustomInput<int>> );
  static_assert( std::same_as<fd::OutputHandle_t<Repeated, int>, CustomOutput<int>> );
  static_assert( Repeated::experiment_feature == 42 );
  using RepeatedSelf = Traits::use_<Traits::DerivedClass_t<Base>, Traits::DerivedClass_t<Base>>;
  static_assert( std::same_as<RepeatedSelf::SelfDerivedType, Base> );

  // Default traits have no derived-class conversion; opted-in traits preserve
  // references, also for legacy and nested descriptors.
  struct OwnerBase {};
  struct Owner : OwnerBase {};
  constexpr Owner owner{};
  template <typename T>
  concept HasDerivedConversion = requires( OwnerBase const& base ) { T::asDerived( base ); };
  static_assert( !HasDerivedConversion<Traits::useDefaults> );
  static_assert( !HasDerivedConversion<Combined> );
  using OwnerTraits = Traits::use_<Traits::DerivedClass_t<Owner>>;
  using NestedOwner = Traits::use_<Traits::useDefaults, OwnerTraits, OwnerTraits>;
  static_assert(
      std::same_as<decltype( NestedOwner::asDerived( static_cast<OwnerBase const&>( owner ) ) ), Owner const&> );
  static_assert( &NestedOwner::asDerived( static_cast<OwnerBase const&>( owner ) ) == &owner );
  struct LegacyOwner {
    using SelfDerivedType = Owner;
  };
  static_assert( &Traits::use_<LegacyOwner>::asDerived( static_cast<OwnerBase const&>( owner ) ) == &owner );

  struct ViewA {};
  struct ViewB {};
  struct DoubleOutput {
    template <std::same_as<double> T>
    using OutputHandle = CustomOutput<T>;
  };
  using Selective = Traits::use_<Legacy, DoubleOutput, Traits::writeViewFor<int, ViewA>,
                                 Traits::use_<Traits::writeViewFor<float, ViewB>>, Traits::writeViewFor<int, ViewA>>;
  static_assert( std::same_as<fd::OutputHandle_t<Selective, int>, DataObjectWriteHandle<ViewA, int>> );
  static_assert( std::same_as<fd::OutputHandle_t<Selective, float>, DataObjectWriteHandle<ViewB, float>> );
  static_assert( std::same_as<fd::OutputHandle_t<Selective, double>, CustomOutput<double>> );
  static_assert( std::same_as<fd::OutputHandle_t<Selective, unsigned>, DataObjectWriteHandle<unsigned>> );
  using Opaque = Traits::use_<Selective, Traits::WriteOpaqueFor<char>>;
  static_assert( std::same_as<fd::OutputHandle_t<Opaque, int>, fd::OutputHandle_t<Selective, int>> );
  static_assert( std::same_as<fd::OutputHandle_t<Opaque, char>,
                              DataObjectWriteHandle<Traits::WriteOpaqueFor<char>::OpaqueView, char>> );

  template <typename T>
  struct Wrapper : T {
    using T::T;
    using Feature = void;
  };
  template <typename T>
  using HasFeature = std::bool_constant<requires { typename T::Feature; }>;
  using Wrapped    = Traits::use_<Legacy, Traits::ExtendBaseClass_t<Wrapper, HasFeature>,
                                  Traits::ExtendBaseClass_t<Wrapper, HasFeature>>;
  static_assert( std::same_as<fd::BaseClass_t<Wrapped>, Wrapper<Base>> );
  static_assert( std::same_as<fd::InputHandle_t<Wrapped, int>, CustomInput<int>> );
  using RepeatedWrapped = Traits::use_<Wrapped, Traits::BaseClass_t<Wrapper<Base>>>;
  static_assert( std::same_as<fd::BaseClass_t<RepeatedWrapped>, Wrapper<Base>> );
  using DefaultWrapped = Traits::use_<Traits::ExtendBaseClass_t<Wrapper>>;
  static_assert( std::same_as<fd::BaseClass_t<DefaultWrapped>, Wrapper<Gaudi::Algorithm>> );

  struct CustomPolicy {
    template <typename Previous>
    struct apply : Previous {
      static constexpr int extra = 7;
    };
  };
  static_assert( Traits::use_<Legacy, CustomPolicy>::extra == 7 );
  static_assert( Traits::use_<Legacy, CustomPolicy>::experiment_feature == 42 );

  struct Input {
    using configuration_type = int;
  };
  struct Output {
    using configuration_type = double;
  };
  static_assert( std::same_as<fd::HandleSpecs_t<Input, Output>,
                              std::tuple<std::pair<std::string, int>, std::pair<std::string, double>>> );
  static_assert( std::same_as<fd::HandleSpecs_t<fd::EventContextHandle>, std::tuple<std::tuple<>>> );
  using Vector = Gaudi::DataHandleVector<DataObjectReadHandle, int>;
  static_assert( std::same_as<fd::HandleSpec<Vector>::type, fd::LocationSpec::KeyValues> );

  struct ITool : extend_interfaces<IAlgTool> {};
  struct ToolBase : AlgTool {
    using AlgTool::AlgTool;
  };
  using Binder = ToolBinder<Gaudi::Interface::Bind::Box<ITool>( int const& ), Traits::BaseClass_t<ToolBase>>;
  static_assert( std::derived_from<Binder, ToolBase> );
  static_assert( std::same_as<Binder::InputSpecTuple, std::tuple<fd::LocationSpec::KeyValue>> );
} // namespace

int main() {
  using Specs = fd::LocationSpecs<fd::HandleSpecs_t<Input, Output>>;
  Specs specs{ { "input", 3 }, { "output", 4.5 } };
  // Do not depend on assertions being enabled in optimized builds.
  if ( std::get<0>( specs.tuple() ).second != 3 || std::get<1>( specs.tuple() ).second != 4.5 ) return 1;
  Specs deduced{ std::tuple{ std::pair{ "input", 3 }, std::pair{ "output", 4.5 } } };
  if ( deduced.tuple() != specs.tuple() ) return 4;
  Specs pairs{ std::pair{ "input", 3 }, std::pair{ "output", 4.5 } };
  Specs exactTuple{ specs.tuple() };
  Specs copied{ specs };
  Specs moved{ std::move( copied ) };
  if ( pairs.tuple() != specs.tuple() || exactTuple.tuple() != specs.tuple() || moved.tuple() != specs.tuple() )
    return 5;

  using Single = fd::LocationSpecs<fd::HandleSpecs_t<Input>>;
  Single singleBraced{ { "input", 3 } };
  Single singlePair{ std::pair{ "input", 3 } };
  Single singleArgs{ "input", 3 };
  Single singleTuple{ std::tuple{ std::pair{ "input", 3 } } };
  if ( singleBraced.tuple() != singlePair.tuple() || singleArgs.tuple() != singlePair.tuple() ||
       singleTuple.tuple() != singlePair.tuple() )
    return 6;
  fd::LocationSpecs<std::tuple<>> empty{};
  fd::LocationSpecs<std::tuple<>> emptyTuple{ std::tuple<>{} };
  if ( empty.tuple() != emptyTuple.tuple() ) return 7;

  using Location = fd::LocationSpecs<std::tuple<fd::LocationSpec::KeyValue>>;
  Location location{ "Input", "/Event/Input" };
  Location locationList{ { { "Input", "/Event/Input" } } };
  if ( location.tuple() != locationList.tuple() ) return 8;
  using Locations = fd::LocationSpecs<std::tuple<fd::LocationSpec::KeyValues>>;
  Locations locations{ "Inputs", { "/Event/A", "/Event/B" } };
  if ( std::get<0>( locations.tuple() ).second.size() != 2 ) return 9;
  using Same = fd::LocationSpecs<fd::HandleSpecs_t<Input, Input>>;
  Same same{ { { "first", 1 }, { "second", 2 } } };
  if ( std::get<1>( same.tuple() ).second != 2 ) return 2;
  try {
    Same wrong{ { { "only", 1 } } };
    return 3;
  } catch ( GaudiException const& ) {}
}

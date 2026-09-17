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

#include <GaudiKernel/DataObjectHandle.h>
#include <concepts>
#include <type_traits>

namespace Gaudi {
  class Algorithm;
}

namespace Gaudi::Functional {

  namespace Traits {

    template <typename Self>
    struct DerivedClass_t;

    // Traits descriptors used to customize Transformer and FilterPredicate.
    // Select the algorithm base and the input/output handles.
    // In case a type is not specified in the traits struct, a default is used.
    //
    // The defaults are:
    //
    //      using BaseClass = Gaudi::Algorithm
    //      template <typename T> using InputHandle = DataObjectReadHandle<T>;
    //      template <typename T> using OutputHandle = DataObjectWriteHandle<T>;
    //

    namespace detail {
      struct Empty {};

      // Merge selections, not base-class lookup results: ambiguous inherited
      // aliases would otherwise look absent to the framework's defaulting logic.
      struct Unspecified {};
      template <typename T>
      using Base = typename T::BaseClass;
      template <typename T>
      using Self = typename T::SelfDerivedType;
      template <typename Tr, typename T>
      using Input = typename Tr::template InputHandle<T>;
      template <typename Tr, typename T>
      using Output = typename Tr::template OutputHandle<T>;

      template <template <typename...> typename Alias, typename... T>
      struct Selection {
        using type = Unspecified;
      };
      template <template <typename...> typename Alias, typename... T>
        requires requires { typename Alias<T...>; }
      struct Selection<Alias, T...> {
        using type = Alias<T...>;
      };
      template <template <typename...> typename Alias, typename... T>
      using Selection_t = typename Selection<Alias, T...>::type;

      // A failed requires-expression alone cannot distinguish an absent name
      // from an ambiguous one. A fallback member remains accessible only when
      // the descriptor has no such name at all. Check template names separately
      // from their applications: constrained handles may legitimately omit T.
      struct FallbackNames {
        void BaseClass();
        void SelfDerivedType();
        void InputHandle();
        void OutputHandle();
      };
      template <typename T>
      struct ProbeNames : T, FallbackNames {};
      template <template <typename> typename>
      struct HandleTemplate {};
      template <typename T>
      constexpr bool valid_descriptor = [] {
        static_assert(
            requires { typename T::BaseClass; } || requires { &ProbeNames<T>::BaseClass; },
            "Invalid or ambiguous functional BaseClass trait" );
        static_assert(
            requires { typename T::SelfDerivedType; } || requires { &ProbeNames<T>::SelfDerivedType; },
            "Invalid or ambiguous functional SelfDerivedType trait" );
        static_assert(
            requires { typename HandleTemplate<T::template InputHandle>; } || requires { &ProbeNames<T>::InputHandle; },
            "Invalid or ambiguous functional InputHandle trait" );
        static_assert(
            requires {
              typename HandleTemplate<T::template OutputHandle>;
            } || requires { &ProbeNames<T>::OutputHandle; }, "Invalid or ambiguous functional OutputHandle trait" );
        return true;
      }();

      template <typename A, typename B>
      inline constexpr bool compatible =
          std::same_as<A, Unspecified> || std::same_as<B, Unspecified> || std::same_as<A, B>;
      template <typename A, typename B>
      struct Merge {
        static_assert( compatible<A, B>, "Conflicting functional trait selections" );
        using type = std::conditional_t<std::same_as<B, Unspecified>, A, B>;
      };
      template <template <typename...> typename Alias, typename Previous, typename Policy, typename... T>
      using Merged = typename Merge<Selection_t<Alias, Previous, T...>, Selection_t<Alias, Policy, T...>>::type;

      // Absence must stay SFINAE-friendly: defaults depend on the consumer (for
      // example Algorithm versus AlgTool, and TES versus tool input handles).
      template <typename T>
      struct Present : std::type_identity<T> {};
      template <>
      struct Present<Unspecified> {};
      template <typename Inherited, typename T>
      struct WithBase : Inherited {
        using BaseClass = T;
      };
      template <typename Inherited>
      struct WithBase<Inherited, Unspecified> : Inherited {};
      template <typename Inherited, typename T>
      struct WithSelf : Inherited {
        using SelfDerivedType = T;
        template <typename Algo>
        static constexpr T const& asDerived( Algo const& algo ) {
          return DerivedClass_t<T>::asDerived( algo );
        }
      };
      template <typename Inherited>
      struct WithSelf<Inherited, Unspecified> : Inherited {};

      template <typename Previous, typename Policy>
      struct Inherit : Previous, Policy {};
      template <typename Previous, typename Policy>
        requires std::is_base_of_v<Policy, Previous>
      struct Inherit<Previous, Policy> : Previous {};
      template <typename Previous>
      struct BaseClass {
        using type = Gaudi::Algorithm;
      };
      template <typename Previous>
        requires requires { typename Previous::BaseClass; }
      struct BaseClass<Previous> {
        using type = typename Previous::BaseClass;
      };

      // Legacy descriptors still compose by inheritance. Policies can instead
      // transform the preceding descriptor, without becoming algorithm bases.
      template <typename Previous, typename Policy>
      struct Apply : WithSelf<WithBase<Inherit<Previous, Policy>, Merged<Base, Previous, Policy>>,
                              Merged<Self, Previous, Policy>> {
        static_assert( valid_descriptor<Policy> );
        template <typename T>
        using InputHandle = typename Present<Merged<Input, Previous, Policy, T>>::type;
        template <typename T>
        using OutputHandle = typename Present<Merged<Output, Previous, Policy, T>>::type;
      };
      template <typename Previous, typename Policy>
        requires requires { typename Policy::template apply<Previous>; }
      struct Apply<Previous, Policy> : Policy::template apply<Previous> {};

      template <typename Previous, typename... Policies>
      struct Fold {
        using type = Previous;
      };
      template <typename Previous, typename First, typename... Rest>
      struct Fold<Previous, First, Rest...> : Fold<Apply<Previous, First>, Rest...> {};

    } // namespace detail

    // Policies apply left-to-right. Internal algorithms still receive one
    // descriptor; they never inherit from it. Legacy descriptors remain valid.
    template <typename... Policies>
    struct use_ : detail::Fold<detail::Empty, Policies...>::type {};

    namespace detail {
      template <typename Previous, typename... Policies>
      struct Apply<Previous, use_<Policies...>> : Fold<Previous, Policies...>::type {};
    } // namespace detail

    // helper classes one can inherit from to specify a specific trait
    template <typename Base>
    struct BaseClass_t {
      using BaseClass = Base;
    };

    // Only the selected algorithm base is wrapped, not the traits descriptor.
    template <typename>
    using NoFeature = std::false_type;
    template <template <typename> typename Wrapper, template <typename> typename HasFeature = NoFeature>
    struct ExtendBaseClass_t {
      template <typename Previous>
      struct apply : Previous {
        using Base      = typename detail::BaseClass<Previous>::type;
        using BaseClass = std::conditional_t<HasFeature<Base>::value, Base, Wrapper<Base>>;
      };
    };

    // Opt-in access to the final algorithm during argument acquisition. Handle
    // construction still receives the safely constructed framework base.
    template <typename Self>
    struct DerivedClass_t {
      using SelfDerivedType = Self;
      template <typename Algo>
      static constexpr Self const& asDerived( Algo const& algo ) {
        return static_cast<Self const&>( algo );
      }
    };

    template <template <typename> class Handle>
    struct InputHandle_t {
      template <typename T>
      using InputHandle = Handle<T>;
    };

    template <template <typename> class Handle>
    struct OutputHandle_t {
      template <typename T>
      using OutputHandle = Handle<T>;
    };

    template <typename Data, typename View>
    struct writeViewFor {
      template <std::same_as<Data> T>
      using OutputHandle = DataObjectWriteHandle<View, Data>;
    };

    // add support for objects that should reside in the TES for lifetime management, but should not
    // be used explicitly and/or directly by downstream code.
    template <typename Data>
    struct WriteOpaqueFor {
      struct OpaqueView {
        OpaqueView() = default;
        template <typename T>
        OpaqueView( T const& ) {}
      };

      template <std::same_as<Data> T>
      using OutputHandle = DataObjectWriteHandle<OpaqueView, Data>;
    };

    // this uses the defaults -- and it itself is the default ;-)
    using useDefaults = use_<>;
  } // namespace Traits
} // namespace Gaudi::Functional

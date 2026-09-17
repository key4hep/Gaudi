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
#include "Transformer.h"
#include "zip.h"

namespace Gaudi::Functional {
  namespace details {
    template <typename Fun, typename Container>
    void applyPostProcessing( const Fun& fun, Container& c ) {
      if constexpr ( requires { fun.postprocess( c ); } ) { fun.postprocess( c ); }
    }
  } // namespace details

  // Compatibility with ScalarTransformer<ScalarOp, Signature, Traits>.
  // New code selects ScalarOp through DerivedClass_t in the traits descriptor.
  template <typename ScalarOp, typename SignatureOrTraits = Traits::useDefaults,
            typename LegacyTraits = Traits::useDefaults>
  class ScalarTransformer
      : public ScalarTransformer<SignatureOrTraits, Traits::use_<LegacyTraits, Traits::DerivedClass_t<ScalarOp>>> {
    using Base = ScalarTransformer<SignatureOrTraits, Traits::use_<LegacyTraits, Traits::DerivedClass_t<ScalarOp>>>;

  public:
    using Base::Base;
  };

  // Scalar->Vector adapted N->1 algorithm
  template <typename Out, typename... In, typename Traits_>
  class ScalarTransformer<Out( const In&... ), Traits_, Traits::useDefaults>
      : public Transformer<Out( const In&... ), Traits_> {

    /// Access the scalar operator
    decltype( auto ) scalarOp() const {
      static_assert(
          requires { Traits::use_<Traits_>::asDerived( *this ); },
          "ScalarTransformer requires DerivedClass_t in its traits" );
      return Traits::use_<Traits_>::asDerived( *this );
    }

  public:
    using Transformer<Out( const In&... ), Traits_>::Transformer;

    /// The main operator
    Out operator()( const In&... in ) const override final {
      const auto inrange = details::zip::range( in... );
      Out        out;
      out.reserve( inrange.size() );
      auto& scalar = scalarOp();
      for ( const auto& tuple : inrange ) {
        /// Call the scalar operator with the objects obtained from the given tuple as arguments
        details::invoke_optionally(
            [&out]( auto&& arg ) { details::insert( out, std::forward<decltype( arg )>( arg ) ); },
            std::apply( [&]( const auto&... i ) { return scalar( details::deref( i )... ); }, tuple ) );
      }
      details::applyPostProcessing( scalar, out );
      return out;
    }
  };

  // Compatibility with MultiScalarTransformer<ScalarOp, Signature, Traits>.
  template <typename ScalarOp, typename SignatureOrTraits = Traits::useDefaults,
            typename LegacyTraits = Traits::useDefaults>
  class MultiScalarTransformer
      : public MultiScalarTransformer<SignatureOrTraits, Traits::use_<LegacyTraits, Traits::DerivedClass_t<ScalarOp>>> {
    using Base =
        MultiScalarTransformer<SignatureOrTraits, Traits::use_<LegacyTraits, Traits::DerivedClass_t<ScalarOp>>>;

  public:
    using Base::Base;
  };

  // Scalar->Vector adapted N->M algorithm
  template <typename... Out, typename... In, typename Traits_>
  class MultiScalarTransformer<std::tuple<Out...>( const In&... ), Traits_, Traits::useDefaults>
      : public MultiTransformer<std::tuple<Out...>( const In&... ), Traits_> {

    /// Access the scalar operator
    decltype( auto ) scalarOp() const {
      static_assert(
          requires { Traits::use_<Traits_>::asDerived( *this ); },
          "MultiScalarTransformer requires DerivedClass_t in its traits" );
      return Traits::use_<Traits_>::asDerived( *this );
    }

  public:
    using MultiTransformer<std::tuple<Out...>( const In&... ), Traits_>::MultiTransformer;

    /// The main operator
    std::tuple<Out...> operator()( const In&... in ) const override final {
      const auto         inrange = details::zip::range( in... );
      std::tuple<Out...> out;
      std::apply( [sz = inrange.size()]( auto&&... o ) { ( o.reserve( sz ), ... ); }, out );
      auto& scalar = scalarOp();
      for ( const auto& indata : inrange ) {
        std::apply(
            [&scalar, &indata]( auto&... out ) {
              /// Call the scalar operator with the objects obtained from the given indata,
              /// and invoke insert with it (unless the resulting type is an  optional,
              /// and the optional is not engaged)
              details::invoke_optionally(
                  [&out...]( auto&& outdata ) {
                    std::apply(
                        [&out...]( auto&&... outdata1 ) {
                          ( details::insert( out, std::forward<decltype( outdata1 )>( outdata1 ) ), ... );
                        },
                        std::forward<decltype( outdata )>( outdata ) );
                  },
                  std::apply( [&scalar]( const auto&... args ) { return scalar( details::deref( args )... ); },
                              indata ) );
            },
            out );
      }
      details::applyPostProcessing( scalar, out );
      return out;
    }
  };
} // namespace Gaudi::Functional

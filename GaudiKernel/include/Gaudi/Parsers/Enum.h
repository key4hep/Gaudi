/***********************************************************************************\
* (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations      *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                             *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities        *
* granted to it by virtue of its status as an Intergovernmental Organization         *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#pragma once

#include <Gaudi/EnumEntries.h>
#include <array>
#include <boost/preprocessor/seq/for_each.hpp>
#include <boost/preprocessor/tuple/elem.hpp>
#include <boost/preprocessor/variadic/to_seq.hpp>
#include <cstddef>
#include <utility>
#include <version>

#if defined( __cpp_impl_reflection ) && defined( __cpp_lib_reflection )
#  define GAUDI_USE_REFLECTIONS 1
#  include <meta>
#endif

namespace Gaudi::Enum {
#ifdef GAUDI_USE_REFLECTIONS
  namespace details {
    template <typename E>
    consteval auto reflectedEntries() {
      std::array<Entry<E>, std::meta::enumerators_of( ^^E ).size()> entries{};
      std::size_t                                                   index = 0;
      for ( auto enumerator : std::meta::enumerators_of( ^^E ) ) {
        entries[index++] = { std::meta::extract<E>( enumerator ), std::meta::identifier_of( enumerator ) };
      }
      return entries;
    }
  } // namespace details
#endif

  /// Stateless Gaudi property verifier for a subset of enum values.
  template <auto First, decltype( First )... Rest>
    requires std::is_enum_v<decltype( First )>
  struct AllowedValues {
    using E = decltype( First );

    static constexpr bool accepts( E value ) { return value == First || ( ( value == Rest ) || ... ); }

    static std::string allowedEnumNames()
      requires Registered<E>
    {
      return allowedNames( enumEntries( First ), accepts );
    }

    void operator()( E value ) const {
      if ( accepts( value ) ) return;
      auto message = "Enum value " + std::to_string( static_cast<std::underlying_type_t<E>>( value ) ) +
                     " is not allowed for this property";
      if constexpr ( Registered<E> ) message += "; allowed names: " + allowedEnumNames();
      throw std::out_of_range{ std::move( message ) };
    }
  };
} // namespace Gaudi::Enum

#define GAUDI_DETAIL_ENUM_DECLARE_ENTRY( Name, ... ) Name __VA_OPT__( = __VA_ARGS__ ),
#define GAUDI_DETAIL_ENUM_DECLARE_EACH( R, Data, Entry ) GAUDI_DETAIL_ENUM_DECLARE_ENTRY Entry

#define GAUDI_DETAIL_ENUM_ENTRY( Type, Name ) ::Gaudi::Enum::Entry<Type>{ Type::Name, #Name },
#define GAUDI_DETAIL_ENUM_REGISTER_EACH( R, Type, Name ) GAUDI_DETAIL_ENUM_ENTRY( Type, Name )
#define GAUDI_DETAIL_ENUM_METADATA_EACH( R, Type, Entry )                                                              \
  GAUDI_DETAIL_ENUM_REGISTER_EACH( R, Type, BOOST_PP_TUPLE_ELEM( 0, Entry ) )
#define GAUDI_DETAIL_ENUM_ENTRIES( Type, Each, ... )                                                                   \
  std::array { BOOST_PP_SEQ_FOR_EACH( Each, Type, BOOST_PP_VARIADIC_TO_SEQ( __VA_ARGS__ ) ) }

#define GAUDI_DETAIL_ENUM_REGISTER( Type, Entries )                                                                    \
  constexpr auto enumEntries( Type ) { return Entries; }

#ifdef GAUDI_USE_REFLECTIONS
#  define GAUDI_DETAIL_ENUM_DECLARED_ENTRIES( Type, ... ) ::Gaudi::Enum::details::reflectedEntries<Type>()
#else
#  define GAUDI_DETAIL_ENUM_DECLARED_ENTRIES( Type, ... )                                                              \
    GAUDI_DETAIL_ENUM_ENTRIES( Type, GAUDI_DETAIL_ENUM_METADATA_EACH, __VA_ARGS__ )
#endif

/**
 * Declare a scoped enum and its Gaudi name table in the enclosing namespace.
 * Pass each enumerator as a parenthesized name and optional initializer.
 * Registration supplies enumEntries by ADL. For direct calls, bring
 * Gaudi::Parsers::parse or Gaudi::Utils::toString and toStream into scope.
 *
 * @code
 * GAUDI_DECLARE_ENUM( Mode, int, ( Read, 3 ), ( Write, Read + 2 ), ( Update ) )
 * @endcode
 */
#define GAUDI_DECLARE_ENUM( Type, UnderlyingType, ... )                                                                \
  enum class Type : UnderlyingType {                                                                                   \
    BOOST_PP_SEQ_FOR_EACH( GAUDI_DETAIL_ENUM_DECLARE_EACH, _, BOOST_PP_VARIADIC_TO_SEQ( __VA_ARGS__ ) )                \
  };                                                                                                                   \
  GAUDI_DETAIL_ENUM_REGISTER( Type, GAUDI_DETAIL_ENUM_DECLARED_ENTRIES( Type, __VA_ARGS__ ) )

/**
 * Register selected names from an existing enum for Gaudi properties.
 * Invoke in the enum's namespace, with an unqualified type name.
 * Keep one registration per enum in a shared header. Every translation unit
 * must see the same inline `enumEntries` definition. Registering different
 * name lists for the same enum in separate translation units violates the
 * one-definition rule.
 *
 * @code
 * enum class Mode { Read, Write, Internal };
 * GAUDI_REGISTER_ENUM( Mode, Read, Write )
 * @endcode
 *
 * For a nested enum, prefix the macro with `friend` inside the enclosing class,
 * before declaring any properties of that type. The macro defines the
 * non-member function `enumEntries(Mode)`. The `friend` declaration hides it
 * from ordinary lookup but Gaudi can find it by argument-dependent lookup
 * on a value of type `Mode`.
 *
 * @code
 * class Component {
 *   enum class Mode { Read, Write, Internal };
 *   friend GAUDI_REGISTER_ENUM( Mode, Read, Write )
 *
 *   Gaudi::Property<Mode> m_mode{ "Mode", Mode::Read };
 * };
 * @endcode
 */
#define GAUDI_REGISTER_ENUM( Type, ... )                                                                               \
  GAUDI_DETAIL_ENUM_REGISTER( Type, GAUDI_DETAIL_ENUM_ENTRIES( Type, GAUDI_DETAIL_ENUM_REGISTER_EACH, __VA_ARGS__ ) )

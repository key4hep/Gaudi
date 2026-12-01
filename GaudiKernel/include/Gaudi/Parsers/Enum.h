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

#include <GaudiKernel/StatusCode.h>
#include <algorithm>
#include <array>
#include <boost/preprocessor/seq/for_each.hpp>
#include <boost/preprocessor/tuple/elem.hpp>
#include <boost/preprocessor/variadic/to_seq.hpp>
#include <cstddef>
#include <iomanip>
#include <optional>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <version>

#if defined( __cpp_impl_reflection ) && defined( __cpp_lib_reflection )
#  define GAUDI_USE_REFLECTIONS 1
#  include <meta>
#endif

namespace Gaudi::Enum {
  template <typename E>
  struct Entry {
    E                value{};
    std::string_view name;
  };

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

  /// Aliases are formatted using the first declared name for their value.
  template <typename E, std::size_t N>
  constexpr std::optional<std::string_view> nameOf( E value, const std::array<Entry<E>, N>& entries ) {
    const auto found = std::ranges::find( entries, value, &Entry<E>::value );
    if ( found == entries.end() ) return std::nullopt;
    return found->name;
  }

  /// Accept a declared name, optionally enclosed in matching single or double quotes.
  /// Leave the output untouched when the name is unrecognized.
  template <typename E, std::size_t N>
  StatusCode parse( E& value, std::string_view name, const std::array<Entry<E>, N>& entries ) {
    if ( name.size() >= 2 && ( name.front() == '\'' || name.front() == '"' ) && name.front() == name.back() ) {
      name.remove_prefix( 1 );
      name.remove_suffix( 1 );
    }
    const auto found = std::ranges::find( entries, name, &Entry<E>::name );
    if ( found == entries.end() ) return StatusCode::FAILURE;
    value = found->value;
    return StatusCode::SUCCESS;
  }

  template <typename E, std::size_t N>
  std::string toString( E value, const std::array<Entry<E>, N>& entries ) {
    if ( auto name = nameOf( value, entries ) ) return std::string{ *name };
    throw std::invalid_argument{ "Unrecognized enum value " +
                                 std::to_string( static_cast<std::underlying_type_t<E>>( value ) ) };
  }

  /// Stateless Gaudi property verifier for a subset of enum values.
  template <auto First, decltype( First )... Rest>
    requires std::is_enum_v<decltype( First )>
  struct AllowedValues {
    using E = decltype( First );

    void operator()( E value ) const {
      if ( value == First || ( ( value == Rest ) || ... ) ) return;
      throw std::out_of_range{ "Enum value " + std::to_string( static_cast<std::underlying_type_t<E>>( value ) ) +
                               " is not allowed for this property" };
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
  inline constexpr auto Type##_enum_entries = Entries;                                                                 \
  constexpr const auto& enumEntries( Type ) { return Type##_enum_entries; }                                            \
  inline StatusCode     parse( Type& value, std::string_view name ) {                                                  \
    return ::Gaudi::Enum::parse( value, name, Type##_enum_entries );                                               \
  }                                                                                                                    \
  inline std::string   toString( Type value ) { return ::Gaudi::Enum::toString( value, Type##_enum_entries ); }        \
  inline std::ostream& toStream( Type value, std::ostream& os ) {                                                      \
    return os << std::quoted( toString( value ), '\'' );                                                               \
  }                                                                                                                    \
  inline std::ostream& operator<<( std::ostream& os, Type value ) { return toStream( value, os ); }

#ifdef GAUDI_USE_REFLECTIONS
#  define GAUDI_DETAIL_ENUM_DECLARED_ENTRIES( Type, ... ) ::Gaudi::Enum::details::reflectedEntries<Type>()
#else
#  define GAUDI_DETAIL_ENUM_DECLARED_ENTRIES( Type, ... )                                                              \
    GAUDI_DETAIL_ENUM_ENTRIES( Type, GAUDI_DETAIL_ENUM_METADATA_EACH, __VA_ARGS__ )
#endif

/**
 * Declare a scoped enum and its Gaudi property hooks in the enclosing namespace.
 * Pass each enumerator as a parenthesized name and optional initializer.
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
 *
 * @code
 * enum class Mode { Read, Write, Internal };
 * GAUDI_REGISTER_ENUM( Mode, Read, Write )
 * @endcode
 */
#define GAUDI_REGISTER_ENUM( Type, ... )                                                                               \
  GAUDI_DETAIL_ENUM_REGISTER( Type, GAUDI_DETAIL_ENUM_ENTRIES( Type, GAUDI_DETAIL_ENUM_REGISTER_EACH, __VA_ARGS__ ) )

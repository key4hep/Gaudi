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

#include <algorithm>
#include <concepts>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>

namespace Gaudi::Enum {
  template <typename E>
  struct Entry {
    E                value;
    std::string_view name;
  };

  /// A table of Entry<E> values supplied by ADL on the enum.
  template <typename E>
  concept Registered = std::is_enum_v<E> && requires( E value ) {
    requires std::same_as<typename std::remove_cvref_t<decltype( enumEntries( value ) )>::value_type, Entry<E>>;
  };

  template <typename Entries>
  std::string allowedNames( const Entries& entries, auto accepts ) {
    std::string names;
    for ( const auto& entry : entries ) {
      if ( !accepts( entry.value ) ) continue;
      if ( !names.empty() ) names += ", ";
      names += entry.name;
    }
    return names;
  }

  template <Registered E>
  std::string allowedNames( E value ) {
    return allowedNames( enumEntries( value ), []( E ) { return true; } );
  }

  /// Aliases are formatted using the first declared name for their value.
  /// Throws std::invalid_argument if the value is absent from the table.
  template <Registered E>
  std::string_view name( E value ) {
    const auto& entries = enumEntries( value );
    const auto  found   = std::ranges::find( entries, value, &Entry<E>::value );
    if ( found != entries.end() ) return found->name;
    throw std::invalid_argument{ "Unrecognized enum value " +
                                 std::to_string( static_cast<std::underlying_type_t<E>>( value ) ) +
                                 "; allowed names: " + allowedNames( value ) };
  }
} // namespace Gaudi::Enum

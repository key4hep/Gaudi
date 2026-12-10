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
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE test_EnumDeclaration
#include <boost/test/unit_test.hpp>

#include <Gaudi/Parsers/CommonParsers.h>
#include <Gaudi/Parsers/Enum.h>
#include <Gaudi/Property.h>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <vector>

namespace {
  using Gaudi::Parsers::parse;
  using Gaudi::Utils::toString;

  GAUDI_DECLARE_ENUM( AccessMode, int, ( Read, 3 ), ( Write, Read + 2 ), ( Update ), ( Append, Write ) )
  static_assert( static_cast<int>( AccessMode::Read ) == 3 );
  static_assert( static_cast<int>( AccessMode::Write ) == 5 );
  static_assert( static_cast<int>( AccessMode::Update ) == 6 );
  static_assert( enumEntries( AccessMode::Read ).size() == 4 );
  static_assert( enumEntries( AccessMode::Read )[3].value == AccessMode::Append );
  static_assert( enumEntries( AccessMode::Read )[3].name == "Append" );
} // namespace

BOOST_AUTO_TEST_CASE( enum_property_parsing_and_formatting ) {
  auto mode = AccessMode::Read;
  for ( auto invalid : { "", "'", "\"", "''", "'Write\"", "5", "Unknown" } ) {
    BOOST_CHECK( parse( mode, invalid ).isFailure() );
    BOOST_CHECK( mode == AccessMode::Read );
  }
  BOOST_CHECK( parse( mode, "\"Append\"" ).isSuccess() );
  BOOST_CHECK( mode == AccessMode::Write );
  BOOST_CHECK_EQUAL( toString( mode ), "Write" );
  BOOST_CHECK_EXCEPTION( toString( static_cast<AccessMode>( -7 ) ), std::invalid_argument, []( const auto& error ) {
    return std::string_view{ error.what() } == "Unrecognized enum value -7; allowed names: Read, Write, Update, Append";
  } );

  Gaudi::Property<AccessMode> property{ "Mode", AccessMode::Read };
  BOOST_CHECK( property.fromString( "'Update'" ).isSuccess() );
  BOOST_CHECK( property.value() == AccessMode::Update );
  BOOST_CHECK_EQUAL( property.toString(), "Update" );
  std::ostringstream stream;
  property.toStream( stream );
  BOOST_CHECK_EQUAL( stream.str(), "'Update'" );
  Gaudi::Property<AccessMode> roundtrip{ "Mode", AccessMode::Read };
  BOOST_CHECK( roundtrip.fromString( property.toString() ).isSuccess() );
  BOOST_CHECK( roundtrip.value() == AccessMode::Update );
}

BOOST_AUTO_TEST_CASE( enum_property_rejects_invalid_values ) {
  using Gaudi::Details::Property::ParsingErrorPolicy;
  using Gaudi::Details::Property::setParsingErrorPolicy;

  Gaudi::Property<AccessMode> property{ "Mode", AccessMode::Update };
  const auto                  previous = setParsingErrorPolicy( ParsingErrorPolicy::Ignore );
  StatusCode                  status   = StatusCode::SUCCESS;
  BOOST_CHECK_NO_THROW( status = property.fromString( "Unsupported" ) );
  setParsingErrorPolicy( previous );
  BOOST_CHECK( status.isFailure() );
  BOOST_CHECK( property.value() == AccessMode::Update );

  property = static_cast<AccessMode>( -7 );
  BOOST_CHECK_THROW( property.toString(), std::invalid_argument );
  std::ostringstream stream;
  BOOST_CHECK_THROW( property.toStream( stream ), std::invalid_argument );
  BOOST_CHECK( stream.str().empty() );
}

BOOST_AUTO_TEST_CASE( enum_property_accepts_only_selected_values ) {
  using Gaudi::Details::Property::ParsingErrorPolicy;
  using Gaudi::Details::Property::setParsingErrorPolicy;
  using Verifier = Gaudi::Enum::AllowedValues<AccessMode::Read, AccessMode::Write>;
  using Property = Gaudi::Property<AccessMode, Verifier>;
  static_assert( std::is_empty_v<Verifier> );

  BOOST_CHECK_THROW( ( Property{ "Mode", AccessMode::Update } ), std::out_of_range );
  Property property{ "Mode", AccessMode::Read };
  BOOST_REQUIRE( property.fromString( "Append" ).isSuccess() );
  BOOST_CHECK( property.value() == AccessMode::Write );

  const auto previous = setParsingErrorPolicy( ParsingErrorPolicy::Exception );
  for ( auto invalid : { "Update", "Unknown" } ) {
    BOOST_CHECK_EXCEPTION( property.fromString( invalid ).ignore(), GaudiException, []( const auto& error ) {
      return std::string_view{ error.message() }.find( "allowed names: Read, Write, Append" ) != std::string_view::npos;
    } );
  }
  setParsingErrorPolicy( previous );
  BOOST_CHECK( property.value() == AccessMode::Write );

  BOOST_CHECK_THROW( property = AccessMode::Update, std::out_of_range );
  BOOST_CHECK( property.value() == AccessMode::Write );
}

BOOST_AUTO_TEST_CASE( enum_property_containers ) {
  using Gaudi::Parsers::parse;

  std::vector<AccessMode> modes{ AccessMode::Update };
  BOOST_CHECK( parse( modes, "['Read', 'Unsupported']" ).isFailure() );
  BOOST_CHECK( parse( modes, "[\"'Read'\"]" ).isFailure() );
  BOOST_CHECK( ( modes == std::vector{ AccessMode::Update } ) );
  BOOST_CHECK( parse( modes, "['Write', 'Read', 'Append']" ).isSuccess() );
  BOOST_CHECK( ( modes == std::vector{ AccessMode::Write, AccessMode::Read, AccessMode::Write } ) );

  std::set<AccessMode> unique{ AccessMode::Update };
  BOOST_CHECK( parse( unique, "['Read', 'Unsupported']" ).isFailure() );
  BOOST_CHECK( ( unique == std::set{ AccessMode::Update } ) );
  BOOST_CHECK( parse( unique, "['Write', 'Read', 'Append']" ).isSuccess() );
  BOOST_CHECK( ( unique == std::set{ AccessMode::Read, AccessMode::Write } ) );
  BOOST_CHECK( parse( unique, "[]" ).isSuccess() );
  BOOST_CHECK( unique.empty() );
}

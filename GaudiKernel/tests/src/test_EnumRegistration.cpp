/***********************************************************************************\
* (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations      *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE test_EnumRegistration
#include <boost/test/unit_test.hpp>

#include <Gaudi/Parsers/Enum.h>
#include <Gaudi/Property.h>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace Example {
  enum class AccessMode { Read = 3, Write = 8, Internal, Alias = Write };

  // Register the names accepted by property parsing in the enum's namespace.
  GAUDI_REGISTER_ENUM( AccessMode, Read, Write )

  class Component {
    enum class Mode { Default, Alternate, Internal };
    // clang-format off
    friend GAUDI_REGISTER_ENUM( Mode, Default, Alternate )

  public:
    Gaudi::Property<Mode> mode{ "Mode", Mode::Default };
    // clang-format on
  };

  enum class Customized { Standard };
  GAUDI_REGISTER_ENUM( Customized, Standard )

  StatusCode parse( Customized& value, std::string_view input ) {
    return Gaudi::Parsers::parse( value, input == "legacy" ? "Standard" : input );
  }
  std::string   toString( Customized ) { return "legacy"; }
  std::ostream& toStream( Customized, std::ostream& output ) { return output << "'legacy'"; }
  std::ostream& operator<<( std::ostream& output, Customized value ) { return toStream( value, output ); }
} // namespace Example

namespace {
  using Example::AccessMode;
  using Gaudi::Details::Property::ParsingErrorPolicy;
  using Gaudi::Details::Property::setParsingErrorPolicy;

  struct ReportParseFailuresAsStatus {
    ParsingErrorPolicy previous = setParsingErrorPolicy( ParsingErrorPolicy::Ignore );
    ~ReportParseFailuresAsStatus() { setParsingErrorPolicy( previous ); }
  };
} // namespace

BOOST_FIXTURE_TEST_SUITE( enum_registration, ReportParseFailuresAsStatus )

BOOST_AUTO_TEST_CASE( scalar_property ) {
  Gaudi::Property<AccessMode> mode{ "Mode", AccessMode::Read };
  BOOST_REQUIRE( mode.fromString( "'Write'" ).isSuccess() );
  BOOST_CHECK( mode.value() == AccessMode::Write );
  BOOST_CHECK_EQUAL( mode.toString(), "Write" );

  for ( auto name : { "Internal", "Alias", "8" } ) {
    BOOST_CHECK( mode.fromString( name ).isFailure() );
    BOOST_CHECK( mode.value() == AccessMode::Write );
  }
}

BOOST_AUTO_TEST_CASE( vector_property ) {
  Gaudi::Property<std::vector<AccessMode>> modes{ "Modes", {} };
  const std::vector                        expected{ AccessMode::Write, AccessMode::Read, AccessMode::Write };
  BOOST_REQUIRE( modes.fromString( "['Write', 'Read', 'Write']" ).isSuccess() );
  BOOST_CHECK( modes.value() == expected );
  BOOST_CHECK( modes.fromString( "['Read', 'Internal']" ).isFailure() );
  BOOST_CHECK( modes.value() == expected );

  Gaudi::Property<std::vector<AccessMode>> roundtrip{ "Modes", {} };
  BOOST_REQUIRE( roundtrip.fromString( modes.toString() ).isSuccess() );
  BOOST_CHECK( roundtrip.value() == expected );
}

BOOST_AUTO_TEST_CASE( set_property ) {
  Gaudi::Property<std::set<AccessMode>> modes{ "Modes", {} };
  const std::set                        expected{ AccessMode::Read, AccessMode::Write };
  BOOST_REQUIRE( modes.fromString( "['Write', 'Read', 'Write']" ).isSuccess() );
  BOOST_CHECK( modes.value() == expected );
  BOOST_CHECK( modes.fromString( "['Read', 'Alias']" ).isFailure() );
  BOOST_CHECK( modes.value() == expected );

  Gaudi::Property<std::set<AccessMode>> roundtrip{ "Modes", {} };
  BOOST_REQUIRE( roundtrip.fromString( modes.toString() ).isSuccess() );
  BOOST_CHECK( roundtrip.value() == expected );
}

BOOST_AUTO_TEST_CASE( unordered_set_property ) {
  Gaudi::Property<std::unordered_set<AccessMode>> modes{ "Modes", {} };
  const std::unordered_set                        expected{ AccessMode::Read, AccessMode::Write };
  BOOST_REQUIRE( modes.fromString( "{'Write', 'Read', 'Write'}" ).isSuccess() );
  BOOST_CHECK( modes.value() == expected );
  BOOST_CHECK( modes.fromString( "{'Read', 'Internal'}" ).isFailure() );
  BOOST_CHECK( modes.value() == expected );

  Gaudi::Property<std::unordered_set<AccessMode>> roundtrip{ "Modes", {} };
  BOOST_REQUIRE( roundtrip.fromString( modes.toString() ).isSuccess() );
  BOOST_CHECK( roundtrip.value() == expected );
  BOOST_REQUIRE( modes.fromString( "set()" ).isSuccess() );
  BOOST_CHECK( modes.value().empty() );
}

BOOST_AUTO_TEST_CASE( unregistered_values_and_aliases ) {
  using Gaudi::Utils::toString;
  BOOST_CHECK_THROW( toString( AccessMode::Internal ), std::invalid_argument );
  BOOST_CHECK_EQUAL( toString( AccessMode::Alias ), "Write" );
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_CASE( registered_class_local_enum ) {
  Example::Component component;
  using Mode = decltype( component.mode )::ValueType;
  auto& mode = component.mode;
  BOOST_REQUIRE( mode.fromString( "Alternate" ).isSuccess() );
  BOOST_CHECK( mode.value() == Mode::Alternate );
  BOOST_CHECK_EQUAL( mode.toString(), "Alternate" );
  using Gaudi::Parsers::parse;
  auto value = mode.value();
  BOOST_CHECK( parse( value, "Internal" ).isFailure() );
  BOOST_CHECK( value == Mode::Alternate );
  Gaudi::Property<std::vector<Mode>> modes{ "Modes", {} };
  BOOST_REQUIRE( modes.fromString( "['Alternate', 'Default']" ).isSuccess() );
  BOOST_CHECK_EQUAL( modes.toString(), "[ 'Alternate' , 'Default' ]" );
}

BOOST_AUTO_TEST_CASE( existing_overloads_win ) {
  using Example::Customized;
  Gaudi::Property<Customized> mode{ "Mode", Customized::Standard };
  BOOST_REQUIRE( mode.fromString( "legacy" ).isSuccess() );
  BOOST_CHECK_EQUAL( mode.toString(), "legacy" );
  std::ostringstream stream;
  mode.toStream( stream );
  using Gaudi::Utils::operator<<;
  stream << mode.value();
  BOOST_CHECK_EQUAL( stream.str(), "'legacy''legacy'" );
}

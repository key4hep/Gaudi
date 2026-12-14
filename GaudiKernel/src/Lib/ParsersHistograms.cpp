// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Parsers/CommonParsers.h>
#include <Gaudi/Parsers/Factory.h>

StatusCode Gaudi::Parsers::parse( Gaudi::Histo1DDef& result, std::string_view input ) {
  return Gaudi::Parsers::parse_( result, input );
}
StatusCode Gaudi::Parsers::parse( std::map<std::string, Gaudi::Histo1DDef>& result, std::string_view input ) {
  return Gaudi::Parsers::parse_( result, input );
}
StatusCode Gaudi::Parsers::parse( std::map<std::string, Gaudi::Histo1DDef, std::less<>>& result,
                                  std::string_view                                       input ) {
  return Gaudi::Parsers::parse_( result, input );
}

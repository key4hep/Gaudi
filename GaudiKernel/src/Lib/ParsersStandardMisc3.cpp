// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "ParsersStandardMiscCommon.h"

PARSERS_DEF_FOR_STRMAP( int )
PARSERS_DEF_FOR_STRMAP( unsigned int )
PARSERS_DEF_FOR_STRMAP( double )
PARSERS_DEF_FOR_STRMAP( std::vector<std::string> )

StatusCode Gaudi::Parsers::parse( std::map<Gaudi::StringKey, unsigned int>& result, std::string_view input ) {
  return Gaudi::Parsers::parse_( result, input );
}

StatusCode Gaudi::Parsers::parse( std::map<Gaudi::StringKey, unsigned int, std::less<>>& result,
                                  std::string_view                                       input ) {
  return Gaudi::Parsers::parse_( result, input );
}

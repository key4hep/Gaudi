// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "ParsersStandardMiscCommon.h"

PARSERS_DEF_FOR_STRMAP( std::vector<int> )
PARSERS_DEF_FOR_STRMAP( std::vector<double> )

StatusCode Gaudi::Parsers::parse( std::map<int, std::string>& result, std::string_view input ) {
  return Gaudi::Parsers::parse_( result, input );
}

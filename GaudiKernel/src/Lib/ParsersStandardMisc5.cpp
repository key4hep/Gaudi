// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "ParsersStandardMiscCommon.h"

StatusCode Gaudi::Parsers::parse( std::map<unsigned int, std::string>& result, std::string_view input ) {
  return Gaudi::Parsers::parse_( result, input );
}

StatusCode Gaudi::Parsers::parse( std::string& name, std::string& value, std::string_view input ) {
  Skipper                                      skipper;
  KeyValueGrammar<IteratorT, Skipper>          g;
  KeyValueGrammar<IteratorT, Skipper>::ResultT result;
  auto                                         iter = input.begin();
  bool parse_result = qi::phrase_parse( iter, input.end(), g, skipper, result ) && ( iter == input.end() );
  if ( parse_result ) {
    name  = result.first;
    value = result.second;
    return StatusCode::SUCCESS;
  }
  return StatusCode::FAILURE;
}

using DoublePair = std::pair<double, double>;
PARSERS_DEF_FOR_STRMAP( DoublePair )

// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Gaudi/Parsers/CommonParsers.h>
#include <Gaudi/Parsers/Factory.h>
#include <GaudiKernel/StatusCode.h>
#include <GaudiKernel/StringKey.h>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#define PARSERS_DEF_FOR_STRMAP( ValueType )                                                                            \
  StatusCode Gaudi::Parsers::parse( std::map<std::string, ValueType>& result, std::string_view input ) {               \
    return Gaudi::Parsers::parse_( result, input );                                                                    \
  }                                                                                                                    \
  StatusCode Gaudi::Parsers::parse( std::map<std::string, ValueType, std::less<>>& result, std::string_view input ) {  \
    return Gaudi::Parsers::parse_( result, input );                                                                    \
  }

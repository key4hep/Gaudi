// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Gaudi/Parsers/CommonParsers.h>
#include <Gaudi/Parsers/Factory.h>
#include <set>
#include <string_view>
#include <unordered_set>

#define PARSERS_DEF_FOR_SET( InnerType )                                                                               \
  StatusCode Gaudi::Parsers::parse( std::set<InnerType>& result, std::string_view input ) {                            \
    return Gaudi::Parsers::parse_( result, input );                                                                    \
  }                                                                                                                    \
  StatusCode Gaudi::Parsers::parse( std::unordered_set<InnerType>& result, std::string_view input ) {                  \
    return Gaudi::Parsers::parse_( result, input );                                                                    \
  }

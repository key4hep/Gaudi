// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Gaudi/Parsers/CommonParsers.h>
#include <Gaudi/Parsers/Factory.h>
#include <string>
#include <vector>

#define PARSERS_DEF_FOR_LIST( InnerType )                                                                              \
  StatusCode Gaudi::Parsers::parse( std::vector<InnerType>& result, std::string_view input ) {                         \
    return Gaudi::Parsers::parse_( result, input );                                                                    \
  }

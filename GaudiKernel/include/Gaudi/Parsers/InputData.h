// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <string>

namespace Gaudi {
  namespace Parsers {
    /// Helper class to enable ADL for parsers
    struct InputData : std::string {
      InputData( const std::string& s ) : std::string{ s } {}
      using std::string::string;
      using std::string::operator=;
    };
  } // namespace Parsers
} // namespace Gaudi

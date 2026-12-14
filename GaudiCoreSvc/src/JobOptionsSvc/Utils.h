// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <string>

namespace Gaudi {
  namespace Parsers {
    namespace Utils {
      std::string replaceEnvironments( std::string_view input );
    } // namespace Utils
  } // namespace Parsers
} // namespace Gaudi

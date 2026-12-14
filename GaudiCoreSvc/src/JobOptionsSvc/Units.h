// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "Position.h"
#include <map>
#include <string>

namespace Gaudi {
  namespace Parsers {
    class Units final {
    public:
      using Container         = std::map<std::string, std::pair<double, Position>, std::less<>>;
      using ValueWithPosition = Container::mapped_type;

      bool Add( std::string name, double value );
      bool Add( std::string name, double value, const Position& pos );

      bool Find( std::string_view name, ValueWithPosition& result ) const;
      bool Find( std::string_view name, double& result ) const;

    private:
      Container units_;
    };

  } // namespace Parsers
} // namespace Gaudi

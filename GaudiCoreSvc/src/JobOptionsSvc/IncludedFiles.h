// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <map>
#include <string>
#include <string_view>

namespace Gaudi {
  namespace Parsers {
    class Position;
    class IncludedFiles {
    public:
      using Container = std::map<std::string, Position, std::less<>>;

    public:
      bool AddFile( std::string filename, Position from );
      bool IsIncluded( std::string_view filename ) const;
      bool GetPosition( std::string_view filename, const Position** pos ) const;

    private:
      Container container_;
    };
  } // namespace Parsers
} // namespace Gaudi

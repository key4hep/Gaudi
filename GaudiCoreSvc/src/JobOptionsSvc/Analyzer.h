// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <string_view>

namespace Gaudi {
  namespace Parsers {
    class Messages;
    class Catalog;
    class Units;
    struct Node;
    class PragmaOptions;

    /** Parse and analyze filename, save all messages and properties. Also output
     *  AST tree (http://en.wikipedia.org/wiki/Abstract_syntax_tree).
     *  Returns true if there were no errors during analysis.
     */
    bool ReadOptions( std::string_view filename, std::string_view search_path, Messages* messages, Catalog* catalog,
                      Units* units, PragmaOptions* pragma, Node* root );
  } // namespace Parsers
} // namespace Gaudi

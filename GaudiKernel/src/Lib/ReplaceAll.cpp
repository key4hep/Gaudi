// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <boost/algorithm/string/replace.hpp>
#include <string>
#include <string_view>

namespace details {
  // External implementation using boost not to have to include
  // boost in a header file
  std::string replace_all( std::string str, std::string_view from, std::string_view to ) {
    if ( from.empty() ) return str;
    boost::replace_all( str, from, to );
    return str;
  }
} // namespace details

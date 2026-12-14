// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
/// @fixme workaround for a warning in a Boost spirit header
/// ```
/// include/boost/spirit/.../real_impl.hpp:337:45: warning: 'n' may be used uninitialized [-Wmaybe-uninitialized]
///   337 |             traits::assign_to(traits::negate(neg, n), attr);
///       |                               ~~~~~~~~~~~~~~^~~~~~~~
/// ```
#ifndef __clang__
#  pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif
#include <Gaudi/Parsers/Factory.h>
#include <GaudiKernel/VectorMap.h>

StatusCode Gaudi::Parsers::parse( GaudiUtils::VectorMap<std::string, double>& result, std::string_view input ) {
  return Gaudi::Parsers::parse_( result, input );
}

StatusCode Gaudi::Parsers::parse( GaudiUtils::VectorMap<Gaudi::StringKey, double>& result, std::string_view input ) {
  return Gaudi::Parsers::parse_( result, input );
}

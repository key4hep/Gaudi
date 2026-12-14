// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/EventContext.h>

std::ostream& operator<<( std::ostream& os, const EventContext& ctx ) { return os << std::format( "{}", ctx ); }

std::ostream& operator<<( std::ostream& os, const EventContext* c ) {
  if ( c ) { return os << std::format( "{}", *c ); }
  return os << "INVALID";
}

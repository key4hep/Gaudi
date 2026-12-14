// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Accumulators/CounterArray.h>
#include <fmt/format.h>

std::string Gaudi::Accumulators::details::FormatCounterDefault::operator()( size_t n ) {
  return fmt::format( fmt::runtime( text ), n );
}

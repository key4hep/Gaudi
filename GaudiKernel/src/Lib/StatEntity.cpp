// SPDX-FileCopyrightText: 2023 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/StatEntity.h>

void to_json( nlohmann::json& j, StatEntity const& s ) {
  j = { { "type", s.typeString },
        { "empty", s.nEntries() == 0 },
        { "nEntries", s.nEntries() },
        { "sum", s.sum() },
        { "mean", s.mean() },
        { "sum2", s.sum2() },
        { "standard_deviation", s.standard_deviation() },
        { "min", s.min() },
        { "max", s.max() },
        { "nTrueEntries", s.nTrueEntries() },
        { "nFalseEntries", s.nFalseEntries() },
        { "efficiency", s.efficiency() },
        { "efficiencyErr", s.efficiencyErr() } };
}

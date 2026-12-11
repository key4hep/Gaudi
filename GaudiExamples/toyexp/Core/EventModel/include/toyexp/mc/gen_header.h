// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <string>
#include <vector>

namespace toyexp::mc {
  /// Describe the type of generated event
  struct gen_header {
    /// Random generators seeds
    std::vector<long> seeds;
    /// Generator
    std::string generator;
  };
} // namespace toyexp::mc

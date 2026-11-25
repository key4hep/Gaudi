/***********************************************************************************\
* (c) Copyright 2024-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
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

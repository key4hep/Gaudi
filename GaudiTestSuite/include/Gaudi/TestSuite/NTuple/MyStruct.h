// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <string>

namespace Gaudi::TestSuite::NTuple {
  struct MyStruct {
    int         id{};
    std::string name;
  };
} // namespace Gaudi::TestSuite::NTuple

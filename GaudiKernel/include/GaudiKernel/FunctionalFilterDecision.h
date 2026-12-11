// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/StatusCode.h>

namespace Gaudi::Functional {
  // define error enum / category
  enum class FilterDecision : StatusCode::code_t {
    PASSED = 123456,
    FAILED = 654321,
  };
} // namespace Gaudi::Functional

STATUSCODE_ENUM_DECL( Gaudi::Functional::FilterDecision )

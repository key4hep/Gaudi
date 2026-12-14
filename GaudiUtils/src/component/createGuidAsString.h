// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
// Dear emacs, this is -*- c++ -*-
#pragma once

// System include(s):
#include <string>

namespace Gaudi {

  /// Helper function creating file identifier using the UUID mechanism
  std::string createGuidAsString();

} // namespace Gaudi

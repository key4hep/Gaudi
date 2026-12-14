// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// from STL
#include <string>

// base class
#include <GaudiKernel/Algorithm.h>

/** @class TestToolAlgFailure
 *
 *  Retrieve tools ignoring errors.
 *
 *  @author Marco Clemencic
 *  @date   2008-10-22
 */

class TestToolAlgFailure : public Algorithm {

public:
  /// Standard constructor
  using Algorithm::Algorithm;

  StatusCode initialize() override;
  StatusCode execute() override;
  StatusCode finalize() override;

private:
  Gaudi::Property<std::vector<std::string>> m_tools{ this, "Tools", {}, "list of tools to test" };
  Gaudi::Property<bool>                     m_ignoreFailure{ this, "IgnoreFailure", false };
  Gaudi::Property<bool>                     m_throwException{ this, "ThrowException", false };
};

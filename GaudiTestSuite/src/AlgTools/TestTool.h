// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "ITestTool.h"
#include <GaudiKernel/AlgTool.h>
#include <string>

/** @class TestTool TestTool.h
 *
 *
 *  @author Chris Jones
 *  @date   2004-03-08
 */

class TestTool : public extends<AlgTool, ITestTool> {

public:
  /// Standard constructor
  using extends::extends;

  /// Initialize method
  StatusCode initialize() override;

  /// Finalize method
  StatusCode finalize() override;

private:
  Gaudi::Property<std::vector<std::string>> m_tools{ this, "Tools", {}, "list of tools to test" };
};

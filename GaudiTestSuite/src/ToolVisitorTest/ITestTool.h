// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <GaudiKernel/IAlgTool.h>

namespace GaudiTesting {
  class ITestTool : virtual public IAlgTool {
  public:
    /// InterfaceID
    DeclareInterfaceID( ITestTool, 1, 0 );

    virtual void process() const = 0;
  };
} // namespace GaudiTesting

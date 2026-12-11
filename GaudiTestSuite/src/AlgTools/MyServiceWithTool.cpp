// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/Service.h>

#include "MyTool.h"

namespace GaudiTesting {

  /** Special service that issue a failure in one of the transitions (for testing).
   */
  class SvcWithTool : public Service {
  public:
    using Service::Service;

  private:
    PublicToolHandle<IMyTool> m_tool{ this, "MyTool", "MyTool" };
    ToolHandle<IMyTool>       m_privTool{ this, "MyPrivateTool", "" };
  };

  DECLARE_COMPONENT( SvcWithTool )
} // namespace GaudiTesting

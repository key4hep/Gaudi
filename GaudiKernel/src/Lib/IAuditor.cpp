// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/IAuditor.h>

namespace Gaudi {

  const std::string IAuditor::Initialize   = "Initialize";
  const std::string IAuditor::ReInitialize = "ReInitialize";
  const std::string IAuditor::Start        = "Start";
  const std::string IAuditor::ReStart      = "ReStart";
  const std::string IAuditor::Execute      = "Execute";
  const std::string IAuditor::Stop         = "Stop";
  const std::string IAuditor::Finalize     = "Finalize";
  const std::string IAuditor::Suspension   = "Suspension";

} // namespace Gaudi

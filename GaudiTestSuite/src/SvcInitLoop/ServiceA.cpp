// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "ServiceA.h"

// Static Factory declaration
DECLARE_COMPONENT( ServiceA )

StatusCode ServiceA::initialize() {
  Service::initialize().ignore();
  auto pService = service<IService>( "ServiceB", true );
  return pService.isValid() ? StatusCode::SUCCESS : StatusCode::FAILURE;
}

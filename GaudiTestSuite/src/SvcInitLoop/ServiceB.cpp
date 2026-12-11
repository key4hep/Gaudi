// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "ServiceB.h"

// Static Factory declaration
DECLARE_COMPONENT( ServiceB )

StatusCode ServiceB::initialize() {
  Service::initialize().ignore();
  auto pService = service<IService>( "ServiceA", true );
  return pService.isValid() ? StatusCode::SUCCESS : StatusCode::FAILURE;
}
